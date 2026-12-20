// Big function 0x08B55BC0 (written by hand from the asm; the box is in the VFPU).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "gt/vfpu.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08B55BC0 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call; afterwards v0 holds its result.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// vadd.q / vsub.q with the source prefixes. When both operands are NaN the x86 add returns the first one; the
// original's compiled add and ours are separate codegen, so the operand that wins is spelled out here (the first
// source, quieted), as the original's code does.
float quiet_nan(float value) {
    return std::bit_cast<float>(std::bit_cast<u32>(value) | 0x00400000u);
}

void add_sub(AllegrexContext &ctx, bool subtract, u32 destination, u32 source, u32 target) {
    float s[4]{}, t[4]{}, d[4]{};
    ctx.read_vfpu_vector_with_source_prefix(s, source, 4u, 0u);
    ctx.read_vfpu_vector_with_source_prefix(t, target, 4u, 1u);
    for (u32 i = 0u; i < 4u; ++i) {
        if (s[i] != s[i]) d[i] = quiet_nan(s[i]);
        else if (t[i] != t[i]) d[i] = quiet_nan(t[i]);
        else d[i] = subtract ? s[i] - t[i] : s[i] + t[i];
    }
    ctx.write_vfpu_vector_with_destination_prefix(d, destination, 4u);
}

// --- 0x08B55BC0 -----------------------------------------------------------------------------------------------
// VFPU register fields, named as the disassembly names them: C<m><c>0 is m * 4 + c, E<m>00 is m * 4 + 0x20 (the
// transposed matrix, the first row of each column), S<m><c><r> is m * 4 + c + r * 0x20.
constexpr u32 kC000 = 0x00u;
constexpr u32 kC010 = 0x01u;
constexpr u32 kC020 = 0x02u;
constexpr u32 kS000 = 0x00u;
constexpr u32 kS001 = 0x20u;
constexpr u32 kS010 = 0x01u;
constexpr u32 kS011 = 0x21u;
constexpr u32 kS012 = 0x41u;
constexpr u32 kC400 = 0x10u;
constexpr u32 kC410 = 0x11u;
constexpr u32 kS400 = 0x10u;
constexpr u32 kS401 = 0x30u;
constexpr u32 kS402 = 0x50u;
constexpr u32 kS410 = 0x11u;
constexpr u32 kS411 = 0x31u;
constexpr u32 kS412 = 0x51u;
constexpr u32 kE100 = 0x24u;
// vpfxs W, W, W, W: every lane of the source reads lane 3 (the homogeneous w).
constexpr u32 kReplicateW = 0xFFu;
// lui 0x80 / ori 0x8080: the sign bit of each of the four packed bytes.
constexpr u32 kSignBytes = 0x00808080u;
// The eight corners, as the three scalars each one is built from: the box's first corner is in C400 (S400..S402),
// the second in C410 (S410..S412) — the caller leaves them there (0x08B54474 loads them into C000 / C010 and this
// function moves those to matrix 4).
constexpr u32 kCorners[8][3] = {
    {kS400, kS401, kS402}, {kS410, kS411, kS412}, {kS400, kS401, kS412}, {kS410, kS411, kS402},
    {kS400, kS411, kS402}, {kS410, kS401, kS412}, {kS400, kS411, kS412}, {kS410, kS401, kS402},
};

