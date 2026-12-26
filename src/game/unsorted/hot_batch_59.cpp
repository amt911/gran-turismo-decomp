// Hot batch 59: the call-heavy functions batch 58 left (call probe as in batches 57/58). Four families make most of it:
// node initialisers that store three words and jump to a per-type routine (11 instances), wrappers that build a script
// value into a stack holder, assign it to the caller's holder and destroy the local one (11), float getters that call a
// routine of the 0x0896xxxx family with one of its out parameters on the stack (6), and what looks like range erases of a vector (4); the rest are
// destructors of small classes (set the vtable, destroy members, free) and argument shufflers that call or tail-call
// another function. Their classes aren't known yet, so they keep their addresses as names; each comment says what the
// code does. Written from the asm; the generated code was only a reading aid.

#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <unordered_map>

namespace gt::game {
namespace hot_batch_59 {
namespace {

using namespace gt::game::hot;

constexpr std::uint32_t kAssignHolder = 0x08A61584u;  // (dest *holder, source *holder)
constexpr std::uint32_t kHolderDestroy = 0x08A5B9ECu;  // gt::core::holder_destroy
constexpr std::uint32_t kNil = 0x08A76AA0u;            // (holder *out): out = the global nil (src/game/adhoc/array.cpp)
constexpr std::uint32_t kFree = 0x08A5BC54u;          // (object, size, alignment)

// The tail of the value-building wrappers: dest = holder (assign), then the local holder is destroyed; v0 is the destroy's.
void finish_holder(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t destination, std::uint32_t holder) {
    (void)call_guest(rt, ctx, kAssignHolder, {destination, holder});
    ctx.gpr[2] = call_guest(rt, ctx, kHolderDestroy, {holder});
}

} // namespace

// --- Node initialisers: this[0] = a, this[1] = *p, this[2] = p[1], this[3] = 0, then a per-type routine (tail call) ---

void node_init_then(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    static const std::unordered_map<std::uint32_t, std::uint32_t> kTargets = {
        {0x08BE8E0Cu, 0x08BE8DE8u}, {0x08BEF04Cu, 0x08BEF030u}, {0x08C0800Cu, 0x08C07FE8u}, {0x08C02424u, 0x08C02400u},
        {0x08C12044u, 0x08C12020u}, {0x08C09694u, 0x08C09670u}, {0x08BF5AC0u, 0x08BF5A9Cu}, {0x08C0645Cu, 0x08C06438u},
        {0x08C18EB0u, 0x08C18E94u}, {0x08C14738u, 0x08C14714u}, {0x08C0B44Cu, 0x08C0B428u},
    };
    const std::uint32_t self = ctx.gpr[4], pair = ctx.gpr[6];
    const std::uint32_t first = word(rt, pair), second = word(rt, pair + 4u);
    put(rt, self, ctx.gpr[5]);
    put(rt, self + 8u, second);
    put(rt, self + 4u, first);
    put(rt, self + 12u, 0u);
    tail_call(ctx, kTargets.at(ctx.pc), {});
}

// --- Wrappers that build a value into a local holder (sp + 0), assign it to a1's holder and destroy it ---

// --- Float getters: func_0896A35C / func_08969B98 (they look like layout routines) fill the float at sp + 0 (the other out parameters are 0) ---

float out_float(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t function, std::uint32_t position) {
    const std::uint32_t self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    const std::uint32_t outs[4] = {position == 1u ? frame.at(0u) : 0u, position == 2u ? frame.at(0u) : 0u,
                                   position == 3u ? frame.at(0u) : 0u, position == 4u ? frame.at(0u) : 0u};
    (void)call_guest(rt, ctx, function, {self, outs[0], outs[1], outs[2], outs[3]});
    return float_at(rt, frame.at(0u));
}
// --- What looks like range erases of a vector of words: (vec, first, last) -> first, a memmove of the tail then a per-type routine ---

void erase_range(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t after_move) {
    const std::uint32_t vec = ctx.gpr[4], first = ctx.gpr[5], last = ctx.gpr[6];
    const std::uint32_t bytes = (last - first) & ~3u;
    const std::uint32_t tail = word(rt, vec + 4u) - last;
    GuestFrame frame(ctx, 0x20u);
    (void)call_guest(rt, ctx, 0x08B79BACu, {first, last, tail});
    (void)call_guest(rt, ctx, after_move, {tail + first, word(rt, vec + 4u), frame.at(0u)});
    put(rt, vec + 4u, word(rt, vec + 4u) - bytes);
    ctx.gpr[2] = first;
}
// --- Destructors (vtable set, members destroyed, then freed or handed on) ---

// func_08C298A4 / func_08C1EB60(this): vtable (0x08CD41C8 / 0x08CD22B8), the holder +8 destroyed, vtable 0x08CD1F30, the holder +4
// destroyed, then func_08B64654(this) (tail call).
void two_holder_destructor(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t vtable) {
    const std::uint32_t self = ctx.gpr[4];
    put(rt, self, vtable);
    {
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[2] = call_guest(rt, ctx, kHolderDestroy, {self + 8u});
        put(rt, self, 0x08CD1F30u);
        ctx.gpr[2] = call_guest(rt, ctx, kHolderDestroy, {self + 4u});
    }
    tail_call(ctx, 0x08B64654u, {self});
}
// --- Argument shufflers ----------------------------------------------------------------------------------------

// func_08B28CD4(l): func_08B34880(l), func_08B28C04(l), then func_08B34B1C(l) (tail call).
void func_08B28CD4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t l = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        (void)call_guest(rt, ctx, 0x08B34880u, {l});
        ctx.gpr[2] = call_guest(rt, ctx, 0x08B28C04u, {l});
    }
    tail_call(ctx, 0x08B34B1Cu, {l});
}
// func_08B1B99C(o): func_08B2E224(o), then func_08B2E28C(o) (tail call).
void func_08B1B99C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t o = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[2] = call_guest(rt, ctx, 0x08B2E224u, {o});
    }
    tail_call(ctx, 0x08B2E28Cu, {o});
}
// func_08B851D0 / func_08B87514(o, p) -> o: the virtual +0x9C of p, called with (o, p).
void virtual_of_second(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t o = ctx.gpr[4], p = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    (void)gt::game::hot::call_indirect(rt, ctx, word(rt, word(rt, p) + 156u), {o, p});
    ctx.gpr[2] = o;
}
} // namespace hot_batch_59
} // namespace gt::game

#define HOT59(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_59::name, gt::ReturnKind::kind)
HOT59(0x08BE8E0Cu, node_init_then, Word);
HOT59(0x08BEF04Cu, node_init_then, Word);
HOT59(0x08C0800Cu, node_init_then, Word);
HOT59(0x08C02424u, node_init_then, Word);
HOT59(0x08C12044u, node_init_then, Word);
HOT59(0x08C09694u, node_init_then, Word);
HOT59(0x08BF5AC0u, node_init_then, Word);
HOT59(0x08C0645Cu, node_init_then, Word);
HOT59(0x08C18EB0u, node_init_then, Word);
HOT59(0x08C14738u, node_init_then, Word);
HOT59(0x08C0B44Cu, node_init_then, Word);
HOT59(0x08B851D0u, virtual_of_second, Word);
HOT59(0x08B87514u, virtual_of_second, Word);
// Written but not registered: compared 0 in every fast run (no route calls func_08AD95A0, func_08B28CD4, func_08B34DC0 or
// func_08B1B99C from outside their generated unit), so nothing could verify them.
// HOT59(0x08B28CD4u, func_08B28CD4, Word);
// HOT59(0x08B1B99Cu, func_08B1B99C, Word);
#undef HOT59
