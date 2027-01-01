// Structured rewrites of functions from 088E48E8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CC3.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/0887.hpp"
#include "gt/types/0889.hpp"
#include "gt/types/088D.hpp"
#include "gt/types/088E.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/088E.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088E48E8 {

using namespace gt::game::structured;

namespace {

// True when word +0x548 of the state is not -1 and word +0x54C holds the same value.
static bool field_548_confirmed_325(Game &game, u32 state) {
    const u32 value = word(game, state + 0x548u);
    return value != 0xFFFFFFFFu && value == word(game, state + 0x54Cu);
}

} // namespace

} // namespace st_088E48E8
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_088E48E8;

// Returns the 64-bit value at +0x208 of the state *object, or 0 while its word +0x200 is zero. self = object.
GT_FUNCTION(0x088E48E8u, get_ready_wide_value, DoubleWord, (Game &game, Ptr<Object_088DE24C_2> self)) {
    const Ptr<Object_088EB410> state = self->f0;
    u32 low = 0u;
    u32 high = 0u;
    if (state->ready_flag != 0u) {
        low = state->wide_low;
        high = state->wide_high;
    }
    return pair(low, high);
}

// Calls 0x08B0979C and hands what it returns, with the second argument, to 0x08B0A3A4. a1 = value. Returns 1.
GT_FUNCTION(0x088E49ECu, post_type_two_event, Word, (Game &game, u32, u32 value)) {
    GT_FRAME(0x10u);
    const u32 target = func_08B0979C(game);
    send_type_two_event(game, target, value);
    return 1u;
}

// Tells whether word +0x548 of the state *object is set (not -1) and equal to word +0x54C. object = object.
GT_FUNCTION(0x088E50F4u, is_match_id_confirmed, Word, (Game &game, Ptr<u32> object)) {
    return field_548_confirmed_325(game, *object) ? 1u : 0u;
}

// Tells whether word +0x548 of the state *object is set (not -1) and equal to word +0x54C. object = object.
GT_FUNCTION(0x088E511Cu, is_match_id_confirmed_2, Word, (Game &game, Ptr<u32> object)) {
    return field_548_confirmed_325(game, *object) ? 1u : 0u;
}

// Clears the records at +0x128 and +0x178 and the four 0x90-byte entries at +0x210 of the state *object. a0 = object, notify_word (low byte):
// when set and 0x088E511C(object) answers 0, ends in the state's virtual +0x14.
GT_FUNCTION(0x088E5C88u, clear_state_records, Void, (Game &game, Ptr<Object_088DE24C_2> object, u32 notify_word)) {
    const u32 notify = notify_word & 0xFFu;
    {
        GT_FRAME(0x30u);
        const Ptr<Object_088EB410> first_state = object->f0;
        const Ptr<Object_088E4C28_first> first_record = address_of(first_state->first_record);
        put(game, first_record + 8u, 0u);
        put(game, first_record + 0xCu, 0u);
        put16(game, first_record + 2u, 0u);
        put(game, first_record + 4u, 0u);
        put16(game, first_record, 0xFFFFFFFFu);
        const Ptr<Object_088E4C28_second> second_record = address_of(object->f0->second_record);
        put16(game, second_record, 0xFFFFFFFFu);
        put(game, second_record + 8u, 0u);
        put(game, second_record + 0xCu, 0u);
        put16(game, second_record + 2u, 0u);
        put(game, second_record + 4u, 0u);
        for (u32 index = 0u; index < 4u; ++index) {
            const Ptr<Object_088E5C88_base> base = object->f0 + 0x210u + index * 0x90u;
            const Ptr<Object_088E5C88_entry> entry = address_of(base->f8);
            gt_libc_memset(game, pointer_cast<u8>(entry), 0u, 0x80u);
            base->f8.key = 0xFFFFFFFFu;
            entry->f84 = 0u;
            entry->f88 = 0u;
            entry->f89 = 0u;
            entry->f80 = 0u;
        }
        if (is_match_id_confirmed_2(game, pointer_cast<u32>(object)) != 0u || notify == 0u) return;
    }
    const Ptr<Object_088EB410> state = object->f0;
    const Ptr<Object_088E444C_table> table = state->method_table;
    call_address(game, table->clear_records, {state});
}

