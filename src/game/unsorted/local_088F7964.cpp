// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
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
GT_FUNCTION(0x088F7964u, convert_hsv_to_rgb, Void, (Game &game, Ptr<Vector3> rgb, Ptr<Vector3> hsv)) {
    const float saturation = hsv->y;
    const float value = hsv->z;
    const float hue = hsv->x;
    if (saturation == 0.0f) {
        rgb->x = value;
        rgb->z = value;
        rgb->y = value;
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
        rgb->z = low;
        rgb->x = value;
        rgb->y = rising;
        break;
    case 1u:
        rgb->z = low;
        rgb->x = falling;
        rgb->y = value;
        break;
    case 2u:
        rgb->z = rising;
        rgb->x = low;
        rgb->y = value;
        break;
    case 3u:
        rgb->z = value;
        rgb->x = low;
        rgb->y = falling;
        break;
    case 4u:
        rgb->z = value;
        rgb->x = rising;
        rgb->y = low;
        break;
    default:
        rgb->z = falling;
        rgb->x = value;
        rgb->y = low;
        break;
    }
}

// Quaternion (x, y, z, w) to three Euler angles.
GT_FUNCTION(0x08C52548u, convert_quaternion_to_euler_xyz, Void, (Game &game, Ptr<Vector4> quaternion, Ptr<float> first, Ptr<float> second, Ptr<float> third)) {
    GT_FRAME(0x30u);
    const float w = quaternion->w;
    const float y = quaternion->y;
    const float x = quaternion->x;
    const float z = quaternion->z;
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
    *second = angle;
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
        *third = result;
        const float last = own_call_float(game, 0x08B4A430u, {-other, other_base - yy}).f0;
        *first = last;
    } else {
        const float sum = xw + yz;
        const float base = from_zz - xx;
        *third = 0.0f;
        const float last = own_call_float(game, 0x08B4A430u, {sum, base}).f0;
        *first = last;
    }
}

} // namespace gt::game
