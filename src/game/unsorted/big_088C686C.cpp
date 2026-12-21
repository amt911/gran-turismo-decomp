// Big function 0x088C686C (a0 unused, a1 = the track provider, a2 = the request block): a linear-search sibling of 0x088C6EB4 --
// the lookup of a position along a looped track of keyed points (64-byte records, key at +0x14) that answers the index of the point
// the position lies after, or -1.
//   * the provider's virtual +0x14 answers the track length; the position (request +0x10 plus +0x14) is wrapped into [0, length)
//     and then, when it is under half the length, shifted up by one length;
//   * 0x088C50B8 fills an iterator (count at frame +8, base at +0xC) through the provider's virtual +0x50 for the request's +0x8;
//   * a position before the first key, or at or past the last key, answers -1; otherwise the points are scanned in pairs for the
//     one whose key is <= the position and whose successor's key is above it, and the ratio inside that span is taken (0 when the
//     scan runs out, or when there are fewer than two points);
//   * request flag 1 interpolates words +4 / +8 / +0xC of the pair into request +0x28 / +0x2C / +0x30; flag 4 turns the direction
//     of the pair (0x08B4A430, then 0x08B498AC) into request +0x34 / +0x38 / +0x3C; flag 2 copies the pair's words +0x38 / +0x3C
//     into request +0x18 / +0x1C and +0x20 / +0x24 (they were cleared to -1 on entry).
// v0 is the index of the first point of the pair, or -1.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>

namespace gt::game {
namespace big_088C686C {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

constexpr u32 kIteratorInit = 0x088C50B8u;  // (iterator *, provider, request +0x8): count and base through virtual +0x50
constexpr u32 kPointAt = 0x088C50C4u;       // (iterator *, index): base + index * 0x40
constexpr u32 kAtan2 = 0x08B4A430u;         // f12, f13: an angle
constexpr u32 kSinCos = 0x08B498ACu;        // (out, out) with f12 = angle

float float_at(Runtime &rt, u32 address) { return std::bit_cast<float>(word(rt, address)); }

void func_088C686C(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x40u);
    const u32 provider = ctx.gpr[5];
    const u32 request = ctx.gpr[6];
    const u32 iterator = frame.at(8u);
    if ((word(rt, request) & 2u) != 0u) {
        rt.memory().store32(request + 0x20u, 0xFFFFFFFFu);
        rt.memory().store32(request + 0x24u, 0xFFFFFFFFu);
        rt.memory().store32(request + 0x18u, 0xFFFFFFFFu);
        rt.memory().store32(request + 0x1Cu, 0xFFFFFFFFu);
    }
    const u32 table = word(rt, provider);
    const float length = call_guest(rt, ctx, word(rt, table + 0x14u), {provider}, {}).f0;
    float position = float_at(rt, request + 0x10u) + float_at(rt, request + 0x14u);
    if (position < 0.0f) position = position + length;
    else if (length <= position) position = position - length;
    if (position < length * 0.5f) position = position + length;
    call_guest(rt, ctx, kIteratorInit, {iterator, provider, word(rt, request + 8u)}, {});
    const u32 count = word(rt, frame.at(8u));
    const u32 first_point = call_guest(rt, ctx, kPointAt, {iterator, 0u}, {}).v0;
    if (position < float_at(rt, first_point + 0x14u)) {
        ctx.gpr[2] = 0xFFFFFFFFu;
        return;
    }
    const u32 last = count - 1u;
    const u32 last_point = call_guest(rt, ctx, kPointAt, {iterator, last}, {}).v0;
    if (float_at(rt, last_point + 0x14u) <= position) {
        ctx.gpr[2] = 0xFFFFFFFFu;
        return;
    }
    float ratio = 0.0f;
    u32 index = 0u;
    u32 next_index = 0u;
    if (static_cast<std::int32_t>(last) > 0) {
        u32 probe = 0u;
        for (;;) {
            const u32 here = call_guest(rt, ctx, kPointAt, {iterator, probe}, {}).v0;
            next_index = probe + 1u;
            const u32 there = call_guest(rt, ctx, kPointAt, {iterator, next_index}, {}).v0;
            const float here_key = float_at(rt, here + 0x14u);
            if (here_key <= position) {
                const float there_key = float_at(rt, there + 0x14u);
                if (position < there_key) {
                    ratio = (position - here_key) / (there_key - here_key);
                    index = probe;
                    break;
                }
            }
            if (last == next_index) {
                index = probe;
                break;
            }
            probe = next_index;
        }
    }
    const u32 a = call_guest(rt, ctx, kPointAt, {iterator, index}, {}).v0;
    const u32 b = call_guest(rt, ctx, kPointAt, {iterator, next_index}, {}).v0;
    u32 flags = word(rt, request);
    if ((flags & 1u) != 0u) {
        const float a4 = float_at(rt, a + 4u);
        const float a8 = float_at(rt, a + 8u);
        const float d8 = float_at(rt, b + 8u) - a8;
        const float d4 = float_at(rt, b + 4u) - a4;
        const float s8 = ratio * d8;
        const float s4 = ratio * d4;
        rt.memory().store32(request + 0x2Cu, std::bit_cast<u32>(a8 + s8));
        rt.memory().store32(request + 0x28u, std::bit_cast<u32>(a4 + s4));
        const float ac = float_at(rt, a + 0xCu);
        const float dc = float_at(rt, b + 0xCu) - ac;
        rt.memory().store32(request + 0x30u, std::bit_cast<u32>(ac + ratio * dc));
    }
    if ((flags & 4u) != 0u) {
        const float dx = float_at(rt, b + 4u) - float_at(rt, a + 4u);
        const float dy = float_at(rt, b + 8u) - float_at(rt, a + 8u);
        const float angle = call_guest(rt, ctx, kAtan2, {}, {-dx, dy}).f0;
        call_guest(rt, ctx, kSinCos, {frame.at(0u), frame.at(4u)}, {angle});
        const float sine = float_at(rt, frame.at(0u));
        const float cosine = float_at(rt, frame.at(4u));
        flags = word(rt, request);
        rt.memory().store32(request + 0x38u, std::bit_cast<u32>(cosine));
        rt.memory().store32(request + 0x34u, std::bit_cast<u32>(-sine));
        rt.memory().store32(request + 0x3Cu, 0u);
    }
    if ((flags & 2u) != 0u) {
        rt.memory().store32(request + 0x18u, word(rt, a + 0x38u));
        rt.memory().store32(request + 0x1Cu, word(rt, a + 0x3Cu));
        rt.memory().store32(request + 0x20u, word(rt, b + 0x38u));
        rt.memory().store32(request + 0x24u, word(rt, b + 0x3Cu));
    }
    ctx.gpr[2] = index;
}

} // namespace
} // namespace big_088C686C
} // namespace gt::game

GT_DECOMP(0x088C686Cu, gt::game::big_088C686C::func_088C686C, gt::ReturnKind::Word);
