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

} // namespace
} // namespace big_088BCE94
} // namespace gt::game

