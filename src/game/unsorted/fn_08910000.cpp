// Functions from 08910000 on, in address order.
#include "gt/globals/08C8A.hpp"
#include "gt/globals/08CA1.hpp"
#include "gt/globals/08CC5.hpp"
#include "gt/globals/08CDD.hpp"
#include "gt/globals/08CEA.hpp"
#include "gt/globals/08CF1.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/globals/08D76.hpp"
#include "gt/types/08A5.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/08BC.hpp"
#include "gt/types/0889.hpp"
#include "gt/types/0891.hpp"
#include "gt/types/08BD.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0891.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BC.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/game/typed.hpp"

#include <bit>
#include <cmath>

namespace gt::game {

using namespace structured;

// Ranks `count` 20-byte records seen from `view`: each gets a key from its distance to the view's one or two points and its weight (+0xC),
// the (index, key) pairs on the stack are sorted, and record bytes +0x10 / +0x11 receive the rank and the value of the table for that rank.
GT_FUNCTION(0x089101F0u, rank_records_by_view_distance, Void, (Game &game, Ptr<Object_089101F0> view, u32 records, u32 count)) {
    Frame fixed(game, 0xA0u);
    const SavedAndReloaded saved(game, fixed, {{16u, 0x60u}, {17u, 0x64u}, {18u, 0x68u}, {19u, 0x6Cu}, {20u, 0x70u}, {21u, 0x74u}, {22u, 0x78u}, {23u, 0x7Cu},
                       {30u, 0x80u}, {31u, 0x84u}});
    const SavedFloats floats(game, fixed, 0x90u, 4u);
    VariableFrame frame(game, 0u);  // stays where the fixed frame is while the alloca lowers sp
    put(game, frame.at(0x44u), records);
    if (signed_of(count) <= 0) return;

    float second_distance = 0.0f;
    put(game, frame.at(0x10u), 0u);
    put_float(game, frame.at(0x14u), 0.0f);
    put_float(game, frame.at(0x18u), 0.0f);
    Ptr<u32> vector = func_08AB8940(game, view);
    for (u32 axis = 0u; axis < 3u; ++axis) put(game, frame.at(4u + 4u * axis), vector[axis]);
    const float first_distance = get_value_and_flag(game, view, 0u, 0u);
    if (signed_of(func_08AB8718(game)) >= 2) {
        vector = func_08AB8940(game, view);
        for (u32 axis = 0u; axis < 3u; ++axis) put(game, frame.at(0x10u + 4u * axis), vector[axis]);
        second_distance = get_value_and_flag(game, view, 1u, 0u);
    }

    put(game, frame.at(0x40u), count * 8u);
    const Ptr<Object_08BDB52C_1> elements = frame.alloca_bytes(count * 8u, 0x26u, 4u);
    Ptr<Object_089101F0_record> record = word(game, frame.at(0x44u));
    u32 slot = elements;
    for (u32 index = 0u;;) {
        const u32 x = record->x;
        const u32 y = record->f4;
        const u32 z = record->z;
        put(game, frame.at(0x1Cu), x);
        put(game, frame.at(0x20u), y);
        put(game, frame.at(0x24u), z);
        put(game, frame.at(0u), 0u);
        subtract_vector3(game, frame.at(0x28u), frame.at(0x1Cu), frame.at(0x10u));
        subtract_vector3(game, frame.at(0x1Cu), frame.at(0x1Cu), frame.at(4u));
        float first_length = std::sqrt(get_squared_length_vector3(game, frame.at(0x1Cu)));
        if (first_length < 1.0f) first_length = 1.0f;
        float second_length = std::sqrt(get_squared_length_vector3(game, frame.at(0x28u)));
        const float first_ratio = first_distance / first_length;
        if (second_length < 1.0f) second_length = 1.0f;
        const float second_ratio = second_distance / second_length;
        // A NaN keeps the bits of the first operand, as in the original's add and multiplications.
        const float ratio = std::isnan(first_ratio) ? first_ratio : first_ratio + second_ratio;
        const float weight = record->weight;
        const float weighted = std::isnan(ratio) ? ratio : psp_mul(ratio, weight);
        ++record;
        put_float(game, frame.at(0u), std::isnan(ratio) ? ratio : psp_mul(ratio, weighted));
        const u32 key = word(game, frame.at(0u));
        put(game, slot, index);
        put(game, slot + 4u, key);
        ++index;
        if (count == index) break;
        slot += 8u;
    }

    const Ptr<Object_08BDB740_1> end = elements + word(game, frame.at(0x40u));
    if (elements != end) {
        const s32 length = signed_of(end - elements) >> 3;
        u32 depth = 0u;
        if (length != 1) {
            s32 rest = length;
            do {
                rest >>= 1;
                ++depth;
            } while (rest != 1);
            depth <<= 1;
        }
        introsort_by_int64_key(game, pointer_cast<Object_08BDB740>(elements), end, depth);
        insertion_sort_int64_range(game, elements, end);
    }

    u32 cursor = elements + (count - 1u) * 8u;
    u32 table = data_08C8A5F4;
    for (u32 rank = 0u;;) {
        const Ptr<Object_089101F0_ranked> ranked = Ptr<Object_089101F0_cursor>(cursor)->f0 * 20u + word(game, frame.at(0x44u));
        cursor -= 8u;
        ranked->rank = rank;
        u32 value = 3u;
        if (signed_of(rank) < 4) value = static_cast<u32>(*Ptr<s8>{table});
        ranked->f11 = value;
        ++rank;
        ++table;
        if (count == rank) break;
    }
}

// Registers one 0x40-byte record from the table, then the same record on the second chain.
GT_FUNCTION(0x089104C8u, copy_mapped_string_or_source, Word, (Game &game, Ptr<u8> dst, u32 size, Ptr<u8> source)) {
    GT_FRAME(0x50u);
    const u32 sp = frame.at(0u);
    const Ptr<u32> primary_holder = sp + 0xCu;
    const Ptr<u32> secondary_holder = sp + 0x10u;
    bool ok = false;

    get_global_value_by_name(game, primary_holder, text_08CA17F8);
    if (word(game, sp + 0xCu) != 0u) {
        hMap_holder_from(game, secondary_holder, primary_holder);
        if (word(game, sp + 0x10u) != 0u) {
            const u32 source_string = sp + 0x8u;
            String_from_text(game, source_string, source, sp + 0x1u);
            const Ptr<u32> argument = sp + 0x14u;
            StringObject_make(game, argument, source_string);
            // release the temporary string's shared buffer
            const u32 characters = word(game, sp + 0x8u);
            if (characters - 0xCu != &g_empty_string_sentinel) {
                if (static_cast<s32>(exchange_and_add(game, characters - 0x4u, 0xFFFFFFFFu)) <= 0) {
                    String_free_block(game, characters - 0xCu);
                }
            }
            const Ptr<Object_089104C8_s1> object = word(game, sp + 0x10u);
            if (object == 0u) {
                gt_core_null_object_check(game);
            }
            const u32 method = object->method_table->f9C;
            call_address(game, method, {sp + 0x4u, object, argument});
            gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(primary_holder), word(game, sp + 0x4u));
            gt_core_holder_destroy(game, sp + 0x4u);
            if (word(game, sp + 0xCu) != 0u) {
                const Ptr<u32> primary_copy = sp + 0x18u;
                convert_to_string(game, primary_copy, primary_holder);
                const Ptr<Object_08A6BFFC> record = word(game, sp + 0x18u);
                if (record == 0u) {
                    gt_core_null_object_check(game);
                }
                const Ptr<u8> text = func_08A6BFFC(game, record);
                libc_strncpy(game, dst, text, size);
                put8(game, dst + size - 1u, 0u);
                gt_core_holder_destroy(game, primary_copy);
                gt_core_holder_destroy(game, argument);
                gt_core_holder_destroy(game, secondary_holder);
                ok = true;
            } else {
                gt_core_holder_destroy(game, argument);
                gt_core_holder_destroy(game, secondary_holder);
            }
        } else {
            gt_core_holder_destroy(game, secondary_holder);
        }
    }
    if (!ok) {
        libc_strncpy(game, dst, source, size);
        put8(game, dst + size - 1u, 0u);
    }
    gt_core_holder_destroy(game, primary_holder);
    return ok ? 1u : 0u;
}

