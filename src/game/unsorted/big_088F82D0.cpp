// Big function 0x088F82D0 (written by hand from the asm).
//
// a0 = a lens-flare style effect object, a1 = the camera / view object (its float triple at +0xE0 is the eye, its matrix
// at +0x40.. and +0x110.. feed the projection helpers 0x088F8688 / 0x088F8804). The VFPU block builds a colour from the
// distance between the object's position (+0, +4, +8) and the eye: the difference d (C010, lane 3 zero), |d|^2 (S100),
// the scale 500 * (half of the float at +0x2C)^2 from the object's brightness, 33479.3 / 39661.6 / 44100.2 over
// max(the float at +0x6C, 1) exponentiated (vexp2.t) and divided into 0x59682A88 / 0x5A0B8105 / 0x5A8115F2 scaled by that
// size; the resulting rgb triple (sp+0 .. sp+8) is clamped to 1 (0x088F64D4(f12 = 1)) with the blue channel capped at 0.7.
// The byte at +0xFD counts the entries of the 20-byte table at +0x74 (the first one is at the index in the byte at +0xFC,
// wrapping to 0 at 6): none returns at once. Otherwise (count + 1) * 16 bytes of vertex memory are taken from the display
// list's allocator (0x08B550E0, the block's address kept at frame +0x20): per entry its halfword at +0x10 / 4096 is clamped
// to [0, 1], projected with 0x088F8804 into a 3-float position (frame +0x10) and written as {colour | alpha << 24, x, y, z}
// (the alpha of the first one is 0, the others' clamped value * 255, with 0x80000000 handled for values of 2^31 and over).
// A last vertex {0xFF000000 | colour, +0x3C, +0x40, +0x44 projected by 0x088F8688} follows, the colour word 0x66000000 |
// colour goes to +0x48, and the display list gets 0x08B555F8(block), 0x08B556A0(0, 0, 0x103, 0, 3, 0) and
// 0x08B55588(2, count + 1). v0 is that last call's.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "gt/vfpu.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_088F82D0 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// VFPU register ids as the disassembly names them: C<m><c>0 is m * 4 + c, S<m><c><r> is m * 4 + c + r * 0x20.
constexpr u32 kC000 = 0x00u, kC010 = 0x01u, kC020 = 0x02u, kC030 = 0x03u;
constexpr u32 kS000 = 0x00u, kS001 = 0x20u, kS002 = 0x40u, kS003 = 0x60u;
constexpr u32 kS010 = 0x01u, kS011 = 0x21u, kS012 = 0x41u, kS013 = 0x61u;
constexpr u32 kS020 = 0x02u, kS021 = 0x22u, kS022 = 0x42u, kS023 = 0x62u;
constexpr u32 kS030 = 0x03u, kS031 = 0x23u, kS032 = 0x43u, kS033 = 0x63u;
constexpr u32 kS100 = 0x04u;

constexpr u32 kClamp = 0x088F64D4u;      // (rgb *, f12 = limit)
constexpr u32 kProject = 0x088F8804u;    // (out position, entry, view)
constexpr u32 kTransform = 0x088F8688u;  // (out, point, view)
constexpr u32 kReserve = 0x08B550E0u;    // (bytes): the new vertex block
constexpr u32 kSetBlock = 0x08B555F8u;   // (block)
constexpr u32 kSetState = 0x08B556A0u;
constexpr u32 kFinish = 0x08B55588u;     // (2, vertices)

constexpr float kOne = 1.0f;

float bits_float(u32 bits) { return std::bit_cast<float>(bits); }
u32 float_bits(float value) { return std::bit_cast<u32>(value); }

} // namespace
} // namespace big_088F82D0
} // namespace gt::game

