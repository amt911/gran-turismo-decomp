// New batch main 968: two families of 72/73-instruction functions written as structured C from `tools.disasm`, plus two
// singletons of the same size. Draft only: the differential gate proves it, not this file.
//
// The families:
//   * 9 bound-call node constructors (0x08BF5FE8 .. 0x08C36CE8): a0 = out, a1 = text, a2 / a3 / t0 = three pairs; the
//     node is allocated (0x08A5BC20(0x2C, 4)), initialised (0x08A98220(node, temp)), gets its vtable in word 0 and the
//     pairs' six words at +0x14..+0x28, and is taken by the caller's slot (0x08A5D414 / 0x08A7C5C8 / 0x08A5B9EC).
//     They differ only in the vtable they store; 0x08BF3EA4 (hot_batch_104) is the same body once more.
//   * 9 string-map name registrars (0x08974F64 .. 0x089E6624): a base constructor, then every node of the singly linked
//     list `second(0)` answers (next at +0x0C) becomes a name and is inserted into the map. They differ only in the two
//     callees; hot_batch_103's `register_names` covers the first members of the same family.
//   * 0x0897B5C0 releases the first entry of a locked list and walks the rest.
//   * 0x08A03ED8 fills an output array with 1.0f / -1 and one float per virtual element.
//
// Delay slots run before their branch or call; a likely branch's delay slot runs only when the branch is taken. v0 ends
// exactly as the asm leaves it on every exit, and the callee-saved registers are never written (the original restores
// them from its frame before it returns), so they hold the caller's values at exit as the original's do. Every argument
// register a callee reads is set before the call. Dead stack (stores to locals nothing reads back) is not reproduced;
// the frames a callee reads or writes are (`GuestFrame`, offsets as in the original).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_968 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call that keeps v0 / v1 / f0 as the callee left them (a callee that sets no v0 hands the previous one on).
GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

// The argument registers set as the original sets them before the jal; the ones the call leaves out keep the caller's
// value (the harness starts a guest callee from this context).
GuestResult call_set(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, target, arguments);
}
u32 call_set_value(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    return call_set(rt, ctx, target, arguments).v0;
}

// A virtual call as the compiler issues it: v1 = the vtable, v0 = the slot's function, then `jalr v0` with a0.. from
// `arguments`.
GuestResult call_virtual(Runtime &rt, AllegrexContext &ctx, u32 object, u32 offset,
                         std::initializer_list<u32> arguments) {
    const u32 table = word(rt, object);
    const u32 function = word(rt, table + offset);
    ctx.gpr[3] = table;
    ctx.gpr[2] = function;
    return call_keep(rt, ctx, function, arguments);
}

// The release of a counted string cell whose data pointer is `data`: nothing happens when data - 0xC is the shared empty
// cell, otherwise 0x08B60804(data - 4, -1) drops a reference and, when its answer is not positive, 0x08B8542C(cell, flag)
// disposes it. v0 is left as the asm leaves it on each arm (the caller sets it before the empty check).
void release_cell(Runtime &rt, AllegrexContext &ctx, u32 data, u32 flag) {
    constexpr u32 kEmptyCell = 0x08D74FD0u;
    ctx.gpr[5] = 0xFFFFFFFFu;
    ctx.gpr[4] = data - 4u;  // the delay slot of the empty-cell branch
    if (data - 0xCu == kEmptyCell) return;
    const u32 references = call_set_value(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu});
    ctx.gpr[4] = data - 0xCu;
    ctx.gpr[5] = flag;  // the delay slot of the positive-answer branch
    if (static_cast<s32>(references) <= 0) (void)call_set(rt, ctx, 0x08B8542Cu, {data - 0xCu, flag});
}

// --- bound-call node constructors (nine functions) ---------------------------------------------------------------
// a0 = out, a1 = text, a2 / a3 / t0 = three pairs of words. 0x08A69B3C(&temp) builds a temporary from the caller's a1
// (text; the code never reassigns a1 before that jal), 0x08A5BC20(0x2C, 4) allocates the node and
// 0x08A98220(node, &temp) initialises it. The vtable goes in word 0, the pairs into +0x14 / +0x18, +0x1C / +0x20 and
// +0x24 / +0x28 (third[0] before third[1], the delay-slot order of the asm). 0x08A69D68(&temp) finishes the temporary,
// the node goes into a counted pointer at the frame's +0 (0x08A5D414(&slot, &node)), 0x08A7C5C8(out, &slot) takes it
// and 0x08A5B9EC(&slot) releases it. v0 is that last release's.
// The stores at +0x14 / +0x18 come from three branches around the 0x08B867AC test; every arm stores a2's two words, but
// when a2[0] is 0x08B867AC and a2[1] is zero the second word is stored as zero.
void bind_call_node(Runtime &rt, AllegrexContext &ctx, u32 vtable) {
    constexpr u32 kBoundMarker = 0x08B867ACu;
    const u32 out = ctx.gpr[4];
    const u32 text = ctx.gpr[5];
    const u32 first = ctx.gpr[6];
    const u32 second = ctx.gpr[7];
    const u32 third = ctx.gpr[8];
    GuestFrame frame(ctx, 0x50u);
    const u32 temporary = frame.at(8u);
    const u32 slot = frame.at(4u);
    put(rt, frame.at(0x10u), out);  // the address 0x08A7C5C8 reads out from at the end
    const u32 first_word = word(rt, first);
    const u32 second_word = word(rt, first + 4u);
    const u32 third_first = word(rt, second);
    const u32 fourth_first = word(rt, third);
    const u32 third_second = word(rt, second + 4u);
    const u32 fourth_second = word(rt, third + 4u);
    (void)call_set(rt, ctx, 0x08A69B3Cu, {temporary, text});
    const u32 node = call_set_value(rt, ctx, 0x08A5BC20u, {0x2Cu, 4u});
    (void)call_set(rt, ctx, 0x08A98220u, {node, temporary});
    put(rt, node, vtable);
    put(rt, node + 0x14u, first_word);
    put(rt, node + 0x18u, first_word == kBoundMarker && second_word == 0u ? 0u : second_word);
    put(rt, node + 0x20u, third_second);
    put(rt, node + 0x1Cu, third_first);
    put(rt, node + 0x28u, fourth_second);
    put(rt, node + 0x24u, fourth_first);  // the delay slot of the finishing call
    (void)call_set(rt, ctx, 0x08A69D68u, {temporary});
    put(rt, frame.at(0u), node);  // the delay slot of the move
    (void)call_set(rt, ctx, 0x08A5D414u, {slot, frame.at(0u)});
    (void)call_set(rt, ctx, 0x08A7C5C8u, {word(rt, frame.at(0x10u)), slot});
    (void)call_set(rt, ctx, 0x08A5B9ECu, {slot});
}


