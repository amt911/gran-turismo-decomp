// Structured rewrites of functions from 08AE4518 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AE4518 {

using namespace gt::game::structured;

// Sends a 4/9-word message (kind 4, a1-a3 and t0-t3, and the signed half at the target of the word at object+0x24) to
// 0x08AE85E8, which receives the signed half at object+0x1A.
void func_08AE4518(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x50u);
    const u32 message = frame.at(0u);
    put(rt, message, 0x4u);
    put(rt, message + 0x4u, argument(ctx, 1));
    const u32 target = word(rt, object + 0x24u);
    put(rt, message + 0x8u, static_cast<u32>(s16_at(rt, target)));
    put(rt, message + 0xCu, argument(ctx, 2));
    put(rt, message + 0x10u, argument(ctx, 3));
    put(rt, message + 0x14u, argument(ctx, 4));
    put(rt, message + 0x18u, argument(ctx, 5));
    put(rt, message + 0x1Cu, argument(ctx, 6));
    put(rt, message + 0x20u, argument(ctx, 7));
    call(rt, ctx, 0x08AE85E8u, {static_cast<u32>(s16_at(rt, object + 0x1Au)), message});
}

// Forwards to 0x08AE4814 with a2 = a3, a3 = t0, ... and the stack words moved up when a2 is zero; otherwise answers a2.
void func_08AE493C(Runtime &rt, AllegrexContext &ctx) {
    const u32 flag = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    const u32 stacked_0 = word(rt, frame.at(0x20u));
    if (flag != 0u) {
        give(ctx, flag);
        return;
    }
    const u32 stacked_4 = word(rt, frame.at(0x24u));
    const u32 stacked_8 = word(rt, frame.at(0x28u));
    const u32 stacked_c = word(rt, frame.at(0x2Cu));
    put(rt, frame.at(0u), stacked_4);
    put(rt, frame.at(0x4u), stacked_8);
    put(rt, frame.at(0x8u), stacked_c);
    call(rt, ctx, 0x08AE4814u, {argument(ctx, 0), argument(ctx, 1), argument(ctx, 3), argument(ctx, 4),
                                argument(ctx, 5), argument(ctx, 6), argument(ctx, 7), stacked_0});
}

