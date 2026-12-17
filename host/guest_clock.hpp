// The wall clock the game sees (sceKernelLibcTime, sceKernelLibcGettimeofday). GT_FIXED_CLOCK=<unix seconds> makes it a
// fixed start plus the emulated time, so a recorded pad route replays the same at any hour (pad route recorder spec § 1b);
// without it the game sees the host's clock, as before. sceRtc is already deterministic (rtc_now_ticks).
#pragma once

#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <optional>

namespace gt {

inline std::uint64_t guest_unix_microseconds(std::optional<std::uint64_t> fixed_unix_seconds, std::uint64_t virtual_us,
                                             std::uint64_t host_unix_us) {
    return fixed_unix_seconds ? *fixed_unix_seconds * 1000000ull + virtual_us : host_unix_us;
}

// GT_FIXED_CLOCK as decimal unix seconds; absent or empty: none. Anything else ends the run (a wrong clock would make a
// recorded route diverge silently).
inline std::optional<std::uint64_t> fixed_clock_from_env() {
    const char *text = std::getenv("GT_FIXED_CLOCK");
    if (text == nullptr || *text == '\0') return std::nullopt;
    char *end = nullptr;
    const unsigned long long value = std::strtoull(text, &end, 10);
    if (end == nullptr || *end != '\0') {
        std::fprintf(stderr, "GT_FIXED_CLOCK: not a number of unix seconds: %s\n", text);
        std::fflush(stderr);
        std::_Exit(2);
    }
    return value;
}

}  // namespace gt
