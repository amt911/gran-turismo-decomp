// 0x08B62260: the C++ runtime's end-of-catch (__cxa_end_catch of GCC 3.3's libsupc++), hand-written from `tools.disasm`.
// Evidence for the name: the class word it checks is "GNUCC++\0" (0x432B2B00 / 0x474E5543), it works on the thread's caught-exception
// stack returned by 0x08B62178, and it hands the exception to the unwinder's delete routine 0x08B733F0 (cleanup pointer at +8).
//
// Exception header: +0x10 next caught, +0x14 handler count (negative while rethrown), +0x30 the unwinder's part (class word, cleanup).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>

namespace gt::game {
namespace walls_f1 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

constexpr u32 kCaughtStack = 0x08B62178u;      // () -> &top of the caught-exception stack
constexpr u32 kDeleteException = 0x08B733F0u;  // (unwinder part)
constexpr u32 kTerminate = 0x08B6459Cu;        // never returns
constexpr u32 kClassLow = 0x432B2B00u;         // "\0++C"
constexpr u32 kClassHigh = 0x474E5543u;        // "CUNG"

void func_08B62260(Runtime &rt, AllegrexContext &ctx) {
    u32 exception = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 top = call_guest(rt, ctx, kCaughtStack, {}, {}).v0;
        ctx.gpr[2] = top;
        const u32 header = word(rt, top);
        if (header == 0u) return;

        if (word(rt, header + 0x30u) != kClassLow || word(rt, header + 0x34u) != kClassHigh) {
            // Another language's exception: it cannot be stacked, so the stack is empty now.
            put(rt, top, 0u);
        } else {
            const s32 handlers = static_cast<s32>(word(rt, header + 0x14u));
            if (handlers < 0) {
                // It was rethrown: count towards zero, and only leave the stack; the new throw owns the object.
                const s32 left = handlers + 1;
                put(rt, header + 0x14u, static_cast<u32>(left));
                ctx.gpr[2] = static_cast<u32>(handlers);
                if (left == 0) {
                    const u32 next = word(rt, header + 0x10u);
                    ctx.gpr[2] = next;
                    put(rt, top, next);
                }
                return;
            }
            const s32 left = handlers - 1;
            if (left < 0) {
                (void)call_guest(rt, ctx, kTerminate, {}, {});
                return;
            }
            if (left > 0) {
                put(rt, header + 0x14u, static_cast<u32>(left));
                ctx.gpr[2] = static_cast<u32>(handlers);
                return;
            }
            put(rt, top, word(rt, header + 0x10u));
        }
        exception = header + 0x30u;
    }
    tail_call(ctx, kDeleteException, {exception});
}

}  // namespace
}  // namespace walls_f1
}  // namespace gt::game

GT_DECOMP(0x08B62260u, gt::game::walls_f1::func_08B62260, gt::ReturnKind::Void);
