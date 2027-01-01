// Functions that share the helpers of this file.
#include "gt/globals/08C90.hpp"
#include "gt/globals/08D40.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/08A8.hpp"
#include "gt/types/08AD.hpp"
#include "gt/types/08BB.hpp"
#include "gt/functions/088C.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Releases the member at +4 of `object` through the first method of its table, handing it the word at +0, then clears both.
// Without a member, v0 is what `left` (the result of the call made before) holds.
u32 release_member(Game &game, u32 object, u32 left) {
    const u32 member = word(game, object + 4u);
    if (member == 0u) return left;
    const u32 result = call_virtual(game, member, 0u, {member, word(game, object)}).v0;
    put(game, object, 0u);
    put(game, object + 4u, 0u);
    return result;
}

// Takes `node` out of its doubly linked list and inserts it at the front of the list anchored at `anchor`.
void move_to_front(Game &game, u32 node, u32 anchor) {
    const u32 next = word(game, node);
    put(game, node + 0xCu, 0u);
    if (next != node) {
        put(game, next + 4u, word(game, node + 4u));
        const u32 previous = word(game, node + 4u);
        put(game, node + 4u, node);
        put(game, previous, next);
        put(game, node, node);
    }
    const u32 front = word(game, anchor);
    put(game, node + 4u, anchor);
    put(game, front + 4u, node);
    const u32 link = word(game, node + 4u);
    put(game, node, front);
    put(game, link, node);
}

} // namespace

// Empties the global list at 0x08D75F5C from the back, resets its fields and frees its storage.
GT_FUNCTION(0x088C4868u, destroy_global_list, Void, (Game &game)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08BB1324> head = pointer_cast<Object_08BB1324>(&g_pool_state);
    u32 cursor = head->begin;
    while (cursor != head->end) {
        hang(game);
        cursor -= 4u;
    }
    erase_range_2(game, head, head->end, head->begin);
    const Ptr<u8> first = head->end;
    const Ptr<u8> last = head->begin;
    head->sentinel = &g_pool_list_sentinel;
    head->f10 = 0u;
    head->f1C = 0u;
    head->f20 = 0u;
    head->f24 = 0u;
    head->f14 = 0u;
    func_08BB1304(game, first, last);
    const Ptr<u8> storage = head->end;
    if (storage != 0u) gt_libc_free(game, storage);
}

// Reads two values from the object in `source_slot` (virtual +0x58, converted by 0x08B71EC8; the first one is from self's words
// at +0x18), combines them as floats and assigns the resulting string to `destination`.
GT_FUNCTION(0x08A8B4E4u, compute_double_remainder, Word, (Game &game, Ptr<Object_08A8B4E4> self, u32 destination, u32, Ptr<Object_08A8B4E4_3> source_slot)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_0, 0u);

    Ptr<Object_08A8B4E4_source> source = source_slot->source;
    if (source == 0u) gt_core_null_object_check(game);
    Ptr<Object_08A8B4E4_table> table = source->method_table;
    u32 method = table->method;
    low_word_before(game, table);
    call_address(game, method, {source, method});
    const float first = double_to_float(game, self->f18, self->high);

    source = source_slot->source;
    if (source == 0u) gt_core_null_object_check(game);
    table = source->method_table;
    method = table->method;
    low_word_before(game, table);
    const GuestResult raw = call_address(game, method, {source, method});
    const float second = double_to_float(game, raw.v0, raw.v1);

    const float combined = compute_float_remainder_checked(game, first, second);
    const u64 value = float_to_double(game, combined);
    construct_double_holder_in_place(game, &local_0, 0u, static_cast<u32>(value), static_cast<u32>(value >> 32));
    if (destination != address_of(local_0)) gt_core_holder_reset(game, destination, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

// Calls 0x08ACB4F8 on the object, then releases the member at +4.
GT_FUNCTION(0x08ACB5BCu, destroy_08a1cb1c_object, Word, (Game &game, Ptr<Object_08A1CB1C> object)) {
    GT_FRAME(0x10u);
    const u32 left = func_08ACB4F8(game, object);
    return release_member(game, object, left);
}

// Calls 0x08ACC0EC on the object, then releases the member at +4.
GT_FUNCTION(0x08ACC13Cu, destroy_08acc0ec_object, Word, (Game &game, Ptr<Object_08ACC0EC> object)) {
    GT_FRAME(0x10u);
    const u32 left = func_08ACC0EC(game, object);
    return release_member(game, object, left);
}

// Calls 0x08ACC6B4 on the object, then releases the member at +4.
GT_FUNCTION(0x08ACC9D0u, finish_and_release_member, Word, (Game &game, Ptr<Object_08ACC6B4> object)) {
    GT_FRAME(0x10u);
    const u32 left = func_08ACC6B4(game, object);
    return release_member(game, object, left);
}

// Creates an entry for `id` with 0x08ADB278: marks it (+0x10 = 1), starts it, moves it to the front of the list at 0x08D40644,
// then runs 0x08ADD674 on it and, if its +0x70 is set, 0x08AE2088(1).
GT_FUNCTION(0x08ADBA04u, release_record_by_id, Void, (Game &game, u32 id)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08ADD674> node = get_live_record(game, id, text_08C90DEC);
    if (node == 0u) return;
    node->released = 1u;
    stop_matching_entries_immediately(game, id, 0u);
    update_while_record_busy(game, id, 1u);
    call_enter_hook(game);
    const Ptr<Object_08ADD674> next = node->next;
    move_to_front(game, node, &g_release_record_list);
    const u32 child = node->child;
    release_pending_counts(game, node, next, &g_pending_counts, &g_release_record_list);
    call_leave_hook(game);
    if (child != 0u) update_all_chain_entries(game, 1u);
}

} // namespace gt::game
