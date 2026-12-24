// Structured rewrites of functions from 08AE70C0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AE70C0 {

using namespace gt::game::structured;

// Allocates a free node from the global list at 0x08D409A4 for the owner a0 (a1/a2 kept on the frame, a3 count,
// t0 value source), fills its halfwords at +0x38 from 0x08AEF0FC(source, i), announces them with 0x08AE9E94,
// initialises the node (0x08AE68D8, 0x08ADC1CC) and splices it into the owner's list at +0x18. Answers the node, or 0 on failure.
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

// a0 = record of 12-byte entries from +0x1A, a1 = float array, f12 = scale: for the four entries whose halfword +6 is
// set, adds scale * (s16)+8 * 0x08CB6140 * 0x08CB6144 / (s16)+0xA to the float at a1 and stores its fractional part.
void func_08AE87F8(Runtime &rt, AllegrexContext &ctx) {
    const float scale = float_argument(ctx, 0);
    const float k1 = float_at(rt, 0x08CB6140u);
    const float k2 = float_at(rt, 0x08CB6144u);
    u32 record = argument(ctx, 0) + 0x1Au;
    u32 slot = argument(ctx, 1);
    for (s32 i = 3; i >= 0; --i) {
        give(ctx, 0u);
        if (s16_at(rt, record + 6u) != 0) {
            const float numerator = static_cast<float>(s16_at(rt, record + 8u));
            const u32 divisor = static_cast<u32>(s16_at(rt, record + 0xAu));
            const float scaled = psp_mul(psp_mul(psp_mul(scale, numerator), k1), k2);
            const float term = scaled / static_cast<float>(s16_at(rt, record + 0xAu));
            const float total = float_at(rt, slot) + term;
            const float whole = static_cast<float>(static_cast<s32>(total));  // trunc.w.s then cvt.s.w
            put_float(rt, slot, total - whole);
            give(ctx, divisor);
        }
        record += 0xCu;
        slot += 4u;
    }
}