// compute_segment_slopes(curve): each segment (16 bytes from +0x40, count s8 +0x44) gets its slope (+0x8) and
// intercept (+0xC) from its point and the next — in log10 (compute_log2 x log10 2) on the axes flagged by
// +0x46 (bit 0 x, bit 1 y); a run below FLT_MIN is FLT_MIN, a non-positive run gives slope 0.
GT_FUNCTION(0x08910864u, compute_segment_slopes, Void, (Game &game, Ptr<Object_08910864> curve)) {
    constexpr float kLog10Of2 = std::bit_cast<float>(0x3E9A209Bu);
    GT_FRAME(0x30u);
    const auto log10_of = [&](float value) { return hot::psp_mul(compute_log2(game, value), kLog10Of2); };
    for (s32 i = 0; i < curve->segment_count; ++i) {
        const u32 segment = curve->segments + static_cast<u32>(i) * 16u;
        u32 flags = curve->flags;
        float x0 = float_at(game, segment), y0 = float_at(game, segment + 4u);
        float x1 = float_at(game, segment + 16u), y1 = float_at(game, segment + 20u);
        if ((flags & 1u) != 0u) {
            x0 = log10_of(x0);
            x1 = log10_of(x1);
            flags = curve->flags;
        }
        if ((flags & 2u) != 0u) {
            y0 = log10_of(y0);
            y1 = log10_of(y1);
        }
        float run = x1 - x0;
        const float rise = y1 - y0;
        float slope = 0.0f, negated = -0.0f;
        if (0.0f < run) {
            if (run < std::bit_cast<float>(0x00800000u)) run = std::bit_cast<float>(0x00800000u);
            slope = rise / run;
            negated = -slope;
        }
        put_float(game, segment + 8u, slope);
        put_float(game, segment + 12u, y0 + hot::psp_mul(x0, negated));
    }
}

// Evaluates the piecewise curve of `object` at `t`, using the 16-byte key/value records at object[0x40].
// object[0x44], object[0x46] and object[0x47] select the segment count, evaluation mode and below-first-key rule.
// Returns the resulting float, or 0.0f when there is no table or the mode selects zero.
GT_FUNCTION(0x089109A0u, evaluate_curve, Float, (Game &game, Ptr<Object_089109A0> object, float t)) {
    GT_FRAME(0x20u);
    const Ptr<Vector4> table = object->table;
    if (table == 0u) return 0.0f;
    const float scale = float_of(0x3E9A209Bu);
    const float exponent = float_of(0x40135D8Eu);
    const auto way = [&](Ptr<Vector4> record) -> float {
        const s32 mode = object->mode;
        const float b = record->w;
        const float a = record->z;
        const auto logarithmic = [&]() -> float {
            const float r = compute_log2(game, t);
            return b + psp_mul(a, psp_mul(r, scale));
        };
        if (mode == 1) return logarithmic();
        if (mode < 2) return mode == 0 ? b + psp_mul(t, a) : 0.0f;
        if (mode == 2) {
            const float value = psp_mul(exponent, b + psp_mul(t, a));
            frame.close();
            return compute_exponential(game, value);
        }
        if (mode == 3) {
            const float value = psp_mul(logarithmic(), exponent);
            frame.close();
            return compute_exponential(game, value);
        }
        return 0.0f;
    };
    const float first_key = table->x;
    if (t < first_key) {
        const s32 below = object->below;
        if (below == 1) {
            const float tiny = float_of(0x00800000u);
            float divisor = tiny;
            if (!(first_key < tiny)) divisor = first_key;
            return psp_mul(t, table->y / divisor);
        }
        if (below == 2) return way(table);
        return 0.0f;
    }
    const s32 count = object->count;
    if (count <= 0) return table[count].y;
    for (s32 k = 0; k != count; ++k) {
        if (t < table[k + 1].x) {
            return way(table + 16u * static_cast<u32>(k));
        }
    }
    return table[count].y;
}

