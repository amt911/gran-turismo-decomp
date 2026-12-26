// New batch, main session 55: short functions the recompiler emitted, none decompiled before, written by hand as structured C
// from `tools.disasm`. Repeated shapes live in the helpers below: call-then-tail-call wrappers, "call and return this",
// virtual-call forwarders, the scope-and-convert family (a lookup object on the frame, an assert when it is null, a
// converted value assigned to the output) and the vector-destructor family. v0 is left as the original leaves it on every
// path. A tail call pops the frame first (callee-saved registers are never modified here, so they come back as they were).
// No names: none has evidence. Draft: not yet through the gate.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_55 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call as the compiler issues it: v0 / v1 / f0 keep the callee's values.
GuestResult call_full(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {},
                      std::initializer_list<float> floats = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    return call_full(rt, ctx, target, arguments).v0;
}
// `lw v1, (object); lw v0, slot(v1); jalr v0`: at the jalr v0 holds the target and v1 the vtable.
GuestResult call_virtual(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments) {
    const u32 table = word(rt, object);
    const u32 target = word(rt, table + slot);
    ctx.gpr[3] = table;
    ctx.gpr[2] = target;
    return call_full(rt, ctx, target, arguments);
}

u32 byte_at(Runtime &rt, u32 address) { return rt.memory().load8(address); }
void put_byte(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
u32 signed_half_at(Runtime &rt, u32 address) { return static_cast<u32>(static_cast<s32>(static_cast<std::int16_t>(rt.memory().load16(address)))); }

// --- one call on a0, a tail call with the same a0 (`s0 = a0; jal first; a0 = s0; j second`).
void call_then_tail(Runtime &rt, AllegrexContext &ctx, u32 first, u32 second) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, first, {self});
    }
    tail_call(ctx, second, {self});
}
// --- one call on a0, the answer is a0 (`s0 = a0; jal f; v0 = s0`).
void call_return_self(Runtime &rt, AllegrexContext &ctx, u32 target) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, target, {self});
    ctx.gpr[2] = self;
}

// --- 11-instruction table accessors: element index * 392 (`a1 * 56 * 7`) in the table at **a0.
u32 element_of(Runtime &rt, u32 holder, u32 index) {
    const u32 table = word(rt, word(rt, holder));
    return table + index * 56u * 7u;
}

// --- the class initializers of 0x08A64E60..: a byte 3/5/21 at +4 (the word's upper 24 bits cleared), the vtable at +0, a tail call on this + 8.
void tag_initializer(Runtime &rt, AllegrexContext &ctx, u32 tag, u32 vtable, u32 tail) {
    const u32 self = ctx.gpr[4];
    put_byte(rt, self + 4u, tag);
    const u32 old = word(rt, self + 4u);
    put(rt, self, vtable);
    ctx.gpr[2] = vtable;
    ctx.gpr[3] = self;
    ctx.gpr[6] = old & 0xFFu;
    put(rt, self + 4u, old & 0xFFu);
    tail_call(ctx, tail, {self + 8u});
}

// --- the scope-and-convert family. `open` fills the slot `open_slot` (frame offset 0 or 4) with an object, null-checked with

// --- the vector destructors: two vtable words, a call that fills a block, then the buffer at +0xA8 is freed
// (size = (end - begin) rounded down to a multiple of 1 << shift, alignment 4) and the base destructor runs.
void vector_destructor(Runtime &rt, AllegrexContext &ctx, u32 vtable_a, u32 vtable_b, u32 fill, u32 shift) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    put(rt, self, vtable_a);
    put(rt, self + 0x38u, vtable_b);
    call(rt, ctx, fill, {word(rt, self + 0xA8u), word(rt, self + 0xA8u + 4u), frame.at(0)});
    const u32 begin = word(rt, self + 0xA8u);
    const u32 end = word(rt, self + 0xA8u + 8u);
    const s32 count = static_cast<s32>(end - begin) >> shift;
    if (begin != 0u) call(rt, ctx, 0x08A5BC54u, {begin, static_cast<u32>(count) << shift, 4u});
    call(rt, ctx, 0x089D8D30u, {self});
}

// 0x08B82FFC: when the word at 0x08D72E4C is 1, release the four handles at 0x08D740D8 / 0x08D740EC / +4 / +8 (func_08C7ABB8) and clear
// the flags 0x08D740E4, 0x08D72E4C, 0x08D740E0; v0 = 0.
// 0x08B8A43C: func_08B8634C(a0, a1, a2, t0); then, when t0 (the size) is non-zero: copy it from a3 to (*a0) + a1 (one byte inline,
// otherwise func_08B79A88(dest, a3, size)); v0 = a0.

} // namespace
} // namespace new_batch_main_55
} // namespace gt::game

#define NEW_MAIN55(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_55::name, gt::ReturnKind::kind)
