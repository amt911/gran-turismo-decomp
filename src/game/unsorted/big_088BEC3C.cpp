// Big function 0x088BEC3C (a0 = a vehicle-follower object, answers a float "blend" in f0): one step of a path-following state machine
// over a keyed track (the provider at +0x1C, 0x40-byte points whose key float sits at +0x14) held by the state block at +0x24.
//   * state byte +0x10 == 4 answers 1.0 at once; otherwise +0x96 of the state is cleared and the track's point count and length are
//     read through 0x088C50B8 / the provider's virtual +0x14;
//   * the state's point index (byte +0x11) is moved by one in the direction the first float of the world entry (0x088DF13C of
//     self +8 / +0xC) says (0x088BE160 rebuilds the state after a move; a wrap to 0 / count is handled);
//   * with a valid index the next point (0x088C5324) and the target speed (0x088BD288 over the world, the path record at +0x18 and the
//     follower at +0x14) give the blend: f21 is the distance budget (path record scaled, plus bonuses by the state's flags), and
//     the squared distance to the point is tested against it: inside, the state byte +0x12 (3 / 4) and +0x96 (2) are set and the blend
//     is 1.0; outside, +0x96 = 1 when the distance minus the budget is under the margin and the blend is the ratio inside the margin;
//   * state byte +0x10 != 3 scales the blend by the path record's +0x40 (weighted by the world's +0x57C / +0x580).
// v0 is untouched; the result is f0.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>

namespace gt::game {
namespace big_088BEC3C {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

constexpr u32 kIterInit = 0x088C50B8u;    // (iterator *, provider, key): count and base through the provider's virtual +0x50
constexpr u32 kPointAt = 0x088C50C4u;     // (iterator *, index): base + index * 0x40
constexpr u32 kWorldEntry = 0x088DF13Cu;  // (world, index): the entry whose first float is read
constexpr u32 kStep = 0x088BE160u;        // (self): rebuilds the state after the index moved
constexpr u32 kNextPoint = 0x088C5324u;   // (iterator *, index): the next usable point index
constexpr u32 kBlendAdjust = 0x088BEB4Cu; // (self, point index), f12
constexpr u32 kPhase = 0x088B1A0Cu;       // (holder): the phase word
constexpr u32 kSpeed = 0x088BD288u;       // (point, self + 4, path record, follower, mode), f12, f13: a float
constexpr u32 kPointScale = 0x088BD23Cu;  // (point), f12: a float
constexpr u32 kTwo = 0x088C4A30u;         // (self): 2.0
constexpr u32 kHolderLookup = 0x088B29FCu; // (holder, index)
constexpr u32 kPercent = 0x088C4A08u;     // (self): 0..100
constexpr u32 kPercentScale = 0x088C4B30u; // (self, percent): a float
constexpr u32 kSqrt = 0x08B49D7Cu;        // f12 -> f0: sqrt, 0 for a negative

float float_at(Runtime &rt, u32 address) { return std::bit_cast<float>(word(rt, address)); }
u32 byte_at(Runtime &rt, u32 address) { return rt.memory().load8(address); }
s32 signed_byte(Runtime &rt, u32 address) { return static_cast<std::int8_t>(rt.memory().load8(address)); }
void put_byte(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }

} // namespace
} // namespace big_088BEC3C
} // namespace gt::game

