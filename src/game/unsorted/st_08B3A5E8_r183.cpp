// Structured rewrites of functions from 08B3A5E8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08B3.hpp"
#include "gt/types/08B4.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B3A5E8_r183 {

using namespace gt::game::structured;

} // namespace st_08B3A5E8_r183
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08B3A5E8_r183;

// Manager dispatch for self with a1..a3, flags t0/t1 and the excluded id t2:t3: virtual +0xA4 and +0xA0 decide between
// stopping, 0x08B429D0, or a walk of the entry list at self + 0x8DC that counts 0x08B40950's answers. Returns 0 or 1.
GT_FUNCTION(0x08B42A90u, send_command_to_entries, Word,
            (Game &game, Ptr<Object_08B08450> self, u32 command, Ptr<u8> data, u32 extra, u32 forward_word, u32 option_word, u32 id_low, u32 id_high)) {
    const u32 forward = forward_word & 0xFFu;
    const u32 option = option_word & 0xFFu;
    GT_FRAME(0x40u);
    put(game, frame.at(0xCu), option);
    if (call_virtual(game, self, 0xA4u, {self, command, data, extra, forward_word, option}).v0 == 0u) {
        return 0u;
    }
    const u32 data_byte = *data;
    const u32 handled = call_virtual(game, self, 0xA0u, {self}).v0;
    if (handled != 0u) {
        *data = 0u;
    } else if (data_byte != 0u) {
        if (forward != 0u) {
            const Ptr<Object_08B46270> holder = self->owner;
            call_virtual(game, holder, 0x98u, {holder, command, data, extra});
        }
        return send_to_flagged_record(game, self, command, data, extra, 1u);
    }
    const u32 done_count = frame.at(0u);
    const u32 refused_count = frame.at(4u);
    put(game, frame.at(8u), self + 0x12Cu);
    put(game, refused_count, 0u);
    put(game, done_count, 0u);
    const u32 wanted_type = call_virtual(game, self, 0x90u, {self}).v0;
    gt_libc_page_heap_heap_lock(game, word(game, frame.at(8u)));
    Ptr<Object_08B42A90_node> node = get_first_occupied_head(game, address_of(self->slot_map));
    if (node != 0u) {
        put(game, done_count, 0u);
        put(game, refused_count, 0u);
    }
    for (; node != 0u; node = node->f8) {
        const Ptr<Object_08B42618_1> entry = node->f0;
        if (entry->f38 == id_low && entry->f3C == id_high) continue;
        if (wanted_type == entry->id) {
            if (forward != 0u) {
                const Ptr<Object_08B46270> holder = self->owner;
                put(game, done_count, word(game, done_count) + 1u);
                call_virtual(game, holder, 0x98u, {holder, command, data, extra});
            }
            continue;
        }
        if (self->search_flag == 0u && entry->f28 != 4u) continue;
        if (entry->f5 == 0u &&
            (command == 0x4E27u || command == 6u || command == 0x4E28u || command == 0x4E29u || command == 7u ||
             command == 0x2715u || command == 0x4E2Au)) {
            continue;
        }
        if (send_to_entry(game, self, pointer_cast<Object_08B40950_1>(entry), command, data, extra, word(game, frame.at(0xCu))) != 0u) {
            put(game, done_count, word(game, done_count) + 1u);
        } else {
            put(game, refused_count, word(game, refused_count) + 1u);
        }
    }
    gt_libc_page_heap_heap_unlock(game, word(game, frame.at(8u)));
    if (word(game, refused_count) != 0u) {
        return 0u;
    } else if (s32_at(game, done_count) > 0) {
        return 1u;
    } else {
        return (id_low | id_high) == 0u ? 0u : 1u;
    }
}

