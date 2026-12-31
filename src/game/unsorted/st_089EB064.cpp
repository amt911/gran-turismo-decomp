// Structured rewrites of functions from 089EB064 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CA7.hpp"
#include "gt/globals/08CBA.hpp"
#include "gt/globals/08CCD.hpp"
#include "gt/globals/08CF5.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/0898.hpp"
#include "gt/types/0899.hpp"
#include "gt/types/089E.hpp"
#include "gt/types/089F.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089EB064 {

using namespace gt::game::structured;

namespace {

// Drops one reference to the counted text whose characters are at `text` (the shared empty text 0x08D74FD0 is never freed).
static void release_text_078(Runtime &rt, AllegrexContext &ctx, u32 text, u32 scratch) {
    const u32 block = text - 0xCu;
    if (block == &g_empty_string_sentinel) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {block, scratch});
}

// Builds a reader {table, empty text, -1, output} at `reader`, hands it to the stream's virtual +8, then releases its text.
static void read_through_078(Runtime &rt, AllegrexContext &ctx, u32 stream, u32 reader, u32 reader_table, u32 output,
                             u32 scratch) {
    const u32 table = word(rt, stream);
    put(rt, reader + 4u, &g_empty_string_table);
    put(rt, reader + 8u, 0xFFFFFFFFu);
    put(rt, reader + 0xCu, output);
    put(rt, reader, reader_table);
    call_pointer(rt, ctx, word(rt, table + 8u), {stream, reader, table});
    const u32 text = word(rt, reader + 4u);
    put(rt, reader, methods_08CCD990);
    give(ctx, methods_08CCD990);
    release_text_078(rt, ctx, text, scratch);
}

// The release build's null check: calls the (empty) reporter with the class name when the pointer is null.
static void require_object_078(Runtime &rt, AllegrexContext &ctx, u32 object, u32 class_name) {
    if (object == 0u) call(rt, ctx, guest::null_object_check, {class_name});
}

} // namespace

} // namespace st_089EB064
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_089EB064;

// Under the lock 0x08CF575C, walks the cells of the rectangle of columns +0x1B8..+0x1BC and rows +0x1C0..+0x1C4 of
// `self` (a0), hands each cell's object to 0x08A009CC with `target` (a1) and serves the pending request at +0x1D8.
GT_FUNCTION(0x089EB064u, mIconBox_update_visible_cell_items, Word, (Game &game, Ptr<mIconBox> self, Ptr<Object_08809BB0_1> target)) {
    u32 result = 0u;
    constexpr u32 lock = &g_m_icon_box_items_mutex;
    {
        GT_FRAME(0x30u);
        mComposite_update_children_inherit_flags(game, pointer_cast<Object_08A00AB0>(self), target);
        if ((result = mWidget_get_visible(game, pointer_cast<mWidget>(self))) == 0u) return result;
        const s32 selected_state = s32_at(game, self + 0x19Cu);
        if (selected_state < 0) return static_cast<u32>(selected_state);
        gt_libc_page_heap_heap_lock(game, lock);
        update_visible_cells(game, pointer_cast<Object_089699D8>(self), target);

        s32 row = signed_of(self->first_row);
        s32 last_row = signed_of(self->last_row);
        if (!(last_row < row)) {
            s32 last_column = s32_at(game, self + 0x1BCu);
            do {
                s32 column = s32_at(game, self + 0x1B8u);
                if (!(last_column < column)) {
                    do {
                        if (column < signed_of(self->column_count) && row < signed_of(self->row_count)) {
                            const u32 cell = get_cell_index(game, self, static_cast<u32>(column), static_cast<u32>(row));
                            const Ptr<Object_08808D54> object = place_item_widget(game, pointer_cast<Object_089699D8>(self), cell);
                            if (object != 0u) {
                                const u32 known = self->holder;
                                if (known == 0u || object != known) update_child_and_inherit_flags(game, pointer_cast<Object_08A009CC>(self), target, object);
                            }
                            const bool active = mWidget_get_focus(game, pointer_cast<mWidget>(self)) != 0u;
                            if (active && cell == word(game, self + 0x19Cu)) {
                                if (self->state != 0u && (self->fE0 & 0x01000000u) == 0u) {
                                    const Ptr<Object_08808D54> preferred = self->preferred_object;
                                    const Ptr<Object_08808D54> subject = preferred != 0u ? preferred : object;
                                    if (subject != 0u && mWidget_get_can_focus(game, subject) != 0u) {
                                        set_widget_focus_locked(game, target, subject);
                                    }
                                }
                                last_column = s32_at(game, self + 0x1BCu);
                                self->state = 0u;
                            } else {
                                last_column = s32_at(game, self + 0x1BCu);
                            }
                        }
                        ++column;
                    } while (!(last_column < column));
                    last_row = signed_of(self->last_row);
                }
                ++row;
            } while (!(last_row < row));
        }
    }
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, lock));
}

