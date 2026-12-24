// Structured rewrites of functions from 08C437F8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C437F8 {

using namespace gt::game::structured;

namespace {

// The stream's values are little-endian and unaligned.
static u32 stream_half_468(Runtime &rt, u32 address) { return u8_at(rt, address) | u8_at(rt, address + 1u) << 8; }
static float stream_float_468(Runtime &rt, u32 address) { return float_of(unaligned_word(rt, address)); }
// Moves the cursor to `at`, then past the signed 16-bit displacement found there.
static void jump_relative_468(Runtime &rt, u32 cursor, u32 at) {
    put(rt, cursor, at);
    const s32 displacement = static_cast<s16>(stream_half_468(rt, at));
    put(rt, cursor, at + 2u + static_cast<u32>(displacement));
}

} // namespace

// Runs one command of a display-list stream: a0 = self, a1 = its data word, a2 = index, a3 = context, t0 = address of
// the stream cursor, t1 = mode. Answers 0 at the end-of-block command and 1 otherwise.
void func_08C437F8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 data = argument(ctx, 1);
    const u32 index = argument(ctx, 2);
    const u32 context = argument(ctx, 3);
    const u32 cursor = argument(ctx, 4);
    const u32 mode = argument(ctx, 5);
    GuestFrame frame(ctx, 0x40u);
    const u32 start = word(rt, cursor);
    const u32 table = word(rt, context + 0xCu);
    const u32 command = u8_at(rt, start);
    put(rt, cursor, start + 1u);

    // Entry of `table` picked by the 16-bit index of the command.
    const auto table_entry = [&] { return table + stream_half_468(rt, start + 1u) * 4u; };
    // Hands an entry of self's array of 48-byte elements to 0x08AF8624.
    const auto draw_element = [&](u32 element) {
        call(rt, ctx, 0x08AF8624u, {word(rt, self + 0x38u) + element * 48u, word(rt, data)});
    };

    switch (command) {
    case 0:  // end of the block
        give(ctx, 0u);
        return;

    case 2: {
        const u32 value = stream_half_468(rt, start + 1u);
        put(rt, cursor, start + 3u);
        call(rt, ctx, 0x08AFA208u, {self, word(rt, data), 1u, value, context});
        break;
    }

    case 3: {
        const u32 element = u8_at(rt, start + 1u);
        put(rt, cursor, start + 2u);
        draw_element(element);
        break;
    }

    case 4: {
        const u32 element = stream_half_468(rt, start + 1u);
        put(rt, cursor, start + 3u);
        draw_element(element);
        break;
    }

    case 5: {  // skip as many two-byte displacements as the code selects, and follow the next one
        const s32 code = static_cast<s16>(stream_half_468(rt, start + 1u));
        put(rt, cursor, start + 3u);
        const u32 count = u8_at(rt, start + 3u);
        put(rt, cursor, start + 4u);
        s32 row = 0;
        if (code < 10000) {
            const u32 object = word(rt, context + 4u);
            row = signed_of(call_virtual(rt, ctx, object, 0x10u, {object, static_cast<u32>(code), table, context}));
        } else if (code == 10000) {
            if (word(rt, 0x08D472B0u) == 1u) row = 1;
            else if (mode == 5u) row = 2;
        } else if (code == 10001) {
            if (mode == 1u || mode == 4u) row = 1;
            else if (mode == 2u) row = 2;
        } else if (code == 10002) {
            if (word(rt, 0x08D47268u) == 0u) row = 1;
            else if (word(rt, 0x08D47264u) == 1u) row = 2;
        }
        const u32 base = word(rt, cursor);
        if (row < signed_of(count)) {
            jump_relative_468(rt, cursor, base + static_cast<u32>(row) * 2u);
        } else {
            put(rt, cursor, base + count * 2u);
        }
        break;
    }

    case 6: {
        const u32 value = u8_at(rt, start + 1u);
        put(rt, cursor, start + 2u);
        const u32 object = word(rt, context + 4u);
        call_virtual(rt, ctx, object, 0x10u, {object, value, table, context});
        break;
    }

    case 7: {
        const s32 value = static_cast<s16>(stream_half_468(rt, start + 1u));
        put(rt, cursor, start + 3u);
        const u32 object = word(rt, context + 4u);
        call_virtual(rt, ctx, object, 0x10u, {object, static_cast<u32>(value), table, context});
        break;
    }

    case 8: {  // a 12-byte block and a float give a spacing, which yields the index of the displacement to follow
        u32 next = start + 1u;
        float spacing = 0.0f;
        if (u8_at(rt, 0x08CE0A0Du) != 0u) {
            u32 block = 0u;
            const u32 object = word(rt, context + 4u);
            if (object != 0u) block = call_virtual(rt, ctx, object, 0x14u, {object, index, table, context});
            if (block == 0u) {
                put(rt, frame.at(0u), unaligned_word(rt, start + 1u));
                put(rt, frame.at(4u), unaligned_word(rt, start + 5u));
                put(rt, frame.at(8u), unaligned_word(rt, start + 9u));
                block = frame.at(0u);
            }
            const float value = stream_float_468(rt, start + 0xDu);
            const float scale = call_float(rt, ctx, 0x08B5420Cu, {block, word(rt, 0x08CE0A08u)});
            spacing = psp_mul(value, scale) * 1000.0f;
            next = word(rt, cursor);
        }
        next += 0x10u;
        put(rt, cursor, next);
        const u32 object = word(rt, context + 4u);
        s32 row;
        if (object != 0u) {
            row = signed_of(call_virtual(rt, ctx, object, 0x18u, {object}, {spacing}));
            next = word(rt, cursor);
        } else {
            row = signed_of(call(rt, ctx, 0x08AF826Cu, {0u}, {spacing}));
        }
        const u32 count = u8_at(rt, next);
        if (row >= signed_of(count)) row = signed_of(count - 1u);
        jump_relative_468(rt, cursor, next + 1u + static_cast<u32>(row) * 2u);
        break;
    }

    case 9:  // skip forward by a byte
        put(rt, cursor, start + 2u + u8_at(rt, start + 1u));
        break;

    case 10:  // signed 16-bit jump
        jump_relative_468(rt, cursor, start + 1u);
        break;

    case 11: {  // a run of 12-byte entries, followed by a jump taken when they are not accepted
        const u32 count = u8_at(rt, start + 1u);
        put(rt, cursor, start + 2u + count * 12u);
        if ((word(rt, context + 0x28u) & 1u) == 0u && call(rt, ctx, 0x08B543B4u, {count, start + 2u}) == 0u) {
            jump_relative_468(rt, cursor, word(rt, cursor));
        } else {
            put(rt, cursor, word(rt, cursor) + 2u);
        }
        break;
    }

    case 13: {
        const u32 value = u8_at(rt, start + 1u);
        put(rt, cursor, start + 2u);
        call(rt, ctx, 0x08B56A00u, {value});
        break;
    }

    case 14:
        call(rt, ctx, 0x08B569A0u);
        break;

    case 15:
        call(rt, ctx, 0x08B56940u);
        break;

    case 16:
        call(rt, ctx, 0x08B568DCu, {start + 1u});
        put(rt, cursor, word(rt, cursor) + 0x40u);
        break;

    case 17:
        call(rt, ctx, 0x08B565F8u, {start + 1u});
        put(rt, cursor, word(rt, cursor) + 0x40u);
        break;

    case 18:
    case 19: {
        const float x = stream_float_468(rt, start + 1u);
        const float y = stream_float_468(rt, start + 5u);
        const float z = stream_float_468(rt, start + 9u);
        put(rt, cursor, start + 0xDu);
        call(rt, ctx, command == 18u ? 0x08B56364u : 0x08B562E0u, {}, {x, y, z});
        break;
    }

    case 20: {
        const float x = stream_float_468(rt, start + 1u);
        const float y = stream_float_468(rt, start + 5u);
        const float z = stream_float_468(rt, start + 9u);
        const float w = stream_float_468(rt, start + 0xDu);
        put(rt, cursor, start + 0x11u);
        call(rt, ctx, 0x08B56250u, {}, {x, y, z, w});
        break;
    }

    case 21:
    case 22:
    case 23: {
        const float value = stream_float_468(rt, start + 1u);
        put(rt, cursor, start + 5u);
        const u32 setter = command == 21u ? 0x08B56128u : command == 22u ? 0x08B5606Cu : 0x08B55FB0u;
        call(rt, ctx, setter, {}, {value});
        break;
    }

    case 26:
    case 34:
    case 69:
        put(rt, cursor, start + 2u);
        break;

    case 29:
    case 53:
    case 65:
        put(rt, cursor, start + 3u);
        break;

    case 37:
    case 57:
    case 58:
        put(rt, cursor, start + 9u);
        break;

    case 43:
    case 66:
    case 67:
        put(rt, cursor, start + 5u);
        break;

    case 45: {
        const u32 entry = table_entry();
        put(rt, cursor, start + 3u);
        call(rt, ctx, 0x08B565F8u, {entry});
        break;
    }

    case 46:
    case 47: {
        const u32 entry = table_entry();
        put(rt, cursor, start + 3u);
        const float x = float_at(rt, entry);
        const float y = float_at(rt, entry + 4u);
        const float z = float_at(rt, entry + 8u);
        call(rt, ctx, command == 46u ? 0x08B56364u : 0x08B562E0u, {}, {x, y, z});
        break;
    }

    case 49: {
        const u32 entry = table_entry();
        put(rt, cursor, start + 3u);
        const float x = float_at(rt, entry);
        const float y = float_at(rt, entry + 4u);
        const float z = float_at(rt, entry + 8u);
        const float w = float_at(rt, entry + 0xCu);
        call(rt, ctx, 0x08B56250u, {}, {x, y, z, w});
        break;
    }

    case 50:
    case 51:
    case 52: {
        const u32 entry = table_entry();
        put(rt, cursor, start + 3u);
        const u32 setter = command == 50u ? 0x08B56128u : command == 51u ? 0x08B5606Cu : 0x08B55FB0u;
        call(rt, ctx, setter, {}, {float_at(rt, entry)});
        break;
    }

    case 54: {  // a table value picks one of `count` displacements; out of range skips them all
        const u32 entry = table_entry();
        put(rt, cursor, start + 3u);
        const s32 row = s32_at(rt, entry);
        const u32 count = u8_at(rt, start + 3u);
        put(rt, cursor, start + 4u);
        if (row >= 0 && row < signed_of(count)) {
            jump_relative_468(rt, cursor, start + 4u + static_cast<u32>(row) * 2u);
        } else {
            put(rt, cursor, start + 4u + count * 2u);
        }
        break;
    }

    case 55:
    case 56:
        put(rt, cursor, start + 0x11u);
        break;

    case 59: {
        const u32 element = u8_at(rt, start + 1u);
        put(rt, cursor, start + 3u);
        draw_element(element);
        break;
    }

    case 60: {
        const u32 element = stream_half_468(rt, start + 1u);
        put(rt, cursor, start + 5u);
        draw_element(element);
        break;
    }

    case 62:
        call(rt, ctx, 0x08B569A0u);
        put(rt, cursor, word(rt, cursor) + 2u);
        break;

    case 68: {  // two blocks of three floats, each to its own setter
        const float x = stream_float_468(rt, start + 1u);
        const float y = stream_float_468(rt, start + 5u);
        const float z = stream_float_468(rt, start + 9u);
        put(rt, cursor, start + 0xDu);
        call(rt, ctx, 0x08B56364u, {}, {x, y, z});
        const u32 second = word(rt, cursor);
        const float second_x = stream_float_468(rt, second);
        const float second_y = stream_float_468(rt, second + 4u);
        const float second_z = stream_float_468(rt, second + 8u);
        put(rt, cursor, second + 0xCu);
        call(rt, ctx, 0x08B562E0u, {}, {second_x, second_y, second_z});
        break;
    }

    case 72:
        put(rt, cursor, start + 4u);
        break;

    default:  // every other command is just its opcode byte
        break;
    }
    give(ctx, 1u);
}

} // namespace st_08C437F8
} // namespace gt::game

GT_DECOMP(0x08C437F8u, gt::game::st_08C437F8::func_08C437F8, gt::ReturnKind::Word);
