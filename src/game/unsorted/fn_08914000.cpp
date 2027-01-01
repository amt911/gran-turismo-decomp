// Functions from 08914000 on, in address order.
#include "gt/globals/08CBF.hpp"
#include "gt/globals/08CC1.hpp"
#include "gt/globals/08CC5.hpp"
#include "gt/globals/08CD7.hpp"
#include "gt/globals/08CDD.hpp"
#include "gt/globals/08CF1.hpp"
#include "gt/globals/08CF2.hpp"
#include "gt/types/0882.hpp"
#include "gt/types/0891.hpp"
#include "gt/types/0893.hpp"
#include "gt/types/08BD.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0890.hpp"
#include "gt/functions/0891.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/0895.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x0891570Cu, func_0891570C, Word, (Game &game, Ptr<Object_0891126C> self, u32 helper, u32 owner)) {
    return update_object_with_helper_owner(game, self->f0, helper, owner);
}

// rebuild_suspension_curve_tables(): rebuilds four pairs of lookup records from two byte tables. For i = 0..3: reset_and_cap_bytes(0x08CDDA08 + 0x28 * i, 1) and reset_and_cap_bytes(0x08CDD968 + 0x28 * i, 0); the byte at 0x08CDD988 + 0x28 * i is clamped to 0x32 .. 0xC8. Then for i = 0..3, with the table rows t1 = 0x08CDDA24 + 0x28 * i and t2 = 0x08CDD984 + 0x28 * i (three bytes each) and the 0x84-byte records r1 = 0x08CF1E40 + 0x84 * i and r2 = 0x08CF1C30 + 0x84 * i: memset(r1, 0, 0x84), build_curve_from_bytes(r1, 0x08CDDA08 + 0x28 * i, 0; f12 = 0x3CC6F2D5, row_fraction = t1[0] / 2550.0f), build_two_sided_curve(r1, that, 0; f12 = 0x3C5BE3F9, row_fraction = t1[1] / 2550.0f, f14 = t1[2] / 2550.0f), compute_suspension_terms(r1, that) and the same for r2 with t2 and 0x08CDD968 + 0x28 * i.
// Branches the compared cases do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand and by an independent read-only review, branch targets and delay slots included): `if (value < 0x32u) put8(rt, at, 0x32u);`; `else if (!(value < 0xC9u)) put8(rt, at, 0xFFFFFFC8u);`.
GT_FUNCTION(0x08915714u, rebuild_suspension_curve_tables, Void, (Game &game)) {
    GT_FRAME(0x40u);
    for (u32 i = 0u; i != 4u; ++i) {
        reset_and_cap_bytes(game, data_08CDDA08 + 0x28u * i, 1u);
        reset_and_cap_bytes(game, data_suspension_b_records + 0x28u * i, 0u);
        const Ptr<u8> at = data_08CDD988 + 0x28u * i;
        const u32 value = *at;
        if (value < 0x32u) *at = 0x32u;
        else if (!(value < 0xC9u)) *at = 0xFFFFFFC8u;
    }
    const float divisor = std::bit_cast<float>(0x451F6000u);
    const auto fill = [&](Ptr<Object_0893A854> record, Ptr<Object_08915714_row_fill> row, Ptr<Object_0893A854_1> pair) {
        gt_libc_memset(game, pointer_cast<u8>(record), 0u, 0x84u);
        const float row_fraction = static_cast<float>(static_cast<s32>(row->f0)) / divisor;
        build_curve_from_bytes(game, record, pair, 0u, std::bit_cast<float>(0x3CC6F2D5u), row_fraction);
        const float g13 = static_cast<float>(static_cast<s32>(row->f1)) / divisor;
        const float g14 = static_cast<float>(static_cast<s32>(row->f2)) / divisor;
        build_two_sided_curve(game, record, pair, 0u, std::bit_cast<float>(0x3C5BE3F9u), g13, g14);
        compute_suspension_terms(game, record, pair);
    };
    for (u32 i = 0u; i != 4u; ++i) {
        fill(data_suspension_curve_table_a + 0x84u * i, data_08CDDA24 + 0x28u * i, data_08CDDA08 + 0x28u * i);
        fill(data_suspension_curve_table_b + 0x84u * i, data_suspension_b_record_field + 0x28u * i, data_suspension_b_records + 0x28u * i);
    }
}

GT_FUNCTION(0x08915C38u, get_wheel_load_speed_factors, Word, (Game &game, Ptr<Car> car, u32 selector, Ptr<float> first_out, Ptr<float> second_out)) {
    u32 returned = 0u;
    bool forward = false;
    Ptr<Wheel> wheel = 0;
    {
        GT_FRAME(0x10u);
        wheel = (returned = get_indexed_state_member(game, car, selector));
        const u32 kind_bit = 1u << (wheel->kind & 31u);
        forward = (kind_bit & 0x00200C02u) != 0u;
        if (!forward) {
            *first_out = 0.0f;
            *second_out = float_of(0x3F800000u);  // 1.0f
            returned = 0x00200C02u;
        }
    }
    if (forward) return compute_load_speed_factors(game, wheel, first_out, second_out);
    return returned;
}

// Moves the point at a0 by the vector at a1, with z moved by (a1.z - 1.0f): dst += (src.x, src.y, src.z - 1).
GT_FUNCTION(0x08915CB4u, add_vector_minus_unit_z, Void, (Game &game, Ptr<Vector3> dst, Ptr<Vector3> src)) {
    const float step_z = src->z - 1.0f;
    const float x = dst->x + src->x;
    const float y = dst->y + src->y;
    const float z = dst->z + step_z;
    bits(dst->x) = bits_of(x);
    bits(dst->z) = bits_of(z);
    bits(dst->y) = bits_of(y);
}

