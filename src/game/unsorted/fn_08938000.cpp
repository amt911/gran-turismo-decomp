// Functions from 08938000 on, in address order.
#include "gt/globals/08CC6.hpp"
#include "gt/globals/08CDD.hpp"
#include "gt/globals/08CF2.hpp"
#include "gt/types/088A.hpp"
#include "gt/types/0893.hpp"
#include "gt/types/0894.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/0894.hpp"
#include "gt/functions/0895.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

// 0x08938088 (a0 = a directory, a1 = the text, middle_index = an index shifted by 3, a3 = a length - 1): the directory's word
// at +4 gives the table (its count at +4, its entries at +0x10): entry = table + 0x10 + count*8 + table[index*2].
// A length that matches a3 hands (text, entry + 2, length) to 0x08B36170 in a tail call, otherwise v0 = a3 - length.
GT_FUNCTION(0x08938088u, compare_entry_text, Word, (Game &game, Ptr<Object_08937DE8> self, Ptr<Object_08838DA8_1> text, u32 middle_index, u32 wanted)) {
    const u32 index = middle_index << 3;
    const Ptr<Object_08937E20_member> table = self->name_table;
    const u32 count = table->count;
    const u32 offset = word(game, table + index + 0x10u);
    const Ptr<Object_08938088_entry> entry = table + 0x10u + (count << 3) + offset;
    const u32 length = entry->length_plus_one - 1u;
    if (length == wanted) return gt_libc_memcmp(game, text, entry + 2u, length);
    return wanted - length;
}

// find_sorted_name_index(this, key) -> the index of key among the sorted names (compare_entry_text compares, with key's
// length gt_libc_strlen), or -1.
GT_FUNCTION(0x089380D8u, find_sorted_name_index, Word, (Game &game, Ptr<Object_08937DE8> self, Ptr<Object_08838DA8_1> key)) {
    GT_FRAME(0x20u);
    const u32 length = gt_libc_strlen(game, key);
    s32 high = static_cast<s32>(self->name_table->count);
    s32 low = -1;
    u32 result = 0xFFFFFFFFu;
    if (high > 0) {
        do {
            const s32 mid = (low + high) >> 1;
            const auto order = static_cast<s32>(compare_entry_text(game, self, key, static_cast<u32>(mid), length));
            if (order == 0) {
                result = static_cast<u32>(mid);
                break;
            }
            if (order <= 0) high = mid;
            else low = mid;
        } while (high != low + 1);
    }
    return result;
}

// 0x08938260 (a0, a1, a2): a3 = the result of 0x08B35F60(a1); tail call 0x08938088(a0, a1, a2, a3).
GT_FUNCTION(0x08938260u, compare_entry_with_string, Word, (Game &game, Ptr<Object_08937DE8> self, Ptr<Object_08838DA8_1> second, u32 third)) {
    u32 result;
    {
        GT_FRAME(0x10u);
        result = gt_libc_strlen(game, second);
    }
    return compare_entry_text(game, self, second, third, result);
}

// Reads the byte pair at table self+0x14 indexed by a1 (index * 2). When its second byte is 0 it calls 0x089382B0 and returns its result as a byte;
// otherwise it stores the first byte through a2 and returns the second byte.
GT_FUNCTION(0x089383E4u, decode_byte_pair, Word, (Game &game, Ptr<Object_089382B0> self, Ptr<Object_089382B0_1> index, Ptr<u8> out)) {
    GT_FRAME(0x10u);
    const Ptr<Object_089383E4_entry> entry = self->entries + ((index & 0xFFu) << 1);
    const u32 first = entry->f0;
    const u32 second = entry->f1;
    if (second == 0u) {
        return find_symbol_by_code(game, self, index, out) & 0xFFu;
    } else {
        *out = first;
    }
    return second;
}

// ---- 0x089385B0: vtable 0x08CC67E8; when this->+4 exists, 0x08938E48(it); tail 0x0893A068(this + 0x28). ----
GT_FUNCTION(0x089385B0u, destroy_reader_and_inner, Word, (Game &game, Ptr<Object_089382B0> self)) {
    const Ptr<Object_08938AA4_1> inner = self->f4;
    {
        GT_FRAME(0x10u);
        self->method_table = methods_08CC67E8;
        if (inner != 0u) func_08938E48(game, inner);
    }
    return Class_08CC6808_destroy(game, address_of(self->f28));
}

