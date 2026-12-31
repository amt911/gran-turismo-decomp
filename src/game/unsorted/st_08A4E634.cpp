// Structured rewrites of functions from 08A4E634 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CAF.hpp"
#include "gt/globals/08CDF.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/08A4.hpp"
#include "gt/types/08A5.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/fonts.hpp"
#include "gt/game/structured.hpp"
#include "gt/render/drawing.hpp"
#include "gt/render/matrices.hpp"
#include "gt/render/pixels.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A4E634 {

using namespace gt::game::structured;

namespace {

// The position both string lookups below compute: the offset at +0x10 of the entry in `cell`, plus the word at strings+0x1C or,
// when that is 0, the word at +0xC of the object at strings+0x18.
static u32 string_position_094(Runtime &rt, AllegrexContext &ctx, u32 cell, u32 strings) {
    u32 entry = word(rt, cell);
    if (entry == 0u) call(rt, ctx, guest::null_object_check, {text_08CAF594});
    const u32 offset = word(rt, entry + 0x10u);
    u32 start = word(rt, strings + 0x1Cu);
    if (start == 0u) {
        const u32 fallback = word(rt, strings + 0x18u);
        if (fallback == 0u) call(rt, ctx, guest::null_object_check, {text_08CAF540});
        start = word(rt, fallback + 0xCu);
    }
    return start + offset;
}

} // namespace

} // namespace st_08A4E634
} // namespace gt::game

namespace gt::game {

using namespace structured;

// Formats argument 1 into the object (a0) through a 0x50-byte temporary: with bit 0x1000 of +0x58 set by 0x08B36358, else as a
// string with its length. Argument 2 goes to 0x08B36358; argument 3 is a byte flag. Returns what the writer returned.
GT_FUNCTION(0x08A4E634u, print_formatted_text, Void, (Game &game, Ptr<Object_08A4CDD8> object, u32 text, u32 value, u32 flag)) {
    const u32 inverted = (flag & 0xFFu) ^ 1u;
    GT_FRAME(0x50u);
    GT_LOCAL(Object_08A4DE78, sink, 0u);
    Class_08CD1EF8_construct_2(game, &sink, object, inverted);
    const u32 flags = object->flags;
    object->next_index = 0xFFFFFFFFu;
    if ((flags & 0x1000u) != 0u) format_to_sink(game, pointer_cast<Object_08B36358>(&sink), text, value);
    else Class_08CD1EF8_layout_plain_text(game, &sink, text, gt_libc_strlen(game, text));
    update_and_draw_sprites(game, object, 0u, inverted);
    Class_08CD1EF8_destroy(game, &sink);
}

} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08A4E634;

// a0 = object, a1 = handle, a2 = option. A non-zero option makes one call; else a parameter block is filled from the first table
// entry whose key 0x08C1CDCC accepts (returns 0) and passed on. Returns the last call's result, or 0 when the status is set.
GT_FUNCTION(0x08A4F8B4u, open_font_2, Word, (Game &game, Ptr<Object_08A4F76C> object, u32 handle, u32 option)) {
    GT_FRAME(0xD0u);
    GT_LOCAL(u32, status, 0u);
    const u32 block = frame.at(4u);
    u32 result = 0u;
    if (option != 0u) {
        result = platform::font_open_user_file(game, handle, option, 0u, address_of(status));
        if (status != 0u) result = 0u;
    } else {
        constexpr Ptr<Object_08A4F8B4_entry> table = &g_font_entry_table;  // entries of 0x14 bytes, the key at +0x10
        gt_libc_memset(game, block, 0u, 0xA8u);
        Ptr<Object_08838DA8_1> key = table->key;
        put(game, block, 0x41200000u);  // 10.0f
        put16(game, frame.at(0x1Eu), 2u);
        put16(game, frame.at(0x18u), 0u);
        put16(game, frame.at(0x1Au), 0u);
        for (Ptr<Object_08A4F8B4_entry> entry = table; key != 0u;) {
            if (compare_with_c_string(game, object, key) == 0u) {
                const u32 field_C = entry->fC;
                const u32 scale = entry->scale;
                const u32 field_0 = entry->f0;
                const u32 field_8 = entry->f8;
                put(game, block, scale);
                put16(game, frame.at(0x1Eu), field_0);
                put16(game, frame.at(0x18u), field_8);
                put16(game, frame.at(0x1Au), field_C);
                break;
            }
            ++entry;
            key = entry->key;
        }
        const u32 prepared = platform::font_find_optimum_font(game, handle, block, address_of(status));
        if (status == 0u) {
            result = platform::font_open(game, handle, prepared, 0u, address_of(status));
            if (status != 0u) result = 0u;
        }
    }
    return result;
}

