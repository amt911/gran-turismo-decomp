// Functions from 08A08000 on, in address order.
#include "gt/globals/08C8D.hpp"
#include "gt/globals/08CA8.hpp"
#include "gt/globals/08CA9.hpp"
#include "gt/globals/08CBC.hpp"
#include "gt/globals/08CC7.hpp"
#include "gt/globals/08CF5.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08CFD.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/globals/08D77.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/089E.hpp"
#include "gt/types/08A0.hpp"
#include "gt/types/08B5.hpp"
#include "gt/types/08C1.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08A080F0u, mColorFace_take_if_class, Word, (Game &game, u32 out, Ptr<Object_08A080F0_1> source)) {
    GT_FRAME(0x10u);
    const u32 object = source->f0;
    if (object == 0u) return 0u;
    const u32 type = mColorFace_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, source->f0);
    return 1u;
}

GT_FUNCTION(0x08A0815Cu, func_08A0815C, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_7(game, target, source);
}

GT_FUNCTION(0x08A08164u, func_08A08164, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_7(game, target, source);
}

GT_FUNCTION(0x08A0816Cu, func_08A0816C, Word, (Game &game, u32 target, u32 source)) {
    return func_08969180(game, target, source);
}

GT_FUNCTION(0x08A08174u, func_08A08174, Word, (Game &game, u32 target, u32 source)) {
    return func_08969180(game, target, source);
}

GT_FUNCTION(0x08A08228u, mColorFace_holder_from, Void, (Game &game, u32 out, u32 source)) {
    Holder_copy_7(game, out, &g_empty_holder);  // a holder that holds nothing
    mColorFace_take_or_empty(game, out, source);
}

// 0x08A08268: call 0x08969190(a0, 0x08CF6ED8); tail 0x08A0817C(a0, a1).
GT_FUNCTION(0x08A08268u, mColorFace_holder_from_2, Word, (Game &game, u32 self, u32 other)) {
    {
        GT_FRAME(0x10u);
        Holder_copy_7(game, self, &g_empty_holder);
    }
    return mColorFace_take_or_empty(game, self, other);
}

// 0x08A083F0 (a0 = output, a2 = selector, a3 = pointer to the source object): selector > 0 takes the source's
// virtual slot 0x3C, else -1; the temporary at sp+4 then answers through its virtual slot 0x1B0 with that value and
// the result is turned into the output by 0x08A87EEC.
GT_FUNCTION(0x08A083F0u, MColorFace_getAlpha, Void, (Game &game, u32 out, u32 color_face, u32 selector, Ptr<Object_08A083F0_3> source)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32[2], sp, 0u);
    mColorFace_holder_from(game, address_of(sp[1]), color_face);
    u32 argument_value = 0xFFFFFFFFu;
    if (static_cast<s32>(selector) > 0) {
        const Ptr<Object_08A083F0_node> node = source->node;
        if (node == 0u) gt_core_null_object_check(game);
        argument_value = call_pointer(game, node->method_table->f3C, {node}).v0;
    }
    const Ptr<Object_08A083F0_object> object = sp[1];
    if (object == 0u) gt_core_null_object_check(game);
    const float value = call_pointer(game, object->f0->f1B0, {object, argument_value}).f0;
    (void)adhoc_new_float_object(game, address_of(sp[0]), value);
    if (out != address_of(sp[0])) gt_core_holder_reset(game, out, sp[0]);
    gt_core_holder_destroy(game, &sp[0]);
    gt_core_holder_destroy(game, &sp[1]);
}

GT_FUNCTION(0x08A087A4u, func_08A087A4, Word, (Game &game, Ptr<mColorFace> self, Ptr<Object_08A086B0_1> value)) {
    return set_color_3(game, self, value, 0xFFFFFFFFu);
}

// Looks a value up through two temporary handles and applies it to the first.
GT_FUNCTION(0x08A087ACu, MColorFace_setColor, Void, (Game &game, u32, u32 color_face, s32 count, Ptr<Object_08A087AC_3> key)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32[2], sp, 0u);
    if (count <= 0) return;
    mColorFace_holder_from(game, address_of(sp[0]), color_face);
    mColorObject_holder_from(game, &sp[1], key);
    u32 value = 0xFFFFFFFFu;
    if (count >= 2) {
        const Ptr<Object_08A087AC_object> object = key->f4;
        if (object == 0u) gt_core_null_object_check(game);
        const Ptr<Object_08A087AC_table> table = object->table;
        value = call_pointer(game, table->method, {object}).v0;
    }
    const Ptr<mColorFace> target = sp[0];
    Ptr<Object_08A087AC_source> source = sp[1];
    if (target == 0u) {
        gt_core_null_object_check(game);
        source = sp[1];
    }
    if (source == 0u) gt_core_null_object_check(game);
    set_color_3(game, target, address_of(source->f20), value);
    gt_core_holder_destroy(game, &sp[1]);
    gt_core_holder_destroy(game, &sp[0]);
}

