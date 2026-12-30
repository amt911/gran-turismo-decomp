// Functions that share the helpers of this file.
#include "gt/types/088B.hpp"
#include "gt/types/088C.hpp"
#include "gt/functions/088B.hpp"
#include "gt/functions/088C.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

namespace {

void run_segment_check(Game &game, u32 frame, u32 object, u32 holder, u32 out, u32 quantized_slot, u32 accumulated_slot, u32 mode, float travel, u32 sin_out, u32 cos_out, bool positive) {
    func_088C50B8(game, frame + 0x10u, object, mode);
    const s32 stored = s16_at(game, out + quantized_slot);
    const float period = call_pointer(game, word(game, word(game, object) + 0x14u), {object}).f0;
    const u32 answer =
        find_key_index_near(game, frame + 0x10u, static_cast<u32>(stored), travel, period);
    put(game, frame + 0x20u, mode);
    put(game, frame + 0x24u, static_cast<u32>(static_cast<s32>(static_cast<s16>(answer))));
    put16(game, out + quantized_slot, answer);
    if (call_pointer(game, word(game, word(game, holder) + 8u), {holder, object, frame + 0x18u}).v0 == 0u) return;
    const float neg_y = -float_at(game, frame + 0x44u);
    const float origin_y = float_at(game, frame + 0x40u);
    const float hit_z = float_at(game, out + 0xCu);
    const float hit_x = float_at(game, out + 4u);
    const float heading = float_at(game, out + 0x10u);
    const float dy = neg_y - hit_z;
    const float dx = origin_y - hit_x;
    // The word at frame +0x48 sits in 0x08B498AC's delay slot.
    put_float(game, frame + 0x48u, neg_y);
    compute_sine_cosine(game, sin_out, cos_out, heading);
    const float sin_value = float_at(game, sin_out);
    const float cos_value = float_at(game, cos_out);
    const float cos_part = hot::psp_mul(cos_value, dx);
    const float difference = hot::psp_mul(dy, sin_value) - cos_part;
    if (positive ? (0.0f < difference) : (difference < 0.0f)) {
        const float accumulated = float_at(game, out + accumulated_slot);
        put_float(game, out + accumulated_slot, accumulated + sqrt_or_zero(game, hot::psp_mul(dx, dx) + hot::psp_mul(dy, dy)));
    }
}

} // namespace

