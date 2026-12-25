// Structured rewrites of functions from 088FB274 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088FB274_r3222 {

using namespace gt::game::structured;

namespace {

// Float operations with an explicit NaN priority: of two NaN operands the first argument's payload is quieted.
static bool nan_operand_r3222(float a, float b, float &out) {
    if (a != a) { out = float_of(bits_of(a) | 0x00400000u); return true; }
    if (b != b) { out = float_of(bits_of(b) | 0x00400000u); return true; }
    return false;
}
static float add_r3222(float a, float b) {
    float out;
    return nan_operand_r3222(a, b, out) ? out : a + b;
}
static float sub_r3222(float a, float b) {
    float out;
    return nan_operand_r3222(a, b, out) ? out : a - b;
}
static float mul_r3222(float a, float b) {
    float out;
    return nan_operand_r3222(a, b, out) ? out : psp_mul(a, b);
}
static float div_r3222(float a, float b) {
    float out;
    return nan_operand_r3222(a, b, out) ? out : a / b;
}

} // namespace

// Evaluates a quadratic Bezier at t: a0 is the 3-float output, a1 / a2 the control-point triples, a3 the index used
// for the two control points the parameter is compared against and f12 the parameter. f0..f2 and f12 are left as the asm leaves them.
void func_088FB274(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    const u32 index = argument(ctx, 3) << 2;
    give(ctx, index + first);
    const float at_first = float_at(rt, index + first);
    const float at_second = float_at(rt, index + second);
    const float t = div_r3222(sub_r3222(float_argument(ctx, 0), at_first), at_second);
    const float slope0 = float_at(rt, second);
    const float base0 = float_at(rt, first);
    const float product0 = mul_r3222(t, slope0);
    put_float(rt, out, add_r3222(product0, base0));
    const float slope1 = float_at(rt, second + 4u);
    const float base1 = float_at(rt, first + 4u);
    const float product1 = mul_r3222(t, slope1);
    put_float(rt, out + 4u, add_r3222(product1, base1));
    const float slope2 = float_at(rt, second + 8u);
    const float base2 = float_at(rt, first + 8u);
    const float product2 = mul_r3222(t, slope2);
    put_float(rt, out + 8u, add_r3222(base2, product2));
}

// Weighted sum of squares over count (byte at a0 + 0x149D) floats: sum of weight[i] * (x[i]^2 + y[i]^2), x = a1, y = a2,
// weight = a3. Returns (f13 - sum) * f12 + sum, with the products kept as the asm orders them.
void func_089424EC(Runtime &rt, AllegrexContext &ctx) {
    const u32 count = u8_at(rt, argument(ctx, 0) + 0x149Du);
    const u32 xs = argument(ctx, 1), ys = argument(ctx, 2), weights = argument(ctx, 3);
    const float scale = float_argument(ctx, 0), target = float_argument(ctx, 1);
    float sum = 0.0f;
    if (signed_of(count) > 0) {
        for (u32 index = 0u; index != count; ++index) {
            const float x = float_at(rt, xs + index * 4u);
            const float y = float_at(rt, ys + index * 4u);
            const float weight = float_at(rt, weights + index * 4u);
            const float x_squared = mul_r3222(x, x);
            const float y_squared = mul_r3222(y, y);
            const float distance = add_r3222(x_squared, y_squared);
            const float product = mul_r3222(distance, weight);
            sum = add_r3222(product, sum);
        }
    }
    const float difference = sub_r3222(target, sum);
    const float scaled = mul_r3222(difference, scale);
    give_float(ctx, add_r3222(sum, scaled));
}

