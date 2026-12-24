// Structured rewrites of functions from 08A91AEC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A91AEC_zr458 {

using namespace gt::game::structured;

// `self` (a0) and `holder` (a1, points to an object): calls virtual +0x58 of *holder (assert 0x08CB2B50 when null), passes
// its 64-bit result with the method address to 0x08A8B098 to build a temporary holder in a stack slot, assigns that slot
// to self (0x08A76ABC), destroys the temporary; returns self.
void func_08AA2244(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 holder = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const Saved saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {31u, 0x18u}});
    const u32 object = word(rt, holder);
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB2B50u});
    const u32 table = word(rt, object);
    const u32 method = word(rt, table + 0x58u);
    give(ctx, table);  // an empty method hands this back as its result
    call_full(rt, ctx, method, {object, method});
    const u32 slot = frame.at(0u);
    const u32 low = given(ctx), high = given_high(ctx);
    call(rt, ctx, 0x08A8B098u, {slot, argument(ctx, 1), low, high});
    call(rt, ctx, 0x08A76ABCu, {self, slot});
    call(rt, ctx, 0x08A5B9ECu, {slot});
    give(ctx, self);
}

// Inserts `value` (a0) into the list header at `list` (a1): when a temporary of the value is not null, a second
// temporary (null fails through 0x08A5BB7C) is inserted recursively and released; then the value is pushed at the finish
// pointer (0x08C3548C reallocates when it is at the end) and its temporary is released.
void func_08AAE4E4(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = argument(ctx, 0);
    const u32 list = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const Saved saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {19u, 0x1Cu}, {20u, 0x20u}, {21u, 0x24u}, {31u, 0x28u}});
    const u32 first_slot = frame.at(0xCu);
    const u32 second_slot = frame.at(0x8u);
    const u32 third_slot = frame.at(0x4u);
    const u32 value_slot = frame.at(0x0u);

    call(rt, ctx, 0x08AAE358u, {first_slot, value});
    const u32 first = word(rt, first_slot);  // read before the release (its delay slot)
    call(rt, ctx, 0x08A5B9ECu, {first_slot});
    if (first != 0u) {
        call(rt, ctx, 0x08AAE358u, {second_slot, value});
        const u32 second = word(rt, second_slot);
        if (second == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB39A4u});
        call(rt, ctx, 0x08AAE4E4u, {second, list});
        call(rt, ctx, 0x08A5B9ECu, {second_slot});
    }

    put(rt, value_slot, value);
    call(rt, ctx, 0x08AAE20Cu, {third_slot, value_slot});

    const u32 finish = word(rt, list + 4u);
    const u32 end = word(rt, list + 8u);
    give(ctx, end);
    if (finish == end) {
        call(rt, ctx, 0x08C3548Cu, {list, finish, third_slot});
    } else {
        u32 next = finish;
        if (finish != 0u) {
            call(rt, ctx, 0x08AAE214u, {finish, third_slot, third_slot});
            next = word(rt, list + 4u);
        }
        put(rt, list + 4u, next + 4u);
    }
    call(rt, ctx, 0x08A5B9ECu, {third_slot});
}

