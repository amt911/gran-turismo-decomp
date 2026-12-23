// Structured rewrites of functions from 08A4DB50 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A4DB50 {

using namespace gt::game::structured;

// Forwards (a0, a1) to 0x08A4D79C with its third, fourth and fifth arguments zero.
void func_08A4DB50(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    tail_call(ctx, 0x08A4D79Cu, {argument(ctx, 0), argument(ctx, 1), 0u, 0u, 0u});
}

// Constructor: builds the printf sink base of `object` (a1, a2 go to it), then sets vtable 0x08CD1EF8, member a1 at +0x20 and byte a2 at +0x24.
void func_08A4DE78(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 member = argument(ctx, 1);
    const u32 flag = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, guest::sink_init, {object, member, flag});
    put8(rt, object + 0x24u, flag);
    put(rt, object, 0x08CD1EF8u);
    put(rt, object + 0x20u, member);
    give(ctx, 0x08CD1EF8u);
}

// Constructor: builds the printf sink base of `object` (a1, a2 go to it), then sets vtable 0x08CD1EF8, member a1 at +0x20 and byte a2 at +0x24.
void func_08A4DEC8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 member = argument(ctx, 1);
    const u32 flag = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, guest::sink_init, {object, member, flag});
    put8(rt, object + 0x24u, flag);
    put(rt, object, 0x08CD1EF8u);
    put(rt, object + 0x20u, member);
    give(ctx, 0x08CD1EF8u);
}

// Offers the data at a1 (with selector byte a2) to the object a0. If taken and flag 0x4000 of +0x58 is set, sends the converted
// character 0x2E three times and returns 1; otherwise keeps the data's 6 bytes at +0x90 and returns 0.
void func_08A4F3CC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 data = argument(ctx, 1);
    const u32 selector = argument(ctx, 2) & 0xFFu;
    GuestFrame frame(ctx, 0x30u);
    const u32 accepted = call(rt, ctx, 0x08A4EE1Cu, {object, data, selector});
    if (accepted != 0u && (word(rt, object + 0x58u) & 0x4000u) != 0u) {
        const u64 converted = call_wide(rt, ctx, 0x08A4F5C0u, {0x2Eu});
        const u32 characters = static_cast<u32>(converted);
        put(rt, frame.at(0u), characters);
        put16(rt, frame.at(4u), static_cast<u32>(converted >> 32));
        call(rt, ctx, 0x08A4EE1Cu, {object, frame.at(0u), selector, characters});
        call(rt, ctx, 0x08A4EE1Cu, {object, frame.at(0u), selector});
        call(rt, ctx, 0x08A4EE1Cu, {object, frame.at(0u), selector});
        give(ctx, 1u);
        return;
    }
    put(rt, object + 0x90u, unaligned_word(rt, data));
    put16(rt, object + 0x94u, u16_at(rt, data + 4u));
    give(ctx, 0u);
}

// Converts the 16-bit character code a0 through the sorted table of 6-byte ranges at 0x08CDF570. Returns (converted << 16 | code)
// and a category: 0 when found in the table, 3 for some code ranges, 1 otherwise.
void func_08A4F5C0(Runtime &rt, AllegrexContext &ctx) {
    const u32 character = argument(ctx, 0);
    const u32 signed_character = static_cast<u32>(static_cast<s16>(character));
    const u32 code = character & 0xFFFFu;
    GuestFrame frame(ctx, 0x30u);
    const u32 key = frame.at(6u);
    const u32 key_tail = u16_at(rt, 0x08CDF648u);
    const u32 count = word(rt, 0x08CDF56Cu);
    put16(rt, key + 4u, key_tail);
    put16(rt, key + 2u, signed_character + 1u);
    put16(rt, key, code);
    const u32 found = call(rt, ctx, guest::bsearch, {key, 0x08CDF570u, count, 6u, 0x08A4F4A8u});
    u32 converted = 0u;
    u32 category = 1u;
    if (found != 0u) {
        converted = (signed_character - u16_at(rt, found) + u16_at(rt, found + 4u)) & 0xFFFFu;
        category = 0u;
    } else if (character - 0x3131u < 0x5Eu || character - 0x3200u < 0x1Du || character - 0x3260u < 0x1Cu ||
               character == 0x327Fu || character - 0xAC00u < 0x2BA4u || character == 0xFFE6u) {
        category = 3u;
    }
    give_pair(ctx, converted << 16 | code, category);
}

