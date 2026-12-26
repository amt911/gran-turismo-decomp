// Structured rewrites of functions from 08A4DB50 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Constructor: builds the printf sink base of `object` (a1, a2 go to it), then sets vtable 0x08CD1EF8, member a1 at +0x20 and byte a2 at +0x24.
GT_FUNCTION(0x08A4DEC8u, func_08A4DEC8, Void, (Game &game, u32 object, u32 member, u32 flag)) {
    Frame frame(game, 0x10u);
    gt_libc_sink_init(game, object);
    put8(game, object + 0x24u, flag);
    put(game, object, 0x08CD1EF8u);
    put(game, object + 0x20u, member);
}

// Converts the 16-bit character code a0 through the sorted table of 6-byte ranges at 0x08CDF570. Returns (converted << 16 | code)
// and a category: 0 when found in the table, 3 for some code ranges, 1 otherwise.
GT_FUNCTION(0x08A4F5C0u, func_08A4F5C0, DoubleWord, (Game &game, u32 character)) {
    const u32 signed_character = static_cast<u32>(static_cast<s32>(static_cast<s16>(character)));
    const u32 code = character & 0xFFFFu;
    Frame frame(game, 0x30u);
    const u32 key = frame.at(6u);
    const u32 key_tail = u16_at(game, 0x08CDF648u);
    const u32 count = word(game, 0x08CDF56Cu);
    put16(game, key + 4u, key_tail);
    put16(game, key + 2u, signed_character + 1u);
    put16(game, key, code);
    const u32 found = gt_libc_bsearch(game, key, 0x08CDF570u, count, 6u, 0x08A4F4A8u);
    u32 converted = 0u;
    u32 category = 1u;
    if (found != 0u) {
        converted = (signed_character - u16_at(game, found) + u16_at(game, found + 4u)) & 0xFFFFu;
        category = 0u;
    } else if (character - 0x3131u < 0x5Eu || character - 0x3200u < 0x1Du || character - 0x3260u < 0x1Cu ||
               character == 0x327Fu || character - 0xAC00u < 0x2BA4u || character == 0xFFE6u) {
        category = 3u;
    }
    return pair(converted << 16 | code, category);
}

} // namespace gt::game

