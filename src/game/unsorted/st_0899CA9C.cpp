// Structured rewrites of functions from 0899CA9C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CA4.hpp"
#include "gt/globals/08CBA.hpp"
#include "gt/globals/08CBC.hpp"
#include "gt/globals/08CCB.hpp"
#include "gt/globals/08CCE.hpp"
#include "gt/globals/08CF3.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/0897.hpp"
#include "gt/types/0899.hpp"
#include "gt/types/089A.hpp"
#include "gt/types/08BE.hpp"
#include "gt/types/08BF.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/0899.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0899CA9C {

using namespace gt::game::structured;

namespace {

// Releases a reference-counted string whose characters start at `text` (the header is 0xC bytes before them; the empty
// string is left alone). `sink` is the stack byte that the deallocation takes.
static void release_string_567(Runtime &rt, AllegrexContext &ctx, u32 text, u32 sink) {
    const u32 header = text - 0xCu;
    if (header == &g_empty_string_sentinel) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) > 0) return;
    call(rt, ctx, 0x08B8542Cu, {header, sink});
}

} // namespace

} // namespace st_0899CA9C
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_0899CA9C;

// Destructor of `self`: resets its vtable, destroys the holders at +0x28 and +0x24, releases the object at +0x20 and
// ends in 0x089BA380.
GT_FUNCTION(0x0899CA9Cu, mScriptEvent_destroy_2, Word, (Game &game, Ptr<mScriptEvent> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_of_mScriptEvent;
        gt_core_holder_destroy(game, self + 0x28u);
        gt_core_holder_destroy(game, address_of(self->holder));
        const Ptr<Object_08B88858_result> held = self->f20;
        if (held != 0u) gt_core_object_release_weak(game, held);
    }
    return func_089BA380(game, pointer_cast<mNodeEvent>(self));
}

// Tells whether `code` (a1) belongs to a small set of character codes; which set depends on the answer of 0x0899D3CC.
GT_FUNCTION(0x0899D48Cu, is_right_or_down_key, Word, (Game &game, Ptr<mScaleBar> self, u32 code)) {
    GT_FRAME(0x10u);
    const u32 mode = mScaleBar_get_horizontal(game, self);
    bool listed;
    if (mode != 0u) {
        if (code == 0xFEE7u) listed = true;
        else if (signed_of(code) > 0xFEE7) listed = code == 0xFF53u || code == 0xFF98u;
        else listed = code == 0xFEE5u;
    } else {
        if (code == 0xFF54u) listed = true;
        else if (signed_of(code) > 0xFF54) listed = code == 0xFF99u;
        else listed = code - 0xFEE6u < 2u;
    }
    return listed ? 1u : 0u;
}

// Initialises the object `self` on top of its base (0x089A2528): vtables, flags, default floats, four members at +0x160
// and the call of 0x0896A9C4 with the values 256 and 24.
GT_FUNCTION(0x0899D908u, mScaleBar_construct, Void, (Game &game, Ptr<mScaleBar> self)) {
    GT_FRAME(0x20u);
    GT_LOCAL(float, local_0, 0u);
    GT_LOCAL(float, local_4, 4u);
    construct_box_base(game, pointer_cast<mBox>(self));

    const u32 flags = with_bit_field(self->flags | 3u, 0u, 2u, 5u);
    self->method_table = methods_of_mScaleBar;
    self->secondary_method_table = methods_08CCB850;
    self->flags = flags;
    self->high_value = 100.0f;
    self->base_step = 1.0f;
    self->position = 0.0f;
    self->f124 = 0.0f;
    self->f128 = 100.0f;
    self->low_value = 0.0f;
    self->step_scale = 0.0f;
    self->motion.f0 = std::bit_cast<u32>(0.0f);
    self->motion.z_position = 0.0f;
    self->motion.f4 = std::bit_cast<u32>(0.0f);
    self->f150 = 0.0f;
    self->f14C = 0.0f;
    self->main_bar = 0u;
    self->track_bar = 0u;
    self->last_bar = 0u;

    Holder_make_empty(game, self + 0x160u);
    Holder_make_empty(game, self + 0x164u);
    Holder_make_empty(game, self + 0x168u);
    Holder_make_empty(game, self + 0x16Cu);

    local_4 = 256.0f;
    local_0 = 24.0f;
    set_bounds_2(game, pointer_cast<Object_08808D54>(self), 0u, 0u, &local_4, &local_0);

    const u32 state = self->style_flags | 0x20000u;
    const u32 options = self->options & ~1u;
    self->options = options;
    self->style_flags = state;
}

