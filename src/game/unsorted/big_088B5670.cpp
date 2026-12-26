// 0x088B5670 (a0 = out, a1 = object, f12 = the distance travelled), rewritten from the asm. Advances along the
// object's rail: it clears out's flags bit 0, gives up (v0 = 0) when the object's virtual +0x18 does not accept
// mode 6, fills the buffer at sp + 8 with 0x088C50B8 and picks an entry index with 0x088C50D4 (from the half at
// out + 0x70, f12 = the distance, f13 = the object's period from virtual +0x14); 0x088C50C4 resolves the entry
// before it (index - 1, wrapped to count - 1) and the chosen one. The ratio of the wrapped distances picks the
// position: a straight segment (the before entry's byte +0 clear) or an arc of its radius +0x18 and angle +0x24
// (the arc's angle difference is made positive or negative by adding or subtracting 2 pi to ONE of the two angles
// before the subtraction, as the asm does, and the heading advances by the wrapped distance / the radius). The
// heading is wrapped into [-2 pi, 2 pi] and stored at +0x10. Then virtual +0x1C gives a holder (0 -> v0 = 0), an
// unchanged index returns the old half, and otherwise the entries are scanned and the two segment checks (modes
// 9/2 into +0x20 and 8/1 into +0x24) run. v0 is the last callee's otherwise.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_088B5670 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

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

} // namespace
} // namespace big_088B5670
} // namespace gt::game