GT_FUNCTION(0x08A0888Cu, mColorFace_set_emission_color, Word, (Game &game, Ptr<Object_08A075E4> self, Ptr<Object_08A0888C_1> source)) {
    {
        GT_FRAME(0x10u);
        const Ptr<Object_08A0888C_target> target = address_of(self->emission_color);
        if (target != source) {
            Vector4_assign(game, target, source);
            target->emission_color = source->emission_color;
        }
    }
    return update_value_is_one_flag(game, self);
}

GT_FUNCTION(0x08A088E0u, mColorFace_set_umbra_color, Word, (Game &game, Ptr<Object_08A0761C> self, Ptr<Object_08A088E0_1> source)) {
    {
        GT_FRAME(0x10u);
        const Ptr<Object_08A088E0_target> target = address_of(self->umbra_color);
        if (target != source) {
            Vector4_assign(game, target, source);
            target->umbra_color = source->f10;
        }
    }
    return update_both_values_one_flag(game, self);
}

// mColorFace_construct_2(this): constructor of a list panel — base mWidget_construct_2, vtables 0x08CBC288 / 0x08CBC4C0,
// three empty vectors (+0xE8, +0xF4, +0x100), the member +0x10C (construct_with_default_record_2) and its default layout.
GT_FUNCTION(0x08A08C20u, mColorFace_construct_2, Void, (Game &game, Ptr<Object_089E1F4C> self)) {
    {
        GT_FRAME(0x10u);
        (void)mWidget_construct_2(game, pointer_cast<mWidget>(self));
        self->method_table = methods_of_mColorFace;
        self->second_method_table = methods_08CBC4C0;
        for (const u32 at : {240u, 236u, 252u, 248u, 232u, 244u, 256u, 264u, 260u}) put(game, self + at, 0u);
        (void)construct_with_default_record_2(game, address_of(self->face_color));
    }
    const u32 one = std::bit_cast<u32>(1.0f);
    const u32 half = std::bit_cast<u32>(0.5f);
    constexpr u32 kNone = 0xFFFFFFFFu;
    const u32 layout[][2] = {{284u, 0u},   {288u, 0u},   {304u, one},  {320u, kNone}, {308u, one},  {312u, one},
                                       {316u, 0u},   {336u, 0u},   {340u, 0u},   {344u, 0u},    {352u, half}, {360u, half},
                                       {364u, one},  {368u, kNone}, {356u, half}, {384u, 0u},   {400u, kNone}, {388u, 0u},
                                       {392u, 0u},   {396u, 0u}};
    for (const auto &field : layout) put(game, self + field[0], field[1]);
    self->mode_flags &= ~0xFFu;
}

GT_FUNCTION(0x08A08E08u, mColorFace_new_object, Void, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    const Ptr<Object_089E1F4C> object = allocate_memory(game, 0x1B0u, 0x4u);
    mColorFace_construct(game, object);
    put(game, frame.at(0u), object);
    Holder_copy_7(game, out, frame.at(0u));
}

GT_FUNCTION(0x08A08E58u, mColorFace_new_into, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, made, 0u);
    mColorFace_new_object(game, address_of(made));
    if (out != address_of(made)) gt_core_holder_reset(game, out, made);
    return gt_core_holder_destroy(game, &made);
}

GT_FUNCTION(0x08A08EE8u, func_08A08EE8, Void, (Game &game)) {
    const Ptr<Object_08B5F174> argument_value = g_08D7707C;
    StringTree_erase_subtree(game, &g_08D77074, argument_value);
}

GT_FUNCTION(0x08A08F38u, clear_string_tree_2, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const Ptr<Object_0896BF44> list = func_08C12FF8(game);
    StringTree_erase_subtree(game, list, pointer_cast<Object_08B5F174>(list->string_tree.parent.root));
    list->string_tree.rightmost.f0 = address_of(list->string_tree);
    list->string_tree.entry.f0 = 0u;
    list->string_tree.leftmost.leftmost = address_of(list->string_tree);
    list->string_tree.parent.root = 0u;
    return list + 4u;
}

