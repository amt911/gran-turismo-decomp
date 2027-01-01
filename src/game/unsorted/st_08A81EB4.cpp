// Structured rewrites of functions from 08A81EB4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C8F.hpp"
#include "gt/globals/08CB1.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08C2.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/08A8.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Clears the list at self + 0x14 (0x08C28648 first, then its pointers become the empty body at self + 0x18), fills a
// frame holder with 0x08A76AA0, resets the receiver at self + 0x30 with it unless it is the frame holder, and drops it.
GT_FUNCTION(0x08A81EB4u, clear_entries_3, Word, (Game &game, Ptr<Object_08A80F84> self)) {
    const Ptr<Object_08C28648> list = address_of(self->root);
    const Ptr<u32> receiver = self + 0x30u;
    const Ptr<Object_08C28648_1> empty = address_of(self->root.header);
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    destroy_map_tree_nodes(game, list, list->header.f4);
    list->header.next = empty;
    list->header.holder = 0u;
    list->header.left = empty;
    list->header.f4 = 0u;
    Holder_make_empty(game, address_of(local_0));
    if (receiver != address_of(local_0)) gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(receiver), local_0);
    return gt_core_holder_destroy(game, &local_0);
}

// 0x08A818A0 fills the 4-byte slot at frame+4 from self (a1 = self, a2 = the original a1); when the slot is non-zero,
// 0x08C2973C runs on self + 0x14 and, when self + 0x28 is clear, a fresh holder (0x08A76AA0) replaces self + 0x30. The slot
// is released at the end.
GT_FUNCTION(0x08A81F80u, erase_entry_by_key, Void, (Game &game, Ptr<Object_08A80F84> self, u32 original)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, scratch, 0u);
    GT_LOCAL(Object_08C287AC_1, slot, 4u);
    assign_converted_value(game, address_of(slot), self, original);
    if (slot.holder != 0u) {
        erase_map_range_by_key(game, address_of(self->root), &slot);
        if (self->root.header.holder == 0u) {
            Holder_make_empty(game, address_of(scratch));
            const Ptr<u32> tail = self + 0x30u;
            if (tail != address_of(scratch)) gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(tail), scratch);
            gt_core_holder_destroy(game, &scratch);
        }
    }
    gt_core_holder_destroy(game, &slot.holder);
}

