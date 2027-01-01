// Functions from 08B3C000 on, in address order.
#include "gt/globals/08CDA.hpp"
#include "gt/globals/08D69.hpp"
#include "gt/types/08B3.hpp"
#include "gt/types/08B4.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08B3DF50u, func_08B3DF50, Void, (Game &game, u32 value)) {
    g_08D694F8 = value;
}

GT_FUNCTION(0x08B3DF5Cu, func_08B3DF5C, Void, (Game &game, u32 value)) {
    g_08D694F4 = value;
}

GT_FUNCTION(0x08B3DF68u, func_08B3DF68, Void, (Game &game, u32 value)) {
    g_report_message_hook = value;
}

GT_FUNCTION(0x08B3DF74u, func_08B3DF74, Void, (Game &game, u32 value)) {
    g_build_object_1_hook = value;
}

GT_FUNCTION(0x08B3DF80u, func_08B3DF80, Void, (Game &)) {
}

// 0x08B3DF88 (72 B): calls 0x08B3E0AC(a0, a2, a3), stores a1 at +0x2C and the vtable; v0 = 0x08CDA960.
GT_FUNCTION(0x08B3DF88u, Class_08CDA960_construct, Word, (Game &game, Ptr<Object_08B3DF88> self, u32 value, u32 a2, u32 a3)) {
    GT_FRAME(0x10u);
    Class_08CDA980_construct(game, pointer_cast<Object_08B3DFD0>(self), a2, a3);
    self->f2C = value;
    self->method_table = methods_08CDA960;
    return methods_08CDA960;
}

GT_FUNCTION(0x08B3E018u, func_08B3E018, Word, (Game &game, Ptr<Object_08B3DF88> self)) {
    self->method_table = methods_08CDA960;
    return func_08B3E154(game, pointer_cast<Object_08B3DFD0>(self));
}

GT_FUNCTION(0x08B3E028u, Class_08CDA960_destroy, Word, (Game &game, Ptr<Object_08B3DF88> self)) {
    self->method_table = methods_08CDA960;
    return func_08B3E154(game, pointer_cast<Object_08B3DFD0>(self));
}

GT_FUNCTION(0x08B3E038u, Class_08CDA960_destroy_and_free, Void, (Game &game, Ptr<Object_08B3DF88> self)) {
    self->method_table = methods_08CDA960;
    {
        GT_FRAME(0x10u);
        func_08B3E154(game, pointer_cast<Object_08B3DFD0>(self));
    }
    operator_delete(game, self);
}

// Calls 0x08B36290 on the object at a0 (a1 and a2 unchanged), then sets its vtable to 0x08CDA980 and stores a1 at +0x20,
// a2 at +0x24 and 0 at +0x28. v0 = 0x08CDA980.
GT_FUNCTION(0x08B3E0ACu, Class_08CDA980_construct, Void, (Game &game, Ptr<Object_08B3DFD0> self, u32 first, u32 second)) {
    GT_FRAME(0x10u);
    {
        gt_libc_sink_init(game, pointer_cast<Object_08B36290>(self));
    }
    self->method_table = methods_08CDA980;
    self->f20 = first;
    self->f24 = second;
    self->f28 = 0u;
}

// 0x08B3E100 (a0 = object, a1/a2 = the two stored members): 0x08B36290, vtable at +0, members at +0x20/+0x24,
// +0x28 = 0. v0 = the vtable constant.
GT_FUNCTION(0x08B3E100u, Class_08CDA980_construct_2, Word, (Game &game, Ptr<Object_08B3DFD0> self, u32 first, u32 second)) {
    GT_FRAME(0x10u);
    gt_libc_sink_init(game, pointer_cast<Object_08B36290>(self));
    self->method_table = methods_08CDA980;
    self->f20 = first;
    self->f24 = second;
    self->f28 = 0u;
    return methods_08CDA980;
}

GT_FUNCTION(0x08B3E154u, func_08B3E154, Word, (Game &game, Ptr<Object_08B3DFD0> self)) {
    self->method_table = methods_08CDA980;
    return gt_libc_sink_destroy(game, address_of(self->method_table));
}

GT_FUNCTION(0x08B3E164u, Class_08CDA980_destroy, Word, (Game &game, Ptr<Object_08B3DFD0> self)) {
    self->method_table = methods_08CDA980;
    return gt_libc_sink_destroy(game, address_of(self->method_table));
}

