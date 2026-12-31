// The console itself: power, USB, headphones, language of its menu. Generated from config/platform.tsv (tools/platform_names.py).
#pragma once

#include "gt/game/typed.hpp"
#include "platform/answers.hpp"

namespace gt::platform {
using namespace game::structured;

namespace stub {
inline constexpr u32 hprm_is_headphone_exist = 0x08C7AC58u;
inline constexpr u32 impose_set_language_mode = 0x08C7AC60u;
inline constexpr u32 power_register_callback = 0x08C7AF60u;
inline constexpr u32 power_unregister_callback = 0x08C7AF68u;
inline constexpr u32 power_set_clock_frequency = 0x08C7AF70u;
inline constexpr u32 power_get_cpu_clock_frequency_int = 0x08C7AF78u;
inline constexpr u32 power_tick = 0x08C7B0F8u;
inline constexpr u32 usb_activate = 0x08C7B148u;
inline constexpr u32 usb_start = 0x08C7B150u;
inline constexpr u32 usb_stop = 0x08C7B158u;
inline constexpr u32 usb_deactivate = 0x08C7B160u;
}  // namespace stub

// sceHprmIsHeadphoneExist
inline u32 hprm_is_headphone_exist(Game &game) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::hprm_is_headphone_exist, &host::hprm_is_headphone_exist);
    return call_address(game, stub::hprm_is_headphone_exist, {}).v0;
}

// sceImposeSetLanguageMode
inline s32 impose_set_language_mode(Game &game, s32 language, s32 buttons) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::impose_set_language_mode, &host::impose_set_language_mode, language, buttons);
    return signed_of(call_address(game, stub::impose_set_language_mode, {static_cast<u32>(language), static_cast<u32>(buttons)}).v0);
}

// scePowerRegisterCallback
inline s32 power_register_callback(Game &game, s32 slot, s32 callback) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::power_register_callback, &host::power_register_callback, slot, callback);
    return signed_of(call_address(game, stub::power_register_callback, {static_cast<u32>(slot), static_cast<u32>(callback)}).v0);
}

// scePowerUnregisterCallback
inline s32 power_unregister_callback(Game &game, s32 slot) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::power_unregister_callback, &host::power_unregister_callback, slot);
    return signed_of(call_address(game, stub::power_unregister_callback, {static_cast<u32>(slot)}).v0);
}

// scePowerSetClockFrequency350 (the table of PPSSPP v1.19.3)
inline s32 power_set_clock_frequency(Game &game, u32 pll, u32 cpu, u32 bus) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::power_set_clock_frequency, &host::power_set_clock_frequency, pll, cpu, bus);
    return signed_of(call_address(game, stub::power_set_clock_frequency, {pll, cpu, bus}).v0);
}

// scePowerGetCpuClockFrequencyInt
inline s32 power_get_cpu_clock_frequency_int(Game &game) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::power_get_cpu_clock_frequency_int, &host::power_get_cpu_clock_frequency_int);
    return signed_of(call_address(game, stub::power_get_cpu_clock_frequency_int, {}).v0);
}

// sceKernelPowerTick
inline s32 power_tick(Game &game, s32 type) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::power_tick, &host::power_tick, type);
    return signed_of(call_address(game, stub::power_tick, {static_cast<u32>(type)}).v0);
}

// sceUsbActivate
inline s32 usb_activate(Game &game, u32 product) { return signed_of(call_address(game, stub::usb_activate, {product}).v0); }

// sceUsbStart
inline s32 usb_start(Game &game, u32 driver, u32 argument_bytes, u32 argument) {
    return signed_of(call_address(game, stub::usb_start, {driver, argument_bytes, argument}).v0);
}

// sceUsbStop
inline s32 usb_stop(Game &game, u32 driver, u32 argument_bytes, u32 argument) {
    return signed_of(call_address(game, stub::usb_stop, {driver, argument_bytes, argument}).v0);
}

// sceUsbDeactivate
inline s32 usb_deactivate(Game &game, u32 product) { return signed_of(call_address(game, stub::usb_deactivate, {product}).v0); }

}  // namespace gt::platform
