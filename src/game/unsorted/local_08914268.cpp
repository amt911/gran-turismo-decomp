// Functions that share the helpers of this file.
#include "gt/globals/08CA1.hpp"
#include "gt/globals/08CDD.hpp"
#include "gt/globals/08CE9.hpp"
#include "gt/globals/08CEA.hpp"
#include "gt/globals/08CF1.hpp"
#include "gt/types/0891.hpp"
#include "gt/types/08AB.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0891.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"

#include <bit>
#include <cmath>

namespace gt::game {

using namespace structured;

namespace {

// The FPU's neg.s flips the sign bit even of a NaN, and add.s/div.s keep the host's operand order for NaNs; kept out of
// line so the compiler cannot fold `a + -b` into `a - b` (that changes a NaN's sign).
[[gnu::noinline]] float neg_s(float value) {
    return std::bit_cast<float>(std::bit_cast<std::uint32_t>(value) ^ 0x80000000u);
}
[[gnu::noinline]] float add_s(float a, float b) { return a + b; }
[[gnu::noinline]] float div_s(float a, float b) { return a / b; }
// Silences a child object (nothing for a null one): level 0 through slot +0x48, then slot +0x54.
static void quench(Game &game, u32 child) {
    if (child == 0u) return;
    call_virtual(game, child, 0x48u, {child}, {0.0f});
    call_virtual(game, child, 0x54u, {child});
}
// Sets level and pitch of a child and starts it (slots +0x48, +0x44, +0x28, +0x54, +0x50).
static void start_child(Game &game, u32 child, float level, float pitch) {
    call_virtual(game, child, 0x48u, {child}, {level});
    call_virtual(game, child, 0x44u, {child}, {pitch});
    call_virtual(game, child, 0x28u, {child, 1u});
    call_virtual(game, child, 0x54u, {child});
    call_virtual(game, child, 0x50u, {child});
}
static float clamp_0_05_4(float value) {
    if (value < 0.05f) return 0.05f;
    if (value < 4.0f) return value;
    return 4.0f;
}

} // namespace

// One update of the object `self` with its helper and owner objects. Every exit unlocks the heap and returns what that gave.
GT_FUNCTION(0x08914268u, update_object_with_helper_owner, Word, (Game &game, Ptr<Object_08911594_1> self, u32 helper, u32 owner)) {
    GT_FRAME(0x170u);
    GT_LOCAL(Object_08911594, local_0, 0u);
    GT_LOCAL(u32[3], local_C, 0xCu);
    // The two objects are spilled and re-read from the frame: a callee can change them.
    const u32 helper_slot = frame.at(0x10Cu);
    const u32 owner_slot = frame.at(0x110u);
    put(game, helper_slot, helper);
    put(game, owner_slot, owner);

    gt_libc_page_heap_heap_lock(game, self);

    if (u8_at(game, self + 0x28u) == 0u) {
        if (s8_at(game, self + 0x2Du) >= 3) return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, self));
        initialize_from_source_object(game, self, word(game, helper_slot), word(game, owner_slot));
    }
    const u32 requested = u8_at(game, self + 0x2Au);
    const Ptr<Object_08911044> wave_a = address_of(self->wave_a);
    const Ptr<Object_08911044> wave_b = address_of(self->wave_b);
    if (requested != 0u) {
        put8(game, self + 0x2Au, 0u);
        self->high_smoother.steps = 0u;
        self->f138.steps = 1u;
        self->f150.steps = 1u;
        self->f138.f0 = 0.0f;
        wave_a->steps = 1u;
        self->f150.f0 = 0.0f;
        wave_b->steps = 1u;
        self->wave_a.f0 = 0.0f;
        put8(game, self + 0x2Eu, 0xFFu);
        self->wave_b.f0 = 0.0f;
    }

    // The helper's two rectangles and the centre, and the anchor the owner answers with.
    func_08AB89FC(game, word(game, helper_slot));
    func_08AB89BC(game, word(game, helper_slot));
    const Ptr<Vector3> anchor = self + 0x1B0u;
    u32 object = word(game, owner_slot);
    call_virtual(game, object, 0x10u, {object, frame.at(0x30u)});
    func_08AB89C4(game, word(game, helper_slot), float_at(game, frame.at(0x30u)), float_at(game, frame.at(0x34u)), float_at(game, frame.at(0x38u)));
    object = word(game, owner_slot);
    call_virtual(game, object, 0x18u, {object, anchor});
    object = word(game, owner_slot);
    if (call_virtual(game, object, 0x38u, {object}).v0 != 0u) {
        average_sample_history(game, &local_0, self);
    } else {
        local_0.x = anchor->x;
        local_0.y = bits_of(anchor->y);
        local_0.z = bits_of(anchor->z);
    }
    func_08AB89CC(game, word(game, helper_slot), local_0.x, float_of(local_0.y), float_of(local_0.z));
    const Ptr<Object_08911044> centre = address_of(self->high_smoother);
    object = word(game, owner_slot);
    call_virtual(game, object, 0x14u, {object, frame.at(0x18u)});
    func_08AB89F4(game, word(game, helper_slot), frame.at(0x18u));
    local_C[0] = 0u;
    local_C[1] = 0u;
    local_C[2] = 0u;
    object = word(game, owner_slot);
    centre->f0 = call_virtual(game, object, 0x7Cu, {object}).f0;
    object = word(game, owner_slot);
    call_virtual(game, object, 0x8Cu, {object, frame.at(0x18u)});

    // The angle from the rectangle's last two floats, its sign, and the rate the rest of the body is paced by.
    const float drop = float_at(game, frame.at(0x20u));
    const float divisor = 0.0f <= drop ? float_at(game, frame.at(0x24u)) : neg_s(float_at(game, frame.at(0x28u)));
    float sign = 1.0f;
    float slope = 0.0f;
    if (divisor != 0.0f) {
        slope = div_s(drop, divisor);
        sign = slope < 0.0f ? -1.0f : 1.0f;
    }
    const float shaped = psp_mul(sign, compute_power(game, std::fabs(slope), 0.5f));
    const float depth = self->depth;
    const float inside = self->high_smoother.level;
    self->wave_b.f0 = shaped;
    self->wave_a.f0 = shaped;
    const float drop_after_call = float_at(game, frame.at(0x20u));
    const float held = drop_after_call < 0.0f ? 0.0f : drop_after_call;
    const float swing = neg_s(float_at(game, frame.at(0x28u)));
    const float rate = psp_mul(psp_mul(self->rate_factor, float_of(0x411CE80Au)), float_of(0x44330CCDu)) / depth;
    const float travel = add_s(held, swing);
    if (rate <= 0.0f) return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, self));
    self->f138.f0 = sqrt_or_zero(game, inside / depth);
    float step = div_s(travel, psp_mul(rate, 1.05f));
    if (step < 0.0f) step = 0.0f;
    self->f150.f0 = sqrt_or_zero(game, step);

    // The mode the body works in: 4 for a signed byte under +0x2D of 3 or more, else the switch on +0x2F decides.
    const u32 mode_slot = frame.at(0x108u);
    const u32 direction_slot = frame.at(0x104u);
    if (s8_at(game, self + 0x2Du) < 3) {
        u32 mode = 4u;
        u32 direction = self + 0x7C0u;
        switch (s8_at(game, self + 0x2Fu)) {
        case 0:
        case 1:
            if (u8_at(game, self + 0x2Cu) != 0u) {
                direction = &g_direction_vector_table;
                mode = 0u;
            } else {
                mode = 1u;
            }
            break;
        case 2:
        case 3:
            mode = u8_at(game, self + 0x2Cu) == 0u ? 3u : 2u;
            break;
        default:
            break;
        }
        put(game, mode_slot, mode);
        put(game, direction_slot, direction);

        // Two scaled passes: the first drives the child at +0xD4, the second the one at +0xDC.
        const Ptr<Object_08914268_row> row = data_decibel_gain_tables + (word(game, mode_slot) << 7) - (word(game, mode_slot) << 5);
        const float level_a = wave_a->level;
        const float level_b = float_at(game, self + 0x114u);
        const float level_c = self->f138.level;
        const float magnitude_a = std::fabs(level_a);
        const float squared_a = psp_mul(level_a, magnitude_a);
        const float weight_a = row->f0;
        const float scaled_a = psp_mul(psp_mul(level_c, level_b), weight_a);
        put_float(game, frame.at(0x18u), 1.0f);
        put_float(game, frame.at(0x1Cu), level_a);
        put_float(game, frame.at(0x20u), squared_a);
        put_float(game, frame.at(0x24u), magnitude_a);
        const float amount_a = psp_mul(clamp_0_05_4(dot_vector4(game, frame.at(0x18u), &g_08CF1B90)), scaled_a);
        const float near_a = self->high_smoother.level;
        u32 child = self->mutex.channel.list;
        if (child != 0u) {
            call_virtual(game, child, 0x30u, {child, self + 0x7B4u});
            call_virtual(game, child, 0x34u, {child, word(game, direction_slot)});
            call_virtual(game, child, 0x44u, {child}, {near_a});
            call_virtual(game, child, 0x48u, {child}, {amount_a});
            call_virtual(game, child, 0x50u, {child});
        }

        const float level_d = wave_b->level;
        const float level_e = float_at(game, self + 0x118u);
        const float level_f = self->f150.level;
        const float magnitude_b = std::fabs(level_d);
        const float squared_b = psp_mul(level_d, magnitude_b);
        const float weight_b = row->f4;
        const float scaled_b = psp_mul(psp_mul(level_f, level_e), weight_b);
        put_float(game, frame.at(0x18u), 1.0f);
        put_float(game, frame.at(0x1Cu), level_d);
        put_float(game, frame.at(0x20u), squared_b);
        put_float(game, frame.at(0x24u), magnitude_b);
        const float amount_b = psp_mul(clamp_0_05_4(dot_vector4(game, frame.at(0x18u), &g_08CF1B58)), scaled_b);
        const float near_b = self->high_smoother.level;
        child = word(game, self + 0xDCu);
        if (child != 0u) {
            call_virtual(game, child, 0x30u, {child, self + 0x7CCu});
            call_virtual(game, child, 0x34u, {child, self + 0x7D8u});
            call_virtual(game, child, 0x44u, {child}, {near_b});
            call_virtual(game, child, 0x48u, {child}, {amount_b});
            call_virtual(game, child, 0x50u, {child});
        }
    } else {
        put(game, mode_slot, 4u);
        put(game, direction_slot, self + 0x7C0u);
        if (s8_at(game, self + 0x2Eu) != s8_at(game, self + 0x2Du)) {
            // Turn the object at +0xD4 and the counted ones at +0xDC off (the count is re-read every pass).
            quench(game, self->mutex.channel.list);
            for (s32 index = 0; index < s8_at(game, self + 0x30u); ++index) {
                quench(game, word(game, self + 0xDCu + 8u * static_cast<u32>(index)));
            }
        }
    }

    update_smoothed_value(game, address_of(self->high_smoother));
    update_smoothed_value(game, address_of(self->f138));
    update_smoothed_value(game, address_of(self->f150));
    update_smoothed_value(game, address_of(self->wave_a));
    update_smoothed_value(game, address_of(self->wave_b));

    // One of two bodies, and the tails below; the byte at +0x2D is re-read because a virtual may have written it.
    if (s8_at(game, self + 0x2Du) < 2) {
        // First body: the helper's per-index lookup, five children and the best of the owner's entries.
        object = word(game, owner_slot);
        call_virtual(game, object, 0x110u, {object, frame.at(0x60u)});
        const Ptr<Object_08914268_row_v2> row = data_decibel_gain_tables + (word(game, mode_slot) << 7) - (word(game, mode_slot) << 5);
        float blend = psp_mul(float_at(game, frame.at(0x90u)), row->f20);
        if (word(game, mode_slot) == 0u) blend = psp_mul(blend, self->blend_factor);
        put(game, frame.at(0x30u), 0u);
        put_float(game, frame.at(0x34u), float_of(0x3F4CCCCDu));
        put_float(game, frame.at(0x38u), 1.5f);
        const float level_g = float_at(game, frame.at(0x94u));
        u32 child = self->mutex.channel.fBC;
        if (child != 0u) {
            call_virtual(game, child, 0x30u, {child, frame.at(0x30u)});
            call_virtual(game, child, 0x44u, {child}, {level_g});
            call_virtual(game, child, 0x48u, {child}, {blend});
            call_virtual(game, child, 0x50u, {child});
        }
        const u32 carrier = self + 0x7B4u;
        const float level_h = psp_mul(float_at(game, frame.at(0x7Cu)), row->f8);
        const float level_i = float_at(game, frame.at(0x80u));
        child = word(game, self + 0xECu);
        if (child != 0u) {
            call_virtual(game, child, 0x30u, {child, carrier});
            call_virtual(game, child, 0x34u, {child, word(game, direction_slot)});
            call_virtual(game, child, 0x44u, {child}, {level_i});
            call_virtual(game, child, 0x48u, {child}, {level_h});
            call_virtual(game, child, 0x50u, {child});
        }
        const float level_j = psp_mul(float_at(game, frame.at(0x74u)), row->f10);
        const float level_k = float_at(game, frame.at(0x78u));
        child = word(game, self + 0xF4u);
        if (child != 0u) {
            call_virtual(game, child, 0x30u, {child, carrier});
            call_virtual(game, child, 0x34u, {child, word(game, direction_slot)});
            call_virtual(game, child, 0x44u, {child}, {level_k});
            call_virtual(game, child, 0x48u, {child}, {level_j});
            call_virtual(game, child, 0x50u, {child});
        }
        float gate = float_at(game, frame.at(0x84u));
        u32 holder = word(game, self + 0xFCu);
        bool drive_holder = true;
        if (0.0f < gate) {
            gate = psp_mul(gate, row->fC);
            if (0.0f < gate) {
                if (holder != 0u) {
                    start_child(game, holder, gate, 1.0f);
                    holder = word(game, self + 0xFCu);
                } else {
                    drive_holder = false;
                }
            }
        }
        if (drive_holder && holder != 0u) {
            call_virtual(game, holder, 0x30u, {holder, carrier});
            call_virtual(game, holder, 0x34u, {holder, word(game, direction_slot)});
        }
        put(game, frame.at(0x18u), 0u);
        put_float(game, frame.at(0x1Cu), 1.0f);
        put(game, frame.at(0x20u), 0u);
        put8(game, frame.at(0x24u), 0u);
        object = word(game, owner_slot);
        const s32 count = static_cast<s32>(call_virtual(game, object, 0xACu, {object}).v0);
        float total = 0.0f;
        float best = 0.0f;
        s32 best_index = -1;
        if (count > 0) {
            for (s32 index = 0; index != count; ++index) {
                object = word(game, owner_slot);
                call_virtual(game, object, 0xA8u, {object, frame.at(0x18u), static_cast<u32>(index)});
                if (u8_at(game, frame.at(0x24u)) == 0u) continue;
                const float value = float_at(game, frame.at(0x1Cu));
                total = total + psp_mul(value, value);
                if (best < value) {
                    best = value;
                    best_index = index;
                }
            }
        }
        if (best_index >= 0) {
            object = word(game, owner_slot);
            call_virtual(game, object, 0xB0u, {object, frame.at(0x30u), static_cast<u32>(best_index)});
            const Ptr<Vector3> head = address_of(self->head);
            const Ptr<Vector3> tail = address_of(self->tail);
            head->x = float_at(game, frame.at(0x30u));
            head->z = float_at(game, frame.at(0x38u));
            head->y = float_at(game, frame.at(0x34u));
            tail->x = float_at(game, frame.at(0x3Cu));
            tail->y = float_at(game, frame.at(0x40u));
            tail->z = float_at(game, frame.at(0x44u));
            const float reach = psp_mul(psp_mul(__builtin_sqrtf(total), float_at(game, self + 0x118u)), row->f4);
            fill_pointer_and_call_slot_two(game, word(game, helper_slot), self + 0x104u, text_08CA1A04);
            const float sized = get_random_scaled_float(game, 0.5f) + 0.6f;
            if (0.0f < reach) {
                const u32 target = word(game, self + 0x104u);
                if (target != 0u) start_child(game, target, reach, sized);
            }
        }
        child = word(game, self + 0x104u);
        if (child != 0u) {
            call_virtual(game, child, 0x30u, {child, self + 0x7E4u});
            call_virtual(game, child, 0x34u, {child, self + 0x7F0u});
        }
        if (0.0f < float_at(game, frame.at(0x98u))) {
            const u32 message = word(game, mode_slot) != 0u ? text_08CA1A18.address : text_08CA1A10.address;
            fill_pointer_and_call_slot_two(game, word(game, helper_slot), self + 0x10Cu, message);
            const u32 previous = g_helper_owner_toggle;
            const float amount = psp_mul(float_at(game, frame.at(0x98u)), row->f14);
            const float fade = previous == 0u ? 1.05f : 0.95f;
            g_helper_owner_toggle = previous ^ 1u;
            if (0.0f < amount) {
                const u32 target = self->mutex.channel.reference;
                if (target != 0u) start_child(game, target, amount, fade);
            }
        }
        child = self->mutex.channel.reference;
        if (child != 0u) call_virtual(game, child, 0x30u, {child, address_of(local_C[0])});
    } else {
        if (s8_at(game, self + 0x2Eu) == s8_at(game, self + 0x2Du)) {
            put8(game, self + 0x2Eu, u8_at(game, self + 0x2Du));
            return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, self));
        }
        quench(game, self->mutex.channel.fBC);
        quench(game, word(game, self + 0xECu));
        quench(game, word(game, self + 0xF4u));
        quench(game, word(game, self + 0xFCu));
        quench(game, word(game, self + 0x104u));
        quench(game, self->mutex.channel.reference);
    }

    if (s8_at(game, self + 0x2Du) < 2) {
        // Second body: four groups of three entries, each entry drawing what its mask byte names.
        const u32 mode_128 = word(game, mode_slot) << 7;
        const Ptr<Object_08914268_row_v3> row = data_decibel_gain_tables + mode_128 - (word(game, mode_slot) << 5);
        const u32 mode_24 = (word(game, mode_slot) << 5) - (word(game, mode_slot) << 3);
        const u32 snapshot = g_object_update_snapshot;
        for (u32 group = 0; group != 4u; ++group) {
            const Ptr<Object_08911FAC_low> block = self + 0x800u + (group << 6);
            put(game, frame.at(0xFCu), &g_08CF1BA8 + 0xCu * group);
            const float phase = psp_mul(0.05f, static_cast<float>(group));
            object = word(game, owner_slot);
            const u32 object_a = call_virtual(game, object, 0x44u, {object, group}).v0;
            const float alpha = phase + 0.925f;
            object = word(game, owner_slot);
            const u32 object_b = call_virtual(game, object, 0x40u, {object, group}).v0;
            const u32 object_c = call_virtual(game, object_b, 0x3Cu, {object_b}).v0;
            call_virtual(game, object_a, 0x18u, {object_a, frame.at(0x30u)});
            call_virtual(game, object_b, 0x44u, {object_b, frame.at(0x9Cu)});
            const float low = float_at(game, frame.at(0x9Cu));
            const float high = float_at(game, frame.at(0xA0u));
            const float limit = low < high ? high : low;
            const float half = float_at(game, block + 0x38u);
            float reach = half + half;
            if (reach < 0.0f) reach = 0.0f;
            if (reach < limit) {
                const float across = psp_mul(low, row->f3C);
                const u32 message = word(game, mode_slot) != 0u ? text_08CA1A2C.address : text_08CA1A20.address;
                const float down = psp_mul(high, row->f40);
                fill_pointer_and_call_slot_two(game, word(game, helper_slot), address_of(block->f30), message);
                const float amount = across < down ? down : across;
                if (0.0f < amount) {
                    const u32 target = block->f30.answer;
                    if (target != 0u) start_child(game, target, amount, 1.0f);
                }
            }
            const u32 slot_child = block->f30.answer;
            if (slot_child != 0u) call_virtual(game, slot_child, 0x30u, {slot_child, frame.at(0x30u)});
            put_float(game, block + 0x38u, limit);

            call_virtual(game, object_b, 0x40u, {object_b, frame.at(0x18u), frame.at(0x48u)});
            const Ptr<Object_08ABB924> entry_base = &g_road_attribute_sound_table + call_virtual(game, object_c, 0xCu, {object_c}).v0 * 0x798u;
            const float ax = float_at(game, frame.at(0x18u));
            const float ay = float_at(game, frame.at(0x1Cu));
            put_float(game, frame.at(0x64u), float_at(game, frame.at(0x20u)));
            put_float(game, frame.at(0x68u), __builtin_sqrtf(psp_mul(ax, ax) + psp_mul(ay, ay)));
            put_float(game, frame.at(0x6Cu), ax);
            put_float(game, frame.at(0x70u), ay);
            put_float(game, frame.at(0x74u), std::fabs(float_at(game, frame.at(0x24u))));
            put(game, frame.at(0x60u), snapshot);
            put_float(game, frame.at(0x78u), call_virtual(game, object_b, 0x34u, {object_b}).f0);
            put_float(game, frame.at(0x7Cu), call_virtual(game, object_b, 0x38u, {object_b}).f0);
            put(game, frame.at(0x5Cu), g_frame_field_5c);
            put(game, frame.at(0x50u), block + 0x10u);
            put(game, frame.at(0x58u), block + 0x20u);
            put(game, frame.at(0x48u), block);
            put_float(game, frame.at(0x4Cu), alpha);
            put_float(game, frame.at(0x54u), alpha);

            for (u32 slot_index = 0; slot_index != 3u; ++slot_index) {
                const Ptr<Object_08ABB924> entry = entry_base + 0x288u * slot_index;
                put(game, frame.at(0xF4u), slot_index);
                u32 mask = entry->mask;
                float total = 0.0f;
                float product = 1.0f;
                float combined = 0.0f;
                while (mask != 0u) {
                    const u32 bit = (__builtin_clz(mask) - 0x18u) & 0xFFu;
                    const Ptr<Object_089109A0> item = address_of(entry->items[bit]);
                    const float weight = float_at(game, frame.at(0x60u) + 4u * item->weight_index);
                    const u32 rest = ((1u << (7u - bit)) ^ mask) & 0xFFu;
                    const float influence = evaluate_curve(game, item, weight);
                    switch (item->f49) {
                    case 1:
                        total = total + influence;
                        break;
                    case 2:
                        total = psp_mul(total, influence);
                        break;
                    case 3:
                        product = psp_mul(product, influence);
                        break;
                    case 4:
                        combined = combined == 0.0f ? influence : psp_mul(influence, combined);
                        break;
                    default:
                        break;
                    }
                    mask = rest;
                }

                const Ptr<Object_08914268_key> key = address_of(entry->key);
                const Ptr<Object_08914268_refer> refer = word(game, frame.at(0x48u + 8u * slot_index));
                u32 child = refer->child.answer;
                if (refer->f0 != key->f0 || refer->f4 != key->f4) {
                    refer->f0 = key->f0;
                    refer->f4 = key->f4;
                    if (s8_at(game, entry + word(game, frame.at(0xF4u))) == 0) {
                        child = refer->child.answer;
                    } else if ((entry->flags & 1u) != 0u) {
                        const Ptr<Object_08914268_made> made = find_first_listener_answer_2(game, entry);
                        if (made != 0u) {
                            fill_empty_shared_pointer(game, word(game, helper_slot), address_of(refer->child));
                            child = refer->child.answer;
                            if (child != 0u) call_virtual(game, child, 0xCu, {child, 0u, 0u, made->f4});
                        } else {
                            child = refer->child.answer;
                        }
                    } else {
                        fill_pointer_and_call_slot_two(game, word(game, helper_slot), address_of(refer->child), entry);
                        child = refer->child.answer;
                    }
                }
                if (child == 0u) continue;
                const float span = __builtin_sqrtf(total);
                const u32 index = mode_24 + entry->f280;
                const float wide = float_at(game, data_decibel_gain_tables + 4u * index);  // `index` already holds 24 * mode
                const float scaled = psp_mul(psp_mul(entry->scale_factor, product),
                                             float_at(game, frame.at(0x4Cu + 8u * slot_index)));
                const float sized = psp_mul(psp_mul(wide, span), entry->size_factor);
                call_virtual(game, child, 0x48u, {child}, {sized});
                call_virtual(game, child, 0x44u, {child}, {scaled});
                const u32 again = refer->child.answer;
                call_virtual(game, again, 0x4Cu, {again, 0u}, {combined});
                const u32 last = refer->child.answer;
                if (last != 0u) {
                    call_virtual(game, last, 0x30u, {last, frame.at(0x30u)});
                    call_virtual(game, last, 0x34u, {last, word(game, frame.at(0xFCu))});
                    call_virtual(game, last, 0x50u, {last});
                }
            }
        }
    } else {
        // The counted blocks at +0x800, four slots each.
        const u32 mask_byte = u8_at(game, self + 0x2Du);
        if (s8_at(game, self + 0x2Eu) == s8_at(game, self + 0x2Du)) {
            put8(game, self + 0x2Eu, mask_byte);
            return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, self));
        }
        for (u32 group = 0; group != 4u; ++group) {
            const Ptr<Object_08911FAC_low> block = self + 0x800u + (group << 6);
            const u32 first_child = block->f30.answer;
            put_float(game, block + 0x38u, 0.0f);
            quench(game, first_child);
            quench(game, block->entries[0u].f8);
            quench(game, block->entries[1u].f8);
            quench(game, block->entries[2u].f8);
        }
    }

    put8(game, self + 0x2Eu, u8_at(game, self + 0x2Du));
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, self));
}

} // namespace gt::game
