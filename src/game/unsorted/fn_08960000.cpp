// Functions from 08960000 on, in address order.
#include "gt/globals/08CC6.hpp"
#include "gt/globals/08CDE.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/0897.hpp"
#include "gt/types/08BE.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0895.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/game/typed.hpp"
#include "gt/render/video_memory.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

// set_one_pole_filter(filter *f, kind, percent): sets a one-pole sound filter (kind +0x0) from a 0..100 amount —
// kind 1: amount a = max(p / 100, 0.001) (+0xC), b = (1 - a) / -2a (+0x4), c = b x b x -a (+0x8);
// kind 2: g = 1 + (100 - p) / 100 (+0xC), b = (g^2 - 1)^2 / -4g^2 (+0x4), c = -g x sqrt_or_zero(-b) (+0x8);
// kind 3: a = p / 100 (+0xC), b = 0, c = 1 - a; other kinds clear the three.
GT_FUNCTION(0x08960A48u, set_one_pole_filter, Void, (Game &game, Ptr<Object_08960A48> filter, u32 kind, u32 value)) {
    const auto percent = static_cast<s32>(value);
    const float hundredth = std::bit_cast<float>(0x3C23D70Au);
    const auto amount = [&] { return percent <= 0 ? 0.0f : (percent < 101 ? static_cast<float>(percent) : 100.0f); };
    filter->kind = kind;
    if (kind == 2u) {
        const s32 inverse = percent < 0 ? 100 : (percent < 101 ? 100 - percent : 0);
        const float gain = hot::psp_mul(static_cast<float>(inverse), hundredth) + 1.0f;
        const float squared = hot::psp_mul(gain, gain);
        filter->gain = gain;
        const float b = hot::psp_mul(squared - 1.0f, squared - 1.0f) / hot::psp_mul(squared, -4.0f);
        filter->b = b;
        GT_FRAME(0x20u);
        const float root = sqrt_or_zero(game, -b);
        filter->negative_gain_root = hot::psp_mul(-gain, root);
        return;
    }
    if (kind == 3u) {
        const float a = hot::psp_mul(amount(), hundredth);
        filter->b = 0.0f;
        filter->gain = a;
        filter->negative_gain_root = 1.0f - a;
        return;
    }
    if (kind != 1u) {
        filter->gain = 0.0f;
        filter->b = 0.0f;
        filter->negative_gain_root = 0.0f;
        return;
    }
    const float floor = std::bit_cast<float>(0x3A83126Fu);
    const float scaled = hot::psp_mul(amount(), hundredth);
    filter->gain = scaled < floor ? floor : scaled;
    const float a = filter->gain;
    const float b = (1.0f - a) / hot::psp_mul(a, -2.0f);
    filter->b = b;
    filter->negative_gain_root = hot::psp_mul(b, hot::psp_mul(b, -a));
}

// For each of the four objects of get_indexed_state_member, a damped spring steps the value at +0xF8 (its speed at +0xFC) one frame towards a target
// made from the float at +0x30 and get_random_scaled_float; the value stays within -1 and 1, and stops there.
GT_FUNCTION(0x08960D4Cu, update_random_damped_springs, Void, (Game &game, Ptr<Car> self)) {
    GT_FRAME(0x50u);
    for (u32 i = 0u; i != 4u; ++i) {
        const Ptr<Object_08960D4C_a> part = get_indexed_state_member(game, self, i);
        float magnitude = hot::psp_mul(part->magnitude, std::bit_cast<float>(0x3DCCCCCDu));
        const float position = part->position;
        const float speed = part->speed;
        float level = 1.0f;
        if (magnitude < 0.0f) magnitude = -magnitude;
        if (!(2.0f < magnitude)) level = magnitude - 1.0f;
        const float factor = get_random_scaled_float(game, 1.0f);
        const float raised = level + 1.0f;
        const float damping = hot::psp_mul(speed, std::bit_cast<float>(0xC1200000u));
        const float half_target = hot::psp_mul(raised, factor);
        const float target = half_target + half_target - 1.0f;
        const float acceleration = hot::psp_mul(target - position, std::bit_cast<float>(0x43FA0000u)) + damping;
        float new_speed = speed + hot::psp_mul(acceleration, std::bit_cast<float>(0x3C88AB7Cu));
        float new_position = position + hot::psp_mul(new_speed, std::bit_cast<float>(0x3C88AB7Cu));
        if (1.0f < new_position) {
            new_position = 1.0f;
            new_speed = 0.0f;
        } else if (new_position < -1.0f) {
            new_position = -1.0f;
            new_speed = 0.0f;
        }
        part->speed = new_speed;
        part->position = new_position;
    }
}