// Handles input action a1 on the object: queries the object's +0x34 handler twice and dispatches the first answer through
// the 0x08C916EC table, writing one of the object's bit fields or calling 0x08AE85E8 / 0x08AE3678 / 0x08AE3708.
// Returns 1, or 0 when 0x08AE3708 reports no change.
void func_08AE5878(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    GuestFrame frame(ctx, 0x60u);
    const u32 handler = word(rt, object + 0x34u);
    const u32 first = call_pointer(rt, ctx, handler, {object});
    const u32 second = call_pointer(rt, ctx, word(rt, object + 0x34u), {object});
    if (static_cast<s32>(first) >= s8_at(rt, object + 0x88u) && !(s8_at(rt, object + 0x89u) < static_cast<s32>(first))) {
        const u32 holder = word(rt, object + 0x10u);
        const u32 node = word(rt, holder + 0x10u);
        const u32 packed = ((index | 0xB0u) << 16) | (first << 8) | second;
        call(rt, ctx, 0x08AE0CD8u, {word(rt, node + 0x8u), packed});
    }
    if (!(first < 0x80u)) {
        give(ctx, 1u);
        return;
    }
    const u32 id = static_cast<u32>(s16_at(rt, object + 0x1Au));
    const u32 input = object + index + 0x5Cu;
    const u32 bit = 1u << (index & 31u);
    bool changed = true;
    switch (first) {
    case 0:
    case 7:
    case 10:
    case 11: {
        const u32 extra = first == 0 ? 0u : first == 7 ? 2u : first == 10 ? 4u : 3u;
        put(rt, frame.at(0u), 0xDu);
        put(rt, frame.at(0x4u), index);
        put(rt, frame.at(0x8u), extra);
        put(rt, frame.at(0xCu), second);
        call(rt, ctx, 0x08AE85E8u, {id, frame.at(0u)});
        break;
    }
    case 6:
        put8(rt, input, second);
        break;
    case 64: {
        const u32 flags = u16_at(rt, object + 0x58u);
        if (static_cast<s32>(second) < 0x40) {
            if (bit_field(flags, index & 31u, 1u) != 0u) {
                put(rt, frame.at(0u), 7u);
                put(rt, frame.at(0x4u), index);
                put(rt, frame.at(0x8u), 0u);
                call(rt, ctx, 0x08AE85E8u, {id, frame.at(0u)});
            }
            put16(rt, object + 0x58u, flags & ~bit);
        } else {
            put16(rt, object + 0x58u, flags | bit);
        }
        break;
    }
    case 96:
        put8(rt, input, u8_at(rt, input) + 1u);
        break;
    case 97:
        put8(rt, input, u8_at(rt, input) - 1u);
        break;
    case 99:
        if (second == 0x16u) {
            const u32 holder = word(rt, object + 0x10u);
            const u32 node = word(rt, holder + 0x10u);
            call(rt, ctx, 0x08AE0CD8u, {word(rt, node + 0x8u), u8_at(rt, input)});
        } else if (static_cast<s32>(second) < 0x17) {
            if (second == 0x14u) call(rt, ctx, 0x08AE3678u, {object, u8_at(rt, input)});
        } else if (second == 0x1Eu) {
            changed = call(rt, ctx, 0x08AE3708u, {object}) != 0u;
        }
        break;
    case 120:
    case 121:
    case 123: {
        const u32 code = first == 120 ? 0xAu : first == 121 ? 0xEu : 7u;
        put(rt, frame.at(0u), code);
        put(rt, frame.at(0x4u), index);
        put(rt, frame.at(0x8u), 0u);
        call(rt, ctx, 0x08AE85E8u, {id, frame.at(0u)});
        break;
    }
    case 126:
        put16(rt, object + 0x56u, u16_at(rt, object + 0x56u) | bit);
        break;
    case 127:
        put16(rt, object + 0x56u, u16_at(rt, object + 0x56u) & ~bit);
        break;
    default:
        break;
    }
    give(ctx, changed ? 1u : 0u);
}

// Calls the object's +0x34 handler and sends {0xD, a1, 1, answer} to 0x08AE85E8 with the signed half at object+0x1A.
void func_08AE5B50(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    GuestFrame frame(ctx, 0x50u);
    const u32 answer = call_pointer(rt, ctx, word(rt, object + 0x34u), {object});
    const u32 block = frame.at(0u);
    put(rt, block, 0xDu);
    put(rt, block + 0x4u, index);
    put(rt, block + 0x8u, 1u);
    put(rt, block + 0xCu, answer);
    call(rt, ctx, 0x08AE85E8u, {static_cast<u32>(s16_at(rt, object + 0x1Au)), block});
}

// Calls the object's +0x34 handler twice; returns the second answer.
void func_08AE5BA8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    call_pointer(rt, ctx, word(rt, object + 0x34u), {object});
    call_pointer(rt, ctx, word(rt, object + 0x34u), {object});
}

// Looks up record a0 (160-byte records, table pointer at 0x08D40978+0x24, count at +0x28) whose +0xC has bit 0 set;
// answers the record, or 0 (first reporting through 0x08AD83B8 when a1 is non-null and 0x08CDFB3C bit 1 is set).
void func_08AE655C(Runtime &rt, AllegrexContext &ctx) {
    const s32 index = static_cast<s32>(argument(ctx, 0));
    const u32 reporter = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 table = 0x08D40978u;
    if (index >= 0) {
        const s32 last = static_cast<s32>(word(rt, table + 0x28u) - 1u);
        if (!(last < index)) {
            const u32 record = word(rt, table + 0x24u) + static_cast<u32>(index) * 160u;
            if ((word(rt, record + 0xCu) & 1u) != 0u) {
                give(ctx, record);
                return;
            }
        }
    }
    if (reporter != 0u && (word(rt, 0x08CDFB3Cu) & 2u) != 0u) {
        call(rt, ctx, 0x08AD83B8u, {word(rt, 0x08CDFB44u), 0x08C91908u, 0x17Cu, 0x08C91914u});
    }
    give(ctx, 0u);
}

