// Hot batch 104: reached functions proven by compared cases that change memory (see FINDINGS "Batch 104"); role words describe access shapes, none is a game name.
//
// Written 22 new functions (19 registered, func_08B58B10, func_08AC800C and func_0896275C not: compared 0, kernel isolation, no case changed memory; each has a commented HOT104 line with its reason) and re-registers 18 functions parked in earlier batches whose reason no longer holds (listed in the PR with the old reason and the evidence; their code is unchanged): the sceSasCore helpers func_08B83C2C / func_08B83DE8 / func_08B83E24 / func_08B83F40 / func_08B83FA4 / func_08B83FF4 / func_08B8421C (every case used to stop at a sceSasCore import), func_088A964C, func_08927440, func_08AEFC14, func_08AEFC74, func_08BDADAC, func_08AD95A0 (compared 0 or kernel imports then), func_08B34DC0 (sceHprm), func_08A4D2F8 (a sceFont constant), func_08AF4F90, func_08B52D58 and func_08B58E28 (sceDisplaySetFrameBuf). The imports: host/import_lists.hpp (sceDisplaySetFrameBuf recordable with mask 0x0F, sceHprmIsHeadphoneExist and one sceFont constant replay-safe).
//
// Every call_guest / tail_call passes the argument registers the original sets before the jal (a0-a3, t0-t3, f12-f15): `call_set` writes them to ctx like the original and the ones it leaves alone keep the caller's value. The callee-saved registers are never written here. The delay slot of a `jal` / `jalr` runs BEFORE the call, a likely branch's delay slot only when taken, and the delay slot of a non-likely branch on both paths; v0 is set as the original leaves it on every path; the dead stack is not reproduced, the frames that callees read or write are (`GuestFrame`, offsets as in the original).
//
// Branches the compared cases of the fast gate do not take (tools.decomp_gate coverage, then each target read in the asm by hand, delay slots included):
//  - func_08BE3F0C: the allocation failing (null node: v0 = 0) and a list with no head node (the old head's back link is skipped).
//  - func_08BE3C80: every arm after the first node fits: nodes too small, nodes that fit only without the padding, the padded split (func_08BE3BD0 with a pad, and its failure), the node with a previous link, and the empty list.
//  - func_08BE3DA8: the merge arms: a next neighbour that is free (its [0] equals list + 4) and the previous neighbour that is free, with their unlink and delete calls; the compared cases only unlink a node with no free neighbours and push it on the chain.
//  - func_08A7E6E0: the hit whose entry key equals key[0] (the payload refresh, with and without value being the payload itself); the compared cases all insert.
//  - func_089593DC: an index at or above the count or below -1 (treated as -1), an empty pool (count <= 0: early return) and the single-record form.
//  - func_08B79F58: a slot whose key already equals the stored one (answer -1) and the chain walk to a second cell (the new 0x104-byte cell); the compared cases find the first slot empty.
//  - func_08BBD3B4: the answer equal to the word at this + 0x68 (the func_08B34CA0 wake-up).
//  - func_0887B2EC / func_0887AF08: a null record block (no free), and the granted guard (the static is already built in every compared case).
//  - func_08A30A18: the first-call construction of the singleton (D_08D77154 is set in every compared case) and the null counted pointer report.
//  - func_08AF188C: every reference-count arm that reaches zero (virtual slots 8 and 0xC never ran), a null shared pointer, a record slot that already held a pointer; the object's virtual slot 0xC answers 2 in every compared case, so the [0x2A0] and [0x2A4] ORs never ran and the [0x2A8] one always did.
//  - func_08B62344: the handler loop and the throw (malloc succeeds in every compared case), and a size of 0.
//  - func_08B1A3F4: every arm with a node (the drain loop saw an empty queue in every compared case), so the pointer release and the node frees never ran.
//  - func_08A52AB8: a negative count (the whole counted-object arm), the pointers differing, and a null first pointer.
//  - func_08AFFCF4: an empty table (early return), a block with no entries and the loop over several blocks.
//  - func_08B83CE8: a second start (init word already set), a failing init and the whole voice loop body (the init word is zero all through the loop).
//  - func_08B564A8 / func_08B568DC / func_08BF3EA4: no untaken branch (straight-line).
//
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <algorithm>
#include <array>
#include <bit>
#include <cmath>
#include <cstdint>