// set_normalized_vector_lengths(this): for the four entries (get_indexed_state_member) +0x4C = the length of (+0x2C, +0x30)
// (sqrt_or_zero of the squared sum) times 0.02, capped at 1.
GT_FUNCTION(0x08960EF0u, set_normalized_vector_lengths, Void, (Game &game, Ptr<Car> self)) {
    const float scale = std::bit_cast<float>(0x3CA3D709u);
    GT_FRAME(0x30u);
    for (u32 i = 0; i < 4u; ++i) {
        const Ptr<Object_08960EF0_entry> entry = get_indexed_state_member(game, self, i);
        const float y = entry->y, x = entry->x;
        const float length = sqrt_or_zero(game, hot::psp_mul(y, y) + hot::psp_mul(x, x));
        float value = hot::psp_mul(length, scale);
        if (1.0f < value) value = 1.0f;
        entry->length = std::bit_cast<u32>(value);
    }
}

// get_signed_half_wheel_base(this, side) -> this->float18 / 2, negated for sides 0 and 1.
GT_FUNCTION(0x08960FA4u, get_signed_half_wheel_base, Float, (Game &game, Ptr<CarRecord> self, u32 index)) {
    float half = self->wheel_base * 0.5f;
    if (static_cast<s32>(index) < 2) half = -half;
    return half;
}

GT_FUNCTION(0x08960FC8u, func_08960FC8, Word, (Game &)) {
    return data_08CDE714;
}

// The float of the row chosen by `pair` / 2, minus `value`
GT_FUNCTION(0x08960FD4u, get_row_value_minus, Float, (Game &game, Ptr<CarRecord> record, u32 pair, float, float value)) {
    return record->axles[static_cast<s32>(pair) >> 1].fC - value;
}

// Initialises the two-word head and clears the other two.
GT_FUNCTION(0x08960FFCu, func_08960FFC, Void, (Game &game, Ptr<Object_08960FFC> object, u32 value, u32 a2)) {
    object->f0 = value;
    object->f4 = a2;
    object->fC = 0u;
    object->f8 = 0u;
}

// Stores value and a2 at +0 and +4, clears +8 and +0xC.
GT_FUNCTION(0x08961010u, func_08961010, Void, (Game &game, Ptr<Object_08961010> self, u32 value, u32 a2)) {
    self->f0 = value;
    self->f4 = a2;
    self->fC = 0u;
    self->f8 = 0u;
}

// Pops the last word of the stack, zero when empty.
GT_FUNCTION(0x089612E4u, pop_last_word, Word, (Game &game, Ptr<Object_089612E4> self)) {
    const u32 count = self->count;
    u32 value = 0u;
    if (count != 0u) {
        const Ptr<u32> items = self->items;
        self->count = count - 1u;
        value = items[count - 1u];
    }
    return value;
}

// add_or_merge_keyed_flag(list, key, flag): in the circular list at list (next at +0, entries {key +8, flag byte +0xC}), the entry
// with key gets its flag OR-ed with flag (stored as 0/1); when there is none a 0x10-byte node from gt_libc_malloc gets
// {key, flag & 0xFF} and ListNode_hook(node, list) links it.
GT_FUNCTION(0x089613A8u, add_or_merge_keyed_flag, Void, (Game &game, Ptr<Object_089613A8> list, Ptr<Object_088FC214_1> key, u32 flag_word)) {
    const u32 flag = flag_word & 0xFFu;
    for (Ptr<Object_089613A8_node> node = pointer_cast<Object_089613A8_node>(list->next); node != list; node = node->f0) {
        if (word(game, node + 8u) != key) continue;
        const Ptr<Object_089613A8_entry> entry = address_of(node->f8);
        const u32 merged = (entry->f4 | flag) != 0u ? 1u : 0u;
        entry->f4 = merged;
        return;
    }
    GT_FRAME(0x10u);
    const Ptr<Object_089613A8_node_v2> node = static_cast<u32>(gt_libc_malloc(game, 0x10u));
    if (node + 8u != 0u) {
        node->fC = flag;
        node->f8 = key;
    }
    frame.close();
    ListNode_hook(game, pointer_cast<Object_089613A8>(node), list);
}

