// Functions that share the helpers of this file.
#include "gt/functions/088C.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

s32 trunc_w_s(float value) {
    if (value < -2147483648.0f) return static_cast<s32>(0x80000000u);  // Allegrex saturates both ways
    if (!(value < 2147483648.0f)) return 0x7FFFFFFF;
    return static_cast<s32>(value);
}

u32 sprite_colour(float raw, float limit) {
    float value = 255.0f;
    if (raw < limit) {
        const float unit = hot::psp_mul(raw, 0.125f);
        if (unit < 0.0f) {
            value = 0.0f;
        } else if (!(1.0f < unit)) {
            value = hot::psp_mul(unit, 255.0f);
        }
    }
    u32 bits;
    if (value >= 2147483648.0f) {
        bits = static_cast<u32>(trunc_w_s(value - 2147483648.0f)) | 0x80000000u;
    } else {
        bits = static_cast<u32>(trunc_w_s(value));
    }
    return bits < 0x100u ? (bits << 24) | 0x00FFFFFFu : 0xFFFFFFFFu;
}

} // namespace

// 0x088C7948 (a0 ignored, a1 = four vertices, a2 = flag): the sprite quad with alpha from raw / 8, the second vertex variant
// when the low byte of a2 is set.
GT_FUNCTION(0x088C7948u, func_088C7948, Void, (Game &game, u32, u32 vertices, u32 a2)) {
    const u32 flag = a2 & 0xFFu;
    Frame frame(game, 0x90u);
    put_float(game, vertices + 0xCu, 1.0f);
    func_08B5A668(game, 0u, frame.at(0u), vertices, 0u, 0u);
    func_08B5A668(game, 1u, frame.at(0x10u), frame.at(0u), 0u, 0u);
    const u32 colour = sprite_colour(float_at(game, frame.at(0x18u)), 8.0f);
    const u32 out = func_08B550E0(game, 0x60u);
    func_08B56A00(game, 0u);
    const u32 projected = frame.at(0x20u);
    for (u32 index = 0u; index != 4u; ++index) {
        put_float(game, vertices + index * 0x10u + 0xCu, 1.0f);
        func_08B5A7F0(game, projected + index * 0x10u, vertices + index * 0x10u);
    }
    // Four 0x18-byte vertices (u, v, colour, x, y, z). `out` may be any address, so loads and stores keep the original order.
    const auto copy = [&](u32 to, u32 from) { put(game, out + to, word(game, frame.at(from))); };
    put(game, out + 0x8u, colour);
    if (flag == 0u) {
        put_float(game, out, 1.0f);
        put_float(game, out + 0x4u, 1.0f);
        copy(0xCu, 0x20u);
        copy(0x10u, 0x24u);
        const u32 z0 = word(game, frame.at(0x28u));
        put(game, out + 0x18u, 0u);
        put(game, out + 0x14u, z0);
        put_float(game, out + 0x1Cu, 1.0f);
        put(game, out + 0x20u, colour);
        copy(0x24u, 0x30u);
        copy(0x28u, 0x34u);
        const u32 z1 = word(game, frame.at(0x38u));
        put_float(game, out + 0x30u, 1.0f);
        put(game, out + 0x2Cu, z1);
        put(game, out + 0x34u, 0u);
        put(game, out + 0x38u, colour);
        copy(0x3Cu, 0x50u);
        copy(0x40u, 0x54u);
        const u32 z2 = word(game, frame.at(0x58u));
        put(game, out + 0x50u, colour);
        put(game, out + 0x44u, z2);
        put(game, out + 0x48u, 0u);
    } else {
        put(game, out, 0u);
        put_float(game, out + 0x4u, 1.0f);
        copy(0xCu, 0x20u);
        copy(0x10u, 0x24u);
        const u32 z0 = word(game, frame.at(0x28u));
        put_float(game, out + 0x18u, 1.0f);
        put(game, out + 0x14u, z0);
        put_float(game, out + 0x1Cu, 1.0f);
        put(game, out + 0x20u, colour);
        copy(0x24u, 0x30u);
        copy(0x28u, 0x34u);
        const u32 z1 = word(game, frame.at(0x38u));
        put(game, out + 0x30u, 0u);
        put(game, out + 0x2Cu, z1);
        put(game, out + 0x34u, 0u);
        put(game, out + 0x38u, colour);
        copy(0x3Cu, 0x50u);
        copy(0x40u, 0x54u);
        const u32 z2 = word(game, frame.at(0x58u));
        put_float(game, out + 0x48u, 1.0f);
        put(game, out + 0x44u, z2);
        put(game, out + 0x50u, colour);
    }
    put(game, out + 0x4Cu, 0u);
    copy(0x54u, 0x40u);
    copy(0x58u, 0x44u);
    copy(0x5Cu, 0x48u);
    func_08B569A0(game);
    func_08B56510(game);
    func_08B555F8(game, out);
    func_08B556A0(game, 0u, 0u, 0x103u, 0u, 3u, 0x103u);
    func_08B55588(game, 4u, 4u);
    func_08B56940(game);
}

} // namespace gt::game
