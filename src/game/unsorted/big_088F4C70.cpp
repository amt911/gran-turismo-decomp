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

void func_088F4C70(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];     // s5
    const u32 scene = ctx.gpr[5];    // s0
    const u32 extra = ctx.gpr[6];    // a2: the selector handed to func_088A4264 / 429C / 42A8
    const u32 list = ctx.gpr[7];     // a3: handed to func_088AA6D8
    GuestFrame frame(ctx, 0x110u);
    const auto at = [&](u32 offset) { return frame.at(offset); };
    const auto loadf = [&](u32 offset) { return float_at(rt, at(offset)); };
    const auto storef = [&](u32 offset, float value) { put_float(rt, at(offset), value); };

    if (word(rt, self + 0x10u) == 3u) {
        ctx.gpr[2] = 3u; // v0 holds 3: the word the compare was against
        return;
    }

    // func_08955334 answers the length; func_089551E0 fills three floats at +0x6C, copied to kFromScene.
    const float duration = call_set(rt, ctx, 0x08955334u, {scene}).f0; // f24
    call_set(rt, ctx, 0x089551E0u, {scene, at(kAnswer)});
    storef(kFromScene, loadf(kAnswer));
    storef(kFromScene + 4u, loadf(kAnswer + 4u));
    storef(kFromScene + 8u, loadf(kAnswer + 8u));

    // Nine getters, each told $f12 = 0; the answers fill kVec24 / kVec30 and the first matrix's angles.
    const float r1 = call_set(rt, ctx, 0x08956184u, {scene}, {0.0f}).f0;
    const float r2 = call_set(rt, ctx, 0x08956098u, {scene}, {0.0f}).f0;
    const float r3 = call_set(rt, ctx, 0x0895601Cu, {scene}, {0.0f}).f0;
    const float r4 = call_set(rt, ctx, 0x08955FB0u, {scene}, {0.0f}).f0;
    const float r5 = call_set(rt, ctx, 0x08955F44u, {scene}, {0.0f}).f0;
    const float r6 = call_set(rt, ctx, 0x08955ED8u, {scene}, {0.0f}).f0;
    const float r7 = call_set(rt, ctx, 0x08956200u, {scene}, {0.0f}).f0;
    const float r8 = call_set(rt, ctx, 0x089562D0u, {scene}, {0.0f}).f0;
    const float r9 = call_set(rt, ctx, 0x08956268u, {scene}, {0.0f}).f0;
    storef(kVec24, r1);
    storef(kVec24 + 4u, r2);
    storef(kVec24 + 8u, r3);
    storef(kVec30, r4);
    storef(kVec30 + 4u, r5);
    storef(kVec30 + 8u, r6);
    call_set(rt, ctx, 0x08B4CBDCu, {at(kMatrix1)}, {r7, r8, -r9});
    put(rt, at(kRefAxis), 0u);
    put_float(rt, at(kRefAxis + 4u), 1.0f);
    put(rt, at(kRefAxis + 8u), 0u);
    call_set(rt, ctx, 0x08B4BAA8u, {at(kMatrix1), at(kRefAxis)});

    const u32 entries = call_set(rt, ctx, 0x088AA6D8u, {list}).v0;
    const u32 items = word(rt, entries + 0x30u); // s3
    if (static_cast<s32>(items) > 0) {
        const float reach = std::fabs(psp_mul(duration, kThreePointSix)); // f23
        const u32 self_plus_c = self + 0xCu;
        for (u32 index = 0; index != items;) {
            const u32 item = word(rt, entries + 0x34u) + (index << 4);
            if (static_cast<s32>(word(rt, item + 0xCu)) >= 3) {
                ++index;
                continue;
            }
            storef(kScratchIn + 8u, float_at(rt, item + 8u));
            storef(kScratchIn, float_at(rt, item));
            storef(kScratchIn + 4u, float_at(rt, item + 4u));
            call_set(rt, ctx, 0x08B4BAA8u, {at(kMatrix1), at(kScratchIn)});
            call_set(rt, ctx, 0x08B4AA34u, {at(kScratchIn), at(kScratchIn), at(kVec24)});
            storef(kScratchOut, loadf(kScratchIn));
            storef(kScratchOut + 4u, loadf(kScratchIn + 4u));
            storef(kScratchOut + 8u, loadf(kScratchIn + 8u));
            call_set(rt, ctx, 0x08B4AA68u, {at(kScratchOut), at(kScratchOut), at(kVec30)});
            const float side = call_set(rt, ctx, 0x08B4A9A0u, {at(kRefAxis), at(kScratchOut)}).f0;
            if (!(side < 0.0f)) {
                ++index;
                continue;
            }
            // Only the entries the view sees get a command; the write offset must leave 0x13 words of room.
            const u32 buffer = word(rt, self + 8u);
            const u32 offset = word(rt, buffer + 0x404u);
            if (static_cast<u32>(offset + 0x13u) >= 0x101u) {
                ++index;
                continue;
            }
            const u32 command = buffer + (offset << 2);
            const u32 params = command + 8u;
            put(rt, command + 4u, 0x13u);
            if (params == 0u) {
                ++index;
                continue;
            }
            put(rt, at(kVec48), 0u);
            put_float(rt, at(kVec48 + 4u), 1.0f);
            put(rt, at(kVec48 + 8u), 0u);
            call_set(rt, ctx, 0x08B4FE74u, {at(kMatrix2), at(kScratchIn), at(kVec48)});
            call_set(rt, ctx, 0x08B4BAA8u, {at(kMatrix2), at(kScratchIn)});
            // func_08BB9130 jitters the height and the depth by up to 0.05 either way.
            const float base_x = loadf(kScratchIn);
            const float delta_x = call_set(rt, ctx, 0x08BB9130u, {self_plus_c}, {kMinusNineteenHundredths, kNineteenHundredths}).f0;
            storef(kScratchIn, base_x + delta_x);
            const float base_z = loadf(kScratchIn + 8u);
            const float delta_z = call_set(rt, ctx, 0x08BB9130u, {self_plus_c}, {kMinusNineteenHundredths, kNineteenHundredths}).f0;
            storef(kScratchIn + 8u, base_z + delta_z);
            call_set(rt, ctx, 0x08B4F71Cu, {at(kMatrix2)});
            call_set(rt, ctx, 0x08B4BAA8u, {at(kMatrix2), at(kScratchIn)});

            put_float(rt, command + 8u, loadf(kScratchIn));
            put_float(rt, params + 4u, loadf(kScratchIn + 4u));
            put_float(rt, params + 8u, loadf(kScratchIn + 8u));
            put_float(rt, command + 0x14u, loadf(kRefAxis));
            put_float(rt, command + 0x18u, loadf(kRefAxis + 4u));
            put_float(rt, command + 0x1Cu, loadf(kRefAxis + 8u));
            const float drop = call_set(rt, ctx, 0x08B4A9A0u, {at(kRefAxis), at(kVec30)}).f0;
            put_float(rt, command + 0x20u, -drop);
            put_float(rt, command + 0x24u, loadf(kFromScene));
            put_float(rt, command + 0x28u, loadf(kFromScene + 4u));
            put_float(rt, command + 0x2Cu, loadf(kFromScene + 8u));
            put(rt, command + 0x30u, 0u);
            put_float(rt, command + 0x34u, 0.0f);
            put(rt, command + 0x38u, 0u);
            put(rt, command + 0x3Cu, 0u);
            put(rt, command + 0x40u, 0u);
            put(rt, command + 0x44u, 0u);
            put8(rt, params + 0x42u, 0x80u);
            put8(rt, params + 0x41u, 0x1Eu);
            const u32 handle = call_set(rt, ctx, 0x08B1ED60u, {self_plus_c}).v0;
            const float rate = call_set(rt, ctx, 0x08B1EFF8u, {handle}).f0;
            put8(rt, params + 0x40u, 1u);
            put_half(rt, params + 0x44u, trunc_unsigned(psp_mul(rate, kThousand)) + 0x708u);
            put_half(rt, params + 0x46u, trunc_unsigned(reach));
            const u32 buffer_after = word(rt, self + 8u);
            const u32 used = word(rt, buffer_after + 0x404u);
            const u32 next = buffer_after + (used << 2);
            put(rt, buffer_after + 0x404u, used + hword(rt, next + 4u));
            ++index;
        }
    }

    // The second entry: func_088A4264 answers the element, whose position and clock go with it.
    const u32 element = call_set(rt, ctx, 0x088A4264u, {extra}).v0;
    if (element == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    const u32 buffer = word(rt, self + 8u);
    const u32 offset = word(rt, buffer + 0x404u);
    if (static_cast<u32>(offset + 0x13u) >= 0x101u) {
        ctx.gpr[2] = 0u;
        return;
    }
    const u32 command = buffer + (offset << 2);
    put(rt, command + 4u, 0x13u);
    if (command == (0u - 8u)) {
        ctx.gpr[2] = 0x13u;
        return;
    }
    const u32 params = command + 8u;

    put_float(rt, command + 0x14u, loadf(kRefAxis));
    put_float(rt, command + 0x18u, loadf(kRefAxis + 4u));
    put_float(rt, command + 0x1Cu, loadf(kRefAxis + 8u));
    const float tilt = call_set(rt, ctx, 0x08B4A9A0u, {at(kRefAxis), at(kVec30)}).f0;
    put_float(rt, command + 0x20u, -tilt);
    const u32 answer = call_set(rt, ctx, 0x088A429Cu, {extra}).v0;
    storef(kScratchOut, float_at(rt, answer));
    storef(kScratchOut + 4u, float_at(rt, answer + 4u));
    storef(kScratchOut + 8u, float_at(rt, answer + 8u));
    const float dot = call_set(rt, ctx, 0x08B4A9A0u, {at(kScratchOut), at(kFromScene)}).f0;
    const float radius = dot + dot; // `add.s f12, f0, f0`
    storef(0x00u, loadf(kScratchOut));
    storef(0x04u, loadf(kScratchOut + 4u));
    storef(0x08u, loadf(kScratchOut + 8u));
    call_set(rt, ctx, 0x08B4A5E8u, {at(0x00u)}, {radius});
    storef(0x0Cu, loadf(0x00u));
    storef(0x10u, loadf(0x04u));
    storef(0x14u, loadf(0x08u));
    call_set(rt, ctx, 0x08B4AA68u, {at(0x0Cu), at(0x0Cu), at(kFromScene)});
    put_float(rt, at(kVec48 + 4u), -loadf(0x10u));
    put_float(rt, at(kVec48), -loadf(0x0Cu));
    put_float(rt, at(kVec48 + 8u), -loadf(0x14u));
    put(rt, at(kScratchIn), 0u);
    put_float(rt, at(kScratchIn + 4u), 1.0f);
    put(rt, at(kScratchIn + 8u), 0u);
    call_set(rt, ctx, 0x08B4FE74u, {at(kMatrix3), at(kScratchOut), at(kScratchIn)});
    call_set(rt, ctx, 0x08B4BAA8u, {at(kMatrix3), at(kVec48)});
    // The lean: |(x, z)| against half the depth decides how far the entry tips.
    float lean = loadf(kVec48 + 4u);
    const float height = loadf(kVec48);
    if (lean < 0.0f) {
        lean = -lean;
        put_float(rt, at(kVec48 + 4u), lean);
    }
    const float spread = std::sqrt(psp_mul(height, height) + psp_mul(loadf(kVec48 + 8u), loadf(kVec48 + 8u)));
    const float limit = psp_mul(lean, kHalf);
    put_float(rt, at(kVec48 + 4u), limit);
    if (spread < limit) put_float(rt, at(kVec48 + 4u), spread);
    const float length1 = std::sqrt(call_set(rt, ctx, 0x08B4A720u, {at(kVec48)}).f0);
    call_set(rt, ctx, 0x08B4A5E8u, {at(kVec48)}, {1.0f / length1});
    const float raised = loadf(kVec48 + 4u) + kTiny;
    put_float(rt, at(kVec48 + 4u), raised);
    const float length2 = std::sqrt(call_set(rt, ctx, 0x08B4A720u, {at(kVec48)}).f0);
    call_set(rt, ctx, 0x08B4A5E8u, {at(kVec48)}, {1.0f / length2});
    call_set(rt, ctx, 0x08B4F71Cu, {at(kMatrix3)});
    call_set(rt, ctx, 0x08B4BAA8u, {at(kMatrix3), at(kVec48)});
    const float scene_radius = call_set(rt, ctx, 0x08B4A9A0u, {at(kFromScene), at(kFromScene)}).f0;
    call_set(rt, ctx, 0x08B4A5E8u, {at(kVec48)}, {psp_mul(std::sqrt(scene_radius), kHalf)});

    const float clock = loadf(kVec48 + 4u); // `lwc1 f20, 0x4C(sp)` sits in the next call's delay slot
    const u32 handle = call_set(rt, ctx, 0x08B1ED60u, {self + 0xCu}).v0;
    const float speed = call_set(rt, ctx, 0x08B1EFF8u, {handle}).f0;
    const float advance = clock + psp_mul(speed, kFive);
    put_float(rt, at(kVec48 + 4u), advance);
    put_float(rt, command + 0x24u, loadf(kVec48));
    put_float(rt, command + 0x28u, advance);
    put_float(rt, command + 0x2Cu, loadf(kVec48 + 8u));

    // The three axes of the second matrix: the scene's up, then the two tilt limits.
    put_float(rt, at(kMatrix2 + 8u), kNineteenHundredths);
    put_float(rt, at(kMatrix2), 0.0f);
    put_float(rt, at(kMatrix2 + 4u), 0.0f);
    call_set(rt, ctx, 0x08B4BAA8u, {at(kMatrix3), at(kMatrix2)});
    put_float(rt, command + 0x30u, loadf(kMatrix2));
    put_float(rt, command + 0x34u, loadf(kMatrix2 + 4u));
    put_float(rt, command + 0x38u, loadf(kMatrix2 + 8u));
    put_float(rt, at(kMatrix2), kTenth);
    put_float(rt, at(kMatrix2 + 8u), 0.0f);
    put_float(rt, at(kMatrix2 + 4u), 0.0f);
    call_set(rt, ctx, 0x08B4BAA8u, {at(kMatrix3), at(kMatrix2)});
    put_float(rt, command + 0x3Cu, loadf(kMatrix2));
    put_float(rt, command + 0x40u, loadf(kMatrix2 + 4u));
    put_float(rt, command + 0x44u, loadf(kMatrix2 + 8u));

    put_float(rt, command + 8u, float_at(rt, element));
    put_float(rt, command + 0xCu, float_at(rt, element + 4u));
    const float element_z = float_at(rt, element + 8u);
    put_float(rt, command + 0x10u, element_z);
    const float clock_now = call_set(rt, ctx, 0x088A42A8u, {extra}).f0;

    // The clock, in units of ten million: the minutes digit, then the seconds pair.
    const s32 age = trunc_signed((clock_now - kTenMillion) / kTenMillion);
    u32 minutes;
    if (age > 0) {
        const u32 low = static_cast<u32>(age) & 0xFFu;
        minutes = 0x18u;
        if (age < 0x19) minutes = low;
    } else {
        minutes = 1u;
    }
    const s32 pair = trunc_signed(clock_now / kTenMillion);
    u32 square = 0x640u;
    u32 pair_digit = 0x28u;
    if (pair < 0x29) {
        const u32 product = static_cast<u32>(pair) * static_cast<u32>(pair);
        pair_digit = static_cast<u32>(static_cast<s32>(static_cast<std::int8_t>(pair)));  // `seb a0, v1`: the pair itself, not the product
        square = product;
    }
    put8(rt, params + 0x40u, minutes);
    put8(rt, params + 0x41u, pair_digit + 0x1Eu);

    put8(rt, params + 0x42u, 0x80u);
    const u32 handle2 = call_set(rt, ctx, 0x08B1ED60u, {self + 0xCu}).v0;
    const float speed2 = call_set(rt, ctx, 0x08B1EFF8u, {handle2}).f0;
    put_half(rt, params + 0x44u, trunc_unsigned(psp_mul(speed2, kThousand)) + 0x7D0u);
    put_half(rt, params + 0x46u, trunc_unsigned(std::fabs(psp_mul(duration, kThreePointSix))) + square);

    const u32 buffer_after = word(rt, self + 8u);
    const u32 used = word(rt, buffer_after + 0x404u);
    const u32 next = buffer_after + (used << 2);
    put(rt, buffer_after + 0x404u, used + hword(rt, next + 4u));
    ctx.gpr[2] = next;
}


} // namespace
} // namespace big_088F4C70
} // namespace gt::game

#define BIG088F4C70(address, name, kind) GT_DECOMP(address, gt::game::big_088F4C70::name, gt::ReturnKind::kind)
BIG088F4C70(0x088F4C70u, func_088F4C70, Word);
