// Structured rewrites of functions from 08C3DB24 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CD7.hpp"
#include "gt/types/08AF.hpp"
#include "gt/types/08B1.hpp"
#include "gt/types/08C3.hpp"
#include "gt/types/08C4.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BC.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Releases a GUI object (a1): destroys it through 0x08AD6950 when it is non-null, then tail-calls the shared release 0x08B64654.
GT_FUNCTION(0x08C3DB24u, Class_08CD6CF0_destroy_and_delete_object, Void, (Game &game, Ptr<u32>, Ptr<Object_08AD6950> object)) {
    if (object == 0u) return;
    {
        GT_FRAME(0x10u);
        destroy_gui_object_children(game, object);
    }
    operator_delete(game, object);
}

// Fills count 8-byte pairs at destination with the pair pointed to by source; returns destination.
GT_FUNCTION(0x08C3E19Cu, fill_pairs, Void, (Game &game, Ptr<Object_08C3E19C> destination, u32 count, Ptr<Object_08C3E19C_2> source)) {
    const u32 low = source->low;
    const u32 high = source->high;
    if (count == 0u) return;
    Ptr<Object_08C3E19C> cursor = destination;
    for (u32 index = 0u; index != count; ++index) {
        cursor->low = low;
        cursor->high = high;
        ++cursor;
    }
}

// Prepares a copy (0x08C402FC), then builds each of the count 32-byte elements of the array at source+0 in place with 0x08AF7684.
GT_FUNCTION(0x08C40554u, rebase_marked_record_array, Void, (Game &game, Ptr<Object_08AF7460_1> self, Ptr<Object_08C402FC_1> source, u32 count)) {
    GT_FRAME(0x20u);
    prepare_array_relocation_copy(game, self, source);
    Ptr<Object_08AF7684> array = source->array;
    if (array == 0u) {
        return;
    }
    if (count == 0u) {
        return;
    }
    for (u32 index = 0u;;) {
        rebase_and_mark_nonempty(game, array + index * 32u, self);
        ++index;
        if (count == index) break;
        array = source->array;
    }
}

// out[i] = 1.0f when a[i] < b[i] else 0.0f for the three float components (NaN compares false); leaves f0 = b[2] and v0 = out + 8.
GT_FUNCTION(0x08C465ECu, compare_less_componentwise, Void, (Game &game, Ptr<Vector3> out, Ptr<Vector3> a, Ptr<Vector3> b)) {
    out->x = a->x < b->x ? 1.0f : 0.0f;
    out->y = a->y < b->y ? 1.0f : 0.0f;
    const float third = b->z;
    out->z = a->z < third ? 1.0f : 0.0f;
}

// Copies 16-bit elements from [first, end) to destination (skipping stores when destination is null); returns destination advanced by the count.
GT_FUNCTION(0x08C46FA4u, copy_halfwords_2, Word, (Game &game, Ptr<u16> first, u32 end, Ptr<u16> destination)) {
    Ptr<u16> source = first;
    while (source != end) {
        if (destination != 0u) *destination = *source;
        ++source;
        ++destination;
    }
    return destination;
}

// Fills [first, end) with the sign-extended halfword at source; v0 is first (or untouched when the range is empty).
GT_FUNCTION(0x08C4AF08u, fill_halfword_range_3, Void, (Game &game, Ptr<u16> first, u32 end, Ptr<s16> source)) {
    const s32 value = *source;
    if (end == first) return;
    Ptr<u16> cursor = first;
    do {
        *cursor = static_cast<u32>(value);
        ++cursor;
    } while (end != cursor);
}

// Copies 16-bit elements from [first, end) to destination (skipping stores when destination is null); returns destination advanced by the count.
GT_FUNCTION(0x08C4AF2Cu, copy_halfword_range_3, Void, (Game &game, Ptr<u16> first, u32 end, Ptr<u16> destination)) {
    Ptr<u16> source = first;
    while (source != end) {
        if (destination != 0u) *destination = *source;
        ++source;
        ++destination;
    }
}

// Initialises a GUI object (`self`): calls 0x08B2B6A4, stores vtable 0x08CD7EB0 at its head, then tail-calls 0x08C4C964.
GT_FUNCTION(0x08C4C9DCu, Class_08CD7EB0_construct, Void, (Game &game, Ptr<Object_08C4C920> self, u32 second_argument, u32 third_argument, u32 fourth_argument)) {
    {
        GT_FRAME(0x10u);
        Class_08CDA6F0_construct_3(game, pointer_cast<Object_08AD68C8>(self), second_argument, third_argument, fourth_argument);
        self->method_table = methods_08CD7EB0;
    }
    Class_08CD7EB0_build_free_list(game, self);
}

