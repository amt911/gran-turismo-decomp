// 0x08A3FE08 (a0 = result Ref slot, a1 = pointer to the Ref holding the source object): clones an object. The source is
// cast to its class by 0x08A3F76C -> 0x08A3F320 (class getter 0x08A3E9A4, a null Ref sends the error 0x08A5BB7C), a new
// 0x108-byte object is built into the second Ref by 0x08A3F988, the source's member at +0x14 has its vtable method +0x10
// called and the answer becomes the new object's +0x14, and the 0xED bytes at +0x18 are copied across (a word loop when
// both addresses are 4-aligned, else a halfword loop; the result is the same bytes). The new object goes to the result
// slot through 0x08A5BAD8 and both temporary Refs are released. The 0x08A5BB7C stub is a `jr ra` that leaves v0/v1/f0
// alone, so every call goes through call_keep.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08A3FE08 {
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

void func_08A3FE08(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    const u32 result_slot = ctx.gpr[4];
    const u32 self_ref = ctx.gpr[5];
    const u32 source_ref = frame.at(0);
    const u32 clone_ref = frame.at(4);
    call_keep(rt, ctx, 0x08A3F76Cu, {source_ref, self_ref});
    call_keep(rt, ctx, 0x08A3F988u, {clone_ref});
    const u32 source = word(rt, source_ref);
    u32 clone = word(rt, clone_ref);
    if (source == 0u) {
        call_keep(rt, ctx, 0x08A5BB7Cu, {0x08CADA50u});
        clone = word(rt, clone_ref);
    }
    if (clone == 0u) call_keep(rt, ctx, 0x08A5BB7Cu, {0x08CADA84u});
    const u32 member = word(rt, source + 0x14u);
    const u32 table = word(rt, member);
    const u32 answer = call_keep(rt, ctx, word(rt, table + 0x10u), {member}).v0;
    put(rt, clone + 0x14u, answer);
    // 0xED bytes from +0x18: 0xE0 as words (or halfwords), then the 13-byte tail. Same bytes either way.
    for (u32 offset = 0x18u; offset < 0x18u + 0xEDu; ++offset)
        rt.memory().store8(clone + offset, static_cast<std::uint8_t>(rt.memory().load8(source + offset)));
    if (result_slot != clone_ref) call_keep(rt, ctx, 0x08A5BAD8u, {result_slot, word(rt, clone_ref)});
    call_keep(rt, ctx, 0x08A5B9ECu, {clone_ref});
    call_keep(rt, ctx, 0x08A5B9ECu, {source_ref});
}

} // namespace
} // namespace big_08A3FE08
} // namespace gt::game

GT_DECOMP(0x08A3FE08u, gt::game::big_08A3FE08::func_08A3FE08, gt::ReturnKind::Word);