// Releases the four children the container (a0) keeps at +0xC, +8, +4 and +0; the last one by a tail call.
GT_FUNCTION(0x08A5058Cu, release_font_resources, Void, (Game &game, Ptr<Object_08A50400> object)) {
    u32 last;
    {
        GT_FRAME(0x10u);
        const Ptr<Object_08A50EC0> first = object->first_font;
        if (first != 0u) {
            stop_thread_and_close_fonts(game, first);
            const Ptr<Object_08A50EC0> current = object->first_font;
            if (current != 0u) {
                func_08B28BE0(game);
                operator_delete(game, current);
            }
        }
        const Ptr<Object_08A4FC60> second = object->second_font;
        if (second != 0u) {
            destroy_string_reference_holder(game, second);
            operator_delete(game, second);
        }
        const u32 third = object->second_handle;
        if (third != 0u) platform::font_done_lib(game, third);
        last = object->first_handle;
    }
    if (last != 0u) platform::font_done_lib(game, last);
}

// Sets the renderer's default state and clears the object's (a0) fields +0x84..+0x90. Unless the table at 0x08CF68E8 has +0x6C
// set, stores the third and fourth words 0x08B551D0 returns, divided by the table's floats +8 and +0xC, at +0x7C and +0x80.
GT_FUNCTION(0x08A50B8Cu, begin_drawing, Void, (Game &game, Ptr<Object_08A4CDD8> object)) {
    GT_FRAME(0x20u);
    object->first_palette = 0u;
    object->second_palette = 0u;
    object->previous_palette = 0u;
    object->row.row_kind = 0u;
    render::enable(game, 0x8002u);
    render::enable(game, 2u);
    render::disable(game, 0x6Du);
    render::set_blend_preset(game, 0x44u, 1.0f);
    render::set_texture_option(game, 2u, 0x8000u);
    render::set_texture_option(game, 0u, 1u);
    render::set_texture_option(game, 1u, 0u);
    render::set_texture_option(game, 5u, 1u);
    render::set_texture_option(game, 6u, 1u);
    render::set_texture_option(game, 4u, 1u);
    render::set_texture_option(game, 3u, 1u);
    render::flush_texture(game);
    const Ptr<Object_08A50B8C_table> table = g_game_global;
    if (table->f6C != 0u) {
        render::push_matrix(game);
        return;
    }
    render::get_viewport(game, frame.at(0u), frame.at(4u), frame.at(8u), frame.at(0xCu));
    const float width = static_cast<float>(s32_at(game, frame.at(8u)));
    const float divisor_x = float_at(game, g_game_global + 8u);
    const float height = static_cast<float>(s32_at(game, frame.at(0xCu)));
    object->width = width / divisor_x;
    const Ptr<Object_08A50B8C_current> current = g_game_global;
    object->height = height / current->scale;
}

// Sets up the object at a0: makes a temporary string, passes it to the object's virtual +0x108, releases it, replaces the
// weakly held object at +0x38 with a new one and registers three handlers.
GT_FUNCTION(0x08A52C1Cu, stType_register_members, Word, (Game &game, Ptr<Object_08808D54> self)) {
    GT_FRAME(0x30u);
    const u32 method = self->method_table->registration_method;
    const u32 string = frame.at(4u);
    String_from_text(game, string, text_08CAF4A8, frame.at(1u));
    call_pointer(game, method, {self, string});
    const u32 characters = word(game, string);
    const u32 header = characters - 0xCu;
    if (header != &g_empty_string_sentinel) {  // not the shared empty string
        if (signed_of(exchange_and_add(game, characters - 4u, 0xFFFFFFFFu)) <= 0) {
            String_free_block(game, header);
        }
    }
    const Ptr<Object_08808D54> created = hModule_the_class(game);
    if (created != 0u) gt_core_object_retain_weak(game, created);
    const Ptr<Object_08808D54> old = word(game, self + 0x38u);
    if (old != 0u) gt_core_object_release_weak(game, old);
    put(game, self + 0x38u, created);
    register_value_member_with_pair(game, self, table_08CF6FE0, 0x08A52F9Cu);
    register_value_member_with_pair(game, self, table_attribute_methods, 0x08A52F9Cu);
    return register_native_method(game, self, text_08CAF518, 0x08A52EC4u);
}