// Registers the script callbacks and function tables on the object at self, replacing its weak reference at +0x38.
GT_FUNCTION(0x08A08F7Cu, mColorFace_register_members, Word, (Game &game, Ptr<Object_08808D54> self)) {
    GT_FRAME(0x70u);
    GT_LOCAL(u32[2], local_8, 8u);
    GT_LOCAL(u32[2], local_10, 0x10u);
    GT_LOCAL(u32[2], local_18, 0x18u);
    GT_LOCAL(u32[2], local_20, 0x20u);
    GT_LOCAL(u32[2], local_28, 0x28u);
    GT_LOCAL(u32[2], local_30, 0x30u);
    GT_LOCAL(u32[2], local_38, 0x38u);
    GT_LOCAL(u32[2], local_40, 0x40u);
    GT_LOCAL(u32[2], local_48, 0x48u);
    const u32 slot = frame.at(4u);
    const Ptr<Object_0880FA20_table> vtable = self->method_table;
    const u32 setup = vtable->registration_method;
    String_from_text(game, slot, text_08CA90C0, frame.at(1u));
    call_pointer(game, setup, {self, slot});
    const u32 data = word(game, slot);
    const u32 representation = data - 0xCu;
    if (representation != &g_empty_string_sentinel) {
        const s32 remaining = static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu));
        if (remaining <= 0) String_free_block(game, representation);
    }
    const Ptr<Object_08808D54> handle = mWidget_the_class(game);
    if (handle != 0u) gt_core_object_retain_weak(game, handle);
    const Ptr<Object_08808D54> previous = word(game, self + 0x38u);
    if (previous != 0u) gt_core_object_release_weak(game, previous);
    put(game, self + 0x38u, handle);
    register_method_by_symbol(game, self, &g_method_symbol, 0x08A08E58u);
    register_attribute(game, self, text_08CA9120, 0x08A083F0u, 0x08A082A8u);
    register_native_method(game, self, text_08CA9128, 0x08A083F0u);
    register_native_method(game, self, text_08CA9134, 0x08A082A8u);
    register_native_method(game, self, text_08CA9140, 0x08A084D4u);
    register_native_method(game, self, text_08CA914C, 0x08A087ACu);
    put(game, frame.at(0x50u), method_08C8DEF0[0u]);
    put(game, frame.at(0x54u), g_08C8DEF4);
    local_48[0] = method_08C8DEE8[0u];
    local_48[1] = g_08C8DEEC;
    func_08C12A8C(game, self, text_08CA9158, frame.at(0x50u), address_of(local_48[0]));
    local_40[0] = method_08C8DEE0[0u];
    local_40[1] = g_08C8DEE4;
    local_38[0] = method_08C8DED8[0u];
    local_38[1] = g_08C8DEDC;
    func_08C12794(game, self, text_08CA9164, address_of(local_40[0]), address_of(local_38[0]));
    local_30[0] = method_08C8DED0[0u];
    local_30[1] = g_08C8DED4;
    local_28[0] = method_08C8DEC8[0u];
    local_28[1] = g_08C8DECC;
    register_holder_member(game, self, text_08CA9174, address_of(local_30[0]), address_of(local_28[0]));
    local_20[0] = method_08C8DEC0[0u];
    local_20[1] = g_08C8DEC4;
    local_18[0] = method_08C8DEB8[0u];
    local_18[1] = g_08C8DEBC;
    func_08C12794(game, self, text_08CA9184, address_of(local_20[0]), address_of(local_18[0]));
    local_10[0] = method_08C8DEB0[0u];
    local_10[1] = g_08C8DEB4;
    local_8[0] = method_08C8DEA8[0u];
    local_8[1] = g_08C8DEAC;
    func_08C12794(game, self, text_08CA9190, address_of(local_10[0]), address_of(local_8[0]));
    register_attribute(game, self, text_08CA91A0, 0x08A085B0u, 0x08A085B0u);
    return register_attribute(game, self, text_08CA8FB0, 0x08A09274u, 0x08A09274u);
}

GT_FUNCTION(0x08A09510u, register_static_push_node_names, Void, (Game &game)) {
    u32 object;
    {
        GT_FRAME(0x10u);
        object = func_08C12FF8(game);
    }
    register_names_from_push_node_list(game, object);
}

// Removes one row (index) from the grid of self: rebuilds its cell array with erase, allocation, init and copy.
GT_FUNCTION(0x08A09648u, remove_grid_row, Void, (Game &game, Ptr<Object_08A09648> self, u32 index)) {
    GT_FRAME(0x60u);
    GT_LOCAL(u32[3], local_4, 4u);
    const s32 outer = (static_cast<s32>(self->row_knots.end - self->row_knots.start) >> 2) + 1;
    const s32 inner = (static_cast<s32>(self->column_knots_end - self->column_knots_begin) >> 2) + 1;
    put(game, frame.at(0x20u), static_cast<u32>(outer));
    erase_word_element(game, address_of(self->row_knots), self->row_knots.start + index * 4u);
    const s32 rows = (static_cast<s32>(self->row_knots.end - self->row_knots.start) >> 2) + 1;
    local_4[0] = 0u;
    local_4[1] = 0u;
    local_4[2] = 0u;
    const u32 count = static_cast<u32>(inner) * static_cast<u32>(rows);
    const u32 bytes = count * 16u;
    const u32 cells = static_cast<u32>(gt_libc_memalign(game, 0x10u, bytes));
    local_4[2] = cells + bytes;
    local_4[0] = cells;
    local_4[1] = cells;
    construct_with_default_record_2(game, frame.at(0x10u));
    construct_element_copies_2(game, cells, count, frame.at(0x10u));
    destroy_range_and_free(game, frame.at(0x10u));
    local_4[1] = bytes + local_4[0];
    for (s32 i = 0; i < inner; ++i) {
        if (rows <= 0) continue;
        u32 destination = static_cast<u32>(i) * static_cast<u32>(rows) * 16u;
        const u32 base = static_cast<u32>(i) * word(game, frame.at(0x20u));
        u32 column = 0u;
        for (s32 j = 0; j < rows; ++j) {
            assign_element_vector_and_word(game, local_4[0] + destination, self->cells.f0 + ((column + base) << 4));
            column += (j == static_cast<s32>(index) ? 1u : 0u) + 1u;
            destination += 16u;
        }
    }
    if (self + 0x100u != address_of(local_4[0])) assign_vector_4(game, address_of(self->cells), address_of(local_4[0]));
    destroy_element_range_2(game, local_4[0], local_4[1]);
    if (local_4[0] != 0u) gt_libc_free(game, local_4[0]);
}