// (owner, param_1, mode, param_3, t0, t1, t2, t3, stack_arg): takes the first free 0x60B0-byte entry (byte +0x38 clear) from the 0x08D41AD0
// table, initialises it from the arguments and the mode's flag pair (0x1001/0x2000 for 0x34/0x42/0x69/0x84, else 0x1000/0x4000),
// and answers its +4 word; an unknown mode or a full table reports through 0x08AD83B8 and answers -1.
void func_08AED688(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    const u32 param_1 = argument(ctx, 1);
    const u32 mode = argument(ctx, 2);
    const u32 param_3 = argument(ctx, 3);
    const u32 value_t0 = argument(ctx, 4);
    const u32 value_t1 = argument(ctx, 5);
    const u32 value_t2 = argument(ctx, 6);
    const u32 value_t3 = argument(ctx, 7);
    GuestFrame frame(ctx, 0x40u);
    const u32 stack_arg = word(rt, frame.at(0x40u));
    const auto fail = [&](u32 line, u32 message) {
        if ((word(rt, 0x08CDFB3Cu) & 1u) != 0u) {
            call(rt, ctx, 0x08AD83B8u, {word(rt, 0x08CDFB40u), 0x08C91F50u, line, message, mode, 0u});
        }
        give(ctx, 0xFFFFFFFFu);
    };
    u32 flags;
    u32 extra;
    if (mode == 0x34u || mode == 0x42u || mode == 0x69u || mode == 0x84u) {
        flags = 0x1001u;
        extra = 0x2000u;
    } else if (mode == 0x20u || mode == 0x30u || mode == 0x40u || mode == 0x60u || mode == 0x80u || mode == 0xA0u ||
               mode == 0xC0u || mode == 0x100u || mode == 0x140u || mode == 0x160u) {
        flags = 0x1000u;
        extra = 0x4000u;
    } else {
        fail(0x968u, 0x08C92304u);
        return;
    }
    const u32 flags_at = frame.at(0u);
    const u32 extra_at = frame.at(4u);
    put(rt, flags_at, flags);
    put(rt, extra_at, extra);
    const u32 count = word(rt, 0x08D41AD0u + 0x47Cu);
    if (signed_of(count) <= 0) {
        fail(0x975u, 0x08C92320u);
        return;
    }
    u32 entry = word(rt, 0x08D41AD0u + 0x478u);
    u32 found = 0u;
    for (u32 index = 0u; index < count; ++index) {
        const u32 occupied = u8_at(rt, entry + 0x38u);
        found = entry;
        entry += 0x60B0u;
        if (occupied == 0u) break;
        if (index + 1u == count) {
            fail(0x975u, 0x08C92320u);
            return;
        }
    }
    put(rt, found + 8u, owner);
    call(rt, ctx, 0x08AE0BACu, {owner, 0u, 0u, 0u, found + 0xCu, found + 0xCu});
    put(rt, found + 0x20u, value_t0);
    put(rt, found + 0x24u, value_t1);
    put(rt, found + 0x28u, value_t2);
    put8(rt, found + 0x38u, 0u);
    put16(rt, found + 0x30u, word(rt, flags_at));
    put16(rt, found + 0x32u, mode);
    put8(rt, found + 0x35u, param_3);
    put8(rt, found + 0x36u, param_1);
    put8(rt, found + 0x3Eu, value_t3);
    put16(rt, found + 0x42u, 0x1000u);
    put(rt, found + 0x2Cu, 0xFFFFFFFFu);
    put8(rt, found + 0x34u, 0xFFu);
    put8(rt, found + 0x37u, 0u);
    put8(rt, found + 0x39u, 0u);
    put8(rt, found + 0x3Au, 0u);
    put8(rt, found + 0x3Bu, 0u);
    put8(rt, found + 0x3Cu, 0u);
    put8(rt, found + 0x3Du, 0u);
    put16(rt, found + 0x40u, 0x1000u);
    if (signed_of(stack_arg) < 0) {
        put(rt, found + 0x2084u, (found + 0x83u) & ~0x3Fu);
        put(rt, found + 0x2088u, 0x2000u);
        put(rt, found + 0x208Cu, 0xFFFFFFFFu);
    } else {
        call(rt, ctx, 0x08ADA4D8u, {stack_arg});
        put(rt, found + 0x208Cu, stack_arg);
        call(rt, ctx, 0x08ADA644u, {stack_arg, 0x40u, 0x40u});
        const u32 first = call(rt, ctx, 0x08ADA6E8u, {stack_arg});
        put(rt, found + 0x2084u, first);
        const u32 second = call(rt, ctx, 0x08ADA718u, {stack_arg});
        put(rt, found + 0x2088u, second);
    }
    put(rt, found + 0x209Cu, 0u);
    put(rt, found + 0x2098u, word(rt, extra_at));
    put(rt, found + 0x60A8u, 0u);
    put(rt, found + 0x60ACu, 0u);
    put16(rt, found + 0x60A4u, 0x1000u);
    put8(rt, found + 0x38u, 1u);
    put(rt, found + 0x2090u, 0u);
    put(rt, found + 0x2094u, 0u);
    put16(rt, found + 0x60A6u, 0u);
    call(rt, ctx, 0x08C7AA08u, {word(rt, found + 0x18u), 1u});
    give(ctx, word(rt, found + 4u));
}

// (object, x, y): looks up the record for object; when its flag +0xC has 0x80, scales x and y by 0x16A2 / 4096, clamps each
// to -0x1000..0x1000 and stores them at +0x42 (x) and +0x40 (y).
void func_08AEDB60(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 input_x = argument(ctx, 1);
    const u32 input_y = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    const u32 record = call(rt, ctx, 0x08AEDA20u, {object, 0x08C92358u, input_y});
    if (record == 0u) return;
    s32 x = signed_of(input_x);
    s32 y = signed_of(input_y);
    const u32 flags = word(rt, record + 0xCu) & 0x80u;
    if (flags != 0u) {
        x = static_cast<s32>(input_x * 0x16A2u) >> 12;
        y = static_cast<s32>(input_y * 0x16A2u) >> 12;
    }
    if (x < -0x1000) x = -0x1000; else if (x > 0x1000) x = 0x1000;
    if (y < -0x1000) y = -0x1000; else if (y > 0x1000) y = 0x1000;
    put16(rt, record + 0x42u, static_cast<u32>(x));
    put16(rt, record + 0x40u, static_cast<u32>(y));
    give(ctx, flags);  // v0 ends as the masked flag test on every path
}

} // namespace st_08AE70C0
} // namespace gt::game

GT_DECOMP(0x08AE70C0u, gt::game::st_08AE70C0::func_08AE70C0, gt::ReturnKind::Word);
GT_DECOMP(0x08AE87F8u, gt::game::st_08AE70C0::func_08AE87F8, gt::ReturnKind::Word);
GT_DECOMP(0x08AED688u, gt::game::st_08AE70C0::func_08AED688, gt::ReturnKind::Word);
GT_DECOMP(0x08AEDB60u, gt::game::st_08AE70C0::func_08AEDB60, gt::ReturnKind::Word);