// Resets seven (0, 0, 1.0) triples.
GT_FUNCTION(0x08915CF4u, reset_seven_triples, Word, (Game &game, Ptr<Object_08915CF4> entry)) {
    for (u32 index = 0u; index < 7u; ++index) {
        entry->f0 = 0u;
        entry->f4 = 0u;
        entry->f8 = 0x3F800000u;
        ++entry;
    }
    return 7u;
}

// 0x08915D24 (a0, a1 = two arrays of 12-byte records): seven calls 0x08915CB4(a0 + 12i, a1 + 12i), i = 0..6. v0 = the last answer.
GT_FUNCTION(0x08915D24u, add_seven_offset_vectors, Void, (Game &game, Ptr<Vector3> first, Ptr<Vector3> second)) {
    GT_FRAME(0x20u);
    for (u32 i = 0; i < 7u; ++i) add_vector_minus_unit_z(game, first + 0xCu * i, second + 0xCu * i);
}

GT_FUNCTION(0x08915D8Cu, func_08915D8C, Word, (Game &game, Ptr<Object_08910B8C_1> self)) {
    return self->f10 == 2u ? 1u : 0u;
}

// init_float_pairs_in_range(this, x): init_all_float_pairs(entry, x, 0) for the entries of the word array +0x14 from func_08915D8C(this) up to func_08915D9C(this).
GT_FUNCTION(0x08916098u, init_float_pairs_in_range, Void, (Game &game, Ptr<Object_08910B8C_1> self, Ptr<Object_08898918_1> x)) {
    GT_FRAME(0x20u);
    const u32 first = func_08915D8C(game, self);
    const u32 last = func_08915D9C(game, self);
    if (!(static_cast<s32>(first) < static_cast<s32>(last))) return;
    const u32 count = last - first;
    for (u32 k = 0u; k != count; ++k)
        (void)init_all_float_pairs(game, word(game, self + 20u + 4u * first + 4u * k), x, 0u);
}

GT_FUNCTION(0x08916124u, func_08916124, Void, (Game &game, Ptr<Object_08916124> self, Ptr<Object_088C9544_1> value)) {
    self->f4 = value;
}

GT_FUNCTION(0x0891612Cu, func_0891612C, Void, (Game &game, Ptr<Object_0891612C> self)) {
    self->f0 = 0u;
    self->f4 = 0u;
}

GT_FUNCTION(0x08916178u, func_08916178, Void, (Game &)) {
}

GT_FUNCTION(0x08916180u, func_08916180, Void, (Game &)) {
}

// func_08916188 / func_08916194(...): func_08916124 / func_0891612C(0x08CF205C, ...) (tail call).
GT_FUNCTION(0x08916188u, func_08916188, Void, (Game &game, u32, Ptr<Object_088C9544_1> value)) {
    func_08916124(game, pointer_cast<Object_08916124>(&g_08CF205C), value);
}

GT_FUNCTION(0x08916194u, func_08916194, Void, (Game &game)) {
    func_0891612C(game, pointer_cast<Object_0891612C>(&g_08CF205C));
}

// func_089161A0(-, -, i, value): the byte table at 0x08CF205C, entry i + 8.
GT_FUNCTION(0x089161A0u, func_089161A0, Void, (Game &game, u32, u32, u32 index, u32 value)) {
    constexpr u32 kByteSlots = &g_08CF205C;
    put8(game, index + kByteSlots + 0x8u, static_cast<u8>(value));
}

GT_FUNCTION(0x089161C8u, func_089161C8, Void, (Game &)) {
}

GT_FUNCTION(0x089161D0u, func_089161D0, Void, (Game &game, Ptr<u32>, Ptr<Object_088C7844_1> value)) {
    set_value_and_find_index(game, pointer_cast<Object_08916138>(&g_08CF205C), value);
}

GT_FUNCTION(0x089161DCu, func_089161DC, Void, (Game &game, float value, float f1)) {
    g_08CF2070 = bits_of(f1);
    g_08CF206C = bits_of(value);
}

// Sets a three-float vector under the object's lock.
GT_FUNCTION(0x089162F0u, set_vector_under_lock, Word, (Game &game, Ptr<Object_089162F0> self, Ptr<Object_089162F0_1> source)) {
    const u32 lock = self + 0x38u;
    {
        GT_FRAME(0x10u);
        gt_libc_page_heap_heap_lock(game, lock);
        self->x = source->x;
        self->f20 = source->y;
        self->z = source->z;
    }
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, lock));
}

// func_0886B368 with other constants:
GT_FUNCTION(0x08916350u, func_08916350, Word, (Game &game, u32, Ptr<Object_089162F0_1> source)) {
    return set_vector_under_lock(game, pointer_cast<Object_089162F0>(&g_08CF205C), source);
}

GT_FUNCTION(0x08916468u, func_08916468, Void, (Game &game, u32, Ptr<Vector3> vector)) {
    store_vector_under_lock(game, pointer_cast<Object_08916408>(&g_08CF205C), vector);
}

// Function-local statics with inline constructors: get_static_zero_flag_instance, get_forwarded_static_instance, func_088C7F64 (vtable,
// +0x4 = 0) and get_instance_with_methods_08_2, get_instance_with_methods_08 (vtable, the byte +0x4 = 1).
GT_FUNCTION(0x08916474u, get_static_zero_flag_instance, Word, (Game &game)) {
    const u32 value = static_cast<u32>(g_static_zero_flag_is_ready);
    if (value == 0u) {
        GT_FRAME(0x10u);
        if (static_cast<u32>(cxa_guard_acquire(game, &g_static_zero_flag_is_ready)) != 0u) {
            if (false) put8(game, &g_static_zero_flag, static_cast<u8>(0u));
            else g_static_zero_flag = 0u;
            g_zero_flag_methods = methods_08CC5840;
            (void)cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_static_zero_flag_is_ready));
            (void)libc_atexit(game, 0x08916A10u);
        }
    }
    return &g_zero_flag_methods;
}

