#pragma once

#include <chrono>
#include <cstdint>

namespace sorting_research {

/**
 * @brief Narrow timing wrapper around std::chrono::steady_clock.
 */
class Timer {
public:
    /** @brief Captures the interval start timestamp. */
    void start() noexcept;

    /** @brief Captures the interval end timestamp. */
    void stop() noexcept;

    /**
     * @brief Returns the elapsed duration between @ref start and @ref stop.
     * @return Elapsed time in nanoseconds.
     */
    int64_t elapsedNanoseconds() const noexcept;

private:
    using Clock = std::chrono::steady_clock;
    Clock::time_point mStartTime{};
    Clock::time_point mEndTime{};
};

} // namespace sorting_research