GT_FUNCTION(0x08961468u, func_08961468, Word, (Game &game, Ptr<Object_08961468> self)) {
    self->f14 = static_cast<u8>(1u);
    return 1u;
}

GT_FUNCTION(0x08961474u, func_08961474, Word, (Game &game, Ptr<Object_08961468> self)) {
    return self->f14;
}

GT_FUNCTION(0x0896147Cu, Class_08CC6850_run_and_set_flag, Word, (Game &game, Ptr<Object_0896147C> self)) {
    GT_FRAME(0x10u);
    func_08961468(game, pointer_cast<Object_08961468>(self));
    self->f48 = 1u;
    return 1u;
}

// Reference-counted pointer assignment: the value at src is copied to self+0xC, and self+0x10 takes the pointer at
// src+4 (count incremented first). The old pointer is released (its slot 8 on the last count, then slot 0xC), and
// the object at self is finished through its slot 0xC; then tail call into 0x08B3457C.
GT_FUNCTION(0x0896167Cu, set_pending_reference, Word, (Game &game, Ptr<Object_0896167C> self, Ptr<Object_0896167C_1> src)) {
    GT_FRAME(0x20u);
    const u32 heap_lock = self + 0x18u;

    gt_libc_page_heap_heap_lock(game, heap_lock);
    const u32 value = src->f0;
    const Ptr<Object_0896167C_cur> old = self->f10;
    self->pending_value = value;
    const Ptr<Object_0896167C_cur> new_object = src->new_reference;
    if (new_object != old) {
        if (new_object != 0u) {
            new_object->reference_count += 1u;
        }
        const Ptr<Object_0896167C_cur> cur = self->f10;
        if (cur != 0u) {
            const u32 prev = cur->reference_count;
            cur->reference_count = prev - 1u;
            if (prev == 1u) {
                call_pointer(game, cur->f0->f8, {cur});
                const u32 prev2 = cur->f8;
                cur->f8 = prev2 - 1u;
                if (prev2 == 1u) {
                    call_pointer(game, cur->f0->fC, {cur});
                }
            }
        }
        self->f10 = new_object;
    }
    call_pointer(game, self->method_table->fC, {self});
    frame.close();
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, heap_lock));
}

GT_FUNCTION(0x089624E4u, func_089624E4, Void, (Game &)) {
}

// func_089624EC(x) -> x.
GT_FUNCTION(0x089624ECu, func_089624EC, Word, (Game &, u32 object)) {
    return object;
}

GT_FUNCTION(0x089624F4u, func_089624F4, Word, (Game &, u32 object)) {
    return object + 0x8u;
}

// has_first_or_third_word(pair) -> whether its first or third word is set.
GT_FUNCTION(0x089624FCu, has_first_or_third_word, Word, (Game &game, Ptr<Object_088D8B20_1> self)) {
    return (self->f0 != 0u || self->middle != 0u) ? 1u : 0u;
}

// 0x08962520 (192 B): two optional blocks, each with calls on its member at +0x6C / +0x40 and a compare; the second block ends in a
// tail call with its member as a0. v0 is left as the last call set it when the second block is null.
GT_FUNCTION(0x08962520u, wait_for_heap_releases, Void, (Game &game, Ptr<Object_08962520> holder)) {
    bool tail = false;
    Ptr<Object_08ACD404_1> tail_arg = 0u;
    {
        GT_FRAME(0x10u);
        const Ptr<Object_08962520_first> first = holder->f0;
        if (first != 0u) {
            const Ptr<Object_08ACD404_1> member = address_of(first->lock);
            RecursiveLock_acquire(game, member);
            const u32 v = get_largest_free_block_size(game, address_of(first->heap));
            if (v != first->expected_free_size) wait_releasing_lock(game, member);
            RecursiveLock_release(game, member);
        }
        const Ptr<Object_08962520_second> second = holder->f8;
        if (second != 0u) {
            const Ptr<Object_08ACD404_1> member = address_of(second->lock);
            RecursiveLock_acquire(game, member);
            const u32 v = get_largest_aligned_free_size(game, address_of(second->f8), 0x80u);
            if (v != second->expected_free_size) wait_releasing_lock(game, member);
            tail = true;
            tail_arg = member;
        }
    }
    if (tail) RecursiveLock_release(game, tail_arg);
}