// 0x088B5670 (out = a0, object = a1, f12 = distance travelled): advances along the object's rail. It clears out's flags bit 0
// (an `ins` of zero), gives up when the virtual at vtable +0x18 does not accept mode 6, fills the buffer at sp+8 with
// 0x088C50B8 and picks an entry index with 0x088C50D4 (from the half at out+0x70 and the object's period at vtable +0x14,
// `travel` as its first float argument); 0x088C50C4 resolves the entry before it (chosen - 1, wrapped to count - 1) and the
// chosen one. The word at the before entry +0 picks the position: 0 walks from its x/z along the chosen entry's x/z (atan2 of
// the segment), otherwise the arc of the before entry's angle +0x24 and radius +0x18, whose angle delta is wrapped by pi and
// whose point is placed from the cosine and sine of the rotated angle, scaled by the radius. The heading is then wrapped
// into (-pi, pi] and stored at +0x10. Then it asks the object's virtual +0x1C for a holder, walks the entries from the chosen
// index (wrapping at the count) while their byte +0 is 0 storing their x at +0x14 and -z at +0x1C, and runs the two segment
// checks (modes 9/2 into +0x20 and 8/1 into +0x24). v0 = 0 when the object or the holder answers 0, the old half when the
// chosen index did not change, and the last callee's otherwise.
GT_FUNCTION(0x088B5670u, advance_along_rail, Void, (Game &game, Ptr<Object_088B5534> out, Ptr<Object_088B5670_1> object, float travel)) {
    Frame frame_owner(game, 0xE0u);
    const u32 frame = frame_owner.at(0u);
    const Ptr<Object_088C50B8> buffer = frame + 8u;
    out->flags &= ~1u;
    if (call_pointer(game, object->f0->f18, {object, 6u}).v0 == 0u) return;
    func_088C50B8(game, buffer, object, 6u);
    const s32 stored_mode = out->mode;
    const float period = call_pointer(game, object->f0->f14, {object}).f0;
    const u32 chosen = find_key_index_near(game, buffer, static_cast<u32>(stored_mode), travel, period);
    const u32 count = buffer->count;
    const s32 old_index = out->mode;  // read again after the pick: what the chosen index is compared with at the end
    // 0x088B5740: a1 = chosen - 1, or count - 1 when that is negative (movn).
    const s32 before_index = static_cast<s32>(chosen - 1u);
    const u32 previous_slot = before_index < 0 ? count - 1u : static_cast<u32>(before_index);
    out->mode = chosen;
    const Ptr<Object_088C64AC> before_entry = func_088C50C4(game, pointer_cast<Object_088C50C4>(buffer), previous_slot);
    const Ptr<Object_088B5670_chosen_entry> chosen_entry = func_088C50C4(game, pointer_cast<Object_088C50C4>(buffer), chosen);
    // Both positions are read in the jalr's delay slots, before the call.
    const float before_x = before_entry->distance;
    const float chosen_x = chosen_entry->f14;
    const float period_2 = call_pointer(game, object->f0->f14, {object}).f0;
    const float gap = chosen_x - before_x;
    float abs_gap = std::bit_cast<float>(std::bit_cast<u32>(gap) & 0x7FFFFFFFu);
    if (hot::psp_mul(period_2, 0.5f) < abs_gap) abs_gap = period_2 - abs_gap;
    const float before_x_again = before_entry->distance;
    const float period_3 = call_pointer(game, object->f0->f14, {object}).f0;
    const float travelled = travel - before_x_again;
    float abs_travelled = std::bit_cast<float>(std::bit_cast<u32>(travelled) & 0x7FFFFFFFu);
    if (hot::psp_mul(period_3, 0.5f) < abs_travelled) abs_travelled = period_3 - abs_travelled;
    float ratio = 0.0f;
    if (abs_travelled <= abs_gap && 0.0f < abs_gap) ratio = abs_travelled / abs_gap;
    float heading;
    // The asm's fp = out + 4; its +8 is out + 0xC.
    const Ptr<Object_088B5670_fp> fp = address_of(out->fp);
    if (before_entry->f0 == 0u) {
        const float previous_x = before_entry->x;
        const float previous_z = before_entry->y;
        const float delta_x = chosen_entry->f4 - previous_x;
        const float delta_z = chosen_entry->f8 - previous_z;
        fp->f0 = previous_x + hot::psp_mul(ratio, delta_x);
        fp->f8 = -(hot::psp_mul(ratio, delta_z) + previous_z);
        heading = compute_arctangent2(game, -delta_x, delta_z);
        out->flags |= 1u;
    } else {
        float left = travel - before_entry->distance;
        if (left < 0.0f) left += call_pointer(game, object->f0->f14, {object}).f0;
        heading = before_entry->heading;
        const float radius = before_entry->radius;
        // 0x08B498AC writes the sine to frame and the cosine to frame + 4.
        compute_sine_cosine(game, frame, frame + 4u, heading);
        const float previous_x = before_entry->x;
        const float previous_z = before_entry->y;
        const float along_x = hot::psp_mul(radius, float_at(game, frame + 4u));
        const float along_z = hot::psp_mul(radius, float_at(game, frame));
        const float centre_z = previous_z - along_z;
        const float centre_x = previous_x - along_x;
        const float first_angle = compute_arctangent2(game, centre_x - previous_x, previous_z - centre_z);
        const float second_angle =
            compute_arctangent2(game, centre_x - chosen_entry->f4, chosen_entry->f8 - centre_z);
        // The asm adds 2 pi to one of the two angles BEFORE the subtraction (and keeps the changed first angle).
        float first = first_angle;
        float second = second_angle;
        if (0.0f < radius) {
            if (second < first) second = second + float_of(0x40C90FDBu);
        } else if (first < second) {
            first = first + float_of(0x40C90FDBu);
        }
        const float turn = second - first;
        const float radius_abs = std::bit_cast<float>(std::bit_cast<u32>(radius) & 0x7FFFFFFFu);
        const float angle = first + hot::psp_mul(ratio, turn);
        const float cos_angle = compute_cosine(game, angle);
        fp->f0 = centre_x - hot::psp_mul(cos_angle, radius_abs);
        const float sin_angle = compute_sine(game, angle);
        fp->f8 = -(centre_z + hot::psp_mul(sin_angle, radius_abs));
        if (!(radius == 0.0f)) heading = heading + left / radius;
    }
    const float pi = float_of(0x40C90FDBu);
    if (pi < heading) {
        heading = heading - pi;
    } else if (heading < -pi) {
        heading = heading + pi;
    }
    out->heading = heading;
    const Ptr<Object_088B5670_holder> holder = call_pointer(game, object->f0->f1C, {object}).v0;
    if (holder == 0u) return;
    if (chosen == static_cast<u32>(old_index)) {
        return;
    }
    u32 index = chosen;
    if (static_cast<s32>(count) > 0) {
        u32 visited = 0u;
        do {
            if ((index ^ count) == 0u) index = 0u;
            const Ptr<Object_088B5670_entry> entry = func_088C50C4(game, pointer_cast<Object_088C50C4>(buffer), index);
            visited += 1u;
            out->f14 = entry->f4;
            out->f1C = -entry->f8;
            const u32 flag = entry->f0;
            index += 1u;
            if (flag != 0u) break;
        } while (count != visited);
    }
    put(game, frame + 0x18u, 1u);
    put(game, frame + 0x1Cu, 0u);
    put_float(game, frame + 0x28u, travel);
    put(game, frame + 0x2Cu, 0u);
    u32 first_mode = 0u;
    bool run_first = true;
    if (call_pointer(game, object->f0->f18, {object, 9u}).v0 != 0u) {
        out->f20 = 0.0f;
        first_mode = 9u;
    } else {
        run_first = call_pointer(game, object->f0->f18, {object, 2u}).v0 != 0u;
        first_mode = 2u;
        if (run_first) out->f20 = 1.0f;
    }
    if (run_first) {
        run_segment_check(game, frame, object, holder, out, 0x72u, 0x20u, first_mode, travel, frame + 4u, frame, true);
    }
    u32 last_mode = 0u;
    bool run_last = true;
    if (call_pointer(game, object->f0->f18, {object, 8u}).v0 != 0u) {
        out->f24 = 0.0f;
        last_mode = 8u;
    } else {
        run_last = call_pointer(game, object->f0->f18, {object, 1u}).v0 != 0u;
        last_mode = 1u;
        if (!run_last) return;
        out->f24 = 1.0f;
    }
    run_segment_check(game, frame, object, holder, out, 0x74u, 0x24u, last_mode, travel, frame, frame + 4u, false);
}

} // namespace gt::game
