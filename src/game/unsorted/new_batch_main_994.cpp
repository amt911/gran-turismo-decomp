// Main-session batch 994: functions an earlier batch drafted without a gate run (or that the gate dropped), rewritten
// as structured C from `tools/disasm` and the gate's recorded difference. Draft only, unverified: every body keeps the
// original's v0 on every exit path, passes the argument registers each callee reads, runs a `jal`'s delay slot before
// the call (a likely branch's only when it is taken), and allocates the prologue's frame size.
// Input shapes for the synthetic generator: /home/andres/repos/gt-ops/shapes/shapes_main994.txt.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_994 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call; afterwards v0 holds its result, as after the original's `jal`.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// The same, keeping v0 / v1 / f0 (and a1) as the callee left them: the instructions after the call read them, and a
// callee that never writes v0 hands the caller's value on.
GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.gpr[5] = result.a1;
    ctx.fpr[0] = result.f0;
    return result;
}
// A call with float arguments (f12, f13, ...), result in f0.
GuestResult call_float(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                       std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.gpr[5] = result.a1;
    ctx.fpr[0] = result.f0;
    return result;
}
// The compiler's virtual call: `lw v1, 0(object); lw v0, offset(v1); jalr v0` — v1 is the table at the call.
GuestResult call_virtual(Runtime &rt, AllegrexContext &ctx, u32 object, u32 offset, std::initializer_list<u32> arguments) {
    const u32 table = word(rt, object);
    const u32 function = word(rt, table + offset);
    ctx.gpr[3] = table;
    ctx.gpr[2] = function;
    return call_keep(rt, ctx, function, arguments);
}
s32 signed_of(u32 value) { return static_cast<s32>(value); }
u32 load8u(Runtime &rt, u32 address) { return rt.memory().load8(address); }
void store8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }

// ---------------------------------------------------------------------------------------------------
// 0x088D2098 (a0 = destination record, a1 = source record): a partial copy of a 0x314-byte packed record. The
// original copies it as three overlapping 16-byte-block runs — source +0x09..+0xC9 into +0xC, +0xC9..+0x1C9 into
// +0xCC, then +0x109..+0x209 into +0x14C (which rewrites part of the second run) — plus the byte at +0, the two
// words at +1 and +5, and the tail fields at +0x1C9, +0x1D5, +0x1D9 and +0x1E5. Bytes +1..+3, +0x1CC..+0x20B and
// +0x24C..+0x303 are never written. v0 is the source end (+0x1F5): the last block load leaves it there.

// ---------------------------------------------------------------------------------------------------
// ---------------------------------------------------------------------------------------------------
// 0x08925D10 (a0 = scene object): refresh its state from its record. The record's index is word(+4) + word(+0xC) *
// 0x268 (a zero index returns at once) and 0x0892BB10 turns an index into the record. The record's word +0x28 and
// its word +0x24 are kept, each with the bits word(+0x14) / word(+0x28) says were already seen, the floats at the
// record's +0x2C come from 0x089299C8 / 0x089299D0, and the object's own virtual slots answer a feature mask at
// +0x30 (slot 0x18 with 1, 2, 0x20 and — only while bits 2 and 4 of the mask are clear — 4, 8; or, when word(+8)
// is set, slot 0x28 with 8, 0xA, 0xC and slot 0x1C with 0x12). v0 and +0x38 are the mask with +0x34's bits cleared.

// ---------------------------------------------------------------------------------------------------
// 0x08C5BA40 (out = a0, state = a1, source = a2, c = a3, t0, begin = t1, end = t2): the format-string scanner.
// `state` is {stream word at +0, byte at +4} (the byte is set when a 0xFF went out, and its characters are then
// skipped). Every byte of [begin, end) is converted (convert_character) and written to the stream at state[0],
// whose buffer is flushed through virtual slot 0x34 when full. '%' hands the escape to the stream's virtual slot 8
// with (out, state, source, c, t0, character, 0), or — for "%E<c>" / "%O<c>" — with the character behind the
// letter in t1 and the letter in t2. v0 = the state word, v1 = the state byte.
constexpr u32 kConversionCache = 0x11Du;  // the table object's 256-byte cache, per source byte


