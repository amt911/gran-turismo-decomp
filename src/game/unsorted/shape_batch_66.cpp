// shape_batch_66: one function per code shape that had no decompiled sibling (tools.function_list added them on 2026-12-22). Written from the asm;
// the siblings that differ only in constants are written by tools.family_clone from these bodies.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace shape_batch_66 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call that leaves v0 (and v1) as the callee did.
[[maybe_unused]] u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    return result.v0;
}
} // namespace

// Walks a linked list of entries, copying a 0x40-byte table row into each; when an entry's count
// is >= 0x16 and its bytes 0x13/0x14 match 0x58, refreshes those two bytes from the language string.
void func_08805238(Runtime &rt, AllegrexContext &ctx) {
    const gt::GuestFrame frame(ctx, 0x20u);
    const u32 code = call(rt, ctx, 0x08B49634u, {word(rt, 0x08D69524u)});
    const u32 length = call(rt, ctx, 0x08B35F60u, {code});
    if (static_cast<s32>(length) < 2) return;
    u32 source = 0x08CDC5C8u;
    u32 next = 0x08CDC5B8u;
    for (u32 text = word(rt, 0x08CDC5B4u); text != 0u; text = word(rt, next), next += 4u) {
        call(rt, ctx, 0x08B7C830u, {text, word(rt, source), 0x40u});
        source += 4u;
        if (static_cast<s32>(call(rt, ctx, 0x08B35F60u, {text})) < 0x16) continue;
        if (rt.memory().load8(text + 0x13u) != 0x58u || rt.memory().load8(text + 0x14u) != 0x58u) continue;
        rt.memory().store8(text + 0x13u, rt.memory().load8(code));
        rt.memory().store8(text + 0x14u, rt.memory().load8(code + 1u));
    }
}

// Sets up an object's sub-block at +0x20, runs its virtual +0x30, then dispatches a list of
// handlers at +0x300 (or none) through their vtable +0x8.
void func_088A3988(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    const u32 sub = self + 0x20u;
    call_guest(rt, ctx, 0x088AA230u, {sub}, {std::bit_cast<float>(0x3C888889u)});
    rt.memory().store8(sub + 0x18u, rt.memory().load8(self + 0x269u));
    if (call(rt, ctx, 0x088A3844u, {self}) == 0u) {
        call(rt, ctx, 0x088A81A0u, {self + 0x318u, sub});
    }
    const u32 vtable = word(rt, self);
    call_indirect(rt, ctx, word(rt, vtable + 0x30u), {self, 0u});
    const u32 target = word(rt, self + 0x1E4u);
    if (target != 0u) {
        rt.memory().store8(target + 0x43Eu, rt.memory().load8(self + 0x2F8u));
    }
    if (call(rt, ctx, 0x088A3844u, {self}) != 0u) return;
    s32 count = static_cast<s32>(word(rt, self + 0x310u));
    for (s32 index = 0; index < count; ++index) {
        const u32 handler = word(rt, self + 0x300u + static_cast<u32>(index) * 4u);
        if (handler == 0u) continue;
        call_indirect(rt, ctx, word(rt, word(rt, handler) + 0x8u), {handler, word(rt, self + 0x18u), self, sub, self + 0x270u});
        count = static_cast<s32>(word(rt, self + 0x310u));  // a handler may add or remove some
    }
    ctx.gpr[2] = 0u;  // the loop's last comparison
}

// For 0x20 slots at +0x12B0 (stride 0x418): lock a mutex, either poll the slot's descriptor or run
// a timed wait until done or ten failures, clearing the slot and unlocking each time.
void func_08B31600(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x40u);
    const u32 self = ctx.gpr[4];
    const u32 mutex = self + 0x8FCu;
    u32 slot = self + 0x12B0u;
    for (u32 i = 0u; i < 0x20u; i += 1u, slot += 0x418u) {
        const u32 field = slot + 8u;
        if (word(rt, slot + 0x410u) == 0u) continue;
        const u32 a2 = word(rt, slot + 0x8u);
        const u32 a3 = word(rt, slot + 0xCu);
        if (call(rt, ctx, 0x08B2F704u, {self, a2, a3}) != 0u) continue;
        const u32 a3b = word(rt, slot + 0xCu);
        const u32 t0 = slot + 0x10u;
        const u32 t1 = word(rt, slot + 0x410u);
        const u32 t2 = word(rt, slot + 0x414u);
        const u32 out = frame.at(0x10u);
        put(rt, frame.at(4u), out);
        rt.memory().store8(out, 0u);
        put(rt, frame.at(0u), 0u);
        if (call(rt, ctx, 0x08B30660u, {self, a2, a3b, t0, t1, t2, 0u, 0u}) != 0u) {
            call(rt, ctx, 0x08B344E0u, {mutex});
            put(rt, field, 0u);
            put(rt, field + 4u, 0u);
            call(rt, ctx, 0x08B36018u, {slot + 0x10u, 0u, 0x400u});
            put(rt, field + 0x408u, 0u);
            put(rt, field + 0x40Cu, 0u);
            put(rt, field + 0x410u, 0u);
            call(rt, ctx, 0x08B3457Cu, {mutex});
        } else {
            call(rt, ctx, 0x08B344E0u, {mutex});
            if (rt.memory().load8(frame.at(0x10u)) == 0u) {
                const u32 failures = word(rt, slot + 0x418u) + 1u;
                put(rt, slot + 0x418u, failures);
            }
            if (static_cast<s32>(word(rt, slot + 0x418u)) >= 0xA) {
                put(rt, field, 0u);
                put(rt, field + 4u, 0u);
                call(rt, ctx, 0x08B36018u, {slot + 0x10u, 0u, 0x400u});
                put(rt, field + 0x408u, 0u);
                put(rt, field + 0x40Cu, 0u);
                put(rt, field + 0x410u, 0u);
            }
            call(rt, ctx, 0x08B3457Cu, {mutex});
        }
    }
    ctx.gpr[2] = 0x20u;  // the loop bound
}

} // namespace shape_batch_66
} // namespace gt::game


#define SHAPE66(address, name, kind) GT_DECOMP(address, gt::game::shape_batch_66::name, gt::ReturnKind::kind)
SHAPE66(0x08805238u, func_08805238, Void);
SHAPE66(0x088A3988u, func_088A3988, Word);
SHAPE66(0x08B31600u, func_08B31600, Word);
