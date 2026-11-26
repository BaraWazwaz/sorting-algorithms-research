#pragma once

#include <cstddef>
#include <cstdint>
#include <string_view>
#include <vector>

namespace sorting_research {

/**
 * @brief Identifiers for the two benchmarked sorting algorithms.
 */
enum class AlgorithmId : uint8_t {
    INSERTION,
    MERGE
};

/**
 * @brief Supported input array arrangements derived from each base sample.
 */
enum class InputOrder : uint8_t {
    RANDOM,
    ASCENDING,
    DESCENDING
};

/**
 * @brief Converts an @ref AlgorithmId to its raw CSV label.
 * @param algo Algorithm identifier.
 * @return Null-terminated string view ("insertion" or "merge").
 */
constexpr std::string_view toString(AlgorithmId algo) noexcept {
    using enum AlgorithmId;
    switch (algo) {
    case INSERTION:
        return "insertion";
    case MERGE:
        return "merge";
    default: [[unlikely]]
        return "unknown";
    }
}

/**
 * @brief Converts an @ref InputOrder to its raw CSV label.
 * @param order Input arrangement identifier.
 * @return Null-terminated string view ("random", "ascending", or "descending").
 */
constexpr std::string_view toString(InputOrder order) noexcept {
    using enum InputOrder;
    switch (order) {
    case RANDOM:
        return "random";
    case ASCENDING:
        return "ascending";
    case DESCENDING:
        return "descending";
    default: [[unlikely]]
        return "unknown";
    }
}

/**
 * @brief Flexible experiment configuration DTO.
 * @note Defaults match the agreed protocol in README.md and ARCHITECTURE.md.
 */
struct ExperimentConfig {
    std::vector<std::size_t> inputSizes{10, 20, 50, 100, 200, 500, 1000};
    std::vector<InputOrder> inputOrders{
        InputOrder::RANDOM,
        InputOrder::ASCENDING,
        InputOrder::DESCENDING
    };
    std::size_t repetitions = 100;
    std::size_t batchSize = 1000;
    int32_t minValue = 1;
    int32_t maxValue = 100000;
    uint32_t seedBase = 100000u;

    static constexpr uint32_t kSeedSizeStride = 1000u;

    /**
     * @brief Computes a deterministic seed for a given size index and repetition.
     * @param sizeIndex Zero-based index into @ref inputSizes.
     * @param repetitionIndex One-based repetition index (1..@ref repetitions).
     * @return Deterministic 32-bit seed.
     */
    uint32_t seedFor(std::size_t sizeIndex, std::size_t repetitionIndex) const noexcept {
        return seedBase
             + static_cast<uint32_t>(sizeIndex) * kSeedSizeStride
             + static_cast<uint32_t>(repetitionIndex);
    }
};

} // namespace sorting_research
