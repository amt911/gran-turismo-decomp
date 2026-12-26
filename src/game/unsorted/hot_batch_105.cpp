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





// The current matrix of the state block's stack: the word at +0xFE0 + 4 x (the index at +0xFF0). v0 / v1 / a2 keep
// the pointers the original leaves.
std::uint32_t current_matrix(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    ctx.gpr[3] = kGuState;
    ctx.gpr[2] = (word(rt, kGuState + 0xFF0u) << 2) + kGuState;
    ctx.gpr[6] = word(rt, ctx.gpr[2] + 0xFE0u);
    return ctx.gpr[6];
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

}  // namespace
}  // namespace hot_batch_105
}  // namespace gt::game

#define HOT105(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_105::name, gt::ReturnKind::kind)

// HOT105REGS
HOT105(0x08B4F2E4u, func_08B4F2E4, Word);
HOT105(0x08B4F3B0u, func_08B4F3B0, Word);
HOT105(0x08B4F47Cu, func_08B4F47C, Word);
// HOT105(0x08B5A344u, func_08B5A344, Word);  // not written: the graphics library one-time init (11 calls, at boot), which registers GE callbacks through imports a case refuses
// HOT105(0x08B599E0u, func_08B599E0, Word);  // not written: it waits for vblank (0x08C7AC18) a0 times, which a case refuses
