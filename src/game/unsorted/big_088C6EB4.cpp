// Big function 0x088C6EB4 (a0 unused, a1 = the track provider, a2 = the request block): one lookup of a position along a looped
// track of keyed points, the step the request kinds 0 of 0x088C7474 run.
//   * the provider's virtual +0x14 answers the track length; the position (request +0x10 plus +0x14) is wrapped into [0, length);
//   * 0x088C50B8 fills an iterator (count, base) on the stack through the provider's virtual +0x50 for the request's +0x8, and
//     0x088C6B34 (0x088C6CB8 with request flag 0x40) finds which keys bracket the position: it answers 1 (before the first key),
//     2 (after the last) or 3 (between two) and writes the two point indices to the frame (+0 and +4); 0x088C50C4 turns each
//     index into its 0x40-byte point;
//   * with request flags & 5 the position becomes a ratio between the two keys (the wrap-around cases add the length), the
//     provider's virtual +0x20 / 0x088C66E4 refine it, 0x088C64AC interpolates the points (into request +0x28 for flag 1, a
//     direction at frame +8 for flag 4) and flag 4 turns the direction into request +0x34 / +0x38 / +0x3C (0x08B498AC);
//   * flag 2 copies the points' words +0x38 / +0x3C into request +0x18 / +0x1C (the point at frame +4) and +0x20 / +0x24 (the point
//     at frame +0); they were cleared to -1 on entry.
// v0 is the second index (the word at frame +4), or -1 when flags & 5 are set and the search found no bracket.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>

namespace gt::game {
namespace big_088C6EB4 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

constexpr u32 kIteratorInit = 0x088C50B8u;  // (iterator *, provider, request +0x8): count and base through virtual +0x50
constexpr u32 kPointAt = 0x088C50C4u;       // (iterator *, index): base + index * 0x40
constexpr u32 kFindBracket = 0x088C6B34u;   // (iterator *, hint, &first index, &second index) with f12 = position
constexpr u32 kFindBracketLoop = 0x088C6CB8u;
constexpr u32 kRefineRatio = 0x088C66E4u;   // (provider, first, second) with f12 = position, f13 = ratio, f14 = span: a ratio
constexpr u32 kInterpolate = 0x088C64ACu;   // (first, second, out position, out direction) with f12 = ratio
constexpr u32 kSinCos = 0x08B498ACu;        // (out, out) with f12 = angle

float float_at(Runtime &rt, u32 address) { return std::bit_cast<float>(word(rt, address)); }

void func_088C6EB4(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x50u);
    const u32 provider = ctx.gpr[5];
    const u32 request = ctx.gpr[6];
    const u32 iterator = frame.at(0x14u);
    rt.memory().store32(frame.at(0u), 0u);
    rt.memory().store32(frame.at(4u), 0u);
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
    call_guest(rt, ctx, kIteratorInit, {iterator, provider, word(rt, request + 8u)}, {});
    const u32 finder = (word(rt, request) & 0x40u) != 0u ? kFindBracketLoop : kFindBracket;
    const u32 bracket = call_guest(rt, ctx, finder, {iterator, word(rt, request + 0xCu), frame.at(0u), frame.at(4u)}, {position}).v0;
    const u32 first = call_guest(rt, ctx, kPointAt, {iterator, word(rt, frame.at(4u))}, {}).v0;
    const u32 second = call_guest(rt, ctx, kPointAt, {iterator, word(rt, frame.at(0u))}, {}).v0;
    u32 flags = word(rt, request);
    if ((flags & 5u) != 0u) {
        float numerator;
        float span;
        if (bracket == 2u) {
            const float second_key = float_at(rt, second + 0x14u);
            const float first_key = float_at(rt, first + 0x14u);
            const float far_key = length + second_key;
            numerator = position - first_key;
            span = far_key - first_key;
        } else if (bracket == 3u) {
            const float first_key = float_at(rt, first + 0x14u);
            const float second_key = float_at(rt, second + 0x14u);
            numerator = position - first_key;
            span = second_key - first_key;
        } else if (bracket != 1u) {
            ctx.gpr[2] = 0xFFFFFFFFu;
            return;
        } else {
            const float second_key = float_at(rt, second + 0x14u);
            const float first_key = float_at(rt, first + 0x14u);
            const float wrapped = position + length;
            const float far_key = length + second_key;
            numerator = wrapped - first_key;
            span = far_key - first_key;
        }
        const float ratio = numerator / span;
        const float refined = call_guest(rt, ctx, kRefineRatio, {provider, first, second}, {position, ratio, span}).f0;
        flags = word(rt, request);
        const u32 out_position = (flags & 1u) != 0u ? request + 0x28u : 0u;
        const u32 out_direction = (flags & 4u) != 0u ? frame.at(8u) : 0u;
        call_guest(rt, ctx, kInterpolate, {first, second, out_position, out_direction}, {refined});
        flags = word(rt, request);
        if ((flags & 4u) != 0u) {
            call_guest(rt, ctx, kSinCos, {frame.at(0xCu), frame.at(0x10u)}, {float_at(rt, frame.at(8u))});
            const float sine = float_at(rt, frame.at(0xCu));
            const float cosine = float_at(rt, frame.at(0x10u));
            flags = word(rt, request);
            rt.memory().store32(request + 0x38u, std::bit_cast<u32>(cosine));
            rt.memory().store32(request + 0x34u, std::bit_cast<u32>(-sine));
            rt.memory().store32(request + 0x3Cu, 0u);
        }
    }
    if ((flags & 2u) != 0u) {
        rt.memory().store32(request + 0x18u, word(rt, first + 0x38u));
        rt.memory().store32(request + 0x1Cu, word(rt, first + 0x3Cu));
        rt.memory().store32(request + 0x20u, word(rt, second + 0x38u));
        rt.memory().store32(request + 0x24u, word(rt, second + 0x3Cu));
    }
    ctx.gpr[2] = word(rt, frame.at(4u));
}

} // namespace
} // namespace big_088C6EB4
} // namespace gt::game

GT_DECOMP(0x088C6EB4u, gt::game::big_088C6EB4::func_088C6EB4, gt::ReturnKind::Word);
