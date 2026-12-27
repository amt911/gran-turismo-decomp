// Functions that share the helpers of this file.
#include "gt/types/088F.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/0895.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/game/typed.hpp"

#include <bit>
#include <cmath>

namespace gt::game {

using namespace structured;

namespace {

void put_half(Runtime &rt, u32 address, u32 value) {
    put16(rt, address, value);
}

u32 trunc_unsigned(float value) {
    constexpr float kTwoTo31 = std::bit_cast<float>(0x4F000000u);
    if (value >= kTwoTo31) return static_cast<u32>(gt::trunc_word(value - kTwoTo31)) | 0x80000000u;
    return static_cast<u32>(gt::trunc_word(value));
}

} // namespace

GT_FUNCTION(0x088F4C70u, func_088F4C70, Void, (Game &game, Ptr<Object_088F4AB8> a0, Ptr<Car> a1, Ptr<Object_088A4218> a2, Ptr<Object_088AA698> a3)) {
    constexpr u32 kAnswer = 0x6Cu;
    constexpr u32 kFromScene = 0x18u;
    constexpr u32 kVec24 = 0x24u;
    constexpr u32 kVec30 = 0x30u;
    constexpr u32 kMatrix1 = 0x7Cu;
    constexpr u32 kRefAxis = 0x3Cu;
    constexpr float kThreePointSix = std::bit_cast<float>(0x40666666u);
    constexpr u32 kScratchIn = 0x60u;
    constexpr u32 kScratchOut = 0x54u;
    constexpr u32 kVec48 = 0x48u;
    constexpr u32 kMatrix2 = 0x8Cu;
    constexpr float kMinusNineteenHundredths = std::bit_cast<float>(0xBD4CCCCDu);
    constexpr float kNineteenHundredths = std::bit_cast<float>(0x3D4CCCCDu);
    constexpr float kThousand = std::bit_cast<float>(0x447A0000u);
    constexpr u32 kMatrix3 = 0x9Cu;
    constexpr float kHalf = std::bit_cast<float>(0x3F000000u);
    constexpr float kTiny = std::bit_cast<float>(0x3E84816Fu);
    constexpr float kFive = std::bit_cast<float>(0x40A00000u);
    constexpr float kTenth = std::bit_cast<float>(0x3DCCCCCDu);
    constexpr float kTenMillion = std::bit_cast<float>(0x4B189680u);
    const Ptr<Object_088F4AB8> self = a0;     // s5
    const Ptr<Car> scene = a1;    // s0
    const Ptr<Object_088A4218> extra = a2;    // a2: the selector handed to func_088A4264 / 429C / 42A8
    const Ptr<Object_088AA698> list = a3;     // a3: handed to func_088AA6D8
    Frame frame(game, 0x110u);
    const auto at = [&](u32 offset) { return frame.at(offset); };
    const auto loadf = [&](u32 offset) { return float_at(game, at(offset)); };
    const auto storef = [&](u32 offset, float value) { put_float(game, at(offset), value); };

    if (self->f10 == 3u) {
         // v0 holds 3: the word the compare was against
        return;
    }

    // func_08955334 answers the length; func_089551E0 fills three floats at +0x6C, copied to kFromScene.
    const float duration = func_08955334(game, scene); // f24
    func_089551E0(game, scene, at(kAnswer));
    storef(kFromScene, loadf(kAnswer));
    storef(kFromScene + 4u, loadf(kAnswer + 4u));
    storef(kFromScene + 8u, loadf(kAnswer + 8u));

    // Nine getters, each told $f12 = 0; the answers fill kVec24 / kVec30 and the first matrix's angles.
    const float r1 = func_08956184(game, scene, 0.0f);
    const float r2 = func_08956098(game, scene, 0.0f);
    const float r3 = func_0895601C(game, scene, 0.0f);
    const float r4 = func_08955FB0(game, scene, 0.0f);
    const float r5 = func_08955F44(game, scene, 0.0f);
    const float r6 = func_08955ED8(game, scene, 0.0f);
    const float r7 = func_08956200(game, scene, 0.0f);
    const float r8 = func_089562D0(game, scene, 0.0f);
    const float r9 = func_08956268(game, scene, 0.0f);
    storef(kVec24, r1);
    storef(kVec24 + 4u, r2);
    storef(kVec24 + 8u, r3);
    storef(kVec30, r4);
    storef(kVec30 + 4u, r5);
    storef(kVec30 + 8u, r6);
    func_08B4CBDC(game, at(kMatrix1), r7, r8, -r9);
    put(game, at(kRefAxis), 0u);
    put_float(game, at(kRefAxis + 4u), 1.0f);
    put(game, at(kRefAxis + 8u), 0u);
    func_08B4BAA8(game, at(kMatrix1), at(kRefAxis));

    const Ptr<Object_088F4C70_entries> entries = func_088AA6D8(game, list);
    const u32 items = entries->f30; // s3
    if (static_cast<s32>(items) > 0) {
        const float reach = std::fabs(hot::psp_mul(duration, kThreePointSix)); // f23
        const Ptr<Object_08B1ED60> self_plus_c = address_of(self->fC);
        for (u32 index = 0; index != items;) {
            const Ptr<Vector4> item = entries->f34 + (index << 4);
            if (static_cast<s32>(bits(item->w)) >= 3) {
                ++index;
                continue;
            }
            storef(kScratchIn + 8u, item->z);
            storef(kScratchIn, item->x);
            storef(kScratchIn + 4u, item->y);
            func_08B4BAA8(game, at(kMatrix1), at(kScratchIn));
            func_08B4AA34(game, at(kScratchIn), at(kScratchIn), at(kVec24));
            storef(kScratchOut, loadf(kScratchIn));
            storef(kScratchOut + 4u, loadf(kScratchIn + 4u));
            storef(kScratchOut + 8u, loadf(kScratchIn + 8u));
            func_08B4AA68(game, at(kScratchOut), at(kScratchOut), at(kVec30));
            const float side = func_08B4A9A0(game, at(kRefAxis), at(kScratchOut));
            if (!(side < 0.0f)) {
                ++index;
                continue;
            }
            // Only the entries the view sees get a command; the write offset must leave 0x13 words of room.
            const Ptr<Object_088F4C70_buffer> buffer = self->f8;
            const u32 offset = buffer->f404;
            if (static_cast<u32>(offset + 0x13u) >= 0x101u) {
                ++index;
                continue;
            }
            const u32 command = buffer + (offset << 2);
            const u32 params = command + 8u;
            buffer->f4[offset] = 0x13u;
            if (params == 0u) {
                ++index;
                continue;
            }
            put(game, at(kVec48), 0u);
            put_float(game, at(kVec48 + 4u), 1.0f);
            put(game, at(kVec48 + 8u), 0u);
            func_08B4FE74(game, at(kMatrix2), at(kScratchIn), at(kVec48));
            func_08B4BAA8(game, at(kMatrix2), at(kScratchIn));
            // func_08BB9130 jitters the height and the depth by up to 0.05 either way.
            const float base_x = loadf(kScratchIn);
            const float delta_x = func_08BB9130(game, self_plus_c, kMinusNineteenHundredths, kNineteenHundredths);
            storef(kScratchIn, base_x + delta_x);
            const float base_z = loadf(kScratchIn + 8u);
            const float delta_z = func_08BB9130(game, self_plus_c, kMinusNineteenHundredths, kNineteenHundredths);
            storef(kScratchIn + 8u, base_z + delta_z);
            func_08B4F71C(game, at(kMatrix2));
            func_08B4BAA8(game, at(kMatrix2), at(kScratchIn));

            buffer->f8[offset] = loadf(kScratchIn);
            put_float(game, params + 4u, loadf(kScratchIn + 4u));
            put_float(game, params + 8u, loadf(kScratchIn + 8u));
            buffer->f10[offset + 1u] = loadf(kRefAxis);
            buffer->f18[offset] = loadf(kRefAxis + 4u);
            buffer->f18[offset + 1u] = loadf(kRefAxis + 8u);
            const float drop = func_08B4A9A0(game, at(kRefAxis), at(kVec30));
            buffer->f20[offset] = -drop;
            buffer->f20[offset + 1u] = loadf(kFromScene);
            buffer->f28[offset] = loadf(kFromScene + 4u);
            buffer->f28[offset + 1u] = loadf(kFromScene + 8u);
            buffer->f30[offset] = 0.0f;
            buffer->f30[offset + 1u] = 0.0f;
            buffer->f38[offset] = 0.0f;
            buffer->f38[offset + 1u] = 0.0f;
            buffer->f40[offset] = 0.0f;
            buffer->f40[offset + 1u] = 0.0f;
            put8(game, params + 0x42u, 0x80u);
            put8(game, params + 0x41u, 0x1Eu);
            const u32 handle = func_08B1ED60(game, self_plus_c);
            const float rate = func_08B1EFF8(game, handle);
            put8(game, params + 0x40u, 1u);
            put_half(game, params + 0x44u, trunc_unsigned(hot::psp_mul(rate, kThousand)) + 0x708u);
            put_half(game, params + 0x46u, trunc_unsigned(reach));
            const Ptr<Object_088F4C70_buffer> buffer_after = self->f8;
            const u32 used = buffer_after->f404;
            const u32 next = buffer_after + (used << 2);
            buffer_after->f404 = used + u16_at(game, next + 4u);
            ++index;
        }
    }

    // The second entry: func_088A4264 answers the element, whose position and clock go with it.
    const Ptr<Vector3> element = func_088A4264(game, extra);
    if (element == 0u) {
        return;
    }
    const Ptr<Object_088F4C70_buffer> buffer = self->f8;
    const u32 offset = buffer->f404;
    if (static_cast<u32>(offset + 0x13u) >= 0x101u) {
        return;
    }
    const u32 command = buffer + (offset << 2);
    buffer->f4[offset] = 0x13u;
    if (command == (0u - 8u)) {
        return;
    }
    const u32 params = command + 8u;

    buffer->f10[offset + 1u] = loadf(kRefAxis);
    buffer->f18[offset] = loadf(kRefAxis + 4u);
    buffer->f18[offset + 1u] = loadf(kRefAxis + 8u);
    const float tilt = func_08B4A9A0(game, at(kRefAxis), at(kVec30));
    buffer->f20[offset] = -tilt;
    const Ptr<Vector3> answer = func_088A429C(game, extra);
    storef(kScratchOut, answer->x);
    storef(kScratchOut + 4u, answer->y);
    storef(kScratchOut + 8u, answer->z);
    const float dot = func_08B4A9A0(game, at(kScratchOut), at(kFromScene));
    const float radius = dot + dot; // `add.s f12, f0, f0`
    storef(0x00u, loadf(kScratchOut));
    storef(0x04u, loadf(kScratchOut + 4u));
    storef(0x08u, loadf(kScratchOut + 8u));
    func_08B4A5E8(game, at(0x00u), radius);
    storef(0x0Cu, loadf(0x00u));
    storef(0x10u, loadf(0x04u));
    storef(0x14u, loadf(0x08u));
    func_08B4AA68(game, at(0x0Cu), at(0x0Cu), at(kFromScene));
    put_float(game, at(kVec48 + 4u), -loadf(0x10u));
    put_float(game, at(kVec48), -loadf(0x0Cu));
    put_float(game, at(kVec48 + 8u), -loadf(0x14u));
    put(game, at(kScratchIn), 0u);
    put_float(game, at(kScratchIn + 4u), 1.0f);
    put(game, at(kScratchIn + 8u), 0u);
    func_08B4FE74(game, at(kMatrix3), at(kScratchOut), at(kScratchIn));
    func_08B4BAA8(game, at(kMatrix3), at(kVec48));
    // The lean: |(x, z)| against half the depth decides how far the entry tips.
    float lean = loadf(kVec48 + 4u);
    const float height = loadf(kVec48);
    if (lean < 0.0f) {
        lean = -lean;
        put_float(game, at(kVec48 + 4u), lean);
    }
    const float spread = std::sqrt(hot::psp_mul(height, height) + hot::psp_mul(loadf(kVec48 + 8u), loadf(kVec48 + 8u)));
    const float limit = hot::psp_mul(lean, kHalf);
    put_float(game, at(kVec48 + 4u), limit);
    if (spread < limit) put_float(game, at(kVec48 + 4u), spread);
    const float length1 = std::sqrt(func_08B4A720(game, at(kVec48)));
    func_08B4A5E8(game, at(kVec48), 1.0f / length1);
    const float raised = loadf(kVec48 + 4u) + kTiny;
    put_float(game, at(kVec48 + 4u), raised);
    const float length2 = std::sqrt(func_08B4A720(game, at(kVec48)));
    func_08B4A5E8(game, at(kVec48), 1.0f / length2);
    func_08B4F71C(game, at(kMatrix3));
    func_08B4BAA8(game, at(kMatrix3), at(kVec48));
    const float scene_radius = func_08B4A9A0(game, at(kFromScene), at(kFromScene));
    func_08B4A5E8(game, at(kVec48), hot::psp_mul(std::sqrt(scene_radius), kHalf));

    const float clock = loadf(kVec48 + 4u); // `lwc1 f20, 0x4C(sp)` sits in the next call's delay slot
    const u32 handle = func_08B1ED60(game, address_of(self->fC));
    const float speed = func_08B1EFF8(game, handle);
    const float advance = clock + hot::psp_mul(speed, kFive);
    put_float(game, at(kVec48 + 4u), advance);
    buffer->f20[offset + 1u] = loadf(kVec48);
    buffer->f28[offset] = advance;
    buffer->f28[offset + 1u] = loadf(kVec48 + 8u);

    // The three axes of the second matrix: the scene's up, then the two tilt limits.
    put_float(game, at(kMatrix2 + 8u), kNineteenHundredths);
    put_float(game, at(kMatrix2), 0.0f);
    put_float(game, at(kMatrix2 + 4u), 0.0f);
    func_08B4BAA8(game, at(kMatrix3), at(kMatrix2));
    buffer->f30[offset] = loadf(kMatrix2);
    buffer->f30[offset + 1u] = loadf(kMatrix2 + 4u);
    buffer->f38[offset] = loadf(kMatrix2 + 8u);
    put_float(game, at(kMatrix2), kTenth);
    put_float(game, at(kMatrix2 + 8u), 0.0f);
    put_float(game, at(kMatrix2 + 4u), 0.0f);
    func_08B4BAA8(game, at(kMatrix3), at(kMatrix2));
    buffer->f38[offset + 1u] = loadf(kMatrix2);
    buffer->f40[offset] = loadf(kMatrix2 + 4u);
    buffer->f40[offset + 1u] = loadf(kMatrix2 + 8u);

    buffer->f8[offset] = element->x;
    buffer->f8[offset + 1u] = element->y;
    const float element_z = element->z;
    buffer->f10[offset] = element_z;
    const float clock_now = func_088A42A8(game, extra);

    // The clock, in units of ten million: the minutes digit, then the seconds pair_value.
    const s32 age = gt::trunc_word(((clock_now - kTenMillion) / kTenMillion));
    u32 minutes;
    if (age > 0) {
        const u32 low = static_cast<u32>(age) & 0xFFu;
        minutes = 0x18u;
        if (age < 0x19) minutes = low;
    } else {
        minutes = 1u;
    }
    const s32 pair_value = gt::trunc_word((clock_now / kTenMillion));
    u32 square = 0x640u;
    u32 pair_digit = 0x28u;
    if (pair_value < 0x29) {
        const u32 product = static_cast<u32>(pair_value) * static_cast<u32>(pair_value);
        pair_digit = static_cast<u32>(static_cast<s32>(static_cast<s8>(pair_value)));  // `seb a0, v1`: the pair_value itself, not the product
        square = product;
    }
    put8(game, params + 0x40u, minutes);
    put8(game, params + 0x41u, pair_digit + 0x1Eu);

    put8(game, params + 0x42u, 0x80u);
    const u32 handle2 = func_08B1ED60(game, address_of(self->fC));
    const float speed2 = func_08B1EFF8(game, handle2);
    put_half(game, params + 0x44u, trunc_unsigned(hot::psp_mul(speed2, kThousand)) + 0x7D0u);
    put_half(game, params + 0x46u, trunc_unsigned(std::fabs(hot::psp_mul(duration, kThreePointSix))) + square);

    const Ptr<Object_088F4C70_buffer> buffer_after = self->f8;
    const u32 used = buffer_after->f404;
    const u32 next = buffer_after + (used << 2);
    buffer_after->f404 = used + u16_at(game, next + 4u);
}

} // namespace gt::game
