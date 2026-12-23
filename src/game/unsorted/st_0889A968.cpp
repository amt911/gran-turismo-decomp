// Structured rewrites of functions from 0889A968 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0889A968 {

using namespace gt::game::structured;

// Applies a source's texture and colour words to the draw state this->field_0: 08899E34 gates it, then 08899AB0 sets the texture,
// +0x74 gets source+44, 0889A5BC(x) runs, and by the flags the texture words (+0xB74 / +0xB84) and colour words (+0xB68, b at +0xB70) are set.
void func_0889A968(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const u32 x = argument(ctx, 2);
    const u32 b = argument(ctx, 3) & 0xFFu;
    const u32 use_texture = argument(ctx, 4) & 0xFFu;
    const u32 set_texture = argument(ctx, 5) & 0xFFu;
    const u32 set_colour = argument(ctx, 6) & 0xFFu;
    GuestFrame frame(ctx, 0x20u);
    if (call(rt, ctx, 0x08899E34u, {self}) == 0u) return;
    call(rt, ctx, 0x08899AB0u, {word(rt, self), word(rt, source + 0x20u)});
    put(rt, word(rt, self) + 0x74u, word(rt, source + 0x2Cu));
    call(rt, ctx, 0x0889A5BCu, {word(rt, self), x});
    if (use_texture != 0u && set_texture != 0u) {
        call(rt, ctx, 0x08AF1DC8u, {word(rt, source + 4u), word(rt, self) + 0xB74u, 0x800u});
        put(rt, word(rt, self) + 0xB84u, word(rt, source + 0xCu));
    } else {
        put(rt, word(rt, self) + 0xB84u, 0u);
    }
    if (set_colour == 0u) return;
    call(rt, ctx, 0x08AF1DC8u, {word(rt, source + 4u), word(rt, self) + 0xB68u, 0x10u});
    put8(rt, word(rt, self) + 0xB70u, b);
    if (use_texture != 0u) return;
    tail_call(ctx, 0x08AF1DC8u, {word(rt, source + 0xCu), word(rt, self) + 0xB68u, 8u});
}

// Builds a frame from an origin and two points: first axis = normalize(origin - first), third = normalize((second - origin) - first),
// then 088996D8 computes this[0x10] = cross(third, first); translation = origin, w = 1.
void func_0889B0B0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 origin = argument(ctx, 1);
    const u32 first_point = argument(ctx, 2);
    const u32 second_point = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    const float one = 1.0f;
    const float ox = float_at(rt, origin), oy = float_at(rt, origin + 4u), oz = float_at(rt, origin + 8u);
    const float ax = float_at(rt, first_point) - ox;
    const float ay = float_at(rt, first_point + 4u) - oy;
    const float az = float_at(rt, first_point + 8u) - oz;
    const float bx = float_at(rt, second_point) - ox;
    const float by = float_at(rt, second_point + 4u) - oy;
    const float bz = float_at(rt, second_point + 8u) - oz;
    put_float(rt, frame.at(0u), bx);
    put_float(rt, frame.at(4u), by);
    put_float(rt, frame.at(8u), bz);
    const float scale = one / std::sqrt(psp_mul(ax, ax) + psp_mul(ay, ay) + psp_mul(az, az));
    put_float(rt, self, psp_mul(ax, scale));
    put_float(rt, self + 4u, psp_mul(ay, scale));
    put_float(rt, self + 8u, psp_mul(az, scale));
    const u32 third = self + 0x20u;
    call(rt, ctx, 0x088996D8u, {third, self, frame.at(0u)});
    const float tx = float_at(rt, third), ty = float_at(rt, third + 4u), tz = float_at(rt, third + 8u);
    const float tscale = one / std::sqrt(psp_mul(tx, tx) + psp_mul(ty, ty) + psp_mul(tz, tz));
    put_float(rt, third, psp_mul(tx, tscale));
    put_float(rt, third + 4u, psp_mul(ty, tscale));
    put_float(rt, third + 8u, psp_mul(tz, tscale));
    call(rt, ctx, 0x088996D8u, {self + 0x10u, third, self});
    put(rt, self + 0xCu, 0u);
    put(rt, self + 0x1Cu, 0u);
    put(rt, self + 0x2Cu, 0u);
    put_float(rt, self + 0x30u, float_at(rt, origin));
    put_float(rt, self + 0x34u, float_at(rt, origin + 4u));
    put_float(rt, self + 0x38u, float_at(rt, origin + 8u));
    put_float(rt, self + 0x3Cu, one);
}

