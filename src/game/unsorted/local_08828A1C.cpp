// Functions that share the helpers of this file.
#include "gt/types/0882.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/088D.hpp"
#include "gt/types/08BB.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0882.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/088E.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// Takes the object held by `source` and, unless guard is positive, stores in `target` a new bool object telling whether its
// handle (+0x14) has a spectator.
GT_FUNCTION(0x08828A1Cu, MRaceOperator_exist_spectator, Word, (Game &game, u32 target, u32 source, u32 guard)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, temporary, 4u);
    mRaceOperator_holder_from(game, &temporary, source);
    const Ptr<Object_08828A1C_value> value = temporary;
    if (value == 0u) gt_core_null_object_check(game);
    const Ptr<Object_0885D248> handle = value->handle;
    const u32 destroyed = gt_core_holder_destroy(game, &temporary);
    if (static_cast<s32>(guard) > 0) return destroyed;
    const u32 exists = RaceOperator_exist_spectator(game, handle);
    GT_LOCAL(u32, made, 0u);
    adhoc_new_bool_object(game, address_of(made), exists);
    if (target != address_of(made)) gt_core_holder_reset(game, target, made);
    return gt_core_holder_destroy(game, &made);
}

// Runs a request: while 0x088DC8C0 knows its id in the object, calls the handler at request+0x24 outside the lock and clears the
// request. If the id is then gone, records the answer of 0x088D9C24 in the holder, else finishes through 0x088E7F1C / 0x088E8688.
GT_FUNCTION(0x088DCFD0u, run_pending_car_request, Word, (Game &game, Ptr<Object_088DCFD0> request)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08865F04_2> object = request->f28;
    const u32 id = request->f20;
    const Ptr<Object_088E7E94> holder = request->holder;
    const Ptr<Object_08ACD7F4_1> lock = address_of(object->lock);
    gt_libc_page_heap_heap_lock(game, lock);
    if (check_entry_id_active(game, object, id) != 0u) {
        gt_libc_page_heap_heap_unlock(game, lock);
        call_pointer(game, request->f24, {id, request});
        gt_libc_page_heap_heap_lock(game, lock);
        request->f20 = 0xFFFFFFFFu;
        request->f30 = 0xFFFFFFFFu;
        request->f34 = 0xFFFFFFFFu;
        request->f2C = 0u;
        // Called by address: the a1 that the lookup leaves is passed on to 0x088D9C24.
        const GuestResult lookup = call_address(game, 0x088DC8C0u, {object, id});
        if (lookup.v0 != 0u) {
            gt_libc_page_heap_heap_unlock(game, lock);
            enter_state_three(game, holder);
            frame.close();
            return mark_linked_entry_flag(game, holder);
        }
        holder->f2C8 = 3u;
        const u64 answer = func_088D9C24(game, object, lookup.a1, object->timestamp_low, object->timestamp_high);
        holder->timestamp_low = static_cast<u32>(answer);
        holder->timestamp_high = static_cast<u32>(answer >> 32);
        holder->pending_flag = 0u;
    }
    frame.close();
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, lock));
}

// For each word of the array [begin, end), runs the pointer to member function {pair[0], pair[1]} on element + (adjust >> 1); bit 0 of the
// adjust makes it virtual (pair[0] is then an offset into the vtable). Returns the two words of the pointer to member.
GT_FUNCTION(0x08BB0C98u, call_method_on_each_2, DoubleWord, (Game &game, Ptr<u32> begin, Ptr<Object_08BB0C98_1> end, Ptr<Object_08BB0C98_2> member)) {
    GT_FRAME(0x40u);
    const u32 function_word = member->function;
    const u32 adjust = member->adjust;
    if (begin != end) {
        Ptr<u32> cursor = begin;
        do {
            const u32 element = *cursor;
            ++cursor;
            const Ptr<Object_08BB0C98_receiver> receiver = element + static_cast<u32>(static_cast<s32>(adjust) >> 1);
            const u32 function = (adjust & 1u) != 0u ? word(game, receiver->method_table + function_word) : function_word;
            high_word_before(game, element);
            call_pointer(game, function, {receiver});
        } while (end != cursor);
    }
    return pair(function_word, adjust);
}

} // namespace gt::game