// When 0x088E511C(object) answers non-zero: runs 0x088E6548(object) and ends in virtual +0x6C of the state *object. a0 = object,
// a2 and a3 are passed on to that virtual.
GT_FUNCTION(0x088E6648u, mark_slots_and_forward, Void, (Game &game, Ptr<Object_088DE24C_2> object, u32 a1, u32 third, u32 fourth)) {
    {
        GT_FRAME(0x10u);
        if (is_match_id_confirmed_2(game, pointer_cast<u32>(object)) == 0u) return;
        mark_present_slots(game, object);
    }
    const Ptr<Object_088EB410> state = object->f0;
    const Ptr<Object_088E444C_table> table = state->method_table;
    call_address(game, table->mark_slots, {state, a1, third, fourth});
}

// Under the lock at +0xEC of the state *object, asks its virtual +0x50 for item number field_548, then passes the item's word +0x38 and
// a1 to 0x08B09B5C. a0 = object, a1 = value. Returns 1 when that answers non-zero, 0 otherwise or with no item.
GT_FUNCTION(0x088E7004u, copy_current_item_record, Word, (Game &game, Ptr<Object_088E7004> object, Ptr<Object_088D4768_1> value)) {
    GT_FRAME(0x10u);
    const Ptr<Object_088E7004_current> state = object->state;
    const s32 number = state->number;
    if (number < 0) {
        return 0u;
    }
    gt_libc_page_heap_heap_lock(game, state + 0xECu);
    const Ptr<Object_088E7004_current> current = object->state;
    const Ptr<Object_088E7004_item> item = call_virtual(game, current, 0x50u, {current, static_cast<u32>(number)}).v0;
    if (item == 0u) {
        gt_libc_page_heap_heap_unlock(game, object->state + 0xECu);
        return 0u;
    }
    const Ptr<Object_088E7004_current> locked = object->state;
    const u32 field_38 = item->f38;
    gt_libc_page_heap_heap_unlock(game, locked + 0xECu);
    const Ptr<Object_08B09B5C> target = func_08B0979C(game);
    return copy_record_if_key_matches(game, target, field_38, value) != 0u ? 1u : 0u;
}

// Returns word +0x7C of what 0x088DF13C finds for (object->field_8, object->field_4), or 0 when field_8 is null. a0 = object.
GT_FUNCTION(0x088E7228u, Class_08CC3778_get_linked_entry_word, Word, (Game &game, Ptr<Object_088E70C0> object)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08865F04_2> owner = object->owner;
    if (owner == 0u) {
        return 0u;
    }
    const Ptr<Object_088E7228_found> found = get_entry_data(game, owner, object->entry_index);
    return found->entry_word;
}

// Returns 0x088DD0E4(object->field_8, object->field_4), or 0 when field_8 is null. a0 = object.
GT_FUNCTION(0x088E750Cu, Class_08CC3778_is_linked_value_below_minus_one, Word, (Game &game, Ptr<Object_088E70C0> object)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08865F04_2> owner = object->owner;
    if (owner == 0u) {
        return 0u;
    }
    return is_entry_value_below_minus_one(game, owner, object->entry_index);
}

// Sets up through virtual +0x30 and +0x44 of the handle at +0x148 of the state *object, then runs virtuals +0x1C and +0x10 of what
// 0x088F8D58 returns. a0 = object, a1-a3 = values passed on, f12 = a speed (scaled by 1/3.6).
GT_FUNCTION(0x088E7894u, set_up_slot_with_speed, Void, (Game &game, Ptr<Object_088E7790> object, u32 first, u32 second, u32 third, float speed)) {
    Ptr<Object_088E7894_made> made = 0u;
    {
        GT_FRAME(0x30u);
        const Ptr<Object_08865F04_2> state = object->owner;
        const Ptr<Object_08865F04_2> field_14C = word(game, state + 0x14Cu);
        const Ptr<Object_08891080_2> handle = word(game, state + 0x148u);  // read before 0x088F8D58 runs
        made = get_selected_slot_object(game, field_14C, first);
        const u32 setup = handle->method_table->race_entry_setup;  // read before 0x088DAF88 runs
        const Ptr<Object_0887ACD0_1> patch = func_088DAF88(game, object->owner);
        call_address(game, setup, {handle, first, second, third, 0u, 0u, made, patch});
        const Ptr<Object_0887B1F4_table_v2> handle_table = handle->method_table;
        low_word_before(game, handle_table);
        call_address(game, handle_table->slot_speed_setup, {handle, first}, {speed * float_of(0x3E8E38E4u)});
        const Ptr<Object_088E7894_made_table> made_table = made->f0;
        call_pointer(game, made_table->method, {made, 1u, made_table});
    }
    call_address(game, made->f0->f10, {made, 0u});
}