GT_FUNCTION(0x08B3E174u, Class_08CDA980_destroy_and_free, Void, (Game &game, Ptr<Object_08B3DFD0> self)) {
    self->method_table = methods_08CDA980;
    {
        GT_FRAME(0x10u);
        gt_libc_sink_destroy(game, address_of(self->method_table));
    }
    operator_delete(game, self);
}

// func_08ACA3D4 with other constants:
GT_FUNCTION(0x08B3E274u, func_08B3E274, Word, (Game &game, Ptr<Object_08B3DFD0> self)) {
    self->f28 = 0u;
    return 0u;
}

GT_FUNCTION(0x08B3E304u, func_08B3E304, Word, (Game &game, Ptr<Object_08B3E280> object)) {
    return init_object_with_1000(game, object);
}

// A thunk to 0x08B3E280.
GT_FUNCTION(0x08B3E30Cu, reset_fields_3, Void, (Game &game, Ptr<Object_08B3E280> object)) {
    init_object_with_1000(game, object);
}

// Tail-calls free_block_3 with (word +0x5C, word +0x58) when +0x58 is set (called first), then with (+0x5C, +4).
// Without +4, the result is 0.
GT_FUNCTION(0x08B3E5A4u, free_owned_blocks, Void, (Game &game, Ptr<Object_08B3E5A4> self)) {
    {
        GT_FRAME(0x10u);
        const u32 p58 = self->f58;
        if (p58 != 0u) free_block_3(game, self->f5C, p58);
    }
    const u32 p4 = self->f4;
    if (p4 == 0u) {
        return;
    }
    free_block_3(game, self->f5C, p4);
}

GT_FUNCTION(0x08B3E64Cu, func_08B3E64C, Void, (Game &game, Ptr<Object_08B3E280> self, u32 value_2c, u32 value_30, u32 value_54)) {
    self->f54 = value_54;
    self->f2C = value_2c;
    self->f30 = value_30;
}

GT_FUNCTION(0x08B3E70Cu, func_08B3E70C, Void, (Game &)) {
}

GT_FUNCTION(0x08B3E714u, reset_command_request, Void, (Game &game, Ptr<Object_08B3E714> self)) {
    self->f14 = 0u;
    self->f0 = 0u;
    self->f4 = 0u;
    self->f8 = 0u;
    self->f9 = 0u;
    self->fC = 0u;
    self->f10 = 0u;
}

GT_FUNCTION(0x08B3E734u, func_08B3E734, Void, (Game &game, Ptr<Object_08B3E714> self)) {
    reset_command_request(game, self);
}

GT_FUNCTION(0x08B3E73Cu, func_08B3E73C, Void, (Game &game, Ptr<Object_08B3E714> self)) {
    reset_command_request(game, self);
}

GT_FUNCTION(0x08B3E744u, copy_fields_clear_flags, Void, (Game &game, Ptr<Object_08B3E744> dst, Ptr<Object_08B3E744_1> src)) {
    const u32 field14 = src->f14;
    const u32 field0 = src->key;
    const u32 field4 = src->f4;
    const u32 fieldC = src->fC;
    const u32 field10 = src->f10;
    dst->f14 = field14;
    dst->f0 = field0;
    dst->f4 = field4;
    dst->fC = fieldC;
    dst->f10 = field10;
    dst->f8 = 0u;
    dst->f9 = 0u;
}

GT_FUNCTION(0x08B3E778u, func_08B3E778, Void, (Game &game, Ptr<Object_08B3E778> self, u32 name, u32 second_name, Ptr<Object_088EAA34> object)) {
    self->f14 = object;
    self->fC = name;
    self->second_name = second_name;
}

// Copies a 0x12-byte record a1 -> a0 (halfwords at 0 and 2 and 0x10, bytes at 4 and 5, words at 8 and 0xC), calls 0x08B3F7CC
// on the records past their first 0x12 bytes (a2 and a3 are the two bytes), then copies a1's words at 0x28..0x4C to a0.
// Returns v0 / v1 = a1's words at 0x48 / 0x4C.
GT_FUNCTION(0x08B3E7FCu, copy_record_fields, Void, (Game &game, Ptr<Object_08B3E788> dst, Ptr<Object_08B3E7FC_1> src)) {
    GT_FRAME(0x10u);
    const u32 head0 = src->f0;
    const u32 head2 = src->f2;
    const u32 byte4 = src->f4;
    const u32 byte5 = src->f5;
    const u32 word8 = src->f8;
    const u32 wordC = src->fC;
    const u32 half10 = src->f10;
    dst->id = head0;
    dst->f2 = head2;
    dst->f4 = byte4;
    dst->f5 = byte5;
    dst->f8 = word8;
    dst->fC = wordC;
    dst->f10 = half10;
    copy_record_4(game, address_of(dst->record), address_of(src->record));
    const u32 word48 = src->f48;
    const u32 word4C = src->f4C;
    const u32 word30 = word(game, src + 0x30u);
    const u32 word34 = word(game, src + 0x34u);
    const u32 word38 = src->f38;
    const u32 word3C = src->f3C;
    const u32 word40 = src->f40;
    const u32 word44 = src->f44;
    const u32 word28 = word(game, src + 0x28u);
    dst->version_low = word48;
    dst->version_high = word4C;
    put(game, dst + 0x28u, word28);
    put(game, dst + 0x30u, word30);
    dst->f34 = word34;
    dst->stamp_low = word38;
    dst->stamp_high = word3C;
    dst->f40 = word40;
    dst->f44 = word44;
}

