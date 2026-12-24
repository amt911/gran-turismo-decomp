// Structured rewrites of functions from 089343A8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089343A8_r2124 {

using namespace gt::game::structured;

// Looks up the 64-bit id at self (a0) of the given kind (a1); returns 1 when it is not (-1,-1), the lookup finds it,
// kind is 20 and the copy's words +0xB8/+0xBC are both -1, else 0.
void func_089343A8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 kind = argument(ctx, 1);
    GuestFrame frame(ctx, 0x100u);
    const Saved saved(rt, ctx, frame, {{16u, 0xF0u}, {31u, 0xF8u}, {17u, 0xF4u}});
    const u32 manager = call(rt, ctx, 0x089363FCu);
    call(rt, ctx, 0x08936584u, {manager, kind, word(rt, self), word(rt, self + 4u), frame.at(0u)});
    if (word(rt, frame.at(0u)) == 0xFFFFFFFFu && word(rt, frame.at(4u)) == 0xFFFFFFFFu) {
        give(ctx, 0u);
        return;
    }
    const u32 owner = call(rt, ctx, 0x089363FCu);
    if (call(rt, ctx, 0x089368DCu, {owner, kind, word(rt, frame.at(0u)), word(rt, frame.at(4u))}) == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 owner2 = call(rt, ctx, 0x089363FCu);
    call(rt, ctx, 0x08936584u, {owner2, kind, word(rt, frame.at(0u)), word(rt, frame.at(4u)), frame.at(0x20u)});
    if (kind != 20u) {
        give(ctx, 0u);
        return;
    }
    give(ctx, word(rt, frame.at(0xB8u)) == 0xFFFFFFFFu && word(rt, frame.at(0xBCu)) == 0xFFFFFFFFu ? 1u : 0u);
}

// Resolves the record (a0) through 0x089363FC / 0x08936584 / 0x089368DC and compares 48 word pairs with the copy;
// answers 0 when the key is all-ones, the lookup fails, a pair differs, +0xF0 is not -1, the words +0xF4..+0x104 are
// not all equal to +0xF0, or byte +0x15E is set; else 1.
void func_089344D8(Runtime &rt, AllegrexContext &ctx) {
    const u32 record = argument(ctx, 0);
    GuestFrame frame(ctx, 0x100u);
    const Saved saved(rt, ctx, frame, {{16u, 0xF0u}, {31u, 0xF4u}});

    const u32 reader = call(rt, ctx, 0x089363FCu);
    call(rt, ctx, 0x08936584u, {reader, 0u, word(rt, record), word(rt, record + 4u), frame.at(0u)});
    if (word(rt, frame.at(0u)) == 0xFFFFFFFFu && word(rt, frame.at(4u)) == 0xFFFFFFFFu) {
        give(ctx, 0u);
        return;
    }
    const u32 lookup_reader = call(rt, ctx, 0x089363FCu);
    if (call(rt, ctx, 0x089368DCu, {lookup_reader, 0u, word(rt, frame.at(0u)), word(rt, frame.at(4u))}) == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 copy_reader = call(rt, ctx, 0x089363FCu);
    call(rt, ctx, 0x08936584u, {copy_reader, 0u, word(rt, frame.at(0u)), word(rt, frame.at(4u)), frame.at(0x20u)});

    static const u32 kPairs[][2] = {
        {0x18u, 0x20u}, {0x1Cu, 0x24u}, {0x20u, 0x28u}, {0x24u, 0x2Cu}, {0x28u, 0x48u}, {0x2Cu, 0x4Cu},
        {0x30u, 0x78u}, {0x34u, 0x7Cu}, {0x38u, 0x68u}, {0x3Cu, 0x6Cu}, {0x40u, 0x70u}, {0x44u, 0x74u},
        {0x48u, 0x30u}, {0x4Cu, 0x34u}, {0x50u, 0xD8u}, {0x54u, 0xDCu}, {0x68u, 0x60u}, {0x6Cu, 0x64u},
        {0x70u, 0x58u}, {0x74u, 0x5Cu}, {0x78u, 0x50u}, {0x7Cu, 0x54u}, {0x80u, 0x90u}, {0x84u, 0x94u},
        {0x88u, 0x98u}, {0x8Cu, 0x9Cu}, {0x90u, 0xA0u}, {0x94u, 0xA4u}, {0x98u, 0xA8u}, {0x9Cu, 0xACu},
        {0xA0u, 0x80u}, {0xA4u, 0x84u}, {0xA8u, 0x88u}, {0xACu, 0x8Cu}, {0xB0u, 0xC8u}, {0xB4u, 0xCCu},
        {0xB8u, 0xC0u}, {0xBCu, 0xC4u}, {0xC0u, 0xD0u}, {0xC4u, 0xD4u}, {0xC8u, 0xB8u}, {0xCCu, 0xBCu},
        {0xD0u, 0xB0u}, {0xD4u, 0xB4u}, {0xD8u, 0x38u}, {0xDCu, 0x3Cu}, {0xE0u, 0x40u}, {0xE4u, 0x44u},
    };
    for (const auto &pair : kPairs) {
        if (word(rt, record + pair[0]) != word(rt, frame.at(pair[1]))) {
            give(ctx, 1u);
            return;
        }
    }
    const u32 marker = word(rt, record + 0xF0u);
    if (marker != 0xFFFFFFFFu) {
        give(ctx, 1u);
        return;
    }
    for (u32 offset = 0xF4u; offset != 0x108u; offset += 4u) {
        if (word(rt, record + offset) != marker) {
            give(ctx, 1u);
            return;
        }
    }
    if (u8_at(rt, record + 0x15Eu) != 0u) {
        give(ctx, 1u);
        return;
    }
    give(ctx, 0u);
}

// Unpacks a block into destination (a2) from packed (a1) for reader (a0): the top two bits of the header byte pick the kind.
// Kind 1 copies the bytes that follow, kind 0 copies what 0x089396D8 finds, kind 2 also patches the flagged bytes.
void func_089396F8(Runtime &rt, AllegrexContext &ctx) {
    const u32 reader = argument(ctx, 0);
    const u32 packed = argument(ctx, 1);
    const u32 destination = argument(ctx, 2);
    u32 tail_source = 0u;
    u32 count = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        count = word(rt, word(rt, reader + 4u) + 0x18u);
        const u32 header = u8_at(rt, packed);
        const u32 kind = header >> 6;
        const u32 masked = header & 0x3Fu;
        if (kind == 1u) {
            tail_source = packed + 1u;
            give(ctx, 1u);
        } else if (kind == 0u) {
            tail_source = call(rt, ctx, 0x089396D8u, {reader, masked});
        } else if (kind == 2u) {
            const u32 length = call(rt, ctx, 0x089396D8u, {reader, masked});
            call(rt, ctx, 0x08B79A88u, {destination, length, count});
            const s32 total = signed_of(count);
            // When count <= 0 v0 stays at (count & 7) != 0; the loop leaves it at 0.
            u32 result = (count & 7u) != 0u ? 1u : 0u;
            if (total > 0) {
                u32 source = packed + 1u + static_cast<u32>((total + 7) / 8);
                for (s32 i = 0; i != total; ++i) {
                    const u32 bit_byte = u8_at(rt, packed + 1u + (i >> 3));
                    if (((bit_byte >> (i & 7)) & 1u) != 0u) {
                        put8(rt, destination + static_cast<u32>(i), u8_at(rt, source));
                        source += 1u;
                    }
                    result = 0u;
                }
            }
            give(ctx, result);
            return;
        } else {
            // bnez jumps to the epilogue with v0 = 2 from the failed `kind == 2` test.
            give(ctx, 2u);
            return;
        }
    }
    tail_call(ctx, 0x08B79A88u, {destination, tail_source, count});
}

