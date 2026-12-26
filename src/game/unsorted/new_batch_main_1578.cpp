// New batch main 1578 (draft, unverified). Structured C from tools.disasm, one function per address.
// Each function's asm is quoted next to it; v0 is set on every exit path; delay slots run before the call.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_1578 {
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
u32 half(Runtime &rt, u32 address) { return static_cast<u32>(rt.memory().load16(address)); }
u32 byte_at(Runtime &rt, u32 address) { return static_cast<u32>(rt.memory().load8(address)); }
u32 bswap(u32 value) { return __builtin_bswap32(value); }

// Shared by 08A93944, 08A979A0, 08A9855C, 08A9BA28, 08AAF6B4, 08AB3E48 (they differ only in `first`):
// item = *(a1); item == 0 -> 0. x = first(a0, a1); g(item, x) == 0 -> 0. Else h(a0, *(a1)) and 1.
void chain_check(Runtime &rt, AllegrexContext &ctx, u32 first) {
    const u32 self = ctx.gpr[4];
    const u32 pointer = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    const u32 item = word(rt, pointer);
    if (item == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    const u32 x = call(rt, ctx, first, {self, pointer});
    if (call(rt, ctx, 0x08A76F20u, {item, x}) == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    call(rt, ctx, 0x08A5BAD8u, {self, word(rt, pointer)});
    ctx.gpr[2] = 1u;
}

// 0x08AF9D84: found = 0x08C422AC(table, table + 4 * half(a0+0x2A)) with table = word(a0+0x54) (0 when none);
// the element is the word at `found`; it answers when half(element+4) == a1, else 0.

// 0x08B5A204: idx = 0x08B5A018(a0..a3); slot = a0 + (idx << 4). If idx != 0xFF: slot+0xC = a2 (before the call),
// 0x08B59B7C(a0, a0+0x204, 3, idx), then v0 = word(slot+8). Otherwise v0 = 0.

// 0x0889836C: *a0 = 0x08CC20A8; a0+0x38 (if non-null) gets slot 1 called; a0+0x30 (if non-null) gets slot 1 called
// and its result is v0 (0 otherwise); a0+0x38 and a0+0x30 are cleared; tail call 0x088F897C(a0).

// 0x08AAD580: 0x08AACE40(a0, 0); 0x08B28DC4(a0+0x84); 0x08C345A8(a0+0x68, word(a0+0x70)). If a0 != 0 and a0 != a0+0x68:
// 26 times { 0x08A69D68(cursor); cursor -= 4 } with cursor starting at a0+0x64.

// 0x08882D4C: as 0x08874258 with vtable 0x08CC1460 and first call 0x08882854(word(a0+0xC), word(a0+8)).

} // namespace
} // namespace new_batch_main_1578
} // namespace gt::game

#define NEW1578(address, name) GT_DECOMP(address, gt::game::new_batch_main_1578::name, gt::ReturnKind::Word)
