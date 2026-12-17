// big functions batch 7: 0x08914268 (5284 bytes, 1321 instructions), the batch's only function, written by hand
// from `tools.disasm` as structured C. Shapes, since nothing here has a name with evidence:
//  - a0 (`self`) is the updated object. Bytes steer it: +0x28 "already initialised", +0x2A "update requested",
//    +0x2C..+0x2F mode selectors (a signed `kind` at +0x2D, a switch key at +0x2F) and +0x30 a child count. Floats live
//    at +0x114..+0x1B0, child objects at +0xD4, +0xDC..+0x10C and +0x1B0, three groups of four 0x40-byte slots run from
//    +0x800, and +0x120/+0x138/+0x150/+0x168/+0x180/+0x7E4/+0x7F0 hold floats the children are driven with.
//  - a1 (`helper`) is configured by the 0x08AB89xx calls (two rectangles and a centre through the stack) and read by the
//    0x08911Fxx calls.
//  - a2 (`owner`) is queried through its vtable (slots 0x10, 0x14, 0x18, 0x38, 0x40, 0x44, 0x7C, 0x8C, 0xA8, 0xAC,
//    0xB0, 0x110); the children at +0xD4..+0x10C and the ones the entries hold answer slots 0x28, 0x30, 0x34, 0x44,
//    0x48, 0x4C, 0x50 and 0x54.
//  Every exit ends with 0x08B3457C(self) and v0 is its result. Two loops read a table of 0x798-byte entries whose slot
//  index comes from a bit mask byte at +0x281. No name has evidence, so the function keeps its address.
// Verified by the hand-built recipes of config/synth_corpus/08914268.txt (the generated inputs never form a valid helper/owner pair).
// Fixed against the asm while shaping: the second body's three entries walk the stack array sp+0x48/+0x50/+0x58 (and the alphas at +0x4C/+0x54/+0x5C)
// through the pointer kept at sp+0xF0, which the draft read at index 0 every time.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08914268 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call as the compiler issues it: v0, v1 and f0 keep the callee's values afterwards.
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
float call_float(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                 std::initializer_list<float> floats = {}) {
    return call_full(rt, ctx, target, arguments, floats).f0;
}