GT_FUNCTION(0x08916964u, func_08916964, Word, (Game &game)) {
    return smooth_value_toward_target(game, &g_08CF205C);
}

GT_FUNCTION(0x08916970u, func_08916970, Word, (Game &game)) {
    return func_08916964(game);
}

// Builds the static default object once, then draws the item with it.
GT_FUNCTION(0x08916978u, Class_08CC5840_draw_with_default_object, Void, (Game &game, Ptr<u32> self, Ptr<Object_08916978_1> item)) {
    Ptr<Object_08885F78_1> handle = 0u;
    {
        GT_FRAME(0x20u);
        if (g_draw_default_object_is_ready->is_initialized == 0u) {
            if (static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(&g_draw_default_object_is_ready))) != 0u) {
                g_default_object_methods = methods_08CC5870;
                cxa_guard_release(game, &g_draw_default_object_is_ready);
                libc_atexit(game, 0x08916A24u);
            }
        }
        func_089161D0(game, self, item->f1C);
        handle = item->handle;
    }
    func_08AF1DC8(game, handle, &g_default_object_methods, 0x10000u);
}

GT_FUNCTION(0x08916A10u, func_08916A10, Word, (Game &game)) {
    g_zero_flag_methods = methods_08CBF518;
    return methods_08CBF518;
}

GT_FUNCTION(0x08916A24u, func_08916A24, Word, (Game &game)) {
    g_default_object_methods = methods_08CC1730;
    return func_08AF20E8(game, &g_default_object_methods);
}

GT_FUNCTION(0x08916A3Cu, func_08916A3C, Word, (Game &game, Ptr<Object_08916A3C> self)) {
    const Ptr<Object_08916AC0> result = self->f14;
    const Ptr<Object_08916AC0> inner = self->fC;
    self->f10 = result;
    self->f14 = inner;
    return result;
}

// 0x08916A80 (a0 = object): 0x0890B2F4(a0 + 4), then the byte at +0x14 and the word at +0x10 are cleared; v0 = the call's answer.
GT_FUNCTION(0x08916A80u, reset_settings_and_fields, Word, (Game &game, Ptr<Object_08916A80> self)) {
    GT_FRAME(0x10u);
    const u32 result = create_default_settings_2(game, address_of(self->f4));
    self->f14 = static_cast<u8>(0u);
    self->f10 = 0u;
    return result;
}

GT_FUNCTION(0x08916AB0u, func_08916AB0, Void, (Game &game, Ptr<Object_08916AB0> self)) {
    release_holder_via_vtable(game, address_of(self->holder));
}

GT_FUNCTION(0x08916AB8u, func_08916AB8, Void, (Game &game, Ptr<Object_08916A50> self)) {
    release_holder_via_vtable(game, address_of(self->settings));
}

// --- 0x08916AC0: the pad status bits of an object written into a flag block -----------------------------------------------
// a0 = this, a1 = object, entered_word = a byte. The virtual at +0x5C of the object's vtable answers a status word: bit 0x400 disables and so
// does a zero byte. The virtual at +0x50 answers a flag word whose bits 1, 4, 8, 0x10, 0x20 are written as the five values 2, 7, 3,
// 0xA, 0xB of the block at this + 4 (0x0890B030), then 0x0890AEAC gets (enabled, status & 1) and 0x0890B014's answer for index 2 goes
// to the byte at this + 0x15.
GT_FUNCTION(0x08916AC0u, write_pad_status_flags, Void, (Game &game, Ptr<Object_08916AC0> self, Ptr<Object_08916AC0_1> object, u32 entered_word)) {
    const u32 entered = entered_word & 0xFFu;
    GT_FRAME(0x20u);
    const Ptr<Object_0890B014> state = address_of(self->state);
    func_0890AEC4(game);
    const u32 status = call_pointer(game, object->method_table->f5C, {object}).v0;
    const bool enabled = (status & 0x400u) == 0u && entered != 0u;
    const u32 flags = call_pointer(game, object->method_table->f50, {object}).v0;
    set_bit_value(game, state, 0u, (flags >> 1) & 1u);
    set_bit_value(game, state, 4u, enabled ? 1u : 0u);
    const auto write_flag = [&](u32 index, u32 mask) {
        set_bit_value(game, state, index, (enabled && (flags & mask) != 0u) ? 1u : 0u);
    };
    write_flag(2u, 1u);
    write_flag(7u, 4u);
    write_flag(3u, 8u);
    write_flag(0xAu, 0x10u);
    write_flag(0xBu, 0x20u);
    func_0890AEAC(game);
    self->is_dirty = static_cast<u8>(is_bit_set(game, state, 2u));
}

// find_or_refill_cache_node(cache, x) -> the cache node for x's key (virtual +0x24): a hit, else the last node (or the
// tail +0x10) refilled by write_pad_status_flags(node, x, byte +0x19); the node moves to the front (+0xC), the head /
// tail pointers (+0x10, +0x14) following.
GT_FUNCTION(0x08916C58u, find_or_refill_cache_node, Word, (Game &game, Ptr<Object_08916A3C> cache, Ptr<Object_08916AC0_1> x)) {
    if (x == 0u) return 0u;
    GT_FRAME(0x20u);
    const u32 key = call_pointer(game, x->method_table->f24, {x}).v0;
    Ptr<Object_08916AC0> node = cache->fC;
    Ptr<Object_08916AC0> previous = 0u;
    Ptr<Object_08916AC0> mark = cache->f10;
    while (node->key != key) {
        if (mark == node || node->next == 0u) {
            (void)write_pad_status_flags(game, node, x, cache->status_flags);
            mark = cache->f10;
            break;
        }
        previous = node;
        node = node->next;
    }
    if (mark == node) cache->f10 = node->next;
    if (cache->f14 == node) cache->f14 = node->next;
    if (previous != 0u) {
        previous->next = node->next;
        node->next = cache->fC;
        cache->fC = node;
    }
    node->key = key;
    return node;
}