// Creates an object (0xBA0 bytes, configured with block_a, block_b, tables and shared pointers) into *out; host->vtable[0x104] gives a
// name owner, 088A0DD4 formats names into the 0x20-byte buffer, and by flag the host's 0x104 / 0xFC slots add the sub-objects to host.
void func_0889C2C0(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 host = argument(ctx, 1);
    const u32 block_a = argument(ctx, 2);
    const u32 block_b = argument(ctx, 3);
    const u32 flag = argument(ctx, 4) & 0xFFu;
    const u32 user = argument(ctx, 5);
    GuestFrame frame(ctx, 0x80u);
    const u32 buffer = frame.at(0x24u);
    const u32 object = call(rt, ctx, 0x08B62344u, {0xBA0u});
    call(rt, ctx, 0x08BACF7Cu, {object, block_a, block_b});
    put(rt, out, object);
    const u32 control = call(rt, ctx, 0x08B62344u, {0x10u});
    put(rt, control + 4u, 1u);
    put(rt, control, 0x08CC23B8u);
    put(rt, control + 8u, 1u);
    put(rt, control + 0xCu, object);
    put(rt, out + 4u, control);
    call(rt, ctx, 0x08B8E380u, {out + 4u, object, object});
    const u32 name_owner = call_virtual(rt, ctx, host, 0x104u, {host});
    put(rt, frame.at(0x1Cu), word(rt, out));
    put(rt, frame.at(0x20u), word(rt, out + 4u));
    retain_block(rt, ctx, word(rt, out + 4u));
    call(rt, ctx, 0x088A0DD4u, {flag == 0u ? 4u : 5u, 0u, name_owner, buffer, 0x20u});
    call(rt, ctx, 0x0890A188u, {word(rt, out) + 0x20u, block_a, buffer, 0x08CA08BCu, 0u, user, frame.at(0x1Cu)});
    release_block(rt, ctx, word(rt, frame.at(0x20u)));
    put(rt, frame.at(0x14u), word(rt, out));
    put(rt, frame.at(0x18u), word(rt, out + 4u));
    retain_block(rt, ctx, word(rt, out + 4u));
    call(rt, ctx, 0x088A0DD4u, {flag == 0u ? 6u : 7u, 0u, name_owner, buffer, 0x20u});
    call(rt, ctx, 0x0890A78Cu, {word(rt, out) + 0x28u, block_a, buffer, 0u, user, frame.at(0x14u)});
    release_block(rt, ctx, word(rt, frame.at(0x18u)));
    call(rt, ctx, 0x088A0DD4u, {0xAu, 0u, name_owner, buffer, 0x20u});
    put(rt, frame.at(0xCu), 0u);
    put(rt, frame.at(0x10u), 0u);
    call(rt, ctx, 0x08BAC9ECu, {word(rt, out) + 0x58u, block_a, buffer, 0x08CA08C4u, user, 0x08BAC228u, 0x10u, frame.at(0xCu)});
    release_block(rt, ctx, word(rt, frame.at(0x10u)));
    if (call_virtual(rt, ctx, host, 0xFCu, {host}) == 0u) return;
    put(rt, frame.at(4u), word(rt, out));
    put(rt, frame.at(8u), word(rt, out + 4u));
    retain_block(rt, ctx, word(rt, out + 4u));
    call(rt, ctx, 0x088A0DD4u, {3u, 0u, name_owner, buffer, 0x20u});
    call(rt, ctx, 0x0890A78Cu, {word(rt, out) + 0x60u, block_b, buffer, 0u, user, frame.at(4u)});
    release_block(rt, ctx, word(rt, frame.at(8u)));
}

} // namespace st_0889A968
} // namespace gt::game

GT_DECOMP(0x0889A968u, gt::game::st_0889A968::func_0889A968, gt::ReturnKind::Void);
GT_DECOMP(0x0889B0B0u, gt::game::st_0889A968::func_0889B0B0, gt::ReturnKind::Word);
GT_DECOMP(0x0889C2C0u, gt::game::st_0889A968::func_0889C2C0, gt::ReturnKind::Word);