// --- string-map name registrars (nine functions) -----------------------------------------------------------------
// a0 = self. `base(self)` constructs the base object, `first(0)` answers the head of a list whose next pointer is at
// +0x0C. For each node: its word at +0 is turned into a temporary string at sp + 4 (0x08B85EB8(text, node->word, &flag)
// with the flag byte at sp + 2), copied into the pair at sp + 0x10 (0x08B88F44(pair, text)) whose second word at
// sp + 0x14 is the node itself, and the pair is inserted into self's map (0x08BE9D90(self, pair)). Both temporaries are
// released (0x08B60804 / 0x08B8542C; the first with the scratch byte sp + 1, the second with sp), and the second cell
// word is loaded into v0 before its release, so v0 ends as the asm leaves it when the list runs out.
void register_names(Runtime &rt, AllegrexContext &ctx, u32 base, u32 first_function) {
    GuestFrame frame(ctx, 0x50u);
    const u32 self = ctx.gpr[4];
    (void)call_set(rt, ctx, base, {self});
    u32 node = call_set_value(rt, ctx, first_function, {0u});
    if (node == 0u) return;  // v0 = the list call's answer, 0
    for (;;) {
        (void)call_set(rt, ctx, 0x08B85EB8u, {frame.at(4u), word(rt, node), frame.at(2u)});
        (void)call_set(rt, ctx, 0x08B88F44u, {frame.at(0x10u), frame.at(4u)});
        put(rt, frame.at(0x14u), node);  // the pair's second word, the delay slot of the insert
        (void)call_set(rt, ctx, 0x08BE9D90u, {self, frame.at(0x10u)});
        release_cell(rt, ctx, word(rt, frame.at(0x10u)), frame.at(1u));
        ctx.gpr[2] = word(rt, frame.at(4u));  // `lw v0, 4(sp)` at the head of the second cleanup
        release_cell(rt, ctx, word(rt, frame.at(4u)), frame.at(0u));
        node = word(rt, node + 0xCu);
        if (node == 0u) return;
    }
}

void func_08974F64(Runtime &rt, AllegrexContext &ctx) { register_names(rt, ctx, 0x089D8F3Cu, 0x08BEC8A8u); }
void func_089C2FAC(Runtime &rt, AllegrexContext &ctx) { register_names(rt, ctx, 0x08A10020u, 0x08BFFDC0u); }
void func_089CAF8C(Runtime &rt, AllegrexContext &ctx) { register_names(rt, ctx, 0x08A0DF1Cu, 0x08C01D9Cu); }
void func_089E6624(Runtime &rt, AllegrexContext &ctx) { register_names(rt, ctx, 0x0899B04Cu, 0x08C09670u); }

// 0x0897B5C0 (a0 = this, a1 = holder): under the lock at this + 0x20 (0x08B344E0 locks, 0x08B3457C unlocks at the end)
// the first entry of the list at this + 0x18 is taken: its payload at + 8 is assigned to the holder (0x08A5BAD8) unless
// it is the holder's own + 8, then 0x08B5C094(entry), 0x08A5B9EC(entry + 8) and 0x08A5BC54(entry, 0xC, 4) destroy it.
// Every further entry while the list is not empty again: the holder's word 0 object (asserted non-null) is asked through
// its slot 0x110 with the entry's payload, and while that answers nonzero the entry is destroyed the same way. v0 = 1
// when the list was non-empty, 0 when it was empty.

// 0x08A03ED8 (a0 = an output array, a1 = a holder): 1.0f at +0 .. +0xC, -1 at +0x10, then for each index below the
// answer of word(a1)'s slot 0x7C: that object's slot 0x84 fills the stack holder at sp + 0 with the element of the index
// (a0 = sp, a1 = the object, a2 = the index), the holder's word 0 element (asserted non-null) has its slot 0x54 float
// stored at a0 + index * 4, and the holder is released (0x08A5B9EC(sp)). v0 = a0 on both exits.

} // namespace
} // namespace new_batch_main_968
} // namespace gt::game

#define NEW968(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_968::name, gt::ReturnKind::kind)
NEW968(0x08974F64u, func_08974F64, Word);
NEW968(0x089C2FACu, func_089C2FAC, Word);
NEW968(0x089CAF8Cu, func_089CAF8C, Word);
NEW968(0x089E6624u, func_089E6624, Word);
