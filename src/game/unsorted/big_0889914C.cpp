// Big function 0x0889914C (a0 = the owner, a1 unused, a2 = a position (3 floats), a3 = out vec2, t0 = out float): asks the
// owner's track provider for the track point nearest a position and answers the signed distance along the track.
//   * the owner's +0xC object (A) may hold a +0x38 object whose virtual +8 answers a float from a request (words -1, -1, then
//     position x, z + 0.5, -y); without it that float is 0;
//   * A's virtual +0x2C answers the provider (S; none: 0), whose virtual +0x1C answers the query object and whose virtual +0x18
//     (with 5) must answer non-zero;
//   * the query object's virtual +8 (the real 0x088C7474 in the game) fills a 0x58-byte request (type 0x55, kind 5, the float,
//     the position at +0x28): +0x34 / +0x38 become the direction (copied to the out vec2), +0x4C a track point;
//   * a point whose first byte is 0 answers 1 with distance 0; otherwise the offset from the position to the answer at +0x28 / +0x2C
//     is projected on the direction: its length is taken against the point's float (+0x18) on the side the cross product says,
//     and the signed remainder goes to the out float (answer 1), or answer 0 when the point's float is within the length.
// v0 is 1 when a distance was written, else 0.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>

namespace gt::game {
namespace big_0889914C {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

constexpr u32 kSqrt = 0x08B49D7Cu;  // f12 -> f0: sqrt, 0 for a negative

float float_at(Runtime &rt, u32 address) { return std::bit_cast<float>(word(rt, address)); }
void store_float(Runtime &rt, u32 address, float value) { rt.memory().store32(address, std::bit_cast<u32>(value)); }

GuestResult virtual_call(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, u32 a1) {
    return call_guest(rt, ctx, word(rt, word(rt, object) + slot), {object, a1}, {});
}

} // namespace
} // namespace big_0889914C
} // namespace gt::game

