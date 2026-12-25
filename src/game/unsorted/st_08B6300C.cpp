// Structured rewrites of functions from 08B6300C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B6300C {

using namespace gt::game::structured;

// __pbase_type_info::__do_catch-like: a0 = this type, a1 = the thrown type, a2 = the thrown object pointer (in/out). Dereferences the
// pointer when the thrown type answers slot 8, asks this type through slot 0x10, and on success stores the adjusted pointer; returns 1 or 0.
void func_08B639D8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 thrown_type = argument(ctx, 1);
    const u32 object_slot = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    const u32 local = frame.at(0u);
    const u32 value = word(rt, object_slot);
    put(rt, local, value);
    if (call_virtual(rt, ctx, thrown_type, 8u, {thrown_type, value, object_slot}) != 0u) put(rt, local, word(rt, word(rt, local)));
    if (call_virtual(rt, ctx, self, 0x10u, {self, thrown_type, local, 1u}) == 0u) {
        give(ctx, 0u);
        return;
    }
    put(rt, object_slot, word(rt, local));
    give(ctx, 1u);
}

// One-time initialisation guarded by the byte at 0x08D721C4 (+1 counts the threads that entered): the first one runs 0x08B641D0, the others
// wait for the flag. Then tail-calls 0x08C7AAC8(handle at 0x08D721B8, 1, 0). No arguments.
void func_08B64260(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 flag = 0x08D721C4u;
    {
        GuestFrame frame(ctx, 0x10u);
        if (s8_at(rt, flag) == 0) {
            const u32 caller = call(rt, ctx, 0x08C7A888u);
            const s32 entered = static_cast<s8>(u8_at(rt, flag + 1u) + 1u);
            put8(rt, flag + 1u, static_cast<u32>(entered));
            give(ctx, flag);
            call(rt, ctx, 0x08C7A8A8u, {caller});
            if (entered == 1) {
                call(rt, ctx, 0x08B641D0u);
                put8(rt, flag, static_cast<u32>(entered));
            } else {
                while (s8_at(rt, flag) == 0) {
                    give(ctx, 0x08D70000u);
                    call(rt, ctx, 0x08C7A988u, {100u});
                }
            }
        }
        give(ctx, 0x08D70000u);
    }
    tail_call(ctx, 0x08C7AAC8u, {word(rt, 0x08D721B8u), 1u, 0u});
}

// truncf: f12 rounded toward zero by masking the fraction bits below the binary point.
void func_08B66684(Runtime &rt, AllegrexContext &ctx) {
    const float value = float_argument(ctx, 0);
    const u32 bits = bits_of(value);
    const s32 exponent = static_cast<s32>(bit_field(bits, 23u, 8u)) - 127;
    const u32 sign = bits & 0x80000000u;
    if (exponent < 23) {
        if (exponent < 0) {
            give_float(ctx, float_of(sign));
            return;
        }
        const u32 fraction = 0x7FFFFFu >> (static_cast<u32>(exponent) & 31u);
        give_float(ctx, float_of((bits & ~fraction) | sign));
        return;
    }
    // never true with an 8-bit exponent; kept as the original has it
    give_float(ctx, exponent == 0xFF ? value + value : value);
}

// a0:a1 = a 64-bit request. Returns the 64-bit value of 0x08B67E04, replaced by the answer of a request record run through 0x08B6E524
// when the mode at 0x08C96698 is set and the time left is positive; failures and the record's error go to the errno of 0x08B77D40.
void func_08B666E8(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0);
    const u32 second = argument(ctx, 1);
    GuestFrame frame(ctx, 0x50u);
    const u64 initial = call_wide(rt, ctx, 0x08B67E04u, {first, second});
    u32 low = static_cast<u32>(initial);
    u32 high = static_cast<u32>(initial >> 32);
    const s32 mode = s32_at(rt, 0x08C96698u);
    if (mode != -1 && call(rt, ctx, 0x08B6E4FCu, {first, second}) == 0u) {
        const u64 next = call_wide(rt, ctx, 0x08B6E268u, {first, second});
        const u32 limit_low = word(rt, 0x08CB65D8u), limit_high = word(rt, 0x08CB65DCu);
        const u32 compared = call(rt, ctx, 0x08B71A90u,
                                  {static_cast<u32>(next), static_cast<u32>(next >> 32), limit_low, limit_high});
        if (signed_of(compared) > 0) {
            put(rt, frame.at(0u), 1u);
            put(rt, frame.at(4u), 0x08CB5E30u);
            put(rt, frame.at(8u), first);
            put(rt, frame.at(0xCu), second);
            put(rt, frame.at(0x20u), 0u);
            put(rt, frame.at(0x10u), first);
            put(rt, frame.at(0x14u), second);
            put(rt, frame.at(0x18u), 0u);
            put(rt, frame.at(0x1Cu), 0u);
            if (mode == 2 || call(rt, ctx, 0x08B6E524u, {frame.at(0u)}) == 0u) {
                const u32 error_slot = call(rt, ctx, 0x08B77D40u);
                put(rt, error_slot, 0x21u);
            }
            if (word(rt, frame.at(0x20u)) != 0u) {
                const u32 error_slot = call(rt, ctx, 0x08B77D40u);
                put(rt, error_slot, word(rt, frame.at(0x20u)));
            }
            low = word(rt, frame.at(0x18u));
            high = word(rt, frame.at(0x1Cu));
        }
    }
    give_pair(ctx, low, high);
}

} // namespace st_08B6300C
} // namespace gt::game

GT_DECOMP(0x08B639D8u, gt::game::st_08B6300C::func_08B639D8, gt::ReturnKind::Word);
GT_DECOMP(0x08B64260u, gt::game::st_08B6300C::func_08B64260, gt::ReturnKind::Word);
GT_DECOMP(0x08B66684u, gt::game::st_08B6300C::func_08B66684, gt::ReturnKind::Float);
GT_DECOMP(0x08B666E8u, gt::game::st_08B6300C::func_08B666E8, gt::ReturnKind::DoubleWord);
