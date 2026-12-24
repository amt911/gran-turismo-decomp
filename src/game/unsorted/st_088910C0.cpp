// Structured rewrites of functions from 088910C0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088910C0 {

using namespace gt::game::structured;

// Calls 0x08890288(a0+8, word at a0, word at a0+4) inside a 0x10-byte frame and returns its result.
void func_088910C0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 low = word(rt, self);
    const u32 high = word(rt, self + 4u);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08890288u, {self + 8u, low, high});
}

// When 0x08891568 accepts (a0, a1), configures the sub-object at (*a0)+0x14: 0x08891D60(sub, 1),
// 0x08891D28(sub, a1 & 0xFF), then tail-calls 0x08891984(sub) after closing the frame.
void func_08891E08(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 flag = argument(ctx, 1) & 0xFFu;
    {
        GuestFrame frame(ctx, 0x10u);
        if (call(rt, ctx, 0x08891568u, {self, argument(ctx, 1)}) == 0u) return;
        const u32 object = word(rt, self);
        call(rt, ctx, 0x08891D60u, {object + 0x14u, 1u});
        call(rt, ctx, 0x08891D28u, {word(rt, self) + 0x14u, flag});
        give(ctx, word(rt, self) + 0x14u);
    }
    tail_call(ctx, 0x08891984u, {given(ctx)});
}

// a0 = self. If word +0 is set: reads the entries of the object at +0x94 into a stack array, hands each with its two companions
// to 0x08896040, notifies the object (virtual +0x1C), sets byte +0xA0 and returns 1; else returns 0.
void func_08891F04(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x40u);
    if (word(rt, self) == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 count = call(rt, ctx, 0x088F8BACu, {word(rt, self + 0x94u), 0u, 0u});
    const u32 stream = self + 8u;
    call(rt, ctx, 0x0888F53Cu, {stream, word(rt, self), word(rt, self + 4u)});
    const u32 last = u8_at(rt, self + 0x10u) != 0u ? 0u : 0xFFFFFFFFu;
    call(rt, ctx, 0x0888FBF8u,
         {stream, word(rt, self + 0x8Cu), word(rt, self + 0x90u), word(rt, self + 0x94u), word(rt, self + 0x98u),
          word(rt, self + 0x9Cu), count, last});
    GuestFrame array(ctx, (count * 4u + 0x1Eu) & ~0xFu);  // variable-size stack array, released on return
    const u32 entries = array.at(0u);
    call(rt, ctx, 0x088F8BACu, {word(rt, self + 0x94u), entries, count});
    if (signed_of(count) > 0) {
        u32 index = 0u;
        do {
            const u32 entry = word(rt, entries + index * 4u);
            const u32 first = call(rt, ctx, 0x08890C5Cu, {stream, index});
            const u32 second = call(rt, ctx, 0x08890B20u, {stream, index});
            call(rt, ctx, 0x08896040u, {entry, first, second});
            ++index;
        } while (index != count);
    }
    const u32 object = word(rt, self + 0x94u);
    call_virtual(rt, ctx, object, 0x1Cu, {object});
    put8(rt, self + 0xA0u, 1u);
    call(rt, ctx, 0x088910B8u, {self + 0x14u});
    give(ctx, 1u);
}

// Destructor: stores vtable 0x08CC20A8, releases the objects at +0x38 and +0x30 through their slot +4 and clears both slots,
// calls 0x088F897C(self) and tail-calls 0x08B64654(self).
void func_0889844C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CC20A8u);
        const u32 first = word(rt, self + 0x38u);
        if (first != 0u) call_virtual(rt, ctx, first, 4u, {first});
        put(rt, self + 0x38u, 0u);
        const u32 second = word(rt, self + 0x30u);
        if (second != 0u) call_virtual(rt, ctx, second, 4u, {second});
        put(rt, self + 0x30u, 0u);
        call(rt, ctx, 0x088F897Cu, {self});
    }
    tail_call(ctx, 0x08B64654u, {self});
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

} // namespace st_088910C0
} // namespace gt::game

GT_DECOMP(0x088910C0u, gt::game::st_088910C0::func_088910C0, gt::ReturnKind::Word);
GT_DECOMP(0x08891E08u, gt::game::st_088910C0::func_08891E08, gt::ReturnKind::Word);
GT_DECOMP(0x08891F04u, gt::game::st_088910C0::func_08891F04, gt::ReturnKind::Word);
GT_DECOMP(0x0889844Cu, gt::game::st_088910C0::func_0889844C, gt::ReturnKind::Word);
GT_DECOMP(0x0889B0B0u, gt::game::st_088910C0::func_0889B0B0, gt::ReturnKind::Word);