GT_FUNCTION(0x08B3E8F8u, func_08B3E8F8, Word, (Game &game, Ptr<Object_08B3E8B4> object)) {
    return clear_both_blocks(game, object);
}

GT_FUNCTION(0x08B3E900u, func_08B3E900, Void, (Game &game, Ptr<Object_08B3E8B4> object)) {
    clear_both_blocks(game, object);
}

// A small ring of 8-byte entries: the count at +0x640 wraps to 0 once it reaches 100, the entry (magnitude, value) goes at
// +0x644 index*8 and the count at +0x644 grows while it is below 100; then tail call 0x08B3E908 with (this, index, magnitude, value).
GT_FUNCTION(0x08B3EA3Cu, add_entry_and_sort, Void, (Game &game, Ptr<Object_08B3E908> self, u32, u32 magnitude, u32 value)) {
    u32 index = self->insert_index;
    if (static_cast<s32>(index) >= 0x64) {
        self->insert_index = 0u;
        index = 0u;
    }
    const u32 count = self->entry_count;
    const Ptr<Object_08B3EA3C_entry> entry = address_of(self->entries[index]);
    const u32 next_index = index + 1u;
    const bool room = static_cast<s32>(count) < 0x64;
    entry->magnitude = magnitude;
    entry->f4 = value;
    self->insert_index = next_index;
    if (room) self->entry_count = count + 1u;
    sort_entries_descending(game, self);
}

// Calls func_08B3E73C on 32 consecutive 0x18-byte records from this, then tail-calls clear_all_entries with this.
GT_FUNCTION(0x08B3EB30u, reset_all_slots, Void, (Game &game, Ptr<Object_08B3E714> base)) {
    {
        GT_FRAME(0x10u);
        Ptr<Object_08B3E714> record = base;
        for (u32 i = 0x20u; i != 0u; --i) {
            func_08B3E73C(game, record);
            ++record;
        }
    }
    clear_all_entries(game, base);
}

// reset_all_slots_2(this): func_08B3E73C(p) for 32 slots of 0x18 bytes from this, then a tail call of clear_all_entries(this).
GT_FUNCTION(0x08B3EB80u, reset_all_slots_2, Void, (Game &game, Ptr<Object_08B3E714> self)) {
    Ptr<Object_08B3E714> p = self + 0u;
    {
        GT_FRAME(0x10u);
        for (u32 i = 0; i < 32u; ++i) {
            func_08B3E73C(game, p);
            ++p;
        }
    }
    clear_all_entries(game, self);
}

GT_FUNCTION(0x08B3EBF4u, func_08B3EBF4, Word, (Game &game, Ptr<Object_08B3EBF4> self)) {
    return self->used_count;
}

// Runs the routine on one of 32 24-byte entries; says whether the index was valid.
GT_FUNCTION(0x08B3ED48u, clear_entry_at_index, Word, (Game &game, Ptr<Object_08B3E714> entries, u32 index)) {
    const Ptr<Object_08B3E714> entry = entries + index * 0x18u;
    GT_FRAME(0x10u);
    if (index < 0x20u) {
        reset_command_request(game, entry);
        return 1u;
    }
    return 0u;
}

