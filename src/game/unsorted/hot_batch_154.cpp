// Hot batch 154: shapes no route reaches, decompiled once as a parameterised wrapper and instanced for every member of
// their family (rows from tools.family_rows), verified by synthetic cases; written by hand from `tools.disasm`; role
// words describe access shapes, none is a game name.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace hot_batch_154 {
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

// A pointer to member function as this compiler lays it out (hot_batch_65): {function or vtable offset,
// adjustment * 2 | virtual flag}. The function it names for the object at `base` + adjustment.
std::uint32_t member_target(psprecomp::Runtime &rt, std::uint32_t object, std::uint32_t function, std::uint32_t tagged) {
    return (tagged & 1u) != 0u ? word(rt, word(rt, object) + function) : function;
}

// ptmf_chain(this, object, flag) with the member's two pointer-to-member offsets: r = (object->*first)(object, ...);
// then (r->*second)(r, flag & 0xFF) (tail call).
void ptmf_chain(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t first, std::uint32_t second) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t flag = ctx.gpr[6] & 0xFFu;
    GuestFrame frame(ctx, 0x10u);
    const std::uint32_t tagged = word(rt, self + first + 4u);
    const std::uint32_t function = word(rt, self + first);
    const std::uint32_t object = ctx.gpr[5] + static_cast<std::uint32_t>(static_cast<std::int32_t>(tagged) >> 1);
    const std::uint32_t target = member_target(rt, object, function, tagged);
    ctx.gpr[3] = tagged;
    ctx.gpr[2] = target;
    ctx.gpr[4] = object;
    ctx.gpr[6] = function;
    const GuestResult result = call_indirect(rt, ctx, target, {object, ctx.gpr[5], function}, {});
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    const std::uint32_t second_tagged = word(rt, self + second + 4u);
    const std::uint32_t second_function = word(rt, self + second);
    const std::uint32_t adjustment = static_cast<std::uint32_t>(static_cast<std::int32_t>(second_tagged) >> 1);
    const std::uint32_t receiver = result.v0 + adjustment;
    const std::uint32_t next = member_target(rt, receiver, second_function, second_tagged);
    if ((second_tagged & 1u) != 0u) {
        ctx.gpr[3] = second_function;
        ctx.gpr[2] = word(rt, receiver) + second_function;
    } else {
        ctx.gpr[3] = adjustment;
        ctx.gpr[2] = 0u;
    }
    ctx.gpr[25] = next;
    tail_call(ctx, next, {receiver, flag});
}

// guarded_init() with the member's guard, instance, factory and table: once (the guard byte clear and
// func_08B6441C(&guard) granting it): o = instance(), o->+8 = table, o->+0x2C = factory(), o->+0x30 = 0,
// func_08B18DFC(instance()), then func_08B64494(&guard) (tail call).
void guarded_init(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t guard, std::uint32_t instance,
                  std::uint32_t factory, std::uint32_t table) {
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[3] = static_cast<std::uint32_t>(static_cast<std::int8_t>(rt.memory().load8(guard)));
    ctx.gpr[2] = guard & 0xFFFF0000u;
    ctx.gpr[4] = guard;
    if (ctx.gpr[3] != 0u) return;
    if (call_set(rt, ctx, 0x08B6441Cu, {guard}).v0 == 0u) return;
    const std::uint32_t object = call_set(rt, ctx, instance, {}).v0;
    const std::uint32_t made = call_set(rt, ctx, factory, {}).v0;
    ctx.gpr[3] = table;
    put(rt, object + 8u, table);
    put(rt, object + 0x2Cu, made);
    put(rt, object + 0x30u, 0u);
    const std::uint32_t again = call_set(rt, ctx, instance, {}).v0;
    call_set(rt, ctx, 0x08B18DFCu, {again});
    tail_call(ctx, 0x08B64494u, {guard});
}

} // namespace

} // namespace hot_batch_154
} // namespace gt::game

#define HOT154(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_154::name, gt::ReturnKind::kind)
