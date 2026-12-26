// Structured rewrites of functions from 08AE006C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Formats the message at 0x08B373EC into the frame buffer with format (a0) and the variadic arguments a2..t3 plus f12,
// then 0x08ADFC5C clamps a1 to [-0x80, 0x80] and 0x08AE1280 is called with the buffer, its result, the message and f12.
GT_FUNCTION(0x08AE1418u, func_08AE1418, Void,
            (Game &game, u32 format, u32 amount, u32 extra2, u32 extra3, u32 extra4, u32 extra5, u32 extra6, u32 extra7, float value)) {
    Frame frame(game, 0x440u);
    const u32 buffer = frame.at(0u);
    const u32 message = frame.at(0x428u);
    put(game, message, extra2);
    put(game, message + 4u, extra3);
    put(game, message + 8u, extra4);
    put(game, message + 12u, extra5);
    put(game, message + 16u, extra6);
    put(game, message + 20u, extra7);
    gt_libc_vsprintf(game, buffer, format, message);
    const s32 signed_amount = signed_of(amount);
    const u32 clamped = static_cast<u32>(signed_amount < -0x80 ? -0x80 : (signed_amount < 0x80 ? signed_amount : 0x80));
    const u32 result = func_08ADFC5C(game, clamped);
    func_08AE1280(game, buffer, result, value);
}

// Formats the message at 0x08B373EC into the frame buffer with format (a0) and the variadic arguments a1..t3, then calls
// 0x08AE1280 with the buffer, the volume (f12) clamped and scaled to an integer, the message and f13.
GT_FUNCTION(0x08AE1498u, func_08AE1498, Void,
            (Game &game, u32 format, u32 extra1, u32 extra2, u32 extra3, u32 extra4, u32 extra5, u32 extra6, u32 extra7, float volume, float value)) {
    Frame frame(game, 0x440u);
    const u32 buffer = frame.at(0u);
    const u32 message = frame.at(0x424u);
    put(game, message, extra1);
    put(game, message + 4u, extra2);
    put(game, message + 8u, extra3);
    put(game, message + 12u, extra4);
    put(game, message + 16u, extra5);
    put(game, message + 20u, extra6);
    put(game, message + 24u, extra7);
    gt_libc_vsprintf(game, buffer, format, message);
    const float lowest = float_at(game, 0x08CB60DCu);
    float level = lowest;
    if (volume < lowest) {
        const float other = float_at(game, 0x08CB60E0u);
        level = volume < other ? other : volume;
    }
    const float scaled = level * float_at(game, 0x08CB60E4u);
    const u32 truncated = static_cast<u32>(gt::trunc_word(scaled));
    func_08AE1280(game, buffer, truncated, value);
}

// Looks up the record (36 bytes each) at table 0x08D40930 index (a0) in the range word(+0x28); when its +0xC has bit 0 set
// the record is returned. Otherwise, with a1 != 0 and bit 1 of 0x08CDFB3C set, the error is logged; v0 is 0.
GT_FUNCTION(0x08AE2C98u, func_08AE2C98, Word, (Game &game, s32 index, u32 complain)) {
    Frame frame(game, 0x10u);
    const u32 table = 0x08D40930u;
    if (index >= 0) {
        const s32 last = signed_of(word(game, table + 0x28u) - 1u);
        if (!(last < index)) {
            const u32 record = word(game, table + 0x24u) + static_cast<u32>(index) * 36u;
            if ((word(game, record + 0xCu) & 1u) != 0u) {
                return record;
            }
        }
    }
    if (complain != 0u && (word(game, 0x08CDFB3Cu) & 2u) != 0u) {
        func_08AD83B8(game, word(game, 0x08CDFB44u), 0x08C9145Cu, 0xC3u, 0x08C91468u);
    }
    return 0u;
}

// Returns the unsigned byte at (0x08ADA9A0's result for the signed half at object +0x1C) + offset (a1).
GT_FUNCTION(0x08AE30E0u, func_08AE30E0, Word, (Game &game, u32 object, u32 offset, u32, u32, u32, u32, u32, u32)) {
    Frame frame(game, 0x10u);
    const u32 base = func_08ADA9A0(game, static_cast<u32>(s16_at(game, object + 0x1Cu)));
    return u8_at(game, base + offset);
}

// Reads one byte through 0x08ADACC8 into a one-byte stack buffer for the signed half at object +0x1C, and returns it.
GT_FUNCTION(0x08AE3110u, func_08AE3110, Word, (Game &game, u32 object, u32, u32, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7)) {
    Frame frame(game, 0x20u);
    const u32 buffer = frame.at(0u);
    put8(game, buffer, 0u);
    func_08ADACC8(game, static_cast<u32>(s16_at(game, object + 0x1Cu)), buffer, 1u, a3, a4, a5, a6, a7);
    return u8_at(game, buffer);
}

// Calls 0x08AE4120 on self with f12 = the float at 0x08CB6128 and adds its result to the word at self +0x4C.
GT_FUNCTION(0x08AE4144u, func_08AE4144, Void, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x10u);
    const u32 result = func_08AE4120(game, self, a1, float_at(game, 0x08CB6128u));
    put(game, self + 0x4Cu, word(game, self + 0x4Cu) + result);
}

// a0 = the object, a1-a3 and t0-t3 = the values of a message: a 1 goes at message +0, the signed half at word(+0x24) +0
// goes at +8 and the register arguments a1, a2, a3, t0, t1, t2, t3 fill +4, 0xC, 0x10, 0x14, 0x18, 0x1C, 0x20; then
// 0x08AE85E8 is called with the signed half at object +0x1A and the message.
GT_FUNCTION(0x08AE44C8u, func_08AE44C8, Void,
            (Game &game, u32 object, u32 extra1, u32 extra2, u32 extra3, u32 extra4, u32 extra5, u32 extra6, u32 extra7)) {
    Frame frame(game, 0x50u);
    const u32 message = frame.at(0u);
    const u32 kind = static_cast<u32>(s16_at(game, word(game, object + 0x24u)));
    put(game, message, 1u);
    put(game, message + 4u, extra1);
    put(game, message + 8u, kind);
    put(game, message + 0xCu, extra2);
    put(game, message + 0x10u, extra3);
    put(game, message + 0x14u, extra4);
    put(game, message + 0x18u, extra5);
    put(game, message + 0x1Cu, extra6);
    put(game, message + 0x20u, extra7);
    func_08AE85E8(game, static_cast<u32>(s16_at(game, object + 0x1Au)), message);
}

} // namespace gt::game