GT_FUNCTION(0x08910C04u, func_08910C04, Void, (Game &)) {
}

GT_FUNCTION(0x08910C0Cu, func_08910C0C, Void, (Game &game, float value)) {
    bits(g_08CDD8A0) = std::bit_cast<u32>(value);
}

GT_FUNCTION(0x08910C18u, func_08910C18, Float, (Game &game)) {
    return g_08CDD8A0;
}

GT_FUNCTION(0x08910C24u, func_08910C24, Void, (Game &game, float value)) {
    bits(g_08CDD89C) = std::bit_cast<u32>(value);
}

GT_FUNCTION(0x08910C30u, func_08910C30, Float, (Game &game)) {
    return g_08CDD89C;
}

GT_FUNCTION(0x08910C3Cu, func_08910C3C, Void, (Game &game, float value)) {
    bits(g_08CDD894) = std::bit_cast<u32>(value);
}

GT_FUNCTION(0x08910C48u, func_08910C48, Float, (Game &game)) {
    return g_08CDD898;
}

// Float setters ($f12 stored in a global): func_08910C54 (0x08CDD898), func_08910C3C (0x08CDD894), func_08910C24
// (0x08CDD89C), func_08910C0C (0x08CDD8A0).
GT_FUNCTION(0x08910C54u, func_08910C54, Void, (Game &game, float value)) {
    bits(g_08CDD898) = std::bit_cast<u32>(value);
}

GT_FUNCTION(0x08910C60u, func_08910C60, Float, (Game &game)) {
    return g_08CDD894;
}

GT_FUNCTION(0x08910C6Cu, func_08910C6C, Void, (Game &)) {
}

GT_FUNCTION(0x08910C74u, func_08910C74, Void, (Game &)) {
}

GT_FUNCTION(0x08910C7Cu, func_08910C7C, Void, (Game &game, Ptr<Object_08910C7C> self, Ptr<Object_08910B8C_1> object, Ptr<Object_08898918_1> context)) {
    attach_object_once(game, self->attach_state, object, context);
}