// Looks up the first free slot of the 32-entry table at a0 (0x18-byte entries, the word at +0 zero when free). The key
// word at src must be nonzero and below 0x4FD; otherwise, or when slot 31 is the free one, returns -1. Else calls 08B3E744
// on the entry at a0 + 0x18 * slot (a full table uses slot 32) and returns the slot.
GT_FUNCTION(0x08B3ED84u, add_entry_to_free_slot, Word, (Game &game, Ptr<Object_08B3E744> table, Ptr<Object_08B3E744_1> src)) {
    const u32 key = src->key;
    if (key == 0u || key >= 0x4FDu) {
        return 0xFFFFFFFFu;
    }
    u32 slot = 0u;
    while (slot < 0x20u && table[slot].f0 != 0u) ++slot;
    if (slot == 0x1Fu) {
        return 0xFFFFFFFFu;
    }
    GT_FRAME(0x10u);
    copy_fields_clear_flags(game, table + 0x18u * slot, src);
    return slot;
}

GT_FUNCTION(0x08B3EE18u, find_flagged_entry_by_key, Word, (Game &game, Ptr<Object_08B3EBF4> self, u32 wanted)) {
    const u32 count = self->count;
    if (count == 0u) return 0u;
    u32 flag_at = self;
    u32 entry_at = self;
    u32 index = 0u;
    for (;;) {
        const u32 flag = u8_at(game, flag_at + 0x20u);
        flag_at += 1u;
        if (flag != 0u && word(game, entry_at + 0x10u) == wanted) {
            if (static_cast<s32>(index) >= 0) {
                const Ptr<u32> pointer = address_of(self->slots[index].node->payload);
                return pointer != 0u ? u32(*pointer) : 0u;
            }
            return 0u;
        }
        index += 1u;
        entry_at += 4u;
        if (index == count) {
            return 0u;
        }
    }
}

GT_FUNCTION(0x08B3EE8Cu, func_08B3EE8C, Word, (Game &game, Ptr<Object_08B3EBF4> self, u32 wanted)) {
    return find_flagged_entry_by_key(game, self, wanted);
}

// Finds a node of a table: the first nonzero byte at +0x20 .. +0x20 + count - 1 (index i) selects the list head word(self + 4 * i).
// Walks that list (entries hold the object at +0, the next entry at +8) for an object whose words at +0x38 and +0x3C are a2 and a3.
// Returns the object (v0 = v1), or 0 when there is no such byte, no head or no match.
GT_FUNCTION(0x08B3F098u, find_element_by_word_pair, Word, (Game &game, Ptr<Object_08B3EBF4> self, u32, u32 wanted_first, u32 wanted_second)) {
    const u32 count = self->count;
    Ptr<Object_08B42618_1> result = 0u;
    if (count != 0u) {
        u32 index = 0u;
        bool found = self->flags.f0[0u] != 0u;
        if (!found) {
            u32 probe = 0u;
            for (;;) {
                probe += 1u;
                if (count == probe) break;
                if (u8_at(game, self + 0x20u + probe) != 0u) { found = true; index = probe; break; }
            }
        }
        if (found && static_cast<s32>(index) >= 0) {
            Ptr<Object_08B3F098_entry> entry = pointer_cast<Object_08B3F098_entry>(self->slots[index].node);
            if (entry != 0u) {
                Ptr<Object_08B42618_1> object = entry->f0;
                for (;;) {
                    if (object->f38 == wanted_first && object->f3C == wanted_second) {
                        result = object;
                        break;
                    }
                    entry = entry->next;
                    if (entry == 0u) break;
                    object = entry->f0;
                }
            }
        }
    }
    return result;
}

// Looks the element `key` belongs to up in the table at self: the count at +0x24 bounds the scan of the presence bytes at
// +0x20, the first set one selects the bucket at self + 4*index, whose chain nodes keep the element at +0 and the next node
// at +8; the element matches when its +8 word is `key`. v0 = the element, or 0 when the table or the chain has none.
GT_FUNCTION(0x08B3F210u, find_element_by_primary_key, Word, (Game &game, Ptr<Object_08B3EBF4> self, u32 key)) {
    const u32 count = self->count;
    if (count == 0u) {
        return 0u;
    }
    u32 index = 0u;
    if (self->flags.f0[0u] == 0u) {
        for (;;) {
            ++index;
            if (index == count) {
                return 0u;
            }
            if (self->flags.f0[index] != 0u) break;
        }
        if (static_cast<s32>(index) < 0) {
            return 0u;
        }
    }
    Ptr<Object_08B3F210_node> node = pointer_cast<Object_08B3F210_node>(self->slots[index].node);
    while (node != 0u) {
        const Ptr<Object_08B42618_1> element = node->element;
        if (element->next == key) {
            return element;
        }
        node = node->next;
    }
    return 0u;
}