GT_FUNCTION(0x08A09824u, insert_grid_row, Void, (Game &game, Ptr<Object_08A09824> self, float position)) {
    GT_FRAME(0x70u);
    GT_LOCAL(u32[3], local_4, 4u);
    const Ptr<Object_08C13880> knots = address_of(self->row_knots);
    const Ptr<float> begin = address_of(self->row_knots.begin->f0);
    const u32 other_end = self->column_knots_end;
    const Ptr<Object_08A09824_end> end = knots->end;
    const u32 other_begin = self->column_knots_begin;
    put_float(game, frame.at(0x20u), position);
    const s32 count = static_cast<s32>(end - begin) >> 2;
    const s32 rows = (static_cast<s32>(other_end - other_begin) >> 2) + 1;
    const s32 columns = static_cast<s32>(static_cast<u32>(count) + 1u);
    if (position < 0.0f) put_float(game, frame.at(0x20u), 0.0f);
    if (1.0f < float_at(game, frame.at(0x20u))) put_float(game, frame.at(0x20u), 1.0f);

    float lower = 0.0f;
    s32 index = 0;
    bool found = false;
    if (count > 0) {
        const float value = float_at(game, frame.at(0x20u));
        do {
            const float upper = begin[index];
            if (lower <= value && value <= upper) {
                found = true;
                break;
            }
            ++index;
            lower = upper;
        } while (count != index);
    }
    if (found) {
        insert_float(game, knots, knots->begin + (static_cast<u32>(index) << 2), frame.at(0x20u));
    }
    if (count == index) {
        const float value = float_at(game, frame.at(0x20u));
        if (lower <= value && value <= 1.0f) {
            insert_float(game, knots, knots->begin + (static_cast<u32>(count) << 2), frame.at(0x20u));
        }
    }

    const Ptr<Object_08BEF140> new_begin = knots->begin;
    const Ptr<Object_08A09824_end> new_end = knots->end;
    const u32 temporary = frame.at(0x10u);
    const u32 width = static_cast<u32>((static_cast<s32>(new_end - new_begin) >> 2) + 1);
    local_4[0] = 0u;
    put(game, frame.at(0x24u), width);
    const u32 total = static_cast<u32>(rows) * width;
    const u32 bytes = total << 4;
    local_4[1] = 0u;
    local_4[2] = 0u;
    const u32 buffer = static_cast<u32>(gt_libc_memalign(game, 0x10u, bytes));
    local_4[2] = buffer + bytes;
    local_4[0] = buffer;
    local_4[1] = buffer;
    construct_with_default_record_2(game, temporary);  // a1 is what the allocation left
    construct_element_copies_2(game, buffer, total, temporary);
    destroy_range_and_free(game, temporary);  // a1 is what the fill call left, a2 / a3 are its arguments
    local_4[1] = bytes + local_4[0];

    if (rows > 0) {
        s32 row = 0;
        do {
            if (columns > 0) {
                u32 source = (static_cast<u32>(row) * static_cast<u32>(columns)) << 4;
                const u32 destination_row = static_cast<u32>(row) * word(game, frame.at(0x24u));
                u32 destination = 0u;
                s32 column = 0;
                do {
                    u32 base = self->cells.f0;
                    Ptr<Object_089F9B34> at = local_4[0] + ((destination + destination_row) << 4);
                    assign_element_vector_and_word(game, at, base + source);
                    if (index == column) {  // s7: the knot's slot, or the count when it was appended
                        ++destination;
                        base = self->cells.f0;
                        at = local_4[0] + ((destination + destination_row) << 4);
                        assign_element_vector_and_word(game, at, base + source);
                    }
                    ++column;
                    ++destination;
                    source += 0x10u;
                } while (columns != column);
            }
            ++row;
        } while (rows != row);
    }

    const Ptr<Object_089ACCA0_3> points = address_of(self->cells);
    if (points != address_of(local_4[0])) assign_vector_4(game, points, address_of(local_4[0]));
    const u32 first = local_4[0];
    destroy_element_range_2(game, first, local_4[1]);
    const u32 storage = local_4[0];
    if (storage != 0u) gt_libc_free(game, storage);
}

