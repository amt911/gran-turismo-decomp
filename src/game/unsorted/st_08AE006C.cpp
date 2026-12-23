// Structured rewrites of functions from 08AE006C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AE006C {

using namespace gt::game::structured;

// Finds the object for (owner, 0x08C9114C) and sets its signed 16-bit fields +0x24/+0x26 to x/y clamped to [-0x1000, 0x1000];
// when either differs, the object is refreshed with 0x08ADDF88(object, 1). v0 is 0x1000 when no object was found.
void func_08AE006C(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    const s32 x = signed_of(argument(ctx, 1));
    const s32 y = signed_of(argument(ctx, 2));
    GuestFrame frame(ctx, 0x10u);
    const u32 object = call(rt, ctx, 0x08ADDCD4u, {owner, 0x08C9114Cu});
    give(ctx, 0x1000u);
    if (object == 0u) return;
    const u32 clamped_x = static_cast<u32>(x < -0x1000 ? -0x1000 : (x < 0x1000 ? x : 0x1000));
    const u32 clamped_y = static_cast<u32>(y < -0x1000 ? -0x1000 : (y < 0x1000 ? y : 0x1000));
    if (s16_at(rt, object + 0x24u) != signed_of(clamped_x) || s16_at(rt, object + 0x26u) != signed_of(clamped_y)) {
        put16(rt, object + 0x24u, clamped_x);
        put16(rt, object + 0x26u, clamped_y);
        call(rt, ctx, 0x08ADDF88u, {object, 1u});
    }
}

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

// Takes the node 0x08AE2C98 returns (a1 = 0); when there is one, 0x08AE3BE8 runs on (self, 0x08CDFC6C), the node is unlinked
// from its ring when alone (links at +0/+4), its +0xC is cleared and it is linked into the ring headed by 0x08D40944.
// v0 is the node (0 when there is none).
void func_08AE2FE8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 node = call(rt, ctx, 0x08AE2C98u, {self, 0u});
    if (node == 0u) return;
    call(rt, ctx, 0x08AE3BE8u, {self, 0x08CDFC6Cu});
    const u32 next = word(rt, node);
    put(rt, node + 0xCu, 0u);
    if (next != node) {
        const u32 after = word(rt, node + 4u);
        put(rt, next + 4u, after);
        put(rt, node + 4u, node);
        put(rt, after, next);
        put(rt, node, node);
    }
    const u32 head = word(rt, 0x08D40944u);
    put(rt, node + 4u, 0x08D40944u);
    put(rt, head + 4u, node);
    const u32 link = word(rt, node + 4u);
    put(rt, node, head);
    put(rt, link, node);
    give(ctx, node);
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

// Object in a0: counter at +0x6C, flag byte at +0x5A, entry at +0x10 whose +0x10 is a slot list. A negative counter is an
// error (logged when bit 0 of 0x08CDFB3C is set, result 1); the flag byte just decrements the counter. Otherwise the slot
// list index (signed half at +0xEA) and limit (+0xEC) decide whether a slot is taken: the share at +0xF0 scaled by
// 0x08CB6124 is subtracted from +0x4C and bit 0x100 is set on entry +0xC; then the byte at +0x70 of the counter cell is
// used to pick word(+0x74 + counter*4) into +0x48 or decrement the counter. Returns 1 or 0 in v0.
void func_08AE3708(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 counter = word(rt, self + 0x6Cu);
    if (signed_of(counter) < 0) {
        if ((word(rt, 0x08CDFB3Cu) & 1u) != 0u) {
            call(rt, ctx, 0x08AD83B8u, {word(rt, 0x08CDFB40u), 0x08C9145Cu, 0x275u, 0x08C91508u});
        }
        give(ctx, 1u);
        return;
    }
    if (s8_at(rt, self + 0x5Au) != 0) {
        put(rt, self + 0x6Cu, counter - 1u);
        give(ctx, 1u);
        return;
    }
    const u32 entry = word(rt, self + 0x10u);
    const u32 slots = word(rt, entry + 0x10u);
    const s32 index = s16_at(rt, slots + 0xEAu);
    bool slot = true;
    u32 cursor = counter;
    if (index >= 0) {
        const u32 answer = call(rt, ctx, 0x08AE1D20u, {static_cast<u32>(index), counter + self});
        const s32 limit = s32_at(rt, slots + 0xECu);
        slot = limit < signed_of(answer);
        if (slot) {
            const float share = float_at(rt, slots + 0xF0u) * float_at(rt, 0x08CB6124u);
            const u32 amount = static_cast<u32>(gt::trunc_word(share));
            put(rt, self + 0x4Cu, word(rt, self + 0x4Cu) - amount);
            put(rt, entry + 0xCu, word(rt, entry + 0xCu) | 0x100u);
            cursor = word(rt, self + 0x6Cu);
        }
    }
    if (!slot) {
        give(ctx, 0u);
        return;
    }
    const u32 cell = cursor + self;
    const u32 byte = u8_at(rt, cell + 0x70u);
    const s32 tag = signed_of(static_cast<u32>(static_cast<s8>(byte)));
    bool take = tag < 0;
    if (!take) {
        put8(rt, cell + 0x70u, byte - 1u);
        take = tag > 0;
    }
    if (take) {
        put(rt, self + 0x48u, word(rt, cursor * 4u + self + 0x74u));
    } else {
        put(rt, self + 0x6Cu, cursor - 1u);
    }
    give(ctx, 1u);
}