// get_block_word(this, a, b) -> get_block_word_locked(this + 8, a, b) under the lock +0x40.
GT_FUNCTION(0x089625E0u, get_block_word, Word, (Game &game, Ptr<Object_089625E0> self, u32 value, u32 mode)) {
    GT_FRAME(0x20u);
    (void)RecursiveLock_acquire(game, address_of(self->lock));
    const u32 result = get_block_word_locked(game, address_of(self->block), value, mode);
    (void)RecursiveLock_release(game, address_of(self->lock));
    return result;
}

// 0x089628B0 (a0 = this, a1 = an argument, a2 = a value): 0x08BE43B0(self, a1), the member at +8 takes (word(self), a2, sp)
// through 0x08BE3FB4, 0x08BE3B38(member, 0x80) answers what is stored at +0x3C, and +0x40 is built by 0x08B28D34.
// v0 = that last call's result.
GT_FUNCTION(0x089628B0u, func_089628B0, Word, (Game &game, Ptr<Object_089628B0> self, u32 argument_value, u32 value)) {
    GT_FRAME(0x20u);
    copy_and_add_ref(game, pointer_cast<Object_08BE43B0>(self), argument_value);
    const Ptr<Object_08BE3F0C> member = address_of(self->block_list);
    initialize_block_lists(game, member, self->f0, value);
    self->block_list.lock.channel.waiters = get_largest_aligned_free_size(game, pointer_cast<Object_08BE3B38>(member), 0x80u);
    return RecursiveLock_reset(game, self + 0x40u);
}

// out receives two shared pointers, names = {first name, second name}. Clears the output, then for each
// non-null name builds the object through temporary shared pointers and copies it into the output.
GT_FUNCTION(0x0896301Cu, load_shared_object_pair, Void, (Game &game, Ptr<Object_0896301C> out, Ptr<Object_0896301C_1> names)) {
    GT_FRAME(0x40u);
    GT_LOCAL(Object_0896301C_temporary_assign, local_10, 0x10u);

    const u32 first = names->f0;
    const u32 second = names->f4;
    out->f0 = 0u;
    out->f4 = 0u;
    out->f8 = 0u;
    out->fC = 0u;

    // Stores the object in `slot` and shares its control block, read from `temporary`; then drops the temporary's use.
    const auto assign = [&](Ptr<Object_0896301C> slot, Ptr<Object_0896301C_temporary_assign> temporary) {
        const u32 built = temporary->f0;
        const u32 previous = slot->f4;
        u32 block = temporary->f4;
        slot->f0 = built;
        if (block != previous) {
            retain_block(game, block);
            release_block(game, slot->f4);
            slot->f4 = block;
            block = temporary->f4;
        }
        release_block(game, block);
    };

    if (first != 0u) {
        const u32 allocated = allocate_aligned_with_retry(game, 0x80u, first);
        construct_shared_pointer(game, frame.at(0u), allocated, 0x08B35254u);
        const Ptr<Object_08BE45C4> object = static_cast<u32>(operator_new(game, 0xA0u));
        construct_shared_pool_owner(game, object, frame.at(0u), first);
        put(game, frame.at(0x18u), object);
        const Ptr<Object_08BE41B0> counter = static_cast<u32>(operator_new(game, 0x10u));
        counter->f4 = 1u;
        counter->owned_record = object;
        counter->method_table = methods_08CC6928;
        counter->f8 = 1u;
        put(game, frame.at(0x1Cu), counter);
        ignore_variadic_arguments(game, frame.at(0x1Cu), object, object, 1u);

        release_block(game, word(game, frame.at(4u)));
        assign(out, frame.at(0x18u));
    }

    if (second == 0u) return;
    const u32 allocated = render::take_video_memory(game, second);
    construct_shared_pointer(game, frame.at(8u), allocated, 0x08B59ADCu);
    make_shared_object(game, pointer_cast<Object_08BE449C>(&local_10), frame.at(8u), second, 0u);
    assign(out + 8u, &local_10);
    release_block(game, word(game, frame.at(0x0Cu)));
}

