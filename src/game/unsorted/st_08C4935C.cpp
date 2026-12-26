// Structured rewrites of functions from 08C4935C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BC.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C4935C {

using namespace gt::game::structured;

namespace {

static void put_wide_207(Runtime &rt, u32 address, u64 value) {
    put(rt, address, static_cast<u32>(value));
    put(rt, address + 4u, static_cast<u32>(value >> 32));
}

// The signed conversion 0x08B71CE0, with `bias` (the high word of a power of two, as a double) added through 0x08B71328 when the source is negative.
static u64 biased_double_207(Runtime &rt, AllegrexContext &ctx, s32 source, u32 bias) {
    u64 value = call_wide(rt, ctx, 0x08B71CE0u, {static_cast<u32>(source)});
    if (source < 0)
        value = call_wide(rt, ctx, 0x08B71328u, {static_cast<u32>(value), static_cast<u32>(value >> 32), 0u, bias});
    return value;
}

} // namespace

} // namespace st_08C4935C
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08C4935C;

// Sifts `value` down from `hole` in the heap of `count` halfword indices at `first`, keyed by a float of each index's row.
// `comparer` is {column, table}. The hole goes to the bottom, then 0x08C4929C places the value going back up towards the start.
GT_FUNCTION(0x08C4935Cu, func_08C4935C, Void, (Game &game, u32 first, u32 top, s32 count, u32 a3, u32 comparer)) {
    const u32 value = static_cast<u32>(static_cast<s16>(a3));
    Frame frame(game, 0x20u);
    const u32 column = word(game, comparer);
    const u32 table = word(game, comparer + 4u);
    u32 hole = top;
    u32 child = top * 2u + 2u;
    while (signed_of(child) < count) {
        u32 pick = child;
        const u32 right = u16_at(game, first + child * 2u);
        const u32 left = u16_at(game, first + (child - 1u) * 2u);
        u32 picked = right;
        const u32 rows = word(game, table);
        const float right_key = float_at(game, rows + static_cast<u32>(static_cast<s16>(right)) * 240u + column * 4u + 0x98u);
        const float left_key = float_at(game, rows + static_cast<u32>(static_cast<s16>(left)) * 240u + column * 4u + 0x98u);
        if (right_key < left_key) {
            pick = child - 1u;
            picked = left;
        }
        put16(game, first + hole * 2u, picked);
        hole = pick;
        child = pick * 2u + 2u;
    }
    u32 last_address = 0u;
    if (static_cast<u32>(count) == child) {
        child -= 1u;
        last_address = first + child * 2u;
        put16(game, first + hole * 2u, u16_at(game, last_address));
        hole = child;
    }
    put(game, frame.at(0u), column);
    put(game, frame.at(4u), table);
    func_08C4929C(game, first, hole, top, value, frame.at(0u));
}

// Heap sort of the halfword indices in [begin, end): the top goes to the end and 0x08C4935C sifts the displaced one into the smaller heap.
// The third argument points to the comparer {column, table}.
GT_FUNCTION(0x08C49480u, func_08C49480, Void, (Game &game, u32 begin, u32 end, u32 comparer)) {
    Frame frame(game, 0x30u);
    const s32 span = signed_of(end - begin);
    const u32 column = word(game, comparer);
    const u32 table = word(game, comparer + 4u);
    if ((span >> 1) < 2) {
        return;
    }
    s32 bytes = span - 2;
    s32 count;
    do {
        const u32 top = u16_at(game, begin);
        end -= 2u;
        const u32 value = static_cast<u32>(s16_at(game, end));
        count = bytes >> 1;
        put(game, frame.at(4u), table);
        put(game, frame.at(0u), column);
        put16(game, end, top);
        func_08C4935C(game, begin, 0u, static_cast<u32>(count), value, frame.at(0u));
        bytes -= 2;
    } while (count >= 2);
}