// a0 = this, a1 = four floats (w, x, y, z): fills a 4x4 matrix with the four rows from 0x08B4A6A0, adds 1 to the diagonal,
// zeros the upper-right terms and the bottom row's first three, stores it at this + 0x40 and passes it to
// 0x08B4E994(this, this + 0x40, this + 0x80 + this[+0x1C0] * 80). Returns the last call's v0.
void func_08AD17C4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x60u);
    const Saved saved(rt, ctx, frame, {{16u, 0x40u}, {17u, 0x44u}, {18u, 0x48u}, {31u, 0x4Cu}});
    put_float(rt, frame.at(0x50u), float_argument(ctx, 8));  // the caller's f20
    const u32 matrix = self + 0x40u;
    const float w = float_at(rt, source);
    const float x = float_at(rt, source + 4u);
    const float y = float_at(rt, source + 8u);
    const float z = float_at(rt, source + 0xCu);
    put_float(rt, frame.at(0x34u), x);
    put_float(rt, frame.at(0x38u), y);
    put_float(rt, frame.at(0x3Cu), z);
    put_float(rt, frame.at(0x00u), w);
    put_float(rt, frame.at(0x04u), x);
    put_float(rt, frame.at(0x08u), y);
    put_float(rt, frame.at(0x0Cu), z);
    put_float(rt, frame.at(0x10u), w);
    put_float(rt, frame.at(0x14u), x);
    put_float(rt, frame.at(0x18u), y);
    put_float(rt, frame.at(0x1Cu), z);
    put_float(rt, frame.at(0x20u), w);
    put_float(rt, frame.at(0x24u), x);
    put_float(rt, frame.at(0x28u), y);
    put_float(rt, frame.at(0x2Cu), z);
    call_float(rt, ctx, 0x08B4A6A0u, {frame.at(0x00u)}, {psp_mul(w, -2.0f)});
    call_float(rt, ctx, 0x08B4A6A0u, {frame.at(0x10u)}, {psp_mul(float_at(rt, source + 4u), -2.0f)});
    call_float(rt, ctx, 0x08B4A6A0u, {frame.at(0x20u)}, {psp_mul(float_at(rt, source + 8u), -2.0f)});
    call_float(rt, ctx, 0x08B4A6A0u, {frame.at(0x30u)}, {psp_mul(float_at(rt, source + 0xCu), -2.0f)});
    const float m00 = float_at(rt, frame.at(0x00u)) + 1.0f;
    const float m11 = float_at(rt, frame.at(0x14u)) + 1.0f;
    const float m22 = float_at(rt, frame.at(0x28u)) + 1.0f;
    put_float(rt, matrix + 0x00u, m00);
    put_float(rt, matrix + 0x04u, float_at(rt, frame.at(0x04u)));
    put_float(rt, matrix + 0x08u, float_at(rt, frame.at(0x08u)));
    put_float(rt, matrix + 0x0Cu, 0.0f);
    put_float(rt, matrix + 0x10u, float_at(rt, frame.at(0x10u)));
    put_float(rt, matrix + 0x14u, m11);
    put_float(rt, matrix + 0x18u, float_at(rt, frame.at(0x18u)));
    put_float(rt, matrix + 0x1Cu, 0.0f);
    put_float(rt, matrix + 0x20u, float_at(rt, frame.at(0x20u)));
    put_float(rt, matrix + 0x24u, float_at(rt, frame.at(0x24u)));
    put_float(rt, matrix + 0x28u, m22);
    put_float(rt, matrix + 0x2Cu, 0.0f);
    put_float(rt, matrix + 0x30u, float_at(rt, frame.at(0x30u)));
    put_float(rt, matrix + 0x34u, float_at(rt, frame.at(0x34u)));
    put_float(rt, matrix + 0x38u, float_at(rt, frame.at(0x38u)));
    put_float(rt, matrix + 0x3Cu, 1.0f);
    put_float(rt, frame.at(0x00u), m00);
    put_float(rt, frame.at(0x14u), m11);
    put_float(rt, frame.at(0x28u), m22);
    put_float(rt, frame.at(0x3Cu), 1.0f);
    put(rt, frame.at(0x0Cu), 0u);
    put(rt, frame.at(0x1Cu), 0u);
    put(rt, frame.at(0x2Cu), 0u);
    const u32 index = word(rt, self + 0x1C0u);
    give(ctx, index * 64u);
    call(rt, ctx, 0x08B4E994u, {self, matrix, self + index * 80u + 0x80u});
}

// Takes self (a0) and three floats x, y, z: 0x08B847A8(self) gets (y / z, y, z), then 0x08AD77F0(self) runs with
// (x, sqrt(y * z), the first result), as the last thing the function does.
void func_08AD78C8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const float x = float_argument(ctx, 0);
    const float y = float_argument(ctx, 1);
    const float z = float_argument(ctx, 2);
    const float root = std::sqrt(psp_mul(y, z));
    float result = 0.0f;
    {
        GuestFrame frame(ctx, 0x20u);
        const Saved saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
        put_float(rt, frame.at(0x10u), float_argument(ctx, 8));  // the caller's f20 and f21
        put_float(rt, frame.at(0x14u), float_argument(ctx, 9));
        result = call_float(rt, ctx, 0x08B847A8u, {self}, {y / z, y, z});
    }
    call(rt, ctx, 0x08AD77F0u, {self}, {x, root, result});
}

} // namespace st_08A91AEC_zr458
} // namespace gt::game

GT_DECOMP(0x08AA2244u, gt::game::st_08A91AEC_zr458::func_08AA2244, gt::ReturnKind::Word);
GT_DECOMP(0x08AAE4E4u, gt::game::st_08A91AEC_zr458::func_08AAE4E4, gt::ReturnKind::Word);
GT_DECOMP(0x08AD17C4u, gt::game::st_08A91AEC_zr458::func_08AD17C4, gt::ReturnKind::Word);
GT_DECOMP(0x08AD78C8u, gt::game::st_08A91AEC_zr458::func_08AD78C8, gt::ReturnKind::Word);
