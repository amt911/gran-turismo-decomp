// New batch main-290 (draft, unverified): big functions the gate could not run with useful inputs, written as structured C
// from tools.disasm. 0x08C5EB14 is left out: its control flow is one loop body entered from a dozen places (each a
// different "next entry / virtual +0x24" flavour sharing 0xEC7C / 0xED58 / 0xEE00 / 0xEF54 / 0xEFCC), so no structured
// body reproduces it without guessing which block belongs to which state; it is skipped rather than drafted.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_290 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call whose v0 / v1 / f0 stay in the context like the original's (a callee that sets no v0 hands on the
// previous one, which the asm's `jal` also leaves behind).
GuestResult call_full(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                      std::initializer_list<float> floats = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    return call_full(rt, ctx, target, arguments).v0;
}

constexpr float fbits(u32 bits) { return std::bit_cast<float>(bits); }
float fabs_bits(float value) { return std::bit_cast<float>(std::bit_cast<u32>(value) & 0x7FFFFFFFu); }
s32 signed_half(Runtime &rt, u32 address) { return static_cast<std::int16_t>(rt.memory().load16(address)); }
void put_half(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }

// One of the object's two segment checks (0x088B5AB0 / 0x088B5BD8 differ only in their arguments): the buffer at frame +0x10
// is laid out by 0x088C50B8 for `mode`, 0x088C50D4 stores the answer for `mode` and the old half at out + quantized_slot back
// into that half, the holder's virtual at vtable +8 is asked with the query at frame +0x18 and, when it answers, dy =
// -word(frame +0x44) - out_z and dx = word(frame +0x40) - out_x are crossed with the sine and cosine of out's heading
// (0x08B498AC writes them to sin_out and cos_out): dy*sin - cos*dx is accumulated as sqrt(dx*dx + dy*dy) into
// out + accumulated_slot when it is above 0 (`positive`) or below 0. The last callee's v0 is what the caller then returns.
void run_segment_check(Runtime &rt, AllegrexContext &ctx, u32 frame, u32 object, u32 holder, u32 out, u32 quantized_slot,
                       u32 accumulated_slot, u32 mode, float travel, u32 sin_out, u32 cos_out, bool positive) {
    call(rt, ctx, 0x088C50B8u, {frame + 0x10u, object, mode});
    const s32 stored = signed_half(rt, out + quantized_slot);
    const float period = call_indirect(rt, ctx, word(rt, word(rt, object) + 0x14u), {object}, {}).f0;
    const u32 answer =
        call_full(rt, ctx, 0x088C50D4u, {frame + 0x10u, static_cast<u32>(stored)}, {travel, period}).v0;
    put(rt, frame + 0x20u, mode);
    put(rt, frame + 0x24u, static_cast<u32>(static_cast<s32>(static_cast<std::int16_t>(answer))));
    put_half(rt, out + quantized_slot, answer);
    if (call_indirect(rt, ctx, word(rt, word(rt, holder) + 8u), {holder, object, frame + 0x18u}) == 0u) return;
    const float neg_y = -float_at(rt, frame + 0x44u);
    const float origin_y = float_at(rt, frame + 0x40u);
    const float hit_z = float_at(rt, out + 0xCu);
    const float hit_x = float_at(rt, out + 4u);
    const float heading = float_at(rt, out + 0x10u);
    const float dy = neg_y - hit_z;
    const float dx = origin_y - hit_x;
    // The word at frame +0x48 sits in 0x08B498AC's delay slot.
    put_float(rt, frame + 0x48u, neg_y);
    call_full(rt, ctx, 0x08B498ACu, {sin_out, cos_out}, {heading});
    const float sin_value = float_at(rt, sin_out);
    const float cos_value = float_at(rt, cos_out);
    const float cos_part = psp_mul(cos_value, dx);
    const float difference = psp_mul(dy, sin_value) - cos_part;
    if (positive ? (0.0f < difference) : (difference < 0.0f)) {
        const float length = call_full(rt, ctx, 0x08B49D7Cu, {}, {psp_mul(dx, dx) + psp_mul(dy, dy)}).f0;
        put_float(rt, out + accumulated_slot, float_at(rt, out + accumulated_slot) + length);
    }
}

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
void func_088B5670(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    const u32 object = ctx.gpr[5];
    const float travel = ctx.fpr[12];
    GuestFrame frame_owner(ctx, 0xE0u);
    const u32 frame = ctx.gpr[29];
    const u32 buffer = frame + 8u;
    put(rt, out, word(rt, out) & ~1u);
    if (call_indirect(rt, ctx, word(rt, word(rt, object) + 0x18u), {object, 6u}) == 0u) return;
    call(rt, ctx, 0x088C50B8u, {buffer, object, 6u});
    const s32 stored_mode = signed_half(rt, out + 0x70u);
    const float period = call_indirect(rt, ctx, word(rt, word(rt, object) + 0x14u), {object}, {}).f0;
    const u32 chosen = call_full(rt, ctx, 0x088C50D4u, {buffer, static_cast<u32>(stored_mode)}, {travel, period}).v0;
    const u32 count = word(rt, buffer);
    // 0x088B5740: a1 = chosen - 1, or count - 1 when that is negative (movn).
    const s32 before_index = static_cast<s32>(chosen) - 1;
    const u32 previous_slot = before_index < 0 ? count - 1u : static_cast<u32>(before_index);
    put_half(rt, out + 0x70u, chosen);
    const u32 before_entry = call(rt, ctx, 0x088C50C4u, {buffer, previous_slot});
    const u32 chosen_entry = call(rt, ctx, 0x088C50C4u, {buffer, chosen});
    // Both positions are read in the jalr's delay slots, before the call.
    const float before_x = float_at(rt, before_entry + 0x14u);
    const float chosen_x = float_at(rt, chosen_entry + 0x14u);
    const float period_2 = call_indirect(rt, ctx, word(rt, word(rt, object) + 0x14u), {object}, {}).f0;
    const float gap = chosen_x - before_x;
    float abs_gap = fabs_bits(gap);
    if (psp_mul(period_2, 0.5f) < abs_gap) abs_gap = period_2 - abs_gap;
    const float before_x_again = float_at(rt, before_entry + 0x14u);
    const float period_3 = call_indirect(rt, ctx, word(rt, word(rt, object) + 0x14u), {object}, {}).f0;
    const float travelled = travel - before_x_again;
    float abs_travelled = fabs_bits(travelled);
    if (psp_mul(period_3, 0.5f) < abs_travelled) abs_travelled = period_3 - abs_travelled;
    float ratio = 0.0f;
    if (abs_travelled <= abs_gap && 0.0f < abs_gap) ratio = abs_travelled / abs_gap;
    float heading;
    // The asm's fp = out + 4; its +8 is out + 0xC.
    const u32 fp = out + 4u;
    if (rt.memory().load8(before_entry) == 0u) {
        const float previous_x = float_at(rt, before_entry + 4u);
        const float previous_z = float_at(rt, before_entry + 8u);
        const float delta_x = float_at(rt, chosen_entry + 4u) - previous_x;
        const float delta_z = float_at(rt, chosen_entry + 8u) - previous_z;
        put_float(rt, fp, previous_x + psp_mul(ratio, delta_x));
        put_float(rt, fp + 8u, -(psp_mul(ratio, delta_z) + previous_z));
        heading = call_full(rt, ctx, 0x08B4A430u, {}, {-delta_x, delta_z}).f0;
        put(rt, out, word(rt, out) | 1u);
    } else {
        float left = travel - float_at(rt, before_entry + 0x14u);
        if (left < 0.0f) left += call_indirect(rt, ctx, word(rt, word(rt, object) + 0x14u), {object}, {}).f0;
        heading = float_at(rt, before_entry + 0x24u);
        const float radius = float_at(rt, before_entry + 0x18u);
        // 0x08B498AC writes the sine to frame and the cosine to frame + 4.
        call_full(rt, ctx, 0x08B498ACu, {frame, frame + 4u}, {heading});
        const float previous_x = float_at(rt, before_entry + 4u);
        const float previous_z = float_at(rt, before_entry + 8u);
        const float along_x = psp_mul(radius, float_at(rt, frame + 4u));
        const float along_z = psp_mul(radius, float_at(rt, frame));
        const float centre_z = previous_z - along_z;
        const float centre_x = previous_x - along_x;
        const float first_angle = call_full(rt, ctx, 0x08B4A430u, {}, {centre_x - previous_x, previous_z - centre_z}).f0;
        const float second_angle =
            call_full(rt, ctx, 0x08B4A430u, {},
                      {centre_x - float_at(rt, chosen_entry + 4u), float_at(rt, chosen_entry + 8u) - centre_z})
                .f0;
        float turn = second_angle - first_angle;
        if (0.0f < radius) {
            if (second_angle < first_angle) turn = turn + fbits(0x40C90FDBu);
        } else if (first_angle < second_angle) {
            turn = turn - fbits(0x40C90FDBu);
        }
        const float radius_abs = fabs_bits(radius);
        const float angle = first_angle + psp_mul(ratio, turn);
        const float cos_angle = call_full(rt, ctx, 0x08B49CC8u, {}, {angle}).f0;
        put_float(rt, fp, centre_x - psp_mul(cos_angle, radius_abs));
        const float sin_angle = call_full(rt, ctx, 0x08B499B8u, {}, {angle}).f0;
        put_float(rt, fp + 8u, -(centre_z + psp_mul(sin_angle, radius_abs)));
        if (radius != 0.0f) heading = heading + travelled / radius;
    }
    const float pi = fbits(0x40C90FDBu);
    if (pi < heading) {
        heading = heading - pi;
    } else if (heading < -pi) {
        heading = heading + pi;
    }
    put_float(rt, out + 0x10u, heading);
    const u32 holder = call_indirect(rt, ctx, word(rt, word(rt, object) + 0x1Cu), {object});
    if (holder == 0u) return;
    if (chosen == static_cast<u32>(stored_mode)) {
        ctx.gpr[2] = static_cast<u32>(stored_mode);
        return;
    }
    u32 index = chosen;
    if (static_cast<s32>(count) > 0) {
        u32 visited = 0u;
        do {
            if ((index ^ count) == 0u) index = 0u;
            const u32 entry = call(rt, ctx, 0x088C50C4u, {buffer, index});
            visited += 1u;
            put_float(rt, out + 0x14u, float_at(rt, entry + 4u));
            put_float(rt, out + 0x1Cu, -float_at(rt, entry + 8u));
            const u32 flag = rt.memory().load8(entry);
            index += 1u;
            if (flag != 0u) break;
        } while (count != visited);
    }
    put(rt, frame + 0x18u, 1u);
    put(rt, frame + 0x1Cu, 0u);
    put_float(rt, frame + 0x28u, travel);
    put(rt, frame + 0x2Cu, 0u);
    u32 first_mode = 0u;
    bool run_first = true;
    if (call_indirect(rt, ctx, word(rt, word(rt, object) + 0x18u), {object, 9u}) != 0u) {
        put_float(rt, out + 0x20u, 0.0f);
        first_mode = 9u;
    } else {
        run_first = call_indirect(rt, ctx, word(rt, word(rt, object) + 0x18u), {object, 2u}) != 0u;
        first_mode = 2u;
        if (run_first) put_float(rt, out + 0x20u, 1.0f);
    }
    if (run_first) {
        run_segment_check(rt, ctx, frame, object, holder, out, 0x72u, 0x20u, first_mode, travel, frame + 4u, frame,
                          true);
    }
    u32 last_mode = 0u;
    bool run_last = true;
    if (call_indirect(rt, ctx, word(rt, word(rt, object) + 0x18u), {object, 8u}) != 0u) {
        put_float(rt, out + 0x24u, 0.0f);
        last_mode = 8u;
    } else {
        run_last = call_indirect(rt, ctx, word(rt, word(rt, object) + 0x18u), {object, 1u}) != 0u;
        last_mode = 1u;
        if (!run_last) return;
        put_float(rt, out + 0x24u, 1.0f);
    }
    run_segment_check(rt, ctx, frame, object, holder, out, 0x74u, 0x24u, last_mode, travel, frame, frame + 4u, false);
}