// Waits while the byte +0x11 of the object is set, resets all its fields and runs 0x088D1A90 on +0x30; a previous non-null field_C
// then gets its virtual +0xD0 as a tail call. a0 = object.
GT_FUNCTION(0x088E8184u, reset_and_release_owner, Void, (Game &game, Ptr<Object_088E8184> object)) {
    Ptr<Object_088E8184_holder> holder = 0u;
    {
        GT_FRAME(0x10u);
        u32 busy = object->busy;
        holder = object->holder;
        while (busy != 0u) {
            sleep_microseconds(game, 0x3E8u);
            busy = object->busy;
        }
        object->f2D8 = 0xFFFFFFFFu;
        object->f8 = 9u;
        object->f2DC = 0xFFFFFFFFu;
        object->f2C4 = 3u;
        object->f2BC = 0xFFFFFFFFu;
        object->f2A0 = 0xFFu;
        object->f17 = 1u;
        object->f0 = 0xFFFFFFFFu;
        object->f2E0 = 0u;
        object->f13 = 0u;
        object->f14 = 0u;
        object->f15 = 1u;
        object->f1FC = 0xFFFFFFFFu;
        object->holder = 0u;
        object->f4 = 3u;
        object->f10 = 0u;
        object->f12 = 0u;
        object->f1C = 0u;
        object->f19 = 0u;
        object->f2E4 = 0u;
        object->f24 = 0u;
        object->f28 = 0u;
        object->f20 = 0xFFFFFFFFu;
        object->f2C = 0u;
        object->f2B7 = 0u;
        object->f2B8 = 0xFFFFFFFFu;
        object->f2C0 = 0u;
        object->f2A1 = 0u;
        object->f2A2 = 0u;
        object->f16 = 0u;
        for (u32 index = 0u; index < 3u; ++index) object->f2A4[index] = 0u;
        reset_race_times_and_state(game, address_of(object->race_times_state));
    }
    if (holder == 0u) return;
    const u32 handler = holder->f0->fD0;
    call_address(game, handler, {holder});
}

// Constructor of the object that 0x088E8184 resets: sets every field and creates the 0x3C-byte block kept at +0x2B0. a0 = object.
// Returns -1.
GT_FUNCTION(0x088E90F0u, Class_08CC3778_construct, Void, (Game &game, Ptr<Object_088E90F0> object)) {
    GT_FRAME(0x20u);
    object->f8 = 9u;
    object->f0 = 0xFFFFFFFFu;
    object->f4 = 3u;
    object->fC = 0u;
    object->f10 = 0u;
    object->f11 = 0u;
    object->f12 = 0u;
    object->f13 = 0u;
    object->f14 = 0u;
    object->f15 = 1u;
    object->f16 = 0u;
    object->f17 = 1u;
    object->f18 = 0u;
    object->f19 = 0u;
    object->f1C = 0u;
    object->f20 = 0xFFFFFFFFu;
    object->f22 = 0u;
    object->f24 = 0u;
    object->f28 = 0u;
    object->f2C = 0u;
    object->f1FC = 0xFFFFFFFFu;
    func_088D0578(game, object + 0x200u);
    object->f2A0 = 0xFFu;
    object->f2A1 = 0u;
    object->f2A2 = 0u;
    const Ptr<Object_088E90F0_block> block = static_cast<u32>(operator_new(game, 0x3Cu));
    RecursiveLock_reset(game, address_of(block->lock));
    block->lock.node.f0 = 0u;
    put8(game, block + 0x30u, 0u);
    block->lock.node.f8.count = 0u;
    block->lock.node.f8.interrupt_state = 0u;
    object->f2D0 = 0u;
    object->f2D4 = 0u;
    object->f2B4 = 1u;
    object->block = block;
    object->f2BC = 0xFFFFFFFFu;
    object->f2C8 = 3u;
    object->f2D8 = 0xFFFFFFFFu;
    object->f2DC = 0xFFFFFFFFu;
    object->f2B5 = 0u;
    object->f2B6 = 0u;
    object->f2B7 = 0u;
    object->f2B8 = 0xFFFFFFFFu;
    object->f2C0 = 0u;
    object->f2C4 = 3u;
    object->f2E0 = 0u;
    object->f2E4 = 0u;
    object->method_table = methods_08CC3778;
    object->f2F4 = 0u;
    object->f2EC = 0u;
    object->f2F0 = 0u;
    for (u32 index = 0u; index < 3u; ++index) object->f2A4[index] = 0u;
}

} // namespace gt::game