// Returns the float at +0x24 of a 40-byte entry of the table at self+0xA8. The entry is the one numbered self+0xA4,
// counted from the end (the count comes from the virtual at +0x1C8) when the byte at self+0x8C is set.
GT_FUNCTION(0x089A0B28u, get_current_second_value, Float, (Game &game, Ptr<mScalarInterpolator> self)) {
    GT_FRAME(0x10u);
    u32 index;
    if (self->f8C != 0u) {
        const u32 count = call_virtual(game, self, 0x1C8u, {self}).v0;
        index = count - self->index_offset - 1u;
    } else {
        index = self->index_offset;
    }
    const Ptr<Object_08BE58C0_result> table = pointer_cast<Object_08BE58C0_result>(self->records.begin);
    return table[index].f24;
}

// Returns the float at +0x20 of a 40-byte entry of the table at self+0xA8. The entry is the one numbered self+0xA4,
// counted from the end (the count comes from the virtual at +0x1C8) when the byte at self+0x8C is set.
GT_FUNCTION(0x089A0DB4u, get_current_first_value, Float, (Game &game, Ptr<mScalarInterpolator> self)) {
    GT_FRAME(0x10u);
    u32 index;
    if (self->f8C != 0u) {
        const u32 count = call_virtual(game, self, 0x1C8u, {self}).v0;
        index = count - self->index_offset - 1u;
    } else {
        index = self->index_offset;
    }
    const Ptr<Object_08BE58C0_result> table = pointer_cast<Object_08BE58C0_result>(self->records.begin);
    return table[index].f20;
}

// For an `index` below the count of `self` (virtual +0x1C8), passes that 40-byte entry of the list at self+0xA8 to
// 0x08BF5450. Otherwise builds a new entry on the stack and appends it to the list (0x08BF5120 when it is full).
GT_FUNCTION(0x089A2074u, mScalarInterpolator_insert_element_after_index, Word, (Game &game, Ptr<mScalarInterpolator> self, u32 index)) {
    GT_FRAME(0x40u);
    const Ptr<Object_08BE5A78> list = address_of(self->records);
    if (signed_of(index) >= 0 && signed_of(index) < signed_of(call_virtual(game, self, 0x1C8u, {self}).v0)) {
        const u32 entry = list->begin + index * 40u;
        return append_vector_element_in_place(game, list, entry + 0x28u, entry);
    }
    Class_08CCF440_construct_2(game, frame.at(0u));
    const Ptr<Object_089A0774> cursor = pointer_cast<Object_089A0774>(list->end);
    const Ptr<Object_089A0774> end = pointer_cast<Object_089A0774>(list->capacity);
    put(game, frame.at(0u), methods_08CCE6E0);
    put(game, frame.at(0x20u), 0u);
    put(game, frame.at(0x24u), 0u);
    if (cursor == end) {
        insert_vector_element_with_reallocation(game, list, cursor, frame.at(0u));
    } else {
        Ptr<Object_089A0774> last = cursor;
        if (cursor != 0u) {
            for (u32 offset = 0u; offset < 0x28u; offset += 4u) put(game, cursor + offset, word(game, frame.at(offset)));
            last = pointer_cast<Object_089A0774>(list->end);
        }
        list->end = last + 0x28u;
    }
    put(game, frame.at(0u), methods_08CCE6E0);
    return func_089D6684(game, frame.at(0u));
}

// Empties the list at self+0x13C, hands a two-word object {0x08CCE7C0, self} to the virtual at +0x134 and, when
// 0x089A3130 answers zero, calls 0x089A3868(self, 1, 0, 0).
GT_FUNCTION(0x089A4070u, build_default_focus_list, Void, (Game &game, Ptr<Object_08968668> self)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08BF5ADC> list = address_of(self->focus_list);
    free_list_nodes(game, list);
    list->f4 = list;
    put(game, frame.at(0u), methods_08CCE7C0);
    self->focus_list.next = list;
    put(game, frame.at(4u), self);
    call_virtual(game, self, 0x134u, {self, frame.at(0u)});
    if (get_focused_widget(game, self) == 0u) move_focus_in_direction(game, self, 1u, 0.0f, 0.0f);
}

// Looks `key` (a2) up in the container at self+0x16C. Returns 0 when it is not there; else 1, after storing the found
// node's value in the holder `out` (a1) unless that holder is the node's own.
GT_FUNCTION(0x089A4284u, lookup_value_in_container, Word, (Game &game, Ptr<Object_089A41A8> self, Ptr<u32> out, Ptr<u32> key)) {
    GT_FRAME(0x10u);
    const Ptr<Object_089A4284_node> node = find_holder_map_entry(game, self + 0x16Cu, key);
    const bool found = self + 0x170u != node;
    if (found && out != node + 0x14u) gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), node->f14);
    return found ? 1u : 0u;
}

