// Structured rewrites of functions from 089B4E2C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C8C.hpp"
#include "gt/globals/08CA5.hpp"
#include "gt/globals/08CCD.hpp"
#include "gt/globals/08CF4.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08BF.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/089B.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A3.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089B4E2C {

using namespace gt::game::structured;

namespace {

// Copies a two-word constant to the stack (both words are read first) and returns its first word.
static u32 copy_pair_068(Runtime &rt, u32 to, u32 from) {
    const u32 first = word(rt, from);
    const u32 second = word(rt, from + 4u);
    put(rt, to, first);
    put(rt, to + 4u, second);
    return first;
}

// Drops one use of the string whose characters are at `data`; the shared empty string is never freed.
static void release_text_068(Runtime &rt, AllegrexContext &ctx, u32 data, u32 scratch) {
    const u32 header = data - 0xCu;
    if (header == &g_empty_string_sentinel) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {header, scratch});
}

} // namespace

} // namespace st_089B4E2C
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_089B4E2C;

// Sets up `object`: its virtual +0x108 fills a string that is then dropped, +0x38 takes a new weakly held object,
// and handlers and two pairs of constant ranges are registered on it.
GT_FUNCTION(0x089B4E2Cu, mProgressFace_register_members, Word, (Game &game, Ptr<Object_08808D54> object)) {
    GT_FRAME(0x40u);
    const u32 method = object->method_table->registration_method;
    String_from_text(game, frame.at(4u), text_08CA57CC, frame.at(1u));
    call_address(game, method, {object, frame.at(4u)});
    const u32 data = word(game, frame.at(4u));
    release_text_068(game.rt, game.ctx, data, frame.at(0u));

    const Ptr<Object_08808D54> found = mImageFace_the_class(game);
    if (found != 0u) gt_core_object_retain_weak(game, found);
    const Ptr<Object_08808D54> previous = word(game, object + 0x38u);
    if (previous != 0u) gt_core_object_release_weak(game, previous);
    put(game, object + 0x38u, found);
    register_callback_function_member(game, object, &g_method_symbol, 0x089B4D10u);

    copy_pair_068(game, frame.at(0x20u), method_08C8C968);
    copy_pair_068(game, frame.at(0x18u), method_08C8C960);
    register_member(game, object, text_08CA57DC, frame.at(0x20u), frame.at(0x18u));

    copy_pair_068(game, frame.at(0x10u), method_08C8C958);
    copy_pair_068(game, frame.at(8u), method_08C8C950);
    register_void_member(game, object, text_08CA57E8, frame.at(0x10u), frame.at(8u));

    return register_attribute(game, object, text_08CA57F4, 0x089B4838u, 0x089B4838u);
}

// Static registration: only for (1, 0xFFFF). Registers two classes and two constant pairs; other arguments do nothing.
GT_FUNCTION(0x089B5A3Cu, mOptionMenu_enlist_class, Word, (Game &game, u32 initialize, u32 priority)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08BFDF00_2, local_0, 0u);
    GT_LOCAL(Object_08BFDF00_2, local_8, 8u);
    if (initialize != 1u) {
        return 1u;
    }
    if (priority != 0xFFFFu) return 0xFFFFu;
    ClassRecord_enlist(game, &g_option_menu_class_record, text_08CA58BC, 0x180u, 0x089B57F8u, 0x089B8574u, 0x089B581Cu);
    func_0897D534(game, &g_option_menu_class_info, text_08CA58BC, 0x089B86A4u, 0x089B7334u);

    copy_pair_068(game, address_of(local_8), method_08C8C988);
    init_moptionmenu_global_node(game, &g_option_menu_global_node2, text_08CA58C8, &local_8);

    copy_pair_068(game, address_of(local_0), method_08C8C980);
    return init_moptionmenu_global_node(game, &g_option_menu_global_node1, text_08CA58D0, &local_0);
}

