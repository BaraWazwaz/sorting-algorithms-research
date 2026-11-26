#pragma once

#include <cstdint>
#include <vector>

namespace sorting_research {

/**
 * @brief Sorts @p data in non-decreasing order using iterative bottom-up Merge Sort.
 * @param data Sequence of 32-bit signed integers to sort in place.
 * @param auxBuffer Caller-owned reusable scratch buffer pre-allocated before timing.
 * @throws std::invalid_argument If @p auxBuffer.size() < @p data.size().
 * @warning @p auxBuffer must be allocated outside timed regions; this function never allocates.
 * @note Preserves stability by selecting from the left run on equality (<=).
 * @see REFERENCES.md (Cormen et al., CLRS Section 2.3; Knuth Vol. 3 Section 5.2.4).
 */
void mergeSort(std::vector<int32_t>& data, std::vector<int32_t>& auxBuffer);

} // namespace sorting_research
