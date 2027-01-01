// Structured rewrites of functions from 088EB868 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CC3.hpp"
#include "gt/types/088E.hpp"
#include "gt/types/08B3.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088E.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088EB868 {

using namespace gt::game::structured;

namespace {

// Copies the 18 entries of 16 bytes at `source` to `destination`, four words at a time.
static void copy_entries_326(Game &game, u32 source, u32 destination) {
    for (u32 offset = 0u; offset < 0x120u; offset += 0x10u) {
        const u32 first = word(game, source + offset);
        const u32 second = word(game, source + offset + 4u);
        const u32 third = word(game, source + offset + 8u);
        const u32 fourth = word(game, source + offset + 0xCu);
        put(game, destination + offset, first);
        put(game, destination + offset + 4u, second);
        put(game, destination + offset + 8u, third);
        put(game, destination + offset + 0xCu, fourth);
    }
}

} // namespace

} // namespace st_088EB868
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_088EB868;

// Records whether the +0x538 helper reports `id`, optionally re-applies the stored settings through the helper, then
// passes word +0x38 of what virtual +0x50 finds for `id` (0 when nothing) to 0x08B09FA0. Arguments: object, id.
GT_FUNCTION(0x088EB868u, apply_helper_id, Word, (Game &game, Ptr<Object_088EB868> self, u32 id)) {
    u32 manager;
    u32 value = 0u;
    {
        GT_FRAME(0x10u);
        u32 helper = self->helper;
        const u32 current = call_virtual(game, helper, 0x90u, {helper}).v0;
        const u32 matches = current == id ? 1u : 0u;
        self->matches = matches;
        func_088EF438(game);
        helper = self->helper;
        if (call_virtual(game, helper, 0xA0u, {helper}).v0 != 0u) {
            helper = self->helper;
            call_virtual(game, helper, 0x84u, {helper, static_cast<u32>(self->f558)});
            helper = self->helper;
            call_virtual(game, helper, 0x84u, {helper, static_cast<u32>(self->f55C)});
            helper = self->helper;
            call_virtual(game, helper, 0x58u, {helper, self->fA8});
        }
        const Ptr<Object_088EB868_found> found = call_virtual(game, self, 0x50u, {self, id}).v0;
        if (found != 0u) value = found->f38;
        manager = func_08B0979C(game);
    }
    return send_record_request(game, manager, value);
}

// Stores `value` (a1) at +0x558 of the object (a2), then hands it and what its helper's virtual +0x74 returns to
// 0x088ED6F4.
GT_FUNCTION(0x088EBCBCu, store_value_and_update_child, Word, (Game &game, u32, u32 value, Ptr<Object_088EB410> self)) {
    u32 result;
    {
        GT_FRAME(0x10u);
        const Ptr<Object_088EB410_host> helper = self->host;
        self->f558 = value;
        result = call_virtual(game, helper, 0x74u, {helper}).v0;
    }
    return set_child_value(game, self, result);
}

// Stores `value` (a1) at +0x55C of the object (a2), and at +0x11C what its helper's virtual +0x74 returns.
GT_FUNCTION(0x088EBCFCu, store_value_and_member_result, Word, (Game &game, u32, u32 value, Ptr<Object_088EBCFC_2> self)) {
    u32 result = 0u;
    GT_FRAME(0x10u);
    const u32 helper = self->helper;
    self->f55C = value;
    self->helper_result = (result = call_virtual(game, helper, 0x74u, {helper}).v0);
    return result;
}