// When the flags at self+0x138 allow it (skip byte zero, both option bytes non-zero, 0x089A4250 zero), makes a holder for `self`,
// offers `target` to its virtual +0x18 and, if accepted, runs 0x089A54A0. Early exits on the flags and bytes return 1.
GT_FUNCTION(0x089A5614u, load_and_cache_by_key, Word, (Game &game, Ptr<Object_089A4250> self, Ptr<u32> target, u32 skip_word, u32 first_word, u32 second_word)) {
    const u32 skip = skip_word & 0xFFu;
    const u32 first_option = first_word & 0xFFu;
    const u32 second_option = second_word & 0xFFu;
    GT_FRAME(0x20u);
    if ((self->flags & 5u) != 1u) return 1u;
    if (skip != 0u || first_option == 0u || second_option == 0u) return 1u;
    const u32 found = has_key_2(game, self, target);
    if (found != 0u) return found;

    GT_LOCAL(Object_089A54A0_2, holder, 0u);
    Class_08CD03E0_new_object_for(game, address_of(holder), self);
    const u32 object = holder.key;
    if (object == 0u) gt_core_null_object_check(game);
    if (call_virtual(game, object, 0x18u, {object, target}).v0 != 0u) assign_value_by_key(game, self, target, &holder);
    return gt_core_holder_destroy(game, &holder.key);
}

// Destructor of `self`: resets both vtables, frees the containers and members from +0x16C down to +0x13C, releases the
// three strings at +0x130, +0x12C and +0x128 and ends with the base destructor 0x089A29E4.
GT_FUNCTION(0x089A5AB0u, mRootWindow_destroy, Word, (Game &game, Ptr<Object_08968668> self)) {
    GT_FRAME(0x20u);
    self->method_table = pointer_cast<Object_089BC2CC_table>(methods_of_mRootWindow);
    self->secondary_method_table = methods_08CBAF78;
    destroy_holder_tree(game, address_of(self->tree), self->tree.root);
    destroy_weak_ref_tree(game, self + 0x154u, word(game, self + 0x15Cu));
    gt_core_holder_destroy(game, address_of(self->held_handle));
    const Ptr<Object_08808D54> held = self->focused_widget;
    if (held != 0u) gt_core_object_release_weak(game, held);
    free_list_nodes(game, address_of(self->focus_list));
      // upper half of the empty string's address
    release_string_567(game.rt, game.ctx, self->f130, frame.at(2u));
    release_string_567(game.rt, game.ctx, self->playback_name, frame.at(1u));
    release_string_567(game.rt, game.ctx, self->string_handle, frame.at(0u));
    return mSBox_destroy_2(game, pointer_cast<mSBox>(self));
}

// Constructor of `self` on top of 0x089A2528: vtables, name string, flags, two empty strings, the member at +0x150 and
// the two empty containers at +0x154 and +0x16C. Returns the flags word at +0x60 with bit 3 set.
GT_FUNCTION(0x089A5DD0u, mRootWindow_construct_2, Word, (Game &game, Ptr<Object_08968668> self)) {
    GT_FRAME(0x20u);
    construct_box_base(game, pointer_cast<mBox>(self));
    self->method_table = pointer_cast<Object_089BC2CC_table>(methods_of_mRootWindow);
    self->secondary_method_table = methods_08CBAF78;
    self->mode = 0u;
    self->focus_flags = 0u;
    String_from_text(game, self + 0x128u, text_08CA4F10, frame.at(0u));

    u32 mode = with_bit_field(word(game, self + 0x138u), 0u, 0u, 4u) | 0x10u;
    mode = with_bit_field(mode, 0u, 5u, 2u);
    put(game, self + 0x138u, mode);
    self->f130 = &g_empty_string_table;
    self->playback_name = &g_empty_string_table;
    put(game, self + 0x134u, 0u);
    const u32 flag = g_global_flag;
    const Ptr<Object_08BF5ADC> ring = address_of(self->focus_list);
    self->focus_list.next = ring;
    mode = with_bit_field(with_bit_field(mode, flag, 7u, 1u) | 0x100u, 0u, 9u, 1u);
    put(game, self + 0x138u, mode);
    ring->f4 = ring;
    self->focused_widget = 0u;
    self->tooltip_face = 0u;
    self->f14C = 0u;
    func_089F09DC(game, address_of(self->held_handle), &g_empty_holder);

    const Ptr<Object_08BF738C> tree = self + 0x154u;
    const Ptr<Object_08BF7980> other_tree = address_of(self->tree);
    const u32 tree_header = self + 0x158u;
    const u32 other_header = self + 0x170u;
    tree->f14 = 0u;
    tree->f10 = tree_header;
    tree->f4 = 0u;
    tree->root = 0u;
    tree->header = tree_header;
    other_tree->f10 = other_header;
    other_tree->f4 = 0u;
    other_tree->f14 = 0u;
    other_tree->root = 0u;
    other_tree->header = other_header;
    self->state_flags |= 1u;
    mWidget_set_packing(game, pointer_cast<Object_08808D54>(self), 0u);

    const u32 result = self->flags | 8u;
    self->flags = result;
    return result;
}

} // namespace gt::game
