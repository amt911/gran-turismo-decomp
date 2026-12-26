// Functions that share the helpers of this file.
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
GT_FUNCTION(0x08914268u, func_08914268, Word, (Game &game, u32 self, u32 helper, u32 owner)) {
    Frame frame(game, 0x170u);
    // The two objects are spilled and re-read from the frame: a callee can change them.
    const u32 helper_slot = frame.at(0x10Cu);
    const u32 owner_slot = frame.at(0x110u);
    put(game, helper_slot, helper);
    put(game, owner_slot, owner);

    gt_libc_page_heap_heap_lock(game, self);

    if (u8_at(game, self + 0x28u) == 0u) {
        if (s8_at(game, self + 0x2Du) >= 3) return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, self));
        func_08911FAC(game, self, word(game, helper_slot), word(game, owner_slot));
    }
    const u32 requested = u8_at(game, self + 0x2Au);
    const u32 wave_a = self + 0x168u;
    const u32 wave_b = self + 0x180u;
    if (requested != 0u) {
        put8(game, self + 0x2Au, 0u);
        put8(game, self + 0x134u, 0u);
        put8(game, self + 0x14Cu, 1u);
        put8(game, self + 0x164u, 1u);
        put(game, self + 0x138u, 0u);
        put8(game, wave_a + 0x14u, 1u);
        put(game, self + 0x150u, 0u);
        put8(game, wave_b + 0x14u, 1u);
        put(game, self + 0x168u, 0u);
        put8(game, self + 0x2Eu, 0xFFu);
        put(game, self + 0x180u, 0u);
    }

    // The helper's two rectangles and the centre, and the anchor the owner answers with.
    func_08AB89FC(game, word(game, helper_slot));
    func_08AB89BC(game, word(game, helper_slot));
    const u32 anchor = self + 0x1B0u;
    u32 object = word(game, owner_slot);
    call_virtual(game, object, 0x10u, {object, frame.at(0x30u)});
    func_08AB89C4(game, word(game, helper_slot), float_at(game, frame.at(0x30u)), float_at(game, frame.at(0x34u)),
                  float_at(game, frame.at(0x38u)));
    object = word(game, owner_slot);
    call_virtual(game, object, 0x18u, {object, anchor});
    object = word(game, owner_slot);
    if (call_virtual(game, object, 0x38u, {object}).v0 != 0u) {
        func_08911594(game, frame.at(0u), self);
    } else {
        put_float(game, frame.at(0u), float_at(game, anchor));
        put_float(game, frame.at(4u), float_at(game, anchor + 4u));
        put_float(game, frame.at(8u), float_at(game, anchor + 8u));
    }
    func_08AB89CC(game, word(game, helper_slot), float_at(game, frame.at(0u)), float_at(game, frame.at(4u)), float_at(game, frame.at(8u)));
    const u32 centre = self + 0x120u;
    object = word(game, owner_slot);
    call_virtual(game, object, 0x14u, {object, frame.at(0x18u)});
    func_08AB89F4(game, word(game, helper_slot), frame.at(0x18u));
    put(game, frame.at(0xCu), 0u);
    put(game, frame.at(0x10u), 0u);
    put(game, frame.at(0x14u), 0u);
    object = word(game, owner_slot);
    put_float(game, centre, call_virtual(game, object, 0x7Cu, {object}).f0);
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
    const float shaped = psp_mul(sign, func_08B84A2C(game, std::fabs(slope), 0.5f));
    const float depth = float_at(game, self + 0x1A0u);
    const float inside = float_at(game, self + 0x128u);
    put_float(game, self + 0x180u, shaped);
    put_float(game, self + 0x168u, shaped);
    const float drop_after_call = float_at(game, frame.at(0x20u));
    const float held = drop_after_call < 0.0f ? 0.0f : drop_after_call;
    const float swing = neg_s(float_at(game, frame.at(0x28u)));
    const float rate = psp_mul(psp_mul(float_at(game, self + 0x198u), float_of(0x411CE80Au)), float_of(0x44330CCDu)) / depth;
    const float travel = add_s(held, swing);
    if (rate <= 0.0f) return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, self));
    put_float(game, self + 0x138u, func_08B49D7C(game, inside / depth));
    float step = div_s(travel, psp_mul(rate, 1.05f));
    if (step < 0.0f) step = 0.0f;
    put_float(game, self + 0x150u, func_08B49D7C(game, step));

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
                direction = 0x08CF1BFCu;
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
        const u32 row = 0x08CE9FA8u + (word(game, mode_slot) << 7) - (word(game, mode_slot) << 5);
        const float level_a = float_at(game, wave_a + 8u);
        const float level_b = float_at(game, self + 0x114u);
        const float level_c = float_at(game, self + 0x140u);
        const float magnitude_a = std::fabs(level_a);
        const float squared_a = psp_mul(level_a, magnitude_a);
        const float weight_a = float_at(game, row);
        const float scaled_a = psp_mul(psp_mul(level_c, level_b), weight_a);
        put_float(game, frame.at(0x18u), 1.0f);
        put_float(game, frame.at(0x1Cu), level_a);
        put_float(game, frame.at(0x20u), squared_a);
        put_float(game, frame.at(0x24u), magnitude_a);
        const float amount_a = psp_mul(clamp_0_05_4(func_08B4A7EC(game, frame.at(0x18u), 0x08CF1B90u)), scaled_a);
        const float near_a = float_at(game, self + 0x128u);
        u32 child = word(game, self + 0xD4u);
        if (child != 0u) {
            call_virtual(game, child, 0x30u, {child, self + 0x7B4u});
            call_virtual(game, child, 0x34u, {child, word(game, direction_slot)});
            call_virtual(game, child, 0x44u, {child}, {near_a});
            call_virtual(game, child, 0x48u, {child}, {amount_a});
            call_virtual(game, child, 0x50u, {child});
        }

        const float level_d = float_at(game, wave_b + 8u);
        const float level_e = float_at(game, self + 0x118u);
        const float level_f = float_at(game, self + 0x158u);
        const float magnitude_b = std::fabs(level_d);
        const float squared_b = psp_mul(level_d, magnitude_b);
        const float weight_b = float_at(game, row + 4u);
        const float scaled_b = psp_mul(psp_mul(level_f, level_e), weight_b);
        put_float(game, frame.at(0x18u), 1.0f);
        put_float(game, frame.at(0x1Cu), level_d);
        put_float(game, frame.at(0x20u), squared_b);
        put_float(game, frame.at(0x24u), magnitude_b);
        const float amount_b = psp_mul(clamp_0_05_4(func_08B4A7EC(game, frame.at(0x18u), 0x08CF1B58u)), scaled_b);
        const float near_b = float_at(game, self + 0x128u);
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
            quench(game, word(game, self + 0xD4u));
            for (s32 index = 0; index < s8_at(game, self + 0x30u); ++index) {
                quench(game, word(game, self + 0xDCu + 8u * static_cast<u32>(index)));
            }
        }
    }

    func_08911044(game, self + 0x120u);
    func_08911044(game, self + 0x138u);
    func_08911044(game, self + 0x150u);
    func_08911044(game, self + 0x168u);
    func_08911044(game, self + 0x180u);

    // One of two bodies, and the tails below; the byte at +0x2D is re-read because a virtual may have written it.
    if (s8_at(game, self + 0x2Du) < 2) {
        // First body: the helper's per-index lookup, five children and the best of the owner's entries.
        object = word(game, owner_slot);
        call_virtual(game, object, 0x110u, {object, frame.at(0x60u)});
        const u32 row = 0x08CE9FA8u + (word(game, mode_slot) << 7) - (word(game, mode_slot) << 5);
        float blend = psp_mul(float_at(game, frame.at(0x90u)), float_at(game, row + 0x20u));
        if (word(game, mode_slot) == 0u) blend = psp_mul(blend, float_at(game, self + 0x7B0u));
        put(game, frame.at(0x30u), 0u);
        put_float(game, frame.at(0x34u), float_of(0x3F4CCCCDu));
        put_float(game, frame.at(0x38u), 1.5f);
        const float level_g = float_at(game, frame.at(0x94u));
        u32 child = word(game, self + 0xE4u);
        if (child != 0u) {
            call_virtual(game, child, 0x30u, {child, frame.at(0x30u)});
            call_virtual(game, child, 0x44u, {child}, {level_g});
            call_virtual(game, child, 0x48u, {child}, {blend});
            call_virtual(game, child, 0x50u, {child});
        }
        const u32 carrier = self + 0x7B4u;
        const float level_h = psp_mul(float_at(game, frame.at(0x7Cu)), float_at(game, row + 8u));
        const float level_i = float_at(game, frame.at(0x80u));
        child = word(game, self + 0xECu);
        if (child != 0u) {
            call_virtual(game, child, 0x30u, {child, carrier});
            call_virtual(game, child, 0x34u, {child, word(game, direction_slot)});
            call_virtual(game, child, 0x44u, {child}, {level_i});
            call_virtual(game, child, 0x48u, {child}, {level_h});
            call_virtual(game, child, 0x50u, {child});
        }
        const float level_j = psp_mul(float_at(game, frame.at(0x74u)), float_at(game, row + 0x10u));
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
            gate = psp_mul(gate, float_at(game, row + 0xCu));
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
            const u32 head = self + 0x7E4u;
            const u32 tail = self + 0x7F0u;
            put_float(game, head, float_at(game, frame.at(0x30u)));
            put_float(game, head + 8u, float_at(game, frame.at(0x38u)));
            put_float(game, head + 4u, float_at(game, frame.at(0x34u)));
            put_float(game, tail, float_at(game, frame.at(0x3Cu)));
            put_float(game, tail + 4u, float_at(game, frame.at(0x40u)));
            put_float(game, tail + 8u, float_at(game, frame.at(0x44u)));
            const float reach = psp_mul(psp_mul(__builtin_sqrtf(total), float_at(game, self + 0x118u)), float_at(game, row + 4u));
            func_08911F48(game, word(game, helper_slot), self + 0x104u, 0x08CA1A04u);
            const float sized = func_08B1ECFC(game, 0.5f) + 0.6f;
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
            const u32 message = word(game, mode_slot) != 0u ? 0x08CA1A18u : 0x08CA1A10u;
            func_08911F48(game, word(game, helper_slot), self + 0x10Cu, message);
            const u32 previous = u8_at(game, 0x08CF1BA0u);
            const float amount = psp_mul(float_at(game, frame.at(0x98u)), float_at(game, row + 0x14u));
            const float fade = previous == 0u ? 1.05f : 0.95f;
            put8(game, 0x08CF1BA0u, previous ^ 1u);
            if (0.0f < amount) {
                const u32 target = word(game, self + 0x10Cu);
                if (target != 0u) start_child(game, target, amount, fade);
            }
        }
        child = word(game, self + 0x10Cu);
        if (child != 0u) call_virtual(game, child, 0x30u, {child, frame.at(0xCu)});
    } else {
        if (s8_at(game, self + 0x2Eu) == s8_at(game, self + 0x2Du)) {
            put8(game, self + 0x2Eu, u8_at(game, self + 0x2Du));
            return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, self));
        }
        quench(game, word(game, self + 0xE4u));
        quench(game, word(game, self + 0xECu));
        quench(game, word(game, self + 0xF4u));
        quench(game, word(game, self + 0xFCu));
        quench(game, word(game, self + 0x104u));
        quench(game, word(game, self + 0x10Cu));
    }

    if (s8_at(game, self + 0x2Du) < 2) {
        // Second body: four groups of three entries, each entry drawing what its mask byte names.
        const u32 mode_128 = word(game, mode_slot) << 7;
        const u32 row = 0x08CE9FA8u + mode_128 - (word(game, mode_slot) << 5);
        const u32 mode_24 = (word(game, mode_slot) << 5) - (word(game, mode_slot) << 3);
        const u32 snapshot = word(game, 0x08CDD91Cu);
        for (u32 group = 0; group != 4u; ++group) {
            const u32 block = self + 0x800u + (group << 6);
            put(game, frame.at(0xFCu), 0x08CF1BA8u + 0xCu * group);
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
                const float across = psp_mul(low, float_at(game, row + 0x3Cu));
                const u32 message = word(game, mode_slot) != 0u ? 0x08CA1A2Cu : 0x08CA1A20u;
                const float down = psp_mul(high, float_at(game, row + 0x40u));
                func_08911F48(game, word(game, helper_slot), block + 0x30u, message);
                const float amount = across < down ? down : across;
                if (0.0f < amount) {
                    const u32 target = word(game, block + 0x30u);
                    if (target != 0u) start_child(game, target, amount, 1.0f);
                }
            }
            const u32 slot_child = word(game, block + 0x30u);
            if (slot_child != 0u) call_virtual(game, slot_child, 0x30u, {slot_child, frame.at(0x30u)});
            put_float(game, block + 0x38u, limit);

            call_virtual(game, object_b, 0x40u, {object_b, frame.at(0x18u), frame.at(0x48u)});
            const u32 entry_base = 0x08CEA190u + call_virtual(game, object_c, 0xCu, {object_c}).v0 * 0x798u;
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
            put(game, frame.at(0x5Cu), word(game, 0x08CDD904u + 0x14u));
            put(game, frame.at(0x50u), block + 0x10u);
            put(game, frame.at(0x58u), block + 0x20u);
            put(game, frame.at(0x48u), block);
            put_float(game, frame.at(0x4Cu), alpha);
            put_float(game, frame.at(0x54u), alpha);

            for (u32 slot_index = 0; slot_index != 3u; ++slot_index) {
                const u32 entry = entry_base + 0x288u * slot_index;
                put(game, frame.at(0xF4u), slot_index);
                u32 mask = u8_at(game, entry + 0x281u);
                float total = 0.0f;
                float product = 1.0f;
                float combined = 0.0f;
                while (mask != 0u) {
                    const u32 bit = (__builtin_clz(mask) - 0x18u) & 0xFFu;
                    const u32 item = entry + 0x20u + 76u * bit;
                    const float weight = float_at(game, frame.at(0x60u) + 4u * u8_at(game, item + 0x48u));
                    const u32 rest = ((1u << (7u - bit)) ^ mask) & 0xFFu;
                    const float influence = func_089109A0(game, item, weight);
                    switch (u8_at(game, item + 0x49u)) {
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

                const u32 key = entry + 0x10u;
                const u32 refer = word(game, frame.at(0x48u + 8u * slot_index));
                u32 child = word(game, refer + 8u);
                if (word(game, refer) != word(game, key) || word(game, refer + 4u) != word(game, key + 4u)) {
                    put(game, refer, word(game, key));
                    put(game, refer + 4u, word(game, key + 4u));
                    if (s8_at(game, entry + word(game, frame.at(0xF4u))) == 0) {
                        child = word(game, refer + 8u);
                    } else if ((u8_at(game, entry + 0xFu) & 1u) != 0u) {
                        const u32 made = func_08ABB924(game, entry);
                        if (made != 0u) {
                            func_08911D88(game, word(game, helper_slot), refer + 8u);
                            child = word(game, refer + 8u);
                            if (child != 0u) call_virtual(game, child, 0xCu, {child, 0u, 0u, word(game, made + 4u)});
                        } else {
                            child = word(game, refer + 8u);
                        }
                    } else {
                        func_08911F48(game, word(game, helper_slot), refer + 8u, entry);
                        child = word(game, refer + 8u);
                    }
                }
                if (child == 0u) continue;
                const float span = __builtin_sqrtf(total);
                const u32 index = mode_24 + u8_at(game, entry + 0x280u);
                const float wide = float_at(game, 0x08CE9FA8u + 4u * index);  // `index` already holds 24 * mode
                const float scaled = psp_mul(psp_mul(float_at(game, entry + 0x1Cu), product),
                                             float_at(game, frame.at(0x4Cu + 8u * slot_index)));
                const float sized = psp_mul(psp_mul(wide, span), float_at(game, entry + 0x18u));
                call_virtual(game, child, 0x48u, {child}, {sized});
                call_virtual(game, child, 0x44u, {child}, {scaled});
                const u32 again = word(game, refer + 8u);
                call_virtual(game, again, 0x4Cu, {again, 0u}, {combined});
                const u32 last = word(game, refer + 8u);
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
            const u32 block = self + 0x800u + (group << 6);
            const u32 first_child = word(game, block + 0x30u);
            put_float(game, block + 0x38u, 0.0f);
            quench(game, first_child);
            quench(game, word(game, block + 8u));
            quench(game, word(game, block + 0x18u));
            quench(game, word(game, block + 0x28u));
        }
    }

    put8(game, self + 0x2Eu, u8_at(game, self + 0x2Du));
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, self));
}

} // namespace gt::game
