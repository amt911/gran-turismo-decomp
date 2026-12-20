// 0x0884FF84 (a0 = result Ref slot, a1 = pointer to the Ref holding `self`): hands a copy of a block of an object to the
// native-object builder. `self` is cast by 0x088547C4 -> 0x08854718 (class getter 0x08854634; a null Ref sends the error
// 0x08A5BB7C), its member at +0x14 is read by 0x08854678, and 0x088A5D0C answers the object whose 0x1B0 bytes from +0x38
// are copied into a fresh 0x1B0-byte allocation (0x08B2B5E0). 0x08A52AB8 wraps the copy (class word at 0x08CE2D04,
// deleter 0x0884F734) into a Ref at sp, which goes to the result slot through 0x08A5BAD8 and is released; the counter at
// 0x08CE2CEC is incremented and v0 is its new value. The 0x08A5BB7C stub is a `jr ra` that leaves v0/v1/f0 alone, so
// every call goes through call_keep.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_0884FF84 {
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

void func_0884FF84(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 result_slot = ctx.gpr[4];
    const u32 self_ref = ctx.gpr[5];
    const u32 cast = frame.at(4);
    call_keep(rt, ctx, 0x088547C4u, {cast, self_ref});
    const u32 owner = word(rt, cast);
    if (owner == 0u) call_keep(rt, ctx, 0x08A5BB7Cu, {0x08C9D3BCu});
    const u32 middle = call_keep(rt, ctx, 0x08854678u, {owner}).v0;
    call_keep(rt, ctx, 0x08A5B9ECu, {cast});
    const u32 object = call_keep(rt, ctx, 0x088A5D0Cu, {middle}).v0;
    const u32 buffer = call_keep(rt, ctx, 0x08B2B5E0u, {0x1B0u}).v0;
    for (u32 offset = 0u; offset < 0x1B0u; offset += 0x10u) {
        // four words are loaded before any is stored, as the original's loop does
        const u32 w0 = word(rt, object + 0x38u + offset);
        const u32 w1 = word(rt, object + 0x38u + offset + 4u);
        const u32 w2 = word(rt, object + 0x38u + offset + 8u);
        const u32 w3 = word(rt, object + 0x38u + offset + 0xCu);
        put(rt, buffer + offset, w0);
        put(rt, buffer + offset + 4u, w1);
        put(rt, buffer + offset + 8u, w2);
        put(rt, buffer + offset + 0xCu, w3);
    }
    call_keep(rt, ctx, 0x08A52AB8u, {frame.at(0), word(rt, 0x08CE2D04u), buffer, 0xFFFFFFFFu, 0x0884F734u, 0u});
    const u32 made = word(rt, frame.at(0));
    if (result_slot != frame.at(0)) call_keep(rt, ctx, 0x08A5BAD8u, {result_slot, made});
    call_keep(rt, ctx, 0x08A5B9ECu, {frame.at(0)});
    const u32 counter = word(rt, 0x08CE2CECu) + 1u;
    put(rt, 0x08CE2CECu, counter);
    ctx.gpr[2] = counter;
}

} // namespace
} // namespace big_0884FF84
} // namespace gt::game

GT_DECOMP(0x0884FF84u, gt::game::big_0884FF84::func_0884FF84, gt::ReturnKind::Word);
