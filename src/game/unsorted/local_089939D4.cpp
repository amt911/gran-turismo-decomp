// Functions that share the helpers of this file.
#include "gt/globals/08CA4.hpp"
#include "gt/globals/08CC9.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/0899.hpp"
#include "gt/types/089D.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/0899.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// Fills the object's three slots (+0x138, +0x13C, +0x140) with the entries of its list (+0xF4), other than `skip`,
// whose record matches the slot's name, then updates the first one according to the flag at +0x120.
GT_FUNCTION(0x089939D4u, assign_named_child_slots, Void, (Game &game, Ptr<Object_089939D4> object, u32 skip)) {
    VisibleRegisters visible(game);
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08A69B3C, first_name, 0u);
    GT_LOCAL(Object_08A69B3C, second_name, 4u);
    GT_LOCAL(Object_08A69B3C, third_name, 8u);
    visible.set(1u, object);
    visible.set(2u, skip);
    visible.set(3u, address_of(third_name));
    visible.set(4u, address_of(second_name));
    object->f138 = 0u;
    object->f13C = 0u;
    object->f140 = 0u;
    Symbol_from_text(game, &first_name, text_08CA4140);
    Symbol_from_text(game, &second_name, text_08CA4148);
    Symbol_from_text(game, &third_name, text_08CA4154);
    Ptr<Object_08808D54> entry = object->entry;
    visible.set(0u, entry);
    for (; entry != 0u; entry = func_08968A38(game, entry), visible.set(0u, entry)) {
        if (entry == skip) continue;
        if (object->f138 == 0u) {
            const Ptr<u32> record = func_08A7BCC0(game, entry);
            if (*record == first_name.symbol) {
                object->f138 = entry;
                continue;
            }
        }
        if (object->f13C == 0u) {
            const Ptr<u32> record = func_08A7BCC0(game, entry);
            if (*record == second_name.symbol) {
                object->f13C = entry;
                continue;
            }
        }
        if (object->f140 == 0u) {
            const Ptr<u32> record = func_08A7BCC0(game, entry);
            if (*record == third_name.symbol) object->f140 = entry;
        }
    }
    const Ptr<Object_08808D54> first = object->f138;
    if (first != 0u) {
        mWidget_set_packable(game, first, 1u);
        const u32 flag = object->f120;
        const Ptr<Object_08808D54> chosen = object->f138;
        if (flag != 0u) {
            mWidget_set_pack_fill_y(game, chosen, 1u);
        } else {
            mWidget_set_pack_fill_x(game, chosen, 1u);
        }
    }
    Symbol_release(game, &third_name.symbol);
    Symbol_release(game, &second_name.symbol);
    Symbol_release(game, &first_name.symbol);
}

// With a target (+0x130), sets the two scroll bars' windows from the sizes of the object and target and the target's
// position, keeps the remaining offset at +0x144 / +0x148; then 0x08A00C58(object, value).
GT_FUNCTION(0x08995DB0u, mScrollClip_draw_and_update_scrollbars, Void, (Game &game, Ptr<Object_089699D8> object, Ptr<Object_08809BB0_1> value)) {
    VisibleRegisters visible(game);
    GT_FRAME(0x30u);
    visible.set(0u, object);
    visible.set(1u, value);
    if (object->scrollbar != 0u) {
        GT_LOCAL(float, view_width, 0u);
        GT_LOCAL(float, view_height, 4u);
        GT_LOCAL(float, content_width, 8u);
        GT_LOCAL(float, content_height, 0xCu);
        GT_LOCAL(float, position_x, 0x10u);
        GT_LOCAL(float, position_y, 0x14u);
        get_rectangle_by_mode(game, pointer_cast<Object_08965BE0>(object), 0u, 0u, &view_width, &view_height);
        get_rectangle_by_mode(game, pointer_cast<Object_08965BE0>(object->scrollbar), &content_width, &content_height, 0u, 0u);
        get_size_2(game, pointer_cast<Object_08965BE0>(object->scrollbar), &position_x, &position_y);
        const Ptr<Object_08A0E918> horizontal = get_horizontal_scrollbar(game, object);
        if (horizontal != 0u) {
            set_fade_window(game, horizontal, -content_width, view_width, position_x, object->vertical_scroll);
        }
        const Ptr<Object_08A0E918> vertical = get_vertical_scrollbar(game, object);
        if (vertical != 0u) {
            set_fade_window(game, vertical, -content_height, view_height, position_y, object->horizontal_scale);
        }
        const float offset_x = view_width - position_x;
        const float offset_y = view_height - position_y;
        object->offset_x = offset_x;
        object->offset_y = offset_y;
    }
    mComposite_draw_item(game, object, value);
}

