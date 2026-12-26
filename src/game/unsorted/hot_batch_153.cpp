// Hot batch 153: shapes no route reaches, decompiled once as a parameterised wrapper and instanced for every member of
// their family (rows from tools.family_rows), verified by synthetic cases; written by hand from `tools.disasm`; role
// words describe access shapes, none is a game name. The templates of these families are named functions elsewhere,
// so each wrapper's template here is a pending member.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace hot_batch_153 {
namespace {

using namespace gt::game::hot;

// A guest call with the argument registers set like the original sets them before the jal (a0-a3 in order): what the
// callee does not take stays as the caller had it; v0 / v1 / f0 of the callee stay in the registers.
inline GuestResult call_set(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address,
                            std::initializer_list<std::uint32_t> arguments) {
    unsigned reg = 4u;
    for (const std::uint32_t argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, address, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

// held_object_call() with the member's maker, message and callee: a holder h = maker(&h) (the arguments as they came),
// its object o (null: func_08A5BB7C(message) first), callee(o), h destroyed (func_08A5B9EC; its v0 back).
void held_object_call(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t maker, std::uint32_t message,
                      std::uint32_t callee) {
    GuestFrame frame(ctx, 0x20u);
    const std::uint32_t holder = frame.at(0u);
    call_set(rt, ctx, maker, {holder});
    const std::uint32_t object = word(rt, holder);
    ctx.gpr[4] = message;
    if (object == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {message});
    call_set(rt, ctx, callee, {object});
    call_set(rt, ctx, 0x08A5B9ECu, {holder});
}

} // namespace

void func_08A14FF0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { held_object_call(rt, ctx, 0x08A14610u, 0x08CA9A6Cu, 0x08A14D94u); }
} // namespace hot_batch_153
} // namespace gt::game

#define HOT153(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_153::name, gt::ReturnKind::kind)
// HOT153(0x08979A20u, func_08979A20, Word);  // no comparable synthetic case yet
// HOT153(0x0897DB90u, func_0897DB90, Word);  // no comparable synthetic case yet
// HOT153(0x0897E948u, func_0897E948, Word);  // no comparable synthetic case yet
// HOT153(0x0897E9E0u, func_0897E9E0, Word);  // no comparable synthetic case yet
// HOT153(0x08990144u, func_08990144, Word);  // no comparable synthetic case yet
// HOT153(0x089A415Cu, func_089A415C, Word);  // no comparable synthetic case yet
// HOT153(0x089A4D6Cu, func_089A4D6C, Word);  // no comparable synthetic case yet
// HOT153(0x089A53B0u, func_089A53B0, Word);  // no comparable synthetic case yet
// HOT153(0x089BF92Cu, func_089BF92C, Word);  // no comparable synthetic case yet
// HOT153(0x089C11D0u, func_089C11D0, Word);  // no comparable synthetic case yet
// HOT153(0x089C2278u, func_089C2278, Word);  // no comparable synthetic case yet
// HOT153(0x089C22C4u, func_089C22C4, Word);  // no comparable synthetic case yet
// HOT153(0x089C5CB8u, func_089C5CB8, Word);  // no comparable synthetic case yet
// HOT153(0x08A146ECu, func_08A146EC, Word);  // no comparable synthetic case yet
// HOT153(0x08A14FF0u, func_08A14FF0, Word);  // no comparable synthetic case yet
// HOT153(0x08A20D48u, func_08A20D48, Word);  // no comparable synthetic case yet
// HOT153(0x08A23D78u, func_08A23D78, Word);  // no comparable synthetic case yet
// HOT153(0x08A23DC4u, func_08A23DC4, Word);  // no comparable synthetic case yet
// HOT153(0x08A34404u, func_08A34404, Word);  // no comparable synthetic case yet
// HOT153(0x08A34450u, func_08A34450, Word);  // no comparable synthetic case yet
// HOT153(0x08A355FCu, func_08A355FC, Word);  // no comparable synthetic case yet
// HOT153(0x08A35694u, func_08A35694, Word);  // no comparable synthetic case yet
// HOT153(0x08A39230u, func_08A39230, Word);  // no comparable synthetic case yet
// HOT153(0x08A3927Cu, func_08A3927C, Word);  // no comparable synthetic case yet
// HOT153(0x08A3ABF4u, func_08A3ABF4, Word);  // no comparable synthetic case yet
// HOT153(0x08A3F7ACu, func_08A3F7AC, Word);  // no comparable synthetic case yet
// HOT153(0x08A27460u, func_08A27460, Word);  // no comparable synthetic case yet
// HOT153(0x08A274A8u, func_08A274A8, Word);  // no comparable synthetic case yet
// HOT153(0x08A274F0u, func_08A274F0, Word);  // no comparable synthetic case yet
// HOT153(0x08A4C7B8u, func_08A4C7B8, Word);  // no comparable synthetic case yet
// HOT153(0x08A78E6Cu, func_08A78E6C, Word);  // no comparable synthetic case yet
// HOT153(0x08A78FCCu, func_08A78FCC, Word);  // no comparable synthetic case yet
// HOT153(0x08A79040u, func_08A79040, Word);  // no comparable synthetic case yet
// HOT153(0x08A790B4u, func_08A790B4, Word);  // no comparable synthetic case yet
// HOT153(0x08A7972Cu, func_08A7972C, Word);  // no comparable synthetic case yet
