#include "benchmark/timer.hpp"

namespace sorting_research {

void Timer::start() noexcept {
    mStartTime = Clock::now();
}

void Timer::stop() noexcept {
    mEndTime = Clock::now();
}

int64_t Timer::elapsedNanoseconds() const noexcept {
    return std::chrono::duration_cast<std::chrono::nanoseconds>(
               mEndTime - mStartTime)
        .count();
}

} // namespace sorting_research
