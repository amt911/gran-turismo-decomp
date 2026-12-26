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

}  // namespace
}  // namespace hot_batch_106
}  // namespace gt::game

#define HOT106(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_106::name, gt::ReturnKind::kind)

// HOT106REGS
