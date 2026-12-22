// Main-session batch 925: re-drafts of thirty short functions whose earlier drafts did not match the original (or
// were skipped), written as structured C from `tools.disasm`. Four shapes dominate:
//   * a singleton accessor: a getter fills a holder on the stack, the holder's word is the object (null trips the
//     assert), the action runs on it (or on the word at object + offset) and the holder's destructor releases it;
//   * a walk over a global intrusive list that calls a virtual per node (v0 starts as the load's `lui` half);
//   * a short body of calls where a callee's result picks the path;
//   * the "release every node of a circular list" loop.
// No names: none has evidence in this batch's own code.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_925_p5 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call with the argument registers set like the original sets them before the jal (a0-a3, t0-t3 in order):
// what the callee does not take stays as the caller had it; v0 / v1 / f0 afterwards are the callee's.
u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

// The `lui` half of an absolute address whose `lo` is added as a signed 16-bit immediate.
constexpr u32 high_half(u32 address) { return (address + 0x8000u) & 0xFFFF0000u; }

// s0 / s1 are callee-saved: the original keeps values in them across the calls and gives the caller's back.
struct SavedS0 {
    AllegrexContext &ctx;
    u32 value;
    explicit SavedS0(AllegrexContext &c) : ctx(c), value(c.gpr[16]) {}
    ~SavedS0() { ctx.gpr[16] = value; }
};
struct SavedS1 {
    AllegrexContext &ctx;
    u32 value;
    explicit SavedS1(AllegrexContext &c) : ctx(c), value(c.gpr[17]) {}
    ~SavedS1() { ctx.gpr[17] = value; }
};

// The singleton accessor: getter(holder) fills the holder at sp; object = word(holder), asserted against `message`
// when null; `action` runs on object + offset (or, with `through_pointer`, on the word at object + offset); the
// holder is destroyed. v0 / v1 / f0 are the destructor's.
void held_object_call(Runtime &rt, AllegrexContext &ctx, u32 getter, u32 message, u32 action, u32 offset,
                      bool through_pointer) {
    SavedS0 saved(ctx);
    GuestFrame frame(ctx, 0x20u);
    const u32 holder = frame.at(0u);
    call_set(rt, ctx, getter, {holder});
    const u32 object = word(rt, holder);
    ctx.gpr[16] = object;
    ctx.gpr[4] = message;  // `lui/addiu a0, message`, before the branch
    if (object == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {message});
    call_set(rt, ctx, action, {through_pointer ? word(rt, object + offset) : object + offset});
    call_set(rt, ctx, 0x08A5B9ECu, {holder});
}

// A walk over the global intrusive list whose head is the word at `head`: for every node the object at
// node + object_offset has the virtual at `slot` of its vtable called with the object; the next node is the word at
// node + next_offset. v0 starts as the head load's `lui` half (what the original returns when the list is empty) and
// v1 ends as the last next pointer (zero when the walk ends).
void walk_list(Runtime &rt, AllegrexContext &ctx, u32 head, u32 object_offset, u32 slot, u32 next_offset) {
    SavedS0 saved(ctx);
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[2] = high_half(head);
    for (u32 node = word(rt, head); node != 0u;) {
        const u32 object = word(rt, node + object_offset);
        ctx.gpr[4] = object;
        const u32 table = word(rt, object);
        ctx.gpr[3] = table;
        call_indirect(rt, ctx, word(rt, table + slot), {object});
        const u32 next = word(rt, node + next_offset);
        ctx.gpr[3] = next;
        node = next;
    }
}

// Frees every node of the circular list whose sentinel is `self` (the node after the last one is the sentinel
// again). v0 / v1 are the last release's.
void clear_circular_list(Runtime &rt, AllegrexContext &ctx) {
    const u32 sentinel = ctx.gpr[4];
    SavedS0 saved_s0(ctx);
    SavedS1 saved_s1(ctx);
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[17] = sentinel;
    u32 node = word(rt, sentinel);
    ctx.gpr[4] = node;
    if (node == sentinel) return;
    for (;;) {
        ctx.gpr[16] = word(rt, node);
        const u32 next = ctx.gpr[16];
        call_set(rt, ctx, 0x08A5BC54u, {node, 0xCu, 4u});
        node = next;
        ctx.gpr[4] = node;
        if (sentinel == next) break;
    }
}

// --- the singleton accessors ---
// a0's holder is the object; the action takes the word at object + 0x14 (`lw a0, 0x14(s0)` in its delay slot).

// 0x08ABA360: the global list at 0x08CFFA24 (object at +0, next at +8), the virtual at +0x10.

// 0x08ABA3AC: the global list at 0x08CFFA28 (object at +0, next at +4), the virtual at +0x14.

// 0x08ABB298: the global list at 0x08D77184 (object at +4, next at +0, virtual at +0x64), then the walk of
// 0x08ABA360.

// 0x08ABCDE0: the global list at 0x08D77190 (object at +4, next at +0, virtual at +8), then 0x08ABB298.

