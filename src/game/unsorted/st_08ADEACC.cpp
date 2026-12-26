// Structured rewrites of functions from 08ADEACC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Reads the word table at 0x08D40674 + 0x234 + 4*`index` (a0) when the index is below 0x20; otherwise asserts through
// 0x08AD83B8 when the flag word at 0x08CDFB3C is odd and answers 0.
GT_FUNCTION(0x08ADEACCu, func_08ADEACC, Word, (Game &game, u32 index)) {
    Frame frame(game, 0x10u);
    Saved saved(game.rt, game.ctx, frame, {{31u, 0x0u}});
    if (index < 0x20u) {
        return word(game, 0x08D40674u + index * 4u + 0x234u);
    }
    if ((word(game, 0x08CDFB3Cu) & 1u) != 0u) {
        func_08AD83B8(game, word(game, 0x08CDFB40u), 0x08C90FE4u, 0x2D4u, 0x08C9101Cu, index);
    }
    return 0u;
}

// Allocates a free node from the global list at 0x08D409A4 for the owner a0 (a1/a2 kept on the frame, a3 count,
// t0 value source), fills its halfwords at +0x38 from 0x08AEF0FC(source, i), announces them with 0x08AE9E94,
// initialises the node (0x08AE68D8, 0x08ADC1CC) and splices it into the owner's list at +0x18. Answers the node, or 0 on failure.
GT_FUNCTION(0x08AE70C0u, func_08AE70C0, Word, (Game &game, u32 owner, u32 first, u32 second, s32 count, u32 source)) {
    Frame frame(game, 0x40u);
    Saved saved(game.rt, game.ctx, frame,
                {{30u, 0x30u}, {21u, 0x24u}, {20u, 0x20u}, {18u, 0x18u}, {31u, 0x34u}, {23u, 0x2Cu}, {22u, 0x28u},
                 {19u, 0x1Cu}, {17u, 0x14u}, {16u, 0x10u}});
    put(game, frame.at(0u), first);
    put(game, frame.at(0x4u), second);
    const u32 free = word(game, 0x08D409A4u + 0x4u);
    const u32 node = static_cast<s32>(word(game, free + 0x8u)) >= 0 ? free : 0u;
    if (node == 0u) {
        if ((word(game, 0x08CDFB3Cu) & 0x2u) != 0u)
            func_08AD83B8(game, word(game, 0x08CDFB44u), 0x08C91908u, 0x37Eu, 0x08C919F0u);
        return 0u;
    }
    const u32 table = node + 0x38u;
    const u32 minus_one = 0xFFFFFFFFu;
    put16(game, table, minus_one);
    put16(game, table + 0x2u, minus_one);
    const bool listed = count > 0;
    bool aborting = false;
    if (listed) {
        u32 at = table;
        s32 index = 0;
        for (;;) {
            const u32 value = func_08AEF0FC(game, source, static_cast<u32>(index));
            const s32 stored = static_cast<s16>(value);
            put16(game, at, value);
            ++index;
            at += 0x2u;
            if (stored < 0) {
                aborting = true;
                break;
            }
            func_08AE9E94(game, static_cast<u32>(stored), 0x08AE6EF4u, table);
            if (index >= count) break;
        }
        if (!aborting) {
            s32 scanned = 0;
            u32 scan = table;
            s32 value = s16_at(game, scan);
            for (;;) {
                ++scanned;
                scan += 0x2u;
                if (value < 0) break;
                if (!(scanned < count)) {
                    value = 0;
                    break;
                }
                value = s16_at(game, scan);
            }
            if (value < 0) {
                if ((word(game, 0x08CDFB3Cu) & 0x2u) != 0u)
                    func_08AD83B8(game, word(game, 0x08CDFB44u), 0x08C91908u, 0x39Eu, 0x08C919DCu);
                aborting = true;
            } else {
                for (s32 i = 0; i < count; ++i)
                    func_08AE9E94(game, static_cast<u32>(s16_at(game, table + 2u * static_cast<u32>(i))), 0x08AE6F58u, node);
            }
        }
    }
    if (aborting) {
        for (s32 i = 0; i < count; ++i) {
            const s32 entry = s16_at(game, table + 2u * static_cast<u32>(i));
            if (entry >= 0) {
                func_08AEF874(game, static_cast<u32>(entry), 3u, 0u, 0u);
                const s32 reloaded = s16_at(game, table + 2u * static_cast<u32>(i));
                func_08AEF1A8(game, static_cast<u32>(reloaded));
            }
        }
        const u32 previous = word(game, node);
        if (previous != node) {
            put(game, previous + 0x4u, word(game, node + 0x4u));
            const u32 next = word(game, node + 0x4u);
            put(game, node + 0x4u, node);
            put(game, next, previous);
            put(game, node, node);
        }
        const u32 head = word(game, 0x08D409A4u);
        put(game, node + 0x4u, 0x08D409A4u);
        put(game, head + 0x4u, node);
        const u32 back = word(game, node + 0x4u);
        put(game, node, head);
        put(game, back, node);
        return 0u;
    }
    const u32 first_slot = word(game, frame.at(0u));
    put(game, node + 0x10u, owner);
    put(game, node + 0x8u, first_slot);
    const u32 link = node + 0x14u;
    put(game, link + 0xCu, 0u);
    put(game, link + 0x4u, link);
    put(game, link + 0x8u, minus_one);
    put(game, node + 0x14u, link);
    put8(game, node + 0x53u, 0xCu);
    put16(game, node + 0x4Cu, 0x1000u);
    put8(game, node + 0x36u, static_cast<u32>(count));
    put(game, node + 0x24u, 0u);
    put(game, node + 0x28u, 0u);
    put(game, node + 0x2Cu, 0u);
    put(game, node + 0x30u, 0u);
    const u32 second_slot = word(game, frame.at(0x4u));
    put8(game, node + 0x52u, 0xCu);
    put16(game, node + 0x34u, second_slot);
    put16(game, node + 0x40u, 0x1000u);
    put16(game, node + 0x48u, 0x1000u);
    put16(game, node + 0x4Au, 0x1000u);
    put16(game, node + 0x44u, 0x1000u);
    put16(game, node + 0x46u, 0x1000u);
    put(game, node + 0x3Cu, 0u);
    put16(game, node + 0x42u, 0u);
    put8(game, node + 0x50u, 0u);
    put8(game, node + 0x51u, 0u);
    func_08AE68D8(game, node + 0x5Cu);
    put16(game, node + 0x5Cu, minus_one);
    const u32 reloaded_second = word(game, frame.at(0x4u));
    put(game, node + 0xA8u, 0u);
    put(game, node + 0xACu, 0u);
    put(game, node + 0xB0u, 0u);
    put(game, node + 0xB4u, 0u);
    func_08ADC1CC(game, reloaded_second);
    const u32 current = word(game, node);
    if (current != node) {
        put(game, current + 0x4u, word(game, node + 0x4u));
        const u32 next = word(game, node + 0x4u);
        put(game, node + 0x4u, node);
        put(game, next, current);
        put(game, node, node);
    }
    const u32 head = word(game, owner + 0x18u);
    put(game, node + 0x4u, owner + 0x18u);
    put(game, head + 0x4u, node);
    const u32 flags = word(game, owner + 0xCu);
    const u32 back = word(game, node + 0x4u);
    put(game, node, head);
    put(game, owner + 0xCu, flags | 0x2u);
    put(game, back, node);
    return node;
}

