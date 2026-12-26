// Hot batch 105: functions of GT's graphics library region (0x08B40000-0x08B70000) the routes reach, written by hand from
// `tools.disasm`; role words describe access shapes, none is a game name. VFPU state the original leaves is left too
// (include/gt/vfpu.hpp; the harness compares the VFPU since #258).
//
// Every call passes the argument registers the original sets before the jal (`call_set`); the delay slot of a `jal`
// runs before the call; v0 is set as the original leaves it on every path; frames that callees read are reproduced
// (`GuestFrame`, offsets as in the original), the dead stack is not.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "gt/vfpu.hpp"
#include "guest_call.hpp"

#include <algorithm>
#include <array>
#include <bit>
#include <cmath>
#include <cstdint>

namespace gt::game {
namespace hot_batch_105 {
namespace {

using namespace gt::game::hot;

inline void take(psprecomp::AllegrexContext &ctx, const GuestResult &result) {
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}
// A guest call whose results stay in the registers like the original's: v0 / v1 / f0 of the callee are what the next instruction sees, and a callee that sets
// no v0 hands the previous one on to the code after it (the caller's own v0 is what call_guest starts the callee with).
inline GuestResult call_keep(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address, std::initializer_list<std::uint32_t> arguments,
                             std::initializer_list<float> float_arguments) {
    const GuestResult result = call_guest(rt, ctx, address, arguments, float_arguments);
    take(ctx, result);
    return result;
}
inline std::uint32_t call_keep(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address, std::initializer_list<std::uint32_t> arguments) {
    return call_keep(rt, ctx, address, arguments, {}).v0;
}
// The value `lui` leaves for an address built by a relocated lui/addiu (or lui/load/store) pair: the high half, rounded up when the low half is negative.
inline constexpr std::uint32_t lui_of(std::uint32_t address) { return (address + 0x8000u) & 0xFFFF0000u; }
// A guest call with the argument registers set like the original sets them before the jal (a0-a3, t0-t3 in order): what the callee does not take stays as the caller had it.
inline std::uint32_t call_set(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address, std::initializer_list<std::uint32_t> arguments) {
    unsigned reg = 4u;
    for (const std::uint32_t argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, address, arguments);
}




// ---- functions ----





// func_08B5A838(f12..f15 = r, g, b, a): the colour clamped to [0, 1], scaled by 255, rounded and packed into bytes
// (vsat0, vfim 255, vscl, vf2in 23, vi2uc), stored as the word at 0x08D6D0C4.
void func_08B5A838(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    ctx.gpr[2] = std::bit_cast<std::uint32_t>(ctx.fpr[12]);
    ctx.gpr[3] = std::bit_cast<std::uint32_t>(ctx.fpr[13]);
    ctx.gpr[4] = std::bit_cast<std::uint32_t>(ctx.fpr[14]);
    ctx.gpr[5] = std::bit_cast<std::uint32_t>(ctx.fpr[15]);
    gt::vfpu::move_to(ctx, ctx.gpr[2], 0x01u);
    gt::vfpu::move_to(ctx, ctx.gpr[3], 0x21u);
    gt::vfpu::move_to(ctx, ctx.gpr[4], 0x41u);
    gt::vfpu::move_to(ctx, ctx.gpr[5], 0x61u);
    ctx.gpr[2] = lui_of(0x08D6D0C4u);
    gt::vfpu::unary(ctx, 4u, 0u, 1u, 4u);                  // vsat0.q C000, C010
    gt::vfpu::load_half(ctx, 1u, 0x5BF8u);                 // vfim.s S010, 255
    gt::vfpu::scale(ctx, 0u, 0u, 1u, 4u);                  // vscl.q C000, C000, S010
    gt::vfpu::float_to_int(ctx, 16u, 0u, 0u, 23u, 4u);     // vf2in.q C000, C000, 23
    gt::vfpu::pack_ints(ctx, 0u, 0u, 0u, 4u);              // vi2uc.q S000, C000
    gt::vfpu::store_scalar(rt, ctx, 0u, 0x08D6D0C4u);
}

// The current matrix of the state block's stack: the word at +0xFE0 + 4 x (the index at +0xFF0). v0 / v1 / a2 keep
// the pointers the original leaves.
std::uint32_t current_matrix(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    ctx.gpr[3] = kGuState;
    ctx.gpr[2] = (word(rt, kGuState + 0xFF0u) << 2) + kGuState;
    ctx.gpr[6] = word(rt, ctx.gpr[2] + 0xFE0u);
    return ctx.gpr[6];
}

// func_08B498AC(f12 = angle, s_out, c_out): sine and cosine of the angle by a polynomial (coefficients at 0x08CB69B0) on
// the VFPU, the angle first reduced against pi/2, pi, 1/pi and 2pi (vcst). One VFPU instruction a line, prefixes
// (vpfxt) included, as the asm runs them; S000 is stored to s_out and S001 to c_out.
void func_08B498AC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    namespace v = gt::vfpu;
    using B = v::Binary;
    ctx.gpr[2] = std::bit_cast<std::uint32_t>(ctx.fpr[12]);
    v::constant(ctx, 0x01u, 1u, 8u);            // vcst.s S010, VFPU_PI_2
    v::load_half(ctx, 0x40u, 0x3800u);          // vfim.s S002, 0.5
    v::constant(ctx, 0x21u, 1u, 9u);            // vcst.s S011, VFPU_PI
    v::move_to(ctx, ctx.gpr[2], 0x20u);         // mtv v0, S001
    v::constant(ctx, 0x41u, 1u, 6u);            // vcst.s S012, VFPU_1_PI
    v::constant(ctx, 0x61u, 1u, 15u);           // vcst.s S013, VFPU_2PI
    v::binary(ctx, B::Sub, 0x00u, 0x20u, 0x01u, 1u);  // vsub.s S000, S001, S010
    v::binary(ctx, B::Mul, 0x41u, 0x41u, 0x40u, 1u);  // vmul.s S012, S012, S002
    ctx.gpr[2] = lui_of(0x08CB69B0u);
    v::load_quad(rt, ctx, 0x02u, 0x08CB69B0u);  // lv.q C020
    v::unary(ctx, 1u, 0x00u, 0x00u, 2u);         // vabs.p C000, C000
    v::scale(ctx, 0x40u, 0x00u, 0x41u, 2u);      // vscl.p C002, C000, S012
    v::float_to_int(ctx, 17u, 0x40u, 0x40u, 0u, 2u);  // vf2iz.p C002, C002, 0
    v::int_to_float(ctx, 0x40u, 0x40u, 0u, 2u);  // vi2f.p C002, C002, 0
    v::scale(ctx, 0x40u, 0x40u, 0x61u, 2u);      // vscl.p C002, C002, S013
    v::prefix(ctx, 1u, 0xE5u);                   // vpfxt Y, Y, Z, W
    v::binary(ctx, B::Sub, 0x00u, 0x00u, 0x01u, 2u);  // vsub.p C000, C000, C010
    v::binary(ctx, B::Sub, 0x00u, 0x00u, 0x40u, 2u);  // vsub.p C000, C000, C002
    v::unary(ctx, 1u, 0x00u, 0x00u, 2u);         // vabs.p C000, C000
    v::prefix(ctx, 1u, 0xE0u);                   // vpfxt X, X, Z, W
    v::binary(ctx, B::Sub, 0x00u, 0x00u, 0x01u, 2u);  // vsub.p C000, C000, C010
    v::binary(ctx, B::Mul, 0x01u, 0x00u, 0x00u, 2u);  // vmul.p C010, C000, C000
    v::scale(ctx, 0x40u, 0x01u, 0x62u, 2u);      // vscl.p C002, C010, S023
    v::binary(ctx, B::Mul, 0x41u, 0x01u, 0x00u, 2u);  // vmul.p C012, C010, C000
    v::prefix(ctx, 1u, 0xE0u);                   // vpfxt X, X, Z, W
    v::binary(ctx, B::Add, 0x40u, 0x40u, 0x42u, 2u);  // vadd.p C002, C002, C022
    v::binary(ctx, B::Mul, 0x40u, 0x40u, 0x01u, 2u);  // vmul.p C002, C002, C010
    v::prefix(ctx, 1u, 0xE5u);                   // vpfxt Y, Y, Z, W
    v::binary(ctx, B::Add, 0x40u, 0x40u, 0x02u, 2u);  // vadd.p C002, C002, C020
    v::binary(ctx, B::Mul, 0x40u, 0x40u, 0x01u, 2u);  // vmul.p C002, C002, C010
    v::prefix(ctx, 1u, 0xE0u);                   // vpfxt X, X, Z, W
    v::binary(ctx, B::Add, 0x40u, 0x40u, 0x02u, 2u);  // vadd.p C002, C002, C020
    v::binary(ctx, B::Mul, 0x40u, 0x40u, 0x41u, 2u);  // vmul.p C002, C002, C012
    v::binary(ctx, B::Add, 0x00u, 0x40u, 0x00u, 2u);  // vadd.p C000, C002, C000
    v::store_scalar(rt, ctx, 0x00u, ctx.gpr[4]);
    v::store_scalar(rt, ctx, 0x20u, ctx.gpr[5]);
}

// The shared start of func_08B4F2E4 / func_08B4F3B0 / func_08B4F47C (their first 38 instructions): the matrix at a0 in
// VFPU M200, and the sine and cosine of f12 in C100 by the polynomial of func_08B498AC (coefficients at `coefficients`).
void rotation_start(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t coefficients,
                    bool load_matrix = true) {
    namespace v = gt::vfpu;
    using B = v::Binary;
    const std::uint32_t m = ctx.gpr[4];
    ctx.gpr[2] = std::bit_cast<std::uint32_t>(ctx.fpr[12]);
    v::constant(ctx, 0x00u, 1u, 8u);            // vcst.s S000, VFPU_PI_2
    v::load_half(ctx, 0x44u, 0x3800u);          // vfim.s S102, 0.5
    v::constant(ctx, 0x20u, 1u, 9u);            // vcst.s S001, VFPU_PI
    v::move_to(ctx, ctx.gpr[2], 0x24u);         // mtv v0, S101
    v::constant(ctx, 0x40u, 1u, 6u);            // vcst.s S002, VFPU_1_PI
    v::constant(ctx, 0x60u, 1u, 15u);           // vcst.s S003, VFPU_2PI
    v::binary(ctx, B::Sub, 0x04u, 0x24u, 0x00u, 1u);  // vsub.s S100, S101, S000
    v::binary(ctx, B::Mul, 0x40u, 0x40u, 0x44u, 1u);  // vmul.s S002, S002, S102
    ctx.gpr[2] = lui_of(coefficients);
    if (load_matrix)
        for (std::uint32_t column = 0u; column < 4u; ++column) v::load_quad(rt, ctx, 8u + column, m + 0x10u * column);
    v::load_quad(rt, ctx, 0x01u, coefficients);  // lv.q C010
    v::unary(ctx, 1u, 0x04u, 0x04u, 2u);         // vabs.p C100, C100
    v::scale(ctx, 0x44u, 0x04u, 0x40u, 2u);      // vscl.p C102, C100, S002
    v::float_to_int(ctx, 17u, 0x44u, 0x44u, 0u, 2u);  // vf2iz.p C102, C102, 0
    v::int_to_float(ctx, 0x44u, 0x44u, 0u, 2u);  // vi2f.p C102, C102, 0
    v::scale(ctx, 0x44u, 0x44u, 0x60u, 2u);      // vscl.p C102, C102, S003
    v::prefix(ctx, 1u, 0xE5u);                   // vpfxt Y, Y, Z, W
    v::binary(ctx, B::Sub, 0x04u, 0x04u, 0x00u, 2u);  // vsub.p C100, C100, C000
    v::binary(ctx, B::Sub, 0x04u, 0x04u, 0x44u, 2u);  // vsub.p C100, C100, C102
    v::unary(ctx, 1u, 0x04u, 0x04u, 2u);         // vabs.p C100, C100
    v::prefix(ctx, 1u, 0xE0u);                   // vpfxt X, X, Z, W
    v::binary(ctx, B::Sub, 0x04u, 0x04u, 0x00u, 2u);  // vsub.p C100, C100, C000
    v::binary(ctx, B::Mul, 0x00u, 0x04u, 0x04u, 2u);  // vmul.p C000, C100, C100
    v::scale(ctx, 0x44u, 0x00u, 0x61u, 2u);      // vscl.p C102, C000, S013
    v::binary(ctx, B::Mul, 0x40u, 0x00u, 0x04u, 2u);  // vmul.p C002, C000, C100
    v::prefix(ctx, 1u, 0xE0u);                   // vpfxt X, X, Z, W
    v::binary(ctx, B::Add, 0x44u, 0x44u, 0x41u, 2u);  // vadd.p C102, C102, C012
    v::binary(ctx, B::Mul, 0x44u, 0x44u, 0x00u, 2u);  // vmul.p C102, C102, C000
    v::prefix(ctx, 1u, 0xE5u);                   // vpfxt Y, Y, Z, W
    v::binary(ctx, B::Add, 0x44u, 0x44u, 0x01u, 2u);  // vadd.p C102, C102, C010
    v::binary(ctx, B::Mul, 0x44u, 0x44u, 0x00u, 2u);  // vmul.p C102, C102, C000
    v::prefix(ctx, 1u, 0xE0u);                   // vpfxt X, X, Z, W
    v::binary(ctx, B::Add, 0x44u, 0x44u, 0x01u, 2u);  // vadd.p C102, C102, C010
    v::binary(ctx, B::Mul, 0x44u, 0x44u, 0x40u, 2u);  // vmul.p C102, C102, C002
}

// Their shared end: C030 = (0, 0, 0, 1), M100 = E200 x M000 (vmmul.q), stored back to the matrix at a0.
void rotation_end(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t m = ctx.gpr[4];
    gt::vfpu::unit(ctx, 0x03u, 4u);              // vidt.q C030
    gt::vfpu::matrix_multiply(ctx, 4u, 0x28u, 0u, 4u);
    gt::vfpu::store_quad(rt, ctx, 7u, m + 0x30u);
    gt::vfpu::store_quad(rt, ctx, 4u, m);
    gt::vfpu::store_quad(rt, ctx, 5u, m + 0x10u);
    gt::vfpu::store_quad(rt, ctx, 6u, m + 0x20u);
}

// func_08B4F2E4(m, f12 = angle): m = m rotated by the angle about the first axis (rows (1, 0, 0), (0, c, s),
// (0, -s, c) built by vidt and source prefixes; coefficients at 0x08CB6A10).
void func_08B4F2E4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    namespace v = gt::vfpu;
    rotation_start(rt, ctx, 0x08CB6A10u);
    v::unit(ctx, 0x00u, 4u);                     // vidt.q C000
    v::binary(ctx, v::Binary::Add, 0x04u, 0x44u, 0x04u, 2u);  // vadd.p C100, C102, C100
    v::prefix(ctx, 0u, 0x09004u);                // vpfxs 0, Y, X, 0
    v::unary(ctx, 0u, 0x01u, 0x04u, 4u);         // vmov.q C010, C100
    v::prefix(ctx, 0u, 0x29010u);                // vpfxs 0, -X, Y, 0
    v::unary(ctx, 0u, 0x02u, 0x04u, 4u);         // vmov.q C020, C100
    rotation_end(rt, ctx);
}

// func_08B4F3B0(m, f12 = angle): the same about the second axis (coefficients at 0x08CB6A20).
void func_08B4F3B0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    namespace v = gt::vfpu;
    rotation_start(rt, ctx, 0x08CB6A20u);
    v::binary(ctx, v::Binary::Add, 0x04u, 0x44u, 0x04u, 2u);  // vadd.p C100, C102, C100
    v::prefix(ctx, 0u, 0x4A001u);                // vpfxs
    v::unary(ctx, 0u, 0x00u, 0x04u, 4u);         // vmov.q C000, C100
    v::unit(ctx, 0x01u, 4u);                     // vidt.q C010
    v::prefix(ctx, 0u, 0x0A010u);                // vpfxs
    v::unary(ctx, 0u, 0x02u, 0x04u, 4u);         // vmov.q C020, C100
    rotation_end(rt, ctx);
}

