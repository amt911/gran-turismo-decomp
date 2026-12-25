// Structured rewrites of functions from 08ADD8D8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08ADD8D8 {

using namespace gt::game::structured;

// Looks name (a1) up in table a0 (0x08ADB278) and copies its text into the string at a2: a name in [word +0x3C, word +0x4C)
// is used as is, others are strcmp'd against the word +0x40 entries. Copies name+strlen+1 if word +0x44, then word +0x48.
void func_08ADD8D8(Runtime &rt, AllegrexContext &ctx) {
    const u32 table_id = argument(ctx, 0);
    u32 name = argument(ctx, 1);
    const u32 output = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    const u32 guard = (table_id >> 31u) | (name < 1u ? 1u : 0u);
    put(rt, output, 0u);
    if (guard != 0u) { give(ctx, guard); return; }
    const u32 table = call(rt, ctx, 0x08ADB278u, {table_id, 0u});
    if (table == 0u) { give(ctx, 0u); return; }
    if (word(rt, table + 0x3Cu) == 0u) { give(ctx, table); return; }
    const s32 name_number = signed_of(name);
    // Names from the first count up to the second one are used as they are; the others are searched.
    const bool direct = name_number >= s32_at(rt, table + 0x3Cu) && name_number < s32_at(rt, table + 0x4Cu);
    if (!direct) {
        s32 count = s32_at(rt, table + 0x40u);
        s32 index = 0;
        bool matched = false;
        while (!matched && index < count) {
            const u32 entries = word(rt, table + 0x3Cu);
            const u32 text = word(rt, entries + static_cast<u32>(index) * 8u + 0xCu);
            const u32 candidate = text != 0u ? word(rt, table + 0x14u) + text : 0x08C90E14u;
            const u32 compared = call(rt, ctx, 0x08B35FD8u, {candidate, name});
            count = s32_at(rt, table + 0x40u);
            if (compared == 0u) {
                name = candidate;
                matched = true;
            } else {
                ++index;
            }
        }
        if (index >= count) { give(ctx, 0u); return; }
    }
    u32 copy_flag = word(rt, table + 0x44u);
    if (copy_flag != 0u) {
        u32 end = name;
        while (u8_at(rt, end) != 0u) ++end;
        copy_flag = call(rt, ctx, 0x08ADDBE8u, {output, end + 1u});
    }
    const u32 alternative = word(rt, table + 0x48u);
    if (alternative == 0u) { give(ctx, copy_flag); return; }  // v0 = 0, or the first call's answer
    call(rt, ctx, 0x08ADDBE8u, {output, alternative});
}

// Returns entry number a0 (0x100 bytes each, table at 0x08D40674) when it is in use and free to take, else 0. With a1 != 0 a
// failure is reported through 0x08AD83B8.
void func_08ADDCD4(Runtime &rt, AllegrexContext &ctx) {
    const s32 index = signed_of(argument(ctx, 0));
    const u32 report = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    constexpr u32 table = 0x08D40674u;
    if (index >= 0 && signed_of(word(rt, table + 0x28u) - 1u) >= index) {
        const u32 entry = word(rt, table + 0x24u) + static_cast<u32>(index) * 0x100u;
        if ((word(rt, entry + 0xCu) & 1u) != 0u && (u8_at(rt, entry + 0x8Bu) & 2u) == 0u && s8_at(rt, entry + 0xE9u) <= 0) {
            give(ctx, entry);
            return;
        }
    }
    if (report != 0u && (word(rt, 0x08CDFB3Cu) & 2u) != 0u) {
        call(rt, ctx, 0x08AD83B8u,
             {word(rt, 0x08CDFB44u), 0x08C90FE4u, 0x5Bu, 0x08C90FF0u, report, static_cast<u32>(index)});
    }
    give(ctx, 0u);
}

// Finds the object for (owner, 0x08C9114C) and sets its signed 16-bit fields +0x24/+0x26 to x/y clamped to [-0x1000, 0x1000];
// when either differs, the object is refreshed with 0x08ADDF88(object, 1). v0: 0x1000 with no object, else the last field read or the refresh result.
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
    s32 current = s16_at(rt, object + 0x24u);
    bool changed = current != signed_of(clamped_x);
    if (!changed) {
        current = s16_at(rt, object + 0x26u);
        changed = current != signed_of(clamped_y);
    }
    give(ctx, static_cast<u32>(current));
    if (changed) {
        put16(rt, object + 0x24u, clamped_x);
        put16(rt, object + 0x26u, clamped_y);
        call(rt, ctx, 0x08ADDF88u, {object, 1u, object, x < -0x1000 ? 1u : 0u, y < -0x1000 ? 1u : 0u});
    }
}

// Takes the node 0x08AE2C98 returns (a1 = 0); when there is one, 0x08AE3BE8 runs on (self, 0x08CDFC6C), the node is unlinked
// from its ring when alone (links at +0/+4), its +0xC is cleared and it is linked into the ring headed by 0x08D40944.
// v0 is the word at node +4 after the linking (0 when there is no node).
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
        const u32 previous = word(rt, node + 4u);
        put(rt, node + 4u, node);
        put(rt, previous, next);
        put(rt, node, node);
    }
    const u32 head = word(rt, 0x08D40944u);
    put(rt, node + 4u, 0x08D40944u);
    put(rt, head + 4u, node);
    const u32 link = word(rt, node + 4u);
    put(rt, node, head);
    put(rt, link, node);
    give(ctx, link);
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
            const float share = psp_mul(float_at(rt, slots + 0xF0u), float_at(rt, 0x08CB6124u));
            const u32 amount = static_cast<u32>(gt::trunc_word(share));
            const u32 total = word(rt, self + 0x4Cu);
            const u32 current_entry = word(rt, self + 0x10u);  // read again after the call
            put(rt, self + 0x4Cu, total - amount);
            put(rt, current_entry + 0xCu, word(rt, current_entry + 0xCu) | 0x100u);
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
             {word(rt, 0x08CDFB40u), 0x08C9145Cu, 0x484u, 0x08C91538u, code});
    }
    give(ctx, 1u);
}

} // namespace st_08ADD8D8
} // namespace gt::game

GT_DECOMP(0x08ADD8D8u, gt::game::st_08ADD8D8::func_08ADD8D8, gt::ReturnKind::Word);
GT_DECOMP(0x08ADDCD4u, gt::game::st_08ADD8D8::func_08ADDCD4, gt::ReturnKind::Word);
GT_DECOMP(0x08AE006Cu, gt::game::st_08ADD8D8::func_08AE006C, gt::ReturnKind::Word);
GT_DECOMP(0x08AE2FE8u, gt::game::st_08ADD8D8::func_08AE2FE8, gt::ReturnKind::Word);
GT_DECOMP(0x08AE3708u, gt::game::st_08ADD8D8::func_08AE3708, gt::ReturnKind::Word);
GT_DECOMP(0x08AE417Cu, gt::game::st_08ADD8D8::func_08AE417C, gt::ReturnKind::Word);
