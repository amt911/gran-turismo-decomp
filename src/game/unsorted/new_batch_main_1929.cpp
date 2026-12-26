// New batch main 1929: three constructors, a reference-assignment pair, a table-check chain and one float path, hand-written
// from `tools.disasm` as structured C. Delay slots are read as "before the branch / call"; v0 ends as the asm leaves it (the
// last call's result where a constructor ends on one). s0-s7 and f20-f22 are never written here, so the values the originals
// save in the prologue and restore in the epilogue are the caller's, untouched.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_1929 {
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
// 0x088FED3C (a0 = owner): 0x08963418 fills two references at sp+8 / sp+0x10; they are assigned to owner+0x14 and owner+0x1C
// (with the words at owner+0x10 / owner+0x18 stored first, in the branch delay slots), the temporaries released, and
// owner+0xB set to 1. v0 = 1 on every path.

// 0x089335F0 (a0 = object): 0x089368DC(0x089363FC(), a1, object[off], object[off + 4]) for the fifteen pairs at +0x18, +0x20,
// +0x28, +0x30, +0x38, +0x40, +0x48, +0x50, +0x58, +0x60, +0x68, +0x78, +0xA8, +0xD8 and +0xE0; the first false answer ends
// it with 0, all fifteen true give 1.
void func_089335F0(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 object = ctx.gpr[4];
    static constexpr u32 kOffsets[] = {0x18u, 0x20u, 0x28u, 0x30u, 0x38u, 0x40u, 0x48u, 0x50u,
                                       0x58u, 0x60u, 0x68u, 0x78u, 0xA8u, 0xD8u, 0xE0u};
    u32 answer = 1u;
    for (const u32 offset : kOffsets) {
        const u32 first = word(rt, object + offset);
        const u32 second = word(rt, object + offset + 4u);
        const u32 table = call(rt, ctx, 0x089363FCu);
        if (call(rt, ctx, 0x089368DCu, {table, ctx.gpr[5], first, second}) == 0u) {
            answer = 0u;
            break;
        }
    }
    ctx.gpr[3] = answer;
    ctx.gpr[2] = answer;
}

// 0x08915970 (a0 = owner, a1 = table index, a2 = record index, a3 = out word, t0 = out float): looks the flag bit of a1's
// table word up in the record 0x08955300(owner, a2) selects (its byte at +0xE9); a clear bit answers 0, the indices 1 / 4 / 6
// / 7 tail call, the record's byte at +0x10C decides between the 1.0 fallback and the two 0x08CF1E40 / 0x08CF1C30 tables.

} // namespace
} // namespace new_batch_main_1929
} // namespace gt::game

#define NEW1929(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_1929::name, gt::ReturnKind::kind)
NEW1929(0x089335F0u, func_089335F0, Word);
