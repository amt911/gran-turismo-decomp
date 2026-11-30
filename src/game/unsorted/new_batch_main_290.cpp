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