// Drops the reference held at a0 + 0x14 (both holder fields cleared): when the object's count at +4 falls to 0, its virtual +8 runs;
// when its count at +8 then falls to 0, its virtual +0xC runs. The holder's flag bytes +1 and +0 are cleared last.
// (The original uses ll/sc; this is the same sequence without atomicity.)
GT_FUNCTION(0x08910C84u, release_shared_reference, Void, (Game &game, Ptr<Object_08910C84> self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08910C84_holder> holder = self->holder;
    self->f10 = 0u;
    self->holder = 0u;
    if (holder != 0u) {
        const u32 uses = holder->use_count;
        holder->use_count = uses - 1u;
        if (uses == 1u) {
            const Ptr<Object_08910C84_second_vtable> vtable = holder->method_table;
            call_pointer(game, vtable->f8, {holder});
            const u32 second_uses = holder->second_use_count;
            holder->second_use_count = second_uses - 1u;
            if (second_uses == 1u) {
                const Ptr<Object_08910C84_second_vtable> second_vtable = holder->method_table;
                call_pointer(game, second_vtable->fC, {holder});
            }
        }
    }
    self->f1 = 0u;
    self->f0 = 0u;
}

GT_FUNCTION(0x08910D24u, func_08910D24, Void, (Game &game, Ptr<Object_08910D24> self)) {
    release_shared_reference(game, self->f0);
}

// init_created_object_fields with other constants:
GT_FUNCTION(0x08910EBCu, reset_fields, Word, (Game &game, Ptr<Object_08910EBC> self)) {
    self->f4 = 0xFFFFFFFFu;
    self->f14 = 0u;
    self->f0 = 0u;
    self->f1 = 0u;
    self->f8 = 0u;
    self->fC = 0u;
    self->f10 = 0u;
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08910EE0u, init_created_object_fields, Void, (Game &game, Ptr<Object_08910EE0> self)) {
    self->f4 = 0xFFFFFFFFu;
    self->f14 = 0u;
    self->f0 = 0u;
    self->f1 = 0u;
    self->f8 = 0u;
    self->fC = 0u;
    self->f10 = 0u;
}

// Written out here, not through guarded_singleton: the asm sets v0 to the vtable (lui/addiu at 08910F70/74) before the
// release call at 08910F7C, and the shared helper leaves v0 as the guard call's answer there.
GT_FUNCTION(0x08910F04u, Class_08CC57C8_construct, Word, (Game &game, Ptr<Object_08910F04> self)) {
    GT_FRAME(0x10u);
    const Ptr<s8> guard = table_object_pair_is_ready;
    const Ptr<Object_08910F04_slot> slot = &g_08D76A00;
    const u32 vtable = pointer_cast<Object_08910C84_second_vtable>(methods_08CC57C8);
    const Ptr<Object_08910EE0> obj = static_cast<u32>(operator_new(game, 0x0018u));
    init_created_object_fields(game, obj);
    self->f0 = obj;
    // The two relocated `lui`s (08910F34/38) leave v1 and v0 at the high half of the guard / slot addresses.
    u32 result = 0x08D70000u;
    if (*guard == 0) {
        const u32 answer = static_cast<u32>(cxa_guard_acquire(game, guard));
        result = answer;
        if (answer != 0u) {
            slot->f0 = vtable;
            result = static_cast<u32>(cxa_guard_release(game, pointer_cast<Object_08B64494>(guard)));
        }
    }
    self->f4 = slot;
    return result;
}

GT_FUNCTION(0x0891103Cu, func_0891103C, Void, (Game &)) {
}

GT_FUNCTION(0x089110C0u, func_089110C0, Word, (Game &game, Ptr<Object_089110C0> self)) {
    self->method_table = methods_08CC57F8;
    self->f4 = 0u;
    return methods_08CC57F8;
}

GT_FUNCTION(0x089110D4u, func_089110D4, Word, (Game &game, Ptr<Object_089110C0> self)) {
    self->method_table = methods_08CC57F8;
    return func_08AF20E8(game, address_of(self->method_table));
}

GT_FUNCTION(0x089110E4u, func_089110E4, Word, (Game &game, Ptr<Object_089110C0> self)) {
    self->method_table = methods_08CC57F8;
    return func_08AF20E8(game, address_of(self->method_table));
}

GT_FUNCTION(0x089110F4u, Class_08CC57F8_destroy_and_free, Void, (Game &game, Ptr<Object_089110C0> self)) {
    self->method_table = methods_08CC57F8;
    {
        GT_FRAME(0x10u);
        func_08AF20E8(game, address_of(self->method_table));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08911128u, func_08911128, Void, (Game &)) {
}

GT_FUNCTION(0x08911130u, copy_listener_answer, Word, (Game &game, Ptr<Object_08911130> self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08911130_destination> destination = address_of(self->destination);
    const Ptr<Object_08911130_source> source = find_first_listener_answer_2(game, pointer_cast<Object_08ABB924>(text_08CA18D8));
    if (source != 0u) {
        const u32 first = source->f4;
        const u32 flag = source->fD;
        const u32 second = source->f8;
        destination->f4 = first;
        destination->fD = flag;
        destination->f8 = second;
        return flag;
    }
    return source;
}

GT_FUNCTION(0x089111F4u, func_089111F4, Void, (Game &)) {
}

GT_FUNCTION(0x089111FCu, func_089111FC, Void, (Game &)) {
}

GT_FUNCTION(0x08911204u, func_08911204, Void, (Game &)) {
}

GT_FUNCTION(0x0891120Cu, func_0891120C, Void, (Game &)) {
}

// 0x08911214: initialises the node at a0 (kind 7, float 1.0 at +0xC, three zeroed words at +0x10); v0 = 7.
GT_FUNCTION(0x08911214u, init_node_2, Void, (Game &game, Ptr<Object_08911214> self)) {
    self->fC = 1.0f;
    self->f0 = 7u;
    self->f4 = 0u;
    self->f8 = 0u;
    self->f18 = 0u;
    self->f10 = 0u;
    self->f14 = 0u;
}

GT_FUNCTION(0x08911244u, func_08911244, Void, (Game &game, Ptr<Object_08911244> self)) {
    self->f4 = 0u;
    self->f0 = 0u;
}

GT_FUNCTION(0x08911250u, func_08911250, Void, (Game &game, Ptr<Object_08911250> self)) {
    self->f4 = 0u;
    self->f0 = 0u;
}

// func_088F4A90 with other constants:
GT_FUNCTION(0x0891125Cu, func_0891125C, Void, (Game &game, Ptr<Object_0891125C> self)) {
    self->f0->f2A = 1u;
}

// func_0891126C / func_08911284 / func_08911278(this, value): the byte at +0x2C / +0x2D / +0x2F of the
// object at +0x0.
GT_FUNCTION(0x0891126Cu, func_0891126C, Void, (Game &game, Ptr<Object_0891126C> view, u32 byte_value)) {
    const Ptr<Object_08911594_1> object = view->f0;
    put8(game, object + 0x2Cu, static_cast<u8>(byte_value));
}

GT_FUNCTION(0x08911278u, func_08911278, Void, (Game &game, Ptr<Object_0891126C> view, u32 byte_value)) {
    const Ptr<Object_08911594_1> object = view->f0;
    put8(game, object + 0x2Fu, static_cast<u8>(byte_value));
}

GT_FUNCTION(0x08911284u, func_08911284, Void, (Game &game, Ptr<Object_0891126C> view, u32 mode)) {
    const Ptr<Object_08911594_1> object = view->f0;
    put8(game, object + 0x2Du, static_cast<u8>(mode));
}

// get_weighted_squared_length(this) -> x * x + k * y * y for the object at +0x0 (x at +0x114, y at +0x118; k = 4
// when the byte at +0x2C is set, 1 otherwise).
GT_FUNCTION(0x08911290u, get_weighted_squared_length, Float, (Game &game, Ptr<Object_0891126C> self)) {
    const Ptr<Object_08911594_1> object = self->f0;
    const float x = float_at(game, object + 0x114u);
    const float y = float_at(game, object + 0x118u);
    const u32 wide = u8_at(game, object + 0x2Cu);
    const float k = wide != 0u ? 4.0f : 1.0f;
    return hot::psp_mul(x, x) + hot::psp_mul(k, hot::psp_mul(y, y));
}

// ---------------------------------------------------------------------------------------------------------------
// 0x089112C8 (a0 = phase, a1 = tag): a table-init switch. a0 == 1 and a1 == 0xFFFF builds the tables (two copies from
// .rodata, 0x08C96200 / 0x08C96208 / 0x08C96210 read later as float tables; 48 records of 0x288 bytes, each with eight
// 0x4C-byte sub-records whose +0x40 word points at themselves); a0 == 0 and a1 == 0xFFFF tears them down with two
// 0x08B84D4C calls, the second a tail call. Every other combination answers 0xFFFF and touches nothing.
GT_FUNCTION(0x089112C8u, init_or_destroy_static_tables, Word, (Game &game, u32 phase, u32 tag)) {
    if (phase != 1u) {
        if (phase != 0u) return 0xFFFFu;
        if (tag != 0xFFFFu) return 0xFFFFu;
        GT_FRAME(0x10u);
        Class_08CB6AF8_destroy(game, &g_static_class_80);
        frame.close();
        return Class_08CB6AF8_destroy(game, &g_static_class_300);
    }
    if (tag != 0xFFFFu) {
        return 0xFFFFu;
    }
    GT_FRAME(0x10u);
    Class_08CB6AF8_construct(game, &g_static_class_300, text_08CA18EC, 0x300u);
    Class_08CB6AF8_construct(game, &g_static_class_80, text_08CA190C, 0x80u);
    const float one = 1.0f;
    const float minus_one = std::bit_cast<float>(0xBF800000u);
    const float root = std::bit_cast<float>(0x3F3504F3u);        // 0.70710677f
    const float minus_root = std::bit_cast<float>(0xBF3504F3u);
    g_08CF1BF8 = minus_root;
    g_08CF1BEC = root;
    g_08CF1C04 = 0u;
    g_08CF1BE0 = one;
    g_08CF1BC0 = minus_one;
    g_08CF1BCC = one;
    g_08CF1BD4 = 0u;
    bits(g_direction_vector_table->x) = 0u;
    g_08CF1C00 = one;
    g_08CF1BF4 = root;
    g_08CF1BE8 = root;
    g_08CF1BDC = 0u;
    bits(g_source_vector_table->x) = 0u;
    g_08CF1BE4 = 0u;
    g_08CF1BD8 = 0u;
    g_08CF1BA8 = minus_one;
    g_08CF1BAC = 0u;
    g_08CF1BB0 = 0u;
    g_08CF1BB4 = one;
    g_08CF1BB8 = 0u;
    g_08CF1BBC = 0u;
    g_08CF1BC4 = 0u;
    g_08CF1BC8 = 0u;
    g_08CF1BD0 = 0u;
    init_node_2(game, pointer_cast<Object_08911214>(&g_engine_lpf_settings));
    init_node_2(game, pointer_cast<Object_08911214>(&g_engine_hpf_settings));
    init_node_2(game, pointer_cast<Object_08911214>(&g_muffler_lpf_settings));
    init_node_2(game, pointer_cast<Object_08911214>(&g_muffler_hpf_settings));
    for (u32 i = 0u; i != 4u; ++i) (void)func_08911244(game, data_scale_entries + i * 8u);
    // 16 passes of three 0x288-byte records, then eight 0x4C-byte sub-records of 0x40 zero bytes each.
    u32 base = &g_road_attribute_sound_table;
    do {
        for (u32 record = 0u; record != 3u; ++record) {
            const Ptr<Object_089112C8_base> here = base + record * 0x288u;
            here->fF = 0u;
            here->f10 = 0u;
            here->f14 = 0u;
            here->f18 = one;
            here->f1C = one;
            here->f0 = 0u;
            for (u32 sub_index = 0u; sub_index != 8u; ++sub_index) {
                const Ptr<Object_089112C8_sub> sub = address_of(here->sub_entries[sub_index]);
                for (u32 word_index = 0u; word_index != 0x40u; word_index += 4u) put(game, sub + word_index, 0u);
                sub->self_pointer = sub;
                sub->f44 = 0u;
                sub->f45 = 4u;
                sub->f46 = 0u;
                sub->f47 = 0u;
                sub->f48 = 0u;
                sub->f49 = 0u;
            }
            here->f280 = 0u;
            here->f281 = 0u;
        }
        base += 0x798u;
    } while (base != data_scale_entries);
    return data_scale_entries;
}

// init_node_2 with other constants:
GT_FUNCTION(0x089116A0u, init_node_3, Word, (Game &game, Ptr<Object_089116A0> self)) {
    self->fC = 1.0f;
    self->f0 = 7u;
    self->f4 = 0u;
    self->f8 = 0u;
    self->f18 = 0u;
    self->f10 = 0u;
    self->f14 = 0u;
    return 7u;
}

GT_FUNCTION(0x08911780u, func_08911780, Word, (Game &game, Ptr<Object_08911780> self)) {
    return initialize_records_once(game, self->records);
}

GT_FUNCTION(0x08911788u, func_08911788, Word, (Game &game, Ptr<Object_089110C0> self)) {
    self->method_table = methods_08CC57F8;
    self->f4 = 0u;
    return methods_08CC57F8;
}

// initialize_sound_global_tables(): build_decibel_gain_tables(0), rebuild_suspension_curve_tables(); two value objects in the frame (get_global_value_by_name from 0x08CA1940,
// Holder_copy from 0x08CF6ED8); when the first is set the second is assigned from hModule_holder_from's result and, if that
// is set too, an array value is looked up (Holder_make_empty, Symbol_from_text(0x08CA1954), lookup_named_value_by_key) and, when found,
// four pairs of floats at 0x08CF1B10.. are filled from the virtual slot 0x54 of the two objects at its +0x14 entries
// (hArray_holder_from element lookups, gt_core_null_object_check(0x08CA192C) for null). Then 16 groups (stride 0x798) of 3 entries
// (stride 0x288) from 0x08CEA190: entry->+0x10/+0x14 = the 64-bit result of compute_rotating_string_hash(entry) and the byte +0x281 =
// the 8 flag bytes at +0x69 + 0x4C k (k = 0..7) packed into bits 7 - k. Last, byte 0x08CF1BA1 = 1 and the value objects
// are destroyed.
GT_FUNCTION(0x0891179Cu, initialize_sound_global_tables, Word, (Game &game)) {
    GT_FRAME(0x50u);
    GT_LOCAL(Object_08A69B3C, local_0, 0u);
    GT_LOCAL(u32, first, 8u);
    GT_LOCAL(Object_08A5BAD8, second, 0xCu);
    build_decibel_gain_tables(game);
    rebuild_suspension_curve_tables(game);
    get_global_value_by_name(game, &first, text_08CA1940);
    Holder_copy(game, &second.core, &g_empty_holder);
    if (first != 0u) {
        GT_LOCAL(u32, temporary, 4u);
        hModule_holder_from(game, &temporary, address_of(first));
        gt_core_holder_reset(game, &second, temporary);
        const u32 found = second.core;
        gt_core_holder_destroy(game, &temporary);
        if (found != 0u) {
            GT_LOCAL(Object_0881E0AC_3, list, 0x10u);
            Holder_make_empty(game, address_of(list));
            u32 owner = second.core;
            if (owner == 0u) gt_core_null_object_check(game);
            Symbol_from_text(game, &local_0, text_08CA1954);
            lookup_named_value_by_key(game, owner, address_of(list), address_of(local_0));
            Symbol_release(game, &local_0.symbol);
            if (list.f0 != 0u) {
                GT_LOCAL(u32, outer, 0x14u);
                GT_LOCAL(u32, inner, 0x18u);
                hArray_holder_from(game, &outer, &list);
                Ptr<Object_0891179C_output> output = &g_sound_output;
                for (u32 offset = 0u; offset != 0x10u; offset += 4u, ++output) {
                    hArray_holder_from(game, &inner, word(game, outer + 0x14u) + offset);
                    const Ptr<Object_0891179C_pair> pair = word(game, inner + 0x14u);
                    u32 object = pair->f0;
                    if (object == 0u) gt_core_null_object_check(game);
                    const float answer = call_virtual(game, object, 0x54u, {object}).f0;
                    put_float(game, output - 4u, answer);
                    object = word(game, word(game, inner + 0x14u) + 4u);
                    if (object == 0u) gt_core_null_object_check(game);
                    const float answer_2 = call_virtual(game, object, 0x54u, {object}).f0;
                    output->f0 = answer_2;
                    gt_core_holder_destroy(game, &inner);
                }
                gt_core_holder_destroy(game, &outer);
            }
            gt_core_holder_destroy(game, &list.f0);
        }
    }
    Ptr<Object_0891179C_entry> group = &g_road_attribute_sound_table;
    for (u32 index = 0u; index != 0x10u; ++index, ++group) {
        u32 entry = group;
        for (u32 slot = 0u; slot != 3u; ++slot, entry += 0x288u) {
            const u64 both = compute_rotating_string_hash(game, entry);
            put(game, entry + 0x10u, static_cast<u32>(both));
            put(game, entry + 0x14u, static_cast<u32>(both >> 32));
            u32 mask = 0u;
            for (u32 bit = 0u; bit != 8u; ++bit) {
                u32 value = 0u;
                if (u8_at(game, entry + 0x69u + 0x4Cu * bit) != 0u) value = static_cast<u32>(static_cast<s32>(static_cast<s8>((1u << (7u - bit)))));
                mask = (value | mask) & 0xFFu;
            }
            put8(game, entry + 0x281u, mask);
        }
    }
    g_sound_global_tables_is_ready = 1u;
    gt_core_holder_destroy(game, &second.core);
    return gt_core_holder_destroy(game, &first);
}

// Builds two "rtext.rt2" paths from the names that `source` gives (virtual slots 0x108 and 0x10C; low 2 bits of the second kept
// at self+0x31) and passes each to 0x08BC0808, for the holders at self+0x34 and self+0x3C, releasing the returned blocks.
GT_FUNCTION(0x08911B80u, start_rtext_loads, Void, (Game &game, Ptr<Object_08911594_1> self, Ptr<Object_0889C2C0_5> first_option, Ptr<Object_0889C2C0_2> second_option, u32 source)) {
    GT_FRAME(0x60u);
    GT_LOCAL(Object_08BC0808_5, local_0, 0u);
    GT_LOCAL(Object_08BC0808_5, local_8, 8u);
    GT_LOCAL(u8, text, 0x10u);
    const u32 name = call_virtual(game, source, 0x108u, {source}).v0;
    const u32 kind = call_virtual(game, source, 0x10Cu, {source}).v0;
    put8(game, self + 0x31u, kind & 3u);
    gt_libc_snprintf(game, address_of(text), 0x20u, text_08CA19BC, name, data_08C8A5F8.address);
    local_8.f0 = 0u;
    local_8.block = 0u;
    start_load_task(game, self + 0x34u, pointer_cast<Object_088D8B20_1>(second_option), address_of(text), first_option, 0x10u, &local_8);
    release_block(game, local_8.block);
    const u32 kind_name = table_rtext_kind_names[kind];
    gt_libc_snprintf(game, address_of(text), 0x20u, text_08CA19D4, kind_name, name, data_08C8A5F8.address);
    local_0.f0 = 0u;
    local_0.block = 0u;
    start_load_task(game, self + 0x3Cu, pointer_cast<Object_088D8B20_1>(second_option), address_of(text), first_option, 0x10u, &local_0);
    release_block(game, local_0.block);
}

GT_FUNCTION(0x08911D80u, func_08911D80, Void, (Game &game, Ptr<Object_0891126C> self, Ptr<Object_0889C2C0_5> first_option, Ptr<Object_0889C2C0_2> second_option, u32 source)) {
    start_rtext_loads(game, self->f0, first_option, second_option, source);
}

// Calls 0x08911D88 with the caller's arguments. Then, when the word at a1 is set and the word at +4 of a2 is set, tail-calls the
// object's virtual slot 3 (+0xC) with the object, 0, 0 and that word as a3. Otherwise returns the call's v0 (0 when the a2 word is clear).
GT_FUNCTION(0x08911ED8u, fill_pointer_and_call_slot_three, Void, (Game &game, Ptr<Object_08911D88> object, Ptr<Object_08911D88_1> slot, Ptr<Object_08911ED8_2> context)) {
    Ptr<Object_08911D88_answer> receiver = 0u;
    u32 value = 0u;
    {
        GT_FRAME(0x10u);
        fill_empty_shared_pointer(game, object, slot);
        receiver = slot->answer;
        if (receiver == 0u) return;
        value = context->f4;
        if (value == 0u) return;
    }
    call_virtual(game, receiver, 0xCu, {receiver, 0u, 0u, value});
}

// func_08912A10(self = a0): constructor. LightMutex_create(self), the flag bytes / words, four Class_08CD5F28_construct rows at
// +0x44 / +0x68 / +0x8C / +0xB0, five reset_smoother blocks at +0x120 / +0x138 / +0x150 / +0x168 / +0x180 (f12 = 0),
// 1.0f at +0x114 / +0x118 / +0x1A8 / +0x7B0, sixteen zeroed 0x40-byte rows at +0x800 and +0x11C cleared. v0 = 0.
GT_FUNCTION(0x08912A10u, func_08912A10, Word, (Game &game, Ptr<Object_08912A10> self)) {
    GT_FRAME(0x20u);

    LightMutex_create(game, address_of(self->mutex));
    put8(game, self + 0x2Eu, 0xFFu);
    put8(game, self + 0x28u, 0u);
    put8(game, self + 0x2Bu, 0u);
    put8(game, self + 0x29u, 0u);
    put8(game, self + 0x2Cu, 0u);
    put8(game, self + 0x2Du, 0u);
    put8(game, self + 0x2Fu, 0u);
    put8(game, self + 0x30u, 0u);
    put8(game, self + 0x31u, 0u);
    self->mutex.channel.tail = 0u;
    self->mutex.channel.first_node = 0u;
    self->mutex.channel.last_node = 0u;
    self->mutex.channel.owner_thread = 0u;
    Class_08CD5F28_construct(game, self + 0x44u);
    Class_08CD5F28_construct(game, self + 0x68u);
    Class_08CD5F28_construct(game, self + 0x8Cu);
    Class_08CD5F28_construct(game, self + 0xB0u);

    for (u32 offset = 0xD4u; offset <= 0x110u; offset += 4u) put(game, self + offset, 0u);
    put_float(game, self + 0x114u, 1.0f);
    put_float(game, self + 0x118u, 1.0f);
    reset_smoother(game, address_of(self->smoother_1), 0.0f);
    reset_smoother(game, address_of(self->smoother_2), 0.0f);
    reset_smoother(game, address_of(self->smoother_3), 0.0f);
    reset_smoother(game, address_of(self->smoother_4), 0.0f);
    reset_smoother(game, address_of(self->smoother_5), 0.0f);
    self->f1A8 = 1.0f;
    self->f198 = 0u;
    self->f19C = 0u;
    self->f1A0 = 0u;
    self->f1A4 = 0u;
    self->f1AC = 0u;
    // The original spins a two-decrement delay loop (0x08912B28) here; it has no side effect.

    self->f7B0 = 1.0f;
    for (u32 offset = 0x7B4u; offset <= 0x7F8u; offset += 4u) put(game, self + offset, 0u);
    for (u32 block = 0u; block != 4u; ++block) {
        const u32 base = self + 0x800u + block * 0x40u;
        for (u32 offset = 0u; offset <= 0x34u; offset += 4u) put(game, base + offset, 0u);
    }
    put(game, self + 0x11Cu, 0u);
    return 0u;
}

// --- 0x08912C0C ---
// a0 = object: constructor. Initialises the base through 0x08B28DCC, clears 0x28..0x40 and 0xD4..0x110, four
// sub-objects through 0x08AB9284 (+0x44, +0x68, +0x8C, +0xB0), five through 0x0891156C (+0x120, +0x138, +0x150,
// +0x168, +0x180) with f12 = 0 and 1.0f at +0x114/+0x118/+0x1A8, then clears the table at +0x7B0 and +0x800 (four
// passes of 0x40 bytes). v0 = 0.
GT_FUNCTION(0x08912C0Cu, construct_class_08cc5810_object, Void, (Game &game, Ptr<Object_08911594_1> self)) {
    GT_FRAME(0x20u);
    LightMutex_create(game, address_of(self->mutex));
    put8(game, self + 0x2Eu, 0xFFFFFFFFu);
    put8(game, self + 0x28u, 0u);
    put8(game, self + 0x2Bu, 0u);
    put8(game, self + 0x29u, 0u);
    put8(game, self + 0x2Cu, 0u);
    put8(game, self + 0x2Du, 0u);
    put8(game, self + 0x2Fu, 0u);
    put8(game, self + 0x30u, 0u);
    put8(game, self + 0x31u, 0u);
    self->mutex.channel.tail = 0u;
    self->mutex.channel.first_node = 0u;
    self->mutex.channel.last_node = 0u;
    self->mutex.channel.owner_thread = 0u;
    Class_08CD5F28_construct(game, self + 0x44u);
    Class_08CD5F28_construct(game, self + 0x68u);
    Class_08CD5F28_construct(game, self + 0x8Cu);
    Class_08CD5F28_construct(game, self + 0xB0u);
    for (u32 offset = 0xD4u; offset <= 0x110u; offset += 4u) put(game, self + offset, 0u);
    put_float(game, self + 0x114u, 1.0f);
    put_float(game, self + 0x118u, 1.0f);
    reset_smoother(game, address_of(self->high_smoother), 0.0f);
    reset_smoother(game, address_of(self->f138), 0.0f);
    reset_smoother(game, address_of(self->f150), 0.0f);
    reset_smoother(game, address_of(self->wave_a), 0.0f);
    reset_smoother(game, address_of(self->wave_b), 0.0f);
    self->f1A8 = 1.0f;
    self->rate_factor = 0.0f;
    self->f19C = 0.0f;
    self->depth = 0.0f;
    self->f1A4 = 0.0f;
    self->sample_count = 0u;
    u32 counter = 0x7Fu;
    for (;;) {
        const bool again = counter != 0u;
        counter -= 1u;
        if (!again) break;
    }
    self->blend_factor = 1.0f;
    self->f7B4 = 0u;
    self->f7BC = 0.0f;
    self->f7B8 = 0.0f;
    self->x = 0.0f;
    self->z = 0.0f;
    self->y = 0.0f;
    self->f7CC = 0.0f;
    self->f7D4 = 0.0f;
    self->f7D0 = 0.0f;
    self->f7D8 = 0.0f;
    self->f7E0 = 0.0f;
    self->f7DC = 0.0f;
    self->head.x = 0.0f;
    self->head.z = 0.0f;
    self->head.y = 0.0f;
    self->tail.x = 0.0f;
    self->tail.z = 0.0f;
    self->tail.y = 0.0f;
    u32 table = self + 0x800u;
    for (u32 passes = 4u; passes != 0u; passes -= 1u, table += 0x40u) {
        put(game, table, 0u);
        put(game, table + 0x04u, 0u);
        put(game, table + 0x08u, 0u);
        put(game, table + 0x10u, 0u);
        put(game, table + 0x14u, 0u);
        put(game, table + 0x20u, 0u);
        put(game, table + 0x24u, 0u);
        put(game, table + 0x0Cu, 0u);
        put(game, table + 0x18u, 0u);
        put(game, table + 0x1Cu, 0u);
        put(game, table + 0x28u, 0u);
        put(game, table + 0x2Cu, 0u);
        put(game, table + 0x30u, 0u);
        put(game, table + 0x34u, 0u);
    }
    put(game, self + 0x11Cu, 0u);
}

// Class_08CC5810_construct(holder *out): make_with_static — a 2304-byte object (construct_class_08cc5810_object), static 0x08D76A10
// (vtable 0x08CC5810).
GT_FUNCTION(0x08912E08u, Class_08CC5810_construct, Void, (Game &game, Ptr<Object_0891126C> value)) {
    GT_FRAME(0x10u);
    {
        const Ptr<Object_0891126C> out = value;
        const Ptr<Object_08911594_1> object = static_cast<u32>(operator_new(game, 2304u));
        (void)construct_class_08cc5810_object(game, object + 0u);
        out->f0 = object;
        if (g_08D76A08->is_initialized == 0u && static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(&g_08D76A08))) != 0u) {
            g_08D76A10 = methods_08CC5810;
            (void)cxa_guard_release(game, &g_08D76A08);
        }
        out->f4 = &g_08D76A10;
    }
}

GT_FUNCTION(0x08912EA4u, Class_08CC5810_construct_2, Word, (Game &game, Ptr<Object_08912EA4> value)) {
    u32 result = 0u;
    GT_FRAME(0x10u);
    // The asm's `lui $v0` leaves v0 = 0x08D70000 (high half of the slot 0x08D76A10, whose low half is positive),
    // so v0 on the guard-set exit is 0x08D70000, not the 0x08D70000 raw immediate the other singletons use.
    {
        Ptr<Object_08912EA4> self = value;
        const Ptr<Object_08911594_1> obj = static_cast<u32>(operator_new(game, 0x0900u));
        construct_class_08cc5810_object(game, obj);
        self->f0 = obj;
        result = 0x08D70000u;
        if (s8_at(game, &g_08D76A08) == 0) {
            const u32 answer = static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(&g_08D76A08)));
            result = answer;
            if (answer != 0u) {
                g_08D76A10 = methods_08CC5810;
                result = static_cast<u32>(cxa_guard_release(game, &g_08D76A08));
            }
        }
        self->f4 = &g_08D76A10;
    }
    return result;
}

