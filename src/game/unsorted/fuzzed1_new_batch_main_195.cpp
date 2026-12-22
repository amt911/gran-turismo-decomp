// New batch (main session 195): eighteen 77-81 instruction functions the earlier seeds emitted but no gate could run with
// useful inputs, written as structured C from `tools/disasm` (named locals, `G[n]` only where a call boundary needs a
// register). Delay slots are read as "before the call / branch": a value stored in a `jal`'s delay slot is the caller's,
// never the callee's result. `v0` ends as the asm leaves it on every exit, including the early returns that keep the
// incoming v0 or answer a leftover. Every argument register a callee reads is passed; the callee-saved registers the
// original fills (s0-s7, fp, f20-f31) are set where it sets them and restored on the way out.
// Not drafted here: 0x08B7527C, which registers its frame with 0x08B7470C (setjmp) and resumes through longjmp.
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_195_f1 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call; afterwards `v0` holds its result, as after the original's `jal`.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// The same, with `v1` and `f0` too (a callee that never writes `v1` leaves it, and a float callee answers in `f0`).
GuestResult call_result(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
// A call whose arguments are floats ($f12, ...) and whose answer may be in $f0.
GuestResult call_floats(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                        std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
s32 signed_byte_at(Runtime &rt, u32 address) { return static_cast<std::int8_t>(rt.memory().load8(address)); }
// The bytes at `address` in memory order as a big-endian word (the original's `lwl rt, 3(a)` / `lwr rt, 0(a)` pair).
u32 unaligned_word(Runtime &rt, u32 address) {
    return (static_cast<u32>(rt.memory().load8(address)) << 24) |
           (static_cast<u32>(rt.memory().load8(address + 1u)) << 16) |
           (static_cast<u32>(rt.memory().load8(address + 2u)) << 8) | rt.memory().load8(address + 3u);
}
// Allegrex `trunc.w.s`: toward zero; NaN and out of range give 0x7FFFFFFF.
s32 trunc_w_s(float value) {
    if (value < -2147483648.0f) return static_cast<std::int32_t>(0x80000000u);  // Allegrex saturates both ways
    if (!(value < 2147483648.0f)) return 0x7FFFFFFF;
    return static_cast<s32>(value);
}
// `div.s` of two zeroes is the PSP's default NaN 0x7FC00000, not the host's 0xFFC00000.
float psp_div(float a, float b) {
    if (a == 0.0f && b == 0.0f) return std::bit_cast<float>(0x7FC00000u);
    return a / b;
}

// s0-s7 and fp are callee-saved: the body sets them like the original and the caller's values come back.
class SavedRegisters {
public:
    explicit SavedRegisters(AllegrexContext &ctx) : ctx_(ctx) {
        for (unsigned i = 0u; i < 8u; ++i) saved_[i] = ctx.gpr[16u + i];
        saved_[8] = ctx.gpr[30];
    }
    ~SavedRegisters() {
        for (unsigned i = 0u; i < 8u; ++i) ctx_.gpr[16u + i] = saved_[i];
        ctx_.gpr[30] = saved_[8];
    }
    SavedRegisters(const SavedRegisters &) = delete;
    SavedRegisters &operator=(const SavedRegisters &) = delete;

private:
    AllegrexContext &ctx_;
    u32 saved_[9];
};

// $f20-$f31 are callee-saved the same way.
class SavedFloats {
public:
    explicit SavedFloats(AllegrexContext &ctx) : ctx_(ctx) {
        for (unsigned i = 0u; i < 12u; ++i) saved_[i] = ctx.fpr[20u + i];
    }
    ~SavedFloats() {
        for (unsigned i = 0u; i < 12u; ++i) ctx_.fpr[20u + i] = saved_[i];
    }
    SavedFloats(const SavedFloats &) = delete;
    SavedFloats &operator=(const SavedFloats &) = delete;

private:
    AllegrexContext &ctx_;
    float saved_[12];
};

// --- 0x08B636A0, 0x08B72830, 0x08B75DA0: one value of a serialized stream -------------------------------------------
// a0's low byte picks the encoding through the function's own jump table (0x08C95EF8 / 0x08C967C8 / 0x08C96B60, whose
// entries are the blocks below): kinds 0, 3 and 11 read a big-endian word and advance the cursor by 4, kinds 4 and 12 the
// same word and advance by 8, kind 1 a varint through `read_short`, kind 9 one through `read_long`, kind 2 an unsigned
// half and kind 10 a sign-extended one (each advancing by 2). A kind above 12 calls 0x08B77B04 first. A nonzero value is
// offset by `base` — by the incoming cursor when (a0 & 0x70) == 0x10 — and, when the low byte as a signed char is negative
// (the 0x80 flag), read once through that pointer; the answer goes to *destination and v0 is the new cursor.
u32 read_stream_value(Runtime &rt, AllegrexContext &ctx, u32 opcode, u32 base, u32 cursor, u32 destination,
                      u32 scratch, u32 read_short, u32 read_long) {
    const u32 selector = opcode & 0xFFu;
    const u32 kind = selector & 0xFu;
    u32 value = 0u;
    u32 next = cursor;
    if (kind >= 0xDu) call(rt, ctx, 0x08B77B04u, {opcode});
    switch (kind) {
    case 0u:
    case 3u:
    case 11u:
        value = unaligned_word(rt, cursor);
        next = cursor + 4u;
        break;
    case 4u:
    case 12u:
        value = unaligned_word(rt, cursor);
        next = cursor + 8u;
        break;
    case 1u:
    case 9u:
        call(rt, ctx, kind == 1u ? read_short : read_long, {cursor, scratch});
        value = word(rt, scratch);
        next = ctx.gpr[2];
        break;
    case 2u:
        value = (static_cast<u32>(rt.memory().load8(cursor + 1u)) << 8) | rt.memory().load8(cursor);
        next = cursor + 2u;
        break;
    case 10u: {
        const u32 raw = (static_cast<u32>(rt.memory().load8(cursor + 1u)) << 8) | rt.memory().load8(cursor);
        value = static_cast<u32>(static_cast<std::int16_t>(raw));
        next = cursor + 2u;
        break;
    }
    default:
        // Kinds 5..8 reach the same 0x08B77B04 call through their table entries and kinds 13..15 have no entry (the
        // original jumps past its table): no route reaches either, and the value stays 0.
        if (kind < 0xDu) call(rt, ctx, 0x08B77B04u, {opcode});
        break;
    }
    if (value != 0u) {
        const u32 chosen = (selector & 0x70u) == 0x10u ? cursor : base;
        ctx.gpr[18] = chosen;
        const u32 at = value + chosen;
        if (static_cast<s32>(static_cast<std::int8_t>(selector)) < 0) value = word(rt, at);
        else value = at;
    }
    ctx.gpr[4] = value;  // the delay slot of the store: a0 ends as the answer
    put(rt, destination, value);
    return next;
}

// --- 0x089CB3F4: one released range of a container triple ----------------------------------------------------------
// The words at base + 0, + 4 and + 8 are the begin, end and capacity pointers: `walk` runs over the elements
// (0x08C01F00 or 0x08BEEA84 with begin, end - begin and a flag in the frame), and a non-null begin is released with
// 0x08A5BC54(begin, bytes, 4) — the byte count of the 4-byte-element triples comes back from (end - begin) / 4 * 4.
void release_range(Runtime &rt, AllegrexContext &ctx, u32 base, u32 walk, u32 flag, bool word_elements) {
    const u32 begin = word(rt, base);
    const u32 end = word(rt, base + 4u);
    const u32 capacity = word(rt, base + 8u);
    call(rt, ctx, walk, {begin, end - begin, flag});
    if (begin != 0u) {
        u32 bytes = capacity - begin;
        if (word_elements) bytes = static_cast<u32>(static_cast<s32>(bytes) >> 2) << 2;
        call(rt, ctx, 0x08A5BC54u, {begin, bytes, 4u});
    }
}

// 0x08BE427C (a0 = a list head): every node of the circular list that word(a0) starts is released. A node's children
// (word(node + 0x18), the next one at child + 4) are each announced to 0x08BBD1B8(node + 0x18, sp + 4) — the answer's
// v0/v1 are copied over the block at sp + 0xC — and then released through the virtual at +4 of their vtable. The
// refcounted word at node + 0x10 drops its count at +8 and, at one, releases through its virtual +0xC. The text at
// node + 8, unless it is the empty marker 0x08D75298, goes to 0x08B60804(text - 4, -1) and, when that answers <= 0, to
// 0x08B93554(text - 0xC, sp); then the node itself goes to 0x08B35254. An empty list (word(a0) == a0) changes nothing.

// 0x088331F4 (a0 = a record to rename, a1 = a name, a2 = a count, a3 = a pointer to the object): with a positive count the
// object's virtual +0x54 is asked for a float (kept in f20), the name is turned into text by 0x088297A8(sp + 8, name)
// (0x08A5BB7C(0x08C9A2F8) reports a missing one), 0x088294D0(slot) -> 0x0885EDF8 gives the record and 1000 * f20
// truncated goes to its word +0x648 (the asm stores the integer itself, `swc1 $f1`). Otherwise 0x088297A8(sp + 4, name) ->
// 0x088294D0 -> 0x0885EDEC gives it, whose word +0x648 is taken as an integer, converted to a float and divided by 1000
// (0x08A87EEC(sp, that)); a0, when it is not sp, receives the text with 0x08A5BAD8. Both paths release their slot.

// 0x0886A13C (a0 = a record whose ring of 132-byte entries starts at +0x420C): 0x08875088(a0 + 8) runs once, then
// 0x08875090(a0 + 8) until it answers nonzero (v0 = 1). Each round locks a0 + 0x4210 (0x08B344E0) and takes the ring's
// tail halfword at +0x4202 and head halfword at +0x4200: with a difference it copies 0x7E bytes from the entry's +5 into
// sp, keeps the entry's first word (a1 of the next calls), bumps the tail (mod 0x80) and reads the entry's signed byte +4
// (the tag, -1 when the ring is empty); then it unlocks (0x08B3457C). A negative tag ends the loop (v0 = s6). Otherwise
// 0x08875108(a0 + 8) runs and, for tag 0, 0x088750AC(a0 + 8, sp) — for tag 1, 0x088750C8(a0 + 8, sp) — whose zero answer
// clears s6; any other tag keeps it. 0x08875108(a0 + 8, 0) closes the round.

// 0x08905BE0 (a0 = this): word(this) is stored back as this and the byte distance self - old word(self) is the argument
// of 21 member initialisers (0x08BD2BD8 for +4, +8, +0xC, +0x10, +0x14 and +0x78, 0x08BD2C68 for +0x18, 0x08BD2BF0 for
// +0x4C, 0x08BD2C94 for +0x64 and +0x68, 0x08BD2CB8 for +0x58, 0x08BD2C08 for +0x40, 0x08BD2CDC for +0x28..+0x3C,
// 0x08BD2D00 for +0x74, 0x08BD2C20 for +0x7C, 0x08BD2D24 for +0x80); 0x08BD2C38(this + 0x84, distance) finishes by a jump.

// 0x0892A454 (a0 = a vector of 28-byte elements, a1 = a record, a2 and a3 unused): 0x0892A424(sp + 4, a1) prepares the
// visitor, then the record's index word(a1) is compared (unsigned) with (word(a0 + 4) - word(a0)) / 28: below it
// 0x08BDEE7C(a0, word(a0) + index * 28, word(a0 + 4)) runs, otherwise 0x08BDF434(a0, index - count, sp + 4). Both
// visitors are closed with 0x08BDD7C8(word(sp + 0x14), word(sp + 0x18), sp + 1) and 0x08BDD7B8(word(sp + 8),
// word(sp + 0xC), sp), each releasing its pointer (0x08B35254) when it is set. Finally, for each of the record's count
// word(a1) entries, 0x0892A37C(word(a0) + i * 28, word(word(a1 + 4) + i * 4)) runs; v0 is the count word when the loop is
// skipped, else the last call's answer.

// 0x0898B0E0 (a0 = an output string, a1 = a holder): 0x089896CC(sp + 0xC, a1) answers the record at sp + 0xC
// (0x08CA39F0 reports a missing one) whose floats +0x1EC (f20) and +0x1F0 (f21) are kept. 0x08A98C1C(sp + 8, 2) formats
// f20 into sp + 8, the output is assigned it (0x08A5BAD8 unless it is sp + 8) and sp + 8 is released. Then word(a0) —
// the holder object, 0x08CA39E8 reported when null — is asked for the virtual at +0x88 of its vtable: 0x08A87EEC(sp + 4,
// f20) and that virtual(holder, 0, sp + 4), sp + 4 released; the same with f21 into sp and the virtual(holder, 1, sp),
// then sp, sp + 8 and sp + 0xC released.

// 0x0899000C (a0 = this): bit 14 of word(this + 0xE0) is taken out and kept (fp), the words +0x220 and +0x224 cleared,
// the block +0x4A8..+0x4BC zeroed (the word +0x4B4 is 1), the byte +0x4C0 cleared, the bytes +0x1F4 and +0x166 set to 1,
// the byte +0x168 and the word +0x16C cleared, the word +0x120 set to 1 and 0x40000 ORed into +0xE0. Then each of the
// 0x80 slots from this + 0x228 gets 0x08D74FDC in sp + 4, 0x08B855E0(slot, sp + 4) and its text released (the empty
// marker 0x08D74FD0 skipped; 0x08B60804(text - 4, -1) and, when that answers <= 0, 0x08B8542C(text - 0xC, sp)). Bit 14
// comes back at the end, and v0 is the word stored at +0xE0.

// --- 0x089EC820: a printf-like formatter on a record --------------------------------------------------------------
// (a0 = the record, a1 = the format, a2..t3 = its arguments, spilled to sp + 0x238 as the va_list)
void format_record(Runtime &rt, AllegrexContext &ctx, u32 frame_base) {
    const u32 self = ctx.gpr[4];
    const u32 format = ctx.gpr[5];
    ctx.gpr[17] = self;
    ctx.gpr[19] = format;
    if (rt.memory().load8(self + 0x24u) != 0u) {
        if (static_cast<s32>(word(rt, self + 0x20u)) > 0) {
            u32 done = 0u;
            do {
                const u32 sink = word(rt, self + 0x10u);
                ++done;
                ctx.gpr[16] = sink;
                ctx.gpr[18] = done;
                if (sink == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA7CD0u});
                call(rt, ctx, 0x08A71AB8u, {sink, 9u});
                put(rt, self + 0x28u, word(rt, self + 0x28u) + 1u);
            } while (static_cast<s32>(done) < static_cast<s32>(word(rt, self + 0x20u)));
        }
    }
    const u32 args = frame_base + 0x238u;
    const u32 buffer = frame_base + 4u;
    ctx.gpr[20] = buffer;
    put(rt, frame_base, args);
    const u32 length = call(rt, ctx, 0x08B375C8u, {buffer, 0x200u, format, args});
    ctx.gpr[18] = length;
    const u32 sink = word(rt, self + 0x10u);
    ctx.gpr[16] = sink;
    if (sink == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA7CD0u});
    call_indirect(rt, ctx, word(rt, word(rt, sink) + 0x10Cu), {sink, buffer, length});
    put(rt, self + 0x28u, word(rt, self + 0x28u) + length);
    const u32 format_length = call(rt, ctx, 0x08B35F60u, {format});
    const u32 end = format + format_length;
    const u32 last = static_cast<u32>(signed_byte_at(rt, end - 1u));
    const u32 newline = (last ^ 0xAu) < 1u ? 1u : 0u;
    ctx.gpr[3] = newline;
    rt.memory().store8(self + 0x24u, static_cast<std::uint8_t>(newline));
    ctx.gpr[2] = end;
}