// Fills a 12-byte transform from 0x0893C780(self, 0): the record's +0x10, +0x18 + 0.5 and -(+0x14) (record = word(self + 8)).
void func_0893E0A4(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    Saved saved(rt, ctx, frame, {{16u, 0x0u}});
    const u32 record = word(rt, argument(ctx, 0) + 8u);
    const u32 buffer = call(rt, ctx, 0x0893C780u, {argument(ctx, 0), 0u});
    const float x = float_at(rt, record + 0x10u);
    const float y = float_at(rt, record + 0x18u) + 0.5f;
    const float z = -float_at(rt, record + 0x14u);
    put_float(rt, buffer, x);
    put_float(rt, buffer + 8u, z);
    put_float(rt, buffer + 4u, y);
}

// Scales the float at +0x4A8 of the 0x268-byte slots of the object (a0): slots 0-2 for mode (a1) 0, 3-5 for mode 1, else all
// six; zero floats are left alone. Byte +0x13E2 then says whether the floats at +0x4B0 and +0xBE8 differ.
void func_08942548(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 mode = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    s32 first = 0;
    s32 end = 3;
    if (mode == 1u) {
        first = 3;
        end = 6;
    } else if (mode != 0u) {
        end = 6;
    }
    u32 slot = object + static_cast<u32>(first) * 0x268u + 0x4A0u;
    u32 index = static_cast<u32>(first);
    for (s32 count = first; count != end; ++count, ++index, slot += 0x268u) {
        const float stored = float_at(rt, slot + 8u);
        if (stored == 0.0f) {
            give(ctx, 0u);
            continue;
        }
        const u32 pair = index / 3u;
        const float half = float_at(rt, object + 0x13D0u + pair * 4u) * 0.5f;
        const float input = half + float_at(rt, object + 0x3A4u + pair * 116u);
        give(ctx, object + pair * 116u);
        const float mixed = call_float(rt, ctx, 0x08946C58u, {object, pair * 2u}, {input});
        const float before = float_at(rt, slot + 8u);
        const float factor = call_float(rt, ctx, 0x089467ACu, {slot + 0x22Cu}, {mixed});
        put_float(rt, slot + 8u, before * factor);
    }
    const float left = float_at(rt, object + 0x4B0u);
    const float right = float_at(rt, object + 0xBE8u);
    put8(rt, object + 0x13E2u, 0u);
    if (!(left == right)) {
        give(ctx, 1u);
        put8(rt, object + 0x13E2u, 1u);
    }
}

} // namespace st_089343A8_r2124
} // namespace gt::game

GT_DECOMP(0x089343A8u, gt::game::st_089343A8_r2124::func_089343A8, gt::ReturnKind::Word);
GT_DECOMP(0x089344D8u, gt::game::st_089343A8_r2124::func_089344D8, gt::ReturnKind::Word);
GT_DECOMP(0x089396F8u, gt::game::st_089343A8_r2124::func_089396F8, gt::ReturnKind::Word);
GT_DECOMP(0x0893E0A4u, gt::game::st_089343A8_r2124::func_0893E0A4, gt::ReturnKind::Word);
GT_DECOMP(0x08942548u, gt::game::st_089343A8_r2124::func_08942548, gt::ReturnKind::Word);