// Copies the 0x54-byte records of [first, last) to the destination (a null destination is skipped) and returns the destination's end.
GT_FUNCTION(0x08C49E50u, func_08C49E50, Void, (Game &game, u32 source, u32 last, u32 destination)) {
    for (; source != last; source += 0x54u, destination += 0x54u) {
        if (destination == 0u) continue;
        for (u32 offset = 0u; offset < 0x50u; offset += 0x10u) {
            const u32 word0 = word(game, source + offset);
            const u32 word1 = word(game, source + offset + 4u);
            const u32 word2 = word(game, source + offset + 8u);
            const u32 word3 = word(game, source + offset + 0xCu);
            put(game, destination + offset, word0);
            put(game, destination + offset + 4u, word1);
            put(game, destination + offset + 8u, word2);
            put(game, destination + offset + 0xCu, word3);
        }
        put(game, destination + 0x50u, word(game, source + 0x50u));
    }
}

// Copies the 6-byte records (three halfwords) of [first, last) to the destination (a null destination is skipped) and returns its end.
GT_FUNCTION(0x08C49F24u, func_08C49F24, Void, (Game &game, u32 source, u32 last, u32 destination)) {
    for (; source != last; source += 6u, destination += 6u) {
        if (destination == 0u) continue;
        const u32 x = u16_at(game, source);
        const u32 y = u16_at(game, source + 2u);
        const u32 z = u16_at(game, source + 4u);
        put16(game, destination, x);
        put16(game, destination + 2u, y);
        put16(game, destination + 4u, z);
    }
}

// Copies the 0x18-byte records of [first, last) to the destination (a null destination is skipped) and returns its end.
GT_FUNCTION(0x08C4AD94u, func_08C4AD94, Void, (Game &game, u32 source, u32 last, u32 destination)) {
    for (; source != last; source += 0x18u, destination += 0x18u) {
        if (destination == 0u) continue;
        const u32 word0 = word(game, source);
        const u32 word1 = word(game, source + 4u);
        const u32 word2 = word(game, source + 8u);
        const u32 word3 = word(game, source + 0xCu);
        const u32 word4 = word(game, source + 0x10u);
        const u32 word5 = word(game, source + 0x14u);
        put(game, destination, word0);
        put(game, destination + 4u, word1);
        put(game, destination + 8u, word2);
        put(game, destination + 0xCu, word3);
        put(game, destination + 0x10u, word4);
        put(game, destination + 0x14u, word5);
    }
}