// Rebuilds the container at this+0x28 (a {begin, end} pair at +0x14/+0x18, closed and one larger) into a scratch vector,
// installs this+0x1C as its first word and hands it to the virtual slot 0xCC of the object at this+0x24; returns 1.
// Returns 1 early when the virtual slot 0x10C of *this or this+0x24 is zero.
void func_0899CB44(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x50u);
    const u32 table = word(rt, self);
    const u32 method = word(rt, table + 0x10Cu);
    give_pair(ctx, method, table);
    const GuestResult accepted = call_full(rt, ctx, method, {self, argument(ctx, 1), argument(ctx, 2), argument(ctx, 3)});
    if (accepted.v0 == 0u) {
        give(ctx, 1u);
        return;
    }
    if (word(rt, self + 0x24u) == 0u) {
        give(ctx, 1u);
        return;
    }
    u32 passed = accepted.a1;
    const u32 source = self + 0x28u;
    const u32 container = word(rt, source);
    if (container == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA483Cu, passed});
    const u32 elements_begin = word(rt, container + 0x14u);
    const u32 elements_end = word(rt, container + 0x18u);
    const s32 elements = signed_of(elements_end - elements_begin) >> 2;
    const u32 count = static_cast<u32>(elements) + 1u;
    const u32 bytes = count * 4u;

    const u32 name = frame.at(4u);
    const u32 begin_slot = frame.at(0x14u);
    const u32 end_slot = frame.at(0x18u);
    const u32 capacity_slot = frame.at(0x1Cu);
    put(rt, begin_slot, 0u);
    put(rt, end_slot, 0u);
    put(rt, capacity_slot, 0u);
    const GuestResult allocation = call_full(rt, ctx, 0x08A5BC20u, {bytes, 4u});
    const u32 block = allocation.v0;
    put(rt, capacity_slot, block + bytes);
    put(rt, begin_slot, block);
    put(rt, end_slot, block);
    call(rt, ctx, 0x08A76AA0u, {name, allocation.a1});
    passed = call_full(rt, ctx, 0x08B85AF4u, {block, count, name, frame.at(1u)}).a1;
    call(rt, ctx, 0x08A5B9ECu, {name, passed});

    const u32 begin = word(rt, begin_slot);
    const u32 head = frame.at(0xCu);
    const u32 head_source = frame.at(8u);
    const u32 value = word(rt, self + 0x1Cu);
    put(rt, end_slot, bytes + begin);
    put(rt, head_source, value);
    call(rt, ctx, 0x08A76AACu, {head, head_source});
    passed = word(rt, head);
    if (begin != head) passed = call_full(rt, ctx, 0x08A5BAD8u, {begin, passed}).a1;
    passed = call_full(rt, ctx, 0x08A5B9ECu, {head, passed}).a1;

    for (u32 index = 0u; index < static_cast<u32>(elements); ++index) {
        const u32 current = word(rt, source);
        const u32 to = word(rt, begin_slot) + (index + 1u) * 4u;
        const u32 from = index * 4u + word(rt, current + 0x14u);
        passed = from;
        if (to != from) passed = call_full(rt, ctx, 0x08A5BAD8u, {to, word(rt, from)}).a1;
    }

    const u32 array = frame.at(0x10u);
    passed = call_full(rt, ctx, 0x08A76AA0u, {array, passed}).a1;
    const u32 target = word(rt, self + 0x24u);
    if (target == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA47D4u, passed});
    const u32 target_table = word(rt, target);
    const u32 first = word(rt, begin_slot);
    const u32 last = word(rt, end_slot);
    const u32 target_method = word(rt, target_table + 0xCCu);
    give_pair(ctx, target_table, first);
    passed = call_full(rt, ctx, target_method,
                       {target, array, static_cast<u32>(signed_of(last - first) >> 2), first}).a1;
    call(rt, ctx, 0x08A5B9ECu, {array, passed});
    const u32 destroy_begin = word(rt, begin_slot);
    const u32 destroy_end = word(rt, end_slot);
    call(rt, ctx, 0x08B856B0u, {destroy_begin, destroy_end, frame.at(0u)});

    const u32 storage = word(rt, begin_slot);
    const s32 capacity = signed_of(word(rt, capacity_slot) - storage) >> 2;
    if (storage != 0u) call(rt, ctx, 0x08A5BC54u, {storage, static_cast<u32>(capacity) * 4u, 4u});
    give(ctx, 1u);
}

} // namespace st_088FB274_r3222
} // namespace gt::game

GT_DECOMP(0x088FB274u, gt::game::st_088FB274_r3222::func_088FB274, gt::ReturnKind::Word);
GT_DECOMP(0x089424ECu, gt::game::st_088FB274_r3222::func_089424EC, gt::ReturnKind::Float);
GT_DECOMP(0x0899CB44u, gt::game::st_088FB274_r3222::func_0899CB44, gt::ReturnKind::Word);