// Inserts a knot (clamped to 0..1) into the sorted knot vector at self+0xF4, then rebuilds the grid of 16-byte cells at self+0x100
// with one more column per row, the column at the insertion place being duplicated.
GT_FUNCTION(0x08A09AFCu, insert_grid_column, Void, (Game &game, Ptr<Object_08A09AFC> self, float value)) {
    const Ptr<Object_08C13880> knots = address_of(self->column_knots);
    GT_FRAME(0x70u);
    GT_LOCAL(float, position_at, 0x20u);
    const u32 rows_at = frame.at(0x24u);
    GT_LOCAL(u32[3], cells_at, 4u);
    const u32 end_at = frame.at(8u);

    const Ptr<Object_08A09824_end> knots_end = knots->end;
    const Ptr<Object_08BEF140> first_knot = knots->begin;
    const s32 count = static_cast<s32>(knots_end - first_knot) >> 2;

    position_at = value;
    put(game, rows_at, static_cast<u32>((static_cast<s32>(self->row_knots_end - self->row_knots_begin) >> 2) + 1));
    if (value < 0.0f) position_at = 0.0f;
    if (1.0f < position_at) position_at = 1.0f;

    float previous = 0.0f;
    s32 place = 0;
    if (count > 0) {
        const float position = position_at;
        while (place != count) {
            const float knot = first_knot[place].f0;
            if (previous <= position && position <= knot) {
                insert_float(game, knots, knots->begin + static_cast<u32>(place) * 4u, &position_at);
                break;
            }
            ++place;
            previous = knot;
        }
    }
    if (place == count) {
        const float position = position_at;
        if (previous <= position && position <= 1.0f) {
            insert_float(game, knots, knots->begin + static_cast<u32>(count) * 4u, &position_at);
        }
    }

    const Ptr<Object_08BEF140> start = knots->begin;
    const u32 width = static_cast<u32>((static_cast<s32>(knots->end - start) >> 2) + 1);
    cells_at[0] = 0u;
    const u32 row_count = word(game, rows_at);
    cells_at[1] = 0u;
    const u32 cell_count = row_count * width;
    cells_at[2] = 0u;
    const u32 bytes = cell_count << 4;
    const u32 cells = static_cast<u32>(gt_libc_memalign(game, 0x10u, bytes));
    cells_at[2] = cells + bytes;
    const u32 stride = word(game, rows_at) << 4;
    cells_at[0] = cells;
    cells_at[1] = cells;
    const u32 blank = frame.at(0x10u);
    construct_with_default_record_2(game, blank);
    construct_element_copies_2(game, cells, cell_count, blank);
    destroy_range_and_free(game, blank);
    cells_at[1] = bytes + cells_at[0];

    const s32 columns = count + 1;
    if (s32_at(game, rows_at) > 0) {
        u32 row = 0u;
        do {
            if (columns > 0) {
                u32 source = row << 4;
                u32 destination = source;
                for (s32 column = 0; column != columns; ++column) {
                    assign_element_vector_and_word(game, cells_at[0] + destination, self->cells.f0 + source);
                    if (column == place) {
                        destination += stride;
                        assign_element_vector_and_word(game, cells_at[0] + destination, self->cells.f0 + source);
                    }
                    source += stride;
                    destination += stride;
                }
            }
            ++row;
        } while (row != word(game, rows_at));
    }

    if (self + 0x100u != address_of(cells_at[0])) assign_vector_4(game, address_of(self->cells), address_of(cells_at[0]));
    destroy_element_range_2(game, cells_at[0], cells_at[1]);
    if (cells_at[0] != 0u) gt_libc_free(game, cells_at[0]);
}

// Removes column `index` from the table at `self`: erases its entry from the list at +0xF4 and rebuilds the cell array at +0x100
// (16-byte cells) without that column.
GT_FUNCTION(0x08A09DD0u, remove_grid_column, Void, (Game &game, Ptr<Object_08A09DD0> self, u32 index)) {
    GT_FRAME(0x60u);
    GT_LOCAL(u32[3], local_4, 4u);
    const Ptr<Object_08C12584> columns = address_of(self->column_knots);
    const s32 outer = (static_cast<s32>(self->row_knots_end - self->row_knots_begin) >> 2) + 1;
    erase_word_element(game, columns, columns->start + index * 4u);
    const s32 inner = (static_cast<s32>(self->column_knots.end - self->column_knots.start) >> 2) + 1;
    local_4[0] = 0u;
    local_4[1] = 0u;
    local_4[2] = 0u;
    const u32 count = static_cast<u32>(outer) * static_cast<u32>(inner);
    const u32 bytes = count * 16u;
    put(game, frame.at(0x20u), count);
    const u32 cells = static_cast<u32>(gt_libc_memalign(game, 0x10u, bytes));
    local_4[2] = cells + bytes;
    local_4[0] = cells;
    local_4[1] = cells;
    construct_with_default_record_2(game, frame.at(0x10u));
    construct_element_copies_2(game, cells, word(game, frame.at(0x20u)), frame.at(0x10u));
    destroy_range_and_free(game, frame.at(0x10u));
    local_4[1] = bytes + local_4[0];

    for (s32 row = 0; row < outer; ++row) {
        if (inner <= 0) continue;
        u32 destination = static_cast<u32>(row) * 16u;
        u32 source = destination;
        for (s32 column = 0; column != inner; ++column) {
            assign_element_vector_and_word(game, local_4[0] + destination, self->cells.f0 + source);
            if (column == static_cast<s32>(index)) source += static_cast<u32>(outer) * 16u;
            destination += static_cast<u32>(outer) * 16u;
            source += static_cast<u32>(outer) * 16u;
        }
    }

    if (self + 0x100u != address_of(local_4[0])) assign_vector_4(game, address_of(self->cells), address_of(local_4[0]));
    destroy_element_range_2(game, local_4[0], local_4[1]);
    if (local_4[0] != 0u) gt_libc_free(game, local_4[0]);
}