// Same bucket scan as the lookup beside it (count at +0x24, presence bytes at +0x20, bucket at self + 4*index, chain nodes
// with the element at +0 and the next node at +8), but the first element whose +4 byte is set is returned, whatever a1
// holds. v0 = that element, or 0.
GT_FUNCTION(0x08B3F2B8u, find_first_flagged_element, Word, (Game &game, Ptr<Object_08B3EBF4> self)) {
    const u32 count = self->count;
    if (count == 0u) {
        return 0u;
    }
    u32 index = 0u;
    if (self->flags.f0[0u] == 0u) {
        for (;;) {
            ++index;
            if (index == count) {
                return 0u;
            }
            if (self->flags.f0[index] != 0u) break;
        }
        if (static_cast<s32>(index) < 0) {
            return 0u;
        }
    }
    Ptr<Object_08B3F2B8_node> node = pointer_cast<Object_08B3F2B8_node>(self->slots[index].node);
    while (node != 0u) {
        const Ptr<Object_08B3F2B8_result> element = node->f0;
        if (element->f4 != 0u) {
            return element;
        }
        node = node->next;
    }
    return 0u;
}

// 0x08B3F360 (a0 = an object): v0 = the first word whose flag byte is set, the flags running from a0 + 0x20 for the count at a0 + 0x24; 0 when
// there is none or the count is zero.
GT_FUNCTION(0x08B3F360u, get_first_occupied_head, Word, (Game &game, Ptr<Object_08B3EBF4> object)) {
    const u32 count = object->count;
    for (u32 index = 0u; index < count; ++index) {
        if (object->flags.f0[index] != 0u) {
            return object->slots[index].node;
        }
    }
    return 0u;
}

GT_FUNCTION(0x08B3F3C8u, func_08B3F3C8, Word, (Game &game, Ptr<Object_08B3EBF4> object)) {
    return get_first_occupied_head(game, object);
}

// Gives the greatest 16-bit id (plus one) held by the elements of the first occupied bucket of the table at self: state at
// +0x28 must not be 4, the count at +0x24 bounds the scan of the presence bytes at +0x20, the bucket at self + 4*index
// starts a chain of nodes (element at +0, next at +8) and each element's +0 halfword is its id (unsigned, as `lhu`).
// v0 = the id plus one, or -1 when the state, the table or the bucket gives nothing.
GT_FUNCTION(0x08B3F3D0u, get_next_free_id, Word, (Game &game, Ptr<Object_08B3EBF4> self)) {
    if (self->used_count == 4u) {
        return 0xFFFFFFFFu;
    }
    const u32 count = self->count;
    if (count == 0u) {
        return 0xFFFFFFFFu;
    }
    u32 index = 0u;
    if (self->flags.f0[0u] == 0u) {
        for (;;) {
            ++index;
            if (index == count) {
                return 0xFFFFFFFFu;
            }
            if (self->flags.f0[index] != 0u) break;
        }
        if (static_cast<s32>(index) < 0) {
            return 0xFFFFFFFFu;
        }
    }
    Ptr<Object_08B3F3D0_node> node = pointer_cast<Object_08B3F3D0_node>(self->slots[index].node);
    s32 greatest = -1;
    while (node != 0u) {
        const Ptr<u16> element = node->element;
        node = node->next;
        const s32 id = static_cast<s32>(*element);
        if (id > greatest) greatest = id;
    }
    return greatest >= 0 ? static_cast<u32>(greatest + 1) : 0xFFFFFFFFu;
}

// 0x08B3F4A4: 0x08B3FA98(this + 0x12); then tail call 0x08B3E788(this).
GT_FUNCTION(0x08B3F4A4u, reset_both_records_2, Word, (Game &game, Ptr<Object_08B3E788> self)) {
    GT_FRAME(0x10u);
    reset_record_2(game, address_of(self->record));
    frame.close();
    return reset_record_3(game, self);
}

GT_FUNCTION(0x08B3F7A8u, func_08B3F7A8, Word, (Game &game, Ptr<Object_08B3F7A8> self)) {
    self->f1 = static_cast<u8>(2u);
    return 2u;
}

GT_FUNCTION(0x08B3F7B4u, func_08B3F7B4, Void, (Game &game, Ptr<Object_08B3F7B4> self, u32 packed_value)) {
    self->f6 = (packed_value >> 16);
    self->packed_value_low = packed_value;
}

GT_FUNCTION(0x08B3F7C4u, func_08B3F7C4, Void, (Game &)) {
}