// Creates a voice for `self`: the name, size, third word and source are init words, the two bytes init bytes, and the last byte a flag.
// Initialises the voice, registers it and puts a 0xC-byte node {voice, previous, next} for its id into the table at self + 0x454.
// Returns the id, or -1.
GT_FUNCTION(0x08B43014u, Class_08CDA9A0_create_voice, Word, (Game &game, Ptr<Object_08B08450> self, u32 name, u32 size, u32 third, u32 first_byte_word, u32 second_byte_word, u32 source, u32 flag_word)) {
    const u32 first_byte = first_byte_word & 0xFFu;
    const u32 second_byte = second_byte_word & 0xFFu;
    u32 flag = flag_word & 0xFFu;
    Frame frame(game, 0x50u);
    put(game, frame.at(0x14u), name);
    put(game, frame.at(0x18u), size);
    put(game, frame.at(0x1Cu), source);
    if (signed_of(call_virtual(game, self, 0x90u, {self}).v0) < 0) {
        return 0xFFFFFFFFu;
    }
    if (flag != 0u) flag = self->slot_kind != 0u ? 1u : 0u;
    put(game, frame.at(0x10u), self + 0x12Cu);
    const u32 kind = call_virtual(game, self, 0x90u, {self}).v0 & 0xFFFFu;
    gt_libc_page_heap_heap_lock(game, word(game, frame.at(0x10u)));
    const u32 id = get_next_item_number(game, self);
    if (signed_of(id) < 0) {
        gt_libc_page_heap_heap_unlock(game, word(game, frame.at(0x10u)));
        return 0xFFFFFFFFu;
    }
    const Ptr<Object_08B2C2E0> pool = address_of(self->allocator);
    const Ptr<Object_08B3E280> voice = allocate_aligned_block_3(game, pool, 0x60u, 0x10u);
    if (voice != 0u) {
        const u32 short_id = static_cast<u32>(static_cast<s32>(static_cast<s16>(id)));
        const Ptr<u8> stored_name = word(game, frame.at(0x14u));
        const u32 stored_size = word(game, frame.at(0x18u));
        const Ptr<u8> stored_source = word(game, frame.at(0x1Cu));
        put(game, frame.at(0u), kind);
        put(game, frame.at(8u), 0xFFFFFFFFu);
        put(game, frame.at(4u), flag);
        put(game, frame.at(0xCu), pool);
        initialize_record_with_buffers(game, voice, short_id, stored_name, stored_source, stored_size, third, first_byte, second_byte);
    }
    const u32 voice_id = static_cast<u32>(voice->voice_id);
    const u32 voice_group = static_cast<u32>(voice->voice_group);
    const u32 current_kind = call_virtual(game, self, 0x90u, {self}).v0;
    const u32 short_kind = static_cast<u32>(static_cast<s32>(static_cast<s16>(current_kind)));
    const Ptr<Object_08B41560_table> table = self + 0x454u;
    const Ptr<u8> payload = word(game, frame.at(0x1Cu));
    put(game, frame.at(0u), 0xFFFFFFFFu);
    send_create_voice_request(game, self, voice_id, voice_group, short_kind, 0u, 0u, payload, flag);
    const Ptr<Object_08B43014_node> node = allocate_aligned_block_3(game, pool, 0xCu, 0x10u);
    if (node != 0u) {
        node->voice = voice;
        node->f4 = 0u;
        node->f8 = 0u;
    }

    s32 slot = -1;
    const u32 capacity = table->capacity;
    if (capacity != 0u) {
        // An id that already has a node is left as it is.
        for (u32 index = 0u; index != capacity; ++index) {
            if (table->used_flags[index] == 0u || table->keys[index] != id) continue;
            if (signed_of(index) >= 0 && table->entries[index] != 0u) {
                gt_libc_page_heap_heap_unlock(game, word(game, frame.at(0x10u)));
                return id;
            }
            break;
        }
        // Take the first free slot.
        for (u32 index = 0u; index != capacity; ++index) {
            if (table->used_flags[index] == 0u) {
                slot = signed_of(index);
                table->used_flags[index] = 1u;
                break;
            }
        }
    }

    const u32 offset = static_cast<u32>(slot) * 4u;
    const u32 used = table->used_count;
    put(game, table + offset + 0x200u, id);
    table->used_count = used + 1u;
    put(game, table + offset, node);
    node->f4 = 0u;

    // Link with the nearest node below the slot.
    if (slot > 0) {
        const s32 count = signed_of(table->capacity);
        for (s32 index = slot - 1; index >= 0; --index) {
            if (index >= count || table->used_flags[index] == 0u) continue;
            const Ptr<Object_08B43014_entry> entry = table->entries[index];
            if (entry != 0u) {
                entry->f8 = node;
                node->f4 = entry;
                break;
            }
        }
    }

    // Link with the nearest node above the slot.
    s32 index = slot + 1;
    node->f8 = 0u;
    if (static_cast<u32>(index) < 0x80u) {
        const s32 count = signed_of(table->capacity);
        for (; index != 0x80; ++index) {
            if (index >= count || index < 0 || table->used_flags[index] == 0u) continue;
            const Ptr<Object_08B43014_entry_v2> entry = table->entries[index];
            if (entry != 0u) {
                entry->f4 = node;
                node->f8 = entry;
                break;
            }
        }
    }
    gt_libc_page_heap_heap_unlock(game, word(game, frame.at(0x10u)));
    return id;
}