// Converts a typed value {type token, payload pointer} to the 64-bit number stored at `out`, matching the token against each type.
// Returns 1 when converted, 0 for an unknown type (or an empty payload that no later type takes).
GT_FUNCTION(0x08C4DF20u, func_08C4DF20, Word, (Game &game, u32 descriptor, u32 out)) {
    Frame frame(game, 0x10u);
    u32 token = word(game, descriptor);
    if (token == static_cast<u32>(func_08B9DDB0(game))) {
        const u32 payload = word(game, descriptor + 4u);
        if (payload != 0u) {
            const u64 converted = func_08B70F28(game, float_at(game, payload));
            put(game, out, static_cast<u32>(converted));
            put(game, out + 4u, static_cast<u32>(converted >> 32));
            return 1u;
        }
    }
    token = word(game, descriptor);
    if (token == func_08C4D18C(game)) {
        const u32 payload = word(game, descriptor + 4u);
        if (payload != 0u) {
            const u32 high = word(game, payload + 4u);
            const u32 low = word(game, payload);
            put(game, out + 4u, high);
            put(game, out, low);
            return 1u;
        }
    }
    token = word(game, descriptor);
    if (token == func_08BC473C(game)) {
        const u32 payload = word(game, descriptor + 4u);
        if (payload != 0u) {
            put_wide_207(game, out, func_08B71CE0(game, static_cast<u32>(s8_at(game, payload))));
            return 1u;
        }
    }
    token = word(game, descriptor);
    if (token == func_08BC48B4(game)) {
        const u32 payload = word(game, descriptor + 4u);
        if (payload != 0u) {
            put_wide_207(game, out, biased_double_207(game.rt, game.ctx, s8_at(game, payload), 0x40700000u));
            return 1u;
        }
    }
    token = word(game, descriptor);
    if (token == func_08BC45C4(game)) {
        const u32 payload = word(game, descriptor + 4u);
        if (payload != 0u) {
            put_wide_207(game, out, func_08B71CE0(game, static_cast<u32>(s16_at(game, payload))));
            return 1u;
        }
    }
    token = word(game, descriptor);
    if (token == func_08BC444C(game)) {
        const u32 payload = word(game, descriptor + 4u);
        if (payload != 0u) {
            put_wide_207(game, out, biased_double_207(game.rt, game.ctx, s16_at(game, payload), 0x40F00000u));
            return 1u;
        }
    }
    token = word(game, descriptor);
    if (token == func_08BC42D4(game)) {
        const u32 payload = word(game, descriptor + 4u);
        if (payload != 0u) {
            put_wide_207(game, out, func_08B71CE0(game, word(game, payload)));
            return 1u;
        }
    }
    token = word(game, descriptor);
    if (token == static_cast<u32>(func_08B9E8D4(game))) {
        const u32 payload = word(game, descriptor + 4u);
        if (payload != 0u) {
            put_wide_207(game, out, biased_double_207(game.rt, game.ctx, s32_at(game, payload), 0x41F00000u));
            return 1u;
        }
    }
    token = word(game, descriptor);
    if (token == func_08BC415C(game)) {
        const u32 payload = word(game, descriptor + 4u);
        if (payload != 0u) {
            const u32 high = word(game, payload + 4u);
            const u32 low = word(game, payload);
            put_wide_207(game, out, func_08B6EE80(game, low, high));
            return 1u;
        }
    }
    token = word(game, descriptor);
    if (token == func_08BC3FE4(game)) {
        const u32 payload = word(game, descriptor + 4u);
        if (payload != 0u) {
            const u32 low = word(game, payload);
            const u32 high = word(game, payload + 4u);
            // 0x08B6EE4C orders the 64-bit value against zero: a positive answer means it converts directly.
            if (signed_of(func_08B6EE4C(game, low, high, 0u, 0u)) > 0) {
                put_wide_207(game, out, func_08B6EE80(game, low, high));
            } else {
                // Otherwise half of it (the lost bit kept) is converted and doubled.
                const u32 half_low = (low & 1u) | (high << 31) | (low >> 1);
                const u64 half = func_08B6EE80(game, half_low, high >> 1);
                const u32 half_first = static_cast<u32>(half);
                const u32 half_second = static_cast<u32>(half >> 32);
                put_wide_207(game, out, func_08B71328(game, half_first, half_second, half_first, half_second));
            }
            return 1u;
        }
    }
    token = word(game, descriptor);
    if (token == static_cast<u32>(func_08B9CEBC(game))) {
        const u32 payload = word(game, descriptor + 4u);
        if (payload != 0u) {
            put_wide_207(game, out, biased_double_207(game.rt, game.ctx, s8_at(game, payload), 0x40700000u));
            return 1u;
        }
    }
    token = word(game, descriptor);
    if (token == func_08BC4A2C(game)) {
        const u32 payload = word(game, descriptor + 4u);
        if (payload != 0u) {
            put_wide_207(game, out, func_08B71CE0(game, static_cast<u32>(s8_at(game, payload))));
            return 1u;
        }
    }
    return 0u;
}