// `lw v1, (object); lw v0, slot(v1); jalr v0`: at the jalr v1 holds the table and v0 the target.
GuestResult on_table_in_v1(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments,
                           std::initializer_list<float> floats = {}) {
    const u32 table = word(rt, object);
    const u32 target = word(rt, table + slot);
    ctx.gpr[3] = table;
    ctx.gpr[2] = target;
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
// The same call issued the other way round: `lw v0, (object); lw v1, slot(v0); jalr v1`.
GuestResult on_table_in_v0(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments,
                           std::initializer_list<float> floats = {}) {
    const u32 table = word(rt, object);
    const u32 target = word(rt, table + slot);
    ctx.gpr[2] = table;
    ctx.gpr[3] = target;
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

u32 byte_at(Runtime &rt, u32 address) { return rt.memory().load8(address); }
void put_byte(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
s32 signed_byte(Runtime &rt, u32 address) { return static_cast<std::int8_t>(rt.memory().load8(address)); }

// The `c.lt` / `bc1tl` pair that keeps a value between 0.05 and 4: below the floor it is the floor, and anything that is
// not below 4 (a NaN included, `c.lt` being false) becomes 4.
float clamp_0_05_4(float value) {
    if (value < 0.05f) return 0.05f;
    if (value < 4.0f) return value;
    return 4.0f;
}

// The FPU's neg.s flips the sign bit even of a NaN, and add.s/div.s keep the host's operand order for NaNs; kept out of
// line so the compiler cannot fold `a + -b` into `a - b` (that changes a NaN's sign).
[[gnu::noinline]] float neg_s(float value) {
    return std::bit_cast<float>(std::bit_cast<std::uint32_t>(value) ^ 0x80000000u);
}
[[gnu::noinline]] float add_s(float a, float b) { return a + b; }
[[gnu::noinline]] float div_s(float a, float b) { return a / b; }

// A child the body turns off: `f12 = 0; lw v0, (child); lw v1, 0x48(v0); jalr v1` then slot 0x54.
void quench(Runtime &rt, AllegrexContext &ctx, u32 child) {
    if (child == 0u) return;
    on_table_in_v1(rt, ctx, child, 0x48u, {child}, {0.0f});
    on_table_in_v1(rt, ctx, child, 0x54u, {child});
}

// a1 and a2 are spilled at sp+0x10C / sp+0x110 and re-read from there at every use (a callee can change the slots).
u32 spilled_helper(Runtime &rt, GuestFrame &frame) { return word(rt, frame.at(0x10Cu)); }
u32 spilled_owner(Runtime &rt, GuestFrame &frame) { return word(rt, frame.at(0x110u)); }

// The callee-saved registers the prologue stores at sp+0x130.. and the epilogue (0x089156D0) reloads, ra and $f20-$f23.
struct FrameSaves {
    FrameSaves(Runtime &runtime, AllegrexContext &context, GuestFrame &stack_frame)
        : rt(runtime), ctx(context), frame(stack_frame) {
        put(rt, frame.at(0x154u), ctx.gpr[31]);
        put(rt, frame.at(0x150u), ctx.gpr[30]);
        put(rt, frame.at(0x14Cu), ctx.gpr[23]);
        put(rt, frame.at(0x148u), ctx.gpr[22]);
        put(rt, frame.at(0x144u), ctx.gpr[21]);
        put(rt, frame.at(0x140u), ctx.gpr[20]);
        put(rt, frame.at(0x13Cu), ctx.gpr[19]);
        put(rt, frame.at(0x138u), ctx.gpr[18]);
        put(rt, frame.at(0x134u), ctx.gpr[17]);
        put(rt, frame.at(0x130u), ctx.gpr[16]);
        put(rt, frame.at(0x16Cu), std::bit_cast<u32>(ctx.fpr[23]));
        put(rt, frame.at(0x168u), std::bit_cast<u32>(ctx.fpr[22]));
        put(rt, frame.at(0x164u), std::bit_cast<u32>(ctx.fpr[21]));
        put(rt, frame.at(0x160u), std::bit_cast<u32>(ctx.fpr[20]));
    }
    ~FrameSaves() {
        ctx.gpr[31] = word(rt, frame.at(0x154u));
        ctx.gpr[30] = word(rt, frame.at(0x150u));
        ctx.gpr[23] = word(rt, frame.at(0x14Cu));
        ctx.gpr[22] = word(rt, frame.at(0x148u));
        ctx.gpr[21] = word(rt, frame.at(0x144u));
        ctx.gpr[20] = word(rt, frame.at(0x140u));
        ctx.gpr[19] = word(rt, frame.at(0x13Cu));
        ctx.gpr[18] = word(rt, frame.at(0x138u));
        ctx.gpr[17] = word(rt, frame.at(0x134u));
        ctx.gpr[16] = word(rt, frame.at(0x130u));
        ctx.fpr[23] = std::bit_cast<float>(word(rt, frame.at(0x16Cu)));
        ctx.fpr[22] = std::bit_cast<float>(word(rt, frame.at(0x168u)));
        ctx.fpr[21] = std::bit_cast<float>(word(rt, frame.at(0x164u)));
        ctx.fpr[20] = std::bit_cast<float>(word(rt, frame.at(0x160u)));
    }
    Runtime &rt;
    AllegrexContext &ctx;
    GuestFrame &frame;
};

// 0x08914268 (a0 = the object, a1 = the helper object, a2 = the owner object): one update. Every exit ends with
// 0x08B3457C(a0); v0 is its result.

} // namespace
} // namespace big_08914268
} // namespace gt::game

#define BIG08914268(address, name, kind) GT_DECOMP(address, gt::game::big_08914268::name, gt::ReturnKind::kind)
