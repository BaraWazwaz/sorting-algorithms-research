#include "benchmark/benchmark_runner.hpp"

#include <exception>
#include <iostream>
#include <optional>
#include <string_view>

namespace {

std::optional<sorting_research::RunOptions> parseArgs(int argc, char* argv[]) {
    constexpr std::string_view kFullCsv = "results/raw/benchmark_results.csv";
    constexpr std::string_view kPilotCsv = "results/raw/pilot_results.csv";

    if (argc < 2) {
        return std::nullopt;
    }

    const std::string_view mode = argv[1];
    if (mode != "--pilot" && mode != "--full") {
        return std::nullopt;
    }

    const bool isPilot = (mode == "--pilot");
    bool allowOverwrite = false;

    for (int i = 2; i < argc; ++i) {
        if (std::string_view(argv[i]) == "--force") {
            allowOverwrite = true;
        } else {
            return std::nullopt;
        }
    }

    return sorting_research::RunOptions{
        .pilot = isPilot,
        .csvPath = std::string(isPilot ? kPilotCsv : kFullCsv),
        .dumpDir = "dump",
        .allowOverwrite = allowOverwrite,
        .writeDumps = true,
        .config = sorting_research::ExperimentConfig{}
    };
}

} // namespace

int main(int argc, char* argv[]) {
    const auto options = parseArgs(argc, argv);
    if (!options) {
        std::cerr << "Usage: " << argv[0] << " (--pilot | --full) [--force]\n";
        return 1;
    }

    try {
        sorting_research::BenchmarkRunner runner;
        const auto summary = runner.run(*options);

        std::cout << "Benchmark completed (" << (options->pilot ? "pilot" : "full") << ")\n"
                  << "  CSV path:            " << options->csvPath << '\n'
                  << "  CSV rows written:    " << summary.csvRowsWritten << '\n'
                  << "  Timed batches:       " << summary.timedBatches << '\n'
                  << "  Total sorts:         " << summary.totalSorts << '\n'
                  << "  Observable checksum: " << summary.observableChecksum << '\n';
        return 0;
    } catch (const std::exception& ex) {
        std::cerr << "Benchmark failed: " << ex.what() << '\n';
        return 1;
    }
}