GT_FUNCTION(0x08938638u, Class_08CC67E8_destroy_and_free, Void, (Game &game, Ptr<Object_089382B0> self)) {
    {
        GT_FRAME(0x10u);
        const Ptr<Object_08938AA4_1> object = self->f4;
        self->method_table = methods_08CC67E8;
        if (object != 0u) func_08938E48(game, object);
        Class_08CC6808_destroy(game, address_of(self->f28));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08938684u, find_index_by_key, Word, (Game &game, Ptr<Object_089382B0> self, u32 key)) {
    const Ptr<Object_08938AA4_1> table = self->f4;
    s32 high = static_cast<s32>(table->entry_count);
    s32 low = -1;
    if (high <= 0) return 0xFFFFFFFFu;
    for (;;) {
        const s32 middle = (low + high) >> 1;
        const u32 value = table->entries[middle].f0;
        if (value == key) {
            return static_cast<u32>(middle);
        }
        if (value < key) low = middle;
        else high = middle;
        if (!(low + 1 < high)) break;
    }
    return 0xFFFFFFFFu;
}

// 0x08938684(self) answers a starting index; from the one before it backwards, the elements of *(self + 4) (0x8-byte stride,
// key at +0x10, count at +8) are compared with a1 and the scan stops at the first one that differs, when the index leaves the
// table, or after start + 1 steps. v0 = the index it stopped on, or -1 when nothing started the scan.
GT_FUNCTION(0x089386DCu, find_first_index_of_key, Word, (Game &game, Ptr<Object_089382B0> self, u32 wanted)) {
    {
        GT_FRAME(0x10u);
        const u32 start = find_index_by_key(game, self, wanted);
        u32 index = 0xFFFFFFFFu;
        if (start != 0xFFFFFFFFu) {
            index = start;
            const u32 limit = start + 1u;
            for (u32 step = 0u;;) {
                const u32 next = index - 1u;
                u32 value = 0xFFFFFFFFu;
                if (static_cast<s32>(next) >= 0) {
                    const Ptr<Object_08938AA4_1> table = self->f4;
                    if (static_cast<s32>(next) < static_cast<s32>(table->entry_count)) value = table->entries[next].f0;
                }
                step += 1u;
                if (value != wanted) break;
                if (limit == step) break;
                index = next;
            }
        }
        return index;
    }
}

// ---- 0x08938940: 0x08938428(a0, table, &frame, a3); 0x08938808(this, &frame, a2). ----
GT_FUNCTION(0x08938940u, read_and_decode_row, Void, (Game &game, Ptr<Object_089382B0> self, u32 table, Ptr<Object_0880D054_2> last)) {
    GT_FRAME(0x1F0u);
    GT_LOCAL(Object_08938808_1, local_0, 0u);
    read_bit_fields_2(game, self, table, address_of(local_0));
    decode_row_by_header(game, self, &local_0, last);
}

// 0x08938AA4 (a0 = the object, a1 = a record): stores the record at obj+4 and its base (record + 0x10) at obj+0xC, then the entry at
// base + 8 * word(record + 8). When bit 0 of the record's half-word at +4 is set, obj+0x10..0x20 get the entry pointers and the
// chained address (v0 = entry + word(entry), then + word of that, stored at +0x24); otherwise v0 = 0 and obj+0x24 = the entry.
GT_FUNCTION(0x08938AA4u, set_data_pointers, Void, (Game &game, Ptr<Object_089382B0> object, Ptr<Object_08938AA4_1> record)) {
    u32 value = 0u;
    object->f4 = record;
    const Ptr<Object_08938AA4_base> base = record + 0x10u;
    const u32 count = record->entry_count;
    object->base = base;
    const u32 entry = base + (count << 3);
    if ((record->flags & 1u) != 0u) {
        object->entries = address_of(base->entries[count]);
        object->rows = address_of(base->rows[count]);
        object->symbol_header = address_of(base->symbol_headers[count]);
        const Ptr<Object_089382B0_header> chain = entry + base->symbol_headers[count].f0;
        object->chain = chain;
        object->source_word = chain + 8u;
        value = chain->f0;
        const Ptr<Object_089382B0_header> answer = chain + value;
        object->resource_base = answer;
    } else {
        value = count;
        object->resource_base = address_of(base->symbol_headers[count]);
    }
}

GT_FUNCTION(0x08938E48u, func_08938E48, Void, (Game &game, u32 ptr)) {
    gt_libc_free(game, ptr);
}

GT_FUNCTION(0x08938E50u, func_08938E50, Void, (Game &game, Ptr<Object_08938E50> self)) {
    for (const u32 offset : {0x14u, 8u, 0xCu, 0x18u, 0x10u}) put(game, self + offset, 0u);
}

GT_FUNCTION(0x08938EF0u, func_08938EF0, Word, (Game &game, Ptr<Object_08938E50> self, u32 index)) {
    const Ptr<Object_08938EF0_answer> answer = self->entries;
    const u32 byte_offset = index << 4;
    return answer + byte_offset;
}

// Field 0x0u of the object at +0x18.
GT_FUNCTION(0x08938F00u, func_08938F00, Word, (Game &game, Ptr<Object_08938F00> self)) {
    const Ptr<Object_08938F00_object> object = self->f18;
    return object->f0;
}

// Field 0x4u of the object at +0x18.
GT_FUNCTION(0x08938F0Cu, func_08938F0C, Word, (Game &game, Ptr<Object_08938F0C> self)) {
    const Ptr<Object_08938F0C_object> object = self->f18;
    return object->f4;
}

GT_FUNCTION(0x08938F18u, free_member_buffer_2, Void, (Game &game, Ptr<Object_08938E50> value)) {
    GT_FRAME(0x10u);
    {
        const Ptr<Object_08938E50> self = value;
        const Ptr<Object_08938F18_member> member = self->f4;
        if (member != 0u) {
            gt_libc_free(game, member);
            self->f4 = 0u;
        }
    }
}

GT_FUNCTION(0x08938F50u, free_secondary_buffer, Void, (Game &game, Ptr<Object_08938E50> value)) {
    GT_FRAME(0x10u);
    {
        const Ptr<Object_08938E50> self = value;
        const u32 member = self->secondary_buffer;
        if (member != 0u) {
            gt_libc_free(game, member);
            self->secondary_buffer = 0u;
        }
    }
}

GT_FUNCTION(0x08938FCCu, Class_08CC67F8_destroy, Word, (Game &game, Ptr<Object_08938E50> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_08CC67F8;
        free_member_buffer_2(game, self);
        free_secondary_buffer(game, self);
    }
    return Class_08CC6808_destroy(game, address_of(self->base));
}

GT_FUNCTION(0x08939178u, load_file_data, Word, (Game &game, u32, u32 attribute)) {
    GT_FRAME(0x90u);
    const u32 record = frame.at(0x40u);
    const u32 copy = frame.at(0u);
    request_file_with_zero_pair_2(game, record, attribute, 1u);
    for (u32 offset = 0u; offset < 0x3Cu; offset += 4u) put(game, copy + offset, word(game, record + offset));
    return word(game, copy + 0x20u);
}

// ---- 0x089391F4: when this->+0x1C is clear, 0x08939178(this) is stored there, this->+0x20 is cleared,
// and v0 = (the new value != 0); a set +0x1C answers 0. ----
GT_FUNCTION(0x089391F4u, load_data_if_empty, Word, (Game &game, Ptr<Object_089391F4> self, u32 attribute)) {
    GT_FRAME(0x10u);
    u32 result = 0u;
    if (self->f1C == 0u) {
        const u32 made = load_file_data(game, self, attribute);
        self->f1C = made;
        self->f20 = 0u;
        result = made != 0u ? 1u : 0u;
    }
    return result;
}

// Like 0x089383E4 with the table at self+0x10: a byte pair indexed by a1 * 2; a zero second byte calls 0x0893923C (result as a byte),
// otherwise the first byte is stored through a2 and the second is returned.
GT_FUNCTION(0x08939370u, look_up_byte_pair, Word, (Game &game, Ptr<Object_0893923C> self, u32 index, Ptr<u8> out)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08939370_entry> entry = self->byte_pair_table + ((index & 0xFFu) << 1);
    const u32 first = entry->f0;
    const u32 second = entry->f1;
    if (second == 0u) {
        return find_symbol_by_code_2(game, self, index, out) & 0xFFu;
    } else {
        *out = first;
    }
    return second;
}

// When the field at +0x1C is empty, builds three stack blocks, hands over to load_file_if_fits, stores its result at +0x1C,
// clears +0x20 and returns 1 (0 when already initialised).
GT_FUNCTION(0x08939484u, load_into_buffer_if_empty, Word, (Game &game, Ptr<Object_08939484> self, u32 owner, u32 output, u32 limit)) {
    GT_FRAME(0xE0u);
    u32 built = 0u;
    if (self->f1C == 0u) {
        reset_fields_and_records(game, frame.at(0x40u));
        get_file_status(game, frame.at(0x80u), owner);
        for (u32 offset = 0u; offset < 0x30u; offset += 4u) put(game, frame.at(0x00u) + offset, word(game, frame.at(0x80u) + offset));
        for (u32 offset = 0u; offset < 0xCu; offset += 4u) put(game, frame.at(0x30u) + offset, word(game, frame.at(0xB0u) + offset));
        for (u32 offset = 0u; offset < 0x30u; offset += 4u) put(game, frame.at(0x40u) + offset, word(game, frame.at(0x00u) + offset));
        for (u32 offset = 0u; offset < 0xCu; offset += 4u)
            put(game, frame.at(0x40u) + 0x30u + offset, word(game, frame.at(0x30u) + offset));
        const u32 answer = load_file_if_fits(game, self, owner, output, limit);
        self->f1C = answer;
        self->f20 = 0;
        built = 1u;
    }
    return built;
}

// 0x089396F8 (a0 = a reader, a1 = a packed bit source, a2 = the byte destination): the top two bits of the byte at a1
// pick the path. Kind 1 ends in a jump to 0x08B79A88(destination, a1 + 1, word(reader's + 4's + 0x18)); kinds 0 and 2
// first ask 0x089396D8(reader, byte & 0x3F) for a value and pass it on the same way. Kind 2 then unpacks that many bits
// of a1 + 1, copying the bytes at a1 + 1 + ceil(count / 8) whose bit is set, and answers 0 (or (count & 7) != 0 when
// count <= 0); any other kind answers 2.
GT_FUNCTION(0x089396F8u, decode_packed_record, Void, (Game &game, Ptr<Object_089382B0> reader, Ptr<u8> packed, Ptr<Object_0880D054_2> destination)) {
    u32 tail_target = 0u;
    u32 tail_arguments[3] = {0u, 0u, 0u};
    {
        GT_FRAME(0x10u);
        const u32 count = word(game, reader->f4 + 0x18u);
        const u32 header = *packed;
        const u32 kind = header >> 6;
        const u32 masked = header & 0x3Fu;
        if (kind == 1u) {
            tail_target = 0x08B79A88u;
            tail_arguments[0] = destination;
            tail_arguments[1] = packed + 1u;
            tail_arguments[2] = count;
        } else if (kind == 0u) {
            tail_target = 0x08B79A88u;
            tail_arguments[0] = destination;
            tail_arguments[1] = get_reader_element_address(game, reader, masked);
            tail_arguments[2] = count;
        } else if (kind == 2u) {
            const Ptr<u8> lead = get_reader_element_address(game, reader, masked);
            gt_libc_memcpy(game, destination, lead, count);
            if (static_cast<s32>(count) > 0) {
                Ptr<u8> source = packed + 1u + (count >> 3) + ((count & 7u) != 0u ? 1u : 0u);
                for (u32 i = 0u; i != count; ++i) {
                    const u32 bit = (u8_at(game, packed + 1u + (i >> 3)) >> (i & 7u)) & 1u;
                    if (bit != 0u) {
                        destination->buffer[i] = *source;
                        ++source;
                    }
                }
            }
            return;
        } else {
            return;
        }
    }
    call_address(game, tail_target, {tail_arguments[0], tail_arguments[1], tail_arguments[2]});
}

// Binary search over the count at word(word(object + 4) + 0x14): 0x089398DC(object, mid) gives the answer at mid, compared
// with the key (a1). Returns the index whose answer equals the key, or -1 when none does.
GT_FUNCTION(0x08939920u, find_entry_index_by_key_2, Word, (Game &game, Ptr<Object_08938E50> object, u32 key)) {
    GT_FRAME(0x20u);
    s32 high = static_cast<s32>(object->f4->entry_index);
    s32 low = -1;
    u32 result = 0xFFFFFFFFu;
    if (high > 0) {
        do {
            const u32 sum = static_cast<u32>(low) + static_cast<u32>(high);
            const u32 middle = static_cast<u32>(static_cast<s32>(sum) >> 1);
            const u32 answer = get_entry_first_word(game, object, middle);
            if (answer == key) {
                result = middle;
                break;
            }
            if (answer < key) low = static_cast<s32>(middle);
            else high = static_cast<s32>(middle);
        } while (static_cast<s32>(static_cast<u32>(low) + 1u) < high);
    }
    return result;
}

// Calls 0x08939920(object, key) for the last index with that answer; then walks down from it: while 0x089398DC(object,
// index - 1) equals the key, takes that index, at most once per index up to the found one. Returns the lowest index reached,
// or -1 when 0x08939920 finds none.
GT_FUNCTION(0x089399B8u, find_lowest_index_of_key, Word, (Game &game, Ptr<Object_08938E50> object, u32 key)) {
    GT_FRAME(0x20u);
    const u32 found = find_entry_index_by_key_2(game, object, key);
    u32 lowest = 0xFFFFFFFFu;
    if (found != 0xFFFFFFFFu) {
        lowest = found;
        const u32 limit = found + 1u;
        for (u32 steps = 1u;; ++steps) {
            const u32 previous = lowest - 1u;
            const u32 answer = get_entry_first_word(game, object, previous);
            if (answer != key || steps == limit) break;
            lowest = previous;
        }
    }
    return lowest;
}

// Reads a field chain off self->+4: when the +8 field is 1 and the masked +0xC field equals it, tail-calls
// 0x0893A31C with self = self+0xA0, a1 = the +0x18 field and a2 = 10; otherwise returns v0 = 1 (first test)
// or the masked +0xC field (second test).
GT_FUNCTION(0x08939BC0u, allocate_buffer_if_kind_one, Void, (Game &game, Ptr<Object_08938E50> self)) {
    const Ptr<Object_08938F18_member> object = self->f4;
    const Ptr<Object_08939F4C> base = address_of(self->base);
    const u32 mode = object->f8;
    if (mode != 1u) return;
    const u32 kind = object->kind & 0xFu;
    if (kind != mode) return;
    allocate_entry_buffer(game, base, object->f18, 0xAu);
}

GT_FUNCTION(0x08939BF4u, load_gtst_into_buffer, Word, (Game &game, Ptr<Object_08938E50> obj, u32 owner, u32 output, u32 limit)) {
    GT_FRAME(0xE0u);
    if (obj->f4 != 0u) {
        return 0u;
    }
    const u32 stack = frame.at(0u);
    reset_fields_and_records(game, stack + 0x40u);
    get_file_status(game, stack + 0x80u, owner);
    for (u32 offset = 0; offset < 0x3Cu; offset += 4u) put(game, stack + offset, word(game, stack + 0x80u + offset));
    for (u32 offset = 0; offset < 0x3Cu; offset += 4u) put(game, stack + 0x40u + offset, word(game, stack + offset));
    const Ptr<Object_08938F18_member> loaded = load_file_if_fits(game, obj, owner, output, limit);
    obj->f4 = loaded;
    if (loaded->magic != 0x54535447u) {  // the bytes "GTST"
        return 0u;
    }
    set_section_pointers(game, obj);
    allocate_buffer_if_kind_one(game, obj);
    return 1u;
}

// 0x08939F10 (a0 = object, a2 = third argument): 0x08939920(a0, key) answers the record, then the body is the tail call
// 0x08939DB8(a0, record, a2).
GT_FUNCTION(0x08939F10u, load_entry_by_key, Word, (Game &game, Ptr<Object_089382B0> self, u32 key, Ptr<Object_0880D054_2> third)) {
    u32 record;
    {
        GT_FRAME(0x10u);
        record = find_entry_index_by_key_2(game, pointer_cast<Object_08938E50>(self), key);
    }
    return load_entry_by_index(game, self, record, third);
}

GT_FUNCTION(0x08939F4Cu, func_08939F4C, Void, (Game &game, Ptr<Object_08939F4C> self)) {
    gt_libc_page_heap_heap_lock(game, self + 20u);
}

GT_FUNCTION(0x08939F54u, func_08939F54, Void, (Game &game, Ptr<Object_08939F4C> self)) {
    gt_libc_page_heap_heap_unlock(game, self + 20u);
}

// Class_08CC6808_construct_2 with other constants:
GT_FUNCTION(0x08939F5Cu, Class_08CC6808_construct, Word, (Game &game, Ptr<Object_08939F4C> self)) {
    GT_FRAME(0x10u);
    self->method_table = methods_08CC6808;
    LightMutex_create(game, address_of(self->light_mutex));
    constexpr u32 unset = 0xFFFFFFFFu;
    self->entry_stride = unset;
    self->key_low = 0u;
    self->entry_size = unset;
    self->entry_count = unset;
    return unset;
}

// Constructor of the object at self: vtable 0x08CC6808, base 0x08B28DCC built on self + 0x14, then self + 0xC, 0x4 and 0x8 set to -1 and self + 0x10 to 0.
GT_FUNCTION(0x08939FA4u, Class_08CC6808_construct_2, Void, (Game &game, Ptr<Object_08939F4C> self)) {
    GT_FRAME(0x10u);
    self->method_table = methods_08CC6808;
    LightMutex_create(game, address_of(self->light_mutex));
    constexpr u32 unset = 0xFFFFFFFFu;
    self->entry_stride = unset;
    self->key_low = 0u;
    self->entry_size = unset;
    self->entry_count = unset;
}

GT_FUNCTION(0x08939FECu, free_owned_member_then_base_destroy, Void, (Game &game, Ptr<Object_08939F4C> self)) {
    {
        GT_FRAME(0x10u);
        func_08939F4C(game, self);
        const u32 member = self->key_low;
        if (member != 0u) {
            gt_libc_free(game, member);
            self->key_low = 0u;
        }
    }
    func_08939F54(game, self);
}

GT_FUNCTION(0x0893A02Cu, Class_08CC6808_destroy_and_free, Void, (Game &game, Ptr<Object_08939F4C> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_08CC6808;
        free_owned_member_then_base_destroy(game, self);
        LightMutex_delete_mutex(game, self + 0x14u);
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x0893A068u, Class_08CC6808_destroy, Word, (Game &game, Ptr<Object_08939F4C> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_08CC6808;
        free_owned_member_then_base_destroy(game, self);
    }
    return LightMutex_delete_mutex(game, self + 0x14u);
}

GT_FUNCTION(0x0893A174u, find_used_entry_by_key, Word, (Game &game, Ptr<Object_08939F4C> table, u32 key)) {
    GT_FRAME(0x20u);
    const s32 count = static_cast<s32>(table->entry_count);
    s32 found = -1;
    for (s32 index = 0; index < count; ++index) {
        const u32 first = Ptr<Object_0893A174_given>(get_element_at_offset_four(game, table, static_cast<u32>(index)))->f0;
        if (first == 0xFFFFFFFFu) continue;
        const u32 second = Ptr<Object_0893A174_given_v2>(get_checked_strided_element_address(game, table, static_cast<u32>(index)))->f0;
        if (second == key) {
            found = index;
            break;
        }
    }
    return static_cast<u32>(found);
}

// 0x0893A210 (a0 = a table with its count at +8): the index of the smallest value 0x0893A104 answers (the word at its
// answer) among the count entries, stopping early at -1; -1 when the count is not positive.
GT_FUNCTION(0x0893A210u, find_smallest_value_index, Word, (Game &game, Ptr<Object_08939F4C> table)) {
    GT_FRAME(0x20u);
    const s32 count = static_cast<s32>(table->entry_count);
    s32 best = 0x7FFFFFFF;
    u32 best_index = 0xFFFFFFFFu;
    for (s32 index = 0; index < count; ++index) {
        const s32 value = static_cast<s32>(*Ptr<u32>{get_element_at_offset_four(game, table, static_cast<u32>(index))});
        if (value < best) {
            best = value;
            best_index = static_cast<u32>(index);
        }
        if (best == -1) break;
    }
    return best_index;
}

// 0x0893A4AC (a0 = object, a1, a2, a3): func_08939F4C(a0), find_smallest_value_index(a0) gives a handle; a1 is stored where
// get_checked_strided_element_address(a0, handle) answers, a2 where get_element_at_offset_eight(a0, handle) answers, 1 where get_element_at_offset_four(a0, handle)
// answers; gt_libc_memcpy gets get_element_at_offset_sixteen(a0, handle), a3 and the object's word at +4; the work continues in the
// tail call func_08939F54(a0).
GT_FUNCTION(0x0893A4ACu, replace_least_used_entry, Void, (Game &game, Ptr<Object_08939F4C> self, u32 first, u32 second, Ptr<u8> source)) {
    GT_FRAME(0x20u);
    func_08939F4C(game, self);
    const u32 handle = find_smallest_value_index(game, self);
    Ptr<Object_0893A4AC_given>(get_checked_strided_element_address(game, self, handle))->f0 = first;
    Ptr<Object_0893A4AC_given_v2>(get_element_at_offset_eight(game, self, handle))->f0 = second;
    const Ptr<u32> slot = get_element_at_offset_four(game, self, handle);
    *slot = 1u;  // the next call's delay slot
    const Ptr<Object_0880D054_2> stored = get_element_at_offset_sixteen(game, self, handle);
    gt_libc_memcpy(game, stored, source, self->entry_size);
    frame.close();
    func_08939F54(game, self);
}

GT_FUNCTION(0x0893A55Cu, find_entry_by_two_keys, Word, (Game &game, Ptr<Object_08939F4C> self, u32 wanted_first, u32 wanted_second)) {
    GT_FRAME(0x20u);
    const s32 count = static_cast<s32>(self->entry_count);
    if (count <= 0) return 0xFFFFFFFFu;
    // The first index whose three keys equal (any, wanted_first, wanted_second); a key of -1 means unused.
    for (u32 index = 0u; static_cast<s32>(index) != count; ++index) {
        const u32 first = Ptr<Object_0893A55C_given>(get_element_at_offset_four(game, self, index))->f0;
        if (first == 0xFFFFFFFFu) continue;
        if (*Ptr<u32>{get_checked_strided_element_address(game, self, index)} != wanted_first) continue;
        if (*Ptr<u32>{get_element_at_offset_eight(game, self, index)} != wanted_second) continue;
        return index;
    }
    return 0xFFFFFFFFu;
}

// get_wheel_negated_value(this, i) -> for entry i (get_indexed_state_member) in mode 2 (+0xE8) and not of kinds 1-4, 6,
// 10, 11, 13 or 14: -(+0xE4), or 0 when that is below 0.5; 0 otherwise.
GT_FUNCTION(0x0893A6BCu, get_wheel_negated_value, Float, (Game &game, Ptr<Car> car, u32 index)) {
    float result = 0.0f;
    {
        GT_FRAME(0x10u);
        const Ptr<Object_0893A6BC_record> record = get_indexed_state_member(game, car, index);
        switch (record->kind) {
        case 1u: case 2u: case 3u: case 4u: case 6u: case 10u: case 11u: case 13u: case 14u: break;
        default:
            if (record->fE8 == 2u) {
                const float value = -record->wheel_value;
                result = value < 0.5f ? 0.0f : value;
            }
        }
    }
    return result;
}

// get_wheel_ramped_value(this, i) -> for entry i (get_indexed_state_member) of kinds other than 1, 10 and 11: -(+0xD4 + 1.5)
// moved up by 0.5 and capped at 1, or 0 when it is negative.
GT_FUNCTION(0x0893A764u, get_wheel_ramped_value, Float, (Game &game, Ptr<Car> car, u32 index)) {
    float result = 0.0f;
    {
        GT_FRAME(0x10u);
        const Ptr<Object_0893A764_record> record = get_indexed_state_member(game, car, index);
        const u32 kind = record->kind;
        if (kind != 1u && kind != 10u && kind != 11u) {
            const float t = -(record->wheel_value + 1.5f);
            if (!(t < 0.0f)) {
                const float u = t + 0.5f;
                result = 1.0f < u ? 1.0f : u;
            }
        }
    }
    return result;
}

GT_FUNCTION(0x0893A808u, func_0893A808, Word, (Game &game, Ptr<Car> self)) {
    const Ptr<CarRecord> inner = self->record;
    return inner->f146E;
}

// reset_and_cap_bytes(this, bool reset): the bytes at +0x1..+0x3 = 4, +0x8/+0x10/+0x18 = 0 when reset, and the
// byte at +0x21 capped at 50.
GT_FUNCTION(0x0893A814u, reset_and_cap_bytes, Void, (Game &game, Ptr<u8> self, u32 reset)) {
    const u32 reset_flag = reset & 0xFFu;
    self[3u] = 4u;
    self[1u] = 4u;
    self[2u] = 4u;
    if (reset_flag != 0u)
        for (const u32 offset : {0x8u, 0x10u, 0x18u}) self[offset] = 0u;
    if (self[33u] >= 51u) self[33u] = 50u;
}

// build_curve_from_bytes(this, const curve *c, mirrored, _, x, y): fills the two n-point (byte +0x1) axes (+0x0 from bytes
// +0x4.., x scaled; +0x10 from bytes +0x8.., y scaled), then check_three_conditions_and_clear(this + 0x20, n, this, this + 0x10,
// mirrored ? 2 : 0, 0).
GT_FUNCTION(0x0893A854u, build_curve_from_bytes, Void, (Game &game, Ptr<Object_0893A854> self, Ptr<Object_0893A854_1> curve, u32 mirrored, float x, float y)) {
    const u32 n = curve->count;
    for (u32 i = 0; i < n; ++i) {
        self->x_values[i] = std::bit_cast<u32>(hot::psp_mul(static_cast<float>(static_cast<s32>(curve->x_curve[i])), x));
        self->y_values[i] = std::bit_cast<u32>(hot::psp_mul(static_cast<float>(static_cast<s32>(curve->f8[i])), y));
    }
    check_three_conditions_and_clear(game, address_of(self->f20), n, pointer_cast<float>(self), self + 16u);
}

// build_two_sided_curve(this, const curve *c, mirrored, x, y, z): fills a two-part curve — the first n1 (byte +0x2)
// points mirrored (bytes +0xC.. and +0x10.. read backwards; x negated, y), then n2 (byte +0x3) more (bytes
// +0x14.., +0x18..; x, z) — and builds it (check_three_conditions_and_clear on +0x6C).
GT_FUNCTION(0x0893A8D8u, build_two_sided_curve, Void, (Game &game, Ptr<Object_0893A854> self, Ptr<Object_0893A854_1> curve, u32 mirrored, float x, float y, float z)) {
    const u32 first = curve->first_count;
    const u32 second = curve->second_count;
    auto byte_float = [&](Ptr<u8> at) { return static_cast<float>(static_cast<s32>(*at)); };
    for (u32 i = 0; i < first; ++i) {
        self->two_sided_x_values[i] = std::bit_cast<u32>(hot::psp_mul(x, -byte_float(curve + 12u + first - 1u - i)));
        self->two_sided_y_values[i] = std::bit_cast<u32>(hot::psp_mul(byte_float(curve + 16u + first - 1u - i), y));
    }
    for (u32 j = 0; j < second; ++j) {
        self->two_sided_x_values[first + j] = std::bit_cast<u32>(hot::psp_mul(byte_float(address_of(curve->two_sided_x_values[j])), x));
        self->two_sided_y_values[first + j] = std::bit_cast<u32>(hot::psp_mul(byte_float(address_of(curve->two_sided_z_values[j])), z));
    }
    check_three_conditions_and_clear(game, address_of(self->f6C), first + second, self + 44u, self + 76u);
}

// 0x0893AA4C: decodes the record at a0 (bytes from +0x10 and +0x0 and a few at +0x30) into the float table at 0x08CF2990 (values
// scaled by constants, two of them products).
GT_FUNCTION(0x0893AA4Cu, decode_record_to_floats, Void, (Game &game, Ptr<Object_0893AA4C> record)) {
    constexpr u32 kTable = &g_wheel_curve_table;
    const u32 byte_1 = static_cast<u32>(record->f11);
    const float value_2 = std::bit_cast<float>(0x41200000u);
    const float value_3 = std::bit_cast<float>(0x42C80000u);
    const u32 byte_5 = static_cast<u32>(record->f10);
    const float value_6 = std::bit_cast<float>(0x4031C71Du);
    const float value_7 = static_cast<float>(static_cast<s32>(byte_1));
    const float value_9 = value_7 / value_2;
    const float value_10 = static_cast<float>(static_cast<s32>(byte_5));
    const float value_11 = value_10 / value_2;
    const float value_12 = value_9 / value_3;
    const float value_13 = hot::psp_mul(value_11, value_12);
    const float value_14 = hot::psp_mul(value_12, value_13);
    put_float(game, kTable + 0x0u, value_14);
    const u32 byte_15 = static_cast<u32>(record->f12);
    const float value_17 = static_cast<float>(static_cast<s32>(byte_15));
    const float value_18 = hot::psp_mul(value_17, value_6);
    put_float(game, kTable + 0x4u, value_18);
    const u32 byte_19 = static_cast<u32>(record->f13);
    const float value_21 = static_cast<float>(static_cast<s32>(byte_19));
    const float value_22 = hot::psp_mul(value_21, value_6);
    put_float(game, kTable + 0x8u, value_22);
    const u32 byte_23 = static_cast<u32>(record->f14);
    const float value_25 = static_cast<float>(static_cast<s32>((byte_23 * 100u)));
    put_float(game, kTable + 0xCu, value_25);
    const u32 byte_26 = static_cast<u32>(record->f15);
    const float value_28 = static_cast<float>(static_cast<s32>((byte_26 * 100u)));
    put_float(game, kTable + 0x10u, value_28);
    const u32 byte_29 = static_cast<u32>(record->f16);
    const float value_31 = static_cast<float>(static_cast<s32>(byte_29));
    const float value_32 = std::bit_cast<float>(0x411CCCCDu);
    const float value_33 = value_31 / value_2;
    put_float(game, kTable + 0x14u, value_33);
    const u32 byte_34 = static_cast<u32>(record->f17);
    const float value_36 = static_cast<float>(static_cast<s32>(byte_34));
    const float value_37 = value_36 / value_3;
    put_float(game, kTable + 0x18u, value_37);
    const u32 byte_38 = static_cast<u32>(record->f19);
    const float value_40 = static_cast<float>(static_cast<s32>(byte_38));
    const float value_41 = value_40 / value_2;
    const float value_42 = value_41 / value_3;
    const float value_43 = hot::psp_mul(value_11, value_42);
    const float value_44 = hot::psp_mul(value_42, value_43);
    put_float(game, kTable + 0x1Cu, value_44);
    const u32 byte_45 = static_cast<u32>(record->f1A);
    const float value_47 = static_cast<float>(static_cast<s32>(byte_45));
    const float value_48 = hot::psp_mul(value_47, value_6);
    put_float(game, kTable + 0x20u, value_48);
    const u32 byte_49 = static_cast<u32>(record->f1B);
    const float value_51 = static_cast<float>(static_cast<s32>(byte_49));
    const float value_52 = hot::psp_mul(value_51, value_6);
    put_float(game, kTable + 0x24u, value_52);
    const u32 byte_53 = static_cast<u32>(record->f1C);
    const float value_55 = static_cast<float>(static_cast<s32>(byte_53));
    const float value_56 = value_55 / value_3;
    put_float(game, kTable + 0x28u, value_56);
    const u32 byte_57 = static_cast<u32>(record->f1D);
    const float value_59 = static_cast<float>(static_cast<s32>(byte_57));
    const float value_60 = value_59 / value_3;
    put_float(game, kTable + 0x2Cu, value_60);
    const u32 byte_61 = static_cast<u32>(record->f1E);
    const float value_63 = static_cast<float>(static_cast<s32>(byte_61));
    const float value_64 = value_63 / value_2;
    put_float(game, kTable + 0x30u, value_64);
    const u32 byte_65 = static_cast<u32>(record->f8);
    const float value_67 = static_cast<float>(static_cast<s32>(byte_65));
    const float value_68 = value_67 / value_3;
    put_float(game, kTable + 0x34u, value_68);
    const u32 byte_69 = static_cast<u32>(record->f9);
    const float value_71 = static_cast<float>(static_cast<s32>(byte_69));
    const float value_72 = value_71 / value_3;
    put_float(game, kTable + 0x38u, value_72);
    const u32 byte_73 = static_cast<u32>(record->fA);
    const float value_75 = static_cast<float>(static_cast<s32>(byte_73));
    const float value_76 = value_75 / value_3;
    put_float(game, kTable + 0x3Cu, value_76);
    const u32 byte_77 = static_cast<u32>(record->fB);
    const float value_79 = static_cast<float>(static_cast<s32>(byte_77));
    const float value_80 = hot::psp_mul(value_79, value_6);
    put_float(game, kTable + 0x40u, value_80);
    const u32 byte_81 = static_cast<u32>(record->fC);
    const float value_83 = static_cast<float>(static_cast<s32>(byte_81));
    const float value_84 = hot::psp_mul(value_83, value_6);
    put_float(game, kTable + 0x44u, value_84);
    const u32 byte_85 = static_cast<u32>(record->fD);
    const float value_87 = static_cast<float>(static_cast<s32>(byte_85));
    const float value_88 = value_87 / value_3;
    put_float(game, kTable + 0x48u, value_88);
    const u32 byte_89 = static_cast<u32>(record->fE);
    const float value_91 = static_cast<float>(static_cast<s32>(byte_89));
    const float value_92 = value_91 / value_3;
    put_float(game, kTable + 0x4Cu, value_92);
    const u32 byte_93 = static_cast<u32>(record->fF);
    const float value_95 = static_cast<float>(static_cast<s32>(byte_93));
    const float value_96 = value_95 / value_2;
    put_float(game, kTable + 0x50u, value_96);
    const u32 byte_97 = static_cast<u32>(record->f0);
    const float value_99 = static_cast<float>(static_cast<s32>(byte_97));
    const float value_100 = value_99 / value_3;
    put_float(game, kTable + 0x54u, value_100);
    const u32 byte_101 = static_cast<u32>(record->f1);
    const float value_103 = static_cast<float>(static_cast<s32>(byte_101));
    const float value_104 = value_103 / value_3;
    put_float(game, kTable + 0x58u, value_104);
    const u32 byte_105 = static_cast<u32>(record->f2);
    const float value_107 = static_cast<float>(static_cast<s32>(byte_105));
    const float value_108 = hot::psp_mul(value_107, value_32);
    put_float(game, kTable + 0x5Cu, value_108);
    const u32 byte_109 = static_cast<u32>(record->f4);
    const u32 byte_111 = static_cast<u32>(record->f3);
    const float value_112 = static_cast<float>(static_cast<s32>(byte_109));
    const float value_114 = std::bit_cast<float>(0x4482E653u);
    const float value_115 = static_cast<float>(static_cast<s32>(byte_111));
    const float value_116 = value_112 / value_2;
    const float value_117 = value_115 / value_2;
    put_float(game, kTable + 0x64u, value_116);
    const float value_118 = value_117 - value_116;
    const float value_119 = value_118 / value_114;
    put_float(game, kTable + 0x60u, value_119);
    const u32 byte_120 = static_cast<u32>(record->f30);
    const float value_122 = static_cast<float>(static_cast<s32>(byte_120));
    const float value_123 = value_122 / value_3;
    put_float(game, kTable + 0x68u, value_123);
    const u32 byte_124 = static_cast<u32>(record->f31);
    const float value_126 = static_cast<float>(static_cast<s32>(byte_124));
    const float value_127 = value_126 / value_3;
    put_float(game, kTable + 0x6Cu, value_127);
    const u32 byte_128 = static_cast<u32>(record->f32);
    const float value_130 = static_cast<float>(static_cast<s32>(byte_128));
    const float value_131 = value_130 / value_3;
    put_float(game, kTable + 0x70u, value_131);
    const u32 byte_132 = static_cast<u32>(record->f33);
    const float value_134 = static_cast<float>(static_cast<s32>(byte_132));
    const float value_135 = value_134 / value_2;
    put_float(game, kTable + 0x74u, value_135);
    const u32 byte_136 = static_cast<u32>(record->f3A);
    const float value_138 = static_cast<float>(static_cast<s32>(byte_136));
    const float value_139 = value_138 / value_3;
    put_float(game, kTable + 0x78u, value_139);
    const u32 byte_140 = static_cast<u32>(record->f3C);
    const float value_142 = static_cast<float>(static_cast<s32>(byte_140));
    const float value_143 = value_142 / value_3;
    put_float(game, kTable + 0x7Cu, value_143);
    const u32 byte_144 = static_cast<u32>(record->f3D);
    const float value_146 = static_cast<float>(static_cast<s32>(byte_144));
    const float value_147 = value_146 / value_3;
    put_float(game, kTable + 0x80u, value_147);
       // the last byte the original loads into v0
}

GT_FUNCTION(0x0893AD74u, func_0893AD74, Word, (Game &game, Ptr<Car> self)) {
    const Ptr<CarState> inner = self->state;
    return inner->f74E;
}

// compute_second_curve_limit(this, float *out) -> a limit from the row (52 bytes at 0x08CF2990) func_08946708 picks:
// out = the row's curve (+0x20..+0x2C) at |speed| (+0x6C4 of +0x8); returns +0x30 at most of
// speed * speed * row[+0x1C] * (+0x13FC of +0xC) * (1 - row[+0x18] * (+0x680 of +0x8)).
GT_FUNCTION(0x0893B058u, compute_second_curve_limit, Float, (Game &game, Ptr<Car> self, Ptr<float> out)) {
    u32 pick;
    {
        GT_FRAME(0x10u);
        pick = func_08946708(game);
    }
    const Ptr<Object_0893B058_row> row = &g_wheel_curve_table + pick * 52u;
    const Ptr<CarState> state = self->state;
    const float scale = self->record->f13FC;
    float speed = state->speed;
    const float weighted = hot::psp_mul(hot::psp_mul(row->base_value, scale), speed);
    const float damping = hot::psp_mul(row->damping, state->second_curve_damping);
    float limit = hot::psp_mul(hot::psp_mul(speed, weighted), 1.0f - damping);
    if (speed < 0.0f) speed = -speed;
    const float low_key = row->low_key;
    float value;
    if (speed < low_key) {
        value = row->f28;
    } else if (const float high_key = row->high_key; high_key < speed) {
        value = row->f2C;
    } else {
        const float low = row->f28, high = row->f2C;
        value = low + hot::psp_mul(speed - low_key, high - low) / (high_key - low_key);
    }
    *out = value;
    if (const float cap = row->cap; cap < limit) limit = cap;
    return limit;
}

// compute_slip_factor(this, float *grip) -> the slip factor of the car (+0x8): compute_first_pair_slip_factor or compute_wheel_pair_slip_factor when
// func_08948170 / func_0893EB40 (setup +0xC +0x270) claim it; without the setup flag +0x146D or the car's
// +0x5F9, 0 with grip 1; else the clamped |+0x5F4| over the gear's (+0x5F8) ratio blends the table at
// 0x08CF2990 (+0x54..+0x58) and grip = +0x64 + |select_value_by_drive_kind| x +0x60.
GT_FUNCTION(0x0893B2F8u, compute_slip_factor, Float, (Game &game, Ptr<Car> self, Ptr<float> grip)) {
    const Ptr<CarState> car = self->state;
    u32 handler;
    {
        GT_FRAME(0x20u);
        if (func_08948170(game, self) != 0u) handler = 0x08947918u;
        else if (func_0893EB40(game, address_of(self->record->vehicle_state)) != 0u) handler = 0x0893EB68u;
        else {
            const Ptr<Object_088A9B54_answer_2> setup = pointer_cast<Object_088A9B54_answer_2>(self->record);
            if (setup->f146D == 0u || car->f5F9 == 0u) {
                *grip = 1.0f;
                return 0.0f;
            }
            constexpr u32 kTable = &g_wheel_curve_table;
            float speed = car->drive_torque;
            const float limit = float_at(game, kTable + 92u);
            if (speed < 0.0f) speed = -speed;
            if (limit < speed) speed = limit;
            const Ptr<Object_0893EB08> gears = address_of(setup->gears);
            float ratio = hot::psp_mul(speed, gears->gear_ratios[car->gear]) /
                          hot::psp_mul(limit, gears->gear_ratios[1u]);
            if (ratio < 0.0f) ratio = -ratio;
            const float low = float_at(game, kTable + 84u);
            const float factor = low + hot::psp_mul(ratio, float_at(game, kTable + 88u) - low);
            float load = select_value_by_drive_kind(game, self);
            if (load < 0.0f) load = -load;
            *grip = float_at(game, kTable + 100u) + hot::psp_mul(load, float_at(game, kTable + 96u));
            return factor;
        }
    }
    return call_address(game, handler, {self, grip}).f0;
}

// Updates the bytes +0x734..+0x736 and the float +0x5A0 of the record self[8] from the record self[0xC]. When func_0893EB40(source + 0x270)
// answers non-zero and the source's limit is above record[0x590], only the bytes +0x734 and +0x735 are cleared.
GT_FUNCTION(0x0893B494u, update_level_bytes, Void, (Game &game, Ptr<Object_0893B494> self)) {
    GT_FRAME(0x20u);
    const Ptr<Object_0893B494_source> source = self->fC;
    const Ptr<Object_0893B494_record> record = self->record;
    const u32 halved_object = source + 0x270u;
    const float limit = psp_mul(static_cast<float>(static_cast<s32>(source->level)), float_of(0x3DD67750u));
    const u32 first = func_0893EB40(game, halved_object);
    if (first != 0u && !(limit <= record->f590)) {
        record->f734 = 0u;
        record->f735 = 0u;
        return;
    }
    float x = record->f584;
    if (1.0f < x) x = 1.0f;
    const float weight = record->weight;
    const float share = weight / (weight + record->f57C);
    const float excess = x - share;
    float magnitude = excess;
    if (excess < 0.0f) magnitude = -excess;
    float level = magnitude + share;
    if (record->f5F9 != 1u) level = psp_mul(level, 0.5f);
    if (func_0893EB40(game, halved_object) != 0u) level = psp_mul(level, 0.5f);
    const Ptr<Object_0893B494_table> table = &g_wheel_curve_table;
    const float full = float_of(0x42FE0000u);
    const auto half_sum = [](u32 value, u32 old) {
        const u32 sum = value + old;
        return static_cast<u32>(static_cast<s32>(sum + (sum >> 31u)) >> 1);
    };
    {
        const u32 old = record->f734;
        const s32 scaled = static_cast<s32>(truncated_word(psp_mul(psp_mul(level, full), table->f68)));
        record->f734 = half_sum(static_cast<u32>(scaled < 0x7F ? scaled : 0x7F), old);
    }
    float clamped = 0.0f;
    if (!(excess < 0.0f)) clamped = excess;
    float curve = 1.0f - (clamped / (1.0f - share));
    curve = psp_mul(curve, curve);
    curve = psp_mul(curve, curve);
    curve = psp_mul(curve, curve);
    curve = psp_mul(curve, curve);
    level = psp_mul(1.0f - curve, float_of(0x3F19999Au)) + float_of(0x3ECCCCCDu);
    if (func_0893EB40(game, halved_object) != 0u) level = psp_mul(level, 0.5f);
    const u32 old = record->f735;
    const u32 old_third = record->f736;
    const float old_float = record->f5A0;
    const s32 scaled = static_cast<s32>(truncated_word(psp_mul(psp_mul(level, full), table->f6C)));
    const u32 limited = scaled < 0x80 ? static_cast<u32>(scaled) : 0x7Fu;
    record->f735 = half_sum(limited, old);
    const float decayed = psp_mul(static_cast<float>(static_cast<s32>(old_third)), table->decay_factor);
    const s32 third = static_cast<s32>(truncated_word(decayed));
    record->f736 = third < 0x80 ? (static_cast<u32>(third) & 0xFFu) : 0x7Fu;
    record->f5A0 = psp_mul(old_float, table->f74);
}

GT_FUNCTION(0x0893B824u, apply_group_collision_impact, Void, (Game &game, Ptr<Car> self, u32 mode, u32 argument_value, float value)) {
    GT_FRAME(0x30u);
    const Ptr<CarState> record = self->state;
    s32 kind = record->balance_mode;
    if (kind == 4 && mode == 0u) {
        start_entry_countdown(game, self->world, record->slot_state[0u]);
        kind = record->balance_mode;
    }
    if (kind == 4 && mode < 2u) set_entry_value_if_unset(game, self->world, record->slot_state[0u]);

    float scaled = value;
    if (mode == 0u) {
        scaled = value / self->record->mass;
    } else if (mode == 1u) {
        scaled = hot::psp_mul(value, float_of(0x42C80000u));
    }
    const s32 whole = static_cast<s32>(truncated_word(scaled));  // trunc.w.s
    if ((mode == 0u && whole >= 4) || (mode == 1u && whole >= 0x28)) record->f74E = 0xDu;

    const u32 answer = record->countdown < 0xDu ? 1u : 0u;
    if (answer != 0u) raise_stored_level(game, self, mode, argument_value, value);

    float limited = hot::psp_mul(value, float_of(0x38D1B717u));
    if (!(float_of(0x3E4CCCCDu) <= limited)) return;
    if (float_of(0x3F800000u) < limited) limited = float_of(0x3F800000u);
    if (record->countdown != 0u && !(record->f744 <= limited)) return;
    record->countdown = 0x18u;
    record->f744 = limited;
}

GT_FUNCTION(0x0893B9C8u, keep_bytes_ordered, Void, (Game &game, Ptr<u8> high, Ptr<u8> low)) {
    const u32 low_value = *low;
    const u32 high_value = *high;
    if (high_value < low_value) return;
    if (high_value != 0xFFu) {
        *low = high_value + 1u;
        return;
    }
    const u32 result = low_value - 1u;
    *high = result;
}

// initialize_global_tables(): a one-time initialiser. keep_bytes_ordered(0x08CDDF03, 0x08CDDF04), then for the two rows r = 0x08CDDF08, 0x08CDDF18: keep_bytes_ordered(r + 2, r +
// 3) and keep_bytes_ordered(r + 0xA, r + 0xB); keep_bytes_ordered(0x08CDDF2D, 0x08CDDF2F); the byte at 0x08CDDEFA becomes 1 when it was 0; decode_record_to_floats(0x08CDDEF8).
// Then the five bytes b = 0x08CDDEF8 + 0x34 .. 0x38 give the floats 0x08CF2A14 + 0 = b[0x34] * 0.1f, +4 = b[0x35] * 2.7777777f (0x4031C71D), +8 = b[0x36] *
// 0.1f, +0xC = b[0x37] * 2.7777777f, +0x10 = b[0x38] * 0.1f. Returns nothing.
// Branches the compared cases do not take (checked against the asm by hand, branch targets and delay slots included): see the PR.
GT_FUNCTION(0x0893BA0Cu, initialize_global_tables, Void, (Game &game)) {
    GT_FRAME(0x20u);
    constexpr u32 kBlock = &g_global_tables_block;
    constexpr u32 kOut = &g_load_speed_factors;
    keep_bytes_ordered(game, table_ordered_bytes_start, table_ordered_bytes_end);
    for (u32 row = 0u; row != 2u; ++row) {
        const Ptr<Object_0893BA0C_r> entry = kBlock + 0x10u + 0x10u * row;
        keep_bytes_ordered(game, address_of(entry->f2), address_of(entry->f3));
        keep_bytes_ordered(game, address_of(entry->fA), address_of(entry->fB));
    }
    keep_bytes_ordered(game, table_ordered_bytes_start_2, table_ordered_bytes_end_2);
    if (u8_at(game, kBlock + 2u) == 0u) put8(game, kBlock + 2u, 1u);
    decode_record_to_floats(game, kBlock);
    const float tenth = std::bit_cast<float>(0x3DCCCCCDu);
    const float hundred_over_36 = std::bit_cast<float>(0x4031C71Du);
    const float byte_38 = static_cast<float>(u8_at(game, kBlock + 0x38u));
    const float byte_34 = static_cast<float>(u8_at(game, kBlock + 0x34u));
    const float byte_35 = static_cast<float>(u8_at(game, kBlock + 0x35u));
    const float byte_37 = static_cast<float>(u8_at(game, kBlock + 0x37u));
    const float byte_36 = static_cast<float>(u8_at(game, kBlock + 0x36u));
    put_float(game, kOut + 0x10u, hot::psp_mul(byte_38, tenth));
    put_float(game, kOut + 4u, hot::psp_mul(byte_35, hundred_over_36));
    put_float(game, kOut + 0xCu, hot::psp_mul(byte_37, hundred_over_36));
    put_float(game, kOut + 8u, hot::psp_mul(byte_36, tenth));
    put_float(game, kOut, hot::psp_mul(byte_34, tenth));
}

// update_wheel_tyre_forces(this): each wheel's (get_indexed_state_member) tyre forces — a hold counter +0x10C (12 frames after the
// load +0x54 drops to 0, cleared when func_08955380 holds) keeps them on; then from the wheel's velocity
// (get_indexed_member +0xC / +0x10) against its axes (+0x2C / +0x30) and the tyre table (get_slot_by_row_and_column of the
// setup +0xC with the compound +0xE9): lateral +0x104, longitudinal +0x100 (slip past +0x34) and the
// heat +0x108 over +0x264; all three cleared while off.
GT_FUNCTION(0x0893BB3Cu, update_wheel_tyre_forces, Void, (Game &game, Ptr<Car> self)) {
    const Ptr<CarRecord> setup = self->record;
    GT_FRAME(0x20u);
    for (u32 i = 0u; i < 4u; ++i) {
        const Ptr<Object_0893BB3C_wheel> wheel = get_indexed_state_member(game, self, i);
        const auto clear = [&] {
            wheel->f108 = 0.0f;
            wheel->f100 = 0.0f;
            wheel->f104 = 0.0f;
        };
        if (func_08955380(game, self) != 0u) {
            wheel->f10C = 0u;
        } else if (wheel->f54 == 0.0f) {
            const u32 hold = wheel->f10C;
            if (hold == 0u) {
                clear();
                continue;
            }
            wheel->f10C = static_cast<u8>(static_cast<u8>((hold - 1u)));
        } else {
            wheel->f10C = 12u;
        }
        if (wheel->f10C == 0u) {
            clear();
            continue;
        }
        const Ptr<Object_0893BB3C_tyre> tyre = get_slot_by_row_and_column(game, setup, i, wheel->column_index);
        const Ptr<Object_0893BB3C_velocity> velocity = get_indexed_member(game, self, i);
        const float ax = wheel->first_scale, az = wheel->second_scale;
        float lateral = hot::psp_mul(velocity->f10, ax) + hot::psp_mul(velocity->velocity_z, az);
        if (lateral < 0.0f) lateral = -lateral;
        wheel->f104 = hot::psp_mul(lateral, tyre->lateral_factor);
        const float along = hot::psp_mul(velocity->f10, az) - hot::psp_mul(velocity->velocity_z, ax);
        float slip = along - wheel->reference;
        if (along < 0.0f) slip = -slip;
        wheel->f100 = hot::psp_mul(slip, float_at(game, tyre + (slip < 0.0f ? 596u : 600u)));
        const float heat = wheel->heat - tyre->heat_reference;
        wheel->f108 = 0.0f < heat ? hot::psp_mul(heat, tyre->heat_factor) : 0.0f;
    }
}

// 0x0893BCDC (a0 = object, a1 = out1, a2 = out2): two scaled, clamped factors from the floats at +0x54 and +0x34 (|x|): out1 =
// 0x08CF2A14[0] * clamp(f[+0x54] * k - 0.25, 0.2, 1) * clamp((|f[+0x34]| - 1.389) * m, 0, 1); out2 = the piecewise-linear curve
// of |f[+0x34]| over the table entries 0x08CF2A14[1..4] (values [2] .. [4]). v0 = 0x08CF2A14, f0 = out2.
GT_FUNCTION(0x0893BCDCu, compute_load_speed_factors, Word, (Game &game, Ptr<Wheel> object, Ptr<float> out1, Ptr<float> out2)) {
    float level = hot::psp_mul(object->load, float_of(0x39D5FEBFu));
    float low = level - float_of(0x3E800000u);
    const float floor_value = float_of(0x3E4CCCCDu);
    if (low < floor_value) low = floor_value;
    else if (1.0f < low) low = 1.0f;
    float speed = object->speed;
    if (speed < 0.0f) speed = -speed;
    float factor = speed - float_of(0x3FB1C71Du);
    factor = hot::psp_mul(factor, float_of(0x3E1374BCu));
    if (factor < 0.0f) factor = 0.0f;
    else if (1.0f < factor) factor = 1.0f;
    float product = hot::psp_mul(low, factor);
    const Ptr<Object_0893BCDC_result> table = &g_load_speed_factors;
    product = hot::psp_mul(product, table->f0);
    *out1 = product;
    const float begin = table->begin_speed;
    float result;
    if (speed <= begin) {
        result = table->f8;
    } else {
        const float end = table->end_speed;
        if (end <= speed) {
            result = table->f10;
        } else {
            const float from = table->f8;
            const float to = table->f10;
            float offset = speed - begin;
            const float span = end - begin;
            const float range = to - from;
            offset = hot::psp_mul(offset, range);
            offset = offset / span;
            result = from + offset;
        }
    }
    *out2 = result;
    return table;
}

GT_FUNCTION(0x0893BE10u, func_0893BE10, Float, (Game &game, Ptr<Car> self)) {
    return self->state->f738;
}

// Over the four wheel records get_indexed_state_member(self, i): the first two that have f54 != 0 add f88 / f8C / f3C^2 into sums (counted); the first sum, scaled by
// (mean square + 0.1) and made positive, and the second, both bounded, give `from_sums`. For each record whose byte f10C is 0 get_wheel_negated_value(self, i) feeds a
// limited level into state->f744 (byte f74A = 0x12 when raised). After count_down_and_clear a target level (0, or state->f744 + 0.25), a sum over the records
// (from fE0, f40 and the state's fD flag) and one over records 0..1 whose byte fE9 is 1 / 0xA / 0xB / 0x15 give a clamped blend; *flag_out = 1 when the
// second of these is positive; state->f738 / f73C are stepped toward the blend by a spring.
GT_FUNCTION(0x0893BE1Cu, update_wheel_spring_blend, Void, (Game &game, Ptr<Car> self, Ptr<u8> flag_out)) {
    GT_FRAME(0x40u);
    float f88_total = 0.0f, f8C_total = 0.0f, f3C_squares = 0.0f;
    u32 used = 0u;
    const Ptr<CarState> state = self->state;
    for (u32 index = 0u; index != 4u; ++index) {
        const Ptr<Object_0893BB3C_wheel> record = get_indexed_state_member(game, self, index);
        if (index >= 2u) continue;
        if (record->f54 == 0.0f) continue;
        const float f3C = record->f3C;
        f8C_total = f8C_total + record->f8C;
        f88_total = f88_total + record->f88;
        ++used;
        f3C_squares = f3C_squares + hot::psp_mul(f3C, f3C);
    }
    if (used != 0u) {
        const float mean_square = f3C_squares / static_cast<float>(signed_of(used));
        f88_total = hot::psp_mul(f88_total, mean_square + 0.1f);
    }
    if (f88_total < 0.0f) f88_total = -f88_total;
    const float third = std::bit_cast<float>(0x3EAA7EFAu);
    float from_f88 = hot::psp_mul(f88_total, std::bit_cast<float>(0x3A2A7EFAu));
    if (third < from_f88) from_f88 = third;
    const float scaled_f8C = hot::psp_mul(f8C_total, std::bit_cast<float>(0x3855FEBFu));
    float from_f8C = hot::psp_mul(scaled_f8C, scaled_f8C);
    if (third < from_f8C) from_f8C = third;
    const float from_sums = from_f8C + from_f88;
    for (u32 index = 0u; index != 4u; ) {
        const Ptr<Object_0893BE1C_record> record = get_indexed_state_member(game, self, index);
        const u32 flagged = record->f10C;
        const u32 current = index;
        ++index;
        if (flagged != 0u) continue;
        const float level = get_wheel_negated_value(game, self, current);
        float raised = level;
        if (0.0f < level) {
            raised = hot::psp_mul(level - 0.35f, 0.25f);
            if (0.3f < raised) raised = 0.3f;
        }
        if (state->f744 < raised) {
            state->f744 = raised;
            state->countdown = 0x12u;
        }
    }
    count_down_and_clear(game, self);
    const float held = state->f744;
    float target = 0.0f;
    if (0.01f < held) target = held + 0.25f;
    float fE0_sum = 0.0f, f54_sum = 0.0f;
    for (u32 index = 0u; index != 4u; ++index) {
        const Ptr<Object_0893BB3C_wheel> record = get_indexed_state_member(game, self, index);
        if (state->engine_stopped != 0u) continue;
        const float fE0 = record->fE0;
        const bool first_pair = index < 2u;
        if (0.0f < fE0) {
            float part = 0.0f;
            if (record->f10C != 0u) part = fE0 / 19600.0f;
            const float scaled_f40 = hot::psp_mul(record->heat, 0.072f);
            if (0.4f < scaled_f40) part = part + hot::psp_mul(scaled_f40 - 0.2f, 0.2f);
            if (1.0f < part) part = 1.0f;
            fE0_sum = fE0_sum + part;
        }
        if (!first_pair) continue;
        const u32 kind = record->column_index;
        if (kind != 1u && kind != 0xAu && kind != 0xBu && kind != 0x15u) continue;
        const float load = record->f54;
        const float speed = state->speed;
        float share = hot::psp_mul(load / 2940.0f, hot::psp_mul(speed, 0.015625f));
        if (share < 0.0f) share = -share;
        if (0.25f < share) share = 0.25f;
        f54_sum = f54_sum + share;
    }
    float lowest = hot::psp_mul(from_sums, 1.5f);
    if (0.3f < lowest) lowest = 0.3f;
    float from_fE0 = hot::psp_mul(fE0_sum, 2.5f);
    if (0.4f < from_fE0) from_fE0 = 0.4f;
    float from_f54 = f54_sum + f54_sum;
    if (0.5f < from_f54) from_f54 = 0.5f;
    const u32 positive = 0.0f < from_f54 ? 1u : 0u;
    float blend = from_fE0 + from_f54;
    *flag_out = positive;
    if (blend < lowest) blend = lowest;
    if (blend < target) blend = target;
    // damped spring from f738 (value) and f73C (its rate of change) toward the blend
    const float value = state->f738;
    const float change = state->f73C;
    const float step = std::bit_cast<float>(0x3C88AB7Cu);
    const float acceleration = hot::psp_mul(blend - value, 1000.0f) + hot::psp_mul(change, -50.0f);
    const float next_change = change + hot::psp_mul(acceleration, step);
    const float moved = hot::psp_mul(next_change, step);
    state->f73C = next_change;
    state->f738 = value + moved;
    float_before(game, target);
}

} // namespace gt::game
