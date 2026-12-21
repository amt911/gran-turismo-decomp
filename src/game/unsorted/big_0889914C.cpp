// Big function 0x0889914C (a0 = the owner, a1 unused, a2 = a position (3 floats), a3 = out vec2, t0 = out float): asks the
// owner's track provider for the track point nearest a position and answers the signed distance along the track.
//   * the owner's +0xC object (A) may hold a +0x38 object whose virtual +8 answers a float from a request (words -1, -1, then
//     position x, z + 0.5, -y); without it that float is 0;
//   * A's virtual +0x2C answers the provider (S; none: 0), whose virtual +0x1C answers the query object and whose virtual +0x18
//     (with 5) must answer non-zero;
//   * the query object's virtual +8 (the real 0x088C7474 in the game) fills a 0x58-byte request (type 0x55, kind 5, the float,
//     the position at +0x28): +0x34 / +0x38 become the direction (copied to the out vec2), +0x4C a track point;
//   * a point whose first byte is 0 answers 1 with distance 0; otherwise the offset from the position to the answer at +0x28 / +0x2C
//     is projected on the direction: its length is taken against the point's float (+0x18) on the side the cross product says,
//     and the signed remainder goes to the out float (answer 1), or answer 0 when the point's float is within the length.
// v0 is 1 when a distance was written, else 0.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>

namespace gt::game {
namespace big_0889914C {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

constexpr u32 kSqrt = 0x08B49D7Cu;  // f12 -> f0: sqrt, 0 for a negative

float float_at(Runtime &rt, u32 address) { return std::bit_cast<float>(word(rt, address)); }
void store_float(Runtime &rt, u32 address, float value) { rt.memory().store32(address, std::bit_cast<u32>(value)); }

GuestResult virtual_call(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, u32 a1) {
    return call_guest(rt, ctx, word(rt, word(rt, object) + slot), {object, a1}, {});
}

void func_0889914C(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x90u);
    const u32 self = ctx.gpr[4];
    const u32 position = ctx.gpr[6];
    const u32 out_vec = ctx.gpr[7];
    const u32 out_distance = ctx.gpr[8];
    const u32 request = frame.at(0u);
    u32 holder = word(rt, self + 0xCu);
    u32 spare = ctx.gpr[5];  // $a1 as the next virtual call sees it
    const u32 shape = word(rt, holder + 0x38u);
    float along = 0.0f;
    if (shape != 0u) {
        const float x = float_at(rt, position);
        const float z = float_at(rt, position + 8u) + 0.5f;
        const float y = -float_at(rt, position + 4u);
        rt.memory().store32(frame.at(0u), 0xFFFFFFFFu);
        rt.memory().store32(frame.at(4u), 0xFFFFFFFFu);
        store_float(rt, frame.at(0xCu), z);
        store_float(rt, frame.at(8u), x);
        store_float(rt, frame.at(0x10u), y);
        const u32 table = word(rt, shape);
        along = call_guest(rt, ctx, word(rt, table + 8u), {shape, frame.at(0u)}, {}).f0;
        holder = word(rt, self + 0xCu);
        spare = frame.at(0u);
    }
    const GuestResult provider_call = virtual_call(rt, ctx, holder, 0x2Cu, spare);
    const u32 provider = provider_call.v0;
    if (provider == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    const u32 query = virtual_call(rt, ctx, provider, 0x1Cu, provider_call.a1).v0;
    if (virtual_call(rt, ctx, provider, 0x18u, 5u).v0 == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    const float x = float_at(rt, position);
    const float y = float_at(rt, position + 4u);
    const float z = float_at(rt, position + 8u);
    rt.memory().store32(frame.at(0u), 0x55u);
    rt.memory().store32(frame.at(8u), 5u);
    store_float(rt, frame.at(0x10u), along);
    store_float(rt, frame.at(0x28u), x);
    store_float(rt, frame.at(0x2Cu), y);
    store_float(rt, frame.at(0x30u), z);
    rt.memory().store32(frame.at(4u), 0u);
    rt.memory().store32(frame.at(0xCu), 0u);
    rt.memory().store32(frame.at(0x14u), 0u);
    call_guest(rt, ctx, word(rt, word(rt, query) + 8u), {query, provider, request}, {});
    if (out_vec == 0u || out_distance == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    const u32 point = word(rt, frame.at(0x4Cu));
    if (point == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    rt.memory().store32(out_vec + 4u, word(rt, frame.at(0x38u)));
    rt.memory().store32(out_vec, word(rt, frame.at(0x34u)));
    float remainder = 0.0f;
    if ((word(rt, point) & 0xFFu) != 0u) {
        const float px = float_at(rt, position);
        const float py = float_at(rt, position + 4u);
        remainder = float_at(rt, point + 0x18u);
        const float dx = float_at(rt, frame.at(0x28u)) - px;
        const float dy = float_at(rt, frame.at(0x2Cu)) - py;
        const float squared = dx * dx;
        const float length = call_guest(rt, ctx, kSqrt, {}, {squared + dy * dy}).f0;
        if (!(0.0f < length)) {
            // falls to the answer with the point's float untouched
        } else {
            const float cross = dx * float_at(rt, out_vec + 4u) - dy * float_at(rt, out_vec);
            if (0.0f < cross) {
                if (0.0f < remainder && remainder < length) {
                    ctx.gpr[2] = 0u;
                    return;
                }
                remainder = remainder - length;
            } else {
                if (remainder < 0.0f && -length < remainder) {
                    ctx.gpr[2] = 0u;
                    return;
                }
                remainder = remainder + length;
            }
        }
    }
    store_float(rt, out_distance, remainder);
    ctx.gpr[2] = 1u;
}

} // namespace
} // namespace big_0889914C
} // namespace gt::game

GT_DECOMP(0x0889914Cu, gt::game::big_0889914C::func_0889914C, gt::ReturnKind::Word);