// Releases the node func_08AE655C(a0, 0) (nothing when null): announces it to 0x08AE85E8(a0, 0x08CDFDB8), clears its
// +0xC, runs 0x08AE6E4C on +0x28 and moves the node to the front of the circular list at 0x08D4098C.
void func_08AE6B34(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 node = call(rt, ctx, 0x08AE655Cu, {object, 0u});
    if (node == 0u) return;
    call(rt, ctx, 0x08AE85E8u, {object, 0x08CDFDB8u});
    call(rt, ctx, 0x08AE6E4Cu, {node + 0x28u});
    const u32 next = word(rt, node);
    put(rt, node + 0xCu, 0u);
    constexpr u32 kSentinel = 0x08D4098Cu;
    if (next != node) {
        const u32 previous = word(rt, node + 0x4u);
        put(rt, next + 0x4u, previous);
        const u32 back = word(rt, node + 0x4u);
        put(rt, node + 0x4u, node);
        put(rt, back, next);
        put(rt, node, node);
    }
    const u32 last = word(rt, kSentinel);
    put(rt, node + 0x4u, kSentinel);
    put(rt, last + 0x4u, node);
    put(rt, node, last);
    put(rt, last, node);
}

// While the word at the list node's +0x4 has its +0x8 negative, calls 0x08AE6DCC on it and reloads the node.
void func_08AE6E4C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    for (;;) {
        u32 node = word(rt, self + 0x4u);
        if (static_cast<s32>(word(rt, node + 0x8u)) < 0) node = 0u;
        if (node == 0u) break;
        call(rt, ctx, 0x08AE6DCCu, {node});
    }
}

// Reads the words at +4..+0x20 of the record a1, runs 0x08AE753C on a0 with the +4 word (a2 = 0) and 0x08ADC1CC on the +8
// word; when that answers nonzero, 0x08AE7618 runs with the words (the +0xC one less 0x3E8) and a nonzero answer gets the
// +0x10 word stored at +0x40, then 0x08ADC230 runs on the +8 word. Returns the last call's answer.
void func_08AE7CD8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 f04 = word(rt, source + 4u);
    const u32 f08 = word(rt, source + 8u);
    const u32 f0C = word(rt, source + 0xCu);
    const u32 f10 = word(rt, source + 0x10u);
    const u32 f14 = word(rt, source + 0x14u);
    const u32 f18 = word(rt, source + 0x18u);
    const u32 f1C = word(rt, source + 0x1Cu);
    const u32 f20 = word(rt, source + 0x20u);
    call(rt, ctx, 0x08AE753Cu, {object, f04, 0u});
    call(rt, ctx, 0x08ADC1CCu, {f08});
    if (given(ctx) != 0u) {
        const u32 result = call(rt, ctx, 0x08AE7618u, {object, f04, f08, f0C - 0x3E8u, f14, f18, f1C, f20});
        if (result != 0u) put16(rt, result + 0x40u, f10);
        call(rt, ctx, 0x08ADC230u, {f08});
    }
}

} // namespace st_08AE4518
} // namespace gt::game

GT_DECOMP(0x08AE4518u, gt::game::st_08AE4518::func_08AE4518, gt::ReturnKind::Word);
GT_DECOMP(0x08AE493Cu, gt::game::st_08AE4518::func_08AE493C, gt::ReturnKind::Word);
GT_DECOMP(0x08AE5878u, gt::game::st_08AE4518::func_08AE5878, gt::ReturnKind::Word);
GT_DECOMP(0x08AE5B50u, gt::game::st_08AE4518::func_08AE5B50, gt::ReturnKind::Word);
GT_DECOMP(0x08AE5BA8u, gt::game::st_08AE4518::func_08AE5BA8, gt::ReturnKind::Word);
GT_DECOMP(0x08AE655Cu, gt::game::st_08AE4518::func_08AE655C, gt::ReturnKind::Word);
GT_DECOMP(0x08AE6B34u, gt::game::st_08AE4518::func_08AE6B34, gt::ReturnKind::Word);
GT_DECOMP(0x08AE6E4Cu, gt::game::st_08AE4518::func_08AE6E4C, gt::ReturnKind::Word);
GT_DECOMP(0x08AE7CD8u, gt::game::st_08AE4518::func_08AE7CD8, gt::ReturnKind::Word);
