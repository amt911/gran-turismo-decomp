// Functions that share the helpers of this file.
#include "gt/functions/088F.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

GuestResult own_call_float(Game &game, u32 target, std::initializer_list<float> floats) {
    const GuestResult result = call_address(game, target, {}, floats);
    return result;
}

s32 trunc_w_s(float value) {
    if (!(value == value) || value >= 2147483648.0f) return 0x7FFFFFFF;
    if (value <= -2147483648.0f) return static_cast<s32>(0x80000000u);
    return static_cast<s32>(value);
}

} // namespace

// HSV (hue in degrees, saturation, value) to RGB.
GT_FUNCTION(0x088F7964u, func_088F7964, Void, (Game &game, u32 rgb, u32 hsv)) {
    const float saturation = float_at(game, hsv + 4u);
    const float value = float_at(game, hsv + 8u);
    const float hue = float_at(game, hsv);
    if (saturation == 0.0f) {
        put_float(game, rgb, value);
        put_float(game, rgb + 8u, value);
        put_float(game, rgb + 4u, value);
        return;
    }
    float sector = 0.0f;
    if (!(360.0f <= hue) && !(hue < 0.0f)) sector = hue / 60.0f;
    const s32 index = trunc_w_s(sector);
    const float low = hot::psp_mul(value, 1.0f - saturation);
    const float fraction = sector - static_cast<float>(index);
    const float falling = hot::psp_mul(value, 1.0f - hot::psp_mul(saturation, fraction));
    const float rising = hot::psp_mul(value, 1.0f - hot::psp_mul(saturation, 1.0f - fraction));
    switch (static_cast<u32>(index)) {
    case 0u:
        put_float(game, rgb + 8u, low);
        put_float(game, rgb, value);
        put_float(game, rgb + 4u, rising);
        break;
    case 1u:
        put_float(game, rgb + 8u, low);
        put_float(game, rgb, falling);
        put_float(game, rgb + 4u, value);
        break;
    case 2u:
        put_float(game, rgb + 8u, rising);
        put_float(game, rgb, low);
        put_float(game, rgb + 4u, value);
        break;
    case 3u:
        put_float(game, rgb + 8u, value);
        put_float(game, rgb, low);
        put_float(game, rgb + 4u, falling);
        break;
    case 4u:
        put_float(game, rgb + 8u, value);
        put_float(game, rgb, rising);
        put_float(game, rgb + 4u, low);
        break;
    default:
        put_float(game, rgb + 8u, falling);
        put_float(game, rgb, value);
        put_float(game, rgb + 4u, low);
        break;
    }
}

// Quaternion (x, y, z, w) to three Euler angles.
GT_FUNCTION(0x08C52548u, func_08C52548, Void, (Game &game, u32 quaternion, u32 first, u32 second, u32 third)) {
    Frame frame(game, 0x30u);
    const float w = float_at(game, quaternion + 0xCu);
    const float y = float_at(game, quaternion + 4u);
    const float x = float_at(game, quaternion);
    const float z = float_at(game, quaternion + 8u);
    const float yw = hot::psp_mul(y, w);
    float sine = hot::psp_mul(x, z) + yw;
    sine = sine + sine;
    const float xx = hot::psp_mul(x, x);
    const float xw = hot::psp_mul(x, w);
    const float xy = hot::psp_mul(x, y);
    const float yz = hot::psp_mul(y, z);
    const float yy = hot::psp_mul(y, y);
    const float zz = hot::psp_mul(z, z);
    const float zw = hot::psp_mul(z, w);
    const float angle = own_call_float(game, 0x08C5250Cu, {sine}).f0;
    put_float(game, second, angle);
    const float cosine = own_call_float(game, 0x08B499B8u, {angle}).f0;
    const float difference = xy - zw;
    const float from_yy = 0.5f - yy;
    const float from_zz = 0.5f - zz;
    const float numerator = -difference;
    const float denominator = from_yy - zz;
    if (cosine != 0.0f) {
        const float result = own_call_float(game, 0x08B4A430u, {numerator, denominator}).f0;
        const float other = yz - xw;
        const float other_base = 0.5f - xx;
        put_float(game, third, result);
        const float last = own_call_float(game, 0x08B4A430u, {-other, other_base - yy}).f0;
        put_float(game, first, last);
    } else {
        const float sum = xw + yz;
        const float base = from_zz - xx;
        put_float(game, third, 0.0f);
        const float last = own_call_float(game, 0x08B4A430u, {sum, base}).f0;
        put_float(game, first, last);
    }
}

} // namespace gt::game
