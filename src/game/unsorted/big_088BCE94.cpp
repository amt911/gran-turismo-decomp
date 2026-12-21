// Big function 0x088BCE94 (a0 = a track follower, f12 = a speed): how hard to go through the track point the follower is next to,
// as a float in [0, 1].
//   * 0x088C50B8 fills an iterator (count, base) from the follower's provider (+0x1C) for the info block's byte +0x10 (the info block
//     is the word +0x24); 0x088C5324 steps from its byte +0x11 (0 when that equals the count) to the next usable point;
//   * the distance from that point's words +4 / +8 to the target's +0x10 / +0x14 (the target is the word +8) is divided by the square
//     of 1 + 0.01 * the point's signed byte +1 when that is above 1;
//   * the room left is that distance less 0x088C4A30 (2.0) times the info byte +0x50; with no room (<= 0) the answer is 1.0;
//   * otherwise the speed squared less the target's word +0x6C4 squared, over twice the room, gives a deceleration; scaled by twice
//     the vehicle's word +0x13AC (the word +4) and clamped to [0, 1] it is the first candidate; the second is the target's word
//     +0x538 plus 0.4 * (0.05 + twice that scale times (target +0x6B4 less the deceleration)), clamped to [0, 1]; the answer is the
//     first when the two differ by more than 0.35, else the second.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>

namespace gt::game {
namespace big_088BCE94 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

constexpr u32 kIteratorInit = 0x088C50B8u;  // (iterator *, provider, byte): count and base through virtual +0x50
constexpr u32 kPointAt = 0x088C50C4u;       // (iterator *, index): base + index * 0x40
constexpr u32 kNextPoint = 0x088C5324u;     // (iterator *, index): the index of the next usable point
constexpr u32 kTwo = 0x088C4A30u;           // (follower): 2.0
constexpr u32 kSqrt = 0x08B49D7Cu;          // f12: its square root

float float_at(Runtime &rt, u32 address) { return std::bit_cast<float>(word(rt, address)); }
u32 byte_at(Runtime &rt, u32 address) { return rt.memory().load8(address); }

void func_088BCE94(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x40u);
    const u32 follower = ctx.gpr[4];
    const float speed = ctx.fpr[12];
    const u32 info = word(rt, follower + 0x24u);
    const u32 iterator = frame.at(0u);
    call_guest(rt, ctx, kIteratorInit, {iterator, word(rt, follower + 0x1Cu), byte_at(rt, info + 0x10u)}, {});
    const u32 start = byte_at(rt, info + 0x11u);
    const u32 from = (word(rt, frame.at(0u)) ^ start) == 0u ? 0u : start;
    const u32 next = call_guest(rt, ctx, kNextPoint, {iterator, from}, {}).v0;
    const u32 point = call_guest(rt, ctx, kPointAt, {iterator, next}, {}).v0;
    const u32 target = word(rt, follower + 8u);
    const float dy = float_at(rt, point + 8u) - float_at(rt, target + 0x14u);
    const float dx = float_at(rt, point + 4u) - float_at(rt, target + 0x10u);
    float distance = call_guest(rt, ctx, kSqrt, {}, {dx * dx + dy * dy}).f0;
    const std::int32_t level = static_cast<std::int8_t>(byte_at(rt, point + 1u));
    float scale = static_cast<float>(level) * 0.01f;
    scale = scale + 1.0f;
    const float scale_squared = scale * scale;
    if (1.0f < scale) distance = distance / scale_squared;
    const float two = call_guest(rt, ctx, kTwo, {follower}, {}).f0;
    const float reserve = static_cast<float>(byte_at(rt, info + 0x50u));
    const float room = distance - two * reserve;
    float answer = 1.0f;
    if (!(room <= 0.0f)) {
        const float doubled = room + room;
        const float speed_squared = speed * speed;
        const float limit = float_at(rt, target + 0x6C4u);
        const u32 vehicle = word(rt, follower + 4u);
        float gain = float_at(rt, vehicle + 0x13ACu);
        float decel = (speed_squared - limit * limit) / doubled;
        gain = gain + gain;
        float first = gain * -decel;
        if (1.0f < first) first = 1.0f;
        else if (first < 0.0f) first = 0.0f;
        float shifted = float_at(rt, target + 0x6B4u) - decel;
        const float base = float_at(rt, target + 0x538u);
        shifted = gain * shifted;
        shifted = shifted + 0.05f;
        shifted = shifted * 0.4f;
        float second = base + shifted;
        if (1.0f < second) second = 1.0f;
        else if (second < 0.0f) second = 0.0f;
        const float gap = first - second;
        if (0.35f < gap) answer = first;
        else if (gap < -0.35f) answer = first;
        else answer = second;
    }
    ctx.fpr[0] = answer;
}

} // namespace
} // namespace big_088BCE94
} // namespace gt::game

GT_DECOMP(0x088BCE94u, gt::game::big_088BCE94::func_088BCE94, gt::ReturnKind::Float);
