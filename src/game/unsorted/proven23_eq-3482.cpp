// New batch main-3482 (draft for the formal proof, tools.equiv). Structured C from tools.disasm.
// Drafted: func_08B2CF88 (544 bytes). Skipped (not drafted): 08AA553C (byte-string loops), 08C728CC (dynamic sp adjust,
// virtual calls through the object), 08AA15C0 (many stack-local records), 08936A00 (format parser with table walks),
// 08B07FB4 and 089C3E4C (float returns from calls, which the call helper does not carry).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_3482_p23 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// Arguments: a0 = heap, a1 = ptr (a block payload; the header sits 0x10 below it), a2 = size, a3 = tag.
// Returns the payload pointer on success (or 0 when no block was found).
void func_08B2CF88(Runtime &rt, AllegrexContext &ctx) {
    const u32 heap = ctx.gpr[4];
    const u32 ptr = ctx.gpr[5];
    const u32 size = ctx.gpr[6];
    const u32 tag = ctx.gpr[7];
    if (ptr == 0u) {
        tail_call(ctx, 0x08B2CB18u, {heap, size, tag});
        return;
    }
    u32 result = 0u;
    {
        GuestFrame frame(ctx, 0x30u);
        const u32 block = ptr - 0x10u;
        if (call(rt, ctx, 0x08B2C780u, {heap, block}) != 0u) {
            call(rt, ctx, 0x08B34D40u, {heap + 0x58u});
            const u32 rounded = (size + 0xFu) & ~0xFu;
            const u32 need = rounded + 0x10u;
            u32 s0 = 0u;
            const u32 next = word(rt, block + 4u);
            const u32 gap = next - block;
            if (gap < need) {
                if (next >= word(rt, heap + 8u)) {
                    s0 = 0u;
                } else if (word(rt, next + 8u) == 0xFFFFFFFFu) {
                    s0 = 0u;
                } else {
                    call(rt, ctx, 0x08B2C720u, {heap, next});
                    call(rt, ctx, 0x08B2C484u, {heap, block, next});
                    const u32 after = word(rt, block + 4u) - block;
                    if (after < need) {
                        s0 = 0u;
                    } else if (after < rounded + 0x30u) {
                        s0 = ptr;
                    } else {
                        const u32 fresh = call(rt, ctx, 0x08B2C42Cu, {heap, block, need});
                        call(rt, ctx, 0x08B2C504u, {heap, fresh});
                        s0 = ptr;
                    }
                }
            } else if (gap < rounded + 0x30u) {
                s0 = ptr;
            } else {
                const u32 r = call(rt, ctx, 0x08B2C42Cu, {heap, block, need});
                s0 = word(rt, r + 4u);
                if (s0 < word(rt, heap + 8u) && word(rt, s0 + 8u) != 0xFFFFFFFFu) {
                    call(rt, ctx, 0x08B2C720u, {heap, s0});
                    call(rt, ctx, 0x08B2C484u, {heap, r, s0});
                }
                call(rt, ctx, 0x08B2C504u, {heap, r});
                s0 = ptr;
            }
            call(rt, ctx, 0x08B34D80u, {heap + 0x58u});
            if (s0 != 0u) {
                result = s0;
            } else {
                const u32 v = call(rt, ctx, 0x08B2CB18u, {heap, need, tag});
                s0 = v;
                if (v != 0u) {
                    call(rt, ctx, 0x08B79A88u, {v, ptr, word(rt, block + 4u) - block - 0x10u});
                }
                call(rt, ctx, 0x08B2CE7Cu, {heap, ptr});
                result = s0;
            }
        }
    }
    ctx.gpr[2] = result;
}

}  // namespace

#define NEWM(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_3482_p23::name, gt::ReturnKind::kind)
NEWM(0x08B2CF88u, func_08B2CF88, Word);

}  // namespace new_batch_main_3482_p23
}  // namespace gt::game