// 0x08A39E64 (a0 = this, a1 = a byte buffer): 0x08B35F60(a1) answers the length. Up to 10 times: the room left is
// 0x100 - word(this + 0x20); when the whole buffer fits it is copied into this + 0x14 under the lock at this + 0x124
// (0x08C1B60C) and 0x08B2E2B8(0x4E20) finishes by a jump; otherwise 0x08B35DA0(room) takes that much room, 0x08B7C830
// (copy, buffer, room) fills it, this + 0x14 gets it under the lock, 0x08B35254(copy) releases it, the buffer moves up and
// the loop asks again after 0x08B2E2B8(0x4E20); the tenth round returns without asking. v0 is the last ask otherwise.
void func_08A39E64(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(ctx);
    const u32 self = ctx.gpr[4];
    u32 buffer = ctx.gpr[5];
    ctx.gpr[20] = self;
    ctx.gpr[19] = buffer;
    ctx.gpr[21] = self + 0x124u;
    ctx.gpr[23] = 0x100u;
    ctx.gpr[22] = 0xAu;
    u32 pending = call(rt, ctx, 0x08B35F60u, {buffer});
    ctx.gpr[18] = pending;
    for (;;) {
        const u32 room = 0x100u - word(rt, self + 0x20u);
        if (static_cast<s32>(room) > 0) {
            if (static_cast<s32>(room) < static_cast<s32>(pending)) {
                pending -= room;
                ctx.gpr[18] = pending;
                const u32 copy = call(rt, ctx, 0x08B35DA0u, {room});
                ctx.gpr[16] = copy;
                call(rt, ctx, 0x08B7C830u, {copy, buffer, room});
                call(rt, ctx, 0x08B344E0u, {ctx.gpr[21]});
                call(rt, ctx, 0x08C1B60Cu, {self + 0x14u, copy, room});
                call(rt, ctx, 0x08B3457Cu, {ctx.gpr[21]});
                call(rt, ctx, 0x08B35254u, {copy});
                buffer += room;
                ctx.gpr[19] = buffer;
            } else {
                call(rt, ctx, 0x08B344E0u, {ctx.gpr[21]});
                call(rt, ctx, 0x08C1B60Cu, {self + 0x14u, buffer, pending});
                call(rt, ctx, 0x08B3457Cu, {ctx.gpr[21]});
                tail_call(ctx, 0x08B2E2B8u, {0x4E20u});
                return;
            }
        }
        call(rt, ctx, 0x08B2E2B8u, {0x4E20u});
        ctx.gpr[22] -= 1u;
        if (ctx.gpr[22] == 0u) return;
    }
}

