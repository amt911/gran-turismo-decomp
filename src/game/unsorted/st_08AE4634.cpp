// Structured rewrites of functions from 08AE4634 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AE4634 {

using namespace gt::game::structured;

// Builds a 3-word block {kind, a1, 0} (kind 9 when a2 is zero, else 6) at the bottom of the frame: a nonzero a3 sends it to
// 0x08AE4568(object, block, a1, a3), otherwise to 0x08AE85E8(signed half at object+0x1A, block, a1).
void func_08AE4634(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    const u32 kind = argument(ctx, 2) == 0u ? 9u : 6u;
    const u32 direct = argument(ctx, 3);
    GuestFrame frame(ctx, 0x50u);
    const u32 block = frame.at(0u);
    put(rt, block, kind);
    put(rt, block + 4u, value);
    put(rt, block + 8u, 0u);
    give(ctx, 9u);
    if (direct != 0u) {
        call(rt, ctx, 0x08AE4568u, {object, block, value, direct});
    } else {
        call(rt, ctx, 0x08AE85E8u, {static_cast<u32>(s16_at(rt, object + 0x1Au)), block, value, direct});
    }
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

// Allocates a free node from the global list at 0x08D409A4 for the owner a0 (words a1/a2 kept on the frame, a3 count,
// t0 value source), fills its halfwords at +0x38 from 0x08AEF0FC(source, i), announces them with 0x08AE9E94, initialises
// the node (0x08AE68D8, 0x08ADC1CC) and splices it into the owner's list at +0x18. Answers the node, or 0 on failure.
void func_08AE70C0(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    const s32 count = static_cast<s32>(argument(ctx, 3));
    const u32 source = argument(ctx, 4);
    GuestFrame frame(ctx, 0x40u);
    put(rt, frame.at(0u), first);
    put(rt, frame.at(0x4u), second);
    const u32 free = word(rt, 0x08D409A4u + 0x4u);
    const u32 node = static_cast<s32>(word(rt, free + 0x8u)) >= 0 ? free : 0u;
    if (node == 0u) {
        if ((word(rt, 0x08CDFB3Cu) & 0x2u) != 0u)
            call(rt, ctx, 0x08AD83B8u, {word(rt, 0x08CDFB44u), 0x08C91908u, 0x37Eu, 0x08C919F0u});
        give(ctx, 0u);
        return;
    }
    const u32 table = node + 0x38u;
    const u32 minus_one = 0xFFFFFFFFu;
    put16(rt, table, minus_one);
    put16(rt, table + 0x2u, minus_one);
    const bool listed = count > 0;
    bool aborting = false;
    if (listed) {
        u32 at = table;
        s32 index = 0;
        for (;;) {
            const u32 value = call(rt, ctx, 0x08AEF0FCu, {source, static_cast<u32>(index)});
            const s32 stored = static_cast<s16>(value);
            put16(rt, at, value);
            ++index;
            at += 0x2u;
            if (stored < 0) {
                aborting = true;
                break;
            }
            call(rt, ctx, 0x08AE9E94u, {static_cast<u32>(stored), 0x08AE6EF4u, table});
            if (index >= count) break;
        }
        if (!aborting) {
            s32 scanned = 0;
            u32 scan = table;
            s32 value = s16_at(rt, scan);
            for (;;) {
                ++scanned;
                scan += 0x2u;
                if (value < 0) break;
                if (!(scanned < count)) {
                    value = 0;
                    break;
                }
                value = s16_at(rt, scan);
            }
            if (value < 0) {
                if ((word(rt, 0x08CDFB3Cu) & 0x2u) != 0u)
                    call(rt, ctx, 0x08AD83B8u, {word(rt, 0x08CDFB44u), 0x08C91908u, 0x39Eu, 0x08C919DCu});
                aborting = true;
            } else {
                for (s32 i = 0; i < count; ++i)
                    call(rt, ctx, 0x08AE9E94u, {static_cast<u32>(s16_at(rt, table + 2u * static_cast<u32>(i))), 0x08AE6F58u, node});
            }
        }
    }
    if (aborting) {
        for (s32 i = 0; i < count; ++i) {
            const s32 entry = s16_at(rt, table + 2u * static_cast<u32>(i));
            if (entry >= 0) {
                call(rt, ctx, 0x08AEF874u, {static_cast<u32>(entry), 3u, 0u, 0u});
                const s32 reloaded = s16_at(rt, table + 2u * static_cast<u32>(i));
                call(rt, ctx, 0x08AEF1A8u, {static_cast<u32>(reloaded)});
            }
        }
        const u32 previous = word(rt, node);
        if (previous != node) {
            put(rt, previous + 0x4u, word(rt, node + 0x4u));
            const u32 next = word(rt, node + 0x4u);
            put(rt, node + 0x4u, node);
            put(rt, next, previous);
            put(rt, node, node);
        }
        const u32 head = word(rt, 0x08D409A4u);
        put(rt, node + 0x4u, 0x08D409A4u);
        put(rt, head + 0x4u, node);
        const u32 back = word(rt, node + 0x4u);
        put(rt, node, head);
        put(rt, back, node);
        give(ctx, 0u);
        return;
    }
    put(rt, node + 0x10u, owner);
    put(rt, node + 0x8u, first);
    const u32 link = node + 0x14u;
    put(rt, link + 0xCu, 0u);
    put(rt, link + 0x4u, link);
    put(rt, link + 0x8u, minus_one);
    put(rt, node + 0x14u, link);
    put8(rt, node + 0x53u, 0xCu);
    put16(rt, node + 0x4Cu, 0x1000u);
    put8(rt, node + 0x36u, static_cast<u32>(count));
    put(rt, node + 0x24u, 0u);
    put(rt, node + 0x28u, 0u);
    put(rt, node + 0x2Cu, 0u);
    put(rt, node + 0x30u, 0u);
    put8(rt, node + 0x52u, 0xCu);
    put16(rt, node + 0x34u, second);
    put16(rt, node + 0x40u, 0x1000u);
    put16(rt, node + 0x48u, 0x1000u);
    put16(rt, node + 0x4Au, 0x1000u);
    put16(rt, node + 0x44u, 0x1000u);
    put16(rt, node + 0x46u, 0x1000u);
    put(rt, node + 0x3Cu, 0u);
    put16(rt, node + 0x42u, 0u);
    put8(rt, node + 0x50u, 0u);
    put8(rt, node + 0x51u, 0u);
    call(rt, ctx, 0x08AE68D8u, {node + 0x5Cu});
    put16(rt, node + 0x5Cu, minus_one);
    put(rt, node + 0xA8u, 0u);
    put(rt, node + 0xACu, 0u);
    put(rt, node + 0xB0u, 0u);
    put(rt, node + 0xB4u, 0u);
    call(rt, ctx, 0x08ADC1CCu, {second});
    const u32 current = word(rt, node);
    if (current != node) {
        put(rt, current + 0x4u, word(rt, node + 0x4u));
        const u32 next = word(rt, node + 0x4u);
        put(rt, node + 0x4u, node);
        put(rt, next, current);
        put(rt, node, node);
    }
    const u32 head = word(rt, owner + 0x18u);
    put(rt, node + 0x4u, owner + 0x18u);
    put(rt, head + 0x4u, node);
    const u32 flags = word(rt, owner + 0xCu);
    const u32 back = word(rt, node + 0x4u);
    put(rt, node, head);
    put(rt, owner + 0xCu, flags | 0x2u);
    put(rt, back, node);
    give(ctx, node);
}

} // namespace st_08AE4634
} // namespace gt::game

GT_DECOMP(0x08AE4634u, gt::game::st_08AE4634::func_08AE4634, gt::ReturnKind::Word);
GT_DECOMP(0x08AE5878u, gt::game::st_08AE4634::func_08AE5878, gt::ReturnKind::Word);
GT_DECOMP(0x08AE70C0u, gt::game::st_08AE4634::func_08AE70C0, gt::ReturnKind::Word);
