// 0x0891E2A8 (a0 = destination, a1 = state whose floats at +0x234 / +0x238 are a blend weight and its phase,
// a2 = source: 16 words of floats then the kind word at +0x40, f12 = t): interpolates between the two 3-float
// rows (+0 / +0xC) and the pair at +0x18 of the source's two halves (words 0..7 against 8..15).
//   * kind 1: the phase (+0x238) steps by -4 or +4 (by whether 1 - t < 0.5), the weight (+0x234) adds the phase and
//     is clamped to [0, 1], and the weight blends;
//   * kind 2: the weight is set to t * 130.5... (t*130 / (t*60 + 100 - 30)) and blends;
//   * any other kind: t itself blends.
// The source words are copied to the frame first (the original reads them back from there); the weight is
// re-read from the state after each store, as the original does (the destination may alias the state).
// Returns the destination in v0.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>

namespace gt::game {
namespace big_0891E2A8 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

constexpr u32 kWeight = 0x234u;
constexpr u32 kPhase = 0x238u;

} // namespace
} // namespace big_0891E2A8
} // namespace gt::game

#define BIG0891E2A8(address, name, kind) GT_DECOMP(address, gt::game::big_0891E2A8::name, gt::ReturnKind::kind)
