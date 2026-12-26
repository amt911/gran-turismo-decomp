// Hot batch 106: more of GT's graphics library (0x08B40000-0x08B70000), written by hand from `tools.disasm`; role words
// describe access shapes, none is a game name. VFPU bodies are one include/gt/vfpu.hpp helper per instruction, the
// mnemonic next to it (batch 105 explains why).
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
namespace hot_batch_106 {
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
inline void put8(psprecomp::Runtime &rt, std::uint32_t address, std::uint32_t value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
// A guest call with the argument registers set like the original sets them before the jal (a0-a3, t0-t3 in order): what the callee does not take stays as the caller had it.
inline std::uint32_t call_set(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address, std::initializer_list<std::uint32_t> arguments) {
    unsigned reg = 4u;
    for (const std::uint32_t argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, address, arguments);
}




// ---- functions ----





// The end both paths of func_08B53D2C share: BASE, VADDR, VTYPE and PRIM(prim & 7, count) for `vertices` go to the
// display list (t0 = the state block, as the asm leaves it).
void emit_primitive(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t prim, std::uint32_t count,
                    std::uint32_t vertices, std::uint32_t vertex_type) {
    const std::uint32_t list = word(rt, kGuListPointer);
    const std::uint32_t base = 0x10000000u | ((vertices >> 24) & 0xFFu) << 16;
    const std::uint32_t address = 0x01000000u | (vertices & 0x00FFFFFFu);
    const std::uint32_t type = 0x12000000u | vertex_type;
    const std::uint32_t draw = 0x04000000u | (prim & 7u) << 16 | (count & 0xFFFFu);
    const std::uint32_t end = list + 0x10u;
    put(rt, list, base);
    put(rt, list + 4u, address);
    put(rt, list + 8u, type);
    put(rt, list + 0xCu, draw);
    put(rt, kGuListPointer, end);
    // The registers as the asm leaves them.
    ctx.gpr[2] = end;
    ctx.gpr[3] = draw;
    ctx.gpr[4] = base;
    ctx.gpr[5] = address;
    ctx.gpr[6] = type;
    ctx.gpr[7] = list;
    ctx.gpr[8] = kGuState;
}

// func_08B57AB8(id, kind, value): dispatches on kind (jump table at 0x08C9573C, read from the ELF) with s = id - 0x65:
// kinds 0 / 1 / 4 tail-call func_08B577D0(state, 0x8F / 0x90 / 0x91, s, func_08B57E68(value)); 5 loads value's three
// floats into VFPU C000 and tail-calls func_08B578E8(state, s); 6-10 tail-call func_08B57968(s, f12 = *value); 13 loads
// four floats and tail-calls func_08B57860(state, s); 2, 3, 11, 12 and kinds past 13 return.
void func_08B57AB8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    namespace v = gt::vfpu;
    static constexpr std::uint32_t kTargets[14] = {
        0x08B57AECu, 0x08B57B18u, 0x08B57BE4u, 0x08B57BE4u, 0x08B57B44u, 0x08B57BA0u, 0x08B57BCCu,
        0x08B57BCCu, 0x08B57BCCu, 0x08B57BCCu, 0x08B57BCCu, 0x08B57BE4u, 0x08B57BE4u, 0x08B57B70u,
    };
    const std::uint32_t kind = ctx.gpr[5], value = ctx.gpr[6];
    const std::uint32_t s = ctx.gpr[4] - 0x65u;
    ctx.gpr[2] = kind < 14u ? 1u : 0u;
    if (kind >= 14u) return;
    ctx.gpr[3] = 0x08C9573Cu;
    ctx.gpr[2] = (kind << 2) + 0x08C9573Cu;
    ctx.gpr[4] = kTargets[kind];
    const auto light = [&](std::uint32_t command) {
        {
            GuestFrame frame(ctx, 0x10u);
            (void)call_set(rt, ctx, 0x08B57E68u, {value});
        }
        ctx.gpr[6] = s;
        ctx.gpr[7] = ctx.gpr[2];
        tail_call(ctx, 0x08B577D0u, {kGuState, command});
    };
    switch (kind) {
    case 0u: return light(0x8Fu);
    case 1u: return light(0x90u);
    case 4u: return light(0x91u);
    case 5u:
        for (std::uint32_t row = 0u; row < 3u; ++row) v::load_scalar(rt, ctx, row * 0x20u, value + 4u * row);
        return tail_call(ctx, 0x08B578E8u, {kGuState, s});
    case 13u:
        ctx.gpr[4] = kGuState;
        ctx.gpr[5] = s;
        for (std::uint32_t row = 0u; row < 4u; ++row) v::load_scalar(rt, ctx, row * 0x20u, value + 4u * row);
        return tail_call(ctx, 0x08B57860u, {});
    case 6u: case 7u: case 8u: case 9u: case 10u:
        ctx.fpr[12] = float_at(rt, value);
        return tail_call(ctx, 0x08B57968u, {s});
    default:
        return;
    }
}


// func_08964254(color, f12 = alpha) -> the colour's four floats clamped to [0, 1], times 255, the fourth also times
// alpha, truncated and packed into bytes (vsat0, vscl, vmul, vf2iz 23, vi2uc).
void func_08964254(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    namespace v = gt::vfpu;
    GuestFrame frame(ctx, 0x10u);
    put_float(rt, frame.at(0u), ctx.fpr[12]);
    v::load_quad(rt, ctx, 0x00u, ctx.gpr[4]);
    v::unary(ctx, 4u, 0x00u, 0x00u, 4u);                 // vsat0.q C000, C000
    ctx.gpr[1] = 0x437F0000u;
    v::move_to(ctx, 0x437F0000u, 0x01u);                 // mtv at, S010 (255)
    v::load_scalar(rt, ctx, 0x21u, frame.at(0u));        // lv.s S011
    v::scale(ctx, 0x00u, 0x00u, 0x01u, 4u);              // vscl.q C000, C000, S010
    v::binary(ctx, v::Binary::Mul, 0x60u, 0x60u, 0x21u, 1u);  // vmul.s S003, S003, S011
    v::float_to_int(ctx, 17u, 0x00u, 0x00u, 23u, 4u);    // vf2iz.q C000, C000, 23
    v::pack_ints(ctx, 0u, 0x00u, 0x00u, 4u);             // vi2uc.q S000, C000
    ctx.gpr[2] = ctx.vfpu_scalar_bits(0x00u);            // mfv v0, S000
}

// func_089C3DA8(m, f12 = x, f13 = y): (x, y, 1) through the 3x3 matrix whose rows start at m, m + 0xC, m + 0x18 (two
// floats each; vtfm3.t C000, E100, C200), the result's first two lanes stored at m + 0x18 / m + 0x1C.
void func_089C3DA8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    namespace v = gt::vfpu;
    const std::uint32_t m = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    put_float(rt, frame.at(0u), ctx.fpr[12]);
    put_float(rt, frame.at(4u), ctx.fpr[13]);
    v::load_scalar(rt, ctx, 0x04u, m);
    v::load_scalar(rt, ctx, 0x24u, m + 4u);
    v::load_scalar(rt, ctx, 0x05u, m + 0xCu);
    v::load_scalar(rt, ctx, 0x25u, m + 0x10u);
    v::load_scalar(rt, ctx, 0x06u, m + 0x18u);
    v::load_scalar(rt, ctx, 0x26u, m + 0x1Cu);
    v::load_scalar(rt, ctx, 0x08u, frame.at(0u));
    v::load_scalar(rt, ctx, 0x28u, frame.at(4u));
    ctx.gpr[1] = 0x3F800000u;
    v::move_to(ctx, 0x3F800000u, 0x48u);                 // mtv at, S202 (1)
    v::transform(ctx, 0x00u, 0x24u, 0x08u, 3u, 3u);      // vtfm3.t C000, E100, C200
    v::store_scalar(rt, ctx, 0x00u, m + 0x18u);
    v::store_scalar(rt, ctx, 0x20u, m + 0x1Cu);
}

