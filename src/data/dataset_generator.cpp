#include "data/dataset_generator.hpp"

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <random>
#include <stdexcept>
#include <unordered_set>

namespace sorting_research {

DatasetBundle generateDataset(const DatasetRequest& request) {
    if (request.kMinValue > request.kMaxValue) {
        throw std::invalid_argument("generateDataset: minValue > maxValue");
    }
    const std::size_t population =
        static_cast<std::size_t>(request.kMaxValue - request.kMinValue) + 1u;
    if (request.kSize > population) {
        throw std::invalid_argument("generateDataset: size exceeds value range");
    }

    DatasetBundle bundle;
    bundle.seed = request.kSeed;
    bundle.randomOrder.reserve(request.kSize);

    std::mt19937 rng(request.kSeed);

    std::unordered_set<int32_t> chosen;
    constexpr std::size_t kLoadFactorMultiplier = 2u;
    chosen.reserve(request.kSize * kLoadFactorMultiplier + 1u);

    const int32_t start = request.kMaxValue - static_cast<int32_t>(request.kSize) + 1;
    for (int32_t r = start; r <= request.kMaxValue; ++r) {
        std::uniform_int_distribution<int32_t> dist(request.kMinValue, r);
        const int32_t value = dist(rng);
        if (!chosen.insert(value).second) {
            chosen.insert(r);
        }
    }

    bundle.randomOrder.assign(chosen.begin(), chosen.end());
    // Sort before shuffling so hash-bucket layout cannot affect determinism.
    std::sort(bundle.randomOrder.begin(), bundle.randomOrder.end());

    bundle.ascendingOrder = bundle.randomOrder;
    bundle.descendingOrder.assign(bundle.ascendingOrder.rbegin(),
                                  bundle.ascendingOrder.rend());

    std::shuffle(bundle.randomOrder.begin(), bundle.randomOrder.end(), rng);
    return bundle;
}

} // namespace sorting_research