// Builds the index of the record a0: allocates its two arrays (+8, +0xC), clears the entries, then adds every index of every
// [from, to) row of the table at 0x08CDF570 (a1, a2 go to the builder). Returns 1, or 0 when an allocation or the builder fails.
void func_08A4FA18(Runtime &rt, AllegrexContext &ctx) {
    const u32 record = argument(ctx, 0);
    const u32 first_option = argument(ctx, 1);
    const u32 second_option = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    const u32 cells = u16_at(rt, record + 0x12u) * u16_at(rt, record + 0x10u);
    const u32 block = call(rt, ctx, guest::memalign, {0x10u, cells});
    put(rt, record + 8u, block);
    if (block == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 entry_count = u16_at(rt, record + 0x10u);
    const u32 entries = call(rt, ctx, 0x08B6461Cu, {entry_count * 8u});
    for (u32 i = 0u; i < entry_count; ++i) {
        const u32 entry = entries + i * 8u;
        put8(rt, entry, 0u);
        put8(rt, entry + 1u, 0u);
        put8(rt, entry + 2u, 0u);
        put8(rt, entry + 3u, 0u);
        put16(rt, entry + 4u, 0u);
        put16(rt, entry + 6u, 0u);
    }
    put(rt, record + 0xCu, entries);
    if (entries == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 builder = call(rt, ctx, 0x08A4F8B4u, {record, first_option, second_option});
    if (builder == 0u) return;
    if (s32_at(rt, 0x08CDF56Cu) > 0) {
        u32 row = 0x08CDF570u;
        s32 row_number = 0;
        do {
            s32 index = signed_of(u16_at(rt, row));
            if (index < signed_of(u16_at(rt, row + 2u))) {
                do {
                    call(rt, ctx, 0x08A4F784u, {record, builder, static_cast<u32>(index)});
                    ++index;
                } while (index < signed_of(u16_at(rt, row + 2u)));
            }
            ++row_number;
            row += 6u;
        } while (row_number < s32_at(rt, 0x08CDF56Cu));
    }
    call(rt, ctx, 0x08A4F76Cu, {record, builder});
    give(ctx, 1u);
}

// Destroys the holder a0: after 0x08A4F6EC, drops the reference of its string (data pointer at +0, header of 0xC bytes before
// it) and frees it when no reference is left. The static empty string at 0x08D75298 is left alone.
void func_08A4FC60(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x08A4F6ECu, {holder});
    const u32 data = word(rt, holder);
    const u32 header = data - 0xCu;
    give(ctx, 0x08D75298u);
    if (header == 0x08D75298u) return;
    const s32 previous = signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu}));
    if (previous <= 0) call(rt, ctx, 0x08B93554u, {header, frame.at(0u)});
}

// Stream read from memory: copies up to a3 * t0 bytes from the stream a1 {base, position, size} to a2, advances the position and
// returns the whole elements of a3 bytes read. The status at t1 is 0x80460007 without a stream, else 0.
void func_08A50038(Runtime &rt, AllegrexContext &ctx) {
    const u32 stream = argument(ctx, 1);
    const u32 destination = argument(ctx, 2);
    const u32 element_size = argument(ctx, 3);
    const u32 element_count = argument(ctx, 4);
    const u32 status = argument(ctx, 5);
    GuestFrame frame(ctx, 0x20u);
    put(rt, status, 0x80460007u);
    give(ctx, 0u);
    if (stream == 0u) return;
    u32 amount = element_size * element_count;
    const u32 position = word(rt, stream + 4u);
    const u32 size = word(rt, stream + 8u);
    const u32 base = word(rt, stream);
    const u32 available = size - position;
    if (available < amount) amount = available;
    call(rt, ctx, guest::memcpy, {destination, base + position, amount});
    put(rt, stream + 4u, amount + word(rt, stream + 4u));
    put(rt, status, 0u);
    give(ctx, element_size == 0u ? 0xFFFFFFFFu : amount / element_size);
}

// Passes {a2, a3 * t0} for the handle a1 to 0x08B0C650 and returns its result in elements of a3 bytes. The status at t1 is
// 0x80460007 without a handle, else 0.
void func_08A501E4(Runtime &rt, AllegrexContext &ctx) {
    const u32 handle = argument(ctx, 1);
    const u32 buffer = argument(ctx, 2);
    const u32 element_size = argument(ctx, 3);
    const u32 element_count = argument(ctx, 4);
    const u32 status = argument(ctx, 5);
    GuestFrame frame(ctx, 0x20u);
    put(rt, status, 0x80460007u);
    give(ctx, 0u);
    if (handle == 0u) return;
    put(rt, frame.at(0u), buffer);
    put(rt, frame.at(4u), element_size * element_count);
    const u32 transferred = call(rt, ctx, 0x08B0C650u, {handle, frame.at(0u)});
    put(rt, status, 0u);
    give(ctx, element_size == 0u ? 0xFFFFFFFFu : transferred / element_size);
}

