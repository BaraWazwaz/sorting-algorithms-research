#include "benchmark/result_writer.hpp"

#include <filesystem>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <utility>

namespace sorting_research {

CsvWriter::CsvWriter(CsvFilePath filePath, bool allowOverwrite) {
    namespace fs = std::filesystem;
    const fs::path path(filePath.value);
    if (fs::exists(path) && !allowOverwrite) {
        throw std::runtime_error(
            "Refusing to overwrite existing CSV file: " + filePath.value +
            " (pass --force to overwrite)");
    }
    if (path.has_parent_path()) {
        fs::create_directories(path.parent_path());
    }

    mStream.open(path, std::ios::out | std::ios::trunc);
    if (!mStream.is_open()) {
        throw std::runtime_error("Failed to open CSV file for writing: " + filePath.value);
    }

    mStream << "Algorithm,Input Size,Input Order,Repetition Index,Seed,Average Time (ns)\n";
}

void CsvWriter::writeRow(const CsvRow& row) {
    mStream << toString(row.kAlgorithm) << ','
            << row.kInputSize << ','
            << toString(row.kInputOrder) << ','
            << row.kRepetitionIndex << ','
            << row.kSeed << ','
            << std::fixed << std::setprecision(kTimePrecisionDigits) << row.kAverageTimeNs
            << '\n';
    if (!mStream) {
        throw std::runtime_error("Failed while writing CSV row");
    }
}

DumpWriter::DumpWriter(DumpDirectoryPath dumpDir) : mDumpDir(std::move(dumpDir.value)) {
    std::filesystem::create_directories(mDumpDir);
}

void DumpWriter::writeSortedDump(const DumpContent& content) const {
    std::ostringstream filename;
    filename << toString(content.kAlgorithm)
             << "_n" << content.kInputSize
             << '_' << toString(content.kInputOrder)
             << "_r" << std::setw(kRepetitionWidth) << std::setfill('0') << content.kRepetitionIndex
             << "_seed" << content.kSeed
             << "_pass" << content.kPassNumber
             << ".txt";

    const std::filesystem::path outPath = std::filesystem::path(mDumpDir) / filename.str();
    std::ofstream out(outPath, std::ios::out | std::ios::trunc);
    if (!out.is_open()) {
        throw std::runtime_error("Failed to open dump file: " + outPath.string());
    }

    for (std::size_t i = 0; i < content.kSortedValues.size(); ++i) {
        if (i > 0) {
            out << ' ';
        }
        out << content.kSortedValues[i];
    }
    out << '\n';
}

} // namespace sorting_research
