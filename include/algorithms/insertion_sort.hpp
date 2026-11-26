#pragma once

#include <cstdint>
#include <vector>

namespace sorting_research {

/**
 * @brief Sorts @p data in non-decreasing order using iterative Insertion Sort.
 * @param data Sequence of 32-bit signed integers to sort in place.
 * @note Iterative, in-place, and stable (shifts only elements strictly greater than key).
 * @note Performs no dynamic memory allocation.
 * @see REFERENCES.md (Cormen et al., CLRS Section 2.1).
 */
void insertionSort(std::vector<int32_t>& data) noexcept;

} // namespace sorting_research