// apply_screen_record_to_answer(this, a, _, d): func_0890AEF0(this + 4, a's +0x1C), then func_0890B00C(this + 4, a's +0x4,
// a's +0x8, &{0x08CC58A8, d}, a's byte +0x28); the local is destroyed with func_08AF484C.
GT_FUNCTION(0x08917060u, apply_screen_record_to_answer, Void, (Game &game, Ptr<Object_08916AC0> self, u32 a, Ptr<Object_08867D0C_1>, Ptr<Object_08916AC0_1> d)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32[2], local_0, 0u);
    (void)func_0890AEF0(game);
    local_0[0] = methods_08CC58A8;
    local_0[1] = d;
    (void)func_0890B00C(game);
    local_0[0] = methods_08CD7310;
    func_08AF484C(game, &local_0[0]);
}

// Class_08CC5890_construct_2(container = a0, count = a1 signed): clears +0/+4/+8 and the bytes +0x18/+0x19, then 0x08BDC338
// (container, 0, count, sp + 8) offers a temporary whose second word at sp + 0xC is released (refcount at +4, then
// the virtual 8 and the refcount at +8 with the virtual 0xC) when set; `count` times: a 0x18-byte node
// (0x08B62344, 0x08916A50) and a 0x10-byte reference (0x08B62344) with vtable 0x08CC5890, counts 1/1 and the node at
// +0xC, held at sp+4 by 0x08B8E380(sp + 4, node, node); the pair at container->array + 8*i is swapped for
// (node, reference), the old reference released the same way, the node's word 0 links the previous node, and the
// new node becomes the previous one. +0x14, +0xC and +0x10 end as the last node. v0 is array + 8*(count-1) (the
// temporary's release answer when count <= 0).
GT_FUNCTION(0x08917300u, Class_08CC5890_construct_2, Void, (Game &game, Ptr<Object_08916A3C> self, s32 count)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    self->status_flags = 1u;
    self->f0 = 0u;
    self->f4 = 0u;
    self->f8 = 0u;
    self->f18 = 0u;
    put(game, frame.at(8u), 0u);
    put(game, frame.at(0xCu), 0u);
      // 0x08917308; still there after the call when the count is 0 (0x08BDC338 returns at once and leaves v0)
    insert_shared_values_2(game, self, 0u, static_cast<u32>(count), frame.at(8u));
    const Ptr<Object_08917300_temporary> temporary = word(game, frame.at(0xCu));
    if (temporary != 0u) {
        const u32 old = temporary->f4;
        temporary->f4 = old - 1u;
        if (old == 1u) {
            call_pointer(game, temporary->f0->f8, {temporary});
            const u32 second = temporary->f8;
            temporary->f8 = second - 1u;
            if (second == 1u) (void)call_pointer(game, temporary->f0->fC, {temporary});
        }
    }
    Ptr<Object_08916AC0> previous = 0u;
    if (count > 0) {
        Ptr<Object_08917300_base_after> list = self->f0;
        for (s32 index = 0; index != count; ++index) {
            const Ptr<Object_08916A50> node = static_cast<u32>(operator_new(game, 0x18u));
            reset_to_default_settings(game, node);
            local_0 = node;
            const Ptr<Object_08BDBF9C> reference = static_cast<u32>(operator_new(game, 0x10u));
            reference->method_table = methods_08CC5890;
            reference->f4 = 1u;
            reference->f8 = 1u;
            reference->held_object = node;
            local_4 = reference;
            ignore_variadic_arguments(game, address_of(local_4), node, node);
            const Ptr<Object_08917300_base_after> element = list + static_cast<u32>(index) * 8u;
            const u32 old_element = element->element;
            const u32 held_node = local_0;
            local_0 = old_element;
            element->element = held_node;
            const Ptr<Object_08917300_held_reference> held_reference = local_4;
            const Ptr<Object_08917300_held_reference> old_reference = element->held_reference;
            local_4 = old_reference;
            element->held_reference = held_reference;
            if (old_reference != 0u) {
                const u32 old = old_reference->f4;
                old_reference->f4 = old - 1u;
                if (old == 1u) {
                    call_pointer(game, old_reference->method_table->f8, {old_reference});
                    const u32 second = old_reference->f8;
                    old_reference->f8 = second - 1u;
                    if (second == 1u) {
                        call_pointer(game, old_reference->method_table->fC, {old_reference});
                    }
                }
            }
            const Ptr<Object_08917300_base_after> base_after = self->f0;
            put(game, base_after[index].element, previous);
            list = self->f0;
            previous = list[index].element;
        }
    }
    self->f14 = previous;
    self->fC = previous;
    self->f10 = previous;
}

// Class_08CC58A8_build_source_matrix(out, source) -> out: the matrix from source's +0x4 object (virtuals +0x10 / +0x14 give a
// position and a rotation, build_matrix4_from_quaternion_translation / func_08B507B8), or identity (func_08B4E648) without it.
GT_FUNCTION(0x08917520u, Class_08CC58A8_build_source_matrix, Word, (Game &game, Ptr<Object_0886CBE8_1> out, Ptr<Object_08917520_1> source)) {
    GT_FRAME(0x30u);
    if (const Ptr<Object_08917520_again> object = source->f4; object != 0u) {
        call_pointer(game, object->method_table->f10, {object, frame.at(0u)});
        const Ptr<Object_08917520_again> again = source->f4;
        call_pointer(game, again->method_table->f14, {again, frame.at(12u)});
        (void)build_matrix4_from_quaternion_translation(game, frame.at(12u), pointer_cast<Object_08B4B114_1>(out), float_at(game, frame.at(0u)), float_at(game, frame.at(4u)), float_at(game, frame.at(8u)));
        (void)func_08B507B8(game, out);
    } else {
        (void)func_08B4E648(game, out);
    }
    return out;
}

