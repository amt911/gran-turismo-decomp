// Hot batch 157: shapes no route reaches, decompiled once as a parameterised wrapper and instanced for every member of
// their family (rows from tools.family_rows), verified by synthetic cases; written by hand from `tools.disasm`; role
// words describe access shapes, none is a game name.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace hot_batch_157 {
namespace {

using namespace gt::game::hot;

// register_object(object, a, b) with the member's vtable and registry: object = {vtable, 0, a, b}; then
// func_08B18DC4(registry(), object, b) (tail call; v0 stays the registry's).
void register_object(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t vtable, std::uint32_t registry) {
    const std::uint32_t object = ctx.gpr[4];
    ctx.gpr[2] = vtable;
    put(rt, object + 8u, ctx.gpr[5]);
    put(rt, object, vtable);
    put(rt, object + 0xCu, ctx.gpr[6]);
    put(rt, object + 4u, 0u);
    std::uint32_t found;
    {
        GuestFrame frame(ctx, 0x10u);
        const GuestResult result = call_guest(rt, ctx, registry, {}, {});
        ctx.gpr[2] = result.v0;
        ctx.gpr[3] = result.v1;
        ctx.fpr[0] = result.f0;
        found = result.v0;
    }
    tail_call(ctx, 0x08B18DC4u, {found, object});
}

} // namespace

} // namespace hot_batch_157
} // namespace gt::game

#define HOT157(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_157::name, gt::ReturnKind::kind)
