// The time of the console, which starts on the first of October of 2009 (the month of the game) so that a run can be repeated, and the date of the
// computer, or GT_FIXED_CLOCK (guest_clock.hpp), for who asks the C library.
#include "guest_clock.hpp"
#include "platform/answers.hpp"
#include "platform/console.hpp"

#include <chrono>
#include <optional>

namespace gt {
namespace {

using host::memory;
using host::store;
using host::u64;

constexpr s32 kBadPointer = static_cast<s32>(0x80000103u);

// A date as a number: the microseconds since the first of January of the year 1, in Greenwich.
constexpr std::chrono::sys_days kFirstDay{std::chrono::year{1} / 1 / 1};
constexpr std::chrono::sys_days kStart{std::chrono::year{2009} / 10 / 1};

u64 ticks_now() { return static_cast<u64>(std::chrono::microseconds(kStart - kFirstDay).count()) + host::microseconds(); }

struct Date {
    u16 year{}, month{}, day{}, hour{}, minute{}, second{};
    u32 microsecond{};
};
static_assert(sizeof(Date) == 16u);

Date date_of(u64 ticks) {
    const std::chrono::sys_time<std::chrono::microseconds> moment = kFirstDay + std::chrono::microseconds(ticks);
    const auto midnight = std::chrono::floor<std::chrono::days>(moment);
    const std::chrono::year_month_day day{midnight};
    const std::chrono::hh_mm_ss time{moment - midnight};
    const auto small = [](auto value) { return static_cast<u16>(value); };
    return {small(static_cast<int>(day.year())), small(static_cast<unsigned>(day.month())), small(static_cast<unsigned>(day.day())), small(time.hours().count()),
            small(time.minutes().count()), small(time.seconds().count()), static_cast<u32>(time.subseconds().count())};
}

u64 microseconds_since_1970() {
    static const std::optional<u64> fixed = fixed_clock_from_env();
    const auto computer = std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::system_clock::now().time_since_epoch());
    return guest_unix_microseconds(fixed, host::microseconds(), static_cast<u64>(computer.count()));
}

}  // namespace

u32 host::get_system_time_low() { return static_cast<u32>(microseconds()); }
host::u64 host::get_system_time_wide() { return microseconds(); }
u32 host::libc_clock() { return static_cast<u32>(microseconds()); }

s32 host::libc_time(u32 time) {
    const auto seconds = static_cast<u32>(microseconds_since_1970() / 1'000'000u);
    if (time != 0u && memory().contains(time, 4u)) memory().store32(time, seconds);
    return static_cast<s32>(seconds);
}

s32 host::libc_gettimeofday(u32 time, u32 zone) {
    const u64 now = microseconds_since_1970();
    if (time != 0u && memory().contains(time, 8u)) store64(time, static_cast<u32>(now / 1'000'000u) | now % 1'000'000u << 32);
    if (zone != 0u && memory().contains(zone, 8u)) store64(zone, 0u);
    return 0;
}

host::u64 host::rtc_get_accumulative_time() { return ticks_now(); }

s32 host::rtc_get_current_tick(u32 tick) {
    if (!memory().contains(tick, 8u)) return kBadPointer;
    store64(tick, ticks_now());
    return 0;
}

s32 host::rtc_convert_utc_to_local_time(u32 utc, u32 local) {
    if (!memory().contains(utc, 8u) || !memory().contains(local, 8u)) return kBadPointer;
    store64(local, load64(utc));
    return 0;
}

s32 host::rtc_set_tick(u32 date, u32 tick) {
    if (!memory().contains(date, sizeof(Date)) || !memory().contains(tick, 8u)) return kBadPointer;
    store(date, date_of(load64(tick)));
    return 0;
}

s32 host::rtc_get_current_clock_local_time(u32 date) {
    if (!memory().contains(date, sizeof(Date))) return kBadPointer;
    store(date, date_of(ticks_now()));
    return 0;
}

// Accepted and never fired: what the game wants it for (0x08B2E964) has not been missed.
s32 host::set_alarm(u32, u32, u32) { return new_number(); }
s32 host::cancel_alarm(s32) { return 0; }

}  // namespace gt