// 0x08ACECFC (a0 = this): the constructor of a large record. The vtable 0x08CD6B28 goes to word(this); 0x08B2EE10
// (this + 4, 2, 0x300), 0x08B2EE10 (this + 0x18, 2, 0x303) and 0x08B2EDD4 (this + 0x2C, 0x08CB49D4) set three members up,
// 0x08B0CC04(this + 0x40) another, the bytes +0x160 and +0x162 are cleared and 0x08B28DCC(this + 0x164) runs.
// word(this + 0x244) = this + 0x240, the words +0x300, +0x30C, +0x314, +0x31C, +0x328, +0x32C and +0x330 are cleared,
// 0x08B28D34 runs on +0x334, +0x360, +0x38C, +0x448 and +0x474, 0x08B28DCC on +0x3B8, +0x420 and +0x4A0,
// word(this + 0x510) = 4, +0x514 = -1 and +0x518 = 0, 0x08B2EEB8 runs on +4, +0x18 and +0x2C, 0x08C7AD70 runs and
// word(this + 0x240) is cleared. v0 is 0x08C7AD70's answer.
void func_08ACECFC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(ctx);
    const u32 self = ctx.gpr[4];
    ctx.gpr[16] = self;
    ctx.gpr[19] = self + 4u;
    ctx.gpr[18] = self + 0x18u;
    ctx.gpr[17] = self + 0x2Cu;
    put(rt, self, 0x08CD6B28u);
    call(rt, ctx, 0x08B2EE10u, {self + 4u, 2u, 0x300u});
    call(rt, ctx, 0x08B2EE10u, {self + 0x18u, 2u, 0x303u});
    call(rt, ctx, 0x08B2EDD4u, {self + 0x2Cu, 0x08CB49D4u});
    call(rt, ctx, 0x08B0CC04u, {self + 0x40u});
    rt.memory().store8(self + 0x160u, 0u);
    rt.memory().store8(self + 0x162u, 0u);
    call(rt, ctx, 0x08B28DCCu, {self + 0x164u});
    put(rt, self + 0x244u, self + 0x240u);
    put(rt, self + 0x300u, 0u);
    put(rt, self + 0x30Cu, 0u);
    put(rt, self + 0x314u, 0u);
    put(rt, self + 0x31Cu, 0u);
    put(rt, self + 0x328u, 0u);
    put(rt, self + 0x32Cu, 0u);
    put(rt, self + 0x330u, 0u);
    call(rt, ctx, 0x08B28D34u, {self + 0x334u});
    call(rt, ctx, 0x08B28D34u, {self + 0x360u});
    call(rt, ctx, 0x08B28D34u, {self + 0x38Cu});
    call(rt, ctx, 0x08B28DCCu, {self + 0x3B8u});
    call(rt, ctx, 0x08B28DCCu, {self + 0x420u});
    call(rt, ctx, 0x08B28D34u, {self + 0x448u});
    call(rt, ctx, 0x08B28D34u, {self + 0x474u});
    call(rt, ctx, 0x08B28DCCu, {self + 0x4A0u});
    put(rt, self + 0x510u, 4u);
    put(rt, self + 0x514u, 0xFFFFFFFFu);
    put(rt, self + 0x518u, 0u);
    call(rt, ctx, 0x08B2EEB8u, {self + 4u});
    call(rt, ctx, 0x08B2EEB8u, {self + 0x18u});
    call(rt, ctx, 0x08B2EEB8u, {self + 0x2Cu});
    call(rt, ctx, 0x08C7AD70u, {});
    put(rt, self + 0x240u, 0u);
}

