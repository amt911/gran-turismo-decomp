// Structured rewrites of functions from 088ED1EC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CC3.hpp"
#include "gt/types/088E.hpp"
#include "gt/types/08B3.hpp"
#include "gt/types/08BB.hpp"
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
namespace st_088ED1EC {

using namespace gt::game::structured;

} // namespace st_088ED1EC
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_088ED1EC;

// Resets self's vtable to 0x08CC3970 and drops what it owns: the buffers at +0x120 and +0x544, the objects at +0x118 and
// +0xAC (destroy then free), the listener at +0x114 (virtual slot 4), and the three containers at +0x1C8, +0xEC and +0xC4.
GT_FUNCTION(0x088ED1ECu, Class_08CC3970_destroy, Word, (Game &game, Ptr<Object_088ED078> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_08CC3970;
        const Ptr<Object_088EEF20> buffer = pointer_cast<Object_088EEF20>(self->mutex.channel.tail);
        if (buffer != 0u) operator_delete_array(game, buffer);
        const Ptr<Object_088EEF20> other_buffer = self->buffer;
        if (other_buffer != 0u) operator_delete_array(game, other_buffer);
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

// Counts the elements of source (0x088D46B8) that 0x088D4768 finds into a scratch slot and that 0x08B09C78 rejects;
// returns 1 when every element found passes, 0 otherwise. The walk stops at the first element not found.
GT_FUNCTION(0x088ED3F4u, are_all_records_storable, Void, (Game &game, u32, Ptr<Object_088D46B8> source)) {
    GT_FRAME(0x50u);
    GT_LOCAL(Object_088D4768_1, scratch, 0u);
    const s32 count = static_cast<s32>(func_088D46B8(game, source));
    func_08B09F98(game, &scratch);
    u32 rejected = 0u;
    if (count > 0) {
        for (s32 index = 0; index != count; ++index) {
            if (copy_ring_entry_out(game, source, &scratch, 0xFFFFFFFFu) == 0u) break;
            const Ptr<Object_08B09C78> unit = func_08B0979C(game);
            const u32 checked = store_record_if_free_or_same(game, unit, address_of(scratch));
            rejected += checked < 1u ? 1u : 0u;
        }
    }
    func_08B09290(game);
}

// Address of entry index in the table at self+4: the entries are 0x90 bytes each (index << 7 plus index << 4).
GT_FUNCTION(0x088EEE98u, func_088EEE98, Word, (Game &game, Ptr<Object_088EEE98> self, u32 index)) {
    return self->base_offset + ((index << 4) + (index << 7));
}

// Builds the owner's object: a 0x3C block from 0x08B62344 initialised by 0x08B083E4 with vtable 0x08CC3A20, owner at +0x38
// and linked at owner+0; a 0x240 block from 0x08B6461C holds four 0x90 entries cleared (+0, byte +0x88, 0x40 bytes at +0x48 via
// memset), linked at owner+4; then tail-calls 0x08B28DCC(owner+8).
GT_FUNCTION(0x088EEF20u, create_listener_and_entries, Void, (Game &game, Ptr<Object_088EEF20> owner)) {
    {
        GT_FRAME(0x20u);
        const Ptr<Object_08BB86E4> object = static_cast<u32>(operator_new(game, 0x3Cu));
        Class_08CD79E0_construct(game, pointer_cast<Object_088A10B4>(object));
        object->method_table = methods_08CC3A20;
        object->owner = owner;
        owner->method_table = object;
        const Ptr<Object_088EEF20_block> block = static_cast<u32>(operator_new_array(game, 0x240u));
        Ptr<Object_088EEF20_block> entry = block;
        for (u32 remaining = 4u; remaining != 0u; --remaining) {
            entry->f0 = 0u;
            entry->f88 = 0u;
            gt_libc_memset(game, address_of(entry->f48), 0u, 0x40u);
            ++entry;
        }
        owner->block = block;
    }
    LightMutex_create(game, address_of(owner->mutex));
}

// Tears down self: locks self+8, frees the pointer at +4 (0x08B61FC0), clears +4, calls the virtual slot 4 of the object at
// self, unlocks, then tail-calls 0x08B28DC4(self+8).
GT_FUNCTION(0x088EEFC0u, func_088EEFC0, Word, (Game &game, Ptr<Object_088EEFC0> self)) {
    const u32 mutex = self + 8u;
    {
        GT_FRAME(0x10u);
        gt_libc_page_heap_heap_lock(game, mutex);
        const u32 buffer = self->buffer;
        if (buffer != 0u) operator_delete_array(game, buffer);
        const u32 owned = self->owned;
        self->buffer = 0u;
        if (owned != 0u) call_virtual(game, owned, 4u, {owned});
        gt_libc_page_heap_heap_unlock(game, mutex);
    }
    return LightMutex_delete_mutex(game, mutex);
}

// Copies the 0x120 bytes at source into self+0x160 while holding the lock at self+4 (0x08B344E0), sets the byte flag at
// self+0x280, returns 1, and tail-calls the unlock 0x08B3457C.
GT_FUNCTION(0x088EF2C4u, stage_pending_entries, Void, (Game &game, Ptr<Object_088EF2C4> self, Ptr<Object_088DC180> source)) {
    {
        GT_FRAME(0x10u);
        gt_libc_page_heap_heap_lock(game, self + 4u);
        u32 from = source;
        u32 to = self + 0x160u;
        do {
            put(game, to, word(game, from));
            put(game, to + 4u, word(game, from + 4u));
            put(game, to + 8u, word(game, from + 8u));
            put(game, to + 0xCu, word(game, from + 0xCu));
            from += 0x10u;
            to += 0x10u;
        } while (from != source + 0x120u);
        self->use_alternate_state = 1u;
    }
    gt_libc_page_heap_heap_unlock(game, self + 4u);
}

// Forwards to 0x088EF8C4 with the field at +4 of the object at self+0xCC.
GT_FUNCTION(0x088EFD48u, func_088EFD48, Word, (Game &game, Ptr<Object_088DB5CC_1> self)) {
    return compute_block_size(game);
}

// Tail-calls 0x088F0794(1, 0xFFFF).
GT_FUNCTION(0x088F085Cu, func_088F085C, Word, (Game &game)) {
    return init_default_values(game, 1u, 0xFFFFu);
}

// Halfword tick count at the pointer given, in seconds (60 ticks per second).
GT_FUNCTION(0x088F0F4Cu, convert_ticks_to_seconds, Float, (Game &game, Ptr<u16> tick_count)) {
    const u32 ticks = *tick_count;
    return static_cast<float>(static_cast<s32>(ticks)) / 60.0f;
}

} // namespace gt::game

