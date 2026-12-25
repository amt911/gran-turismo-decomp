// Structured rewrites of functions from 08AE006C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AE006C {

using namespace gt::game::structured;

// Formats the message at 0x08B373EC into the frame buffer with format (a0) and the variadic arguments a2..t3 plus f12,
// then 0x08ADFC5C clamps a1 to [-0x80, 0x80] and 0x08AE1280 is called with the buffer, its result, the message and f12.
void func_08AE1418(Runtime &rt, AllegrexContext &ctx) {
    const u32 format = argument(ctx, 0);
    const u32 amount = argument(ctx, 1);
    const u32 extra2 = argument(ctx, 2);
    const u32 extra3 = argument(ctx, 3);
    const u32 extra4 = argument(ctx, 4);
    const u32 extra5 = argument(ctx, 5);
    const u32 extra6 = argument(ctx, 6);
    const u32 extra7 = argument(ctx, 7);
    const float value = float_argument(ctx, 0);
    GuestFrame frame(ctx, 0x440u);
    const u32 buffer = frame.at(0u);
    const u32 message = frame.at(0x428u);
    put(rt, message, extra2);
    put(rt, message + 4u, extra3);
    put(rt, message + 8u, extra4);
    put(rt, message + 12u, extra5);
    put(rt, message + 16u, extra6);
    put(rt, message + 20u, extra7);
    call(rt, ctx, 0x08B373ECu, {buffer, format, message, extra3}, {value});
    const s32 signed_amount = signed_of(amount);
    const u32 clamped = static_cast<u32>(signed_amount < -0x80 ? -0x80 : (signed_amount < 0x80 ? signed_amount : 0x80));
    const u32 result = call(rt, ctx, 0x08ADFC5Cu, {clamped, format, message, extra3});
    call(rt, ctx, 0x08AE1280u, {buffer, result, message, extra3}, {value});
}

// Formats the message at 0x08B373EC into the frame buffer with format (a0) and the variadic arguments a1..t3, then calls
// 0x08AE1280 with the buffer, the volume (f12) clamped and scaled to an integer, the message and f13.
void func_08AE1498(Runtime &rt, AllegrexContext &ctx) {
    const u32 format = argument(ctx, 0);
    const u32 extra1 = argument(ctx, 1);
    const u32 extra2 = argument(ctx, 2);
    const u32 extra3 = argument(ctx, 3);
    const u32 extra4 = argument(ctx, 4);
    const u32 extra5 = argument(ctx, 5);
    const u32 extra6 = argument(ctx, 6);
    const u32 extra7 = argument(ctx, 7);
    const float volume = float_argument(ctx, 0);
    const float value = float_argument(ctx, 1);
    GuestFrame frame(ctx, 0x440u);
    const u32 buffer = frame.at(0u);
    const u32 message = frame.at(0x424u);
    put(rt, message, extra1);
    put(rt, message + 4u, extra2);
    put(rt, message + 8u, extra3);
    put(rt, message + 12u, extra4);
    put(rt, message + 16u, extra5);
    put(rt, message + 20u, extra6);
    put(rt, message + 24u, extra7);
    call(rt, ctx, 0x08B373ECu, {buffer, format, message});
    const float lowest = float_at(rt, 0x08CB60DCu);
    float level = lowest;
    if (volume < lowest) {
        const float other = float_at(rt, 0x08CB60E0u);
        level = volume < other ? other : volume;
    }
    const float scaled = level * float_at(rt, 0x08CB60E4u);
    give_float(ctx, scaled);
    const u32 truncated = static_cast<u32>(gt::trunc_word(scaled));
    call(rt, ctx, 0x08AE1280u, {buffer, truncated, message}, {value});
}