// Under the lock self + 0x12C, finds the used slot of the table self + 0x454 with the id raw_id (short) and its record. A record
// whose half +0x16 is zero and differs from virtual +0x90 is updated or reported. Returns that half sign-extended, or -1.
GT_FUNCTION(0x08B44528u, Class_08CDA9A0_claim_record_ownership, Word, (Game &game, Ptr<Object_08B08450> self, u32 raw_id)) {
    const u32 id = static_cast<u32>(static_cast<s32>(static_cast<s16>(raw_id)));
    GT_FRAME(0x30u);
    const Ptr<Object_08ACD7F4_1> lock = address_of(self->mutex);
    gt_libc_page_heap_heap_lock(game, lock);
    const Ptr<Object_08B41560_table> table = self + 0x454u;
    const u32 count = table->capacity;
    u32 slot = 0u;
    bool found = false;
    for (u32 index = 0u; index != count; ++index) {
        if (table->used_flags[index] != 0u && table->keys[index] == id) {
            slot = index;
            found = signed_of(index) >= 0;
            break;
        }
    }
    const Ptr<Object_08B44528_entry> entry = found ? u32(table->entries[slot]) : 0u;
    const Ptr<Object_08B44528_record> record = entry != 0u ? Ptr<Object_08B44528_record>(entry->record) : nullptr;
    if (record == 0u) {
        gt_libc_page_heap_heap_unlock(game, lock);
        return 0xFFFFFFFFu;
    }
    const s32 stored = record->stored;
    const u32 current = call_virtual(game, self, 0x90u, {self, slot, count, table}).v0;
    if (stored != signed_of(current) && u16(record->stored) == 0u) {
        if (call_virtual(game, self, 0xA0u, {self}).v0 == 0u) {
            put(game, frame.at(8u), 0u);
            put(game, frame.at(0u), 0u);
            put16(game, frame.at(8u), id);
            put(game, frame.at(4u), 0u);
            send_to_flagged_record(game, self, 7u, frame.at(0u), 0xCu, 1u);
        } else {
            const u32 answer = call_virtual(game, self, 0x90u, {self}).v0;
            const u32 value = static_cast<u32>(static_cast<s32>(static_cast<s16>(answer)));
            record->stored = value;
            send_id_pair_command(game, self, id, value);
        }
    }
    const u32 result = static_cast<u32>(record->stored);
    gt_libc_page_heap_heap_unlock(game, lock);
    return result;
}

// a0 = self, id_word = id (low halfword): when self + 0x38 is empty, 0x08B3FA98(buffer), virtual +0x54(self, id, buffer, 1)
// and, if that answer is not negative, virtual +0x80(self, answer) stored at +0x38. Returns 1 when a handle was stored, else 0.
GT_FUNCTION(0x08B48308u, open_handle_if_empty, Word, (Game &game, Ptr<Object_08B48308> self, u32 id_word)) {
    const u32 id = id_word & 0xFFFFu;
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08B3F7CC, local_0, 0u);
    if (self->handle == 0u) {
        reset_record_2(game, &local_0);
        const u32 status = call_virtual(game, self, 0x54u, {self, id, address_of(local_0), 1u}).v0;
        if (signed_of(status) >= 0) {
            const u32 handle = call_virtual(game, self, 0x80u, {self, status}).v0;
            if (handle != 0u) {
                self->handle = handle;
                return 1u;
            }
        }
    }
    return 0u;
}

} // namespace gt::game

