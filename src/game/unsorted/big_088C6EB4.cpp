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

} // namespace
} // namespace big_088C6EB4
} // namespace gt::game

