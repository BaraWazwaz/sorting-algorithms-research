#include "algorithms/merge_sort.hpp"

#include <algorithm>
#include <cstdint>
#include <iostream>
#include <random>
#include <stdexcept>
#include <string_view>
#include <vector>

namespace {

class TestReporter {
public:
    void check(bool condition, std::string_view testName, std::string_view message) {
        if (!condition) {
            ++mFailureCount;
            std::cerr << "[FAIL] " << testName << ": " << message << '\n';
        }
    }

    int32_t failureCount() const noexcept {
        return mFailureCount;
    }

private:
    int32_t mFailureCount = 0;
};

void verifyMergeSort(TestReporter& reporter,
                     std::string_view testName,
                     const std::vector<int32_t>& input) {
    std::vector<int32_t> actual = input;
    std::vector<int32_t> expected = input;
    std::sort(expected.begin(), expected.end());

    std::vector<int32_t> auxBuffer(input.size());
    sorting_research::mergeSort(actual, auxBuffer);

    reporter.check(std::is_sorted(actual.begin(), actual.end()),
                   testName,
                   "output is not sorted");
    reporter.check(actual == expected,
                   testName,
                   "output elements do not match sorted expected elements");
}

} // namespace

int main() {
    constexpr uint32_t kTestSeed = 20261126u;
    constexpr int32_t kMinVal = 1;
    constexpr int32_t kMaxVal = 100000;
    constexpr int32_t kOrderedCount = 100;
    constexpr std::size_t kOversizedAuxCapacity = 1000u;

    TestReporter reporter;

    verifyMergeSort(reporter, "empty", {});
    verifyMergeSort(reporter, "single_element", {42});
    verifyMergeSort(reporter, "two_elements_unsorted", {2, 1});
    verifyMergeSort(reporter, "two_elements_sorted", {1, 2});
    verifyMergeSort(reporter, "non_power_of_two", {9, 4, 7, 1, 3});
    verifyMergeSort(reporter, "power_of_two", {5, 1, 4, 2, 8, 3, 7, 6});
    verifyMergeSort(reporter, "duplicates", {3, 1, 2, 1, 3, 2, 1});
    verifyMergeSort(reporter, "int32_boundaries", {INT32_MAX, 0, INT32_MIN, -1, 1});

    {
        std::vector<int32_t> data{10, 3, 7, 1, 5};
        std::vector<int32_t> largeAux(kOversizedAuxCapacity, 0);
        sorting_research::mergeSort(data, largeAux);
        reporter.check((data == std::vector<int32_t>{1, 3, 5, 7, 10}),
                       "oversized_reusable_aux",
                       "reusable oversized aux buffer failed");
    }

    {
        bool threw = false;
        std::vector<int32_t> data{3, 2, 1};
        std::vector<int32_t> smallAux(2, 0);
        try {
            sorting_research::mergeSort(data, smallAux);
        } catch (const std::invalid_argument&) {
            threw = true;
        }
        reporter.check(threw,
                       "undersized_aux_throws",
                       "undersized aux buffer must throw std::invalid_argument");
    }

    std::vector<int32_t> ascending(static_cast<std::size_t>(kOrderedCount));
    for (int32_t i = 0; i < kOrderedCount; ++i) {
        ascending[static_cast<std::size_t>(i)] = i + 1;
    }
    verifyMergeSort(reporter, "ascending_100", ascending);

    std::vector<int32_t> descending(ascending.rbegin(), ascending.rend());
    verifyMergeSort(reporter, "descending_100", descending);

    std::mt19937 rng(kTestSeed);
    std::uniform_int_distribution<int32_t> dist(kMinVal, kMaxVal);
    for (std::size_t n : {10u, 20u, 50u, 100u, 200u, 500u, 1000u}) {
        std::vector<int32_t> sample(n);
        for (auto& v : sample) {
            v = dist(rng);
        }
        verifyMergeSort(reporter, "random_sample", sample);
    }

    if (reporter.failureCount() > 0) {
        std::cerr << "merge_sort_test: " << reporter.failureCount()
                  << " failure(s) detected.\n";
        return 1;
    }

    std::cout << "merge_sort_test: all checks passed (0 failures).\n";
    return 0;
}