// Reads a flag byte from the stream (a1) and stores (byte != 0) as bit 4 of the word at +0x150 of the object (a0).
GT_FUNCTION(0x089EBE18u, read_flag_from_stream, Word, (Game &game, Ptr<Object_089EBE18> self, u32 stream)) {
    GT_FRAME(0x30u);
    const u32 value = frame.at(1u);
    read_through_078(game.rt, game.ctx, stream, frame.at(4u), methods_08CCD9C0, value, frame.at(0u));
    const u32 flag = u8_at(game, value) != 0u ? 1u : 0u;
    self->flags = with_bit_field(self->flags, flag, 4u, 1u);
    return flag;
}

// Hands `value` (a1) to 0x08A71AB8 on the stream at +0x10 of the object (a0) and counts it at +0x28.
GT_FUNCTION(0x089EC7BCu, write_byte_and_count, Word, (Game &game, Ptr<Object_08985E1C> self, u32 value)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08A71AB8> stream = self->stream;
    require_object_078(game.rt, game.ctx, stream, text_08CA7CD0);
    write_stream_byte_check_status(game, stream, value);
    const u32 written = self->f28 + 1u;
    self->f28 = written;
    return written;
}

// Fills the float pairs at +0x268 of the widget built from a1, from the array of number pairs in the script arguments (a3);
// a2 is the argument count, and with two or more the second argument is the first index to fill.
GT_FUNCTION(0x089EEA4Cu, MGraphFace_changePoints, Void, (Game &game, u32, u32 reference, s32 count, Ptr<Object_089EEA4C_3> arguments)) {
    constexpr u32 widget_name = text_08CA7EB4;
    constexpr u32 array_name = text_08CA7F04;
    constexpr u32 number_name = text_08CA7E0C;
    GT_FRAME(0x60u);
    GT_LOCAL(u32, widget_holder, 0xCu);
    mGraphFace_holder_from(game, address_of(widget_holder), reference);
    if (count > 0) {
        const Ptr<Object_089EEA4C_widget> widget = widget_holder;
        require_object_078(game.rt, game.ctx, widget, widget_name);
        GT_LOCAL(u32, array_holder, 0x10u);
        hArray_holder_from(game, &array_holder, address_of(arguments->array_holder));
        const Ptr<Object_089EEA4C_array> array = array_holder;
        require_object_078(game.rt, game.ctx, array, array_name);
        const Ptr<Object_089EEA4C_out> pairs = address_of(widget->f268);
        const s32 points = signed_of(array->end - array->begin) >> 2;
        u32 first = 0u;
        if (count >= 2) {
            const u32 number = arguments->f4;
            require_object_078(game.rt, game.ctx, number, number_name);
            first = call_virtual(game, number, 0x3Cu, {number}).v0;
        }
        const Ptr<Object_089EEA4C_current> current = widget_holder;
        require_object_078(game.rt, game.ctx, current, widget_name);
        const u32 total = current->f264;
        if (points > 0 && signed_of(first) < signed_of(total)) {
            GT_LOCAL(Object_0881E0AC_3, element_holder, 8u);
            GT_LOCAL(u32, pair_holder, 0x14u);
            GT_LOCAL(u32, x_holder, 4u);
            GT_LOCAL(u32, y_holder, 0u);
            u32 index = 0u;
            do {
                const u32 source = array_holder;
                require_object_078(game.rt, game.ctx, source, array_name);
                call_virtual(game, source, 0x84u, {address_of(element_holder), source, index});
                hArray_holder_from(game, &pair_holder, &element_holder);
                gt_core_holder_destroy(game, &element_holder.f0);

                const u32 pair = pair_holder;
                const Ptr<Object_089EEA4C_out> out = pairs + (index + first) * 8u;
                require_object_078(game.rt, game.ctx, pair, array_name);
                call_virtual(game, pair, 0x84u, {address_of(x_holder), pair, 0u});
                const Ptr<Object_089EEA4C_x_number> x_number = x_holder;
                require_object_078(game.rt, game.ctx, x_number, number_name);
                const float x = call_pointer(game, x_number->f0->f54, {x_number}).f0;

                const u32 pair_again = pair_holder;
                require_object_078(game.rt, game.ctx, pair_again, array_name);
                call_virtual(game, pair_again, 0x84u, {address_of(y_holder), pair_again, 1u});
                const Ptr<Object_089EEA4C_y_number> y_number = y_holder;
                require_object_078(game.rt, game.ctx, y_number, number_name);
                const float y = call_pointer(game, y_number->method_table->f54, {y_number}).f0;
                ++index;

                out->y = y;
                out->f0 = x;
                gt_core_holder_destroy(game, &y_holder);
                gt_core_holder_destroy(game, &x_holder);
                gt_core_holder_destroy(game, &pair_holder);
            } while (points != signed_of(index) && index != total - first);
        }
        gt_core_holder_destroy(game, &array_holder);
    }

    const Ptr<Object_089EDEDC> widget = widget_holder;
    Ptr<Object_089EDEDC> current = widget;
    if (widget == 0u) {
        require_object_078(game.rt, game.ctx, widget, widget_name);
        current = widget_holder;
    }
    require_object_078(game.rt, game.ctx, current, widget_name);
    compute_segment_lengths(game, widget, current->point_count);
    gt_core_holder_destroy(game, &widget_holder);
}

