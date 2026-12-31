// Structured rewrites of functions from 08B653DC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C96.hpp"
#include "gt/globals/08CB6.hpp"
#include "gt/globals/08CDC.hpp"
#include "gt/types/08B7.hpp"
#include "gt/types/08B6.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Unpacks the 64-bit values {a, b} and {c, d} (0x08B72314) and, when both class words are at least 2, answers 0x08B72440 on
// the two records; otherwise -1.
static u32 compare_unpacked_426(Game &game, u32 value, u32 first_high, u32 second_low, u32 second_high) {
    const u32 a = value;
    const u32 b = first_high;
    const u32 c = second_low;
    const u32 d = second_high;
    GT_FRAME(0x50u);
    GT_LOCAL(Object_08B72314, local_0, 0u);
    GT_LOCAL(Object_08B72314, local_8, 8u);
    GT_LOCAL(Object_08B72314_1, first, 0x10u);
    GT_LOCAL(Object_08B72314_1, second, 0x28u);
    local_0.low_word = a;
    local_0.high_word = b;
    local_8.low_word = c;
    local_8.high_word = d;
    unpack_double(game, &local_0, &first);
    unpack_double(game, &local_8, &second);
    if (first.value_class < 2u || second.value_class < 2u) {
        return 0xFFFFFFFFu;
    }
    return compare_unpacked_numbers(game, pointer_cast<Object_08B72440>(&first), pointer_cast<Object_08B72440_1>(&second));
}

// Hands each node of the list at owner+0x18 to 0x08B64654, stopping at the first one 0x08B60804(node + 0xC, -1) reports as
// still in use; the head is then cleared.
GT_FUNCTION(0x08B653DCu, release_callback_list, Void, (Game &game, Ptr<Object_08B6534C> owner)) {
    GT_FRAME(0x10u);
    Ptr<Object_08B6534C_node> node = owner->callback_list;
    while (node != 0u) {
        if (exchange_and_add(game, address_of(node->reference_count), 0xFFFFFFFFu) != 0u) break;
        const Ptr<Object_08B6534C_node> next = node->next;
        operator_delete(game, node);
        node = next;
    }
    owner->callback_list = 0u;
}

// Destructor of the object in a0: sets its vtable, empties its list, releases the pointer at +0x68 (unless it is the inline
// one at +0x24), destroys the member at +0x6C and ends in 0x08B64654(object).
GT_FUNCTION(0x08B6553Cu, IosBase_destroy_and_free, Void, (Game &game, Ptr<Object_08B6534C> object)) {
    {
        GT_FRAME(0x10u);
        const Saved callers(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
        object->method_table = methods_08CDC1B8;
        invoke_event_callbacks(game, object, 0u);
        release_callback_list(game, object);
        const Ptr<Object_08B6543C_member> pointer = object->records;
        if (pointer != object + 0x24u) {
            if (pointer != 0u) operator_delete_array(game, pointer);
            object->records = 0u;
        }
        release_reference_3(game, address_of(object->locale));
    }
    operator_delete(game, object);
}

// Allocates a 0x10-byte node and links it at the head of the list at a0+0x18; a1 and a2 are stored at +4 and +8.
GT_FUNCTION(0x08B65608u, push_callback_node_2, Word, (Game &game, Ptr<Object_08B65608> list, u32 field_4, u32 field_8)) {
    GT_FRAME(0x10u);
    const Saved callers(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}});
    const Ptr<Object_08B65608_result> node = static_cast<u32>(operator_new(game, 0x10u));
    const Ptr<Object_08B65608_result> head = list->head;
    node->f4 = field_4;
    node->f0 = head;
    node->f8 = field_8;
    list->head = node;
    node->fC = 0u;
    return node;
}

// Sets the state words of the object in a0, then builds a local object, hands it to the member at +0x6C and destroys it.
GT_FUNCTION(0x08B658FCu, initialize_format_state, Void, (Game &game, Ptr<Object_08B658FC> object)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08B5C450, local_0, 0u);
    object->f4 = 6u;
    object->fC = 0x1002u;
    object->f8 = 0u;
    retain_global_object_reference(game, &local_0);
    assign_retain_release_reference(game, address_of(object->reference), pointer_cast<Object_08B5D1E0_1>(&local_0));
    release_reference_3(game, &local_0);
}

// a0 = an answer, a1 = an object, a2 = a value: builds the answer from the member at object+0x6C, gives the member the value
// and flags the object. Returns the answer.
GT_FUNCTION(0x08B6594Cu, imbue_locale, Void, (Game &game, u32 answer, Ptr<Object_08B6534C> object, u32 value)) {
    GT_FRAME(0x20u);
    copy_shared_reference(game, answer, address_of(object->locale));
    assign_retain_release_reference(game, address_of(object->locale), value);
    invoke_event_callbacks(game, object, 1u);
}

