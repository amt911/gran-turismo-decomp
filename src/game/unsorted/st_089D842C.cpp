// Structured rewrites of functions from 089D842C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0896.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089D842C {

using namespace gt::game::structured;

namespace {

// Releases the reference of a reference-counted string: its count is at data - 4, its header at data - 0xC.
static void release_string_574(Runtime &rt, AllegrexContext &ctx, u32 field, u32 allocator_slot) {
    constexpr u32 kEmptyHeader = 0x08D74FD0u;
    const u32 data = word(rt, field);
    const u32 header = data - 0xCu;
    give(ctx, data);
    if (header == kEmptyHeader) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0)
        call(rt, ctx, 0x08B8542Cu, {header, allocator_slot});
}

} // namespace

} // namespace st_089D842C
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_089D842C;

// Stores the float in +0x88 when the byte at +0x8C is set, else in +0x84, then tail-calls the object's virtual +0x198.
GT_FUNCTION(0x089D842Cu, func_089D842C, Word, (Game &game, u32 object, float f0)) {
    const u32 offset = u8_at(game, object + 0x8Cu) == 0u ? 0x84u : 0x88u;
    put_float(game, object + offset, f0);
    const u32 table = word(game, object);
    low_word_before(game, table);
    return call_address(game, word(game, table + 0x198u), {object}).v0;
}

// Stores the float in +0x84 when the byte at +0x8C is set, else in +0x88, then tail-calls the object's virtual +0x198.
GT_FUNCTION(0x089D844Cu, func_089D844C, Word, (Game &game, u32 object, float f0)) {
    const u32 offset = u8_at(game, object + 0x8Cu) == 0u ? 0x88u : 0x84u;
    put_float(game, object + offset, f0);
    const u32 table = word(game, object);
    low_word_before(game, table);
    return call_address(game, word(game, table + 0x198u), {object}).v0;
}

// A float of the object's current record. With the byte at +0x8C set, the record is picked by (virtual +0x1C8) - value - 1
// and its float at +0xC is returned; otherwise virtual +0x1D0 gives the record and its float at +0x10 is returned.
GT_FUNCTION(0x089DA4E0u, func_089DA4E0, Float, (Game &game, u32 object, u32 value)) {
    Frame frame(game, 0x10u);
    if (u8_at(game, object + 0x8Cu) != 0u) {
        const u32 table = word(game, object);
        const u32 lookup = word(game, table + 0x1D0u);
        const u32 position = call_virtual(game, object, 0x1C8u, {object}).v0 - value;
        low_word_before(game, position);
        const u32 record = call_address(game, lookup, {object, position - 1u}).v0;
        return float_at(game, record + 0xCu);
    }
    const u32 record = call_virtual(game, object, 0x1D0u, {object}).v0;
    return float_at(game, record + 0x10u);
}