// Creates a voice group from the record 0x08ADBE98(kind, mode) finds: builds a parameter block on the stack, lets
// 0x08AE70C0 allocate the result, starts each of its voices and fills in the result. Returns it, or 0.
// a0 = object, a1 = context, a2 = kind, a3 = mode, t0 = first, t1 = count, t2 = second, t3 = third.
GT_FUNCTION(0x08AE7618u, func_08AE7618, Word,
            (Game &game, u32 object, u32 context, u32 kind, u32 mode, u32 first, u32 count, u32 second, u32 third)) {
    Frame frame(game, 0xA0u);
    Saved saved(game.rt, game.ctx, frame,
                {{22u, 0x88u}, {21u, 0x84u}, {20u, 0x80u}, {19u, 0x7Cu}, {18u, 0x78u}, {16u, 0x70u}, {31u, 0x94u},
                 {30u, 0x90u}, {23u, 0x8Cu}, {17u, 0x74u}});
    put(game, frame.at(0x64u), object);
    put(game, frame.at(0x68u), context);
    put(game, frame.at(0x6Cu), mode);
    const u32 record = func_08ADBE98(game, kind, mode, frame.at(0x60u));
    if (record == 0u) {
        return 0u;
    }
    u32 source_step = 0u;  // added to the record's word index for every voice
    u32 layer_step = 1u;   // added to the block's word +0x1C for every voice
    s32 value;             // the block's word +0x20
    s32 voices;
    if ((word(game, record) & 1u) != 0u) {
        voices = s8_at(game, record + 9u);
        value = 1;
        source_step = 1u;
        layer_step = 0u;
    } else if (s8_at(game, record + 8u) == 4) {
        value = s8_at(game, record + 9u);
        voices = 1;
    } else {
        voices = s8_at(game, record + 9u);
        value = voices;
    }

    const u32 node = word(game, word(game, frame.at(0x64u)) + 0x10u);
    put(game, frame.at(4u), first);
    put(game, frame.at(0u), word(game, node + 8u));
    if (signed_of(count) >= 0x80) {
        put(game, frame.at(8u), count | 0x08000000u);
    } else if (signed_of(count) <= 0) {
        put(game, frame.at(8u), 0u);
    } else {
        put(game, frame.at(8u), (kind << 16) | count | 0x04000000u);
    }
    put(game, frame.at(0xCu), second);
    put(game, frame.at(0x10u), third);
    put(game, frame.at(0x14u), static_cast<u32>(s16_at(game, node + 0x20u)));
    const u32 type = static_cast<u32>(s8_at(game, record + 8u));
    put(game, frame.at(0x20u), static_cast<u32>(value));
    put(game, frame.at(0x18u), type);
    put(game, frame.at(0x24u), word(game, record + 0x10u));
    put(game, frame.at(0x28u), word(game, record + 0x14u));
    put(game, frame.at(0x30u), word(game, record + 0x1Cu));
    const u32 loop_value = word(game, record + 0x20u);
    put(game, frame.at(0x34u), loop_value);
    put(game, frame.at(0x38u), word(game, record + 0x24u));
    const u32 field_28 = word(game, record + 0x28u);
    put(game, frame.at(0x40u), 0u);
    put(game, frame.at(0x3Cu), field_28);
    const u32 looked_up = word(game, frame.at(0x60u));
    const u32 field_2C = word(game, record + 0x2Cu);
    put(game, frame.at(0x48u), looked_up);
    put(game, frame.at(0x44u), field_2C);
    put(game, frame.at(0x4Cu), static_cast<u32>(s16_at(game, node + 0x22u)));
    if ((u8_at(game, node + 0x11u) & 0x10u) != 0u) {
        put(game, frame.at(0x3Cu), loop_value);
        put(game, frame.at(0x38u), 0u);
    }
    if ((u8_at(game, node + 0x11u) & 0x20u) != 0u) {
        put(game, frame.at(0x3Cu), 0xFFFFFFFFu);
        put(game, frame.at(0x38u), 0xFFFFFFFFu);
    }
    put(game, frame.at(0x50u), bit_field(u8_at(game, node + 0x11u), 6u, 1u));

    const u32 result = func_08AE70C0(game, word(game, frame.at(0x64u)), word(game, frame.at(0x68u)), kind, static_cast<u32>(voices), frame.at(0u));
    if (result == 0u) {
        return 0u;
    }
    put(game, result + 0x3Cu, word(game, frame.at(0x30u)));
    u32 layer = 0u;
    u32 source = 0u;
    for (s32 remaining = voices; remaining > 0; --remaining) {
        const u32 voice = result + 0x38u + static_cast<u32>(voices - remaining) * 2u;
        put(game, frame.at(0x1Cu), layer);
        put(game, frame.at(0x2Cu), word(game, record + 0x30u + source * 4u));
        const u32 id = static_cast<u32>(s16_at(game, voice));
        layer += layer_step;
        source += source_step;
        func_08AEF874(game, id, 0u, frame.at(0u), 0u);
        func_08AEF874(game, static_cast<u32>(s16_at(game, voice)), 7u, 0u, 0u);
    }
    put16(game, result + 0x48u, u16_at(game, record + 0x18u));
    put16(game, result + 0x4Au, u16_at(game, record + 0x1Au));
    const s32 samples = signed_of(word(game, record + 0xCu) << 12);
    put16(game, result + 0x4Cu, static_cast<u32>(samples / 44100));
    if ((word(game, record) & 4u) != 0u) {
        const u32 converted = func_08ADCEC4(game, kind, word(game, frame.at(0x6Cu)), result + 0x30u);
        put(game, result + 0x2Cu, converted);
    }
    put(game, result + 0x54u, word(game, frame.at(0x38u)));
    const u32 loop_end = word(game, frame.at(0x3Cu));
    put(game, result + 0x28u, record);
    put(game, result + 0x58u, loop_end);
    return result;
}

// a0 = record of 12-byte entries from +0x1A, a1 = float array, f12 = scale: for the four entries whose halfword +6 is
// set, adds scale * (s16)+8 * 0x08CB6140 * 0x08CB6144 / (s16)+0xA to the float at a1 and stores its fractional part.
GT_FUNCTION(0x08AE87F8u, func_08AE87F8, Void, (Game &game, u32 a0, u32 slot, float scale)) {
    const float k1 = float_at(game, 0x08CB6140u);
    const float k2 = float_at(game, 0x08CB6144u);
    u32 record = a0 + 0x1Au;
    for (s32 i = 3; i >= 0; --i) {
        if (s16_at(game, record + 6u) != 0) {
            const float numerator = static_cast<float>(s16_at(game, record + 8u));
            const float scaled = psp_mul(psp_mul(psp_mul(scale, numerator), k1), k2);
            const float term = scaled / static_cast<float>(s16_at(game, record + 0xAu));
            const float total = float_at(game, slot) + term;
            const float whole = static_cast<float>(gt::trunc_word(total));  // trunc.w.s then cvt.s.w
            put_float(game, slot, total - whole);
        }
        record += 0xCu;
        slot += 4u;
    }
}

} // namespace gt::game