// When mode == 2, builds an object with 0x089DB3B4 into the frame, feeds it source and source + 4 (0x089DEBD4, 0x089DE324),
// runs 0x089DB14C on it with (1, 1, 0) and destroys the temporary. Returns the last callee's v0, else 2.
GT_FUNCTION(0x089DEE70u, MImageShape_updateVT, Word, (Game &game, u32, u32 input, u32 mode, Ptr<Object_089DCE68_1> source)) {
    VisibleRegisters visible(game);
    GT_FRAME(0x20u);
    GT_LOCAL(u32, holder, 0u);
    if (mode != 2u) return 2u;
    visible.set(1u, source);
    mImageShape_holder_from(game, address_of(holder), input);
    const auto checked = [&] {
        const u32 object = holder;
        visible.set(0u, object);
        if (object == 0u) gt_core_null_object_check(game);
        return object;
    };
    const Ptr<Object_089DCE68> first = checked();
    set_vertices_from_list(game, first, source);
    const Ptr<Object_089DE324> second = checked();
    set_texture_coords_from_list(game, second, address_of(source->texture_coords));
    const Ptr<Object_089DB14C> third = checked();
    mImageShape_update(game, third, 1u, 1u, 0u);
    return gt_core_holder_destroy(game, &holder);
}

// Destructor of the object: resets its two vtables, releases the string at +0x1E0, destroys the holders at +0x190,
// +0x18C, +0x188 and +0x184, then the two arrays of triples at +0x168 (last first), +0x15C and the base 0x0899AFCC.
GT_FUNCTION(0x089E67FCu, mIconBox_destroy_2, Word, (Game &game, Ptr<mIconBox> self)) {
    VisibleRegisters visible(game);
    GT_FRAME(0x20u);
    visible.set(1u, self);
    const u32 text = self->text;
    self->method_table = methods_of_mIconBox;
    const u32 header = text - 0xCu;
    visible.set(0u, header);
    self->secondary_method_table = methods_08CC9608;
    if (header != &g_empty_string_sentinel) {
        if (signed_of(exchange_and_add(game, text - 4u, 0xFFFFFFFFu)) <= 0) String_free_block(game, header);
    }
    gt_core_holder_destroy(game, self + 0x190u);
    gt_core_holder_destroy(game, address_of(self->f18C));
    gt_core_holder_destroy(game, self + 0x188u);
    const Ptr<Object_089E8408_current> arrays = self + 0x168u;
    visible.set(2u, arrays);
    gt_core_holder_destroy(game, self + 0x184u);
    if (arrays != 0u) {
        for (u32 cursor = self + 0x180u; cursor != arrays;) {
            cursor -= 0xCu;
            visible.set(0u, cursor);
            destroy_listbox_vector_holders(game, Ptr<Object_089E67FC_cursor>(cursor)->f0, Ptr<Object_089E67FC_cursor>(cursor)->f4, frame.at(0u));
            const u32 data = Ptr<Object_089E67FC_cursor>(cursor)->f0;
            if (data != 0u) free_memory(game, data);
        }
        visible.set(0u, arrays - 0xCu);  // the exit branch's delay slot steps once more
    }
    gt_core_holder_destroy(game, address_of(self->holder));
    return destroy_iconbox_base(game, self);
}

} // namespace gt::game
