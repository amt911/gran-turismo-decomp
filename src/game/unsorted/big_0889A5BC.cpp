// Big function 0x0889A5BC (a0 = the skin owner, a1 = the painter object): fills the 32-byte skin entries at
// owner + 0x8E0 from the painter's entries, each updated with the quaternion product of its reference transform.
// The frame (0xB0) holds the out-parameters the painter's methods and the quaternion helpers fill.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_0889A5BC {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

inline void take(AllegrexContext &ctx, const GuestResult &result) {
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}
// A guest call whose v0 / v1 / f0 stay in the context like the original's (a callee that sets no v0 hands the previous
// one on to the code after it, so ctx starts it with whatever the original's v0 was at the `jal`).
inline GuestResult call_result(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments,
                               std::initializer_list<float> float_arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, address, arguments, float_arguments);
    take(ctx, result);
    return result;
}
// The argument registers as the original sets them before the jal (a0-a3, t0-t3 in order); what the callee does not take
// keeps the caller's value.
inline void set_arguments(AllegrexContext &ctx, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
}
inline u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments) {
    set_arguments(ctx, arguments);
    return call_result(rt, ctx, address, arguments).v0;
}
// The same with f12-f15 as well.
inline GuestResult call_setf(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments,
                             std::initializer_list<float> float_arguments) {
    set_arguments(ctx, arguments);
    unsigned freg = 12u;
    for (const float argument : float_arguments) {
        if (freg <= 15u) ctx.fpr[freg++] = argument;
    }
    return call_result(rt, ctx, address, arguments, float_arguments);
}
// A `lw v1, 0(a0); lw v0, slot(v1); jalr v0` virtual call: v1 = the vtable, v0 = the slot's function before the call.
inline GuestResult call_virtual(Runtime &rt, AllegrexContext &ctx, u32 object, u32 offset, std::initializer_list<u32> arguments) {
    const u32 table = word(rt, object);
    const u32 function = word(rt, table + offset);
    ctx.gpr[3] = table;
    ctx.gpr[2] = function;
    set_arguments(ctx, arguments);
    return call_result(rt, ctx, function, arguments);
}
inline s32 signed_of(u32 value) { return static_cast<s32>(value); }
inline void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }

// FPU ops with the asm's operand order (fs first), NaN payload as the host's addss/subss/mulss (fz-08AFED50-6.cpp).
inline bool fpu_nan_operand_89A5BC(float a, float b, float &out) {
    if (std::isnan(a)) { out = std::bit_cast<float>(std::bit_cast<std::uint32_t>(a) | 0x00400000u); return true; }
    if (std::isnan(b)) { out = std::bit_cast<float>(std::bit_cast<std::uint32_t>(b) | 0x00400000u); return true; }
    return false;
}
inline float fadd_o(float a, float b) { float r; return fpu_nan_operand_89A5BC(a, b, r) ? r : a + b; }
inline float fsub_o(float a, float b) { float r; return fpu_nan_operand_89A5BC(a, b, r) ? r : a - b; }
inline float fmul_o(float a, float b) {
    if ((std::isinf(a) && b == 0.0f) || (std::isinf(b) && a == 0.0f)) return std::bit_cast<float>(0x7FC00000u);
    float r; return fpu_nan_operand_89A5BC(a, b, r) ? r : a * b;
}
void quaternion_product(Runtime &rt, u32 destination, u32 left, u32 right) {
    const float left_x = float_at(rt, left);
    const float left_y = float_at(rt, left + 4u);
    const float left_z = float_at(rt, left + 8u);
    const float left_w = float_at(rt, left + 0xCu);
    const float right_x = float_at(rt, right);
    const float right_y = float_at(rt, right + 4u);
    const float right_z = float_at(rt, right + 8u);
    const float right_w = float_at(rt, right + 0xCu);
    // The asm's order: every product first, then the sums (x = f2, y = f1, z = f0, w = f3).
    const float w0 = fmul_o(left_w, right_w);
    const float x0 = fmul_o(left_x, right_x);
    const float y0 = fmul_o(left_z, right_y);
    float x1 = fmul_o(left_z, right_x);
    const float x2 = fmul_o(left_x, right_z);
    float z1 = fmul_o(left_x, right_y);
    const float z2 = fmul_o(left_y, right_x);
    float y1 = fmul_o(left_y, right_z);
    x1 = fsub_o(x1, x2);
    const float x3 = fmul_o(left_x, right_w);
    const float y2 = fmul_o(left_y, right_y);
    y1 = fsub_o(y1, y0);
    const float y3 = fmul_o(left_y, right_w);
    const float w1 = fsub_o(w0, x0);
    const float z3 = fmul_o(left_z, right_w);
    z1 = fsub_o(z1, z2);
    const float x4 = fmul_o(left_w, right_x);
    const float y4 = fmul_o(left_w, right_y);
    const float w = fsub_o(w1, y2);
    const float y = fadd_o(fadd_o(y1, x3), x4);
    const float x = fadd_o(fadd_o(x1, y3), y4);
    const float z0 = fadd_o(z1, z3);
    const float z5 = fmul_o(left_z, right_z);
    const float z6 = fmul_o(left_w, right_z);
    const float z = fadd_o(z0, z6);
    const float result_w = fsub_o(w, z5);
    put_float(rt, destination + 0u, y);
    put_float(rt, destination + 0xCu, result_w);
    put_float(rt, destination + 4u, x);
    put_float(rt, destination + 8u, z);
}

} // namespace