// Calls 0x08AE4120 on self with f12 = the float at 0x08CB6128 and adds its result to the word at self +0x4C.
void func_08AE4144(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 result = call(rt, ctx, 0x08AE4120u, {self}, {float_at(rt, 0x08CB6128u)});
    put(rt, self + 0x4Cu, word(rt, self + 0x4Cu) + result);
}

// a0 = the object, a1 = a code, a2 = a value; v0 = 1 on the error paths, else 0: code -1 sets the byte at +0x55 and
// answers 1; code -2 stores the value at +0x48 and a zero at +0x4C, answering 1. A code of 0 up to word(+0x44) - 1
// (signed) makes +0x48 = word(+0x40) + code and answers 0; any other code, and every negative one, is logged when bit 0
// of 0x08CDFB3C is set (0x08AD83B8(word(0x08CDFB40), 0x08C9145C, 0x484, 0x08C91538)) and answers 1.
void func_08AE417C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 code = argument(ctx, 1);
    const u32 value = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    if (code == 0xFFFFFFFFu) {
        put8(rt, object + 0x55u, 1u);
        give(ctx, 1u);
        return;
    }
    if (code == 0xFFFFFFFEu) {
        put(rt, object + 0x48u, value);
        put(rt, object + 0x4Cu, 0u);
        give(ctx, 1u);
        return;
    }
    if (signed_of(code) >= 0 && signed_of(code) <= signed_of(word(rt, object + 0x44u) - 1u)) {
        put(rt, object + 0x48u, word(rt, object + 0x40u) + code);
        give(ctx, 0u);
        return;
    }
    if ((word(rt, 0x08CDFB3Cu) & 1u) != 0u) {
        call(rt, ctx, 0x08AD83B8u,
             {word(rt, 0x08CDFB40u), 0x08C9145Cu, 0x484u, 0x08C91538u, argument(ctx, 4), argument(ctx, 5), argument(ctx, 6),
              argument(ctx, 7)});
    }
    give(ctx, 1u);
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

GT_DECOMP(0x08AE006Cu, gt::game::st_08AE006C::func_08AE006C, gt::ReturnKind::Word);
GT_DECOMP(0x08AE1418u, gt::game::st_08AE006C::func_08AE1418, gt::ReturnKind::Word);
GT_DECOMP(0x08AE1498u, gt::game::st_08AE006C::func_08AE1498, gt::ReturnKind::Word);
GT_DECOMP(0x08AE2C98u, gt::game::st_08AE006C::func_08AE2C98, gt::ReturnKind::Word);
GT_DECOMP(0x08AE2FE8u, gt::game::st_08AE006C::func_08AE2FE8, gt::ReturnKind::Word);
GT_DECOMP(0x08AE30E0u, gt::game::st_08AE006C::func_08AE30E0, gt::ReturnKind::Word);
GT_DECOMP(0x08AE3110u, gt::game::st_08AE006C::func_08AE3110, gt::ReturnKind::Word);
GT_DECOMP(0x08AE3708u, gt::game::st_08AE006C::func_08AE3708, gt::ReturnKind::Word);
GT_DECOMP(0x08AE4144u, gt::game::st_08AE006C::func_08AE4144, gt::ReturnKind::Word);
GT_DECOMP(0x08AE417Cu, gt::game::st_08AE006C::func_08AE417C, gt::ReturnKind::Word);
GT_DECOMP(0x08AE44C8u, gt::game::st_08AE006C::func_08AE44C8, gt::ReturnKind::Word);