// ---------------------------------------------------------------------------------------------------
// 0x08B472AC (a0 = object with a list at +0x2C): the list's count (func_08B1FDB0) sizes two arrays on the stack —
// one 0x0C-byte call record per entry and one table word per entry. Walking the list from +0x30, a node whose
// table's byte at +0x30 is set gives {table[0], 0xB0E, 0} and its table word, until the count is reached or the
// list ends. That descriptor list goes to func_08C7AE18(records, filled, 0, 1); a zero answer, or a negative one
// other than 0x80410717, ends the function. Otherwise each record walks its entry again: the state word at +8 with
// 0x100 / 0x200 / 0x800 asks the object's virtual 0x94 (self, object) and then 0xA4 (self, table word of the
// object); with 2 / 4 / 8 a byte at +0x31 sends it to func_08B46AA0 instead, and a byte at +0x32 picks
// func_08B471FC over func_08B4665C once func_08B3F910 / func_08B463D4 marked it — only the marked arm goes on to the
// 0x94 virtual, which carries that mark in a2. v0 is the queue's answer, 0 when the list is empty, or the last
// virtual call's; a skipped record (state 0) leaves it alone and an unmarked one leaves it 0.
void func_08B472AC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x40u);
    const u32 list = self + 0x2Cu;
    const u32 count = call(rt, ctx, 0x08B1FDB0u, {list});
    if (count == 0u) return;
    ctx.gpr[29] -= (count * 0xCu + 0x1Eu) & ~0xFu;
    const u32 records = ctx.gpr[29];
    ctx.gpr[29] -= (count * 4u + 0x1Eu) & ~0xFu;
    const u32 pointers = ctx.gpr[29];

    u32 filled = 0u;
    for (u32 node = word(rt, list + 4u); node != 0u; node = word(rt, node + 8u)) {
        const u32 table = word(rt, node);
        if (load8u(rt, table + 0x30u) == 0u) continue;
        const u32 record = records + 0xCu * filled;
        put(rt, pointers + 4u * filled, table);
        put(rt, record + 4u, 0xB0Eu);
        put(rt, record, word(rt, table));
        put(rt, record + 8u, 0u);
        ++filled;
        if (filled == count) break;
    }

    u32 result = call(rt, ctx, 0x08C7AE18u, {records, filled, 0u, 1u});
    if (result == 0u) return;
    if (result != 0x80410717u && signed_of(result) < 0) return;
    if (filled == 0u) return;

    for (u32 index = 0u; index != filled; ++index) {
        const u32 record = records + 0xCu * index;
        const u32 state = word(rt, record + 8u);
        if (state == 0u) continue;
        const u32 object = word(rt, pointers + 4u * index);
        if ((state & 0x100u) != 0u || (state & 0x200u) != 0u || (state & 0x800u) != 0u) {
            (void)call_virtual(rt, ctx, self, 0x94u, {self, object});
            result = call_virtual(rt, ctx, self, 0xA4u, {self, word(rt, object)}).v0;
            continue;
        }
        if ((state & 2u) == 0u && (state & 4u) == 0u && (state & 8u) == 0u) {
            result = 0u;  // v0 = the last mask test (state & 8)
            continue;
        }
        if (load8u(rt, object + 0x31u) != 0u) {
            result = call(rt, ctx, 0x08B46AA0u, {self, object});
            continue;
        }
        const u32 found = call(rt, ctx, 0x08B3F910u, {object + 0x1Au});
        u32 mark = 0u;  // s6 and a2: set only when 0x08B463D4 answers
        if (found != 0u) mark = call(rt, ctx, 0x08B463D4u, {self, object + 0x1Au}) != 0u ? 1u : 0u;
        if (load8u(rt, object + 0x32u) != 0u) result = call(rt, ctx, 0x08B471FCu, {self, object, mark});
        else result = call(rt, ctx, 0x08B4665Cu, {self, object, mark});
        if (mark == 0u) continue;
        (void)call_virtual(rt, ctx, self, 0x94u, {self, object, mark});
        result = call_virtual(rt, ctx, self, 0xA4u, {self, word(rt, object)}).v0;
    }
    ctx.gpr[2] = result;
}

// ---------------------------------------------------------------------------------------------------
void release_wide_string(Runtime &rt, AllegrexContext &ctx, u32 data, u32 empty_cell, u32 flag_slot, u32 destroy) {
    if (data - 0xCu == empty_cell) return;
    const u32 references = call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu});
    if (signed_of(references) > 0) return;
    (void)call(rt, ctx, destroy, {data - 0xCu, flag_slot});
}

// 0x088B0818 (a0 = object with a red-black tree at +8 under the lock +0x20, a1 = key string, a2 = pair {object,
// control block}): under the lock, a null pair does nothing. The key is copy-constructed at frame+4 (0x08B93CD8) and
// looked up (0x08BAEE1C); self+0xC is the end marker. At a node the key cells are compared through 0x08B36170 over
// the shorter length, a non-zero answer used as is and otherwise the length difference: below zero inserts.
// 0x08B9432C copy-constructs the pair at frame+0x10, 0x08BAFA9C inserts it with the found node as the hint, and the
// temporary's control block (frame+0x18) and key cell (frame+0x10) are released. The node's +0x14 then takes the
// object (it and the passed control block get a reference each), the control block at +0x18 is released and
// replaced, and the passed block's extra reference is released. The key temporary (frame+4) goes, the lock is
// released; v0 is the unlock's answer.

} // namespace
} // namespace new_batch_main_994
} // namespace gt::game

#define NEW994(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_994::name, gt::ReturnKind::kind)
NEW994(0x08B472ACu, func_08B472AC, Word);