// Fills a parameter block with its default values (float bit patterns) and a 32-entry table.
GT_FUNCTION(0x08963D84u, set_default_parameters, Word, (Game &game, Ptr<Object_08963D84> self)) {
    self->f4 = 0xC0800000u;
    self->f18 = 0x3E19999Au;
    self->f1C = 0xBD75C28Fu;
    self->f34 = 0x3CF5C28Fu;
    self->f40 = 0xC0000000u;
    self->f4C = 0x40266666u;
    self->f68 = 0x4059999Au;
    self->f28 = 0x3E99999Au;
    self->f3C = 0x41500000u;
    self->f6C = 0xBDCCCCCDu;
    self->f44 = 0x3F666666u;
    self->f78 = 0x43960000u;
    self->f48 = 0x3E851EB8u;
    self->f80 = 0x41A00000u;
    self->f70 = 0x420C0000u;
    self->f60 = 0x42200000u;
    self->f64 = 0x3F4CCCCDu;
    self->f74 = 0x42C80000u;
    self->f7C = 0x41200000u;
    self->f0 = 0x42700000u;
    self->f8 = 0x3F4CCCCDu;
    self->fC = 0x3F800000u;
    self->f10 = 0u;
    self->f14 = 0x3F800000u;
    self->f20 = 0x3F333333u;
    self->f24 = 0u;
    self->f2C = 0u;
    self->f30 = 0u;
    self->f38 = 0x3DCCCCCDu;
    self->f50 = 0u;
    self->f54 = 0x42200000u;
    self->f58 = 0x42C80000u;
    self->f5C = 0x41200000u;
    self->f84 = 0xC2700000u;
    self->f88 = 0x42480000u;
    self->f8C = 0x42A00000u;
    self->f90 = 0x43AF0000u;
    self->f94 = 0xC1B00000u;
    self->f98 = 0x40000000u;
    self->f9C = 0x43870000u;
    self->fA0 = 0xC1D80000u;
    self->fA4 = 0x3FB0A3D7u;
    self->fB0 = 0x3BD4FDF4u;
    self->fB4 = 0x42040000u;
    self->fBC = 0x3BA3D70Au;
    self->fC0 = 0x40E00000u;
    self->fC4 = 0x3F11EB85u;
    self->fC8 = 0x414147AEu;
    self->fA8 = 0x42700000u;
    self->fB8 = 0x3D4CCCCDu;
    self->fD0 = 0x41F00000u;
    self->fD4 = 0x40A00000u;
    self->fAC = 0x3D4CCCCDu;
    self->fCC = 0u;
    for (u32 i = 0; i < 0x20u; ++i) {
        const float index = static_cast<float>(static_cast<s32>(i));
        const float scaled = hot::psp_mul(index, std::bit_cast<float>(0x3F333333u));
        const float next = index + std::bit_cast<float>(0x3F800000u);
        const float weight = hot::psp_mul(scaled, std::bit_cast<float>(0x3DCCCCCDu));
        self->fD8[i].f0 = 0x3F147AE1u;
        self->fD8[i].f4 = next;
        self->fD8[i].f8 = weight;
    }
    self->f27C = 0x3E99999Au;
    self->fD8[0u].f4 = float_of(0x3E4CCCCDu);
    self->fD8[0u].f8 = float_of(0x3ECCCCCDu);
    self->fD8[1u].f4 = float_of(0x3F99999Au);
    self->fD8[1u].f8 = float_of(0x3F4CCCCDu);
    self->fD8[2u].f4 = float_of(0x40400000u);
    self->fD8[2u].f8 = float_of(0x3F8CCCCDu);
    self->fD8[3u].f4 = float_of(0x41000000u);
    self->fD8[3u].f8 = float_of(0x3FD9999Au);
    self->fD8[4u].f4 = float_of(0x41500000u);
    self->f258 = 0x5u;
    self->f25C = 0x42C80000u;
    self->f260 = 1u;
    self->f264 = 0x40000000u;
    self->f274 = 0x40200000u;
    self->f278 = 0x3F000000u;
    self->fD8[4u].f8 = float_of(0x40000000u);
    self->f268 = 0u;
    self->f26C = 0u;
    self->f270 = 0u;
    return 1u;
}

} // namespace gt::game