// mColorFace_copy_from(this, const source *other): mWidget_copy_from(this, other); with other, its lists +0xE8 / +0xF4
// (assign_float_vector) and +0x100 (assign_vector_4) when flagged (0x20 of +0x1A0), the list +0x10C
// (assign_element_vector_and_word), the floats +0x11C / +0x120 / +0x150..+0x158, the three colour blocks +0x130 / +0x160 /
// +0x180 (Vector4_assign and their +0x10) and the flag bits 0-7 of +0x1A0 are copied.
GT_FUNCTION(0x08A09F84u, mColorFace_copy_from, Void, (Game &game, Ptr<Object_089E1F4C> self, Ptr<Object_0896E9F4_1> other)) {
    GT_FRAME(0x20u);
    (void)mWidget_copy_from(game, pointer_cast<Object_08808D54>(self), other);
    if (other == 0u) return;
    if ((other->style.fB0 & 32u) != 0u && self != other) {
        (void)assign_float_vector(game, address_of(self->fE8), address_of(other->color));
        (void)assign_float_vector(game, address_of(self->fF4), other + 244u);
        (void)assign_vector_4(game, address_of(self->f100), other + 256u);
    }
    (void)assign_element_vector_and_word(game, address_of(self->face_color), other + 268u);
    const auto copy_block = [&](u32 at) {
        if (self == other) return;
        (void)Vector4_assign(game, self + at, other + at);
        put(game, self + at + 16u, word(game, other + at + 16u));
    };
    u32 flags = self->mode_flags;
    put(game, self + 284u, other->style.f2C);
    flags = (flags & ~0xC0u) | (other->style.fB0 & 0xC0u);
    self->mode_flags = flags;
    put(game, self + 288u, other->style.style);
    copy_block(304u);
    for (const u32 at : {336u, 340u, 344u}) put(game, self + at, word(game, other + at));
    copy_block(352u);
    copy_block(384u);
    flags = self->mode_flags;
    for (unsigned bit = 0u; bit < 6u; ++bit) {
        flags = (flags & ~(1u << bit)) | (other->style.fB0 & (1u << bit));
        self->mode_flags = flags;
    }
}

// 08A0A12C: four sub-objects; the first two calls are guarded by equality, the third path returns or tail-calls.
GT_FUNCTION(0x08A0A12Cu, assign_three_vectors, Word, (Game &game, Ptr<Object_08A0A12C> self, Ptr<Object_08A0A12C_1> first, Ptr<Object_08A0A12C_1> second, u32 third)) {
    {
        GT_FRAME(0x10u);
        if (self + 0xE8u != first) {
            assign_float_vector(game, address_of(self->fE8), first);
        }
        if (self + 0xF4u != second) {
            assign_float_vector(game, address_of(self->fF4), second);
        }
        if (self + 0x100u == third) {
            return self + 0x100u;
        }
    }
    return assign_vector_4(game, address_of(self->third_vector), third);
}

GT_FUNCTION(0x08A0AD70u, construct_field_name, Void, (Game &game, u32 value, Ptr<Object_08A0AD70_1> object)) {
    GT_FRAME(0x10u);
    {
        const u32 self = value;
        construct_name_from_key(game, self, object->name_key);
    }
}

// 0x08A0AE60 (the three floats at sp + 0/+4/+8 are read by 0x08A0AD9C(color, sp, sp + 4, sp + 8); v0 = f0 = a fraction): a quarter of a value that
// takes the frame's word at +4 as a limit: below 0.25 it is 1 - the word at +8, else the word at 0 gains 1/3 (wrapped below 1 by one),
// is multiplied by 3 and has 1 added; the result is multiplied by 0.25 into f0.
GT_FUNCTION(0x08A0AE60u, compute_color_sort_key, Float, (Game &game, u32 color)) {
    GT_FRAME(0x20u);
    GT_LOCAL(float, local_0, 0u);
    GT_LOCAL(float, local_4, 4u);
    GT_LOCAL(float, local_8, 8u);
    convert_color_to_hsv(game, color, &local_0, &local_4, &local_8);
    const float limit = local_4;
    const float third = local_8;
    float scaled;
    if (0.25f <= limit) {
        float advanced = local_0 + std::bit_cast<float>(0x3EAAAAABu);
        local_0 = advanced;
        if (1.0f < advanced) {
            advanced = advanced - 1.0f;
            local_0 = advanced;
        }
        scaled = hot::psp_mul(advanced, 3.0f) + 1.0f;
    } else {
        scaled = 1.0f - third;
    }
    return hot::psp_mul(scaled, 0.25f);
}

