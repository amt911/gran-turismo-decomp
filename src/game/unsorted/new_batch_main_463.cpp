// New batch (main session 463): functions the recompiler emitted that had no decompiled body, hand-written as structured C
// from `tools.disasm` (no recompiler output was read). Every body keeps the original's order of calls and memory accesses
// (a store in a `jal`'s delay slot happens before the call, and the callee may read it), leaves v0 as the original leaves
// it on every exit path, and reproduces the frame a callee reads or writes through (GuestFrame).
//
// Two of these continue earlier drafts and carry the fix the differential gate asked for:
//   0x0895FA54 (draft 4428e4c, new_batch_main_27.cpp): the first table's byte is doubled (`sll v0, v0, 1` at 0x0895FAB4)
//     before the 1/3.6 factor. Without it every second word of the block came out half the original's (the gate's RAM
//     diff at object+0x12: original 0x42..2E.., decompiled 0x41..; a factor of two).
//   0x0888D9A8 (draft 6857839, new_batch_main_28.cpp): the last call is 0x088936DC, not 0x089936DC. The latter is not a
//     function entry, and the harness stopped there with "Unsupported Allegrex instruction ... invalid internal function
//     entry"; 0x088936DC is a two-instruction forwarder (`j 0x0889362C; lw a0, 0(a0)`).
// 0x08AFDCD8 had no body in the tree: the batch 90 draft (3cbd732) is the starting point, rewritten here to model every
// frame store the callees read through. Its gate run faulted at guest address 0x00000030, which is exactly the address of
// the `swc1 f0, 0x30(record)` store with a zero record: 0x08B01F0C answers 0 when it creates nothing, and the original
// (`beqz v0 -> 0x08AFE08C`) ends the walk there instead of touching the record.
// No names: none of these has evidence for one.
//
// Not drafted: 0x088F82D0 (238 instructions). It is a ~90-operation VFPU pass (lv.s, vsub.q, vdot.t, vexp2.t, vscl.q,
// vone.q, vdiv.s over columns C000-C030 / E000-E030, with mfc1/mtc1 round trips) whose declared row reads the VFPU
// register file through transposed (E) and scalar (S) operands; the gate compares the whole VFPU state and the ctrl words,
// so a hand draft of it is not something to hand in blind (both earlier drafters skipped it too). 0x0895FA54 covers the
// same curve-table family without VFPU.
//
// Audit notes (the tools flag these by address order, not by flow):
//   tools.sp_loads lists func_08AFDCD8's `lw s6, 0x168(sp)` (0x08AFDD1C): that is the third stack argument, modelled as
//   `mask = word(rt, entry + 8u)` (entry is sp before GuestFrame lowers it), not a reload of a callee-saved save.
//   tools.arg_reads lists 0x0888A878 (a2/a3 at 0x0888A880-0x0888A894): it only writes those registers with lwl/lwr
//   pairs, both halves written before the first read, so the incoming values never show. It also lists 0x088DA1C8 (a3 at
//   0x088DA20C), a loop counter that 0x088DA238 clears before the first read on every path that reaches the loop.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_463 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call whose argument registers are set like the original sets them before its `jal` (a0-a3, t0-t3 in order, so a
// callee that reads one of them sees this call's value and not a previous callee's leftover); v0 afterwards holds its result.
u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// The same for a call whose v1 the caller reads (a 64-bit answer split over v0 / v1).
GuestResult call_full(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

inline u32 byte_at(Runtime &rt, u32 address) { return rt.memory().load8(address); }
inline u32 half_at(Runtime &rt, u32 address) { return rt.memory().load16(address); }
inline void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
inline void put_half(Runtime &rt, u32 address, u32 value) {
    rt.memory().store16(address, static_cast<std::uint16_t>(value));
}
inline s32 signed_byte(Runtime &rt, u32 address) { return static_cast<std::int8_t>(rt.memory().load8(address)); }
inline s32 signed_half(Runtime &rt, u32 address) { return static_cast<std::int16_t>(rt.memory().load16(address)); }

// ---------------------------------------------------------------------------------------------------------------
// 0x0895FA54 (a0 = a parameter block, a1 = a selector): fills the block from the tables at 0x08CDE508 — the byte count at
// +0x23 selects rows of the speed tables at 0x08CDE52C / 0x08CDE534 (the first one doubled, `sll v0, v0, 1`, times
// 1/3.6; the second times 1/1000), then 0x08946734(object, rows, object+0xC, object+0x2C, 0, 0) normalises them. Two rows
// of the tables at 0x08CDE514 / +6 / +0xC give 0x50 / 0x58 / 0x60 (times 0.005), the bytes at +0x11 / +0x17 / +0x1D the
// same factor, and +0x4C / 0x134 / 0x138 / 0x13C / 0x140 / 0x144 scale factors from the bytes at +0x34 / +0x1E / +0x1F /
// +0x20 / +0x21 / +0x22. A 24-row pass over the byte tables at 0x08CDE540 / 0x08CDE558 fills 0x74, 0xD4, 0x148, 0x1A8,
// 0x208 (stride 4) and 0x268, 0x280 (stride 1); a selector of 3 maps row 5 of that pass to row 15 (row 2 of the table
// walk). v0 = the byte at +0xC8 of the pass's last row (23).

// ---------------------------------------------------------------------------------------------------------------
// 0x0888D9A8 (a0 = object, a1 = handed to 0x088D62FC, a2 = the request). One request entry of the object's table at +0x34
// (168 bytes each, entries at +0xD78; ids at +0x1018; 432-byte counters at +0x1560): the entry's state is copied to a
// stack block, patched from the request, run through the id lookups, and copied back. sp+0..sp+8 is the three-word
// argument block the update calls take; `fresh` is the request's byte at +5.
void update_entry(Runtime &rt, AllegrexContext &ctx, u32 self, u32 argument, u32 request, u32 stack) {
    const u32 buffer = stack + 0x10u;                                // s7
    const s32 index = signed_half(rt, request);                      // s2
    const u32 table = word(rt, self + 0x34u);                        // v1, re-read where the asm does
    const u32 offset = static_cast<u32>(index) * 168u;               // sll/subu chain at 0x0888DA00
    const u32 holder = word(rt, self + 4u);
    // 0x0888D9F4: the state comes out of the table entry into the stack block.
    call_set(rt, ctx, 0x0888A878u, {buffer, table + offset + 0xD78u});
    // 0x0888DA20: patch the block: a flag byte, the request's halfword, a count of one, and the counter byte.
    const s32 byte4 = signed_byte(rt, request + 4u);
    const s32 byte5 = signed_byte(rt, request + 5u);
    const u32 half2 = half_at(rt, request + 2u);
    const u32 old_counter = byte_at(rt, buffer + 0x13u);
    const u32 fresh = byte5 != 0 ? 1u : 0u;  // s4: `sltu s4, zero, v0`
    u32 counter_byte = (static_cast<u32>(byte4) + 1u) & 0xFFu;
    if (fresh != 0u) counter_byte = 0u;  // movn
    put8(rt, buffer + 0x11u, 1u);
    const u32 count = old_counter + 1u;  // a0
    put8(rt, buffer + 0x13u, counter_byte);
    put_half(rt, buffer + 0x14u, half2);
    put8(rt, buffer + 0x12u, fresh);
    // 0x0888DA54: a new request carries its own 64-bit pair (sign-extended from its word at +8), an old one keeps the block's.
    u32 pair_low;
    u32 pair_high;
    if (fresh != 0u) {
        pair_low = word(rt, request + 8u);
        pair_high = static_cast<u32>(static_cast<s32>(pair_low) >> 31);
    } else {
        pair_low = word(rt, buffer + 0x20u);
        pair_high = word(rt, buffer + 0x24u);
    }
    put(rt, buffer + 0x20u, pair_low);
    put(rt, buffer + 0x24u, pair_high);
    // 0x0888DA90: `count` words from the request's +0x10 and `count` halfwords from its +0x50 into the block.
    if (static_cast<s32>(count) > 0) {
        for (u32 i = 0u; i < count; ++i) {
            put(rt, buffer + 0x28u + i * 4u, word(rt, request + 0x10u + i * 4u));
            put(rt, buffer + 0x68u + i * 4u,
                static_cast<u32>(signed_half(rt, request + 0x50u + i * 2u)));
        }
    }
    // 0x0888DAB4: the entry's id, then either the state it already had (a new request) or its stored one.
    const u32 moved = call_set(rt, ctx, 0x088DA788u, {holder, static_cast<u32>(index)});  // s3
    const u32 request_word = word(rt, request + 0x70u);
    if (fresh != 0u) {
        const u32 entry = table + offset + 0x1018u;
        // 0x0888DAE8: the stored pair decides whether the request replaces it (the byte at +0x1C35 flips the sense).
        if (byte_at(rt, entry + 0x11u) != 0u) {
            const u32 stored_low = word(rt, entry + 0x20u);
            const u32 stored_high = word(rt, entry + 0x24u);
            bool replace;
            if (stored_low == pair_low && stored_high == pair_high) {
                replace = false;  // the same pair: nothing to write back
            } else {
                bool flag;  // a1
                if (pair_high < stored_high) flag = true;
                else if (pair_high != stored_high) flag = false;
                else flag = pair_low < stored_low;
                replace = byte_at(rt, table + 0x1C35u) != (flag ? 1u : 0u);
            }
            if (replace) {
                call_set(rt, ctx, 0x0888A878u, {entry, buffer});
                call_set(rt, ctx, 0x0888AF70u, {table, buffer});
            }
        }
        // 0x0888DB48: the argument block, then the update of the moved entry (s3).
        put(rt, stack, static_cast<u32>(index));
        put(rt, stack + 4u, request_word);
        put(rt, stack + 8u, static_cast<u32>(signed_half(rt, request + 2u)) + 1u);
        put(rt, moved + 0x38u, call_set(rt, ctx, 0x088D2774u, {word(rt, holder + 0x618u), stack, holder}));
        call_set(rt, ctx, 0x088D0934u, {moved, static_cast<u32>(byte4), request_word});
        call_set(rt, ctx, 0x088D097Cu, {moved, word(rt, request + 8u)});
        put(rt, moved + 0x194u, request_word);
        put(rt, moved + 0x70u, request_word);
        // 0x0888DBB4: the counter by index, wrapped to a halfword; its remainder modulo 100 picks the slot at +0x1C.
        const u32 counter = table + static_cast<u32>(index) * 432u + 0x1560u;
        const u32 wrapped = static_cast<u32>(signed_half(rt, counter + 2u) + half_at(rt, request + 2u));
        put_half(rt, counter + 4u, wrapped);
        const s32 slot = static_cast<s32>(wrapped - 1u);
        put(rt, counter + 0x1Cu + static_cast<u32>(slot % 100) * 4u, pair_low);
    } else {
        // 0x0888DC1C: an old request only fills the argument block and refreshes the moved entry once.
        put(rt, stack, static_cast<u32>(index));
        put(rt, stack + 4u, request_word);
        put(rt, stack + 8u, static_cast<u32>(signed_half(rt, request + 2u)));
        put(rt, moved + 0x38u,
            call_set(rt, ctx, 0x088D26B4u, {word(rt, holder + 0x618u), stack, static_cast<u32>(byte4)}));
        call_set(rt, ctx, 0x088D0934u, {moved, static_cast<u32>(byte4), request_word});
    }
    // 0x0888DC58: the block goes back, then the two id lookups must agree before the last call.
    call_set(rt, ctx, 0x0888A878u, {table + offset + 0xD78u, buffer});
    call_set(rt, ctx, 0x0888AD94u, {table, static_cast<u32>(index), buffer});
    if (call_set(rt, ctx, 0x088D62FCu, {argument}) != 0u) return;
    if (call_set(rt, ctx, 0x088DA1C8u, {holder, static_cast<u32>(index)}) != 1u) return;
    const u32 first = call_full(rt, ctx, 0x0888CAFCu, {self, static_cast<u32>(index), fresh, 1u}).v0;
    const u32 second = ctx.gpr[3];  // v1 of that call, compared at 0x0888DD20
    put(rt, stack, first);
    put(rt, stack + 4u, second);
    put(rt, stack + 0xC0u, first);
    put(rt, stack + 0xC4u, second);
    u32 selected;
    if (fresh != 0u) {
        selected = word(rt, word(rt, holder + 0x618u) + 0x20Cu);
    } else {
        // 0x0888DCE8: (index * 12 - 0xC) picks the slot, and the load at +0xC of it is the entry at index * 12.
        const u32 slot_index = word(rt, moved + 0x2Cu);
        selected = word(rt, word(rt, holder + 0x618u) + slot_index * 12u);
    }
    if (call_set(rt, ctx, 0x08918438u, {word(rt, self + 8u), selected, 0u}) == 0u) return;
    if (second != 0u) return;
    call_set(rt, ctx, 0x0888B24Cu, {self, 0u, 0u, stack});
}

// 0x0888DD40: v0 = the request's byte at +5 (sign-extended); when it is set, 0x088936DC(self->+0x18) answers instead.
void finish_request(Runtime &rt, AllegrexContext &ctx, u32 self, u32 request) {
    const u32 flag = static_cast<u32>(signed_byte(rt, request + 5u));
    ctx.gpr[2] = flag;
    if (flag != 0u) ctx.gpr[2] = call_set(rt, ctx, 0x088936DCu, {word(rt, self + 0x18u)});
}


// ---------------------------------------------------------------------------------------------------------------
// 0x08AFDCD8 (a0 = object, a1/a2/a3/t1/t3 = passed on, t0 = the vector table, t2 = the other object, stack +0 = the slot
// index of the other object, +4 = a word the record creator writes, +8 = a mask of vector indices to skip): walks the pairs
// of vector indices in the other object's slot (+0xD8 + index * 0x200 + 0x80, the 5-bit count at +0x1FC), and for each
// pair not masked out builds a segment from the two vectors, has 0x08B032A8 / 0x08B036F8 place it, clamps the parameter at
// frame +0x2C, and has 0x08B01F0C create the record (its 0 means the walk ends). v0 = the word at stack +4 on every path.

} // namespace
} // namespace new_batch_main_463
} // namespace gt::game

#define MAIN463(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_463::name, gt::ReturnKind::kind)