// 0x08B55BC0 (a0 = the graphics library's command block 0x08D6D0E0, the box in the VFPU): the block's current
// matrix (0x08B56C34) goes to matrix 1, and each of the eight corners of the box is transformed through it
// (vhtfm4 C000, E100, C010) into clip coordinates; with the w lane spread over all four, vsub / vadd give
// (w - x, w - y, w - z, 0) and (w + x, w + y, w + z, 2w), whose sign bytes (vi2c, then 0x00808080) are ANDed over
// the eight corners. A plane that stays negative at every corner rejects the box: v0 = 0 when either mask survives,
// 1 as soon as both have gone to zero. The scratch matrix 4 columns the corners use are saved and put back.
void func_08B55BC0(Runtime &rt, AllegrexContext &ctx) {
    namespace v = gt::vfpu;
    GuestFrame frame(ctx, 0x30u);
    put(rt, frame.at(0u), ctx.gpr[31]);              // sw ra, 0(sp)
    v::store_quad(rt, ctx, kC410, frame.at(0x20u));  // sv.q C410, 0x20(sp)
    v::unary(ctx, 0u, kC410, kC010, 4u);             // vmov.q C410, C010
    v::store_quad(rt, ctx, kC400, frame.at(0x10u));  // sv.q C400, 0x10(sp)
    v::unary(ctx, 0u, kC400, kC000, 4u);             // vmov.q C400, C000 (the original's call delay slot)
    const u32 matrix = call(rt, ctx, 0x08B56C34u, {ctx.gpr[4]});
    for (u32 column = 0u; column < 4u; ++column) v::load_column(rt, ctx, 1u, column, matrix + 0x10u * column);
    u32 plus_mask = kSignBytes;   // of (w + x, w + y, w + z, 2w): lane 3 carries the sign of w
    u32 minus_mask = kSignBytes;  // of (w - x, w - y, w - z, 0): lane 3 is never negative
    u32 result = 0u;
    u32 v1 = 0u;  // v1 and a1 as the original's register allocation leaves them on each exit
    u32 a1 = 0u;
    for (unsigned corner = 0u; corner < 8u; ++corner) {
        // The first corner's difference goes to C010, the other seven's to C020.
        const u32 difference = corner == 0u ? kC010 : kC020;
        v::move_to(ctx, ctx.vfpu_scalar_bits(kCorners[corner][0]), kS010);
        v::move_to(ctx, ctx.vfpu_scalar_bits(kCorners[corner][1]), kS011);
        v::move_to(ctx, ctx.vfpu_scalar_bits(kCorners[corner][2]), kS012);
        v::transform(ctx, kC000, kE100, kC010, 4u, 3u);                // vhtfm4.q C000, E100, C010
        v::prefix(ctx, 0u, kReplicateW);                               // vpfxs W, W, W, W
        add_sub(ctx, true, difference, kC000, kC000);  // vsub.q
        v::prefix(ctx, 0u, kReplicateW);
        add_sub(ctx, false, kC000, kC000, kC000);       // vadd.q C000, C000, C000
        v::pack_ints(ctx, 1u, kS000, kC000, 4u);                       // vi2c.q S000, C000
        v::pack_ints(ctx, 1u, kS001, difference, 4u);                  // vi2c.q S001, C010 / C020
        const u32 previous_plus = plus_mask;
        minus_mask &= ctx.vfpu_scalar_bits(kS001);
        plus_mask &= ctx.vfpu_scalar_bits(kS000);
        if (corner < 6u) {
            v1 = plus_mask;
            a1 = ctx.vfpu_scalar_bits(kS000);
        } else if (corner == 6u) {
            v1 = previous_plus;  // the seventh corner keeps its masks in a0 / a1
            a1 = minus_mask;
        } else {
            v1 = minus_mask;
            a1 = ctx.vfpu_scalar_bits(kS000);
        }
        if ((plus_mask | minus_mask) == 0u) {
            result = 1u;
            break;
        }
    }
    v::load_quad(rt, ctx, kC410, frame.at(0x20u));  // lv.q C410, 0x20(sp)
    v::load_quad(rt, ctx, kC400, frame.at(0x10u));  // lv.q C400, 0x10(sp)
    ctx.gpr[2] = result;
    ctx.gpr[3] = v1;
    ctx.gpr[4] = result;
    ctx.gpr[5] = a1;
}

} // namespace
} // namespace big_08B55BC0
} // namespace gt::game

GT_DECOMP(0x08B55BC0u, gt::game::big_08B55BC0::func_08B55BC0, gt::ReturnKind::Word);