// convert_hsv_to_rgb_2 turns (hue, saturation, value) into three floats that are stored at self+0, self+4 and self+8; the float at self+0xC
// is written back unchanged, self+0x10 becomes -1, and -1 is returned.
GT_FUNCTION(0x08A0AF00u, set_color_from_hsv, Word, (Game &game, Ptr<Object_08A0AF00> self, float hue, float saturation, float value)) {
    GT_FRAME(0x30u);
    GT_LOCAL(float, first_out, 0u);
    GT_LOCAL(float, second_out, 4u);
    GT_LOCAL(float, third_out, 8u);
    const float fourth = self->fourth_component;
    convert_hsv_to_rgb_2(game, &first_out, &second_out, &third_out, hue, saturation, value);
    const float first = first_out;
    const float second = second_out;
    const float third = third_out;
    self->f10 = 0xFFFFFFFFu;
    self->first_component = first;
    self->f4 = second;
    self->third_component = third;
    self->fourth_component = fourth;
    return 0xFFFFFFFFu;
}

// set_index_and_load_entry(this, i): +0x10 = i and, for i >= 0, the block of entry i (get_entry_first_word_2) copied in
// (Vector4_assign).
GT_FUNCTION(0x08A0B050u, set_index_and_load_entry, Void, (Game &game, Ptr<Object_08A0B050> self, u32 i)) {
    self->color_index = i;
    if (static_cast<s32>(i) < 0) return;
    u32 block;
    {
        GT_FRAME(0x10u);
        block = get_entry_first_word_2(game, i);
    }
    Vector4_assign(game, self, block);
}

GT_FUNCTION(0x08A0B114u, compare_four_float_components, Word, (Game &game, u32 self, u32 other)) {
    for (u32 off = 0u; off < 0x10u; off += 4u) {
        const float self_component = float_at(game, self + off);
        const float other_component = float_at(game, other + off);
        if (off == 8u) {} if (!(self_component == other_component)) { return 0u;  } }
    return 1u;
}

GT_FUNCTION(0x08A0B180u, compare_four_floats_not_equal, Word, (Game &game, u32 self, u32 other)) {
    u32 answer = 0u;
    {
        GT_FRAME(0x10u);
        answer = compare_four_float_components(game, self, other);
    }
    return (answer ^ 1u) & 0xFFu;
}

// 0x08A0B1A4 (a0 and a1 = two ranges, begin at +0 and end at +4): 1 when both hold as many 0x20-byte elements and
// 0x08A0B180 answers 0 for every pair of them, 0 otherwise.
GT_FUNCTION(0x08A0B1A4u, are_record_ranges_equal, Word, (Game &game, Ptr<Object_08A0B1A4> left, Ptr<Object_08A0B1A4_1> right)) {
    GT_FRAME(0x20u);
    const u32 left_first = left->records_begin;
    const u32 right_first = right->records_begin;
    const s32 count = static_cast<s32>(static_cast<u32>(static_cast<s32>((left->records_end - left_first)) >> 5));
    const s32 other_count = static_cast<s32>(static_cast<u32>(static_cast<s32>((right->f4 - right_first)) >> 5));
    bool equal = false;
    if (count == other_count) {
        equal = true;
        for (s32 index = 0; index < count; ++index) {
            const u32 offset = static_cast<u32>(index) * 0x20u;
            if (compare_four_floats_not_equal(game, left_first + offset, right_first + offset) != 0u) {
                equal = false;
                break;
            }
        }
    }
    return equal ? 1u : 0u;
}

// 0x08A0B240: the same shape over are_record_ranges_equal.
GT_FUNCTION(0x08A0B240u, are_record_ranges_different, Word, (Game &game, u32 self, u32 other)) {
    GT_FRAME(0x10u);
    const u32 answer = are_record_ranges_equal(game, self, other);
    return (answer ^ 1u) & 0xFFu;
}

GT_FUNCTION(0x08A0B9B8u, mCancelEvent_the_class, Word, (Game &game)) {
    return g_m_cancel_event_class;
}

GT_FUNCTION(0x08A0B9C4u, mCancelEvent_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_m_cancel_event_class = result;
    return result;
}

