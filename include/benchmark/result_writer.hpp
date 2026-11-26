#pragma once

#include "benchmark/experiment_config.hpp"

#include <cstddef>
#include <cstdint>
#include <fstream>
#include <string>
#include <vector>

namespace sorting_research {

/**
 * @brief Strongly-typed wrapper for an output CSV file path.
 */
struct CsvFilePath {
    std::string value;
};

/**
 * @brief Strongly-typed wrapper for the post-timing dump directory path.
 */
struct DumpDirectoryPath {
    std::string value;
};

/**
 * @brief Immutable DTO representing one raw CSV output row.
 */
struct CsvRow {
    AlgorithmId kAlgorithm;
    std::size_t kInputSize;
    InputOrder kInputOrder;
    std::size_t kRepetitionIndex;
    uint32_t kSeed;
    double kAverageTimeNs;
};

/**
 * @brief Writes the six-column raw benchmark CSV file.
 */
class CsvWriter {
public:
    /**
     * @brief Opens the CSV file and writes the exact six-column header.
     * @param filePath Strongly-typed target CSV path.
     * @param allowOverwrite If false, refuses to overwrite an existing file.
     * @throws std::runtime_error If the file exists (without overwrite) or cannot be opened.
     */
    CsvWriter(CsvFilePath filePath, bool allowOverwrite);

    /**
     * @brief Appends a single measurement row to the CSV.
     * @param row Immutable row DTO.
     * @throws std::runtime_error If the stream enters a fail state.
     */
    void writeRow(const CsvRow& row);

private:
    static constexpr int32_t kTimePrecisionDigits = 3;
    std::ofstream mStream;
};

/**
 * @brief Writes post-timing sorted array dumps for observability and debugging.
 */
class DumpWriter {
public:
    /**
     * @brief Immutable DTO describing a single post-timing dump file.
     */
    struct DumpContent {
        AlgorithmId kAlgorithm;
        std::size_t kInputSize;
        InputOrder kInputOrder;
        std::size_t kRepetitionIndex;
        uint32_t kSeed;
        int32_t kPassNumber;
        const std::vector<int32_t>& kSortedValues;
    };

    /**
     * @brief Constructs a dump writer targeting @p dumpDir, creating it if needed.
     * @param dumpDir Strongly-typed dump directory path.
     */
    explicit DumpWriter(DumpDirectoryPath dumpDir);

    /**
     * @brief Writes one sorted sequence to a uniquely named dump file.
     * @param content Immutable dump metadata and sorted values reference.
     * @throws std::runtime_error If the dump file cannot be opened.
     * @warning Must only be called after the benchmark timer has stopped.
     */
    void writeSortedDump(const DumpContent& content) const;

private:
    static constexpr int32_t kRepetitionWidth = 3;
    std::string mDumpDir;
};

} // namespace sorting_research