namespace gt::game {

using namespace structured;

// Forwards (a0, a1) to 0x08A4D79C with its third, fourth and fifth arguments zero.
GT_FUNCTION(0x08A4DB50u, func_08A4DB50, Void, (Game &game, u32 a0, u32 a1)) {
    func_08A4D79C(game, a0, a1, 0u, 0u, 0u);
}

// Constructor: builds the printf sink base of `object` (a1, a2 go to it), then sets vtable 0x08CD1EF8, member a1 at +0x20 and byte a2 at +0x24.
GT_FUNCTION(0x08A4DE78u, func_08A4DE78, Word, (Game &game, u32 object, u32 member, u32 flag)) {
    Frame frame(game, 0x10u);
    gt_libc_sink_init(game, object);
    put8(game, object + 0x24u, flag);
    put(game, object, 0x08CD1EF8u);
    put(game, object + 0x20u, member);
    return 0x08CD1EF8u;
}

// Builds the index of the record a0: allocates its two arrays (+8, +0xC), clears the entries, then adds every index of every
// [from, to) row of the table at 0x08CDF570 (a1, a2 go to the builder). Returns 1, or 0 when an allocation or the builder fails.
GT_FUNCTION(0x08A4FA18u, func_08A4FA18, Word, (Game &game, u32 record, u32 first_option, u32 second_option)) {
    Frame frame(game, 0x20u);
    const u32 cells = u16_at(game, record + 0x12u) * u16_at(game, record + 0x10u);
    const u32 block = static_cast<u32>(gt_libc_memalign(game, 0x10u, cells));
    put(game, record + 8u, block);
    if (block == 0u) {
        return 0u;
    }
    const u32 entry_count = u16_at(game, record + 0x10u);
    const u32 entries = static_cast<u32>(func_08B6461C(game, entry_count * 8u));
    for (u32 i = 0u; i < entry_count; ++i) {
        const u32 entry = entries + i * 8u;
        put8(game, entry, 0u);
        put8(game, entry + 1u, 0u);
        put8(game, entry + 2u, 0u);
        put8(game, entry + 3u, 0u);
        put16(game, entry + 4u, 0u);
        put16(game, entry + 6u, 0u);
    }
    put(game, record + 0xCu, entries);
    if (entries == 0u) {
        return 0u;
    }
    const u32 builder = func_08A4F8B4(game, record, first_option, second_option);
    if (builder == 0u) return builder;
    if (s32_at(game, 0x08CDF56Cu) > 0) {
        u32 row = 0x08CDF570u;
        s32 row_number = 0;
        do {
            s32 index = signed_of(u16_at(game, row));
            if (index < signed_of(u16_at(game, row + 2u))) {
                do {
                    func_08A4F784(game, record, builder, static_cast<u32>(index));
                    ++index;
                } while (index < signed_of(u16_at(game, row + 2u)));
            }
            ++row_number;
            row += 6u;
        } while (row_number < s32_at(game, 0x08CDF56Cu));
    }
    func_08A4F76C(game, record, builder);
    return 1u;
}

// Destroys the holder a0: after 0x08A4F6EC, drops the reference of its string (data pointer at +0, header of 0xC bytes before
// it) and frees it when no reference is left. The static empty string at 0x08D75298 is left alone.
GT_FUNCTION(0x08A4FC60u, func_08A4FC60, Void, (Game &game, u32 holder)) {
    Frame frame(game, 0x20u);
    func_08A4F6EC(game, holder);
    const u32 data = word(game, holder);
    const u32 header = data - 0xCu;
    if (header == 0x08D75298u) return;
    const s32 previous = signed_of(func_08B60804(game, data - 4u, 0xFFFFFFFFu));
    if (previous <= 0) func_08B93554(game, header);
}

// Stream read from memory: copies up to a3 * t0 bytes from the stream a1 {base, position, size} to a2, advances the position and
// returns the whole elements of a3 bytes read. The status at t1 is 0x80460007 without a stream, else 0.
GT_FUNCTION(0x08A50038u, func_08A50038, Word,
            (Game &game, u32, u32 stream, u32 destination, u32 element_size, u32 element_count, u32 status)) {
    Frame frame(game, 0x20u);
    put(game, status, 0x80460007u);
    if (stream == 0u) return 0u;
    u32 amount = element_size * element_count;
    const u32 position = word(game, stream + 4u);
    const u32 size = word(game, stream + 8u);
    const u32 base = word(game, stream);
    const u32 available = size - position;
    if (available < amount) amount = available;
    gt_libc_memcpy(game, destination, base + position, amount);
    put(game, stream + 4u, amount + word(game, stream + 4u));
    put(game, status, 0u);
    return element_size == 0u ? 0xFFFFFFFFu : amount / element_size;
}

// Passes {a2, a3 * t0} for the handle a1 to 0x08B0C650 and returns its result in elements of a3 bytes. The status at t1 is
// 0x80460007 without a handle, else 0.
GT_FUNCTION(0x08A501E4u, func_08A501E4, Word, (Game &game, u32, u32 handle, u32 buffer, u32 element_size, u32 element_count, u32 status)) {
    Frame frame(game, 0x20u);
    put(game, status, 0x80460007u);
    if (handle == 0u) return 0u;
    put(game, frame.at(0u), buffer);
    put(game, frame.at(4u), element_size * element_count);
    const u32 transferred = func_08B0C650(game, handle, frame.at(0u));
    put(game, status, 0u);
    return element_size == 0u ? 0xFFFFFFFFu : transferred / element_size;
}

// Refreshes the state a0 from sub-object a1 and key a2: reports the pair from 0x08A50634 when it differs from the cached one
// (+0x84, +0x88), and announces the value of 0x08A50328 when it differs from the one at +0x8C.
GT_FUNCTION(0x08A50AC0u, func_08A50AC0, Void, (Game &game, u32 state, u32 sub, u32 key)) {
    Frame frame(game, 0x20u);
    func_08A50634(game, sub, key, frame.at(0u), frame.at(4u));
    const u32 first = word(game, frame.at(0u));
    const bool first_changed = word(game, state + 0x84u) != first;
    const u32 second = word(game, frame.at(4u));
    if (first_changed || word(game, state + 0x88u) != second) {
        put(game, state + 0x84u, first);
        put(game, state + 0x88u, second);
        func_08B544B0(game, 0x08CF6930u, 0x08C8E8D0u, first, second);
    }
    const u32 current = func_08A50328(game, sub, key);
    const u32 previous = word(game, state + 0x8Cu);
    if (current == previous) return;
    put(game, state + 0x8Cu, current);
    func_08B54694(game, current, 0x08CF6930u);
    func_08B55B90(game);
}

// Draws the sprite a0 as a quad from (f12, f13) to (f14, f15) with texture coordinates (f16, f17) to (f18, f19), using the
// renderer at 0x08CF68E8; without a renderer texture it uses the template 0x08CDF758 scaled by the sprite's size.
GT_FUNCTION(0x08A50CF4u, func_08A50CF4, Void,
            (Game &game, u32 sprite, float f0, float f1, float f2, float f3, float f4, float f5, float f6, float f7)) {
    const float left = f0, top = f1;
    const float right = f2, bottom = f3;
    const float u_left = f4, v_top = f5;
    const float u_right = f6, v_bottom = f7;
    Frame frame(game, 0x80u);
    const u32 positions = frame.at(0u);
    const u32 coordinates = frame.at(0x20u);
    const u32 renderer = word(game, 0x08CF68E8u);
    const u32 texture = word(game, renderer + 0x6Cu);
    if (texture != 0u) {
        const float epsilon = float_of(0x34000000u);
        const bool four_corners = epsilon <= std::fabs(float_at(game, texture + 4u)) ||
                                  epsilon <= std::fabs(float_at(game, texture + 0xCu));
        if (!four_corners) {
            put_float(game, positions, left);
            put_float(game, positions + 4u, top);
            put_float(game, positions + 8u, right);
            put_float(game, positions + 0xCu, bottom);
            put_float(game, coordinates, u_left);
            put_float(game, coordinates + 4u, v_top);
            put_float(game, coordinates + 8u, u_right);
            put_float(game, coordinates + 0xCu, v_bottom);
            func_08B59838(game);
            func_08B53D2C(game, 6u, texture, 2u, positions, coordinates);
            return;
        }
        const float corners[4][2] = {{left, top}, {right, top}, {left, bottom}, {right, bottom}};
        const float texture_corners[4][2] = {{u_left, v_top}, {u_right, v_top}, {u_left, v_bottom}, {u_right, v_bottom}};
        for (u32 i = 0u; i < 4u; ++i) {
            put_float(game, positions + i * 8u, corners[i][0]);
            put_float(game, positions + i * 8u + 4u, corners[i][1]);
            put_float(game, coordinates + i * 8u, texture_corners[i][0]);
            put_float(game, coordinates + i * 8u + 4u, texture_corners[i][1]);
        }
        func_08B59838(game);
        func_08B53D2C(game, 4u, texture, 4u, positions, coordinates);
        return;
    }
    const float scale_y = float_at(game, renderer + 0x4Cu);
    const float scale_x = float_at(game, renderer + 0x48u);
    const float height = float_at(game, sprite + 0x80u);
    const float width = float_at(game, sprite + 0x7Cu);
    const float scaled_height = psp_mul(scale_y, height);
    const float scaled_width = psp_mul(scale_x, width);
    const u32 sprite_positions = frame.at(0x20u);
    const u32 sprite_coordinates = frame.at(0u);
    const u32 image = frame.at(0x40u);
    put_float(game, sprite_positions, left);
    put_float(game, sprite_positions + 4u, top);
    put_float(game, sprite_positions + 8u, right);
    put_float(game, sprite_positions + 0xCu, bottom);
    put_float(game, sprite_coordinates, u_left);
    put_float(game, sprite_coordinates + 4u, v_top);
    put_float(game, sprite_coordinates + 8u, u_right);
    put_float(game, sprite_coordinates + 0xCu, v_bottom);
    for (u32 offset = 0u; offset <= 0x20u; offset += 4u) put(game, image + offset, word(game, 0x08CDF758u + offset));
    put_float(game, image, width);
    put_float(game, image + 0x10u, height);
    put_float(game, image + 0x18u, scaled_width);
    put_float(game, image + 0x1Cu, scaled_height);
    func_08B59838(game);
    func_08B53D2C(game, 6u, image, 2u, sprite_positions, sprite_coordinates);
}

// Resets the object a0: clears its fields up to +0x2F (the halfword at +0x1C becomes 0x400), runs 0x08B28D34 on the member at
// +0x30 and clears the bytes +0x5C and +0x5D.
GT_FUNCTION(0x08A50EC0u, func_08A50EC0, Void, (Game &game, u32 object)) {
    Frame frame(game, 0x10u);
    put(game, object, 0u);
    put(game, object + 4u, 0u);
    put8(game, object + 8u, 0u);
    put8(game, object + 9u, 0u);
    put8(game, object + 0xAu, 0u);
    put8(game, object + 0xBu, 0u);
    put(game, object + 0xCu, 0u);
    put(game, object + 0x10u, 0u);
    put8(game, object + 0x14u, 0u);
    put16(game, object + 0x1Au, 0u);
    put8(game, object + 0x15u, 0u);
    put8(game, object + 0x16u, 0u);
    put8(game, object + 0x17u, 0u);
    put16(game, object + 0x18u, 0u);
    put16(game, object + 0x1Cu, 0x400u);
    put16(game, object + 0x1Eu, 0u);
    put(game, object + 0x20u, 0u);
    put(game, object + 0x24u, 0u);
    put(game, object + 0x28u, 0u);
    put(game, object + 0x2Cu, 0u);
    func_08B28D34(game, object + 0x30u);
    put8(game, object + 0x5Du, 0u);
    put8(game, object + 0x5Cu, 0u);
}

} // namespace gt::game
