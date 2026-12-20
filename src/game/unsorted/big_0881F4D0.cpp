// 0x0881F4D0: an Adhoc script native (a0 = result slot, a1 = pointer to the Ref holding `self`, a2 = argc, a3 = argv),
// the accessor of the word at +0x2C of the record behind `self` (the object at self+0x14, 0x0881B068):
//   * argc > 0: the record's word = argv[0]'s Int value (vtable method +0x3C), stored at +0x2C (v0 = the value);
//   * argc <= 0: the word is wrapped in a new Int object (0x08A85B1C) and handed back through the result slot.
// `self` is cast to its class by 0x0881BD98 -> 0x0881BCEC (a null Ref sends the error 0x08A5BB7C, which leaves v0/v1/f0
// alone), so every call goes through call_keep (v0/v1/f0 as after the jal).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_0881F4D0 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

void func_0881F4D0(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    const u32 result_slot = ctx.gpr[4];
    const u32 self_ref = ctx.gpr[5];
    const u32 argc = ctx.gpr[6];
    const u32 argv = ctx.gpr[7];
    if (static_cast<s32>(argc) > 0) {
        const u32 cast = frame.at(8);
        call_keep(rt, ctx, 0x0881BD98u, {cast, self_ref});
        const u32 owner = word(rt, cast);
        if (owner == 0u) call_keep(rt, ctx, 0x08A5BB7Cu, {0x08C98F48u});
        const u32 record = call_keep(rt, ctx, 0x0881B068u, {owner}).v0;
        call_keep(rt, ctx, 0x08A5B9ECu, {cast});
        const u32 object = word(rt, argv);
        if (object == 0u) call_keep(rt, ctx, 0x08A5BB7Cu, {0x08C98EFCu});
        const u32 table = word(rt, object);
        ctx.gpr[3] = table;
        const u32 value = call_keep(rt, ctx, word(rt, table + 0x3Cu), {object}).v0;
        put(rt, record + 0x2Cu, value);
        ctx.gpr[2] = value;
        return;
    }
    const u32 cast = frame.at(4);
    call_keep(rt, ctx, 0x0881BD98u, {cast, self_ref});
    const u32 owner = word(rt, cast);
    if (owner == 0u) call_keep(rt, ctx, 0x08A5BB7Cu, {0x08C98F48u});
    const u32 record = call_keep(rt, ctx, 0x0881B068u, {owner}).v0;
    call_keep(rt, ctx, 0x08A5B9ECu, {cast});
    call_keep(rt, ctx, 0x08A85B1Cu, {frame.at(0), word(rt, record + 0x2Cu)});
    const u32 made = word(rt, frame.at(0));
    if (result_slot != frame.at(0)) call_keep(rt, ctx, 0x08A5BAD8u, {result_slot, made});
    call_keep(rt, ctx, 0x08A5B9ECu, {frame.at(0)});
}

} // namespace
} // namespace big_0881F4D0
} // namespace gt::game

GT_DECOMP(0x0881F4D0u, gt::game::big_0881F4D0::func_0881F4D0, gt::ReturnKind::Word);