// 0x08ACAC0C (a0 = object): 0x08ACA30C(object, block, 0x40) fills a 0x40-byte block on the stack; when it did not
// fail, 0x08ACAA20(object, block, object, 8, object + 0x220) gets it. v0 is the first call's result when it failed,
// else the second's.

// 0x08ACBBA8 (a0 = object): locks object + 0xA8, asks 0x08C7B1E8 (with the lock call's a0), keeps the top bit of its
// answer in s0 (the shift sits in the unlock's delay slot), unlocks and returns the negation of that bit.

// 0x08B0D8C0: the global list at 0x08D7734C (object at +4, next at +0), the virtual at +0xC.
void func_08B0D8C0(Runtime &rt, AllegrexContext &ctx) { walk_list(rt, ctx, 0x08D7734Cu, 4u, 0xCu, 0u); }
// func_08B0D8C0 with other constants:
void func_08AB96F4(Runtime &rt, AllegrexContext &ctx) { walk_list(rt, ctx, 0x08D7717Cu, 4u, 0x18u, 0u); }
void func_08ABE044(Runtime &rt, AllegrexContext &ctx) { walk_list(rt, ctx, 0x08D77194u, 4u, 0x8u, 0u); }

// 0x08B0D90C: the same list with the virtual at +8.

// 0x08B17240 (a0 = object): locks 0x08D61100, stores 0x08D51100 at object + 0x10 (the second call's delay slot),
// calls 0x08B181E0(object), then unlocks 0x08D61100 in a tail call.

// 0x08B1AB08: locks 0x08D689E4, loads the byte at 0x08D68A2E in a0 and sets the byte at 0x08D68A2D (the branch's
// delay slot, so the store always happens); when the loaded byte was clear, calls 0x08B1A9E4 with that a0. Then
// unlocks 0x08D689E4 in a tail call.

// 0x08B2D78C (a0 = a handle): 0x08C7A828(handle, 0x03416102, {1}, 4, 0, 0); a negative answer sets 0x08D68CF8 to 7
// (v0 stays the answer).

// 0x08B2D7D8: the same with the block holding 2.
void func_08B2D7D8(Runtime &rt, AllegrexContext &ctx) {
    const u32 handle = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    ctx.gpr[4] = handle;
    ctx.gpr[5] = 0x03416102u;
    ctx.gpr[2] = 2u;
    ctx.gpr[6] = frame.at(0u);
    ctx.gpr[7] = 4u;
    ctx.gpr[8] = 0u;
    ctx.gpr[9] = 0u;
    put(rt, frame.at(0u), 2u);
    const u32 result = call_set(rt, ctx, 0x08C7A828u, {handle, 0x03416102u, frame.at(0u), 4u, 0u, 0u});
    if (static_cast<s32>(result) < 0) {
        ctx.gpr[4] = 7u;
        ctx.gpr[3] = high_half(0x08D68CF8u);
        put(rt, 0x08D68CF8u, 7u);
    }
}

// 0x08B5A4FC: resets the graphics library's state block 0x08D6CE00 — 0x08C7AA38(state), 0x08C7AC28(state[0x30]),
// 0x08B84B5C(state[0x24], 0, 0) — and clears the byte at 0x08D6E0F0 in the jr's delay slot. v0 is the last call's.

// 0x08C00980 (a0 = a circular list's sentinel): releases every node (0x08A5BC54(node, 0xC, 4)) until the sentinel.

// 0x08C2AB00: the same loop.

// 0x08C2AB4C: the same loop.

// 0x08C2AB98: the same loop.
void func_08C2AB98(Runtime &rt, AllegrexContext &ctx) { clear_circular_list(rt, ctx); }

// 0x08C24790 (a0 = object, a1 = holder of the object): the object at word(a1) is asserted against 0x08CB06B8, its
// vtable's slot 0x48 is called with the object, and the half result goes to object + 0x14 (a0). v0 is the answer.
void func_08C24790(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 object = word(rt, ctx.gpr[5]);
    SavedS0 saved_s0(ctx);
    SavedS1 saved_s1(ctx);
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[16] = object;
    ctx.gpr[17] = self;
    ctx.gpr[4] = 0x08CB06B8u;
    if (object == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CB06B8u});
    const u32 table = word(rt, object);
    ctx.gpr[3] = table;
    const u32 value = call_indirect(rt, ctx, word(rt, table + 0x48u), {object});
    rt.memory().store16(self + 0x14u, static_cast<std::uint16_t>(value));
}

} // namespace
} // namespace new_batch_main_925_p5
} // namespace gt::game

#define NEW925(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_925_p5::name, gt::ReturnKind::kind)
NEW925(0x08B0D8C0u, func_08B0D8C0, Word);
NEW925(0x08AB96F4u, func_08AB96F4, Word);
NEW925(0x08ABE044u, func_08ABE044, Word);
NEW925(0x08B2D7D8u, func_08B2D7D8, Word);
NEW925(0x08C2AB98u, func_08C2AB98, Word);
NEW925(0x08C24790u, func_08C24790, Word);