// Decrements the counter at object+8; when it wraps to -1 tail-calls 0x08B64654(object).
GT_FUNCTION(0x08C4CB9Cu, Class_08CD9298_release_reference, Void, (Game &game, u32, Ptr<Object_08C4CB9C_1> object)) {
    const u32 count = object->reference_count - 1u;
    object->reference_count = count;
    if (count == 0xFFFFFFFFu) operator_delete(game, object);
}

// Stores a value byte (value_word) into the typed value a0 according to its type tag; returns 1 when stored, 0 when no tag matched.
GT_FUNCTION(0x08C4D2E4u, set_value_from_byte, Word, (Game &game, Ptr<Object_08B19E30> self, u32 value_word)) {
    GT_FRAME(0x20u);
    const u32 value = value_word & 0xFFu;
    const s32 signed_value = static_cast<s8>(value);
    const u32 tag = self->tag;
    if (tag == static_cast<u32>(get_holding_thread_record(game))) {
        const Ptr<Object_08C4D2E4_data> data = self->f4;
        if (data != 0u) {
            data->low_word = static_cast<float>(value);
            return 1u;
        }
    }
    if (self->tag == get_64_bit_value_type_tag(game)) {
        const Ptr<Object_08C4D2E4_data> data = self->f4;
        if (data != 0u) {
            const u64 both = convert_int_to_double(game, static_cast<u32>(signed_value));
            u32 low = static_cast<u32>(both);
            u32 high = static_cast<u32>(both >> 32);
            if (signed_value < 0) {
                const u64 both_2 = double_add(game, low, high, 0u, 0x40700000u);
                low = static_cast<u32>(both_2);
                high = static_cast<u32>(both_2 >> 32);
            }
            bits(data->low_word) = low;
            data->high_word = high;
            return 1u;
        }
    }
    if (self->tag == get_signed_char_type(game)) {
        const Ptr<Object_08C4D2E4_data> data = self->f4;
        if (data != 0u) {
            put8(game, data, value);
            return 1u;
        }
    }
    if (self->tag == get_unsigned_char_type(game)) {
        const Ptr<Object_08C4D2E4_data> data = self->f4;
        if (data != 0u) {
            put8(game, data, value);
            return 1u;
        }
    }
    if (self->tag == get_signed_short_type(game)) {
        const Ptr<Object_08C4D2E4_data> data = self->f4;
        if (data != 0u) {
            put16(game, data, value);
            return 1u;
        }
    }
    if (self->tag == func_08BC444C(game)) {
        const Ptr<Object_08C4D2E4_data> data = self->f4;
        if (data != 0u) {
            put16(game, data, value);
            return 1u;
        }
    }
    if (self->tag == get_signed_int_type(game)) {
        const Ptr<Object_08C4D2E4_data> data = self->f4;
        if (data != 0u) {
            bits(data->low_word) = value;
            return 1u;
        }
    }
    if (self->tag == static_cast<u32>(func_08B9E8D4(game))) {
        const Ptr<Object_08C4D2E4_data> data = self->f4;
        if (data != 0u) {
            bits(data->low_word) = value;
            return 1u;
        }
    }
    if (self->tag == func_08BC415C(game)) {
        const Ptr<Object_08C4D2E4_data> data = self->f4;
        if (data != 0u) {
            bits(data->low_word) = value;
            data->high_word = 0u;
            return 1u;
        }
    }
    if (self->tag == func_08BC3FE4(game)) {
        const Ptr<Object_08C4D2E4_data> data = self->f4;
        if (data != 0u) {
            bits(data->low_word) = value;
            data->high_word = 0u;
            return 1u;
        }
    }
    if (self->tag == static_cast<u32>(get_current_thread_record(game))) {
        const Ptr<Object_08C4D2E4_data> data = self->f4;
        if (data != 0u) {
            put8(game, data, value);
            return 1u;
        }
    }
    if (self->tag == func_08BC4A2C(game)) {
        const Ptr<Object_08C4D2E4_data> data = self->f4;
        if (data != 0u) {
            put8(game, data, value);
            return 1u;
        }
    }
    return 0u;
}

} // namespace gt::game
