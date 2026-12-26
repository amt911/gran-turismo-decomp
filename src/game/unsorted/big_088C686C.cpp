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

} // namespace
} // namespace big_088C686C
} // namespace gt::game

