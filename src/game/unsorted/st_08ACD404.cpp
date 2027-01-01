// Structured rewrites of functions from 08ACD404 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CD6.hpp"
#include "gt/types/08AB.hpp"
#include "gt/types/08AC.hpp"
#include "gt/types/08AD.hpp"
#include "gt/types/08AF.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08ACD404 {

using namespace gt::game::structured;

} // namespace st_08ACD404
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08ACD404;

// Releases the reference the object (a1) holds at +0xE4: takes and clears it, resets the +0x84 queue under its lock,
// flushes the +0xAC list when empty, and tail-calls 0x08B1B99C with the reference. v0 is untouched on the empty path.
GT_FUNCTION(0x08ACD404u, stop_worker_thread, Void, (Game &game, Ptr<Object_08ACCB50>, Ptr<Object_08ACD404_1> self)) {
    const u32 lock = self + 0x84u;
    const u32 reference = self->reference;
    self->reference = 0u;
    if (reference == 0u) return;
    {
        GT_FRAME(0x10u);
        gt_libc_page_heap_heap_lock(game, lock);
        self->fE8 = 0u;
        gt_libc_page_heap_heap_unlock(game, lock);
        RecursiveLock_acquire(game, self);
        const Ptr<Object_08B242AC> list = self->list;
        const u32 current = list->count;
        const u32 end = list->capacity;
        if (end == current) pulse_first_waiter(game, self);
        RecursiveLock_release(game, self);
    }
    destroy_and_delete_global_thread(game, reference);
}

// Drains the object's (a1) queue: each pass reads the +0xEC/+0xED flags under the +0x80 lock, and while the first is set
// advances 0x08B2450C, runs 0x08AF0A74 / 0x08AF0B78 and decays +0xD8 by +0xDC (never below zero).
GT_FUNCTION(0x08ACE5CCu, run_audio_output_loop, Word, (Game &game, u32, Ptr<Object_08ACE5CC_1> self)) {
    const u32 lock = self + 0x80u;
    GT_FRAME(0x2030u);
    for (;;) {
        gt_libc_page_heap_heap_lock(game, lock);
        const u32 active = self->f28.fC5;
        const u32 armed = u8_at(game, self + 0xECu);
        const u32 result = static_cast<u32>(gt_libc_page_heap_heap_unlock(game, lock));
        if (active == 0u) return result;
        if (armed != 0u) wait_for_signal_locked(game, address_of(self->f28));
        const u32 advance = wait_until_readable(game, word(game, self + 0xA8u));
        if (advance == 0xFFFFFFFFu) return advance;
        read_elements_blocking(game, word(game, self + 0xA8u), frame.at(0u), 1u);
        const float remaining = float_at(game, self + 0xD8u);
        set_channel_volumes_from_floats(game, 0u, remaining, remaining);
        write_to_channel_ring(game, 0u, frame.at(0u), word(game, frame.at(0x2000u)), 1u);
        gt_libc_page_heap_heap_lock(game, lock);
        const float decayed = float_at(game, self + 0xD8u) - float_at(game, self + 0xDCu);
        put(game, self + 0xE0u, word(game, frame.at(0x2004u)));
        put_float(game, self + 0xD8u, decayed);
        if (decayed < 0.0f) put_float(game, self + 0xDCu, 0.0f);
        gt_libc_page_heap_heap_unlock(game, lock);
    }
}

// Drops the object (a0) held at +0x300: clears it, and when it was set sets the +0x305/+0x306 flags under the +0x164
// lock and tail-calls 0x08B1B99C with it.
GT_FUNCTION(0x08ACE6E0u, stop_worker_thread_3, Void, (Game &game, Ptr<Object_08ACCB50> self)) {
    const Ptr<Object_08ACD7F4_1> lock = self + 0x164u;
    const u32 held = self->worker_thread_handle;
    self->worker_thread_handle = 0u;
    if (held == 0u) return;
    {
        GT_FRAME(0x10u);
        gt_libc_page_heap_heap_lock(game, lock);
        self->enabled = 0u;
        self->stop_requested = 1u;
        gt_libc_page_heap_heap_unlock(game, lock);
    }
    destroy_and_delete_global_thread(game, held);
}