// Static constructor / destructor of this unit: (selector, id). Only id 0xFFFF does anything; selector 1 builds the statics
// and registers the twelve named entries, selector 0 destroys them.
GT_FUNCTION(0x089DA994u, func_089DA994, Word, (Game &game, u32 selector, u32 id)) {
    u32 result = 0u;
    {
        Frame frame(game, 0x70u);
        if (selector == 1u) {
            if (id != 0xFFFFu) return 0xFFFFu;
            func_08B28DCC(game, 0x08CF5428u);
            func_08B28DCC(game, 0x08CF5400u);
            func_08A92114(game, 0x08CF531Cu, 0x08CA7434u, 0x1C0u, 0x089DA8C4u, 0x089DBB5Cu, 0x089DA8E8u);
            constexpr u32 kTable = 0x08CDEAB8u;
            for (u32 index = 0u; index < 11u; ++index)
                put(game, kTable + index * 8u, word(game, 0x08C8CC28u - index * 4u));
            func_08B2095C(game, 0x08CF53F8u, kTable, 11u);
            result = func_0897D534(game, 0x08CF530Cu, 0x08CA7434u, 0x089DC0ECu, 0x089DB78Cu);

            struct Registration {
                u32 name, text, pair;
            };
            static constexpr Registration kRegistrations[] = {
                {0x08CF53E8u, 0x08CA7440u, 0x08C8D364u}, {0x08CF53D8u, 0x08CA744Cu, 0x08C8D35Cu},
                {0x08CF53C8u, 0x08CA7454u, 0x08C8D354u}, {0x08CF53B8u, 0x08CA745Cu, 0x08C8D34Cu},
                {0x08CF53A8u, 0x08CA7468u, 0x08C8D344u}, {0x08CF5398u, 0x08CA7474u, 0x08C8D33Cu},
                {0x08CF5388u, 0x08CA7480u, 0x08C8D334u}, {0x08CF5378u, 0x08CA7490u, 0x08C8D32Cu},
                {0x08CF5368u, 0x08CA749Cu, 0x08C8D324u}, {0x08CF5358u, 0x08CA74A8u, 0x08C8D31Cu},
                {0x08CF5348u, 0x08CA74B4u, 0x08C8D314u}, {0x08CF5338u, 0x08CA74BCu, 0x08C8D30Cu},
            };
            // Each pair of words is copied to its own stack slot, from +0x58 down.
            u32 offset = 0x58u;
            for (const Registration &entry : kRegistrations) {
                const u32 copy = frame.at(offset);
                const u32 first = word(game, entry.pair), second = word(game, entry.pair + 4u);
                put(game, copy, first);
                put(game, copy + 4u, second);
                result = func_08C0645C(game, entry.name, entry.text, copy);
                offset -= 8u;
            }
            return result;
        }
        if (selector != 0u || id != 0xFFFFu) return 0xFFFFu;
        func_08B28DC4(game, 0x08CF5400u);
    }
    return func_08B28DC4(game, 0x08CF5428u);
}

// Constructor of the object: base class, vtables, six empty 12-byte entries, an empty string, two members, the flag word at
// +0x140 and three default 16-byte records. Returns the flag word.
GT_FUNCTION(0x089DE7D4u, func_089DE7D4, Void, (Game &game, u32 object)) {
    Frame frame(game, 0x10u);
    func_0896BDF8(game, object);
    put(game, object, 0x08CBC738u);
    put(game, object + 0x38u, 0x08CBC970u);
    put(game, object + 0xE8u, word(game, 0x08C8CC04u));
    for (u32 entry = object + 0xECu; entry != object + 0x134u; entry += 0xCu) {
        put(game, entry, 0u);
        put(game, entry + 4u, 0u);
        put(game, entry + 8u, 0u);
    }
    constexpr u32 kEmptyString = 0x08D74FD0u + 0xCu;
    put(game, object + 0x134u, kEmptyString);
    func_089E4BB8(game, object + 0x138u);
    func_089E4BB8(game, object + 0x13Cu);

    // Bits 0-1 set, bits 2-12 cleared.
    const u32 flags = with_bit_field(word(game, object + 0x140u) | 3u, 0u, 2u, 11u);
    put(game, object + 0x140u, flags);
    put(game, object + 0x144u, 0u);
    const u32 first = object + 0x150u, second = object + 0x170u, third = object + 0x190u;
    put_float(game, first, 1.0f);
    put(game, first + 0x10u, 0xFFFFFFFFu);
    put_float(game, first + 4u, 1.0f);
    put_float(game, first + 8u, 1.0f);
    put_float(game, first + 0xCu, 1.0f);
    put(game, second, 0u);
    put(game, second + 0x10u, 0xFFFFFFFFu);
    put(game, second + 4u, 0u);
    put(game, second + 8u, 0u);
    put_float(game, second + 0xCu, 1.0f);
    put(game, third, 0u);
    put(game, third + 0x10u, 0xFFFFFFFFu);
    put_float(game, third + 0xCu, 1.0f);
    put(game, third + 4u, 0u);
    put(game, third + 8u, 0u);
    put(game, object + 0x1B8u, 0u);
    put(game, object + 0x1B0u, 0u);
    put(game, object + 0x1BCu, 0u);
    put(game, object + 0x1B4u, 0u);
}