// Refreshes the state a0 from sub-object a1 and key a2: reports the pair from 0x08A50634 when it differs from the cached one
// (+0x84, +0x88), and announces the value of 0x08A50328 when it differs from the one at +0x8C.
void func_08A50AC0(Runtime &rt, AllegrexContext &ctx) {
    const u32 state = argument(ctx, 0);
    const u32 sub = argument(ctx, 1);
    const u32 key = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x08A50634u, {sub, key, frame.at(0u), frame.at(4u)});
    const u32 first = word(rt, frame.at(0u));
    const bool first_changed = word(rt, state + 0x84u) != first;
    const u32 second = word(rt, frame.at(4u));
    if (first_changed || word(rt, state + 0x88u) != second) {
        put(rt, state + 0x84u, first);
        put(rt, state + 0x88u, second);
        call(rt, ctx, 0x08B544B0u, {0x08CF6930u, 0x08C8E8D0u, first, second});
    }
    const u32 current = call(rt, ctx, 0x08A50328u, {sub, key});
    const u32 previous = word(rt, state + 0x8Cu);
    give(ctx, previous);
    if (current == previous) return;
    put(rt, state + 0x8Cu, current);
    call(rt, ctx, 0x08B54694u, {current, 0x08CF6930u});
    call(rt, ctx, 0x08B55B90u);
}

// Draws the sprite a0 as a quad from (f12, f13) to (f14, f15) with texture coordinates (f16, f17) to (f18, f19), using the
// renderer at 0x08CF68E8; without a renderer texture it uses the template 0x08CDF758 scaled by the sprite's size.
void func_08A50CF4(Runtime &rt, AllegrexContext &ctx) {
    const u32 sprite = argument(ctx, 0);
    const float left = float_argument(ctx, 0), top = float_argument(ctx, 1);
    const float right = float_argument(ctx, 2), bottom = float_argument(ctx, 3);
    const float u_left = float_argument(ctx, 4), v_top = float_argument(ctx, 5);
    const float u_right = float_argument(ctx, 6), v_bottom = float_argument(ctx, 7);
    GuestFrame frame(ctx, 0x80u);
    const u32 positions = frame.at(0u);
    const u32 coordinates = frame.at(0x20u);
    const u32 renderer = word(rt, 0x08CF68E8u);
    const u32 texture = word(rt, renderer + 0x6Cu);
    give(ctx, renderer);
    if (texture != 0u) {
        const float epsilon = float_of(0x34000000u);
        const bool four_corners = epsilon <= std::fabs(float_at(rt, texture + 4u)) ||
                                  epsilon <= std::fabs(float_at(rt, texture + 0xCu));
        if (!four_corners) {
            put_float(rt, positions, left);
            put_float(rt, positions + 4u, top);
            put_float(rt, positions + 8u, right);
            put_float(rt, positions + 0xCu, bottom);
            put_float(rt, coordinates, u_left);
            put_float(rt, coordinates + 4u, v_top);
            put_float(rt, coordinates + 8u, u_right);
            put_float(rt, coordinates + 0xCu, v_bottom);
            call(rt, ctx, 0x08B59838u);
            call(rt, ctx, 0x08B53D2Cu, {6u, texture, 2u, positions, coordinates});
            return;
        }
        const float corners[4][2] = {{left, top}, {right, top}, {left, bottom}, {right, bottom}};
        const float texture_corners[4][2] = {{u_left, v_top}, {u_right, v_top}, {u_left, v_bottom}, {u_right, v_bottom}};
        for (u32 i = 0u; i < 4u; ++i) {
            put_float(rt, positions + i * 8u, corners[i][0]);
            put_float(rt, positions + i * 8u + 4u, corners[i][1]);
            put_float(rt, coordinates + i * 8u, texture_corners[i][0]);
            put_float(rt, coordinates + i * 8u + 4u, texture_corners[i][1]);
        }
        call(rt, ctx, 0x08B59838u);
        call(rt, ctx, 0x08B53D2Cu, {4u, texture, 4u, positions, coordinates});
        return;
    }
    const float scale_y = float_at(rt, renderer + 0x4Cu);
    const float scale_x = float_at(rt, renderer + 0x48u);
    const float height = float_at(rt, sprite + 0x80u);
    const float width = float_at(rt, sprite + 0x7Cu);
    const float scaled_height = psp_mul(scale_y, height);
    const float scaled_width = psp_mul(scale_x, width);
    const u32 sprite_positions = frame.at(0x20u);
    const u32 sprite_coordinates = frame.at(0u);
    const u32 image = frame.at(0x40u);
    put_float(rt, sprite_positions, left);
    put_float(rt, sprite_positions + 4u, top);
    put_float(rt, sprite_positions + 8u, right);
    put_float(rt, sprite_positions + 0xCu, bottom);
    put_float(rt, sprite_coordinates, u_left);
    put_float(rt, sprite_coordinates + 4u, v_top);
    put_float(rt, sprite_coordinates + 8u, u_right);
    put_float(rt, sprite_coordinates + 0xCu, v_bottom);
    for (u32 offset = 0u; offset <= 0x20u; offset += 4u) put(rt, image + offset, word(rt, 0x08CDF758u + offset));
    give(ctx, word(rt, 0x08CDF758u + 0x20u));
    put_float(rt, image, width);
    put_float(rt, image + 0x10u, height);
    put_float(rt, image + 0x18u, scaled_width);
    put_float(rt, image + 0x1Cu, scaled_height);
    call(rt, ctx, 0x08B59838u);
    call(rt, ctx, 0x08B53D2Cu, {6u, image, 2u, sprite_positions, sprite_coordinates});
}

