// Structured rewrites of functions from 0889BAB0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0889BAB0 {

using namespace gt::game::structured;

// Draws the car model self+4 for a scene: checks the car's 0xB04 object (0x08899B38 and its 0x48 virtual), sets up
// lights and colours, draws the shadow, the body (0x0889B810) and the reflection or fog pass, then restores the state
// and releases the light. Returns the last call's v0 (or the light flag word).
void func_0889BAB0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 scene = argument(ctx, 1);
    GuestFrame frame(ctx, 0x180u);
    const u32 car_data = word(rt, self + 4u);
    const u32 view = word(rt, car_data + 0xB04u);
    give(ctx, car_data);
    if (call(rt, ctx, 0x08899B38u, {view}) == 0u) return;
    const u32 body_owner = word(rt, word(rt, self + 4u) + 0x20u);
    give(ctx, body_owner);  // also what the next two exits leave
    if (body_owner == 0u) return;
    const u32 body = word(rt, body_owner + 8u);
    if (body == 0u) return;
    const u32 list = word(rt, body + 0x68u);
    if (list == 0u) return;
    const u32 view1 = word(rt, word(rt, self + 4u) + 0xB04u);
    const u32 measure = word(rt, word(rt, view1) + 0x48u);
    give(ctx, measure);
    if (call_float(rt, ctx, measure, {view1}) <= 0.0f) return;
    const u32 view2 = word(rt, word(rt, self + 4u) + 0xB04u);
    if (call_float(rt, ctx, word(rt, word(rt, view2) + 0x48u), {view2}) < 0.9f)
        call(rt, ctx, 0x08899BE4u);
    const u32 transform = frame.at(0x28u);
    call_virtual(rt, ctx, self, 0x10u, {self, transform});
    const bool lit = call(rt, ctx, 0x08AF27C0u, {scene}) != 0u;
    const u32 light = call(rt, ctx, 0x08AF27C0u, {scene});
    put(rt, frame.at(0x130u), 0u);
    const u32 view3 = word(rt, word(rt, self + 4u) + 0xB04u);
    const GuestResult tint = call_full(rt, ctx, word(rt, word(rt, view3) + 0x4Cu), {view3});
    const u32 colour = frame.at(0x70u);
    const u32 white = frame.at(0x88u);
    put(rt, frame.at(0x20u), tint.v0);
    put(rt, frame.at(0x120u), tint.v0);
    put(rt, frame.at(0x24u), tint.v1);
    put(rt, frame.at(0x124u), tint.v1);
    put_float(rt, frame.at(0x14u), 0.0f);
    put_float(rt, frame.at(0x1Cu), 0.0f);
    put_float(rt, frame.at(0x18u), 0.0f);
    put_float(rt, frame.at(0x10u), 1.0f);
    call(rt, ctx, 0x08BAC0D0u, {colour, frame.at(0x1Cu), frame.at(0x18u), frame.at(0x14u), frame.at(0x10u)});
    for (u32 offset = 0u; offset < 0x10u; offset += 4u) put_float(rt, frame.at(offset), 1.0f);
    call(rt, ctx, 0x08BAC0D0u, {white, frame.at(0xCu), frame.at(8u), frame.at(4u), frame.at(0u)});
    const float tint_level = float_at(rt, frame.at(0x20u));
    const u32 light_object = frame.at(0x40u);
    put_float(rt, frame.at(0x84u), 1.0f);
    put(rt, light_object, 0x08CC23D0u);
    put(rt, light_object + 8u, word(rt, frame.at(0x24u)));
    put(rt, light_object + 0xCu, colour);
    put_float(rt, frame.at(0x80u), 1.0f);
    put(rt, light_object + 4u, word(rt, frame.at(0x20u)));
    if (light != 0u) {
        put(rt, frame.at(0x130u), 1u);
        call_virtual(rt, ctx, light, 8u, {light, scene, light_object});
    }
    const u32 projection = frame.at(0x98u);
    put(rt, light_object, 0x08CC23E0u);
    call(rt, ctx, 0x08B56790u, {1u, projection, 0u, 0u});
    const u32 plane = frame.at(0x50u);
    const u32 view4 = word(rt, word(rt, self + 4u) + 0xB04u);
    call_virtual(rt, ctx, view4, 0x20u, {view4, plane});
    const u32 point = frame.at(0x34u);
    put_float(rt, point + 8u, float_at(rt, frame.at(0x30u)));
    put_float(rt, point, float_at(rt, transform));
    put_float(rt, point + 4u,
              -((psp_mul(float_at(rt, plane), float_at(rt, transform)) +
                 psp_mul(float_at(rt, plane + 8u), float_at(rt, frame.at(0x30u)))) +
                float_at(rt, plane + 0xCu)) /
                  float_at(rt, plane + 4u));
    const float depth = call_float(rt, ctx, 0x08AF52E4u, {plane, point, projection});
    const u32 matrix = frame.at(0xD8u);
    if (0.0f < depth && float_at(rt, plane + 4u) != 0.0f) {
        call_float(rt, ctx, 0x08B5894Cu, {}, {psp_mul(-depth, float_at(rt, 0x08CE2FE4u))});
        if (tint_level != 0.0f) {
            call(rt, ctx, 0x08B569A0u);
            call_float(rt, ctx, 0x08B56364u, {}, {0.0f, float_of(0x3C23D70Au), 0.0f});
            const u32 flat = frame.at(0x60u);
            call(rt, ctx, 0x08B55140u, {0x65u, 0xDu, flat});
            call(rt, ctx, 0x08AF5394u, {matrix, flat, plane});
            call(rt, ctx, 0x08B566BCu, {matrix});
            call(rt, ctx, 0x08B566BCu, {word(rt, self + 4u) + 0x460u});
            call_float(rt, ctx, 0x08B52E00u, {},
                       {float_at(rt, colour), float_at(rt, colour + 4u), float_at(rt, colour + 8u),
                        float_at(rt, colour + 0xCu)});
            call(rt, ctx, 0x08AFA170u, {word(rt, list), 1u, list, 0u});
            call(rt, ctx, 0x08B56940u);
        }
        call(rt, ctx, 0x08B569A0u);
        call_float(rt, ctx, 0x08B56364u, {}, {0.0f, float_of(0x3C23D70Au), 0.0f});
        for (u32 offset = 0u; offset < 0x40u; offset += 4u) put(rt, matrix + offset, word(rt, 0x08CDD0C0u + offset));
        const float height = float_at(rt, plane + 4u);
        put_float(rt, frame.at(0x10Cu), -float_at(rt, plane + 0xCu) / height);
        put_float(rt, frame.at(0xDCu), -float_at(rt, plane) / height);
        put_float(rt, frame.at(0xFCu), -float_at(rt, plane + 8u) / height);
        call(rt, ctx, 0x08B566BCu, {matrix});
        call(rt, ctx, 0x08B566BCu, {word(rt, self + 4u) + 0x460u});
        const u32 view5 = word(rt, word(rt, self + 4u) + 0xB04u);
        const float fade = call_float(rt, ctx, word(rt, word(rt, view5) + 0xECu), {view5});
        call_float(rt, ctx, 0x08B52E00u, {},
                   {float_at(rt, colour), float_at(rt, colour + 4u), float_at(rt, colour + 8u),
                    fade * float_at(rt, frame.at(0x84u))});
        call(rt, ctx, 0x08AFA170u, {word(rt, list), 2u, list, 0u});
        call_float(rt, ctx, 0x08B52E00u, {},
                   {float_at(rt, white), float_at(rt, white + 4u), float_at(rt, white + 8u),
                    float_at(rt, white + 0xCu)});
        call(rt, ctx, 0x0889B810u, {word(rt, self + 4u), 1u});
        call_float(rt, ctx, 0x08B52E00u, {}, {1.0f, 1.0f, 1.0f, 1.0f});
        call(rt, ctx, 0x08B56940u);
        call_float(rt, ctx, 0x08B5894Cu, {}, {0.0f});
    }
    call(rt, ctx, 0x08B569A0u);
    call(rt, ctx, 0x08B566BCu, {word(rt, self + 4u) + 0x460u});
    bool foggy = true;
    if (call(rt, ctx, 0x08AF2924u, {scene}) == 0u) {
        const u32 target = word(rt, self + 4u);
        const float distance = call_float(rt, ctx, 0x08AF2B64u, {scene});
        foggy = call(rt, ctx, 0x0889A19Cu, {target, 1u}, {distance}) != 0u;
    }
    const u32 car = word(rt, self + 4u);
    call(rt, ctx, 0x0889B394u, {car, word(rt, car + 0xB04u)});
    if (lit)
        call_float(rt, ctx, 0x08B52DDCu, {},
                   {float_at(rt, frame.at(0x80u)), float_at(rt, frame.at(0x80u)), float_at(rt, frame.at(0x80u)),
                    1.0f});
    const u32 wheels = word(rt, word(rt, self + 4u) + 0x58u);
    const u32 flags = wheels != 0u ? word(rt, wheels + 0x10u) : 0u;
    put8(rt, word(rt, self + 4u) + 0x149u, 1u);
    put8(rt, word(rt, self + 4u) + 0x21Du, 1u);
    put8(rt, word(rt, self + 4u) + 0x2F1u, 1u);
    put8(rt, word(rt, self + 4u) + 0x3C5u, 1u);
    if (u8_at(rt, self + 8u) != 0u && word(rt, word(rt, self + 4u) + 0x68u) != 0u) {
        call(rt, ctx, 0x08B56A00u, {1u});
        call(rt, ctx, 0x08B569A0u);
        call_float(rt, ctx, 0x08AF4B4Cu, {projection}, {0.1f, 100.0f});
        call(rt, ctx, 0x08B568DCu, {projection});
        call(rt, ctx, 0x08B56A00u, {0u});
        call_float(rt, ctx, 0x08B58960u, {}, {0.0f, float_of(0x3C23D70Au)});
        call(rt, ctx, 0x08AFA170u, {word(rt, word(rt, self + 4u) + 0x68u), 0u, list, 0u});
        call_float(rt, ctx, 0x08B5A838u, {}, {1.0f, 1.0f, 1.0f, 1.0f});
        call(rt, ctx, 0x08B55AACu, {3u, 1u});
        call(rt, ctx, 0x08B55AACu, {4u, 1u});
        call(rt, ctx, 0x08B55AACu, {5u, 1u});
        call(rt, ctx, 0x08B55AACu, {6u, 1u});
        call(rt, ctx, 0x08B55AACu, {0u, 0u});
        call(rt, ctx, 0x08B55AACu, {8u, 0u});
        call(rt, ctx, 0x08B55AACu, {9u, 0u});
        const u32 texture = call(rt, ctx, 0x08B58E1Cu);
        call(rt, ctx, 0x08B55AF8u, {0u, texture, 1u, 0x200u});
        call(rt, ctx, 0x08B55924u, {0u, 0x200u, 0x200u});
        call_float(rt, ctx, 0x08B55820u, {}, {float_of(0x3D72FC95u), float_of(0xBD651EB8u)});
        for (u32 pass = 0u; pass < 2u; ++pass) {
            call_float(rt, ctx, 0x08B557E0u, {},
                       {pass == 0u ? float_of(0x3E9E0000u) : float_of(0x3F210000u), float_of(0x3CE51EB8u)});
            call(rt, ctx, 0x08AFA170u, {word(rt, word(rt, self + 4u) + 0x68u), pass + 3u, list, 0u});
        }
        if (flags != 0u && (u16_at(rt, flags) & 0x40u) != 0u)
            call(rt, ctx, 0x0889A3C0u, {word(rt, self + 4u)});
        call_float(rt, ctx, 0x08B58960u, {}, {0.0f, 1.0f});
        call(rt, ctx, 0x08B56A00u, {1u});
        call(rt, ctx, 0x08B56940u);
        call(rt, ctx, 0x08B56A00u, {0u});
    } else {
        call(rt, ctx, 0x08AFA170u, {word(rt, list), foggy ? 5u : 0u, list, 0u});
        call(rt, ctx, 0x0889A3C0u, {word(rt, self + 4u)});
        call_float(rt, ctx, 0x08B52E00u, {},
                   {float_at(rt, white), float_at(rt, white + 4u), float_at(rt, white + 8u),
                    float_at(rt, white + 0xCu)});
        call(rt, ctx, 0x0889B810u, {word(rt, self + 4u), 0u});
    }
    call(rt, ctx, 0x08B56940u);
    if (lit) call_float(rt, ctx, 0x08B52DDCu, {}, {1.0f, 1.0f, 1.0f, 1.0f});
    call(rt, ctx, 0x08AF7DE8u, {0u});
    call(rt, ctx, 0x08B54FB8u, {0x71u});
    const u32 release = word(rt, frame.at(0x130u));
    give(ctx, release);
    if (release != 0u) call_virtual(rt, ctx, light, 0xCu, {light, scene});
}

} // namespace st_0889BAB0
} // namespace gt::game

GT_DECOMP(0x0889BAB0u, gt::game::st_0889BAB0::func_0889BAB0, gt::ReturnKind::Word);
