// Structured rewrites of functions from 08A4DB50 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C8E.hpp"
#include "gt/globals/08CD1.hpp"
#include "gt/globals/08CDF.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/08A4.hpp"
#include "gt/types/08A5.hpp"
#include "gt/types/08B5.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"
#include "gt/render/drawing.hpp"
#include "gt/render/lists.hpp"
#include "gt/render/shapes.hpp"
#include "gt/render/texture_copies.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Constructor: builds the printf sink base of `object` (a1, a2 go to it), then sets vtable 0x08CD1EF8, member a1 at +0x20 and byte a2 at +0x24.
GT_FUNCTION(0x08A4DEC8u, Class_08CD1EF8_construct_2, Void, (Game &game, Ptr<Object_08A4DE78> object, Ptr<Object_08A4CDD8> member, u32 flag)) {
    GT_FRAME(0x10u);
    gt_libc_sink_init(game, pointer_cast<Object_08B36290>(object));
    object->f24 = flag;
    object->method_table = methods_08CD1EF8;
    object->layout_target = member;
}

// Converts the 16-bit character code a0 through the sorted table of 6-byte ranges at 0x08CDF570. Returns (converted << 16 | code)
// and a category: 0 when found in the table, 3 for some code ranges, 1 otherwise.
GT_FUNCTION(0x08A4F5C0u, convert_character_code, DoubleWord, (Game &game, u32 character)) {
    const u32 signed_character = static_cast<u32>(static_cast<s32>(static_cast<s16>(character)));
    const u32 code = character & 0xFFFFu;
    GT_FRAME(0x30u);
    const u32 key = frame.at(6u);
    const u32 key_tail = g_character_code_key_tail;
    const u32 count = g_character_range_count;
    put16(game, key + 4u, key_tail);
    put16(game, key + 2u, signed_character + 1u);
    put16(game, key, code);
    const Ptr<Object_08A4F5C0_found> found = gt_libc_bsearch(game, key, &g_character_range_table, count, 6u, 0x08A4F4A8u);
    u32 converted = 0u;
    u32 category = 1u;
    if (found != 0u) {
        converted = (signed_character - found->source_base + found->target_base) & 0xFFFFu;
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

// Forwards (printer, text) to 0x08A4D79C with its third, fourth and fifth arguments zero.
GT_FUNCTION(0x08A4DB50u, func_08A4DB50, Void, (Game &game, Ptr<Object_08A4CDD8> printer, u32 text)) {
    lay_out_text(game, printer, text, 0u, 0u, 0u);
}

// Constructor: builds the printf sink base of `object` (a1, a2 go to it), then sets vtable 0x08CD1EF8, member a1 at +0x20 and byte a2 at +0x24.
GT_FUNCTION(0x08A4DE78u, Class_08CD1EF8_construct, Word, (Game &game, Ptr<Object_08A4DE78> object, Ptr<Object_08A4CDD8> member, u32 flag)) {
    GT_FRAME(0x10u);
    gt_libc_sink_init(game, pointer_cast<Object_08B36290>(object));
    object->f24 = flag;
    object->method_table = methods_08CD1EF8;
    object->layout_target = member;
    return methods_08CD1EF8;
}

// Builds the index of the record a0: allocates its two arrays (+8, +0xC), clears the entries, then adds every index of every
// [from, to) row of the table at 0x08CDF570 (a1, a2 go to the builder). Returns 1, or 0 when an allocation or the builder fails.
GT_FUNCTION(0x08A4FA18u, build_glyph_cache, Word, (Game &game, Ptr<Object_08A4F76C> record, u32 first_option, u32 second_option)) {
    GT_FRAME(0x20u);
    const u32 cells = record->entry_size * record->f10;
    const u32 block = static_cast<u32>(gt_libc_memalign(game, 0x10u, cells));
    record->entries = block;
    if (block == 0u) {
        return 0u;
    }
    const u32 entry_count = record->f10;
    const Ptr<Object_08A4F784_slot> entries = static_cast<u32>(operator_new_array(game, entry_count * 8u));
    for (u32 i = 0u; i < entry_count; ++i) {
        const Ptr<Object_08A4F784_slot> entry = entries + i * 8u;
        entry->f0 = 0u;
        entry->f1 = 0u;
        entry->f2 = 0u;
        entry->f3 = 0u;
        entry->f4 = 0u;
        entry->f6 = 0u;
    }
    record->slots = entries;
    if (entries == 0u) {
        return 0u;
    }
    const u32 builder = open_font_2(game, record, first_option, second_option);
    if (builder == 0u) return builder;
    if (s32_at(game, &g_character_range_count) > 0) {
        Ptr<Object_08A4FA18_row> row = &g_character_range_table;
        s32 row_number = 0;
        do {
            s32 index = signed_of(row->f0);
            if (index < signed_of(row->end_index)) {
                do {
                    cache_glyph_image(game, record, builder, static_cast<u32>(index));
                    ++index;
                } while (index < signed_of(row->end_index));
            }
            ++row_number;
            ++row;
        } while (row_number < s32_at(game, &g_character_range_count));
    }
    func_08A4F76C(game, record, builder);
    return 1u;
}

// Destroys the holder a0: after 0x08A4F6EC, drops the reference of its string (data pointer at +0, header of 0xC bytes before
// it) and frees it when no reference is left. The static empty string at 0x08D75298 is left alone.
GT_FUNCTION(0x08A4FC60u, destroy_string_reference_holder, Void, (Game &game, Ptr<Object_08A4FC60> holder)) {
    GT_FRAME(0x20u);
    free_owned_arrays(game, pointer_cast<Object_08A4F6EC>(holder));
    const Ptr<u8> data = holder->name;
    const u32 header = data - 0xCu;
    if (header == data_shared_empty_cell) return;
    const s32 previous = signed_of(exchange_and_add(game, data - 4u, 0xFFFFFFFFu));
    if (previous <= 0) free_memory_3(game, header);
}

// Stream read from memory: copies up to a3 * t0 bytes from the stream a1 {base, position, size} to a2, advances the position and
// returns the whole elements of a3 bytes read. The status at t1 is 0x80460007 without a stream, else 0.
GT_FUNCTION(0x08A50038u, read_stream_elements, Word,
            (Game &game, u32, Ptr<Object_08A50038_1> stream, Ptr<Object_0880D054_2> destination, u32 element_size, u32 element_count, Ptr<u32> status)) {
    GT_FRAME(0x20u);
    *status = 0x80460007u;
    if (stream == 0u) return 0u;
    u32 amount = element_size * element_count;
    const u32 position = stream->f4;
    const u32 size = stream->f8;
    const u32 base = stream->f0;
    const u32 available = size - position;
    if (available < amount) amount = available;
    gt_libc_memcpy(game, destination, base + position, amount);
    stream->f4 = amount + stream->f4;
    *status = 0u;
    return element_size == 0u ? 0xFFFFFFFFu : amount / element_size;
}

// Passes {a2, a3 * t0} for the handle a1 to 0x08B0C650 and returns its result in elements of a3 bytes. The status at t1 is
// 0x80460007 without a handle, else 0.
GT_FUNCTION(0x08A501E4u, transfer_file_elements, Word, (Game &game, u32, u32 handle, u32 buffer, u32 element_size, u32 element_count, Ptr<u32> status)) {
    GT_FRAME(0x20u);
    *status = 0x80460007u;
    if (handle == 0u) return 0u;
    put(game, frame.at(0u), buffer);
    put(game, frame.at(4u), element_size * element_count);
    const u32 transferred = forward_value_with_flag(game, handle, frame.at(0u));
    *status = 0u;
    return element_size == 0u ? 0xFFFFFFFFu : transferred / element_size;
}

// Refreshes the state a0 from sub-object a1 and key a2: reports the pair from 0x08A50634 when it differs from the cached one
// (+0x84, +0x88), and announces the value of 0x08A50328 when it differs from the one at +0x8C.
GT_FUNCTION(0x08A50AC0u, update_glyph_palettes, Void, (Game &game, Ptr<Object_08A4CDD8> state, Ptr<Object_08A50288> sub, Ptr<Object_08A4F750_1> key)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(Object_08A50634_3, local_4, 4u);
    get_size_bytes(game, sub, pointer_cast<Object_08A50634_1>(key), &local_0, &local_4);
    const u32 first = local_0;
    const bool first_changed = state->first_palette != first;
    const u32 second = local_4.f0;
    if (first_changed || state->second_palette != second) {
        state->first_palette = first;
        state->second_palette = second;
        render::make_palette_copies(game, data_08CF6930, data_08C8E8D0, first, second);
    }
    const u32 current = find_glyph_record(game, sub, key);
    const u32 previous = state->previous_palette;
    if (current == previous) return;
    state->previous_palette = current;
    render::copy_palettes(game, current, data_08CF6930);
    render::flush_texture(game);
}

// Draws the sprite as a quad from (left, top) to (right, bottom) with texture coordinates (u_left, v_top) to (u_right, v_bottom),
// using the renderer at 0x08CF68E8; without a renderer texture it uses the template 0x08CDF758 scaled by the sprite's size.
GT_FUNCTION(0x08A50CF4u, draw_sprite_quad_3, Void, (Game &game, Ptr<Object_08A4CDD8> sprite, float left, float top, float right, float bottom, float u_left, float v_top, float u_right, float v_bottom)) {
    GT_FRAME(0x80u);
    const u32 positions = frame.at(0u);
    const u32 coordinates = frame.at(0x20u);
    const Ptr<Object_08A50CF4_renderer> renderer = g_game_global;
    const Ptr<Object_08B53D2C_1> texture = renderer->texture;
    if (texture != 0u) {
        const float epsilon = float_of(0x34000000u);
        const bool four_corners = epsilon <= std::fabs(float(texture->f4)) ||
                                  epsilon <= std::fabs(float(texture->fC));
        if (!four_corners) {
            put_float(game, positions, left);
            put_float(game, positions + 4u, top);
            put_float(game, positions + 8u, right);
            put_float(game, positions + 0xCu, bottom);
            put_float(game, coordinates, u_left);
            put_float(game, coordinates + 4u, v_top);
            put_float(game, coordinates + 8u, u_right);
            put_float(game, coordinates + 0xCu, v_bottom);
            render::send_pending(game);
            render::draw_coloured_points(game, 6u, texture, 2u, positions, coordinates);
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
        render::send_pending(game);
        render::draw_coloured_points(game, 4u, texture, 4u, positions, coordinates);
        return;
    }
    const float scale_y = renderer->scale_y;
    const float scale_x = renderer->scale_x;
    const float height = sprite->height;
    const float width = sprite->width;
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
    for (u32 offset = 0u; offset <= 0x20u; offset += 4u) put(game, image + offset, word(game, data_sprite_quad_template + offset));
    put_float(game, image, width);
    put_float(game, image + 0x10u, height);
    put_float(game, image + 0x18u, scaled_width);
    put_float(game, image + 0x1Cu, scaled_height);
    render::send_pending(game);
    render::draw_coloured_points(game, 6u, image, 2u, sprite_positions, sprite_coordinates);
}

// Resets the object a0: clears its fields up to +0x2F (the halfword at +0x1C becomes 0x400), runs 0x08B28D34 on the member at
// +0x30 and clears the bytes +0x5C and +0x5D.
GT_FUNCTION(0x08A50EC0u, reset_font_object_state, Void, (Game &game, Ptr<Object_08A50EC0> object)) {
    GT_FRAME(0x10u);
    object->made_font = 0u;
    object->opened_font = 0u;
    object->width = 0u;
    object->height = 0u;
    object->right = 0u;
    object->below = 0u;
    object->strip = 0u;
    object->table = 0u;
    object->f14 = 0u;
    object->f1A = 0u;
    object->inner_height = 0u;
    object->width_byte = 0u;
    object->f17 = 0u;
    object->f18 = 0u;
    object->line_count = 0x400u;
    object->row_bytes = 0u;
    object->f20 = 0u;
    object->last_index = 0u;
    object->flags = 0u;
    object->worker = 0u;
    RecursiveLock_reset(game, address_of(object->lock));
    put8(game, object + 0x5Du, 0u);
    put8(game, object + 0x5Cu, 0u);
}

} // namespace gt::game
