// Structured rewrites of functions from 088E8A0C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CC3.hpp"
#include "gt/types/088D.hpp"
#include "gt/types/088E.hpp"
#include "gt/types/08B3.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088E.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Increments the counter at +0x2A4 of the table entry `index` (a1) of `table` (a0); returns the new count.
GT_FUNCTION(0x088E8A0Cu, func_088E8A0C, Void, (Game &game, Ptr<Object_088E7E94> table, u32 index)) {
    const u32 count = table->counts[index] + 1u;
    table->counts[index] = count;
}

// Sets the bytes at +0x2B7 and +0x12 of `self` (a0) and, when +0x1C is clear and the record at +0x2E4 exists with
// +4 == 1, the record's byte +3; then tail-jumps to 0x088E7F1C(self).
GT_FUNCTION(0x088E8C88u, flag_and_enter_state_three, Void, (Game &game, Ptr<Object_088E7E94> self)) {
    self->effective_flag = 1u;
    self->f12 = 1u;
    if (self->is_player == 0u) {
        const Ptr<Object_088E82AC_mirror> record = pointer_cast<Object_088E82AC_mirror>(self->attached_vector);
        if (record != 0u && self->entry_type == 1u) record->f3 = 1u;
    }
    enter_state_three(game, self);
}

// Calls the virtual +0x44 of the component at self+0x538; returns 1.
GT_FUNCTION(0x088EB35Cu, call_member_method, Word, (Game &game, Ptr<Object_088EB35C> self)) {
    GT_FRAME(0x10u);
    const u32 component = self->component;
    call_virtual(game, component, 0x44u, {component});
    return 1u;
}

// Under the lock at block+0xEC: clears `count` (a2) bytes at `first` (a1) and, when the object at block+index*4+0x5A8
// exists, copies min(count-1, 0x10) bytes of object+0xB there; then tail-jumps to the unlock.
GT_FUNCTION(0x088EC28Cu, copy_slot_name, Word, (Game &game, u32 index, Ptr<u8> first, u32 count, Ptr<Object_088EC28C_3> block)) {
    GT_FRAME(0x20u);
    const u32 region = block + 0xECu;
    gt_libc_page_heap_heap_lock(game, region);
    const Ptr<Object_088EC28C_object> object = block->f5A8[index];
    if (object != 0u) {
        gt_libc_memset(game, first, 0u, count);
        libc_strncpy(game, first, address_of(object->name), count < 0x11u ? count - 1u : 0x10u);
    }
    frame.close();
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, region));
}

// True when the signed half at table (self+0x11C) + index*2 is not -1; false when the table is null.
GT_FUNCTION(0x088ECB1Cu, has_table_entry, Word, (Game &game, Ptr<Object_088EB410> self, u32 index)) {
    const Ptr<s16> table = self->entry_table;
    if (table == 0u) {
        return 1u;
    }
    const u32 value = static_cast<u32>(table[index]) + 1u;
    return value != 0u ? 1u : 0u;
}

// Packs `second` (a2), `third` (a3) and the 4 bytes at self+0x4AC into a frame block and passes it to the virtual
// +0xF4 of the component at self+0x538 as (component, 0, -1, 0xC, block, 0x10).
GT_FUNCTION(0x088ECC74u, send_word_pair_message, Word, (Game &game, Ptr<Object_088ECC74> self, u32, u32 second, u32 third)) {
    GT_FRAME(0x20u);
    put(game, frame.at(0u), second);
    put(game, frame.at(4u), third);
    for (u32 i = 0u; i != 4u; ++i) put8(game, frame.at(8u) + i, self->f4AC[i]);
    const u32 component = self->component;
    return call_virtual(game, component, 0xF4u, {component, 0u, 0xFFFFFFFFu, 0xCu, frame.at(0u), 0x10u}).v0;
}

// Destructor: sets the vtable at self to 0x08CC3970, frees the objects at +0x120 and +0x544, releases +0x118 and +0xAC,
// calls the virtual +4 of +0x114, then resets the holders at +0x1C8 and +0xEC and tail-jumps to reset +0xC4.
GT_FUNCTION(0x088ED12Cu, release_object_buffers_and_mutexes, Word, (Game &game, Ptr<Object_088ED078> self)) {
    {
        GT_FRAME(0x10u);
        const Ptr<Object_088EEF20> first = pointer_cast<Object_088EEF20>(self->mutex.channel.tail);
        self->method_table = methods_08CC3970;
        if (first != 0u) operator_delete_array(game, first);
        const Ptr<Object_088EEF20> second = self->buffer;
        if (second != 0u) operator_delete_array(game, second);
        const Ptr<Object_088EEF20> first_owned = pointer_cast<Object_088EEF20>(self->mutex.channel.f4);
        if (first_owned != 0u) {
            destroy_locked_members(game, first_owned);
            operator_delete(game, first_owned);
        }
        const Ptr<Object_088EEF20> listener = pointer_cast<Object_088EEF20>(self->mutex.channel.waiters);
        if (listener != 0u) call_virtual(game, listener, 4u, {listener});
        const Ptr<Object_088EEF20> second_owned = self->owned_objects[3u].fC;
        if (second_owned != 0u) {
            func_088EF428(game);
            operator_delete(game, second_owned);
        }
        LightMutex_delete_mutex(game, self + 0x1C8u);
        LightMutex_delete_mutex(game, self + 0xECu);
    }
    return LightMutex_delete_mutex(game, self + 0xC4u);
}

} // namespace gt::game