// Advances the counter at +0x560 of the object (a0). Returns 3 when the helper's virtual +0xA4 handles it (counter
// restarts), 2 while the counter is within 60 * n, else 0 (calling 0x08B0A998 once past the limit unless virtual +0xB4).
GT_FUNCTION(0x088EBFDCu, poll_helper_with_timeout, Word, (Game &game, Ptr<Object_088EBFDC> self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08B099A4> manager = func_08B0979C(game);
    const u32 count = get_timeout(game, manager, 0u);
    const u32 limit = count * 60u;
    u32 helper = self->helper;
    u32 elapsed = 0u;
    u32 result = 3u;
    if (call_virtual(game, helper, 0xA4u, {helper, count * 64u}).v0 != 0u) {
        self->f560 = 0u;
    } else {
        helper = self->helper;
        const u32 ready = call_virtual(game, helper, 0xB4u, {helper}).v0;
        elapsed = self->f560;
        result = 0u;
        if (ready == 0u) {
            if (limit < elapsed) {
                func_08B0A998(game, 0x1Du);
                elapsed = self->f560;
            } else {
                result = 2u;
            }
        }
    }
    self->f560 = elapsed + 1u;
    return result;
}

// Address of the current 32-byte element (index at +0x53C, base at +0x544), or 0 when the index equals the end at +0x540.
GT_FUNCTION(0x088ECA80u, get_current_element, Word, (Game &game, Ptr<Object_088EC56C_2> self)) {
    const u32 index = self->current_index;
    const u32 end = self->end_index;
    Ptr<Object_088ECA80_result> element = 0u;
    if (index != end) element = self->elements + index * 32u;
    return element;
}

// Under the lock at +0x1C8: when the flag byte `index` at +0x210 is set, runs virtual +0x74 (object, index) and clears
// it. Arguments: object, index.
GT_FUNCTION(0x088ECF3Cu, process_flagged_index, Void, (Game &game, Ptr<Object_088ECF3C> self, u32 index)) {
    const u32 lock = self + 0x1C8u;
    const Ptr<u8> flag = self + index + 0x210u;
    {
        GT_FRAME(0x20u);
        gt_libc_page_heap_heap_lock(game, lock);
        if (*flag != 0u) {
            call_virtual(game, self, 0x74u, {self, index});
            *flag = 0u;
        }
    }
    gt_libc_page_heap_heap_unlock(game, lock);
}

// Services slot `index` (0x90 bytes each from +0x218) of the object if its id matches +0x51C: a slot marked at +0x88 goes
// to virtual +0x78; one marked at +0x89 is given to the callback at +0x1F8 under the lock at +0x1C8 and unmarked.
GT_FUNCTION(0x088ECFB0u, service_current_slot, Void, (Game &game, Ptr<Object_088ECF3C> self, u32 index)) {
    const Ptr<Object_088ECFB0_slot> slot = address_of(self->slots[index]);
    const u32 lock = self + 0x1C8u;
    u32 method = 0u;
    bool dispatch = false;
    {
        GT_FRAME(0x10u);
        const u32 current = self->current_slot_index;
        const u32 id = slot->id;
        if (current != id) {
            return;
        }
        if (slot->f88 != 0) {
            const Ptr<Object_088ECFB0_table> table = self->table;
            method = table->f78;
            dispatch = true;
        } else {
            gt_libc_page_heap_heap_lock(game, lock);
            const s32 pending = slot->pending;
            if (pending != 0) {
                const u32 callback = self->callback;
                if (callback != 0u) call_pointer(game, callback, {slot, self->f1FC});
                slot->pending = 0u;
            }
        }
    }
    if (dispatch) {
        call_address(game, method, {self, slot});
    } else {
        gt_libc_page_heap_heap_unlock(game, lock);
    }
}

// Packs (two words, a halfword, two bytes) into a 12-byte record on the stack and sends its address with size 0x10
// to virtual +0xF4 of the +0x538 helper of the object.
GT_FUNCTION(0x088ED088u, send_packed_record_to_host, Word, (Game &game, Ptr<Object_088ED088> self, u32 halfword, u32 first_word, u32 second_word, u32 first_byte, u32 second_byte)) {
    GT_FRAME(0x20u);
    put(game, frame.at(0u), first_word);
    put(game, frame.at(4u), second_word);
    put16(game, frame.at(8u), halfword);
    put8(game, frame.at(0xAu), first_byte);
    put8(game, frame.at(0xBu), second_byte);
    const u32 helper = self->helper;
    return call_virtual(game, helper, 0xF4u, {helper, 0u, 0xFFFFFFFFu, 5u, frame.at(0u), 0x10u}).v0;
}

// Destructor of the object (a0): sets its vtable, releases the objects and sub-objects it holds, then frees it with
// 0x08B64654.
GT_FUNCTION(0x088ED2ACu, Class_08CC3970_destroy_and_free, Void, (Game &game, Ptr<Object_088ED078> self)) {
    {
        GT_FRAME(0x10u);
        Ptr<Object_088EEF20> object = pointer_cast<Object_088EEF20>(self->mutex.channel.tail);
        self->method_table = methods_08CC3970;
        if (object != 0u) operator_delete_array(game, object);
        object = self->buffer;
        if (object != 0u) operator_delete_array(game, object);
        object = pointer_cast<Object_088EEF20>(self->mutex.channel.f4);
        if (object != 0u) {
            destroy_locked_members(game, object);
            operator_delete(game, object);
        }
        object = pointer_cast<Object_088EEF20>(self->mutex.channel.waiters);
        if (object != 0u) call_virtual(game, object, 4u, {object});
        object = self->owned_objects[3u].fC;
        if (object != 0u) {
            func_088EF428(game);
            operator_delete(game, object);
        }
        LightMutex_delete_mutex(game, self + 0x1C8u);
        LightMutex_delete_mutex(game, self + 0xECu);
        LightMutex_delete_mutex(game, self + 0xC4u);
    }
    operator_delete(game, self);
}

// Under the lock at +8 of the object (a0), runs 0x088EED18 on each of the four 0x90-byte elements of the array at +4.
GT_FUNCTION(0x088EEEB8u, copy_all_internal_buffers, Void, (Game &game, Ptr<Object_088EEEB8> self)) {
    const u32 lock = self + 8u;
    {
        GT_FRAME(0x20u);
        gt_libc_page_heap_heap_lock(game, lock);
        for (u32 offset = 0u; offset != 0x240u; offset += 0x90u) {
            copy_between_internal_buffers(game, self->buffer_base + offset);
        }
    }
    gt_libc_page_heap_heap_unlock(game, lock);
}

// Under the lock at +4 of the object (a0), syncs 18 16-byte entries with the table at +0x38: when the flag at +0x280 is
// set the entries at +0x160 are written to the table (flag cleared), else the table is read into +0x40.
GT_FUNCTION(0x088EF344u, Class_08CC3A38_sync_entries_with_table, Word, (Game &game, Ptr<Object_088EEF20> self)) {
    const u32 lock = self + 4u;
    {
        GT_FRAME(0x10u);
        gt_libc_page_heap_heap_lock(game, lock);
        const u32 table = self->mutex.channel.head;
        if (table != 0u) {
            if (self->f280 != 0u) {
                copy_entries_326(game, self + 0x160u, table);
                self->f280 = 0u;
            } else {
                copy_entries_326(game, table, self + 0x40u);
            }
        }
    }
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, lock));
}

// Runs 0x088EF828 on the object (a0), then clears its byte at +0x92.
GT_FUNCTION(0x088EF448u, load_default_table, Word, (Game &game, Ptr<Object_088EF448> self)) {
    GT_FRAME(0x10u);
    const u32 result = copy_default_table(game, self);
    self->f92 = 0u;
    return result;
}

} // namespace gt::game