// Builds into a0 from the source a1: a2 is a size (negative: skip the sized copy), a3 and t0 go to the second object's
// constructor. Returns a0.
GT_FUNCTION(0x08A52D3Cu, construct_sized_record, Void, (Game &game, u32 destination, u32 source, s32 size, u32 option, u32 extra)) {
    GT_FRAME(0x50u);
    GT_LOCAL(Object_08A5BAB8_1, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(Object_08A5BAB8, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    GT_LOCAL(u32, local_10, 0x10u);
    GT_LOCAL(Object_08A5BAD8, record_holder, 0x14u);
    local_10 = source;
    func_08A52AA8(game, address_of(record_holder), address_of(local_10));
    if (size >= 0) {
        const Ptr<stArray> block = allocate_memory(game, 0x44u, 4u);
        stArray_construct(game, block, &record_holder.core, static_cast<u32>(size));
        local_4 = block;
        Holder_copy_6(game, address_of(local_C), address_of(local_4));
        gt_core_holder_reset(game, &record_holder, local_C);
        gt_core_holder_destroy(game, &local_C);
    }
    const u32 record = record_holder.core;
    if (record == 0u) gt_core_null_object_check(game);
    call_virtual(game, record, 0x15Cu, {record, 0u});
    const u32 other = record_holder.core;
    if (other == 0u) gt_core_null_object_check(game);
    const u32 answer = call_virtual(game, other, 0x120u, {other}).v0;
    const Ptr<Object_08A56018> wrapper = allocate_memory(game, 0x18u, 4u);
    Class_08CD2100_construct(game, wrapper, 0u, answer, option, extra);
    local_0.f0 = wrapper;
    gt_core_holder_copy_2(game, &local_8, &local_0);
    construct_st_record(game, destination, &record_holder.core, &local_8.core_holder, 0u);
    gt_core_holder_destroy(game, &local_8.core_holder);
    gt_core_holder_destroy(game, &record_holder.core);
}

// Stores in the holder a0 an object made by 0x08A52D3C from the source a1; its size is the virtual +0x3C of *a3 when a2 > 0,
// else -1.
GT_FUNCTION(0x08A52F9Cu, construct_record_from_reference, Word, (Game &game, u32 out, u32 source, s32 count, Ptr<Object_08A52F9C_3> reference)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    u32 size = 0xFFFFFFFFu;
    if (count > 0) {
        const u32 object = reference->f0;
        if (object == 0u) gt_core_null_object_check(game);
        size = call_virtual(game, object, 0x3Cu, {object}).v0;
    }
    stType_holder_from(game, address_of(local_0), source);
    const u32 text = local_0;
    if (text == 0u) gt_core_null_object_check(game);
    GT_LOCAL(u32, result, 4u);
    construct_sized_record(game, address_of(result), text, size, 0u, 0u);
    if (out != address_of(result)) gt_core_holder_reset(game, out, result);
    gt_core_holder_destroy(game, &result);
    return gt_core_holder_destroy(game, &local_0);
}

// Looks up a3 in the tree at a1+0x38 and, when found, puts into the holder a0 the object built from that entry and the strings
// a2. Returns a0.
GT_FUNCTION(0x08A54830u, stStructure_get_member_value, Word, (Game &game, Ptr<stStructure> self, Ptr<Object_08A54830_1> tree, Ptr<Object_08A54830_2> strings, u32 key)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    Holder_make_empty(game, self);
    const Ptr<Object_08A54830_node> node = find_structure_member_node(game, address_of(tree->member_tree), key);
    if (node == tree + 0x3Cu) {
        return self;
    }
    const Ptr<Object_08A54830_cell> cell = address_of(node->cell);
    const u32 position = string_position_094(game.rt, game.ctx, cell, strings);
    const Ptr<Object_08A54830_entry> entry = cell->f0;
    if (entry == 0u) gt_core_null_object_check(game);
    construct_st_record(game, address_of(local_0), address_of(entry->key), address_of(strings->string_table), position);
    const Ptr<Object_08A54104_1> list = local_0;
    if (list == 0u) gt_core_null_object_check(game);
    GT_LOCAL(u32, copy, 4u);
    build_held_value_from_object(game, pointer_cast<stArray>(&copy), list);
    if (self != address_of(copy)) gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(self), copy);
    gt_core_holder_destroy(game, &copy);
    gt_core_holder_destroy(game, &local_0);
    return self;
}

// Looks up a2 in the tree at a0+0x38 and, when found, builds an object from that entry and the strings a1 and passes it with a3
// to 0x08A56824.
GT_FUNCTION(0x08A54958u, stStructure_lookup_structure_entry, Word, (Game &game, Ptr<stStructure> self, Ptr<Object_08A54958_1> strings, u32 key, u32 output)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    const Ptr<Object_08A54958_node> node = find_structure_member_node(game, address_of(self->member_tree), key);
    if (node == self + 0x3Cu) return node;
    const Ptr<Object_08A54958_cell> cell = address_of(node->cell);
    const u32 position = string_position_094(game.rt, game.ctx, cell, strings);
    const Ptr<Object_08A54958_entry> entry = cell->f0;
    if (entry == 0u) gt_core_null_object_check(game);
    construct_st_record(game, address_of(local_0), address_of(entry->key), address_of(strings->string_table), position);
    const Ptr<Object_08A54104_1> list = local_0;
    if (list == 0u) gt_core_null_object_check(game);
    set_record_value_2(game, list, output);
    return gt_core_holder_destroy(game, &local_0);
}

} // namespace gt::game
