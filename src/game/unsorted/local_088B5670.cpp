// Functions that share the helpers of this file.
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
        func_088C50D4(game, frame + 0x10u, static_cast<u32>(stored), travel, period);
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
    func_08B498AC(game, sin_out, cos_out, heading);
    const float sin_value = float_at(game, sin_out);
    const float cos_value = float_at(game, cos_out);
    const float cos_part = hot::psp_mul(cos_value, dx);
    const float difference = hot::psp_mul(dy, sin_value) - cos_part;
    if (positive ? (0.0f < difference) : (difference < 0.0f)) {
        const float length = func_08B49D7C(game, hot::psp_mul(dx, dx) + hot::psp_mul(dy, dy));
        put_float(game, out + accumulated_slot, float_at(game, out + accumulated_slot) + length);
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
GT_FUNCTION(0x088B5670u, func_088B5670, Void, (Game &game, u32 out, u32 object, float travel)) {
    Frame frame_owner(game, 0xE0u);
    const u32 frame = frame_owner.at(0u);
    const u32 buffer = frame + 8u;
    put(game, out, word(game, out) & ~1u);
    if (call_pointer(game, word(game, word(game, object) + 0x18u), {object, 6u}).v0 == 0u) return;
    func_088C50B8(game, buffer, object, 6u);
    const s32 stored_mode = s16_at(game, out + 0x70u);
    const float period = call_pointer(game, word(game, word(game, object) + 0x14u), {object}).f0;
    const u32 chosen = func_088C50D4(game, buffer, static_cast<u32>(stored_mode), travel, period);
    const u32 count = word(game, buffer);
    // 0x088B5740: a1 = chosen - 1, or count - 1 when that is negative (movn).
    const s32 before_index = static_cast<s32>(chosen - 1u);
    const u32 previous_slot = before_index < 0 ? count - 1u : static_cast<u32>(before_index);
    put16(game, out + 0x70u, chosen);
    const u32 before_entry = func_088C50C4(game, buffer, previous_slot);
    const u32 chosen_entry = func_088C50C4(game, buffer, chosen);
    // Both positions are read in the jalr's delay slots, before the call.
    const float before_x = float_at(game, before_entry + 0x14u);
    const float chosen_x = float_at(game, chosen_entry + 0x14u);
    const float period_2 = call_pointer(game, word(game, word(game, object) + 0x14u), {object}).f0;
    const float gap = chosen_x - before_x;
    float abs_gap = std::bit_cast<float>(std::bit_cast<u32>(gap) & 0x7FFFFFFFu);
    if (hot::psp_mul(period_2, 0.5f) < abs_gap) abs_gap = period_2 - abs_gap;
    const float before_x_again = float_at(game, before_entry + 0x14u);
    const float period_3 = call_pointer(game, word(game, word(game, object) + 0x14u), {object}).f0;
    const float travelled = travel - before_x_again;
    float abs_travelled = std::bit_cast<float>(std::bit_cast<u32>(travelled) & 0x7FFFFFFFu);
    if (hot::psp_mul(period_3, 0.5f) < abs_travelled) abs_travelled = period_3 - abs_travelled;
    float ratio = 0.0f;
    if (abs_travelled <= abs_gap && 0.0f < abs_gap) ratio = abs_travelled / abs_gap;
    float heading;
    // The asm's fp = out + 4; its +8 is out + 0xC.
    const u32 fp = out + 4u;
    if (u8_at(game, before_entry) == 0u) {
        const float previous_x = float_at(game, before_entry + 4u);
        const float previous_z = float_at(game, before_entry + 8u);
        const float delta_x = float_at(game, chosen_entry + 4u) - previous_x;
        const float delta_z = float_at(game, chosen_entry + 8u) - previous_z;
        put_float(game, fp, previous_x + hot::psp_mul(ratio, delta_x));
        put_float(game, fp + 8u, -(hot::psp_mul(ratio, delta_z) + previous_z));
        heading = func_08B4A430(game, -delta_x, delta_z);
        put(game, out, word(game, out) | 1u);
    } else {
        float left = travel - float_at(game, before_entry + 0x14u);
        if (left < 0.0f) left += call_pointer(game, word(game, word(game, object) + 0x14u), {object}).f0;
        heading = float_at(game, before_entry + 0x24u);
        const float radius = float_at(game, before_entry + 0x18u);
        // 0x08B498AC writes the sine to frame and the cosine to frame + 4.
        func_08B498AC(game, frame, frame + 4u, heading);
        const float previous_x = float_at(game, before_entry + 4u);
        const float previous_z = float_at(game, before_entry + 8u);
        const float along_x = hot::psp_mul(radius, float_at(game, frame + 4u));
        const float along_z = hot::psp_mul(radius, float_at(game, frame));
        const float centre_z = previous_z - along_z;
        const float centre_x = previous_x - along_x;
        const float first_angle = func_08B4A430(game, centre_x - previous_x, previous_z - centre_z);
        const float second_angle =
            func_08B4A430(game, centre_x - float_at(game, chosen_entry + 4u), float_at(game, chosen_entry + 8u) - centre_z);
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
        const float cos_angle = func_08B49CC8(game, angle);
        put_float(game, fp, centre_x - hot::psp_mul(cos_angle, radius_abs));
        const float sin_angle = func_08B499B8(game, angle);
        put_float(game, fp + 8u, -(centre_z + hot::psp_mul(sin_angle, radius_abs)));
        if (!(radius == 0.0f)) heading = heading + left / radius;
    }
    const float pi = float_of(0x40C90FDBu);
    if (pi < heading) {
        heading = heading - pi;
    } else if (heading < -pi) {
        heading = heading + pi;
    }
    put_float(game, out + 0x10u, heading);
    const u32 holder = call_pointer(game, word(game, word(game, object) + 0x1Cu), {object}).v0;
    if (holder == 0u) return;
    if (chosen == static_cast<u32>(stored_mode)) {
        return;
    }
    u32 index = chosen;
    if (static_cast<s32>(count) > 0) {
        u32 visited = 0u;
        do {
            if ((index ^ count) == 0u) index = 0u;
            const u32 entry = func_088C50C4(game, buffer, index);
            visited += 1u;
            put_float(game, out + 0x14u, float_at(game, entry + 4u));
            put_float(game, out + 0x1Cu, -float_at(game, entry + 8u));
            const u32 flag = u8_at(game, entry);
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
    if (call_pointer(game, word(game, word(game, object) + 0x18u), {object, 9u}).v0 != 0u) {
        put_float(game, out + 0x20u, 0.0f);
        first_mode = 9u;
    } else {
        run_first = call_pointer(game, word(game, word(game, object) + 0x18u), {object, 2u}).v0 != 0u;
        first_mode = 2u;
        if (run_first) put_float(game, out + 0x20u, 1.0f);
    }
    if (run_first) {
        run_segment_check(game, frame, object, holder, out, 0x72u, 0x20u, first_mode, travel, frame + 4u, frame,
                          true);
    }
    u32 last_mode = 0u;
    bool run_last = true;
    if (call_pointer(game, word(game, word(game, object) + 0x18u), {object, 8u}).v0 != 0u) {
        put_float(game, out + 0x24u, 0.0f);
        last_mode = 8u;
    } else {
        run_last = call_pointer(game, word(game, word(game, object) + 0x18u), {object, 1u}).v0 != 0u;
        last_mode = 1u;
        if (!run_last) return;
        put_float(game, out + 0x24u, 1.0f);
    }
    run_segment_check(game, frame, object, holder, out, 0x74u, 0x24u, last_mode, travel, frame, frame + 4u, false);
}

} // namespace gt::game