// func_089C3DF0(m, f12 = degrees): rotates the 2x2 matrix at m (rows of two floats at +0 and +0xC) by the angle
// (f12 x 0x3C8EFA35 = pi / 180, then x 2 / pi for vrot): E200 = E100 x the rotation (vmmul.p), stored back.
void func_089C3DF0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    namespace v = gt::vfpu;
    const std::uint32_t m = ctx.gpr[4];
    ctx.gpr[1] = 0x3C8EFA35u;
    ctx.fpr[0] = std::bit_cast<float>(0x3C8EFA35u);
    ctx.fpr[12] = psp_mul(ctx.fpr[12], ctx.fpr[0]);
    GuestFrame frame(ctx, 0x10u);
    put_float(rt, frame.at(0u), ctx.fpr[12]);
    v::load_scalar(rt, ctx, 0x04u, frame.at(0u));        // lv.s S100
    v::constant(ctx, 0x24u, 1u, 5u);                     // vcst.s S101, VFPU_2_PI
    v::binary(ctx, v::Binary::Mul, 0x04u, 0x04u, 0x24u, 1u);  // vmul.s S100, S100, S101
    v::rotation(ctx, 0x00u, 0x04u, 2u, 4u);              // vrot.p C000, S100, [C, S]
    v::rotation(ctx, 0x01u, 0x04u, 2u, 17u);             // vrot.p C010, S100, [-S, C]
    v::matrix_move(ctx, 0x28u, 0x20u, 2u);               // vmmov.p E200, E000
    v::load_scalar(rt, ctx, 0x04u, m);
    v::load_scalar(rt, ctx, 0x24u, m + 4u);
    v::load_scalar(rt, ctx, 0x05u, m + 0xCu);
    v::load_scalar(rt, ctx, 0x25u, m + 0x10u);
    v::matrix_multiply(ctx, 0x28u, 0x04u, 0x20u, 2u);    // vmmul.p E200, E100, E000
    v::store_scalar(rt, ctx, 0x08u, m);
    v::store_scalar(rt, ctx, 0x28u, m + 4u);
    v::store_scalar(rt, ctx, 0x09u, m + 0xCu);
    v::store_scalar(rt, ctx, 0x29u, m + 0x10u);
}

}  // namespace
}  // namespace hot_batch_106
}  // namespace gt::game

#define HOT106(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_106::name, gt::ReturnKind::kind)

// HOT106REGS
HOT106(0x08B57AB8u, func_08B57AB8, Word);
HOT106(0x08964254u, func_08964254, Word);
HOT106(0x089C3DA8u, func_089C3DA8, Word);
HOT106(0x089C3DF0u, func_089C3DF0, Word);