// The inner object's vtable slot 0x54, or 10000.0 without one.
GT_FUNCTION(0x089175C0u, Class_08CC58A8_get_inner_float_or_ten_thousand, Float, (Game &game, Ptr<Object_0886CBE8_1> self)) {
    const Ptr<Object_089175C0_inner> inner = bits(self->m01);
    if (inner == 0u) return 10000.0f;
    const Ptr<Object_089175C0_table> table = inner->method_table;
    const u32 method = table->ten_thousand_method;
    low_word_before(game, table);
    float_before(game, 10000.0f); return call_address(game, method, {inner}).f0;
}

// Virtual +0x3C of the object at +4; 8.0 when there is none.
GT_FUNCTION(0x089175F4u, Class_08CC58A8_get_inner_float_or_eight, Float, (Game &game, Ptr<Object_0886CBE8_1> self)) {
    const Ptr<Object_089175C0_inner> object = bits(self->m01);
    const float result = std::bit_cast<float>(0x41000000u);
    if (object == 0u) {
        return result;
    }
    const Ptr<Object_089175C0_table> table = object->method_table;
    const u32 target = table->target;
    low_word_before(game, table);
    float_before(game, std::bit_cast<float>(0x41000000u)); return call_address(game, target, {object}).f0;
}

// Float property of the member at +4 (virtual slot +0x40), with a constant when there is none.
GT_FUNCTION(0x08917624u, Class_08CC58A8_get_inner_float_or_thousandth, Float, (Game &game, Ptr<Object_0886CBE8_1> self)) {
    const Ptr<Object_089175C0_inner> member = bits(self->m01);
    const float result = std::bit_cast<float>(0x3A83126Fu);
    if (member == 0u) return result;
    const Ptr<Object_089175C0_table> vtable = member->method_table;
    const u32 method = vtable->thousandth_method;
    low_word_before(game, vtable);
    float_before(game, std::bit_cast<float>(0x3A83126Fu)); return call_address(game, method, {member}).f0;
}

// Float property of the member at +4 (virtual slot +0x44), with a constant when there is none.
GT_FUNCTION(0x08917658u, Class_08CC58A8_get_inner_float_or_default, Float, (Game &game, Ptr<Object_0886CBE8_1> self)) {
    const Ptr<Object_089175C0_inner> member = bits(self->m01);
    const float result = std::bit_cast<float>(0x3CBF258Cu);
    if (member == 0u) return result;
    const Ptr<Object_089175C0_table> vtable = member->method_table;
    const u32 method = vtable->default_method;
    low_word_before(game, vtable);
    float_before(game, std::bit_cast<float>(0x3CBF258Cu)); return call_address(game, method, {member}).f0;
}

// Float property of the member at +4 (virtual slot +0x4C), with a constant when there is none.
GT_FUNCTION(0x089176B8u, Class_08CC58A8_get_inner_float_or_5500, Float, (Game &game, Ptr<Object_0886CBE8_1> self)) {
    const Ptr<Object_089175C0_inner> member = bits(self->m01);
    const float result = std::bit_cast<float>(0x45ABE000u);
    if (member == 0u) return result;
    const Ptr<Object_089175C0_table> vtable = member->method_table;
    const u32 method = vtable->method_5500;
    low_word_before(game, vtable);
    float_before(game, std::bit_cast<float>(0x45ABE000u)); return call_address(game, method, {member}).f0;
}

// Class_08CC58A8_build_source_projection_matrix(out, source) -> out: the matrix of source's +0x4 object — build_perspective_matrix from its virtuals
// +0x28, +0x2C, +0x34, +0x38, translation (+0x20, +0x24) from virtual +0x30 — or identity without one.
GT_FUNCTION(0x08917758u, Class_08CC58A8_build_source_projection_matrix, Word, (Game &game, Ptr<Object_0886CBE8_1> out, Ptr<Object_08917758_1> source)) {
    GT_FRAME(0x30u);
    if (source->f4 == 0u) {
        (void)func_08B4E648(game, out);
        return out;
    }
    auto ask = [&](u32 slot) {
        const Ptr<Object_08917758_object> object = source->f4;
        return call_pointer(game, word(game, object->method_table + slot), {object}).f0;
    };
    const float a = ask(0x28u), b = ask(0x2Cu), c = ask(0x34u), d = ask(0x38u);
    (void)build_perspective_matrix(game, out, a, b, c, d);
    const Ptr<Object_08917758_object> object = source->f4;
    call_pointer(game, object->method_table->f30, {object, frame.at(0u)});
    bits(out->m21) = word(game, frame.at(4u));
    bits(out->m20) = word(game, frame.at(0u));
    return out;
}

GT_FUNCTION(0x08917840u, func_08917840, Word, (Game &game, Ptr<Object_08917840> self)) {
    return self->f10;
}

GT_FUNCTION(0x08917848u, Class_08CC58E0_get_indexed_element_value, Word, (Game &game, Ptr<Object_0888E77C_2> self, u32 index)) {
    const Ptr<Object_0891FC34_3> object = self->element_refs[index];
    GT_FRAME(0x10u);
    return Ptr<Object_08917848_given>(func_08927E44(game, object))->f70;
}

// func_08917870(this, v, i): set_value_and_notify_entries(this's pointer #i at +0x8, v) (tail call).
GT_FUNCTION(0x08917870u, func_08917870, Void, (Game &game, Ptr<Object_08917870> self, u32 value, u32 index)) {
    set_value_and_notify_entries(game, self->entries[index], value);
}

GT_FUNCTION(0x08917880u, func_08917880, Word, (Game &)) {
    return 1u;
}