// Range reduction by pi/2 (fdlibm's rem_pio2f): writes the remainder of x (f12) to the two floats at a0 and returns the
// number of quarter turns.
GT_FUNCTION(0x08B6BAFCu, reduce_angle_by_half_pi, Word, (Game &game, Ptr<Object_08B6BAFC> out, float x)) {
    const s32 hx = signed_of(bits_of(x));
    const s32 ix = signed_of(bits_of(x) & 0x7FFFFFFFu);
    GT_FRAME(0x20u);

    if (ix <= 0x3F490FD8) {  // |x| <= pi / 4: nothing to reduce
        out->x = x;
        out->y = 0.0f;
        return 0u;
    }
    if (ix <= 0x4016CBE3) {  // |x| < 3 pi / 4: one quarter turn either way
        const bool near_half_pi = (static_cast<u32>(ix) & ~0xFu) == 0x3FC90FD0u;
        const float pio2_1 = g_reduce_angle_pio2_1;
        if (hx > 0) {
            float z = x - pio2_1;
            float tail;
            if (near_half_pi) {
                z = z - g_reduce_angle_z_adjustment;
                tail = g_reduce_angle_tail_2;
            } else {
                tail = g_reduce_angle_tail_1;
            }
            const float head = z - tail;
            out->x = head;
            out->y = (z - head) - tail;
            return 1u;
        } else {
            float z = x + pio2_1;
            float tail;
            if (near_half_pi) {
                z = z + g_reduce_angle_z_adjustment;
                tail = g_reduce_angle_tail_2;
            } else {
                tail = g_reduce_angle_tail_1;
            }
            const float head = z + tail;
            out->x = head;
            out->y = (z - head) + tail;
            return 0xFFFFFFFFu;
        }
    }
    if (ix <= 0x43490F80) {  // medium size
        const float magnitude = func_08B663A4(game, x);
        const float inverse = g_reduce_angle_inverse;
        const float half = g_reduce_angle_half;
        s32 turns = gt::trunc_word(magnitude * inverse + half);
        const float count = static_cast<float>(turns);
        float rest = magnitude + count * g_reduce_angle_rest_per_count;
        float correction = count * g_reduce_angle_tail_1;
        const bool refine = turns >= 0x20 ||
            (static_cast<u32>(ix) & ~0xFFu) == word(game, data_turn_angle_table + static_cast<u32>(turns) * 4u - 4u);
        const float first = rest - correction;
        out->x = first;
        const s32 exponent = ix >> 23;
        if (refine && exponent - signed_of(bit_field(bits_of(first), 23, 8)) >= 9) {
            // Too much cancellation: take more bits of pi / 2.
            const float part = count * g_reduce_angle_z_adjustment;
            const float part_tail = count * g_reduce_angle_tail_2;
            const float previous = rest;
            rest = previous - part;
            correction = part_tail - ((previous - rest) - part);
            const float second = rest - correction;
            out->x = second;
            if (exponent - signed_of(bit_field(bits_of(second), 23, 8)) >= 0x1A) {
                const float last = count * g_reduce_angle_last_scale;
                const float last_tail = count * g_reduce_last_tail_scale;
                const float before = rest;
                rest = before - last;
                correction = last_tail - ((before - rest) - last);
                out->x = rest - correction;
            }
        }
        const float head = out->x;
        const float tail = (rest - head) - correction;
        out->y = tail;
        if (hx < 0) {
            out->x = -head;
            out->y = -tail;
            turns = signed_of(0u - static_cast<u32>(turns));
        }
        return static_cast<u32>(turns);
    }
    if (ix <= 0x7F7FFFFF) {  // large: three 8-bit pieces for the kernel
        const s32 exponent = (ix >> 23) - 0x86;
        float z = float_of(static_cast<u32>(ix) - (static_cast<u32>(exponent) << 23));
        const float two8 = g_reduce_angle_two8;
        for (u32 i = 0u; i < 2u; ++i) {
            const float piece = static_cast<float>(gt::trunc_word(z));
            z = z - piece;
            put_float(game, frame.at(i * 4u), piece);
            z = z * two8;
        }
        put_float(game, frame.at(8u), z);
        u32 length = 3u;
        while (float_at(game, frame.at((length - 1u) * 4u)) == 0.0f) --length;
        u32 turns = reduce_large_angle(game, frame.at(0u), out, static_cast<u32>(exponent), length, 2u, table_08C96238);
        if (hx < 0) {
            const float head = out->x;
            const float tail = out->y;
            turns = 0u - turns;
            out->x = -head;
            out->y = -tail;
        }
        return turns;
    }
    const float nan = x - x;  // infinity or NaN
    out->x = nan;
    out->y = nan;
    return 0u;
}

