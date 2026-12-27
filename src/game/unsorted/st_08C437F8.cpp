// Structured rewrites of functions from 08C437F8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0888.hpp"
#include "gt/types/08AF.hpp"
#include "gt/types/08C4.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"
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

} // namespace st_08C437F8
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08C437F8;

// Runs one command of a display-list stream: a0 = self, a1 = its data word, a2 = index, a3 = context, t0 = address of
// the stream cursor, t1 = mode. Answers 0 at the end-of-block command and 1 otherwise.
GT_FUNCTION(0x08C437F8u, func_08C437F8, Word, (Game &game, Ptr<Object_088853F0_1> self, Ptr<Object_08C437F8_1> data, u32 index, Ptr<Object_08AF7FF8_1> context, Ptr<Object_08C437F8_4> cursor, u32 mode)) {
    Frame frame(game, 0x40u);
    const Ptr<Object_08C437F8_base> start = cursor->f0;
    const Ptr<float> table = context->fC;
    const u32 command = start->f0;
    cursor->f0 = start + 1u;

    // Entry of `table` picked by the 16-bit index of the command.
    const auto table_entry = [&] { return table + stream_half_468(game, start + 1u) * 4u; };
    // Hands an entry of self's array of 48-byte elements to 0x08AF8624.
    const auto draw_element = [&](u32 element) {
        func_08AF8624(game, self->f38 + element * 48u, data->f0);
    };

    switch (command) {
    case 0:  // end of the block
        return 0u;

    case 2: {
        const u32 value = stream_half_468(game, start + 1u);
        cursor->f0 = start + 3u;
        func_08AFA208(game, self, data->f0, 1u, value, context);
        break;
    }

    case 3: {
        const u32 element = start->f1;
        cursor->f0 = start + 2u;
        draw_element(element);
        break;
    }

    case 4: {
        const u32 element = stream_half_468(game, start + 1u);
        cursor->f0 = start + 3u;
        draw_element(element);
        break;
    }

    case 5: {  // skip as many two-byte displacements as the code selects, and follow the next one
        const s32 code = static_cast<s16>(stream_half_468(game, start + 1u));
        cursor->f0 = start + 3u;
        const u32 count = start->f3;
        cursor->f0 = start + 4u;
        s32 row = 0;
        if (code < 10000) {
            const Ptr<Object_08AF6474_2> object = context->f4;
            row = signed_of(call_virtual(game, object, 0x10u, {object, static_cast<u32>(code), table, context}).v0);
        } else if (code == 10000) {
            if (word(game, 0x08D472B0u) == 1u) row = 1;
            else if (mode == 5u) row = 2;
        } else if (code == 10001) {
            if (mode == 1u || mode == 4u) row = 1;
            else if (mode == 2u) row = 2;
        } else if (code == 10002) {
            if (word(game, 0x08D47268u) == 0u) row = 1;
            else if (word(game, 0x08D47264u) == 1u) row = 2;
        }
        const Ptr<Object_08C437F8_base> base = cursor->f0;
        if (row < signed_of(count)) {
            jump_relative_468(game, cursor, base + static_cast<u32>(row) * 2u);
        } else {
            cursor->f0 = base + count * 2u;
        }
        break;
    }

    case 6: {
        const u32 value = start->f1;
        cursor->f0 = start + 2u;
        const Ptr<Object_08AF6474_2> object = context->f4;
        call_virtual(game, object, 0x10u, {object, value, table, context});
        break;
    }

    case 7: {
        const s32 value = static_cast<s16>(stream_half_468(game, start + 1u));
        cursor->f0 = start + 3u;
        const Ptr<Object_08AF6474_2> object = context->f4;
        call_virtual(game, object, 0x10u, {object, static_cast<u32>(value), table, context});
        break;
    }

    case 8: {  // a 12-byte block and a float give a spacing, which yields the index of the displacement to follow
        u32 next = start + 1u;
        float spacing = 0.0f;
        if (u8_at(game, 0x08CE0A0Du) != 0u) {
            u32 block = 0u;
            const Ptr<Object_08AF6474_2> object = context->f4;
            if (object != 0u) block = call_virtual(game, object, 0x14u, {object, index, table, context}).v0;
            if (block == 0u) {
                put(game, frame.at(0u), unaligned_word(game, start + 1u));
                put(game, frame.at(4u), unaligned_word(game, start + 5u));
                put(game, frame.at(8u), unaligned_word(game, start + 9u));
                block = frame.at(0u);
            }
            const float value = stream_float_468(game, start + 0xDu);
            const float scale = func_08B5420C(game, block, word(game, 0x08CE0A08u));
            spacing = psp_mul(value, scale) * 1000.0f;
            next = cursor->f0;
        }
        next += 0x10u;
        cursor->f0 = next;
        const Ptr<Object_08AF6474_2> object = context->f4;
        s32 row;
        if (object != 0u) {
            row = signed_of(call_virtual(game, object, 0x18u, {object}, {spacing}).v0);
            next = cursor->f0;
        } else {
            row = signed_of(func_08AF826C(game, spacing));
        }
        const u32 count = u8_at(game, next);
        if (row >= signed_of(count)) row = signed_of(count - 1u);
        jump_relative_468(game, cursor, next + 1u + static_cast<u32>(row) * 2u);
        break;
    }

    case 9:  // skip forward by a byte
        cursor->f0 = start + 2u + start->f1;
        break;

    case 10:  // signed 16-bit jump
        jump_relative_468(game, cursor, start + 1u);
        break;

    case 11: {  // a run of 12-byte entries, followed by a jump taken when they are not accepted
        const u32 count = start->f1;
        cursor->f0 = start + 2u + count * 12u;
        if ((context->f28 & 1u) == 0u && func_08B543B4(game, count, start + 2u) == 0u) {
            jump_relative_468(game, cursor, cursor->f0);
        } else {
            cursor->f0 = cursor->f0 + 2u;
        }
        break;
    }

    case 13: {
        const u32 value = start->f1;
        cursor->f0 = start + 2u;
        func_08B56A00(game, value);
        break;
    }

    case 14:
        func_08B569A0(game);
        break;

    case 15:
        func_08B56940(game);
        break;

    case 16:
        func_08B568DC(game, start + 1u);
        cursor->f0 = cursor->f0 + 0x40u;
        break;

    case 17:
        func_08B565F8(game, start + 1u);
        cursor->f0 = cursor->f0 + 0x40u;
        break;

    case 18:
    case 19: {
        const float x = stream_float_468(game, start + 1u);
        const float y = stream_float_468(game, start + 5u);
        const float z = stream_float_468(game, start + 9u);
        cursor->f0 = start + 0xDu;
        call_address(game, command == 18u ? 0x08B56364u : 0x08B562E0u, {}, {x, y, z});
        break;
    }

    case 20: {
        const float x = stream_float_468(game, start + 1u);
        const float y = stream_float_468(game, start + 5u);
        const float z = stream_float_468(game, start + 9u);
        const float w = stream_float_468(game, start + 0xDu);
        cursor->f0 = start + 0x11u;
        func_08B56250(game, x, y, z, w);
        break;
    }

    case 21:
    case 22:
    case 23: {
        const float value = stream_float_468(game, start + 1u);
        cursor->f0 = start + 5u;
        const u32 setter = command == 21u ? 0x08B56128u : command == 22u ? 0x08B5606Cu : 0x08B55FB0u;
        call_address(game, setter, {}, {value});
        break;
    }

    case 26:
    case 34:
    case 69:
        cursor->f0 = start + 2u;
        break;

    case 29:
    case 53:
    case 65:
        cursor->f0 = start + 3u;
        break;

    case 37:
    case 57:
    case 58:
        cursor->f0 = start + 9u;
        break;

    case 43:
    case 66:
    case 67:
        cursor->f0 = start + 5u;
        break;

    case 45: {
        const u32 entry = table_entry();
        cursor->f0 = start + 3u;
        func_08B565F8(game, entry);
        break;
    }

    case 46:
    case 47: {
        const Ptr<Vector3> entry = table_entry();
        cursor->f0 = start + 3u;
        const float x = entry->x;
        const float y = entry->y;
        const float z = entry->z;
        call_address(game, command == 46u ? 0x08B56364u : 0x08B562E0u, {}, {x, y, z});
        break;
    }

    case 49: {
        const Ptr<Vector4> entry = table_entry();
        cursor->f0 = start + 3u;
        const float x = entry->x;
        const float y = entry->y;
        const float z = entry->z;
        const float w = entry->w;
        func_08B56250(game, x, y, z, w);
        break;
    }

    case 50:
    case 51:
    case 52: {
        const Ptr<float> entry = table_entry();
        cursor->f0 = start + 3u;
        const u32 setter = command == 50u ? 0x08B56128u : command == 51u ? 0x08B5606Cu : 0x08B55FB0u;
        call_address(game, setter, {}, {*entry});
        break;
    }

    case 54: {  // a table value picks one of `count` displacements; out of range skips them all
        const Ptr<s32> entry = table_entry();
        cursor->f0 = start + 3u;
        const s32 row = *entry;
        const u32 count = start->f3;
        cursor->f0 = start + 4u;
        if (row >= 0 && row < signed_of(count)) {
            jump_relative_468(game, cursor, start + 4u + static_cast<u32>(row) * 2u);
        } else {
            cursor->f0 = start + 4u + count * 2u;
        }
        break;
    }

    case 55:
    case 56:
        cursor->f0 = start + 0x11u;
        break;

    case 59: {
        const u32 element = start->f1;
        cursor->f0 = start + 3u;
        draw_element(element);
        break;
    }

    case 60: {
        const u32 element = stream_half_468(game, start + 1u);
        cursor->f0 = start + 5u;
        draw_element(element);
        break;
    }

    case 62:
        func_08B569A0(game);
        cursor->f0 = cursor->f0 + 2u;
        break;

    case 68: {  // two blocks of three floats, each to its own setter
        const float x = stream_float_468(game, start + 1u);
        const float y = stream_float_468(game, start + 5u);
        const float z = stream_float_468(game, start + 9u);
        cursor->f0 = start + 0xDu;
        func_08B56364(game, x, y, z);
        const Ptr<Object_08C437F8_base> second = cursor->f0;
        const float second_x = stream_float_468(game, second);
        const float second_y = stream_float_468(game, second + 4u);
        const float second_z = stream_float_468(game, second + 8u);
        cursor->f0 = second + 0xCu;
        func_08B562E0(game, second_x, second_y, second_z);
        break;
    }

    case 72:
        cursor->f0 = start + 4u;
        break;

    default:  // every other command is just its opcode byte
        break;
    }
    return 1u;
}

} // namespace gt::game