// --- 0x08B6C020: the library square root on single floats ----------------------------------------------------------
// (f12 = x) |x| above 0x7F7FFFFF (infinity or a NaN) answers x + x * x; +-0 answers x; a negative x answers
// (x - x) / (x - x), the PSP's default NaN. Otherwise the biased exponent (a denormal is shifted up first, counting the
// shifts) and the 24-bit mantissa give 25 rounds of the restoring square root; a remainder left over rounds the result up
// when its last bit is set; the result bits are (root >> 1) + 0x3F000000 + (half exponent << 23).
void sqrt_bits(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    const float x = ctx.fpr[12];
    const u32 bits = std::bit_cast<u32>(x);
    const u32 magnitude = (bits << 1) >> 1;  // `ins v1, zero, 31, 1`: the sign cleared
    if (magnitude > 0x7F7FFFFFu) {
        const float square = psp_mul(x, x);
        ctx.fpr[12] = x + square;
        ctx.fpr[0] = ctx.fpr[12];
        return;
    }
    if (magnitude == 0u) {
        ctx.fpr[0] = x;
        return;
    }
    if (static_cast<s32>(bits) < 0) {
        const float zero = x - x;
        ctx.fpr[12] = psp_div(zero, zero);
        ctx.fpr[0] = ctx.fpr[12];
        return;
    }
    s32 exponent = static_cast<s32>(bits) >> 23;
    u32 mantissa = bits;
    if (magnitude <= 0x7FFFFFu) {
        u32 shifts = 0u;
        if ((bits & 0x800000u) == 0u) {
            do {
                mantissa <<= 1;
                ++shifts;
            } while ((mantissa & 0x800000u) == 0u);
        }
        exponent = exponent - static_cast<s32>(shifts) + 1;
    }
    u32 scaled = (mantissa & 0x7FFFFFu) | 0x800000u;
    const s32 unbiased = exponent - 0x7F;
    if ((unbiased & 1) != 0) scaled <<= 1;
    u32 remainder = scaled << 1;
    const s32 half = unbiased >> 1;
    u32 root = 0u;
    u32 answer = 0u;
    u32 step = 0x1000000u;
    for (u32 rounds = 0x19u; rounds != 0u; --rounds) {
        const u32 trial = root + step;
        if (!(static_cast<s32>(remainder) < static_cast<s32>(trial))) {
            remainder -= trial;
            answer += step;
            root = trial + step;
        }
        remainder <<= 1;
        step >>= 1;
    }
    if (remainder != 0u) answer += answer & 1u;
    const u32 result =
        static_cast<u32>(static_cast<s32>(answer) >> 1) + 0x3F000000u + (static_cast<u32>(half) << 23);
    ctx.fpr[12] = std::bit_cast<float>(result);
    ctx.fpr[0] = ctx.fpr[12];
}