// copysign for doubles: the magnitude of {a0, c_high} with the sign bit of the high word sign_word.
GT_FUNCTION(0x08B6EE10u, copy_sign_double, DoubleWord, (Game &, u32 low, u32 c_high, u32, u32 sign_word)) {
    const u32 high = (c_high & 0x7FFFFFFFu) | (sign_word & 0x80000000u);
    return pair(low, high);
}

// a0 and a1 are integers, turned into doubles by 0x08B71CE0; a1's is scaled by the constant at 0x08CB6900 (0x08B71394) and
// joined with a0's by 0x08B71328, which for a negative a0 first joins a0's with the constant.
GT_FUNCTION(0x08B6EE80u, convert_int64_to_double, DoubleWord, (Game &game, u32 value, u32 other)) {
    GT_FRAME(0x20u);
    const u64 converted = convert_int_to_double(game, other);
    const u32 scale_low = g_conversion_scale_low;
    const u32 scale_high = g_conversion_scale_high;
    const u64 scaled = multiply_doubles(game, static_cast<u32>(converted), static_cast<u32>(converted >> 32), scale_low, scale_high);
    const u32 scaled_low = static_cast<u32>(scaled);
    const u32 scaled_high = static_cast<u32>(scaled >> 32);
    const u64 second = convert_int_to_double(game, value);
    const u32 second_low = static_cast<u32>(second);
    const u32 second_high = static_cast<u32>(second >> 32);
    if (signed_of(value) >= 0) {
        return double_add(game, scaled_low, scaled_high, second_low, second_high);
    } else {
        const u64 joined = double_add(game, second_low, second_high, scale_low, scale_high);
        return double_add(game, scaled_low, scaled_high, static_cast<u32>(joined), static_cast<u32>(joined >> 32));
    }
}

// The sum of two doubles, each given as two words: unpacks both, adds them (0x08B70F70) and packs the result.
GT_FUNCTION(0x08B71328u, double_add, DoubleWord, (Game &game, u32 first_low, u32 first_high, u32 second_low, u32 second_high)) {
    GT_FRAME(0x70u);
    GT_LOCAL(Object_08B72314, local_0, 0u);
    GT_LOCAL(Object_08B72314, local_8, 8u);
    GT_LOCAL(Object_08B70F70, local_40, 0x40u);
    GT_LOCAL(Object_08B70F70, first, 0x10u);
    GT_LOCAL(Object_08B70F70, second, 0x28u);
    local_0.low_word = first_low;
    local_0.high_word = first_high;
    local_8.high_word = second_high;
    local_8.low_word = second_low;
    unpack_double(game, &local_0, pointer_cast<Object_08B72314_1>(&first));
    unpack_double(game, &local_8, pointer_cast<Object_08B72314_1>(&second));
    const Ptr<Object_08B70F70> sum = add_unpacked_doubles(game, &first, &second, &local_40);
    return pack_double(game, sum);
}

// Compares two doubles, each given as two words, through 0x08B72440; -1 when either unpacked class is below 2.
GT_FUNCTION(0x08B71A90u, compare_doubles, Word, (Game &game, u32 first_low, u32 first_high, u32 second_low, u32 second_high)) {
    return compare_unpacked_426(game, first_low, first_high, second_low, second_high);
}

// Compares two doubles, each given as two words, through 0x08B72440; -1 when either unpacked class is below 2.
GT_FUNCTION(0x08B71B30u, compare_doubles_2, Word, (Game &game, u32 first_low, u32 first_high, u32 second_low, u32 second_high)) {
    return compare_unpacked_426(game, first_low, first_high, second_low, second_high);
}

// Signed 32-bit integer (a0) to soft-float double: fills a {class, sign, exponent, mantissa} record and packs it with
// 0x08B72030. INT_MIN answers the constant at 0x08CB6948.
GT_FUNCTION(0x08B71CE0u, convert_int_to_double, DoubleWord, (Game &game, u32 value)) {
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08B70F70, record, 0u);
    const u32 sign = value >> 31;
    record.f0 = 3u;
    record.sign = sign;
    if (value == 0u) {
        record.f0 = 2u;
        return pack_double(game, &record);
    }
    u32 exponent = 0x3Cu;
    record.exponent = exponent;
    u32 magnitude = value;
    if (sign != 0u) {
        if (value == 0x80000000u) {
            return pair(g_int_to_double_low, g_int_to_double_high);
        }
        magnitude = 0u - value;
    }
    record.low = magnitude;
    record.high = static_cast<u32>(signed_of(magnitude) >> 31);
    u32 high = record.high;
    u32 low = record.low;
    while (high <= 0x0FFFFFFFu) {  // normalise the mantissa
        high = high << 1 | low >> 31;
        low <<= 1;
        --exponent;
        record.low = low;
        record.high = high;
        record.exponent = exponent;
    }
    return pack_double(game, &record);
}

} // namespace gt::game
