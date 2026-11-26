#include "benchmark/benchmark_runner.hpp"

#include "algorithms/insertion_sort.hpp"
#include "algorithms/merge_sort.hpp"
#include "benchmark/experiment_config.hpp"
#include "benchmark/result_writer.hpp"
#include "benchmark/timer.hpp"
#include "data/dataset_generator.hpp"

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <vector>

namespace sorting_research {

namespace {

const std::vector<int32_t>& selectOrder(const DatasetBundle& bundle,
                                        InputOrder order) {
    using enum InputOrder;
    switch (order) {
    case RANDOM:
        return bundle.randomOrder;
    case ASCENDING:
        return bundle.ascendingOrder;
    case DESCENDING:
        return bundle.descendingOrder;
    default: [[unlikely]]
        throw std::invalid_argument("selectOrder: unknown InputOrder");
    }
}

void fillBatchCopies(const std::vector<int32_t>& source,
                     std::vector<std::vector<int32_t>>& batch) {
    for (auto& item : batch) {
        item = source;
    }
}

uint64_t computeBatchChecksum(const std::vector<std::vector<int32_t>>& batch) noexcept {
    uint64_t sum = 0;
    for (const auto& item : batch) {
        if (!item.empty()) {
            sum += static_cast<uint64_t>(item.front())
                 ^ (static_cast<uint64_t>(item.back()) << 1u);
        }
    }
    return sum;
}

int64_t timeInsertionBatch(std::vector<std::vector<int32_t>>& batch,
                           Timer& timer) noexcept {
    timer.start();
    for (auto& arr : batch) {
        insertionSort(arr);
    }
    timer.stop();
    return timer.elapsedNanoseconds();
}

int64_t timeMergeBatch(std::vector<std::vector<int32_t>>& batch,
                       std::vector<int32_t>& auxBuffer,
                       Timer& timer) {
    timer.start();
    for (auto& arr : batch) {
        mergeSort(arr, auxBuffer);
    }
    timer.stop();
    return timer.elapsedNanoseconds();
}

} // namespace

RunSummary BenchmarkRunner::run(const RunOptions& options) const {
    constexpr std::size_t kPilotRepetitionCount = 2u;
    const std::vector<std::size_t> kPilotSizes{10u, 100u};

    const std::vector<std::size_t>& sizes = options.pilot
        ? kPilotSizes
        : options.config.inputSizes;
    const std::size_t repetitions = options.pilot
        ? kPilotRepetitionCount
        : options.config.repetitions;
    const std::size_t batchSize = options.config.batchSize;

    const std::size_t maxSize = sizes.empty()
        ? 0u
        : *std::max_element(sizes.begin(), sizes.end());

    CsvWriter csvWriter(CsvFilePath{options.csvPath}, options.allowOverwrite);
    DumpWriter dumpWriter(DumpDirectoryPath{options.dumpDir});

    // Allocate scratch buffer and batch containers outside timed intervals.
    std::vector<int32_t> mergeAuxBuffer(maxSize, 0);
    std::vector<std::vector<int32_t>> insertionBatch(batchSize);
    std::vector<std::vector<int32_t>> mergeBatch(batchSize);

    Timer timer;
    RunSummary summary;

    for (std::size_t sizeIdx = 0; sizeIdx < sizes.size(); ++sizeIdx) {
        const std::size_t n = sizes[sizeIdx];

        for (std::size_t rep = 1; rep <= repetitions; ++rep) {
            const uint32_t seed = options.config.seedFor(sizeIdx, rep);
            const DatasetBundle bundle = generateDataset({
                .kSize = n,
                .kSeed = seed,
                .kMinValue = options.config.minValue,
                .kMaxValue = options.config.maxValue
            });

            for (InputOrder order : options.config.inputOrders) {
                const std::vector<int32_t>& source = selectOrder(bundle, order);

                fillBatchCopies(source, insertionBatch);
                fillBatchCopies(source, mergeBatch);

                const int64_t insPass1Ns = timeInsertionBatch(insertionBatch, timer);
                summary.observableChecksum += computeBatchChecksum(insertionBatch);
                if (options.writeDumps) {
                    dumpWriter.writeSortedDump({
                        .kAlgorithm = AlgorithmId::INSERTION,
                        .kInputSize = n,
                        .kInputOrder = order,
                        .kRepetitionIndex = rep,
                        .kSeed = seed,
                        .kPassNumber = kPassOne,
                        .kSortedValues = insertionBatch.front()
                    });
                }

                const int64_t mrgPass1Ns =
                    timeMergeBatch(mergeBatch, mergeAuxBuffer, timer);
                summary.observableChecksum += computeBatchChecksum(mergeBatch);
                if (options.writeDumps) {
                    dumpWriter.writeSortedDump({
                        .kAlgorithm = AlgorithmId::MERGE,
                        .kInputSize = n,
                        .kInputOrder = order,
                        .kRepetitionIndex = rep,
                        .kSeed = seed,
                        .kPassNumber = kPassOne,
                        .kSortedValues = mergeBatch.front()
                    });
                }

                // Reverse execution order on pass 2 using fresh copies.
                fillBatchCopies(source, mergeBatch);
                fillBatchCopies(source, insertionBatch);

                const int64_t mrgPass2Ns =
                    timeMergeBatch(mergeBatch, mergeAuxBuffer, timer);
                summary.observableChecksum += computeBatchChecksum(mergeBatch);
                if (options.writeDumps) {
                    dumpWriter.writeSortedDump({
                        .kAlgorithm = AlgorithmId::MERGE,
                        .kInputSize = n,
                        .kInputOrder = order,
                        .kRepetitionIndex = rep,
                        .kSeed = seed,
                        .kPassNumber = kPassTwo,
                        .kSortedValues = mergeBatch.front()
                    });
                }

                const int64_t insPass2Ns = timeInsertionBatch(insertionBatch, timer);
                summary.observableChecksum += computeBatchChecksum(insertionBatch);
                if (options.writeDumps) {
                    dumpWriter.writeSortedDump({
                        .kAlgorithm = AlgorithmId::INSERTION,
                        .kInputSize = n,
                        .kInputOrder = order,
                        .kRepetitionIndex = rep,
                        .kSeed = seed,
                        .kPassNumber = kPassTwo,
                        .kSortedValues = insertionBatch.front()
                    });
                }

                const double batchCount = static_cast<double>(batchSize);
                const double passCount = static_cast<double>(kPassesPerRepetition);

                const double insAvgNs =
                    (static_cast<double>(insPass1Ns) / batchCount +
                     static_cast<double>(insPass2Ns) / batchCount) /
                    passCount;

                const double mrgAvgNs =
                    (static_cast<double>(mrgPass1Ns) / batchCount +
                     static_cast<double>(mrgPass2Ns) / batchCount) /
                    passCount;

                csvWriter.writeRow({
                    .kAlgorithm = AlgorithmId::INSERTION,
                    .kInputSize = n,
                    .kInputOrder = order,
                    .kRepetitionIndex = rep,
                    .kSeed = seed,
                    .kAverageTimeNs = insAvgNs
                });
                csvWriter.writeRow({
                    .kAlgorithm = AlgorithmId::MERGE,
                    .kInputSize = n,
                    .kInputOrder = order,
                    .kRepetitionIndex = rep,
                    .kSeed = seed,
                    .kAverageTimeNs = mrgAvgNs
                });

                summary.csvRowsWritten += 2u;
                summary.timedBatches += 4u;
                summary.totalSorts += 4u * batchSize;
            }
        }
    }

    return summary;
}

} // namespace sorting_research
