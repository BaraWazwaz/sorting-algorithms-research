#pragma once

#include "benchmark/experiment_config.hpp"

#include <cstddef>
#include <cstdint>
#include <string>

namespace sorting_research {

/**
 * @brief Configuration options controlling a benchmark run.
 */
struct RunOptions {
    bool pilot = false;
    std::string csvPath = "results/raw/benchmark_results.csv";
    std::string dumpDir = "dump";
    bool allowOverwrite = false;
    bool writeDumps = true;
    ExperimentConfig config{};
};

/**
 * @brief Summary statistics returned after a benchmark run completes.
 */
struct RunSummary {
    std::size_t csvRowsWritten = 0;
    std::size_t timedBatches = 0;
    std::size_t totalSorts = 0;
    uint64_t observableChecksum = 0;
};

/**
 * @brief Orchestrates dataset preparation, two-pass timed execution, and output writing.
 */
class BenchmarkRunner {
public:
    /**
     * @brief Executes the configured benchmark protocol.
     * @param options Run mode, paths, and experiment configuration.
     * @return @ref RunSummary with row/batch counts and post-timing observable checksum.
     */
    RunSummary run(const RunOptions& options) const;

private:
    static constexpr std::size_t kPassesPerRepetition = 2;
    static constexpr int32_t kPassOne = 1;
    static constexpr int32_t kPassTwo = 2;
};

} // namespace sorting_research