// func_08917888(this) -> the byte at +0x18; func_0895BBA4(this) -> whether the byte at +0x11 is 1;
// func_0895EA44(this) -> whether the byte at +0x69 is set.
GT_FUNCTION(0x08917888u, func_08917888, Word, (Game &game, Ptr<Object_0888E77C_2> self)) {
    return self->f18;
}

GT_FUNCTION(0x08917890u, func_08917890, Word, (Game &game, Ptr<Object_0888E77C_2> self)) {
    return self->f1A;
}

GT_FUNCTION(0x08917898u, func_08917898, Word, (Game &game, Ptr<Object_0888E77C_2> self)) {
    return self->f19;
}

GT_FUNCTION(0x089178A0u, func_089178A0, Void, (Game &game, Ptr<Object_0888E77C_2> self)) {
    const Ptr<Object_0891FC34_3> answer = self->element_refs[1u];
    answer->record_selector = 0u;
}

// Stores a1 at a0+4 and passes the word at a0+8 on to 08927304.
GT_FUNCTION(0x089178C0u, func_089178C0, Word, (Game &game, Ptr<Object_0888E77C_2> object, Ptr<Object_08907AA0> value, Ptr<Object_08907AA0> a2)) {
    const Ptr<Object_0891FC34_3> next = object->element_refs[0u];
    object->f4 = value;
    return set_tables_on_both_parts(game, next, value, a2);
}

// refresh_placement_entries_flag(this): call_on_all_entries(the object +0x8), then +0x14 = 1 when func_08917890(this) is non-zero, else +0x10.
GT_FUNCTION(0x089178D0u, refresh_placement_entries_flag, Void, (Game &game, Ptr<Object_0888E77C_2> self)) {
    GT_FRAME(0x10u);
    (void)call_on_all_entries(game, self->element_refs[0u]);
    const u32 result = func_08917890(game, self);
    self->f14 = result != 0u ? 1u : u32(self->f10);
}