// 0x0890835C (hit = a0, mesh = a1, segment = a2, indices = a3, count = t0, f12 = near limit, f13 = far limit): the closest
// crossing of the segment segment[0..2] + t * segment[0xC..0x14] through one of `count` triangles: mesh +0x80 holds the
// 16-byte vertices, mesh +0x88 the 20-byte records {vertex index, vertex index, vertex index, byte +0xC (masked with 0x1F),
// byte +0xD, byte +0xE, byte +0xF}; indices[k] names a record. Per record the two edges from vertex 0 and the determinant are
// built as in a Moller-Trumbore test, both facings (the determinant positive with u, v and u+v in [0, det], or negative with
// the mirrored bounds), t = dot(edge, segment x edge) / det within [f12 - 1e-6, f13 + 1e-6] and below the best so far. The
// crossing is clamped per axis to the bounding box of the three vertices, the bytes +0xE of the vertices are interpolated
// with u and v and clamped into +0x14 (scale 1/255) and the bytes +0xF masked with 0x7F into +0x18 (scale 1/127), the Newell
// normal is normalised into +0x1C..+0x24, its plane distance negated into +0x28, t into +0x2C and the record index into
// +0x30. v0 = v1: 1 when a crossing was found, 0 otherwise.
} // namespace
} // namespace new_batch_main_290
} // namespace gt::game

#define NEW290(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_290::name, gt::ReturnKind::kind)
NEW290(0x088B5670u, func_088B5670, Word);
