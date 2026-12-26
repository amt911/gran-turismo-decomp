// Hot batch 64: more small functions with branches or loops that the five pad routes reach (call probe as in batches 57-63, now with
// the options route). As in batches 60-63, each function's comment lists the branches the compared cases of the fast gate do not take
// (found with `tools.decomp_gate coverage`); those were compared against the asm by hand, reading the branch TARGET (a value set in a
// delay slot is the result only if the target does not overwrite it). Their classes aren't known yet, so they keep their addresses as
// names. Written from the asm; the generated code was only a reading aid (it gives the relocated constants).
//
// Families: the "add an offset to a non-null pointer field" setters (plain and with a tail call), the "forward to a virtual method of
// a child object" thunks, the checked holder accessors (a null holder calls the assert function func_08A5BB7C), range fill loops.

#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>

namespace gt::game {
namespace hot_batch_64 {
namespace {

using namespace gt::game::hot;

constexpr std::uint32_t kAssertNull = 0x08A5BB7Cu; // (message): reports a null holder (called with the holder's message, then the code goes on)
constexpr std::uint32_t kDelete = 0x08B64654u;     // (object): operator delete

// *dest = *dest + delta when the pointer field *dest is not null; v0 = the old value.
void add_to_field(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t old = word(rt, ctx.gpr[4]);
    ctx.gpr[2] = old;
    ctx.gpr[3] = old + ctx.gpr[5];
    if (old != 0u) put(rt, ctx.gpr[4], old + ctx.gpr[5]);
}

// The same, then a tail call of `target` with a0 = the new pointer (a1 as it was; a2 = the field's address; a1 = 0 when `zero_a1`).
// v0 = the old value (0 means: nothing stored, no call).
void add_to_field_then(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t target, bool zero_a1) {
    const std::uint32_t field = ctx.gpr[4], delta = ctx.gpr[5];
    const std::uint32_t old = word(rt, field);
    const std::uint32_t sum = old + delta;
    ctx.gpr[3] = sum;
    // func_08BD2C68 sets v0 = delta + old before testing old; the others keep v0 = old.
    ctx.gpr[2] = zero_a1 ? sum : old;
    if (old == 0u) return;
    put(rt, field, sum);
    tail_call(ctx, target, {sum, zero_a1 ? 0u : delta, field});
}

// this[3] is a child object: tail-call its vtable method at byte `slot` (a0 = the child); v0 = the child, then its vtable. Null child: v0 = 0.
void forward_member_12(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t slot) {
    const std::uint32_t child = word(rt, ctx.gpr[4] + 12u);
    ctx.gpr[2] = child;
    if (child == 0u) return;
    const std::uint32_t table = word(rt, child);
    const std::uint32_t method = word(rt, table + slot);
    ctx.gpr[2] = table;
    ctx.gpr[25] = method;
    tail_call(ctx, method, {child});
}

// Fills [first, last) with the word *value (read once); stops when the cursor equals last.
void fill_words(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    std::uint32_t p = ctx.gpr[4];
    const std::uint32_t last = ctx.gpr[5];
    if (p == last) return;
    const std::uint32_t value = word(rt, ctx.gpr[6]);
    do {
        put(rt, p, value);
        p += 4u;
    } while (p != last);
}

// The holder (an object pointer in a field) must be set: a null one calls func_08A5BB7C(message) and the code goes on regardless.
std::uint32_t checked_holder(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t holder, std::uint32_t message) {
    if (holder == 0u) {
        GuestFrame frame(ctx, 0x10u);
        (void)call_guest(rt, ctx, kAssertNull, {message});
    }
    return holder;
}

} // namespace

// func_08B93AE8(tree, key) -> the first node whose key (a signed word at +0x10) is not below *key (std::map::lower_bound: nodes {.., left +8, right
// +12}, root tree[2]); tree + 4 (the end node) when there is none.
void func_08B93AE8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t end = ctx.gpr[4] + 4u;
    std::uint32_t result = end;
    std::uint32_t node = word(rt, ctx.gpr[4] + 8u);
    if (node != 0u) {
        const std::int32_t key = static_cast<std::int32_t>(word(rt, ctx.gpr[5]));
        do {
            if (static_cast<std::int32_t>(word(rt, node + 0x10u)) < key) {
                node = word(rt, node + 12u);
            } else {
                result = node;
                node = word(rt, node + 8u);
            }
        } while (node != 0u);
    }
    ctx.gpr[2] = result;
}

} // namespace hot_batch_64
} // namespace gt::game

#define HOT64(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_64::name, gt::ReturnKind::kind)
// Written but not registered: no route calls it (compared 0 in all five routes of the fast gate).
// HOT64(0x08B93AE8u, func_08B93AE8, Word);