// Teardown of `object` under the heap lock. Only when the byte at +0x28 is set: clears it and every counted link pair at
// +0xD4..+0x110 and in the four 0x40-byte slots at +0x800, releasing each old link. Ends by unlocking.
GT_FUNCTION(0x08912F40u, release_links_under_lock, Word, (Game &game, Ptr<Object_08911594_1> object)) {
    GT_FRAME(0x20u);
    gt_libc_page_heap_heap_lock(game, object);
    if (u8_at(game, object + 0x28u) != 0u) {
        // Each step clears the pair (+n, +n+4) and releases the old link that sat in the second word.
        const u32 first = word(game, object + 0xD8u);
        put8(game, object + 0x28u, 0u);
        object->mutex.channel.list = 0u;
        put(game, object + 0xD8u, 0u);
        release_block(game, first);
        for (u32 offset = 0xDCu; offset <= 0x10Cu; offset += 8u) {
            const u32 link = word(game, object + offset + 4u);
            put(game, object + offset, 0u);
            put(game, object + offset + 4u, 0u);
            release_block(game, link);
        }
        for (u32 index = 0u; index != 4u; ++index) {
            const Ptr<Object_08911FAC_low> slot = object + 0x800u + index * 0x40u;
            const u32 head = slot->f30.control;
            slot->f30.answer = 0u;
            slot->f30.control = 0u;
            release_block(game, head);
            for (u32 part = 0u; part != 3u; ++part) {
                const Ptr<Object_08912F40_entry> entry = address_of(slot->entries[part]);
                const u32 link = entry->link;
                entry->f0 = 0u;
                entry->f4 = 0u;
                entry->f8 = 0u;
                entry->link = 0u;
                release_block(game, link);
            }
        }
    }
    frame.close();
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, object));
}

GT_FUNCTION(0x08913524u, func_08913524, Word, (Game &game, Ptr<Object_0891126C> self)) {
    return release_links_under_lock(game, self->f0);
}

// 0x0891352C (a0 = this): 0x08B344E0(this), 0x08912F40(this), 0x08AB93B4(this + 0xB0), the byte at this + 0x29 cleared and
// 0x08B3457C(this) finishing.
GT_FUNCTION(0x0891352Cu, release_buffers_under_lock, Word, (Game &game, Ptr<Object_08911594_1> self)) {
    GT_FRAME(0x10u);
    {
        gt_libc_page_heap_heap_lock(game, self);
        release_links_under_lock(game, self);
        release_owned_buffer(game, self + 0xB0u);
        put8(game, self + 0x29u, 0u);
    }
    frame.close();
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, self));
}

GT_FUNCTION(0x08913568u, func_08913568, Word, (Game &game, Ptr<Object_08913568> self)) {
    return release_buffers_under_lock(game, self->buffers);
}

} // namespace gt::game