// func_08B4F47C(m, f12 = angle): the same about the third axis (coefficients at 0x08CB6A30).
void func_08B4F47C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    namespace v = gt::vfpu;
    rotation_start(rt, ctx, 0x08CB6A30u);
    v::binary(ctx, v::Binary::Add, 0x04u, 0x44u, 0x04u, 2u);  // vadd.p C100, C102, C100
    v::prefix(ctx, 0u, 0x0C001u);                // vpfxs
    v::unary(ctx, 0u, 0x00u, 0x04u, 4u);         // vmov.q C000, C100
    v::prefix(ctx, 0u, 0x1C004u);                // vpfxs
    v::unary(ctx, 0u, 0x01u, 0x04u, 4u);         // vmov.q C010, C100
    v::unit(ctx, 0x02u, 4u);                     // vidt.q C020
    rotation_end(rt, ctx);
}

// func_08B4F174(m, f12 = angle): m = the rotation by the angle about the second axis, built directly (the start of
// func_08B4F3B0 without its input matrix; coefficients at 0x08CB69F0), stored C030, C000, C010, C020.
void func_08B4F174(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    namespace v = gt::vfpu;
    const std::uint32_t m = ctx.gpr[4];
    rotation_start(rt, ctx, 0x08CB69F0u, false);
    v::binary(ctx, v::Binary::Add, 0x04u, 0x44u, 0x04u, 2u);  // vadd.p C100, C102, C100
    v::prefix(ctx, 0u, 0x4A001u);                // vpfxs Y, 0, -X, 0
    v::unary(ctx, 0u, 0x00u, 0x04u, 4u);         // vmov.q C000, C100
    v::unit(ctx, 0x01u, 4u);                     // vidt.q C010
    v::prefix(ctx, 0u, 0x0A010u);                // vpfxs X, 0, Y, 0
    v::unary(ctx, 0u, 0x02u, 0x04u, 4u);         // vmov.q C020, C100
    v::unit(ctx, 0x03u, 4u);                     // vidt.q C030
    v::store_quad(rt, ctx, 3u, m + 0x30u);
    v::store_quad(rt, ctx, 0u, m);
    v::store_quad(rt, ctx, 1u, m + 0x10u);
    v::store_quad(rt, ctx, 2u, m + 0x20u);
}