// Initialises `self` (a0): resets the holders at +0x240/+0x244, runs the base setup and, with a `source` (a1), copies its
// settings from +0x22C to +0x264.
GT_FUNCTION(0x089F01F4u, mGraphFace_copy_from, Void, (Game &game, Ptr<mGraphFace> self, Ptr<Object_0896E9F4_1> source)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, first, 4u);
    func_089E4C14(game, &first, &g_empty_holder);
    if (self + 0x240u != address_of(first)) gt_core_holder_reset(game, self + 0x240u, first);
    gt_core_holder_destroy(game, &first);
    GT_LOCAL(u32, second, 0u);
    func_089E4C14(game, &second, &g_empty_holder);
    if (self + 0x244u != address_of(second)) gt_core_holder_reset(game, self + 0x244u, second);
    gt_core_holder_destroy(game, &second);
    mImageFace_copy_from(game, pointer_cast<Object_089E1F4C>(self), source);
    if (source == 0u) return;

    const u32 field_234 = word(game, source + 0x234u);
    const u32 field_230 = source->movie_data.name;
    const u32 field_22C = word(game, source + 0x22Cu);
    bits(self->f234) = field_234;
    self->f230 = field_230;
    self->graph_type = field_22C;
    String_assign(game, self + 0x238u, source + 0x238u);
    String_assign(game, address_of(self->string), source + 0x23Cu);
    const u32 field_248 = word(game, source + 0x248u);
    const u32 field_24C = word(game, source + 0x24Cu);
    const u32 field_250 = word(game, source + 0x250u);
    const u32 field_254 = word(game, source + 0x254u);
    put(game, self + 0x248u, field_248);
    put(game, self + 0x24Cu, field_24C);
    put(game, self + 0x250u, field_250);
    put(game, self + 0x254u, field_254);
    set_point_data(game, self, address_of(source->point_data));
}

