// Big function 0x088CA2BC (a0 = the sweep object, a1 = the query kind, a2/a3 = a 64-bit value the function hands back
// when nothing replaces it, f12 = the radius, f13 = a float kept in the query, t0 = the float[3] receiving the hit
// point, t1 = the float[3] receiving the normal or null). Returns the 64-bit value in v0/v1.
//
// The query block on the frame: +0x38 = 3, +0x3C = 2 when the kind is 4 (else 0), +0x40 = the answer of the world
// object's (word +0xC) virtual 0x24 for the kind when its virtual 0x18 says so (else 6), +0x44 = 0, +0x48 = f13, +0x4C = 0.
// The world object's virtual 0x1C names the helper whose virtual 8 fills the block's results (+0x50..+0x6C: two words,
// a 3-float point at +0x60 with its y read at +0x64, negated). The hit record at the frame's base (0x089545BC clears it;
// +0 / +8 the point's x and negated y... as stored) goes to the listener at +0x14 (virtual 0x18); its byte at +0x2C
// says the listener answered "no hit": then the stored point's +4 is the record's +0xC and the normal (record +0x18..0x20)
// is normalised through 0x08B4A744 / 0x08B4A6A0. A set byte tries the next of three candidate values (a2/a3, the words
// at +0x58/+0x5C, the words at +0x50/+0x54) up to three times and finally stores y = f23 with the normal (0, 1, 0).

#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_088CA2BC {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

constexpr u32 kHitRecordInit = 0x089545BCu;
constexpr u32 kVectorLengthSquared = 0x08B4A744u;
constexpr u32 kVectorScale = 0x08B4A6A0u;
constexpr u32 kOne = 0x3F800000u;

u32 sign_flip(u32 bits) { return bits ^ 0x80000000u; }
// The PSP's FPU answers its default NaN where the host's has the sign bit set.
float psp_float(float value) { return std::isnan(value) ? std::bit_cast<float>(0x7FC00000u) : value; }

} // namespace

} // namespace big_088CA2BC
} // namespace gt::game