GT_FUNCTION(0x08B3F838u, clear_record_words_and_bytes, Void, (Game &game, Ptr<u8> self)) {
    self[16u] = 0u;
    for (u32 offset = 0u; offset < 0x10u; offset += 2u) put16(game, self + offset, 0u);
    for (u32 offset = 0x11u; offset < 0x16u; ++offset) self[offset] = 0u;
}

GT_FUNCTION(0x08B3F878u, func_08B3F878, Void, (Game &)) {
}

GT_FUNCTION(0x08B3F880u, func_08B3F880, Word, (Game &, u32 first)) {
    return first;
}

GT_FUNCTION(0x08B3F888u, func_08B3F888, Word, (Game &, u32 first)) {
    return first;
}

GT_FUNCTION(0x08B3F890u, func_08B3F890, Word, (Game &, u32 first)) {
    return first;
}

GT_FUNCTION(0x08B3F898u, func_08B3F898, Word, (Game &, u32 first)) {
    return first;
}

GT_FUNCTION(0x08B3F8A0u, func_08B3F8A0, Word, (Game &, u32 self)) {
    return self + 16u;
}

GT_FUNCTION(0x08B3F8A8u, func_08B3F8A8, Word, (Game &, u32 self)) {
    return self + 16u;
}

// 0x08B3F8C0: copies six bytes from source to self+0x10 (the first four as one little-endian word);
// v0 = the sixth byte, v1 = the fifth.
GT_FUNCTION(0x08B3F8C0u, set_six_byte_key, Void, (Game &game, Ptr<Object_08B3F7CC> object, Ptr<Object_08838DA8_1> source)) {
    const Ptr<Object_08838DA8_1> dest = object + 0x10u;
    const u32 first = static_cast<u32>(u8_at(game, source)) | (u8_at(game, source + 1u) << 8) | (u8_at(game, source + 2u) << 16) |
                      (u8_at(game, source + 3u) << 24);
    for (unsigned i = 0u; i < 4u; ++i) put8(game, dest + i, first >> (8u * i));
    const u32 fifth = source->fifth_key_byte;
    const u32 sixth = source->sixth_key_byte;
    dest->fifth_key_byte = fifth;
    dest->sixth_key_byte = sixth;
}

// set_six_byte_key with other constants:
GT_FUNCTION(0x08B3F8E8u, set_six_byte_key_2, Word, (Game &game, Ptr<Object_08B3F8E8> self, Ptr<Object_08B3F8E8_1> source)) {
    const Ptr<u8> dest = address_of(self->key);
    const u32 first = static_cast<u32>(source->key_byte_0) | (u32(source->key_byte_1) << 8) | (u32(source->key_byte_2) << 16) |
                      (u32(source->key_byte_3) << 24);
    for (unsigned i = 0u; i < 4u; ++i) dest[i] = first >> (8u * i);
    const u32 fifth = source->key_byte_4;
    const u32 sixth = source->key_byte_5;
    dest[4u] = fifth;
    dest[5u] = sixth;
    return sixth;
}

GT_FUNCTION(0x08B3F964u, has_matching_key, Word, (Game &game, Ptr<Object_08B3F7CC> self, Ptr<Object_08B3F964_1> object)) {
    const Ptr<Object_08838DA8_1> field_address = address_of(object->key);
    {
                     GT_FRAME(0x10u);
                     {
                         const u32 result = is_key_equal_2(game, self, field_address);
                         return result;
                     }
                 }
}

// hBinaryWriter_writeUShort with other constants:
GT_FUNCTION(0x08B3FA4Cu, func_08B3FA4C, Void, (Game &game, u32 self, u32 a1)) {
    func_08B3FA3C(game, self, a1 & 0xFFFFu);
}

GT_FUNCTION(0x08B3FA64u, func_08B3FA64, Word, (Game &game, u32 self)) {
    return func_08B3FA54(game, self);
}

// func_XXXXXXXX (call_then_tail_const): see call_then_tail_const (callee, constant, target).
GT_FUNCTION(0x08B3FA98u, reset_record_2, Void, (Game &game, Ptr<Object_08B3F7CC> self)) {
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08B3F838u, {self});
    }
    func_08B3F7A8(game, pointer_cast<Object_08B3F7A8>(self));
}