// Bumps the 64-bit counter at self + 0x18 / +0x1C, passes (carry, old low, old high) to 0x08A83160 over the frame
// temporary, then resets the holder `target` and drops the temporary.
GT_FUNCTION(0x08A83DD4u, post_increment_long, Word, (Game &game, Ptr<Object_08A83DD4> self, u32 target)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 lo = self->low_word;
    const u32 hi = self->high_word;
    const u32 new_lo = lo + 1u;
    const u32 carry = new_lo < lo ? 1u : 0u;
    const u32 new_hi = carry + hi;
    self->low_word = new_lo;
    self->high_word = new_hi;
    new_long_holder_from_words(game, &local_0, carry, lo, hi);
    if (target != address_of(local_0)) gt_core_holder_reset(game, target, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

// ANDs the 64-bit value of *ptr's vtable +0x50 with this[0x1C]:this[0x18], passes the two words to 0x08A83160 over the
// frame temporary, then resets the holder `out` and drops the temporary.
GT_FUNCTION(0x08A83E98u, bitwise_and_long, Word, (Game &game, Ptr<Object_08A83E98> self, u32 out, u32, Ptr<Object_08A83E98_3> ptr)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 object = ptr->f0;
    const u32 low_mask = self->low_mask;
    const u32 high_mask = self->high_mask;
    if (object == 0u) gt_core_null_object_check(game);
    const GuestResult both = call_virtual(game, object, 0x50u, {object});
    const u32 result_lo = both.v0;
    const u32 result_hi = both.v1;
    new_long_holder_from_words(game, &local_0, out, low_mask & result_lo, high_mask & result_hi);
    if (out != address_of(local_0)) gt_core_holder_reset(game, out, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

// Shifts the 64-bit pair at self + 0x18 / +0x1C left by the count *ptr's vtable +0x4C returns; a count with bit 5 set
// keeps the low word in the high one (flag = 0x20). The flag and the two words go to 0x08A83160 over the frame temporary,
// which is then reset into `out` and dropped.
GT_FUNCTION(0x08A84048u, shift_left_long_2, Word, (Game &game, Ptr<Object_08A84048> self, u32 out, u32, Ptr<Object_08A84048_3> ptr)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    const Ptr<Object_08A84048_target> target = ptr->target_object;
    const u32 lo_in = self->low_word;
    const u32 hi_in = self->high_word;
    if (target == 0u) gt_core_null_object_check(game);
    const Ptr<Object_08A84048_vtable> vtable = target->method_table;
    const u32 count = call_pointer(game, vtable->count_method, {target}).v0;
    const u32 flag = count & 0x20u;
    const u32 shift = count & 31u;
    const u32 low_shifted = lo_in << shift;
    const u32 high_shifted = (hi_in << shift) | ((lo_in >> 1) >> (~count & 31u));
    new_long_holder_from_words(game, &local_0, flag, flag != 0u ? 0u : low_shifted, flag != 0u ? low_shifted : high_shifted);
    if (out != address_of(local_0)) gt_core_holder_reset(game, out, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

// Renders the text of the object (0x08B85EB8, then the vtable +0x108 method), releases the text unless it is the empty
// header, stores a new handle from 0x08A5CF74 at object + 0x38 (releasing the old one), and passes two constant
// 16-byte pairs to 0x08C2A004 on the object.
GT_FUNCTION(0x08A84B28u, hLocalVariable_register_members, Word, (Game &game, Ptr<Object_08A84B28> object)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32[2], local_8, 8u);
    GT_LOCAL(u32[2], local_10, 0x10u);
    GT_LOCAL(u32[2], local_18, 0x18u);
    const u32 text = frame.at(0x4u);
    const u32 method = object->method_table->f108;
    String_from_text(game, text, text_08CB176C, frame.at(0x1u));
    call_address(game, method, {object, text});
    const u32 data = word(game, text);
    const u32 header = data - 0xCu;
    if (header != &g_empty_string_sentinel) {
        const u32 count = exchange_and_add(game, data - 4u, 0xFFFFFFFFu);
        if (static_cast<s32>(count) <= 0) String_free_block(game, header);
    }
    const u32 handle = hVariable_the_class(game);
    if (handle != 0u) gt_core_object_retain_weak(game, handle);
    const u32 old = object->f38;
    if (old != 0u) gt_core_object_release_weak(game, old);
    object->f38 = handle;
    const u32 pair_a_lo = method_08C8F364[0u];
    const u32 pair_a_hi = g_08C8F368;
    const u32 pair_b_lo = g_08C8F360;
    const u32 pair_b_hi = method_08C8F35C[0u];
    put(game, frame.at(0x20u), pair_a_lo);
    put(game, frame.at(0x24u), pair_a_hi);
    local_18[0] = pair_b_hi;
    local_18[1] = pair_b_lo;
    register_pair_member(game, object, text_08CB177C, frame.at(0x20u), address_of(local_18[0]));
    const u32 pair_c_lo = method_08C8F354[0u];
    const u32 pair_c_hi = g_08C8F358;
    const u32 pair_d_lo = g_08C8F350;
    const u32 pair_d_hi = method_08C8F34C[0u];
    local_10[0] = pair_c_lo;
    local_10[1] = pair_c_hi;
    local_8[0] = pair_d_hi;
    local_8[1] = pair_d_lo;
    return register_pair_member(game, object, text_08CB1784, address_of(local_10[0]), address_of(local_8[0]));
}

// Renders the text of the object, releases it unless it is the empty header, stores a new handle from 0x08A76A94 at
// object + 0x38 (releasing the old one), then registers 0x08A85320 under 0x08CB17FC through 0x08B8D51C.
GT_FUNCTION(0x08A84DF0u, hIterator_register_members, Word, (Game &game, Ptr<Object_08808D54> object)) {
    GT_FRAME(0x20u);
    const u32 text = frame.at(4u);
    const u32 method = object->method_table->registration_method;
    String_from_text(game, text, text_08CB17F0, frame.at(1u));
    call_address(game, method, {object, text});
    const u32 record = word(game, text);
    const u32 owner = record - 0xCu;
    if (owner != &g_empty_string_sentinel) {
        const u32 count = exchange_and_add(game, record - 4u, 0xFFFFFFFFu);
        if (static_cast<s32>(count) <= 0) String_free_block(game, owner);
    }
    const Ptr<Object_08808D54> pointer = hObject_the_class(game);
    if (pointer != 0u) gt_core_object_retain_weak(game, pointer);
    const Ptr<Object_08808D54> old = word(game, object + 0x38u);
    if (old != 0u) gt_core_object_release_weak(game, old);
    put(game, object + 0x38u, pointer);
    return register_attribute_with_one_handler(game, object, text_08CB17FC, 0x08A85320u, 0u);
}

// Builds a display string in the frame buffer from the +0x14 member of `source` (asserting it is non-null), hands it
// to 0x08B88F44 with `object`, releases the string and returns `object`.
GT_FUNCTION(0x08A86E70u, hFunctionObject_to_string, Word, (Game &game, Ptr<hFunctionObject> object, Ptr<Object_08A86E70_1> source)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, text, 4u);
    func_08AAB5DC(game, &text);
    const u32 beginning = append_c_string_3(game, address_of(text), text_08CB18F8);
    const u32 member = source->member;
    if (member == 0u) gt_core_null_object_check(game);
    const u32 rendered = func_08A5D454(game, member);
    const u32 with_member = append_c_string_3(game, beginning, rendered);
    append_c_string_3(game, with_member, table_function_object_member_text);
    const Ptr<u32> finished = func_08AAB540(game, &text);
    String_copy(game, pointer_cast<Object_08B88F44>(object), finished);
    const u32 data = text;
    const u32 header = data - 0xCu;
    if (header != &g_empty_string_sentinel) {
        const u32 count = exchange_and_add(game, data - 0x4u, 0xFFFFFFFFu);
        if (static_cast<s32>(count) <= 0) String_free_block(game, header);
    }
    return object;
}

} // namespace gt::game