// Converts a typed value {type token, payload pointer} to the boolean byte stored at `out` (one type stores its raw byte).
// Returns 1 when a type matched, 0 otherwise.
GT_FUNCTION(0x08C4E448u, func_08C4E448, Word, (Game &game, u32 descriptor, u32 out)) {
    Frame frame(game, 0x10u);
    u32 token = word(game, descriptor);
    if (token == static_cast<u32>(func_08B9DDB0(game))) {
        const u32 payload = word(game, descriptor + 4u);
        if (payload != 0u) {
            put8(game, out, float_at(game, payload) == 0.0f ? 0u : 1u);
            return 1u;
        }
    }
    token = word(game, descriptor);
    if (token == func_08C4D18C(game)) {
        const u32 payload = word(game, descriptor + 4u);
        if (payload != 0u) {
            const u32 high = word(game, payload + 4u);
            const u32 low = word(game, payload);
            const u32 differs = func_08B71A08(game, low, high, 0u, 0u);
            put8(game, out, differs != 0u ? 1u : 0u);
            return 1u;
        }
    }
    token = word(game, descriptor);
    if (token == func_08BC473C(game)) {
        const u32 payload = word(game, descriptor + 4u);
        if (payload != 0u) {
            put8(game, out, s8_at(game, payload) != 0 ? 1u : 0u);
            return 1u;
        }
    }
    token = word(game, descriptor);
    if (token == func_08BC48B4(game)) {
        const u32 payload = word(game, descriptor + 4u);
        if (payload != 0u) {
            put8(game, out, u8_at(game, payload) != 0u ? 1u : 0u);
            return 1u;
        }
    }
    token = word(game, descriptor);
    if (token == func_08BC45C4(game)) {
        const u32 payload = word(game, descriptor + 4u);
        if (payload != 0u) {
            put8(game, out, s16_at(game, payload) != 0 ? 1u : 0u);
            return 1u;
        }
    }
    token = word(game, descriptor);
    if (token == func_08BC444C(game)) {
        const u32 payload = word(game, descriptor + 4u);
        if (payload != 0u) {
            put8(game, out, u16_at(game, payload) != 0u ? 1u : 0u);
            return 1u;
        }
    }
    token = word(game, descriptor);
    if (token == func_08BC42D4(game)) {
        const u32 payload = word(game, descriptor + 4u);
        if (payload != 0u) {
            put8(game, out, word(game, payload) != 0u ? 1u : 0u);
            return 1u;
        }
    }
    token = word(game, descriptor);
    if (token == static_cast<u32>(func_08B9E8D4(game))) {
        const u32 payload = word(game, descriptor + 4u);
        if (payload != 0u) {
            put8(game, out, word(game, payload) != 0u ? 1u : 0u);
            return 1u;
        }
    }
    token = word(game, descriptor);
    if (token == func_08BC415C(game)) {
        const u32 payload = word(game, descriptor + 4u);
        if (payload != 0u) {
            const u32 high = word(game, payload + 4u);
            const u32 low = word(game, payload);
            put8(game, out, (low | high) != 0u ? 1u : 0u);
            return 1u;
        }
    }
    token = word(game, descriptor);
    if (token == func_08BC3FE4(game)) {
        const u32 payload = word(game, descriptor + 4u);
        if (payload != 0u) {
            const u32 high = word(game, payload + 4u);
            const u32 low = word(game, payload);
            put8(game, out, (low | high) != 0u ? 1u : 0u);
            return 1u;
        }
    }
    token = word(game, descriptor);
    if (token == static_cast<u32>(func_08B9CEBC(game))) {
        const u32 payload = word(game, descriptor + 4u);
        if (payload != 0u) {
            put8(game, out, u8_at(game, payload));
            return 1u;
        }
    }
    token = word(game, descriptor);
    if (token == func_08BC4A2C(game)) {
        const u32 payload = word(game, descriptor + 4u);
        if (payload != 0u) {
            put8(game, out, s8_at(game, payload) != 0 ? 1u : 0u);
            return 1u;
        }
    }
    return 0u;
}

// Checked cast of a handle: returns the held object's address + 8 when its type (virtual +8, or a default when empty) is the static at 0x08D77380,
// else 0. Both statics are built on first use under their guards.
GT_FUNCTION(0x08C4E6B0u, func_08C4E6B0, Word, (Game &game, u32 handle)) {
    Frame frame(game, 0x20u);
    if (handle == 0u) {
        return 0u;
    }
    const u32 held = word(game, handle);
    u32 type;
    if (held != 0u) {
        type = call_virtual(game, held, 8u, {held}).v0;
    } else {
        type = 0x08D75878u;
        if (s8_at(game, 0x08D75290u) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D75290u)) != 0u) {
            put(game, 0x08D75878u + 4u, 0u);
            put(game, 0x08D75878u + 8u, 0u);
            put(game, 0x08D75878u, 0u);
            func_08B64494(game, 0x08D75290u);
        }
    }
    if (s8_at(game, 0x08D77378u) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D77378u)) != 0u) {
        put(game, 0x08D77380u + 8u, 0u);
        put(game, 0x08D77380u + 4u, 0u);
        put(game, 0x08D77380u, 0u);
        func_08B64494(game, 0x08D77378u);
    }
    if (type != 0x08D77380u) {
        return 0u;
    }
    return word(game, handle) + 8u;
}

} // namespace gt::game