// The wanted key is the low halfword of `key` with its two bytes swapped; the lookup is is_matching_reset_key. The answer is 1 when it finds something and the
// halfword at +2 of `table` equals the swapped key, else 0.
GT_FUNCTION(0x08B3FB28u, check_swapped_reset_key, Word, (Game &game, Ptr<Object_08B3F7CC> table, u32 enabled, u32 key, u32 extra_1, u32 extra_2, u32 extra_3, u32 extra_4, u32 extra_5)) {
    const u32 swapped_key = ((key & 0xFFu) << 8) | ((key >> 8) & 0xFFu);
    GT_FRAME(0x10u);
    const u32 found = is_matching_reset_key(game, table, enabled, key, extra_1, extra_2, extra_3, extra_4, extra_5);
    u32 result = 0u;
    if (found != 0u && static_cast<u32>(table->key) == swapped_key) result = 1u;
    return result;
}

// 0x08B3FB80 and 0x08B3FBF0: call(value, source), then copy 16 bytes from source to value (unaligned words). Same code, two addresses.
GT_FUNCTION(0x08B3FB80u, copy_sixteen_bytes, Word, (Game &game, Ptr<Object_08B3FB80> value, Ptr<Object_08B3FB80_1> source)) {
    GT_FRAME(0x10u);
    {
        const Ptr<Object_08B3FB80> dst = value;
        const Ptr<Object_08B3FB80_1> src = source;
        clear_record_words_and_bytes(game, pointer_cast<u8>(dst));
        const u32 w0 = unaligned_word(game, src + 0x0u);
        const u32 w1 = unaligned_word(game, src + 0x4u);
        const u32 w2 = unaligned_word(game, src + 0x8u);
        const u32 w3 = unaligned_word(game, src + 0xCu);
        put_unaligned(game, dst + 0x0u, w0);
        put_unaligned(game, dst + 0x4u, w1);
        put_unaligned(game, dst + 0x8u, w2);
        put_unaligned(game, dst + 0xCu, w3);
        return w0;
    }
}

GT_FUNCTION(0x08B3FBF0u, copy_sixteen_bytes_2, Word, (Game &game, Ptr<Object_08B3FBF0> value, Ptr<Object_08B3FBF0_1> source)) {
    GT_FRAME(0x10u);
    {
        const Ptr<Object_08B3FBF0> dst = value;
        const Ptr<Object_08B3FBF0_1> src = source;
        clear_record_words_and_bytes(game, pointer_cast<u8>(dst));
        const u32 w0 = unaligned_word(game, src + 0x0u);
        const u32 w1 = unaligned_word(game, src + 0x4u);
        const u32 w2 = unaligned_word(game, src + 0x8u);
        const u32 w3 = unaligned_word(game, src + 0xCu);
        put_unaligned(game, dst + 0x0u, w0);
        put_unaligned(game, dst + 0x4u, w1);
        put_unaligned(game, dst + 0x8u, w2);
        put_unaligned(game, dst + 0xCu, w3);
        return w0;
    }
}

// 0x08B3FC60, 0x08B3FCD0, 0x08B3FD40, 0x08B3FDB0: call(value, source), then copy 16 bytes from source to value as eight halfwords.
GT_FUNCTION(0x08B3FC60u, func_08B3FC60, Word, (Game &game, Ptr<Object_08B3FC60> value, Ptr<u16> source)) {
    GT_FRAME(0x10u);
    {
        const Ptr<Object_08B3FC60> dst = value;
        const Ptr<u16> src = source;
        clear_record_words_and_bytes(game, pointer_cast<u8>(dst));
        u16 halves[8];
        for (u32 i = 0; i < 8u; ++i) halves[i] = static_cast<u16>(src[i]);
        for (u32 i = 0; i < 8u; ++i) dst->halves[i] = halves[i];
        return halves[7];
    }
}

GT_FUNCTION(0x08B3FCD0u, func_08B3FCD0, Word, (Game &game, Ptr<Object_08B3FCD0> value, Ptr<u16> source)) {
    GT_FRAME(0x10u);
    {
        const Ptr<Object_08B3FCD0> dst = value;
        const Ptr<u16> src = source;
        clear_record_words_and_bytes(game, pointer_cast<u8>(dst));
        u16 halves[8];
        for (u32 i = 0; i < 8u; ++i) halves[i] = static_cast<u16>(src[i]);
        for (u32 i = 0; i < 8u; ++i) dst->halves[i] = halves[i];
        return halves[7];
    }
}

