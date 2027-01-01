// Structured rewrites of functions from 08B8A338 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CB7.hpp"
#include "gt/globals/08CBE.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/08A7.hpp"
#include "gt/types/0881.hpp"
#include "gt/types/08A5.hpp"
#include "gt/types/08B8.hpp"
#include "gt/types/08B9.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0881.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B8A338 {

using namespace gt::game::structured;

namespace {

// Order of the (float key, signed tag) records at two addresses: by key, then by tag.
static bool record_less_430(Game &game, u32 left, u32 right) {
    const float left_key = float_at(game, left), right_key = float_at(game, right);
    if (left_key < right_key) return true;
    if (right_key < left_key) return false;
    return s32_at(game, left + 4u) < s32_at(game, right + 4u);
}

} // namespace

} // namespace st_08B8A338
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08B8A338;

// Tears down the object in a1 (null: nothing): 0x0881A774, then 0x088A7548 on its thirty 8-byte slots from +0x43C downwards,
// then the tail call 0x08B64654(object).
GT_FUNCTION(0x08B8A338u, Class_08CBE560_destroy_with_thirty_slots, Void, (Game &game, Ptr<u32>, Ptr<Object_0881A774> object)) {
    if (object == 0u) return;
    {
        GT_FRAME(0x10u);
        free_member_buffer(game, object);
        const Ptr<Object_0881AFA0_1> slots = address_of(object->slots[0u]);
        const u32 slots_end = object + 0x444u;
        if (slots != 0u) {
            u32 slot = slots_end - 8u;
            for (u32 i = 0u; i < 30u; ++i, slot -= 8u) release_info_and_object(game, slot);
        }
    }
    operator_delete(game, object);
}

// Writes `size` (t0) bytes from `source` (a3) at `offset` (a1) into the buffer of a0, after 0x08B8634C(a0, offset, a2, size) has
// made room. Returns a0.
GT_FUNCTION(0x08B8A43Cu, replace_string_range, Void, (Game &game, Ptr<u32> object, u32 offset, u32 range, Ptr<u8> source, u32 size)) {
    GT_FRAME(0x20u);
    mutate_string_gap(game, pointer_cast<Object_08B8634C>(object), offset, range, size);
    if (size != 0u) {
        const Ptr<Object_0880D054_2> destination = *object + offset;
        if (size == 1u) {
            destination->buffer[0u] = *source;
        } else {
            gt_libc_memcpy(game, destination, source, size);
        }
    }
}

// For each 24-byte record in [a0, a1): 0x08B8A644(begin of its buffer +8, end +0xC, a frame slot), then the buffer (when there is
// one) is freed with 0x08A5BC54(buffer, capacity end +0x10 - buffer rounded down to even, 4).
GT_FUNCTION(0x08B8A9E0u, destroy_record_range, Void, (Game &game, Ptr<Object_08B8A9E0> record, u32 end)) {
    GT_FRAME(0x20u);
    for (; record != end; ++record) {
        func_08B8A644(game, record->f8, record->fC);
        const u32 buffer = record->f8;
        if (buffer != 0u) free_memory(game, buffer);
    }
}

// Makes a 0x18-byte object (vtable 0x08CBEB68, +0x14 = a3), wraps it in a smart pointer on the frame, hands that to
// 0x08A7C5C8(a0, pointer) and destroys the pointer.
GT_FUNCTION(0x08B8D470u, register_named_value_member, Word, (Game &game, Ptr<Object_08808D54> owner, u32 text, u32, u32 value)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(Object_08A69B3C, name, 8u);
    GT_LOCAL(Object_08A7C5C8_1, holder, 4u);
    Symbol_from_text(game, &name, text);
    const Ptr<Object_08B8D388> object = allocate_memory(game, 0x18u, 4u);
    Class_08CD4730_construct(game, address_of(object->method_table), address_of(name));
    object->method_table = methods_08CBEB68;
    object->f14 = value;
    Symbol_release(game, &name.symbol);
    local_0 = object;
    func_08A5D414(game, &holder.value_holder, address_of(local_0));
    call_method_with_resolved_value(game, owner, &holder);
    return gt_core_holder_destroy(game, &holder.value_holder);
}

// Deleting destructor of a0: calls virtual +4 of the child at +0x38 (when set), runs the base destructor 0x08A7D4E4 and frees the
// 0x3C bytes with 0x08A5BC54.
GT_FUNCTION(0x08B8E0D8u, stObject_destroy_and_free, Void, (Game &game, Ptr<stObject> object)) {
    {
        GT_FRAME(0x10u);
        const u32 child = object->child;
        object->method_table = methods_of_stObject;
        if (child != 0u) call_virtual(game, child, 4u, {child});
        object->method_table = methods_of_stType;
        hModule_destroy_2(game, pointer_cast<hModule>(object));
    }
    free_memory(game, object);
}