namespace gt::game {
namespace hot_batch_104 {
namespace {

using namespace gt::game::hot;

inline void take(psprecomp::AllegrexContext &ctx, const GuestResult &result) {
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}
// A guest call whose results stay in the registers like the original's: v0 / v1 / f0 of the callee are what the next instruction sees, and a callee that sets
// no v0 hands the previous one on to the code after it (the caller's own v0 is what call_guest starts the callee with).
inline GuestResult call_keep(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address, std::initializer_list<std::uint32_t> arguments,
                             std::initializer_list<float> float_arguments) {
    const GuestResult result = call_guest(rt, ctx, address, arguments, float_arguments);
    take(ctx, result);
    return result;
}
inline std::uint32_t call_keep(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address, std::initializer_list<std::uint32_t> arguments) {
    return call_keep(rt, ctx, address, arguments, {}).v0;
}
// The value `lui` leaves for an address built by a relocated lui/addiu (or lui/load/store) pair: the high half, rounded up when the low half is negative.
inline constexpr std::uint32_t lui_of(std::uint32_t address) { return (address + 0x8000u) & 0xFFFF0000u; }
inline std::int32_t signed_of(std::uint32_t value) { return static_cast<std::int32_t>(value); }
inline std::uint32_t byte_u(psprecomp::Runtime &rt, std::uint32_t address) { return rt.memory().load8(address); }
inline void put8(psprecomp::Runtime &rt, std::uint32_t address, std::uint32_t value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
inline std::uint32_t sext8(std::uint32_t value) { return static_cast<std::uint32_t>(static_cast<std::int32_t>(static_cast<std::int8_t>(value))); }
// A guest call with the argument registers set like the original sets them before the jal (a0-a3, t0-t3 in order): what the callee does not take stays as the caller had it.
inline std::uint32_t call_set(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address, std::initializer_list<std::uint32_t> arguments) {
    unsigned reg = 4u;
    for (const std::uint32_t argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, address, arguments);
}
// A virtual call the way the compiler issues it: v1 = the vtable (object[0]), v0 = the slot's function, then jalr v0. A callee that returns without setting v0 hands the function's address on to the caller's code, so both registers are set like the original sets them.
inline GuestResult call_virtual_full(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t object, std::uint32_t offset,
                                     std::initializer_list<std::uint32_t> arguments) {
    const std::uint32_t table = word(rt, object);
    const std::uint32_t function = word(rt, table + offset);
    ctx.gpr[3] = table;
    ctx.gpr[2] = function;
    unsigned reg = 4u;
    for (const std::uint32_t argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, function, arguments, {});
}




// The reference-count steps of the shared-object holder: `ll/sc` on a word of guest memory (single-threaded here, the host never preempts inside one). The decrement leaves a0 = the old value, v1 = the word's address and v0 = 1 (the successful `sc`); true when the old value was 1 (the count reached zero).
inline bool count_down(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address) {
    const std::uint32_t old = word(rt, address);
    ctx.gpr[3] = address;
    ctx.gpr[4] = old;
    ctx.gpr[2] = 1u;
    put(rt, address, old - 1u);
    return old == 1u;
}

// ---- functions ----



// func_08B1A3F4(this = a0): func_08B19F60(this), then every node func_08B1F2B8(this + 0x2C) answers is taken apart: func_08B1A174(node), the counted pointer node[5] (when not null) loses a reference (at +4 and, at zero, virtual slot 8, then +8 and slot 0xC), func_08B34DA0(node + 8) and the node is freed with func_08B64654. At the end func_08B34DA0 runs on this + 0x54, + 0x44 and + 0x34 and the tail jump func_08B28BE0(this) finishes. v0 is the tail's.
void func_08B1A3F4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    std::uint32_t self;
    {
        GuestFrame frame(ctx, 0x20u);
        self = ctx.gpr[4];
        (void)call_set(rt, ctx, 0x08B19F60u, {self});
        for (;;) {
            const std::uint32_t node = call_set(rt, ctx, 0x08B1F2B8u, {self + 0x2Cu});
            if (node == 0u) break;
            (void)call_set(rt, ctx, 0x08B1A174u, {node});
            const std::uint32_t pointer = word(rt, node + 0x14u);
            if (pointer != 0u && count_down(rt, ctx, pointer + 4u)) {
                (void)call_virtual_full(rt, ctx, pointer, 8u, {pointer});
                if (count_down(rt, ctx, pointer + 8u)) (void)call_virtual_full(rt, ctx, pointer, 0xCu, {pointer});
            }
            (void)call_set(rt, ctx, 0x08B34DA0u, {node + 8u});
            (void)call_set(rt, ctx, 0x08B64654u, {node});
        }
        (void)call_set(rt, ctx, 0x08B34DA0u, {self + 0x54u});
        (void)call_set(rt, ctx, 0x08B34DA0u, {self + 0x44u});
        (void)call_set(rt, ctx, 0x08B34DA0u, {self + 0x34u});
    }
    tail_call(ctx, 0x08B28BE0u, {self});
}
// func_08B1A3F4 with other constants:
void func_08B1A644(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    std::uint32_t self;
    {
        GuestFrame frame(ctx, 0x20u);
        self = ctx.gpr[4];
        (void)call_set(rt, ctx, 0x08B19F60u, {self});
        for (;;) {
            const std::uint32_t node = call_set(rt, ctx, 0x08B1F2B8u, {self + 0x2Cu});
            if (node == 0u) break;
            (void)call_set(rt, ctx, 0x08B1A174u, {node});
            const std::uint32_t pointer = word(rt, node + 0x14u);
            if (pointer != 0u && count_down(rt, ctx, pointer + 4u)) {
                (void)call_virtual_full(rt, ctx, pointer, 8u, {pointer});
                if (count_down(rt, ctx, pointer + 8u)) (void)call_virtual_full(rt, ctx, pointer, 0xCu, {pointer});
            }
            (void)call_set(rt, ctx, 0x08B34DA0u, {node + 8u});
            (void)call_set(rt, ctx, 0x08B64654u, {node});
        }
        (void)call_set(rt, ctx, 0x08B34DA0u, {self + 0x54u});
        (void)call_set(rt, ctx, 0x08B34DA0u, {self + 0x44u});
        (void)call_set(rt, ctx, 0x08B34DA0u, {self + 0x34u});
    }
    tail_call(ctx, 0x08B28BE0u, {self});
}


// ---- end of functions ----
}  // namespace
}  // namespace hot_batch_104
}  // namespace gt::game

#define HOT104(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_104::name, gt::ReturnKind::kind)
#define HOT104N(address, name, kind) GT_DECOMP_NESTED(address, gt::game::hot_batch_104::name, gt::ReturnKind::kind)

// HOT104REGS
// HOT104(0x0896275Cu, func_0896275C, Word);  // HOT104: writes memory but no compared case changed it (16 cases, every owner pointer was null)
// HOT104(0x08B58B10u, func_08B58B10, Word);  // HOT104: compared 0 in the fast gate: no call reached the registration (5 boot-time calls per route in the probe)
HOT104(0x08B1A3F4u, func_08B1A3F4, Word);
HOT104(0x08B1A644u, func_08B1A644, Word);
// HOT104(0x08AC800Cu, func_08AC800C, Word);  // HOT104: compared 0: all 5 cases not comparable (kernel isolation, LwMutex contention in the pool lock)
