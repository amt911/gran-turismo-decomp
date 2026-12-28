// The time of day, the time since the start, alarms. Generated from config/platform.tsv (tools/platform_names.py).
#pragma once

#include "gt/game/typed.hpp"
#include "platform/answers.hpp"

namespace gt::platform {
using namespace game::structured;

namespace stub {
inline constexpr u32 get_system_time_low = 0x08C7A9F8u;
inline constexpr u32 set_alarm = 0x08C7AA48u;
inline constexpr u32 cancel_alarm = 0x08C7AA60u;
inline constexpr u32 get_system_time_wide = 0x08C7AA78u;
inline constexpr u32 libc_gettimeofday = 0x08C7AB00u;
inline constexpr u32 libc_clock = 0x08C7AB08u;
inline constexpr u32 libc_time = 0x08C7AB10u;
inline constexpr u32 rtc_get_accumulative_time = 0x08C7AFF8u;
inline constexpr u32 rtc_convert_utc_to_local_time = 0x08C7B000u;
inline constexpr u32 rtc_get_current_tick = 0x08C7B008u;
inline constexpr u32 rtc_set_tick = 0x08C7B010u;
inline constexpr u32 rtc_get_current_clock_local_time = 0x08C7B018u;
}  // namespace stub

// sceKernelGetSystemTimeLow
inline u32 get_system_time_low(Game &game) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::get_system_time_low, &host::get_system_time_low);
    return call_address(game, stub::get_system_time_low, {}).v0;
}

// sceKernelSetAlarm
inline s32 set_alarm(Game &game, u32 microseconds, u32 handler, u32 argument) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::set_alarm, &host::set_alarm, microseconds, handler, argument);
    return signed_of(call_address(game, stub::set_alarm, {microseconds, handler, argument}).v0);
}

// sceKernelCancelAlarm
inline s32 cancel_alarm(Game &game, s32 alarm) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::cancel_alarm, &host::cancel_alarm, alarm);
    return signed_of(call_address(game, stub::cancel_alarm, {static_cast<u32>(alarm)}).v0);
}

// sceKernelGetSystemTimeWide
inline u64 get_system_time_wide(Game &game) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::get_system_time_wide, &host::get_system_time_wide);
    const GuestResult result = call_address(game, stub::get_system_time_wide, {});
    return pair(result.v0, result.v1);
}

// sceKernelLibcGettimeofday
inline s32 libc_gettimeofday(Game &game, u32 time, u32 zone) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::libc_gettimeofday, &host::libc_gettimeofday, time, zone);
    return signed_of(call_address(game, stub::libc_gettimeofday, {time, zone}).v0);
}

// sceKernelLibcClock
inline u32 libc_clock(Game &game) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::libc_clock, &host::libc_clock);
    return call_address(game, stub::libc_clock, {}).v0;
}

// sceKernelLibcTime
inline s32 libc_time(Game &game, u32 time) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::libc_time, &host::libc_time, time);
    return signed_of(call_address(game, stub::libc_time, {time}).v0);
}

// sceRtcGetAccumulativeTime
inline u64 rtc_get_accumulative_time(Game &game) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::rtc_get_accumulative_time, &host::rtc_get_accumulative_time);
    const GuestResult result = call_address(game, stub::rtc_get_accumulative_time, {});
    return pair(result.v0, result.v1);
}

// sceRtcConvertUtcToLocalTime
inline s32 rtc_convert_utc_to_local_time(Game &game, u32 utc, u32 local) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::rtc_convert_utc_to_local_time, &host::rtc_convert_utc_to_local_time, utc, local);
    return signed_of(call_address(game, stub::rtc_convert_utc_to_local_time, {utc, local}).v0);
}

// sceRtcGetCurrentTick
inline s32 rtc_get_current_tick(Game &game, u32 tick) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::rtc_get_current_tick, &host::rtc_get_current_tick, tick);
    return signed_of(call_address(game, stub::rtc_get_current_tick, {tick}).v0);
}

// sceRtcSetTick
inline s32 rtc_set_tick(Game &game, u32 date, u32 tick) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::rtc_set_tick, &host::rtc_set_tick, date, tick);
    return signed_of(call_address(game, stub::rtc_set_tick, {date, tick}).v0);
}

// sceRtcGetCurrentClockLocalTime
inline s32 rtc_get_current_clock_local_time(Game &game, u32 date) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::rtc_get_current_clock_local_time, &host::rtc_get_current_clock_local_time, date);
    return signed_of(call_address(game, stub::rtc_get_current_clock_local_time, {date}).v0);
}

}  // namespace gt::platform