// Runs 0x089687D8(child, 0) on every child of the object at +0x124 whose flag 0x1000 is clear, then
// 0x089687D8(extra, 1) on `extra` when there is one.
GT_FUNCTION(0x089B5C4Cu, set_children_low_flags, Void, (Game &game, Ptr<Object_0896F9DC> object, Ptr<Object_08808D54> extra)) {
    {
        GT_FRAME(0x10u);
        const Ptr<Object_08808D54> owner = object->child_list;
        if (owner != 0u) {
            for (Ptr<Object_08808D54> child = owner->child_list.fC; child != 0u; child = func_08968A38(game, child)) {
                const u32 excluded = child->state_flags & 0x1000u;
                if (excluded == 0u) mWidget_set_active(game, child, 0u);
            }
        }
    }
    if (extra != 0u) mWidget_set_active(game, extra, 1u);
}

// Fetches a held object, calls 0x08A34DA8 on it with a constant name, drops it and runs 0x089B601C(self, value).
GT_FUNCTION(0x089B6244u, call_named_and_focus_item, Void, (Game &game, Ptr<Object_0896F9DC> self, Ptr<Object_08809BB0_1> value)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    get_shared_instance(game, address_of(local_0));
    const Ptr<Object_08A34DA8> object = local_0;
    if (object == 0u) gt_core_null_object_check(game);
    func_08A34DA8(game, object, text_08CA5918);
    gt_core_holder_destroy(game, &local_0);
    focus_current_item(game, self, value);
}

// Refreshes `object` in one or two directions, asks its virtual +0x19C and, if that says so, recurses over its children.
GT_FUNCTION(0x089B6344u, reset_flagged_sizes_recursive, Void, (Game &game, Ptr<Object_08808D54> object)) {
    GT_FRAME(0x20u);
    GT_LOCAL(float, local_0, 0u);
    if (mWidget_get_pack_fill_x(game, object) != 0u) {
        bits(local_0) = 0u;
        set_size_2(game, object, &local_0, 0u);
        set_second_float_pair(game, pointer_cast<Object_08965BE0>(object), 0.0f, -1.0f);
    }
    if (mWidget_get_pack_fill_y(game, object) != 0u) {
        bits(local_0) = 0u;
        set_size_2(game, object, 0u, &local_0);
        set_second_float_pair(game, pointer_cast<Object_08965BE0>(object), -1.0f, 0.0f);
    }
    if (call_virtual(game, object, 0x19Cu, {object}).v0 == 0u) return;
    for (Ptr<Object_08808D54> child = object->child_list.fC; child != 0u; child = func_08968A38(game, child)) {
        reset_flagged_sizes_recursive(game, child);
    }
}

// Key handler (self, input, event): keys 0xFF52/0xFF97 and 0xFF54/0xFF99 step by -1 / +1, keys 0xFF0D and 0xFF1B
// send virtual +0x108 to an object built for the input. Returns 2, or 0x0896ED94's answer when byte +0x158 is 0.
GT_FUNCTION(0x089B6408u, mOptionMenu_key_pressed, Word, (Game &game, Ptr<Object_0896F9DC> self, Ptr<Object_08809BB0_1> input, Ptr<Object_089B6408_2> event)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 enabled = u8_at(game, self + 0x158u);
    if (enabled == 0u) {
        return mWidget_key_pressed(game, pointer_cast<mWidget>(self), input, event);
    }
    const u32 selection = word(game, self + 0x138u);
    if (mWidget_key_pressed(game, pointer_cast<mWidget>(self), input, event) == 0u) {
        const u32 key = event->key;
        if (key == 0xFF52u || key == 0xFF97u) {
            mOptionMenu_incIndex(game, self, 0xFFFFFFFFu);
        } else if (key == 0xFF54u || key == 0xFF99u) {
            mOptionMenu_incIndex(game, self, 1u);
        }
    }
    const u32 current = word(game, self + 0x138u);
    if (selection != current) call_named_and_focus_item(game, self, input);

    const Ptr<Object_08968668> target = mRenderContext_getRootWindow(game, input);
    if (target != 0u) {
        const u32 key = event->key;
        if (key == 0xFF0Du || key == 0xFF1Bu) {
            const u32 build = key == 0xFF0Du ? 0x08A11BF0u : 0x08A0BE48u;
            const u32 value = get_focused_widget(game, target);
            call_pointer(game, build, {address_of(local_0), input, value});
            const u32 object = local_0;
            if (object == 0u) gt_core_null_object_check(game);
            call_virtual(game, object, 0x108u, {object});
            gt_core_holder_destroy(game, &local_0);
        }
    }
    return 2u;
}