GT_FUNCTION(0x08B3FD40u, func_08B3FD40, Word, (Game &game, Ptr<Object_08B3FD40> value, Ptr<u16> source)) {
    GT_FRAME(0x10u);
    {
        const Ptr<Object_08B3FD40> dst = value;
        const Ptr<u16> src = source;
        clear_record_words_and_bytes(game, pointer_cast<u8>(dst));
        u16 halves[8];
        for (u32 i = 0; i < 8u; ++i) halves[i] = static_cast<u16>(src[i]);
        for (u32 i = 0; i < 8u; ++i) dst->halves[i] = halves[i];
        return halves[7];
    }
}

GT_FUNCTION(0x08B3FDB0u, func_08B3FDB0, Word, (Game &game, Ptr<Object_08B3FDB0> value, Ptr<u16> source)) {
    GT_FRAME(0x10u);
    {
        const Ptr<Object_08B3FDB0> dst = value;
        const Ptr<u16> src = source;
        clear_record_words_and_bytes(game, pointer_cast<u8>(dst));
        u16 halves[8];
        for (u32 i = 0; i < 8u; ++i) halves[i] = static_cast<u16>(src[i]);
        for (u32 i = 0; i < 8u; ++i) dst->halves[i] = halves[i];
        return halves[7];
    }
}

// 0x08B3FEA8: 0x08B3F838(this); then tail call 0x08B3F7A8(this, 2).
GT_FUNCTION(0x08B3FEA8u, func_08B3FEA8, Word, (Game &game, Ptr<u8> self)) {
    GT_FRAME(0x10u);
    clear_record_words_and_bytes(game, self);
    frame.close();
    return func_08B3F7A8(game, pointer_cast<Object_08B3F7A8>(self));
}

// 0x08B3FED4: same as 0x08B3FEA8.
GT_FUNCTION(0x08B3FED4u, func_08B3FED4, Word, (Game &game, Ptr<u8> self)) {
    GT_FRAME(0x10u);
    clear_record_words_and_bytes(game, self);
    frame.close();
    return func_08B3F7A8(game, pointer_cast<Object_08B3F7A8>(self));
}

// 0x08B3FF00 (68 B): forwards to 0x08B3F838, then 0x08B3FA3C(a0, count_word & 0xFFFF), then tail-calls 0x08B3F7A8(a0, 2).
GT_FUNCTION(0x08B3FF00u, func_08B3FF00, Word, (Game &game, Ptr<u8> self, u32, u32 count_word)) {
    GT_FRAME(0x10u);
    const u32 count = count_word & 0xFFFFu;
    clear_record_words_and_bytes(game, self);
    func_08B3FA3C(game, pointer_cast<Object_08B3FA3C>(self), count);
    frame.close();
    return func_08B3F7A8(game, pointer_cast<Object_08B3F7A8>(self));
}

GT_FUNCTION(0x08B3FF88u, func_08B3FF88, Word, (Game &game, Ptr<Object_08B3F7CC> target, Ptr<Object_08B3F7CC> source)) {
    return copy_record_4(game, target, source);
}

GT_FUNCTION(0x08B3FF90u, func_08B3FF90, Void, (Game &game, Ptr<Object_08B3F7CC> target, Ptr<Object_08B3F7CC> source)) {
    copy_record_4(game, target, source);
}

// A voice with a copy of its data (or zeros, without data) and a second block of the same size with zeros. The last four
// arguments come in the stack of the caller.
GT_FUNCTION(0x08B3E314u, func_08B3E314, Void, (Game &game, Ptr<Object_08B3E280> self, u32 voice_id, u32 name, u32 data, u32 size, u32 x, u32 a6, u32 a7)) {
    GT_FRAME(0x40u);
    const u32 channel_key = u16_at(game, frame.at(0x40u)), a9 = u8_at(game, frame.at(0x44u));
    const u32 voice_group = u16_at(game, frame.at(0x48u)), heap = word(game, frame.at(0x4Cu));
    init_object_with_1000(game, self);
    self->voice_id = voice_id;
    self->f8 = a9;
    self->size = size;
    self->block = allocate_aligned_block_3(game, heap, size, 0x10u);
    if (data != 0u) {
        gt_libc_memcpy(game, self->block, data, self->size);
    } else {
        gt_libc_memset(game, pointer_cast<u8>(self->block), 0u, self->size);
    }
    self->x = x;
    self->f14 = a6;
    self->channel_key = channel_key;
    self->f15 = a7;
    self->voice_group = voice_group;
    self->f58 = allocate_aligned_block_3(game, heap, self->size, 0x10u);
    gt_libc_memset(game, self->f58, 0u, self->size);
    if (name != 0u) libc_strncpy(game, self + 0x34u, name, 0x20u);
    self->heap = heap;
}

} // namespace gt::game
