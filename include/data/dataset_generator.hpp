#pragma once

#include <cstddef>
#include <cstdint>
#include <vector>

namespace sorting_research {

/**
 * @brief Parameters for generating a deterministic dataset bundle.
 */
struct DatasetRequest {
    std::size_t kSize;
    uint32_t kSeed;
    int32_t kMinValue;
    int32_t kMaxValue;
};

/**
 * @brief Equivalent input arrangements derived from a single base sample.
 */
struct DatasetBundle {
    uint32_t seed = 0;
    std::vector<int32_t> randomOrder;
    std::vector<int32_t> ascendingOrder;
    std::vector<int32_t> descendingOrder;
};

/**
 * @brief Generates unique int32_t values uniformly without replacement and derives all three arrangements.
 * @param request Immutable generation parameters (size, seed, inclusive value bounds).
 * @return @ref DatasetBundle containing the seed and random, ascending, and descending vectors.
 * @throws std::invalid_argument If @p request.kMinValue > @p request.kMaxValue or @p request.kSize exceeds range.
 * @warning Must only be called outside timed benchmark intervals.
 * @see REFERENCES.md (Bentley & Floyd, 1987).
 */
DatasetBundle generateDataset(const DatasetRequest& request);

} // namespace sorting_research