// Reads a text from the stream (a1), builds a value from it with 0x089ECF44 and stores it in the object (a0) with 0x089F0054.
GT_FUNCTION(0x089F0304u, read_path, Void, (Game &game, Ptr<Object_089F0054> self, u32 stream)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, name, 8u);
    GT_LOCAL(u32, result, 4u);
    name = &g_empty_string_table;
    read_through_078(game.rt, game.ctx, stream, frame.at(0xCu), methods_08CCD9D8, address_of(name), frame.at(2u));
    copy_string_2(game, address_of(result), stream, &name);
    func_089F0054(game, self, &result);
    release_text_078(game.rt, game.ctx, result, frame.at(1u));
    const u32 text = name;
    release_text_078(game.rt, game.ctx, text, frame.at(0u));
}

// Reads a float from the stream (a1) into +0x250 of the object (a0).
GT_FUNCTION(0x089F059Cu, mGraphFace_load_tail_length, Void, (Game &game, Ptr<Object_089F059C> self, u32 stream)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, value, 4u);
    read_through_078(game.rt, game.ctx, stream, frame.at(8u), methods_08CCD9F0, address_of(value), frame.at(0u));
    self->tail_length = value;
}

// Reads a float from the stream (a1) into +0x234 of the object (a0).
GT_FUNCTION(0x089F07B8u, mGraphFace_load_line_width, Void, (Game &game, Ptr<Object_089F07B8> self, u32 stream)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, value, 4u);
    read_through_078(game.rt, game.ctx, stream, frame.at(8u), methods_08CCD9F0, address_of(value), frame.at(0u));
    self->line_width = value;
}

// Constructs the object (a0) from a1: a vector at +0x20 of `count` (a2) elements, converted from and then reset to the
// entries of the array of holders `source` (a3).
GT_FUNCTION(0x089F12C4u, mFunctionEvent_construct, Void, (Game &game, Ptr<mFunctionEvent> self, Ptr<u32> parent, u32 count, Ptr<u32> source)) {
    GT_FRAME(0x40u);
    const Ptr<Object_089F1120_range> vector = self + 0x20u;
    const u32 bytes = count * 4u;
    mEvent_construct(game, pointer_cast<Object_089FD978>(self));
    self->method_table = methods_of_mFunctionEvent;
    Holder_copy_3(game, self + 0x1Cu, parent);
    self->begin = 0u;
    vector->f4 = 0u;
    vector->f8 = 0u;
    const u32 block = allocate_memory(game, bytes, 4u);
    vector->f8 = block + bytes;
    self->begin = block;
    vector->f4 = block;
    GT_LOCAL(u32, holder, 4u);
    Holder_make_empty(game, address_of(holder));
    fill_with_holder_copies(game, block, count, &holder);
    gt_core_holder_destroy(game, &holder);
    u32 begin = self->begin;
    vector->f4 = bytes + begin;
    if (signed_of(count) > 0) {
        for (u32 index = 0u;;) {
            const u32 slot = begin + index * 4u;
            ++index;
            if (source != slot) gt_core_holder_reset(game, slot, *source);
            ++source;
            if (count == index) break;
            begin = self->begin;
        }
    }
}

// Allocates a 0x2C byte object, constructs it with 0x089F12C4(object, a1, a2, a3) and passes it, through a stack slot, to
// 0x089FDAB0 with a0.
GT_FUNCTION(0x089F14D0u, create_and_register_function_event_2, Word, (Game &game, u32 owner, u32 parent, u32 count, Ptr<u32> source)) {
    GT_FRAME(0x30u);
    const Ptr<mFunctionEvent> object = allocate_memory(game, 0x2Cu, 4u);
    mFunctionEvent_construct(game, object, parent, count, source);
    const u32 slot = frame.at(0u);
    put(game, slot, object);
    return func_089FDAB0(game, owner, slot);
}

} // namespace gt::game

