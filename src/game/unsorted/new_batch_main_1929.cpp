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
// The same for a callee that takes its first argument in $f12 and answers in $f0; v0 / v1 / f0 are left as it left them.
GuestResult call_floats(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                        std::initializer_list<float> float_arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, float_arguments);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
u32 byte_u(Runtime &rt, u32 address) { return rt.memory().load8(address); }
void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
void put16(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }
// `ll` / `sc` on one thread: the read-modify-write is the whole effect of the loop (an spurious retry changes nothing).
void increment(Runtime &rt, u32 address) { put(rt, address, word(rt, address) + 1u); }
u32 decrement(Runtime &rt, u32 address) {
    const u32 old = word(rt, address);
    put(rt, address, old - 1u);
    return old;
}

// A counted reference release: `--*[object+4]`, and when that was the last one the vtable's slots 8 and 0xC, the second
// one only if `--*[object+8]` was the last too (the object's vtable is reloaded after the first call, as the asm does).
void release_reference(Runtime &rt, AllegrexContext &ctx, u32 object) {
    if (decrement(rt, object + 4u) != 1u) return;
    call_indirect(rt, ctx, word(rt, word(rt, object) + 8u), {object});
    if (decrement(rt, object + 8u) != 1u) return;
    call_indirect(rt, ctx, word(rt, word(rt, object) + 0xCu), {object});
}
// `slot` takes `incoming`: the old reference released, the new one counted (nothing when they are the same word).
void assign_reference(Runtime &rt, AllegrexContext &ctx, u32 slot, u32 incoming) {
    if (incoming == word(rt, slot)) return;
    if (incoming != 0u) increment(rt, incoming + 4u);
    const u32 old = word(rt, slot);
    if (old != 0u) release_reference(rt, ctx, old);
    put(rt, slot, incoming);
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
