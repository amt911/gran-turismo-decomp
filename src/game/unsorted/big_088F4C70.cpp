// Big function 0x088F4C70 (2,252 B): the two draw-list entries of a scene element (a command of 0x13 words at the buffer self+8 /
// +0x404 per item the view sees, then one for the scene's own element). Written from the asm; fixed against the batch-1049 draft where noted.
#include "gt/fpu.hpp"
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_088F4C70 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// The same call with float arguments ($f12 on) and the callee's $f0 kept: the answer's v0 and f0 are both wanted.
GuestResult call_set(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                     std::initializer_list<float> floats = {}) {
    return call_guest(rt, ctx, target, arguments, floats);
}
u32 hword(Runtime &rt, u32 address) { return rt.memory().load16(address); }
void put_half(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, value); }
u32 byte_at(Runtime &rt, u32 address) { return rt.memory().load8(address); }
void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }

// --- func_088F4C70 (0x8C8 bytes): the two draw-list entries of a scene element ------------
// The frame slots this function uses as vectors (three floats each) and matrices (four words each).
constexpr u32 kScratchOut = 0x54u;  // a copy of the item's position
constexpr u32 kScratchIn = 0x60u;   // the item's position, jittered in place
constexpr u32 kRefAxis = 0x3Cu;     // the (0, 1, 0) axis of the first entry
constexpr u32 kFromScene = 0x18u;   // the three floats func_089551E0 fills at +0x6C
constexpr u32 kVec24 = 0x24u;
constexpr u32 kVec30 = 0x30u;
constexpr u32 kVec48 = 0x48u;
constexpr u32 kAnswer = 0x6Cu;
constexpr u32 kMatrix1 = 0x7Cu;
constexpr u32 kMatrix2 = 0x8Cu;
constexpr u32 kMatrix3 = 0x9Cu;

// The three constants the asm loads as bit patterns.
constexpr float kThreePointSix = std::bit_cast<float>(0x40666666u);
constexpr float kFive = std::bit_cast<float>(0x40A00000u);
constexpr float kThousand = std::bit_cast<float>(0x447A0000u);
constexpr float kTenMillion = std::bit_cast<float>(0x4B189680u);
constexpr float kTwoTo31 = std::bit_cast<float>(0x4F000000u);
constexpr float kTiny = std::bit_cast<float>(0x3E84816Fu);
constexpr float kHalf = std::bit_cast<float>(0x3F000000u);
constexpr float kTenth = std::bit_cast<float>(0x3DCCCCCDu);
constexpr float kNineteenHundredths = std::bit_cast<float>(0x3D4CCCCDu);
constexpr float kMinusNineteenHundredths = std::bit_cast<float>(0xBD4CCCCDu);

// `trunc.w.s` + `mfc1`: a plain float -> signed word conversion.
s32 trunc_signed(float value) { return gt::trunc_word(value); }

// The compiler's float -> unsigned word: `trunc.w.s`; `c.le.s 2^31`; the `sub.s` + `or 0x80000000` fixup.
u32 trunc_unsigned(float value) {
    if (value >= kTwoTo31) return static_cast<u32>(gt::trunc_word(value - kTwoTo31)) | 0x80000000u;
    return static_cast<u32>(gt::trunc_word(value));
}

} // namespace
} // namespace big_088F4C70
} // namespace gt::game

#define BIG088F4C70(address, name, kind) GT_DECOMP(address, gt::game::big_088F4C70::name, gt::ReturnKind::kind)
