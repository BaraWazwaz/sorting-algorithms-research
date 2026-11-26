#include "algorithms/insertion_sort.hpp"

#include <algorithm>
#include <cstdint>
#include <iostream>
#include <random>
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

void verifyInsertionSort(TestReporter& reporter,
                         std::string_view testName,
                         const std::vector<int32_t>& input) {
    std::vector<int32_t> actual = input;
    std::vector<int32_t> expected = input;
    std::sort(expected.begin(), expected.end());

    sorting_research::insertionSort(actual);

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

    TestReporter reporter;

    verifyInsertionSort(reporter, "empty", {});
    verifyInsertionSort(reporter, "single_element", {42});
    verifyInsertionSort(reporter, "two_elements_unsorted", {2, 1});
    verifyInsertionSort(reporter, "two_elements_sorted", {1, 2});
    verifyInsertionSort(reporter, "multiple_elements", {5, 1, 4, 2, 8, 3, 7, 6});
    verifyInsertionSort(reporter, "duplicates", {3, 1, 2, 1, 3, 2, 1});
    verifyInsertionSort(reporter, "int32_boundaries", {INT32_MAX, 0, INT32_MIN, -1, 1});

    std::vector<int32_t> ascending(static_cast<std::size_t>(kOrderedCount));
    for (int32_t i = 0; i < kOrderedCount; ++i) {
        ascending[static_cast<std::size_t>(i)] = i + 1;
    }
    verifyInsertionSort(reporter, "ascending_100", ascending);

    std::vector<int32_t> descending(ascending.rbegin(), ascending.rend());
    verifyInsertionSort(reporter, "descending_100", descending);

    std::mt19937 rng(kTestSeed);
    std::uniform_int_distribution<int32_t> dist(kMinVal, kMaxVal);
    for (std::size_t n : {10u, 20u, 50u, 100u, 200u, 500u, 1000u}) {
        std::vector<int32_t> sample(n);
        for (auto& v : sample) {
            v = dist(rng);
        }
        verifyInsertionSort(reporter, "random_sample", sample);
    }

    if (reporter.failureCount() > 0) {
        std::cerr << "insertion_sort_test: " << reporter.failureCount()
                  << " failure(s) detected.\n";
        return 1;
    }

    std::cout << "insertion_sort_test: all checks passed (0 failures).\n";
    return 0;
}
