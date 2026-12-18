// Big function 0x08A8ED98: structured C written from tools/disasm and repaired against the asm (equiv drafts, 2026-12-16).
// 0x08A8ED98: the deleting variant of 0x08A8EA78: the same teardown, then 0x08A5BC54(this, 0x7C, 4) frees the object.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08A8ED98 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
void put_byte(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
void put_half(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }

// A constructor-shaped teardown: the vtable word goes to this, two 4-byte records are filled by calls and then torn down, the list
// head at this+0x74 is released unless it is the empty sentinel, and the members are destroyed in order. The last call is the result.
// 08A8ED98 and 08A8EC08 are the same code at two addresses.
void teardown_chain(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x30u);
    const u32 rec_a = frame.at(0x8u);
    const u32 rec_b = frame.at(0x4u);
    const u32 flag = frame.at(0x1u);
    const u32 half = frame.at(0x2u);

    put(rt, self, 0x08CCD480u);
    call(rt, ctx, 0x08AAE204u, {rec_a, 0x08CF6ED8u});
    const u32 left_rec_a = word(rt, rec_a);  // a1, loaded in the beq delay slot
    if (self + 0x20u != rec_a) call(rt, ctx, 0x08A5BAD8u, {self + 0x20u, left_rec_a});
    call(rt, ctx, 0x08A5B9ECu, {rec_a, left_rec_a});  // a1 still holds it when the call above was skipped

    call(rt, ctx, 0x08AAE204u, {rec_b, 0x08CF6ED8u});
    const u32 left_rec_b = word(rt, rec_b);  // a1, loaded in the beq delay slot
    if (self + 0x24u != rec_b) call(rt, ctx, 0x08A5BAD8u, {self + 0x24u, left_rec_b});
    call(rt, ctx, 0x08A5B9ECu, {rec_b, left_rec_b});  // a1 still holds it when the call above was skipped

    const u32 list = word(rt, self + 0x74u);
    const u32 node = list - 0xCu;
    if (node != 0x08D74FD0u) {
        const u32 r = call(rt, ctx, 0x08B60804u, {list - 4u, 0xFFFFFFFFu});
        if (static_cast<s32>(r) <= 0) call(rt, ctx, 0x08B8542Cu, {node, half});
    }

    call(rt, ctx, 0x08C2AB00u, {self + 0x6Cu});
    call(rt, ctx, 0x08C2AB4Cu, {self + 0x64u});
    call(rt, ctx, 0x08C2AB4Cu, {self + 0x5Cu});
    call(rt, ctx, 0x08C2AB98u, {self + 0x54u});

    const u32 first = word(rt, self + 0x44u);
    call(rt, ctx, 0x08C2AA30u, {first, word(rt, self + 0x48u), flag});
    const u32 first_after = word(rt, self + 0x44u);
    const u32 last = word(rt, self + 0x4Cu);
    if (first_after != 0u) {
        const u32 bytes = static_cast<u32>(static_cast<s32>(last - first_after) >> 2) << 2;  // a0 is re-read after the call
        call(rt, ctx, 0x08A5BC54u, {first_after, bytes, 4u});
    }
    call(rt, ctx, 0x08C2B458u, {self + 0x3Cu});
    call(rt, ctx, 0x08C2B458u, {self + 0x34u});
    call(rt, ctx, 0x08A5B9ECu, {self + 0x30u});
    call(rt, ctx, 0x08C2AF5Cu, {self + 0x28u});
    call(rt, ctx, 0x08A5B9ECu, {self + 0x24u});
    call(rt, ctx, 0x08A5B9ECu, {self + 0x20u});

    const u32 head = word(rt, self + 0x14u);
    const u32 head_end = word(rt, self + 0x18u);
    call(rt, ctx, 0x08C2AD44u, {head, head_end, frame.at(0x0u)});
    const u32 head_first = word(rt, self + 0x14u);
    if (head_first != 0u) {
        const u32 bytes = static_cast<u32>(static_cast<s32>(word(rt, self + 0x1Cu) - head_first) >> 2) << 2;
        call(rt, ctx, 0x08A5BC54u, {head_first, bytes, 4u});
    }
    call(rt, ctx, 0x08A780B0u, {self});
    ctx.gpr[2] = call(rt, ctx, 0x08A5BC54u, {self, 0x7Cu, 4u});
}

void func_08A8ED98(Runtime &rt, AllegrexContext &ctx) { teardown_chain(rt, ctx); }

} // namespace
} // namespace big_08A8ED98
} // namespace gt::game

GT_DECOMP(0x08A8ED98u, gt::game::big_08A8ED98::func_08A8ED98, gt::ReturnKind::Word);
