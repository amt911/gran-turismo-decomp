// Functions that share the helpers of this file.
#include "gt/functions/0887.hpp"
#include "gt/functions/088B.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// Clears the two holder slots of the object's records at +0xC and +0x14, releasing each holder; the last destroy is a tail jump.
GT_FUNCTION(0x088740A8u, func_088740A8, Void, (Game &game, u32 object)) {
    Frame frame(game, 0x10u);
    const u32 first_record = word(game, object + 0xCu);
    const u32 first_slot = first_record + (u8_at(game, first_record + 0x25u) << 3) + 0x10u;
    const u32 first_holder = word(game, first_slot + 8u);
    put(game, first_slot + 4u, 0u);
    put(game, first_slot + 8u, 0u);
    if (first_holder != 0u) release_block(game, first_holder);
    const u32 second_record = word(game, object + 0x14u);
    const u32 second_slot = second_record + (u8_at(game, second_record + 0x25u) << 3) + 0x10u;
    const u32 second_holder = word(game, second_slot + 8u);
    put(game, second_slot + 4u, 0u);
    put(game, second_slot + 8u, 0u);
    if (second_holder == 0u) return;
    if (!count_down(game, second_holder + 4u)) return;
    call_virtual(game, second_holder, 8u, {second_holder});
    if (!count_down(game, second_holder + 8u)) return;
    frame.close();
    call_virtual(game, second_holder, 0xCu, {second_holder});
}

// 0x088BE83C (a0 = the object, f12 = a, f13 = b): s0 = word(object + 0x24) is the state record and the rig is
// word(object + 8). The radius is float(rig + 0x6C4), or when 0x088B1A0C(word(object)) is 2 or 3 the 0x08B49D7C of
// x^2 + z^2 with the floats at rig + 0x6CC / +0x6D0. 0x088BB914(radius, a - float(0x08CE304C), 0.75, b) is stored at
// record + 0x28; byte(record + 0x12) in 3/4, or else byte(record + 0xA5) in 2/3 or 9 or 4, keeps f1 = a while any
// other value makes it a + 0x40B1C71D. When that value is 0 and f1 < radius, record + 0x2C becomes 1.0, or
// 0x088BCE94(object, a) when byte(word(object + 0x14) + 1) is not 0. A record + 0x28 that is neither 1.0 nor 0.0
// sets the halfword at record + 0x38 to 12. v0 / v1 / f0-f2 stay as the asm leaves them.
GT_FUNCTION(0x088BE83Cu, func_088BE83C, Void, (Game &game, u32 object, float a, float b)) {
    Frame frame(game, 0x20u);
    const u32 record = word(game, object + 0x24u);
    const u32 kind = func_088B1A0C(game, word(game, object));
    float radius;
    if (kind - 2u < 2u) {
        const u32 rig = word(game, object + 0x8u);
        const float z = float_at(game, rig + 0x6D0u);
        const float x = float_at(game, rig + 0x6CCu);
        const float z_squared = psp_mul(z, z);
        const float x_squared = psp_mul(x, x);
        radius = func_08B49D7C(game, x_squared + z_squared);
    } else {
        radius = float_at(game, word(game, object + 0x8u) + 0x6C4u);
    }
    const float value = func_088BB914(game, radius, a - float_at(game, 0x08CE304Cu), 0.75f, b);
    const u32 tag = u8_at(game, record + 0x12u);
    const bool short_tag = tag - 3u < 2u;
    put_float(game, record + 0x28u, value);
    float threshold = a;
    if (!short_tag) {
        const u32 mode = u8_at(game, record + 0xA5u);
        if (mode - 2u >= 2u && mode != 9u && mode != 4u) {
            threshold = a + float_of(0x40B1C71Du);
        }
    }
    if (value != 0.0f || !(threshold < radius)) {
        threshold = float_at(game, record + 0x28u);
    } else {
        const u32 flags = word(game, object + 0x14u);
        if (u8_at(game, flags + 0x1u) == 0u) {
            put_float(game, record + 0x2Cu, 1.0f);
        } else {
            put_float(game, record + 0x2Cu, func_088BCE94(game, object, a));
        }
        threshold = float_at(game, record + 0x28u);
    }
    if (!(threshold == 1.0f) && !(threshold == 0.0f)) put16(game, record + 0x38u, 12u);
}

} // namespace gt::game