// Resets the object a0: clears its fields up to +0x2F (the halfword at +0x1C becomes 0x400), runs 0x08B28D34 on the member at
// +0x30 and clears the bytes +0x5C and +0x5D.
void func_08A50EC0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    put(rt, object, 0u);
    put(rt, object + 4u, 0u);
    put8(rt, object + 8u, 0u);
    put8(rt, object + 9u, 0u);
    put8(rt, object + 0xAu, 0u);
    put8(rt, object + 0xBu, 0u);
    put(rt, object + 0xCu, 0u);
    put(rt, object + 0x10u, 0u);
    put8(rt, object + 0x14u, 0u);
    put16(rt, object + 0x1Au, 0u);
    put8(rt, object + 0x15u, 0u);
    put8(rt, object + 0x16u, 0u);
    put8(rt, object + 0x17u, 0u);
    put16(rt, object + 0x18u, 0u);
    put16(rt, object + 0x1Cu, 0x400u);
    put16(rt, object + 0x1Eu, 0u);
    put(rt, object + 0x20u, 0u);
    put(rt, object + 0x24u, 0u);
    put(rt, object + 0x28u, 0u);
    put(rt, object + 0x2Cu, 0u);
    give(ctx, 0x400u);
    call(rt, ctx, 0x08B28D34u, {object + 0x30u});
    put8(rt, object + 0x5Du, 0u);
    put8(rt, object + 0x5Cu, 0u);
}

} // namespace st_08A4DB50
} // namespace gt::game

GT_DECOMP(0x08A4DB50u, gt::game::st_08A4DB50::func_08A4DB50, gt::ReturnKind::Word);
GT_DECOMP(0x08A4DE78u, gt::game::st_08A4DB50::func_08A4DE78, gt::ReturnKind::Word);
GT_DECOMP(0x08A4DEC8u, gt::game::st_08A4DB50::func_08A4DEC8, gt::ReturnKind::Word);
GT_DECOMP(0x08A4F3CCu, gt::game::st_08A4DB50::func_08A4F3CC, gt::ReturnKind::Word);
GT_DECOMP(0x08A4F5C0u, gt::game::st_08A4DB50::func_08A4F5C0, gt::ReturnKind::DoubleWord);
GT_DECOMP(0x08A4FA18u, gt::game::st_08A4DB50::func_08A4FA18, gt::ReturnKind::Word);
GT_DECOMP(0x08A4FC60u, gt::game::st_08A4DB50::func_08A4FC60, gt::ReturnKind::Word);
GT_DECOMP(0x08A50038u, gt::game::st_08A4DB50::func_08A50038, gt::ReturnKind::Word);
GT_DECOMP(0x08A501E4u, gt::game::st_08A4DB50::func_08A501E4, gt::ReturnKind::Word);
GT_DECOMP(0x08A50AC0u, gt::game::st_08A4DB50::func_08A50AC0, gt::ReturnKind::Word);
GT_DECOMP(0x08A50CF4u, gt::game::st_08A4DB50::func_08A50CF4, gt::ReturnKind::Word);
GT_DECOMP(0x08A50EC0u, gt::game::st_08A4DB50::func_08A50EC0, gt::ReturnKind::Word);
