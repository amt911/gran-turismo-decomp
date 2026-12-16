// New batch main-3463 (draft, for proof). Structured C from tools.disasm; each body follows its asm path by path.
// Verified later by tools.equiv (formal proof against the original asm), not by a route.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_3463_f17 {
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
s32 signed_byte(Runtime &rt, u32 a) { return static_cast<std::int8_t>(rt.memory().load8(a)); }
u32 unsigned_byte(Runtime &rt, u32 a) { return static_cast<std::uint8_t>(rt.memory().load8(a)); }

// func_08985E1C (204 bytes): quoted-string writer. Emits '"', then each byte of the string object
// at *a1 (length at -0xC) with '"' and '\' escaped, then '"'. Tail-calls the last emit.
void func_08985E1C(Runtime &rt, AllegrexContext &ctx) {
    const u32 sink = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x20u);
        const u32 holder = ctx.gpr[5];
        call(rt, ctx, 0x089EC7BCu, {sink, 0x22u});
        u32 data = word(rt, holder);
        const s32 count = static_cast<s32>(word(rt, data - 0xCu));
        if (count > 0) {
            s32 i = 0;
            for (;;) {
                if (signed_byte(rt, data + static_cast<u32>(i)) == 0x22) {
                    call(rt, ctx, 0x089EC7BCu, {sink, 0x5Cu});
                    data = word(rt, holder);
                }
                if (signed_byte(rt, data + static_cast<u32>(i)) == 0x5C) {
                    call(rt, ctx, 0x089EC7BCu, {sink, 0x5Cu});
                    data = word(rt, holder);
                }
                const u32 out = static_cast<u32>(signed_byte(rt, data + static_cast<u32>(i)));
                ++i;
                call(rt, ctx, 0x089EC7BCu, {sink, out});
                if (count == i) break;
                data = word(rt, holder);
            }
        }
    }
    // The epilogue pops the frame, then the closing quote is a tail call (`j`, with the sp restore in its delay slot).
    tail_call(ctx, 0x089EC7BCu, {sink, 0x22u});
}

// func_08B59CA4 (200 bytes): walks the 16-byte record chain at +0x0..+0x205 of the object (a0) for key a1.
// Returns the record's word at +8 when found at the current index or after the chain; else 0.
// When the match is a different index than the current one, two helpers reconcile it first.

// func_08B4211C (232 bytes): teardown of the object at a0: two sub-objects, the 0xB0 owner (two virtual
// calls, then a release), a pending slot at 0x930, then a tail call to func_08B3457C with a0 = self + 0x12C.

}  // namespace
}  // namespace new_batch_main_3463_f17
}  // namespace gt::game

#define NEWM(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_3463_f17::name, gt::ReturnKind::kind)
NEWM(0x08985E1Cu, func_08985E1C, Word);