// Texture-cell rectangle of a sprite sheet: clamps the column (+0x20A, count +0x208) and row (+0x20B, count +0x209), writes
// the four corner coordinates from +0x1E8 and tail-calls 0x089E00E4.
GT_FUNCTION(0x089E0188u, func_089E0188, Word, (Game &game, u32 object)) {
    const u32 columns = u8_at(game, object + 0x208u);
    u32 column = u8_at(game, object + 0x20Au);
    const s32 last_column = signed_of(columns) - 1;
    if (last_column < signed_of(column)) {
        put8(game, object + 0x20Au, static_cast<u32>(last_column));
        column = static_cast<u32>(last_column);
    }
    column &= 0xFFu;
    const u32 rows = u8_at(game, object + 0x209u);
    const float cell_width = 1.0f / static_cast<float>(columns);
    u32 row = u8_at(game, object + 0x20Bu);
    const float left_column = static_cast<float>(column);
    const s32 last_row = signed_of(rows) - 1;
    if (last_row < signed_of(row)) {
        put8(game, object + 0x20Bu, static_cast<u32>(last_row));
        row = static_cast<u32>(last_row);
    }
    const float cell_height = 1.0f / static_cast<float>(rows);
    const u32 stored_column = u8_at(game, object + 0x20Au);
    const u32 stored_row = u8_at(game, object + 0x20Bu);
    row &= 0xFFu;

    const float left = cell_width * left_column;
    const float right = cell_width * static_cast<float>(stored_column + 1u);
    const float left_again = cell_width * static_cast<float>(stored_column);
    const float bottom = cell_height * static_cast<float>(stored_row + 1u);
    const float top = cell_height * static_cast<float>(row);
    const float top_again = cell_height * static_cast<float>(stored_row);
    put_float(game, object + 0x1E8u, left);
    put_float(game, object + 0x1F0u, right);
    put_float(game, object + 0x1F8u, right);
    put_float(game, object + 0x200u, left_again);
    put_float(game, object + 0x204u, bottom);
    put_float(game, object + 0x1ECu, top);
    put_float(game, object + 0x1F4u, top_again);
    put_float(game, object + 0x1FCu, bottom);

    return func_089E00E4(game, object);
}

// Destructor: restores the vtables, destroys the six holders from +0x220 down to +0x20C, releases the strings at +0x1AC,
// +0x1A8 and +0x1A4, then runs the base destructor 0x08A08B2C.
GT_FUNCTION(0x089E2548u, func_089E2548, Word, (Game &game, u32 object)) {
    Frame frame(game, 0x20u);
    put(game, object, 0x08CBC4E0u);
    put(game, object + 0x38u, 0x08CBC71Cu);
    for (u32 offset = 0x220u; offset >= 0x20Cu; offset -= 4u) gt_core_holder_destroy(game, object + offset);
    release_string_574(game.rt, game.ctx, object + 0x1ACu, frame.at(2u));
    release_string_574(game.rt, game.ctx, object + 0x1A8u, frame.at(1u));
    release_string_574(game.rt, game.ctx, object + 0x1A4u, frame.at(0u));
    return func_08A08B2C(game, object);
}

// Constructor over base 0x089FE2F8 (object, argument): vtable, both scales at +0x18 / +0x1C to 1.0, size halfwords to zero.
GT_FUNCTION(0x089E4B34u, func_089E4B34, Word, (Game &game, u32 object, u32 a1)) {
    Frame frame(game, 0x10u);
    func_089FE2F8(game, object, a1);
    constexpr u32 kVtable = 0x08CCF8B0u;
    put_float(game, object + 0x1Cu, 1.0f);
    put(game, object, kVtable);
    put16(game, object + 0x12u, 0u);
    put16(game, object + 0x14u, 0u);
    put_float(game, object + 0x18u, 1.0f);
    return kVtable;
}

// The float 0x0896A35C(object, 0, 0, 0, &out) produces, minus the sum of the signed halves at +0x124 and +0x126.
GT_FUNCTION(0x089E4E3Cu, func_089E4E3C, Float, (Game &game, u32 object)) {
    Frame frame(game, 0x20u);
    func_0896A35C(game, object, 0u, 0u, 0u, frame.at(0u));
    const s32 sum = s16_at(game, object + 0x124u) + s16_at(game, object + 0x126u);
    return float_at(game, frame.at(0u)) - static_cast<float>(sum);
}

} // namespace gt::game
