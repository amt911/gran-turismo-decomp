// Structured rewrites of functions from 08B6300C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C96.hpp"
#include "gt/globals/08CB5.hpp"
#include "gt/globals/08CB6.hpp"
#include "gt/globals/08D72.hpp"
#include "gt/types/08B6.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/threads.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// __pbase_type_info::__do_catch-like: a0 = this type, a1 = the thrown type, a2 = the thrown object pointer (in/out). Dereferences the
// pointer when the thrown type answers slot 8, asks this type through slot 0x10, and on success stores the adjusted pointer; returns 1 or 0.
GT_FUNCTION(0x08B639D8u, can_catch_thrown_object, Word, (Game &game, u32 self, u32 thrown_type, Ptr<Object_08B639D8_2> object_slot)) {
    GT_FRAME(0x20u);
    const u32 local = frame.at(0u);
    const u32 value = object_slot->f0;
    put(game, local, value);
    if (call_virtual(game, thrown_type, 8u, {thrown_type, value, object_slot}).v0 != 0u) put(game, local, word(game, word(game, local)));
    if (call_virtual(game, self, 0x10u, {self, thrown_type, local, 1u}).v0 == 0u) {
        return 0u;
    }
    object_slot->f0 = word(game, local);
    return 1u;
}

// One-time initialisation guarded by the byte at 0x08D721C4 (+1 counts the threads that entered): the first one runs 0x08B641D0, the others
// wait for the flag. Then tail-calls platform::lock_mutex(handle at 0x08D721B8, 1, 0). No arguments.
GT_FUNCTION(0x08B64260u, lock_guard_mutex, Word, (Game &game)) {
    constexpr Ptr<Object_08B64260_flag> flag = &g_mutex_lock_flag;
    {
        GT_FRAME(0x10u);
        if (flag->f0 == 0) {
            const u32 caller = platform::cpu_suspend_intr(game);
            const s32 entered = static_cast<s8>(flag->lock_count + 1u);
            flag->lock_count = static_cast<u32>(entered);
            platform::cpu_resume_intr(game, caller);
            if (entered == 1) {
                create_listed_mutex(game);
                flag->f0 = static_cast<u32>(entered);
            } else {
                while (flag->f0 == 0) {
                    platform::delay_thread(game, 100u);
                }
            }
        }
    }
    return platform::lock_mutex(game, g_listed_mutex, 1, 0u);
}

// truncf: f12 rounded toward zero by masking the fraction bits below the binary point.
GT_FUNCTION(0x08B66684u, truncate_float_2, Float, (Game &, float value)) {
    const u32 bits = bits_of(value);
    const s32 exponent = static_cast<s32>(bit_field(bits, 23u, 8u)) - 127;
    const u32 sign = bits & 0x80000000u;
    if (exponent < 23) {
        if (exponent < 0) {
            return float_of(sign);
        }
        const u32 fraction = 0x7FFFFFu >> (static_cast<u32>(exponent) & 31u);
        return float_of((bits & ~fraction) | sign);
    }
    // never true with an 8-bit exponent; kept as the original has it
    return exponent == 0xFF ? value + value : value;
}

// a0:a1 = a 64-bit request. Returns the 64-bit value of 0x08B67E04, replaced by the answer of a request record run through 0x08B6E524
// when the mode at 0x08C96698 is set and the time left is positive; failures and the record's error go to the errno of 0x08B77D40.
GT_FUNCTION(0x08B666E8u, compute_arcsine_checked_2, DoubleWord, (Game &game, u32 first, u32 second)) {
    GT_FRAME(0x50u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    GT_LOCAL(u32, local_10, 0x10u);
    GT_LOCAL(u32, local_14, 0x14u);
    GT_LOCAL(u32, local_18, 0x18u);
    GT_LOCAL(u32, local_1C, 0x1Cu);
    GT_LOCAL(u32, local_20, 0x20u);
    const u64 initial = compute_double_arcsine(game, first, second);
    u32 low = static_cast<u32>(initial);
    u32 high = static_cast<u32>(initial >> 32);
    const s32 mode = s32_at(game, &g_math_mode);
    if (mode != -1 && is_double_nan(game, first, second) == 0u) {
        const u64 next = func_08B6E268(game, first, second);
        const u32 limit_low = g_arcsine_limit_low;
        const u32 limit_high = g_arcsine_limit_high;
        const u32 compared = compare_doubles(game, static_cast<u32>(next), static_cast<u32>(next >> 32), limit_low, limit_high);
        if (signed_of(compared) > 0) {
            local_0 = 1u;
            local_4 = text_08CB5E30;
            local_8 = first;
            local_C = second;
            local_20 = 0u;
            local_10 = first;
            local_14 = second;
            local_18 = 0u;
            local_1C = 0u;
            if (mode == 2 || func_08B6E524(game) == 0u) {
                const Ptr<u32> error_slot = get_thread_record(game);
                *error_slot = 0x21u;
            }
            if (local_20 != 0u) {
                const Ptr<u32> error_slot = get_thread_record(game);
                *error_slot = local_20;
            }
            low = local_18;
            high = local_1C;
        }
    }
    return pair(low, high);
}

} // namespace gt::game
