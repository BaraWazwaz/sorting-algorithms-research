#include "algorithms/merge_sort.hpp"

#include <algorithm>
#include <cstddef>
#include <stdexcept>

namespace sorting_research {

namespace {

void mergeRuns(std::vector<int32_t>& data,
               std::vector<int32_t>& auxBuffer,
               std::size_t left,
               std::size_t mid,
               std::size_t right) noexcept {
    for (std::size_t idx = left; idx < right; ++idx) {
        auxBuffer[idx] = data[idx];
    }

    std::size_t i = left;
    std::size_t j = mid;
    std::size_t out = left;

    while (i < mid && j < right) {
        // <= selects left run on equality to preserve stability.
        if (auxBuffer[i] <= auxBuffer[j]) {
            data[out++] = auxBuffer[i++];
        } else {
            data[out++] = auxBuffer[j++];
        }
    }

    while (i < mid) {
        data[out++] = auxBuffer[i++];
    }
    while (j < right) {
        data[out++] = auxBuffer[j++];
    }
}

} // namespace

void mergeSort(std::vector<int32_t>& data, std::vector<int32_t>& auxBuffer) {
    const std::size_t n = data.size();
    if (n <= 1) {
        return;
    }
    if (auxBuffer.size() < n) {
        throw std::invalid_argument("mergeSort: auxBuffer is smaller than data");
    }

    for (std::size_t width = 1; width < n; width *= 2) {
        for (std::size_t left = 0; left < n; left += 2 * width) {
            const std::size_t mid = std::min(left + width, n);
            const std::size_t right = std::min(left + 2 * width, n);
            if (mid < right) {
                mergeRuns(data, auxBuffer, left, mid, right);
            }
        }
    }
}

} // namespace sorting_research