void func_0889A5BC(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0xB0u);
    const u32 self = ctx.gpr[4];
    const u32 painter = ctx.gpr[5];
    const u32 list = self + 0x8E0u;
    put(rt, self + 0xB04u, painter);
    (void)call_virtual(rt, ctx, painter, 0x10u, {painter, frame.at(0x28u)});
    (void)call_virtual(rt, ctx, painter, 0x14u, {painter, frame.at(0x4Cu)});
    (void)call_setf(rt, ctx, 0x08B4B114u, {frame.at(0x4Cu), self + 0x460u},
                    {float_at(rt, frame.at(0x28u)), float_at(rt, frame.at(0x2Cu)), float_at(rt, frame.at(0x30u))});
    put8(rt, self + 0xB08u, 0u);
    const u32 limit = call_virtual(rt, ctx, painter, 0x100u, {painter}).v0;
    const u32 nested = word(rt, self + 0x20u);
    if (nested != 0u) {
        const u32 inner = word(rt, nested + 8u);
        if (inner != 0u) (void)call_set(rt, ctx, 0x08AF8FF0u, {word(rt, inner + 0x68u), limit});
    }
    const u32 first_node = word(rt, self + 0x30u);
    if (first_node != 0u) {
        if (signed_of(limit) < signed_of(call_set(rt, ctx, 0x08AF923Cu, {first_node}))) {
            const u32 inner = word(rt, self + 0x30u);
            (void)call_set(rt, ctx, 0x08AF8FF0u, {inner != 0u ? word(rt, inner + 0x68u) : 0u, limit});
        }
    }
    const u32 second_node = word(rt, self + 0x68u);
    if (second_node != 0u) {
        if (signed_of(limit) < signed_of(call_set(rt, ctx, 0x08AF923Cu, {second_node}))) {
            const u32 inner = word(rt, self + 0x68u);
            (void)call_set(rt, ctx, 0x08AF8FF0u, {inner != 0u ? word(rt, inner + 0x68u) : 0u, limit});
        }
    }
    const u32 entries = call_virtual(rt, ctx, painter, 0xF4u, {painter}).v0;
    const u32 begin = word(rt, list);
    const s32 count = (signed_of(word(rt, list + 4u) - begin)) >> 5;
    // std::min through pointers: both values are stored in the frame (sp+0xC, sp+8) and the smaller one read back.
    put(rt, frame.at(0xCu), entries);
    put(rt, frame.at(8u), static_cast<u32>(count));
    const u32 take = word(rt, count < signed_of(entries) ? frame.at(8u) : frame.at(0xCu));
    if (take == 0u) return;
    // The reference transform: func_08BAC1D0(frame + 0) answers a matrix, func_08BAC230 its first quaternion, whose x / y
    // / z are negated into frame +0x5C..0x64 (w is kept) and whose source floats are copied to frame +0x34..0x3C.
    put(rt, frame.at(0u), frame.at(0x4Cu));
    const u32 matrix = call_set(rt, ctx, 0x08BAC1D0u, {frame.at(0u)});
    const u32 source = call_set(rt, ctx, 0x08BAC230u, {matrix});
    put(rt, frame.at(4u), source);
    put_float(rt, frame.at(0x5Cu), -float_at(rt, source));
    put_float(rt, frame.at(0x60u), -float_at(rt, source + 4u));
    put_float(rt, frame.at(0x64u), -float_at(rt, source + 8u));
    put_float(rt, frame.at(0x68u), float_at(rt, source + 0xCu));
    put_float(rt, frame.at(0x34u), float_at(rt, frame.at(0x28u)));
    put_float(rt, frame.at(0x3Cu), float_at(rt, frame.at(0x30u)));
    put_float(rt, frame.at(0x38u), float_at(rt, frame.at(0x2Cu)));
    for (u32 index = 0u; index != take && signed_of(take) > 0; ++index) {
        const u32 entry = word(rt, list) + index * 32u;
        const GuestResult accepted = call_virtual(rt, ctx, painter, 0xF8u, {painter, index, entry, entry + 0x10u});
        put8(rt, entry + 0x1Cu, accepted.v0);
        if (accepted.v0 == 0u) continue;
        (void)call_set(rt, ctx, 0x08BAC1D8u, {entry});
        const u32 destination = ctx.gpr[2];
        const u32 handle = call_set(rt, ctx, 0x08BAC1E0u, {entry + 0x10u});
        const GuestResult oriented = call_result(rt, ctx, 0x08BAC270u, {handle, frame.at(0x34u)});
        put(rt, frame.at(0x18u), oriented.v0);
        put(rt, frame.at(0x1Cu), oriented.v1);
        put(rt, frame.at(0x70u), oriented.v0);
        put(rt, frame.at(0x74u), oriented.v1);  // the asm's `jal` delay slot
        const GuestResult placed = call_result(rt, ctx, 0x08BAC25Cu, {frame.at(0x5Cu), frame.at(0x18u)});
        put(rt, frame.at(0x20u), placed.v0);
        put(rt, frame.at(0x70u), placed.v0);
        put(rt, frame.at(0x74u), placed.v1);
        put(rt, frame.at(0x24u), placed.v1);
        const u32 high = word(rt, placed.v1 + 4u);  // the asm loads a2 before a1 (the delay slot)
        const u32 low = word(rt, placed.v1);
        (void)call_set(rt, ctx, 0x08BAC428u, {frame.at(0x40u), low, high});
        (void)call_set(rt, ctx, 0x08BAC284u, {handle, word(rt, frame.at(0x20u)), frame.at(0x40u)});
        const GuestResult product = call_result(rt, ctx, 0x08BAC248u, {frame.at(0x5Cu), destination});
        put(rt, frame.at(0x70u), product.v0);
        put(rt, frame.at(0x74u), product.v1);
        put(rt, frame.at(0x10u), product.v0);
        put(rt, frame.at(0x14u), product.v1);
        quaternion_product(rt, destination, product.v0, product.v1);
    }
    const u32 world = word(rt, self + 0x20u);
    const u32 closed = word(rt, list);
    (void)call_set(rt, ctx, 0x08AF61A4u, {world != 0u ? word(rt, world + 8u) : 0u, closed, closed, 0u, 0u});
}

} // namespace big_0889A5BC
} // namespace gt::game

GT_DECOMP(0x0889A5BCu, gt::game::big_0889A5BC::func_0889A5BC, gt::ReturnKind::Word);