// --- 0x08B31D40: one block of a save channel -----------------------------------------------------------------------
// The 0x80 bytes from `source` go to `destination` in 16-byte blocks (the original's aligned `lw`/`sw` pairs).
void copy_block(Runtime &rt, u32 destination, u32 source) {
    for (u32 offset = 0u; offset != 0x80u; offset += 0x10u) {
        put(rt, destination + offset, word(rt, source + offset));
        put(rt, destination + offset + 4u, word(rt, source + offset + 4u));
        put(rt, destination + offset + 8u, word(rt, source + offset + 8u));
        put(rt, destination + offset + 0xCu, word(rt, source + offset + 0xCu));
    }
}

// 0x08B31D40 (a0 = an object, a1 = a byte for a flag, a2 = a block of 0x80 bytes, t0 = a word): the object's virtual
// +0x64 must answer nonzero. Then channel 0xD reads a block into sp: its first word must be 1, which also goes to *a1 (a
// word that is not 1 ends the call with v0 = 1). Channel 0xE fills the block again and its 0x80 bytes are copied to a2
// (16-byte words when a2 is 4-aligned, bytes otherwise), then channel 0xF's first halfword goes to *t0. v0 = 1 on success
// and 0 when a channel answers negative.

// 0x08B42710 (a0 = this, a1 = a mode byte): a 64-bit stamp throttle. The object at word(this + 0xB0) is asked for the
// stamp in (v0, v1) through the virtual at +0x1C of its vtable; the distance from the words at +0x918 / +0x91C becomes a
// magnitude (its sign bit applied to both halves, then a two's-complement negation with a borrow). A nonzero mode, a
// distance whose high word is positive, or a low word from 0x4E21 on runs the work at once; a smaller one asks the object
// at word(this + 0x930) and the work runs only when its word +0x644 is not 0x64 and the low word reaches at least 0xBB9,
// else v0 is that object (or the leftover comparison's answer). The work puts 2 in the frame's word +0x14, calls
// 0x08B47AD4(sp, 0x10), takes 0x08B47B40(sp, 0) for a record and fills its words 0, 4, 8 and 0xC with 0, 0, the stamp's v0
// and its v1, records the stamp at +0x918 / +0x91C, calls 0x08B426A8(this, this's virtual +0x94, sp, 1) and ends the frame
// with 0x08B47ACC(sp); v0 is that answer.

