// Big function 0x088C711C (a0 unused, a1 = the track provider, a2 = the request block): the walking sibling of 0x088C6EB4 -- the
// same lookup of a position along a looped track of keyed points, except that after the bracket search it spends the position's
// remaining "time" along the points instead of interpolating at the bracket.
//   * the provider's virtual +0x14 answers the track length; the position (request +0x10) is wrapped into [0, length);
//     0x088C50B8 fills the iterator (count, base), 0x088C6B34 (0x088C6CB8 with request flag 0x40) brackets the position (1 before the
//     first key, 2 after the last, 3 between) and writes the two point indices to the frame (+0 and +4); any other answer, or a
//     non-positive span between the keys, returns -1;
//   * 0x088C66E4 refines the ratio; the point at frame +4 weighs its word +0x2C against the request's +0x14: if the request's weight
//     fits inside the first segment the walk ends there, otherwise it steps (at most 1000 times) to the next point (the index wraps to
//     0 at the iterator count), subtracting each point's +0x2C weight until the rest fits inside one;
//   * with request flags & 5 0x088C64AC interpolates the points the walk ended on (into request +0x28 for flag 1, a direction at
//     frame +8 for flag 4); flag 4 turns the direction into request +0x34 / +0x38 / +0x3C (0x08B498AC); flag 2 copies those points'
//     words +0x38 / +0x3C into request +0x18 / +0x1C and +0x20 / +0x24 (they were cleared to -1 on entry).
// v0 is the word at frame +4 at the end (the index of the last point stepped past), or -1.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>

namespace gt::game {
namespace big_088C711C {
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

void func_088C711C(Runtime &rt, AllegrexContext &ctx) {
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
    float position = float_at(rt, request + 0x10u);
    if (position < 0.0f) position = position + length;
    else if (length <= position) position = position - length;
    call_guest(rt, ctx, kIteratorInit, {iterator, provider, word(rt, request + 8u)}, {});
    const u32 finder = (word(rt, request) & 0x40u) != 0u ? kFindBracketLoop : kFindBracket;
    const u32 bracket = call_guest(rt, ctx, finder, {iterator, word(rt, request + 0xCu), frame.at(0u), frame.at(4u)}, {position}).v0;
    u32 first = call_guest(rt, ctx, kPointAt, {iterator, word(rt, frame.at(4u))}, {}).v0;
    u32 second = call_guest(rt, ctx, kPointAt, {iterator, word(rt, frame.at(0u))}, {}).v0;
    float numerator;
    float span;
    if (bracket == 2u) {
        const float far_key = length + float_at(rt, second + 0x14u);
        const float first_key = float_at(rt, first + 0x14u);
        numerator = position - first_key;
        span = far_key - first_key;
    } else if (bracket == 3u) {
        const float first_key = float_at(rt, first + 0x14u);
        const float second_key = float_at(rt, second + 0x14u);
        numerator = position - first_key;
        span = second_key - first_key;
    } else if (bracket == 1u) {
        const float second_key = float_at(rt, second + 0x14u);
        numerator = (position + length) - float_at(rt, first + 0x14u);
        span = (length + second_key) - float_at(rt, first + 0x14u);
    } else {
        ctx.gpr[2] = 0xFFFFFFFFu;
        return;
    }
    if (!(0.0f < span)) {
        ctx.gpr[2] = 0xFFFFFFFFu;
        return;
    }
    const float ratio = numerator / span;
    const float refined = call_guest(rt, ctx, kRefineRatio, {provider, first, second}, {position, ratio, span}).f0;
    const float scaled = span * refined;
    const float first_weight = float_at(rt, first + 0x2Cu);
    float remaining = float_at(rt, request + 0x14u);
    float spent = first_weight * (span - scaled);
    spent = spent / span;
    float step;
    u32 from = first;
    u32 to = second;
    if (remaining <= spent) {
        step = scaled + (span * remaining) / first_weight;
    } else {
        u32 index = word(rt, frame.at(0u));
        float weight = spent;
        u32 count = 0u;
        u32 next = second;
        for (;;) {
            rt.memory().store32(frame.at(4u), index);
            index += 1u;
            const std::int32_t points = static_cast<std::int32_t>(word(rt, frame.at(0x14u)));
            remaining = remaining - weight;
            rt.memory().store32(frame.at(0u), index);
            if (!(static_cast<std::int32_t>(index) < points)) {
                rt.memory().store32(frame.at(0u), 0u);
                index = 0u;
            }
            next = call_guest(rt, ctx, kPointAt, {iterator, index}, {}).v0;
            const u32 stored = word(rt, frame.at(0u));
            if (stored != 0u) {
                span = float_at(rt, next + 0x14u) - float_at(rt, second + 0x14u);
            } else {
                span = (length + float_at(rt, next + 0x14u)) - float_at(rt, second + 0x14u);
            }
            index = stored;
            count += 1u;
            if (count == 1000u) {
                from = second;
                to = next;
                step = 0.0f;
                break;
            }
            weight = float_at(rt, second + 0x2Cu);
            if (remaining <= weight) {
                from = second;
                to = next;
                step = 0.0f + (span * remaining) / weight;
                break;
            }
            second = next;
        }
    }
    u32 flags = word(rt, request);
    if ((flags & 5u) != 0u) {
        const float interp = step / span;
        const u32 out_position = (flags & 1u) != 0u ? request + 0x28u : 0u;
        const u32 out_direction = (flags & 4u) != 0u ? frame.at(8u) : 0u;
        call_guest(rt, ctx, kInterpolate, {from, to, out_position, out_direction}, {interp});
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
        rt.memory().store32(request + 0x18u, word(rt, from + 0x38u));
        rt.memory().store32(request + 0x1Cu, word(rt, from + 0x3Cu));
        rt.memory().store32(request + 0x20u, word(rt, to + 0x38u));
        rt.memory().store32(request + 0x24u, word(rt, to + 0x3Cu));
    }
    ctx.gpr[2] = word(rt, frame.at(4u));
}

} // namespace
} // namespace big_088C711C
} // namespace gt::game

GT_DECOMP(0x088C711Cu, gt::game::big_088C711C::func_088C711C, gt::ReturnKind::Word);