// One step of func_08B542AC's test: the transformed point in C200 (w in its last lane) is compared with -w and w
// (vslt / vsge with prefixes), the per-axis outside flags gather in C110 / C100 (vmax), their minimum goes to C200 and
// vcmp.t ez sets condition bit 4.
void frustum_step(psprecomp::AllegrexContext &ctx) {
    namespace v = gt::vfpu;
    v::prefix(ctx, 1u, 0xFFu);                   // vpfxt W, W, W, W
    v::compare3(ctx, 0x07u, 0x08u, 0x08u, 4u, 7u);  // vslt.q C130, C200, C200
    v::prefix(ctx, 1u, 0x700FFu);                // vpfxt -W, -W, -W, W
    v::compare3(ctx, 0x06u, 0x08u, 0x08u, 4u, 6u);  // vsge.q C120, C200, C200
    v::min_max(ctx, 0x05u, 0x05u, 0x07u, 3u, true); // vmax.t C110, C110, C130
}

// func_08B542AC(count, points): each of `count` points (3 floats each) is transformed by the matrix at 0x08D6E090
// (vhtfm4 with E000) and compared with its w; the per-plane flags are folded with vmax / vmin and vcmp.t ez sets
// condition bit 4. Returns 1 as soon as bit 4 is clear (bvf, tested before each point after the first), else 0 - by its
// shape a view-volume test (inferred, not named).
void func_08B542AC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    namespace v = gt::vfpu;
    std::uint32_t points = ctx.gpr[5];
    ctx.gpr[2] = 0x08D6E090u;
    for (std::uint32_t column = 0u; column < 4u; ++column) v::load_quad(rt, ctx, column, 0x08D6E090u + 0x10u * column);
    v::load_scalar(rt, ctx, 0x09u, points);
    v::load_scalar(rt, ctx, 0x29u, points + 4u);
    v::load_scalar(rt, ctx, 0x49u, points + 8u);
    v::compare(ctx, 0x05u, 0x05u, 1u, 4u);       // vcmp.s tr, S110, S110
    v::vector_init(ctx, 0x05u, 4u, false);       // vzero.q C110
    v::transform(ctx, 0x08u, 0x20u, 0x09u, 4u, 3u);  // vhtfm4.q C200, E000, C210
    std::uint32_t left = ctx.gpr[4] - 2u;
    v::vector_init(ctx, 0x04u, 4u, false);       // vzero.q C100 (the bltz's delay slot)
    const auto finish = [&](std::uint32_t result) {
        ctx.gpr[4] = left;
        ctx.gpr[5] = points;
        ctx.gpr[2] = result;
    };
    if (static_cast<std::int32_t>(left) >= 0) {
        bool more = true;
        while (more) {
            if (!v::condition(ctx, 4u)) return finish(1u);
            frustum_step(ctx);
            v::load_scalar(rt, ctx, 0x09u, points + 0xCu);
            v::min_max(ctx, 0x04u, 0x04u, 0x06u, 3u, true);   // vmax.t C100, C100, C120
            v::load_scalar(rt, ctx, 0x29u, points + 0x10u);
            v::load_scalar(rt, ctx, 0x49u, points + 0x14u);
            v::min_max(ctx, 0x08u, 0x05u, 0x04u, 3u, false);  // vmin.t C200, C110, C100
            points += 0xCu;
            v::compare(ctx, 0x08u, 0x08u, 3u, 8u);            // vcmp.t ez, C200, C200
            v::transform(ctx, 0x08u, 0x20u, 0x09u, 4u, 3u);   // vhtfm4.q C200, E000, C210
            more = left != 0u;
            left -= 1u;  // the bnez's delay slot
        }
        if (!v::condition(ctx, 4u)) return finish(1u);
    }
    frustum_step(ctx);
    v::min_max(ctx, 0x04u, 0x04u, 0x06u, 3u, true);   // vmax.t C100, C100, C120
    v::min_max(ctx, 0x08u, 0x05u, 0x04u, 3u, false);  // vmin.t C200, C110, C100
    v::compare(ctx, 0x08u, 0x08u, 3u, 8u);            // vcmp.t ez, C200, C200
    finish(v::condition(ctx, 4u) ? 0u : 1u);
}

}  // namespace
}  // namespace hot_batch_105
}  // namespace gt::game

#define HOT105(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_105::name, gt::ReturnKind::kind)

// HOT105REGS
HOT105(0x08B5A838u, func_08B5A838, Word);
HOT105(0x08B498ACu, func_08B498AC, Word);
HOT105(0x08B4F2E4u, func_08B4F2E4, Word);
HOT105(0x08B4F3B0u, func_08B4F3B0, Word);
HOT105(0x08B4F47Cu, func_08B4F47C, Word);
HOT105(0x08B4F174u, func_08B4F174, Word);
HOT105(0x08B542ACu, func_08B542AC, Word);
// HOT105(0x08B5A344u, func_08B5A344, Word);  // not written: the graphics library one-time init (11 calls, at boot), which registers GE callbacks through imports a case refuses
// HOT105(0x08B599E0u, func_08B599E0, Word);  // not written: it waits for vblank (0x08C7AC18) a0 times, which a case refuses
