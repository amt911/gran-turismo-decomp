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

} // namespace
} // namespace big_088C711C
} // namespace gt::game

