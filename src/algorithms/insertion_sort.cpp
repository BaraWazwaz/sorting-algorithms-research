#include "algorithms/insertion_sort.hpp"

#include <cstddef>

namespace sorting_research {

void insertionSort(std::vector<int32_t>& data) noexcept {
    const std::size_t n = data.size();
    for (std::size_t i = 1; i < n; ++i) {
        const int32_t key = data[i];
        std::size_t j = i;
        while (j > 0 && data[j - 1] > key) {
            data[j] = data[j - 1];
            --j;
        }
        data[j] = key;
    }
}

} // namespace sorting_research