// --- 32 bytes
// A virtual call of slot 0x7C of the object one indirection away: (object, a1, 0, 0, 0, -1).
GT_FUNCTION(0x08917918u, get_second_element_value, Word, (Game &game, Ptr<Object_0888E77C_2> self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08917918_result_v2> result = func_08927E44(game, self->element_refs[1u]);
    return result->f74;
}

GT_FUNCTION(0x08917938u, func_08917938, Word, (Game &game, Ptr<Object_08917938> self)) {
    return self->f14;
}

GT_FUNCTION(0x08917940u, func_08917940, Word, (Game &game, Ptr<Object_08917938> self, u32 index)) {
    return self->entries[index];
}

GT_FUNCTION(0x08917950u, func_08917950, Void, (Game &)) {
}

GT_FUNCTION(0x08917958u, func_08917958, Void, (Game &)) {
}

GT_FUNCTION(0x08917960u, func_08917960, Void, (Game &)) {
}

GT_FUNCTION(0x08917968u, func_08917968, Void, (Game &)) {
}

GT_FUNCTION(0x08917970u, func_08917970, Void, (Game &)) {
}

GT_FUNCTION(0x08917978u, func_08917978, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08917980u, Class_08CC58E0_get_indexed_element_word, Word, (Game &game, Ptr<Object_0888E77C_2> self, u32 index)) {
    GT_FRAME(0x10u);
    {
        const Ptr<Object_08917980_found> found = func_08927E44(game, self->element_refs[index]);
        return found->f6C;
    }
}

GT_FUNCTION(0x089179A8u, Class_08CC58E0_get_indexed_element_field, Word, (Game &game, Ptr<Object_0888E77C_2> self, u32 index)) {
    GT_FRAME(0x10u);
    {
        const Ptr<Object_089179A8_found> found = func_08927E44(game, self->element_refs[index]);
        return found->f78;
    }
}

GT_FUNCTION(0x089179D0u, Class_08CC58E0_get_indexed_object_word, Word, (Game &game, Ptr<Object_0888E77C_2> self, u32 index)) {
    GT_FRAME(0x10u);
    {
        const Ptr<Object_089179D0_found> found = func_08927E44(game, self->element_refs[index]);
        return found->f84;
    }
}

// 0x088FDD40: the callee answers an object; v1 = wsbw(its word at +0xC) and f0 = that word as a float (mtc1 in the
// jr delay slot); v0 keeps the callee's answer.
// 0x089179F8 (self = table, index = index): the callee takes the word at 4 * index + 8; f0 = the float at +0x7C of its answer.
GT_FUNCTION(0x089179F8u, get_indexed_object_first_float, Float, (Game &game, Ptr<Object_089179F8> self, u32 index)) {
    GT_FRAME(0x10u);
    const Ptr<Object_089179F8_found> found = func_08927E44(game, self->f8[index]);
    return found->first_float;
}

// Forwards to 08927AC0 with the pointer at `index` in the list at +8.
GT_FUNCTION(0x08917A20u, func_08917A20, Word, (Game &game, Ptr<Object_08917A20> self, u32 index, float scale)) {
    return pass_scaled_amount_to_object(game, self->f8[index], scale);
}

// get_indexed_object_first_float with other constants:
GT_FUNCTION(0x08917A30u, get_indexed_object_second_float, Float, (Game &game, Ptr<Object_08917A30> self, u32 index)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08917A30_found> found = func_08927E44(game, self->f8[index]);
    return found->second_float;
}

// Byte +0x1FC4 of the object in entry index of the array at +8.
GT_FUNCTION(0x08917A68u, func_08917A68, Word, (Game &game, Ptr<Object_0888E77C_2> self, u32 index)) {
    const Ptr<Object_08917A68_object> object = self->element_refs[index];
    return object->f1FC4;
}

// func_08917A68 with other constants:
GT_FUNCTION(0x08917A7Cu, func_08917A7C, Word, (Game &game, Ptr<Object_08917A7C> self, u32 index)) {
    const Ptr<Object_08917A7C_object> object = self->f8[index];
    return object->f1FCE;
}

GT_FUNCTION(0x08917A90u, func_08917A90, Word, (Game &game, Ptr<Object_08917A90> self)) {
    return func_089273D8(game, self->fC);
}

GT_FUNCTION(0x08917A98u, func_08917A98, Word, (Game &game, Ptr<Object_08917A98> self)) {
    const u32 value = self->fC;
    return word(game, value + 8128u);
}

GT_FUNCTION(0x08917AA4u, func_08917AA4, Word, (Game &game, Ptr<Object_08917AA4> self)) {
    return self->fC + static_cast<std::uint32_t>(8148);
}

// func_08917AB0(this): the byte +0x204C of the object +0xC = 1.
GT_FUNCTION(0x08917AB0u, func_08917AB0, Void, (Game &game, Ptr<Object_0888E77C_2> self)) {
    put8(game, self->element_refs[1u] + 8268u, 1u);
}

GT_FUNCTION(0x08917AC0u, func_08917AC0, Void, (Game &game, Ptr<Object_08917AC0> self, u32 value)) {
    func_0891A854(game, address_of(self->fC->f1B20), value);
}

GT_FUNCTION(0x08917ACCu, func_08917ACC, Void, (Game &game, Ptr<Object_08917ACC> self, u32 value)) {
    const Ptr<Object_08917ACC_answer> answer = self->answer;
    answer->f1FC7 = static_cast<u8>(value);
}

// Stores the value and marks the object as changed.
GT_FUNCTION(0x08917AD8u, func_08917AD8, Word, (Game &game, Ptr<Object_08917AD8> self, u32 value)) {
    self->target->f2106 = static_cast<u8>(value);
    const Ptr<Object_08917AD8_target> target = self->target;
    target->f1FC5 = 1u;
    return 1u;
}

GT_FUNCTION(0x08917AF0u, func_08917AF0, Word, (Game &game, Ptr<Object_08917AF0> self)) {
    const Ptr<Object_08917B08_result> inner = self->inner;
    return u8_at(game, inner + 8454u);
}

GT_FUNCTION(0x08917AFCu, func_08917AFC, Word, (Game &game, Ptr<Object_08917AFC> self)) {
    const Ptr<Object_08917AFC_inner> inner = self->inner;
    return inner->f2107;
}

// flag = flag_word & 0xFF; if flag, call 0x08917AF0 (this, flag); if it answered nonzero, store 1 at owner+0x2107 and return 1.
// Otherwise store 0 at owner+0x2107 and return the owner (owner = *(this+0xC)).
GT_FUNCTION(0x08917B08u, update_owner_flag, Word, (Game &game, Ptr<Object_08917AF0> self, u32 flag_word)) {
    GT_FRAME(0x10u);
    const u32 flag = flag_word & 0xFFu;
    if (flag != 0u) {
        const u32 answer = func_08917AF0(game, self);
        if (answer != 0u) {
            self->inner->f2107 = 1u;
            return 1u;
        }
    }
    const Ptr<Object_08917B08_result> owner = self->inner;
    owner->f2107 = 0u;
    return owner;
}

GT_FUNCTION(0x08917B58u, func_08917B58, Void, (Game &)) {
}

GT_FUNCTION(0x08917C2Cu, find_entry_index_by_keys, Word, (Game &game, Ptr<Object_08917C2C>, Ptr<Object_08917C2C_1> table, u32 key_low, u32 key_high)) {
    const s32 count = static_cast<s32>(table->count);
    u32 found = 0u;
    bool hit = false;
    if (count > 0) {
        Ptr<Object_08917C2C_entry> entry = table->entries;
        for (s32 index = 0; index != count; ++index, ++entry) {
            if (entry->key_low == key_low && entry->key_high == key_high) {
                found = static_cast<u32>(index);
                hit = true;
                break;
            }
        }
    }
    return hit ? found : u32(table->fallback_index);
}

// 0x08917C70 (selector = object): with 0x089277BC(word(this+0xC)) == 3, 0x08927BC8(word(this+0xC), 0x1A) probes the motion
// counter at +0x1FC8 of word(this+0xC) (increment while the flag at +0x1FCD is clear, reset with the flag set at 0x709),
// then the same for the byte at +0x1FCC == 1. v0 = 1 except the final reset path, which answers word(this+0xC).
GT_FUNCTION(0x08917C70u, probe_motion_counter_threshold, Word, (Game &game, Ptr<Object_08917C70> self)) {
    GT_FRAME(0x10u);
    const u32 first = forward_to_object_method(game, self->fC);
    u32 selector;
    if (first != 3u) {
        const Ptr<Object_0891FC34_3> object = self->fC;
        selector = object->selector;
    } else {
        const u32 probe = is_slot_usable_2(game, self->fC, 0x1Au);
        Ptr<Object_0891FC34_3> object = self->fC;
        u32 counter;
        if (probe == 0u || object->f1FCD != 0u) {
            counter = object->counter;
        } else {
            counter = object->counter + 1u;
            object->counter = counter;
            object = self->fC;
        }
        if (static_cast<s32>(counter) < 0x709) {
            selector = object->selector;
        } else {
            object->f1FCD = 1u;
            object = self->fC;
            object->counter = 0u;
            object = self->fC;
            selector = object->selector;
        }
    }
    Ptr<Object_0891FC34_3> result = 1u;
    if (selector == 1u) {
        Ptr<Object_0891FC34_3> object = self->fC;
        u32 counter;
        if (object->f1FCD == 0u) {
            counter = object->counter + 1u;
            object->counter = counter;
            object = self->fC;
            counter = object->counter;
        } else {
            counter = object->counter;
        }
        if (static_cast<s32>(counter) >= 0x709) {
            object->f1FCD = 1u;
            const Ptr<Object_0891FC34_3> reset = self->fC;
            reset->counter = 0u;
            result = self->fC;
        }
    }
    return result;
}

// 0x08917D38 (a0 = self, a1 = out): when the object at self+0xC has its +0x1FC7 flag and its +0x1FCD byte is 1, the
// 0x089277A4(object, 3) answer's +0xC0 byte decides: non-zero queues through 0x08917C2C(self, out, 0, 0x1A) into
// out+8 and sets the object's +0x1FCC to 1, else 0x089277BC's answer 0 goes the 0x08917C2C(self, out, 3, 0) way and
// +0x1FCC clears. Then 0x089274C8(object, out) runs and +0x1FCD clears.
GT_FUNCTION(0x08917D38u, queue_and_select_pending_entry, Word, (Game &game, Ptr<Object_08917C2C> self, Ptr<Object_08917C2C_1> out)) {
    GT_FRAME(0x10u);
    const Ptr<Object_0891FC34_3> object = self->fC;
    Ptr<Object_0891FC34_3> answer = 0u;
    if (object->initialized_flag != 0u) {
        const u32 flag = object->f1FCD;
        if (flag != 1u) {
            return 1u;
        }
        const Ptr<Object_08917D38_queued> queued = func_089277A4(game, object, 3u);
        if (queued->fC0 == 0u) {
            return queued;
        }
        if (forward_to_object_method(game, self->fC) == 3u) {
            out->fallback_index = find_entry_index_by_keys(game, self, out, 0u, 0x1Au);
            self->fC->selector = flag;
        } else {
            if (forward_to_object_method(game, self->fC) == 0u) {
                out->fallback_index = find_entry_index_by_keys(game, self, out, 3u, 0u);
                self->fC->selector = 0u;
            }
        }
        select_entry_from_record(game, self->fC, pointer_cast<Object_08927148_1>(out));
        self->fC->f1FCD = 0u;
        answer = self->fC;
    }
    return answer;
}

GT_FUNCTION(0x08917E1Cu, func_08917E1C, Word, (Game &game, Ptr<Object_08917E1C> self, u32 index)) {
    const Ptr<Object_08917E1C_object> object = self->f8[index];
    return object->f2105;
}

// func_08917E44(this, x): func_089272EC(the object +0x8, 0, x) (tail call).
GT_FUNCTION(0x08917E44u, func_08917E44, Void, (Game &game, Ptr<Object_0888E77C_2> self, Ptr<Object_08865F04_1> a1)) {
    func_089272EC(game, self->element_refs[0u], 0u, a1);
}

GT_FUNCTION(0x08917E54u, func_08917E54, Void, (Game &game, Ptr<Object_08917E54> self)) {
    func_089272F4(game, self->f8);
}

// Forwards to 08927550 with the pointer at `index` in the list at +8.
GT_FUNCTION(0x08917E80u, func_08917E80, Word, (Game &game, Ptr<Object_08917E80> self, u32 item, u32 argument, u32 index)) {
    return select_item_unless_locked(game, self->f8[index], item, argument);
}

GT_FUNCTION(0x08917E90u, initialize_entries_and_clear_flag, Word, (Game &game, Ptr<Object_08917E90> self)) {
    GT_FRAME(0x10u);
    initialize_entries_with_owner(game, self->entries, self);
    const Ptr<Object_0882A278_result> result = self->fC;
    result->f1FCF = 0u;
    return result;
}

GT_FUNCTION(0x08917EC4u, func_08917EC4, Word, (Game &game, Ptr<Object_08917EC4> self, float f0, float f1)) {
    return forward_two_floats_to_object(game, self->f8, f0, f1);
}

// initialize_entries_and_record_lists(this): initialize_entries_with_owner(the object +0x8, this), set_record_list(object, 0, 0x08CDDAD0), set_record_list(object, 1,
// 0x08CDDAF8), then the byte +0x2180 of the object = 1.
GT_FUNCTION(0x08917EE4u, initialize_entries_and_record_lists, Void, (Game &game, Ptr<Object_0888E77C_2> self)) {
    GT_FRAME(0x10u);
    (void)initialize_entries_with_owner(game, self->element_refs[0u], self);
    (void)set_record_list(game, self->element_refs[0u], 0u, &g_low_level_record_table);
    (void)set_record_list(game, self->element_refs[0u], 1u, &g_08CDDAF8);
    put8(game, self->element_refs[0u] + 8576u, 1u);
}

// set_window_max(this, v): +0x10 = v; the byte +0x2180 of the object +0x8 = whether v is positive.
GT_FUNCTION(0x08917F54u, set_window_max, Void, (Game &game, Ptr<Object_08917F54> self, u32 count)) {
    self->f10 = count;
    self->f8->f2180 = static_cast<s32>(count) > 0 ? 1u : 0u;
}

GT_FUNCTION(0x08917FACu, get_indexed_four_floats, Void, (Game &game, u32 dest, Ptr<Object_08917FAC_1> self, u32 index)) {
    GT_FRAME(0x10u);
    copy_four_floats(game, dest, self->f8[index]);
}

GT_FUNCTION(0x08917FE0u, func_08917FE0, Float, (Game &game, Ptr<Object_08917FE0> self)) {
    return get_attached_float(game, address_of(self->f8->f4E0));
}

// Copies the four floats at +0x5C of the object for slot index to a1.
GT_FUNCTION(0x08917FECu, Class_08CC58E0_copy_indexed_object_floats, Word, (Game &game, Ptr<Object_0888E77C_2> self, Ptr<Object_08917FEC_1> out, u32 index)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08917FEC_result> source = address_of(Ptr<Object_08917FEC_given>(func_08927E44(game, self->element_refs[index]))->f5C);
    out->f0 = source->f0;
    out->f4 = source->f4;
    out->f8 = source->f8;
    out->fC = source->fC;
    return source;
}

} // namespace gt::game