// Constructor of the object (a0): runs the base constructor, installs the vtable 0x08CD6B38, clears two 5-word groups
// at +0x8C/+0xA4, initialises the +0xB8, +0xFC areas and the two +0x528/+0x5F8 blocks, and sets +0xC/+0xF0/+0xF4/+0xF8.
GT_FUNCTION(0x08ACFA08u, Class_08CD6B38_construct_2, Word, (Game &game, Ptr<Object_08ACEFD4> self)) {
    GT_FRAME(0x20u);
    Class_08CD62B8_construct(game, pointer_cast<Object_08ABCEB4>(self));
    self->method_table = methods_08CD6B38;
    for (u32 group = 0u; group < 2u; ++group) {
        const Ptr<u32> base = self + 0x8Cu + group * 0x18u;
        for (u32 offset = 0u; offset < 5u; ++offset) base[offset] = 0u;
    }
    const Ptr<Object_08AF4E9C> area = self + 0xFCu;
    func_08B1AFB8(game, address_of(self->lock));
    for (u32 i = 0u; i < 2u; ++i) Class_08CD77F0_construct(game, address_of(area->pictures[i]));
    for (u32 i = 0u; i < 2u; ++i) Class_08CD77F0_construct(game, address_of(area->pictures[i + 2u]));
    Class_08CD77F0_construct(game, address_of(area->pictures[4u]));
    func_08B1BC98(game, address_of(self->f528));
    func_08B1BC98(game, self + 0x5F8u);
    self->fC = 0x8000u;
    self->lock.channel.first_node = 0x3E80u;
    self->lock.channel.last_node = 0u;
    self->lock.channel.owner_thread = 0u;
    return 0x3E80u;
}

// Walks the count (+4) entries of the 0x20-byte records at word(a0) asking guest::strcmp(key, entry +0x10); on the
// first match calls 0x08AB93B4(entry), clears the entry's +0x10 byte and returns 1, else 0.
GT_FUNCTION(0x08AD343Cu, remove_entry_by_name, Word, (Game &game, Ptr<Object_08AD343C> table, Ptr<u8> key)) {
    const s32 count = signed_of(table->count);
    u32 found = 0u;
    if (count > 0) {
        GT_FRAME(0x20u);
        Ptr<Object_08AB93B4> entry = table->entry;
        for (s32 index = 0; index < count; ++index, ++entry) {
            if (gt_libc_strcmp(game, address_of(entry->name), key) == 0u) {
                release_owned_buffer(game, entry);
                table->entry[index].name = 0u;
                found = 1u;
                break;
            }
        }
    }
    return found;
}

// Runs 0x08AD5834(self) and 0x08AD8334, then for each of the +0x28 records (16 bytes, key at +0xC):
// the byte self[0x64 + i] is the index of the first earlier record with the same key, or a new number stored in the
// next word of the array at self + 0x84 with a fresh 0x08ADB508(key) object. Returns 1 while more remain, else 0.
GT_FUNCTION(0x08AD5CE8u, Class_08CD6EA0_load_table_and_register_banks, Word, (Game &game, Ptr<Object_08AD5834> self, Ptr<Object_08AD5CE8_1> table, u32 second, u32 third, u32, u32, u32, u32)) {
    GT_FRAME(0x20u);
    release_all_held_records(game, self);
    u32 result = Class_08CD6FC8_load_table_entry(game, pointer_cast<Object_08AD7CC0>(self), table, second, third);
    s32 total = signed_of(self->total);
    if (total <= 0) return result;
    Ptr<u32> output = address_of(self->table_values[0u]);
    u32 created = 0u;
    for (s32 i = 0; i < total; ++i) {
        const Ptr<Object_08AD5CE8_records> records = self->records;
        const Ptr<Object_08ADB33C> key = records[i].fC;
        s32 found = -1;
        for (s32 j = 0; j < i; ++j) {
            if (records[j].fC == key) {
                found = j;
                break;
            }
        }
        u32 index_byte;
        if (found >= 0) {
            index_byte = static_cast<u32>(static_cast<s32>(static_cast<s8>(found)));
        } else {
            const u32 made = register_sgxd_bank(game, key);
            total = signed_of(self->total);
            *output = made;
            index_byte = static_cast<u32>(static_cast<s32>(static_cast<s8>(created)));
            ++output;
            ++created;
        }
        self->table_indices[i] = index_byte;
        result = (i + 1 < total) ? 1u : 0u;
    }
    return result;
}

} // namespace gt::game