GT_FUNCTION(0x08A0B9E8u, mCancelEvent_forget_class, Word, (Game &game)) {
    g_m_cancel_event_class = 0u;
    return ((data_cancel_event_class_id) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A0B9F4u, mCancelEvent_holder_class, Word, (Game &game)) {
    return mCancelEvent_the_class(game);
}

GT_FUNCTION(0x08A0B9FCu, mCancelEvent_construct_2, Word, (Game &game, Ptr<mCancelEvent> self, u32 x, u32 value)) {
    GT_FRAME(0x10u);
    mWidgetEvent_construct(game, pointer_cast<Object_08965984>(self), x, value);
    self->method_table = methods_of_mCancelEvent;
    return methods_of_mCancelEvent;
}

GT_FUNCTION(0x08A0BA2Cu, mCancelEvent_construct, Void, (Game &game, Ptr<mCancelEvent> self, u32 x, u32 value)) {
    GT_FRAME(0x10u);
    mWidgetEvent_construct(game, pointer_cast<Object_08965984>(self), x, value);
    self->method_table = methods_of_mCancelEvent;
}

GT_FUNCTION(0x08A0BADCu, mCancelEvent_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_cancel_event_class_record, text_08CA9280, 0x24u, 0x08A0B9C4u, 0x08A0C054u, 0x08A0B9E8u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08A0BB38u, func_08A0BB38, Word, (Game &game, u32 target, u32 source)) {
    return func_08965844(game, target, source);
}

GT_FUNCTION(0x08A0BB40u, func_08A0BB40, Word, (Game &game, u32 target, u32 source)) {
    return func_08965844(game, target, source);
}

GT_FUNCTION(0x08A0BB48u, func_08A0BB48, Word, (Game &game, u32 target, u32 source)) {
    return func_08965854(game, target, source);
}

GT_FUNCTION(0x08A0BB50u, func_08A0BB50, Word, (Game &game, u32 target, u32 source)) {
    return func_08965854(game, target, source);
}

GT_FUNCTION(0x08A0BB58u, mCancelEvent_take_or_empty, Word, (Game &game, u32 out, Ptr<Object_08A0BB58_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, out, 0u);
        return 1u;
    }
    const u32 type = mCancelEvent_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) != 0u) {
        gt_core_holder_reset(game, out, source->f0);
        return 1u;
    }
    GT_FRAME(0x30u);
    GT_LOCAL(u32, made, 0u);
    Holder_make_empty(game, address_of(made));
    u32 holds = 0u;
    const u32 value = made;
    if (value != 0u) {
        gt_core_holder_reset(game, out, value);
        holds = 1u;
    }
    gt_core_holder_destroy(game, &made);
    return holds;
}

GT_FUNCTION(0x08A0BC04u, mCancelEvent_holder_from, Void, (Game &game, u32 out, u32 source)) {
    func_08965854(game, out, &g_empty_holder);  // a holder that holds nothing
    mCancelEvent_take_or_empty(game, out, source);
}

// 0x08A0BD2C: call 0x08965854(a0, 0x08CF6ED8); tail 0x08A0BB58(a0, a1).
GT_FUNCTION(0x08A0BD2Cu, mCancelEvent_holder_from_2, Word, (Game &game, u32 self, u32 other)) {
    {
        GT_FRAME(0x10u);
        func_08965854(game, self, &g_empty_holder);
    }
    return mCancelEvent_take_or_empty(game, self, other);
}

// 0x08A0BDD8: the same shape as 0x089F5A00 with the builder 0x08A0BA2C and the receiver 0x08965854.
GT_FUNCTION(0x08A0BDD8u, create_and_send_event, Word, (Game &game, u32 self, u32 second, u32 third)) {
    GT_FRAME(0x30u);
    const Ptr<mCancelEvent> record = allocate_memory(game, 0x24u, 4u);
    mCancelEvent_construct(game, record, second, third);
    put(game, frame.at(0u), record);
    return func_08965854(game, self, frame.at(0u));
}

// 0x08A0BE48(slot, 0, 0) into a slot at sp + 0; then 0x08A5BAD8(self, word(slot)) unless self is the slot, then 0x08A5B9EC(slot).
GT_FUNCTION(0x08A0BEB8u, assign_new_event, Word, (Game &game, u32 self)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, slot, 0u);
    send_new_event(game, address_of(slot), 0u, 0u);
    if (self != address_of(slot)) gt_core_holder_reset(game, self, slot);
    return gt_core_holder_destroy(game, &slot);
}

GT_FUNCTION(0x08A0BF00u, func_08A0BF00, Word, (Game &game, Ptr<mCancelEvent> self)) {
    self->method_table = methods_of_mCancelEvent;
    return mWidgetEvent_destroy_2(game, pointer_cast<Object_08965984>(self));
}

GT_FUNCTION(0x08A0BF10u, mCancelEvent_destroy, Word, (Game &game, Ptr<mCancelEvent> self)) {
    self->method_table = methods_of_mCancelEvent;
    return mWidgetEvent_destroy_2(game, pointer_cast<Object_08965984>(self));
}

GT_FUNCTION(0x08A0BF20u, mCancelEvent_destroy_and_free, Void, (Game &game, Ptr<mCancelEvent> self)) {
    self->method_table = methods_of_mCancelEvent;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08965A3Cu, {self});
    }
    free_memory(game, self);
}

} // namespace gt::game