// --- 0x08B636A0, 0x08B72830, 0x08B75DA0: the four-argument wrappers of read_stream_value -------------------------
// (a0 = the kind byte, a1 = the base, a2 = the cursor into the serialized stream, a3 = where the value goes)



// 0x089CB3F4 (a0 = this): the destructor of a record with four container triples. The vtable 0x08CC9FD8 goes to word(this)
// and 0x08CCA230 to word(this + 0x38); the triples at +0x150 and +0x144 are walked by 0x08C01F00 and those at +0x138 and
// +0x12C by 0x08BEEA84 (the flag each one writes sits at sp + 3, + 2, + 1 and + 0), each released through 0x08A5BC54 with
// 4-byte elements for the latter two; 0x08A0DD40(this) finishes.

// 0x08C64BB4 (a0 unused, a1 and a2 = two word pairs, a3 = a byte flag, t0, t1, t2): the pairs' words go to the block at
// sp + 0x14 / sp + 0x1C, sp + 8 gets the empty marker 0x08D774A4 and 0x08C637BC (flag set) or 0x08C61C54 (clear) is called
// with (a0, sp + 0x1C, sp + 0x14, t0, t1, sp + 8); its (v0, v1) go over the blocks at sp + 0x1C and sp + 0x30. Then
// word(sp + 8) is kept, 0x08B5C230() answers the word stored at sp + 4, 0x08B61A80(kept, t2, t1, sp + 4) runs and the pair
// at sp + 0x1C is copied to sp + 0xC: unless word(sp + 8) - 0xC is still the marker, 0x08B60804(word(sp + 8) - 4, -1) and,
// when that answers <= 0, 0x08C74884(word(sp + 8) - 0xC, sp) release it. v0 / v1 are the pair at sp + 0xC / sp + 0x10.



} // namespace
} // namespace new_batch_main_195_f1
} // namespace gt::game

#define NEW195(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_195_f1::name, gt::ReturnKind::kind)
NEW195(0x08A39E64u, func_08A39E64, Word);
NEW195(0x08ACECFCu, func_08ACECFC, Word);