// Erases from a vector (a0, end at +4) of 8-byte elements: moves [a2, end) down to a1, calls 0x08B90DA0 on what is left over and
// pulls the end back. Returns a1.
GT_FUNCTION(0x08B90DB0u, erase_eight_byte_element_range, Void, (Game &game, Ptr<Object_088676F0_2> vector, Ptr<Object_08B90DA0> first, Ptr<Object_08B90DB0_2> last)) {
    GT_FRAME(0x20u);
    const s32 count = signed_of(vector->end - last) >> 3;
    Ptr<Object_08B90DA0> destination = first;
    Ptr<Object_08B90DB0_2> source = last;
    for (s32 i = 0; i < count; ++i, ++source, ++destination) {
        const u32 low = source->low_word;
        const u32 high = source->high_word;
        destination->f0 = low;
        destination->high_word = high;
    }
    func_08B90DA0(game, destination, vector->end);
    vector->end -= ((last - first) & ~7u);
}

// Unguarded insertion into an ascending run of (float key, signed tag) records that ends at a0: the larger records move up one
// place and the record at object goes into the hole.
GT_FUNCTION(0x08B92A3Cu, insert_record_unguarded, Void, (Game &game, Ptr<Object_08B92A3C> hole, Ptr<Object_08B92A3C_1> object)) {
    const float key = object->key;
    const u32 tag = object->tag;
    for (;;) {
        const Ptr<Object_08B92A3C> previous = hole - 8u;
        const float previous_key = previous->key;
        u32 previous_tag;
        if (key < previous_key) {
            previous_tag = previous->tag;
        } else {
            if (previous_key < key) break;
            previous_tag = previous->tag;
            if (signed_of(tag) >= signed_of(previous_tag)) {
                break;
            }
        }
        const u32 previous_bits = bits(previous->key);
        hole->tag = previous_tag;
        bits(hole->key) = previous_bits;
        hole = previous;
    }
    hole->key = key;
    hole->tag = tag;
}

// Quicksort partition of the (float key, signed tag) records in [a0, a1) around the pivot record at object. Returns the cut.
GT_FUNCTION(0x08B92AA4u, partition_around_pivot, Word, (Game &game, Ptr<Object_08B92AA4> up, u32 down, Ptr<Object_08B92AA4_2> object)) {
    const float pivot_key = object->key;
    const s32 pivot_tag = object->tag;
    for (;;) {
        float up_key = up->key;
        while (up_key < pivot_key || (!(pivot_key < up_key) && signed_of(up->tag) < pivot_tag)) {
            ++up;
            up_key = up->key;
        }
        for (;;) {
            down -= 8u;
            const float down_key = Ptr<Object_08B929A0_1>(down)->key;
            if (pivot_key < down_key) continue;
            if (down_key < pivot_key || pivot_tag >= signed_of(Ptr<Object_08B929A0_1>(down)->tag)) break;
        }
        if (up >= down) break;
        const u32 low = bits(Ptr<Object_08B929A0_1>(down)->key);
        const u32 high = Ptr<Object_08B929A0_1>(down)->tag;
        const u32 up_tag = up->tag;
        bits(up->key) = low;
        up->tag = high;
        ++up;
        Ptr<Object_08B929A0_1>(down)->tag = up_tag;
        Ptr<Object_08B929A0_1>(down)->key = up_key;
    }
    return up;
}

// Insertion sort of the (float key, signed tag) records in [a0, a1): a record below the first one shifts the whole run up and
// goes to the front, any other is inserted by 0x08B92A3C.
GT_FUNCTION(0x08B92C28u, insertion_sort_float_tag_records, Void, (Game &game, Ptr<Object_08B92C28> first, u32 end)) {
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08B92A3C_1, local_0, 0u);
    if (first == end) return;
    for (u32 next = first + 8u; next != end; next += 8u) {
        const float key = float_at(game, next);
        const float first_key = first->key;
        const u32 tag = word(game, next + 4u);
        bool to_front = key < first_key;
        if (!to_front && !(first_key < key)) {
            to_front = signed_of(tag) < signed_of(first->tag);
        }
        if (to_front) {
            const s32 count = signed_of(next - first) >> 3;
            u32 source = next;
            for (s32 i = 0; i < count; ++i) {
                source -= 8u;
                const u32 low = word(game, source);
                const u32 high = word(game, source + 4u);
                put(game, source + 8u, low);
                put(game, source + 12u, high);
            }
            first->tag = tag;
            first->key = key;
        } else {
            local_0.tag = tag;
            local_0.key = key;
            insert_record_unguarded(game, next, &local_0);
        }
    }
}