// Looks up the record (36 bytes each) at table 0x08D40930 index (a0) in the range word(+0x28); when its +0xC has bit 0 set
// the record is returned. Otherwise, with a1 != 0 and bit 1 of 0x08CDFB3C set, the error is logged; v0 is 0.
void func_08AE2C98(Runtime &rt, AllegrexContext &ctx) {
    const s32 index = signed_of(argument(ctx, 0));
    const u32 complain = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 table = 0x08D40930u;
    if (index >= 0) {
        const s32 last = signed_of(word(rt, table + 0x28u) - 1u);
        if (!(last < index)) {
            const u32 record = word(rt, table + 0x24u) + static_cast<u32>(index) * 36u;
            if ((word(rt, record + 0xCu) & 1u) != 0u) {
                give(ctx, record);
                return;
            }
        }
    }
    if (complain != 0u && (word(rt, 0x08CDFB3Cu) & 2u) != 0u) {
        call(rt, ctx, 0x08AD83B8u, {word(rt, 0x08CDFB44u), 0x08C9145Cu, 0xC3u, 0x08C91468u});
    }
    give(ctx, 0u);
}

// Returns the unsigned byte at (0x08ADA9A0's result for the signed half at object +0x1C) + offset (a1).
void func_08AE30E0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 offset = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 base = call(rt, ctx, 0x08ADA9A0u, {static_cast<u32>(s16_at(rt, object + 0x1Cu))});
    give(ctx, u8_at(rt, base + offset));
}

// Reads one byte through 0x08ADACC8 into a one-byte stack buffer for the signed half at object +0x1C, and returns it.
void func_08AE3110(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 buffer = frame.at(0u);
    put8(rt, buffer, 0u);
    call(rt, ctx, 0x08ADACC8u, {static_cast<u32>(s16_at(rt, object + 0x1Cu)), buffer, 1u});
    give(ctx, u8_at(rt, buffer));
}

// Calls 0x08AE4120 on self with f12 = the float at 0x08CB6128 and adds its result to the word at self +0x4C.
void func_08AE4144(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 result = call(rt, ctx, 0x08AE4120u, {self}, {float_at(rt, 0x08CB6128u)});
    put(rt, self + 0x4Cu, word(rt, self + 0x4Cu) + result);
}

// a0 = the object, a1-a3 and t0-t3 = the values of a message: a 1 goes at message +0, the signed half at word(+0x24) +0
// goes at +8 and the register arguments a1, a2, a3, t0, t1, t2, t3 fill +4, 0xC, 0x10, 0x14, 0x18, 0x1C, 0x20; then
// 0x08AE85E8 is called with the signed half at object +0x1A and the message.
void func_08AE44C8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 extra1 = argument(ctx, 1);
    const u32 extra2 = argument(ctx, 2);
    const u32 extra3 = argument(ctx, 3);
    const u32 extra4 = argument(ctx, 4);
    const u32 extra5 = argument(ctx, 5);
    const u32 extra6 = argument(ctx, 6);
    const u32 extra7 = argument(ctx, 7);
    GuestFrame frame(ctx, 0x50u);
    const u32 message = frame.at(0u);
    const u32 kind = static_cast<u32>(s16_at(rt, word(rt, object + 0x24u)));
    put(rt, message, 1u);
    put(rt, message + 4u, extra1);
    put(rt, message + 8u, kind);
    put(rt, message + 0xCu, extra2);
    put(rt, message + 0x10u, extra3);
    put(rt, message + 0x14u, extra4);
    put(rt, message + 0x18u, extra5);
    put(rt, message + 0x1Cu, extra6);
    put(rt, message + 0x20u, extra7);
    call(rt, ctx, 0x08AE85E8u, {static_cast<u32>(s16_at(rt, object + 0x1Au)), message});
}

} // namespace st_08AE006C
} // namespace gt::game

GT_DECOMP(0x08AE1418u, gt::game::st_08AE006C::func_08AE1418, gt::ReturnKind::Word);
GT_DECOMP(0x08AE1498u, gt::game::st_08AE006C::func_08AE1498, gt::ReturnKind::Word);
GT_DECOMP(0x08AE2C98u, gt::game::st_08AE006C::func_08AE2C98, gt::ReturnKind::Word);
GT_DECOMP(0x08AE30E0u, gt::game::st_08AE006C::func_08AE30E0, gt::ReturnKind::Word);
GT_DECOMP(0x08AE3110u, gt::game::st_08AE006C::func_08AE3110, gt::ReturnKind::Word);
GT_DECOMP(0x08AE4144u, gt::game::st_08AE006C::func_08AE4144, gt::ReturnKind::Word);
GT_DECOMP(0x08AE44C8u, gt::game::st_08AE006C::func_08AE44C8, gt::ReturnKind::Word);
