// Structured rewrites of functions from 0885D5B0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0885.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/0891.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Counts how many of the two flag bytes at object+0x40 are exactly 1.
GT_FUNCTION(0x0885D5B0u, count_flagged_entries, Word, (Game &game, Ptr<Object_0885D4CC> object)) {
    u32 set = 0u;
    for (u32 i = 0u; i < 2u; ++i) {
        if (object->flags[i] == 1u) ++set;
    }
    return set;
}

// For both entries of the object: a flagged entry (byte at +0x40+i) whose word at +0x44+4i is not -1 gets -1 and loses the flag.
// Then the two words at +0x118 become -1.
GT_FUNCTION(0x0885DA18u, clear_flagged_entries, Void, (Game &game, Ptr<Object_0885D478> object)) {
    for (u32 i = 0u; i < 2u; ++i) {
        const Ptr<u8> flag = object + 0x40u + i;
        const Ptr<u32> slot = address_of(object->slot_ids[i]);
        if (*flag != 0u && *slot != 0xFFFFFFFFu) {
            *slot = 0xFFFFFFFFu;
            *flag = 0u;
        }
    }
    for (u32 i = 0u; i < 2u; ++i) object->f118[i] = 0xFFFFFFFFu;
}

// Gets the entry for the key pair (a2, a3) among eight 0x18-byte entries at owner+0x3E90: the one holding it, else the one with
// the largest positive s16 at +0xA, else the last one not below the running minimum. Keys it, clears its fields, returns it.
GT_FUNCTION(0x0885DDD8u, find_or_reuse_entry, Word, (Game &game, Ptr<Object_0885DDD8> owner, u32, u32 key_low, u32 key_high)) {
    const u32 table = owner + 0x3E90u;
    Ptr<Object_0885DDD8_result> target = 0u;
    Ptr<Object_0885DDD8_result> fallback = 0u;
    s32 highest = 0;
    s32 lowest = 0;
    bool reused = false;
    for (u32 offset = 0u; offset != 0xC0u; offset += 0x18u) {
        const Ptr<Object_0885DDD8_result> entry = table + offset;
        if (entry->key_low == key_low && entry->key_high == key_high) {
            target = entry;
            reused = false;
            break;
        }
        const s32 age = entry->age;
        if (highest < age) {
            target = entry;
            highest = age;
            reused = true;
        } else if (age >= lowest) {
            fallback = entry;
            lowest = age;
        }
    }
    if (target == 0u) {
        target = fallback;
        reused = true;
    }
    target->key_low = key_low;
    target->key_high = key_high;
    target->age = 0u;
    if (reused) {
        target->f10 = 0u;
        target->f12 = 0u;
        target->fC = 0u;
    }
    return target;
}

// Sets the byte at self+0x3E8C+index to 1.
GT_FUNCTION(0x0885DFE4u, func_0885DFE4, Void, (Game &game, Ptr<Object_0885DD70> self, u32 index)) {
    self->slot_flags[index] = 1u;
}

// Forwards its second and third arguments to 0x08891124.
GT_FUNCTION(0x0885E144u, is_replay_data_valid_2, Word, (Game &game, u32, u32 record, u32)) {
    GT_FRAME(0x10u);
    return is_replay_data_valid(game, record);
}

// Tail call of 0x088912CC with the second and third arguments.
GT_FUNCTION(0x0885E164u, func_0885E164, Void, (Game &game, u32, Ptr<Object_0885E164_1> table, u32)) {
    func_088912CC(game, table);
}

// Tail call of 0x0885E360 with (1, 0xFFFF).
GT_FUNCTION(0x0885E3E4u, func_0885E3E4, Word, (Game &game)) {
    return register_or_destroy_script_bindings(game, 1u, 0xFFFFu);
}

// Tail call of 0x0885E360 with (0, 0xFFFF).
GT_FUNCTION(0x0885E3F0u, func_0885E3F0, Word, (Game &game)) {
    return register_or_destroy_script_bindings(game, 0u, 0xFFFFu);
}

// Address of byte 6 of record index (0x50 bytes each, from +0x4120 of the block self points to), or 0 when its byte +0x17 is 0.
GT_FUNCTION(0x0885E524u, get_flagged_record_byte, Word, (Game &game, Ptr<Object_0885E524> self, u32 index)) {
    const Ptr<Object_0885E524_record> record = address_of(self->record_table->f4120[index]);
    return record->is_flagged != 0u ? record + 6u : 0u;
}

// Address of record index (0x50 bytes each, from +0x4120 of the block self points to), or 0 when its byte +0x17 is 0.
GT_FUNCTION(0x0885E54Cu, get_record, Word, (Game &game, Ptr<Object_0885E54C> self, u32 index)) {
    const Ptr<Object_0885E54C_record> record = address_of(self->f0->f4120[index]);
    return record->is_present != 0u ? record.address : 0u;
}

// The word at +0x24 of record index (0x50 bytes each, from +0x4120 of the block self points to).
GT_FUNCTION(0x0885E5A0u, get_record_word, Word, (Game &game, Ptr<Object_0885E5A0> self, u32 index)) {
    const Ptr<Object_0885E5A0_record> record = address_of(self->record_table->f4120[index]);
    return record->record_word;
}

// Tail call of 0x08917848 on the member at +0x5CC of the block self points to, with 0.
GT_FUNCTION(0x0885E6D0u, func_0885E6D0, Word, (Game &game, Ptr<Object_0885E6D0> self)) {
    return Class_08CC58E0_get_indexed_element_value(game, address_of(self->f0->f5CC), 0u);
}

} // namespace gt::game