// Calls virtual +8 of `item` with a small request block on the stack; the byte it writes goes to self+0x15A.
GT_FUNCTION(0x089B7230u, query_item_byte_flag, Word, (Game &game, Ptr<Object_089B7230> self, Ptr<Object_089B7230_1> item)) {
    GT_FRAME(0x30u);
    const Ptr<Object_089B7230_table> table = item->table;
    put(game, frame.at(8u), &g_empty_string_table);
    put(game, frame.at(0xCu), 0xFFFFFFFFu);
    put(game, frame.at(0x10u), frame.at(1u));
    put(game, frame.at(4u), methods_08CCD9C0);
    call_pointer(game, table->f8, {item, frame.at(4u), table});
    const u32 data = word(game, frame.at(8u));
    put(game, frame.at(4u), methods_08CCD990);
    release_text_068(game.rt, game.ctx, data, frame.at(0u));
    const u32 answer = u8_at(game, frame.at(1u));
    self->f15A = answer;
    return answer;
}

// Lays out the children of the object at self+0x124 one after another (skipping flag 0x1000), spaced by that
// object's integer +0x128. f0 gets the total extent.
GT_FUNCTION(0x089B7378u, lay_out_children_in_sequence, Float, (Game &game, Ptr<Object_0896F9DC> self)) {
    GT_FRAME(0x50u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(float, position, 0x10u);
    get_rectangle(game, self->child_list, 0u, 0u, frame.at(8u), frame.at(0xCu));
    get_rectangle_by_mode(game, pointer_cast<Object_08965BE0>(self), 0u, 0u, &position, 0u);
    const Ptr<Object_08808D54> owner = self->child_list;
    const float start = position;
    float total = static_cast<float>(s32_at(game, frame.at(8u)));
    s32 placed = 0;
    for (Ptr<Object_08808D54> child = owner->child_list.fC; child != 0u; child = func_08968A38(game, child)) {
        const u32 excluded = child->state_flags & 0x1000u;
        if (excluded != 0u) continue;
        mWidget_set_packing(game, child, 1u);
        mWidget_set_pack_fill_x(game, child, 1u);
        position = start;
        set_bounds_2(game, child, 0u, 0u, &position, 0u);
        position = start;
        set_size_2(game, child, &position, 0u);

        if ((self->style_flags & 0x800000u) != 0u) {
            const u32 flags = child->state_flags;
            if ((flags & 0x800000u) == 0u) {
                child->state_flags = flags | 0x800000u;
                String_from_text(game, pointer_cast<Object_08B85EB8>(&local_4), table_layout_children_default_text, frame.at(1u));
                mWidget_set_tooltip_key(game, child, &local_4);
                const u32 data = local_4;
                release_text_068(game.rt, game.ctx, data, frame.at(0u));
            }
        }

        if (placed > 0) total += static_cast<float>(self->child_list->f128);
        position = total;
        set_bounds_2(game, child, 0u, &position, 0u, 0u);
        get_rectangle_by_mode(game, pointer_cast<Object_08965BE0>(child), 0u, 0u, 0u, &position);
        total += position;
        ++placed;
    }
    return static_cast<float>(s32_at(game, frame.at(0xCu))) + total;
}

} // namespace gt::game