// Final insertion sort of [a0, a1): up to 16 records go straight to 0x08B92C28; otherwise the first 16 are sorted by it and each
// later one is inserted with 0x08B92A3C.
GT_FUNCTION(0x08B92D1Cu, final_insertion_sort, Void, (Game &game, Ptr<Object_08B92C28> first, u32 end)) {
    {
        GT_FRAME(0x20u);
        GT_LOCAL(Object_08B92A3C_1, local_0, 0u);
        if ((signed_of(end - first) >> 3) >= 17) {
            const Ptr<Object_08B92A3C> middle = address_of(first->middle_entry);
            insertion_sort_float_tag_records(game, first, middle);
            for (Ptr<Object_08B92A3C> next = middle; next != end; ++next) {
                const u32 high = next->tag;
                const u32 low = bits(next->key);
                bits(local_0.key) = low;
                local_0.tag = high;
                insert_record_unguarded(game, next, &local_0);
            }
            return;
        }
    }
    insertion_sort_float_tag_records(game, first, end);
}

// Heap sort of the (float key, tag) records in [a0, a1): the top goes to the end and 0x08B92850 sifts the record it displaced
// into the smaller heap.
GT_FUNCTION(0x08B92DB0u, sort_float_tag_heap, Void, (Game &game, Ptr<Object_08B929A0> first, u32 last)) {
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08B92850_3, local_0, 0u);
    s32 bytes = signed_of(last - first);
    if ((bytes >> 3) < 2) {
        return;
    }
    s32 count;
    do {
        last -= 8u;
        const u32 tag = Ptr<Object_08B929A0_1>(last)->tag;
        const float key = Ptr<Object_08B929A0_1>(last)->key;
        const u32 top_low = bits(first->key);
        local_0.tag = tag;
        local_0.key = key;
        const u32 top_high = first->tag;
        bits(Ptr<Object_08B929A0_1>(last)->key) = top_low;
        Ptr<Object_08B929A0_1>(last)->tag = top_high;
        bytes -= 8;
        count = bytes >> 3;
        adjust_float_tag_heap(game, pointer_cast<Object_08B92790>(first), 0u, static_cast<u32>(count), &local_0);
    } while (count >= 2);
}

// Introsort loop over the (float key, signed tag) records in [a0, a1) with depth limit a2: median-of-three pivot, partition by
// 0x08B92AA4, recurse on the right part and loop on the left; out of depth, tail call 0x08B92E58 (heap sort).
GT_FUNCTION(0x08B92F48u, introsort_float_tag_pairs, Void, (Game &game, Ptr<Object_08B929A0> first, Ptr<Object_08B929A0_1> last, u32 depth_limit)) {
    {
        GT_FRAME(0x30u);
        s32 count = signed_of(last - first) >> 3;
        if (count < 17) {
            return;
        }
        if (depth_limit == 0u) {
        } else {
            u32 depth = depth_limit;
            u32 rounds = 0u;
            for (;;) {
                const Ptr<Object_08B929A0> middle = first + static_cast<u32>(count / 2) * 8u;
                const Ptr<Object_08B929A0> final = last - 8u;
                --depth;
                u32 pivot;
                if (record_less_430(game, first, middle)) {
                    if (record_less_430(game, middle, final)) pivot = middle;
                    else pivot = record_less_430(game, first, final) ? final : first;
                } else {
                    if (record_less_430(game, first, final)) pivot = first;
                    else pivot = record_less_430(game, middle, final) ? final : middle;
                }
                const u32 high = Ptr<Object_08B929A0>(pivot)->tag;
                const u32 low = bits(Ptr<Object_08B929A0>(pivot)->key);
                put(game, frame.at(4u), high);
                put(game, frame.at(0u), low);
                const Ptr<Object_08B929A0_1> cut = partition_around_pivot(game, pointer_cast<Object_08B92AA4>(first), last, frame.at(0u));
                introsort_float_tag_pairs(game, pointer_cast<Object_08B929A0>(cut), last, depth);
                last = cut;
                count = signed_of(last - first) >> 3;
                if (count < 17) {
                    return;
                }
                if (++rounds == depth_limit) {
                    break;
                }
            }
        }
    }
    partial_sort_float_tag_pairs(game, first, last, last);
}

} // namespace gt::game
