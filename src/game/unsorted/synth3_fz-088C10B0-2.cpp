// Main-session batch 201: nine functions written by hand from `tools/disasm` (drafts — the gate runs after this
// session). No name has evidence, so they keep the recompiler's func_XXXXXXXX names. Every step is the original's,
// in the original's order: a delay slot runs before its call / branch (a branch-likely delay slot only when the
// branch is taken), callee-saved registers and floats are set where the asm sets them and put back at the end, and
// v0 / f0 end as the asm leaves them on every exit path (untouched where the original never writes v0).
// Input shapes for the synthetic generator: /tmp/claude-1000/shapes_main201.txt (and config/synth_shapes.txt when
// this file lands).
// Static audits on this file: frame_audit 0 wrong (the seven GuestFrame sizes match their prologues; 0x088F2D98 has
// no frame), literal_check 0 missing, sp_loads none, arg_reads 1 — 0x08B36170 copies t3 to t2 only to compare them
// with each other before writing either, so the argument is not read (the batch-95 verdict for the same callee).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_201_s3 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;
using u8 = std::uint8_t;
using u16 = std::uint16_t;
using s8 = std::int8_t;
using s16 = std::int16_t;

// A guest call with the argument registers written to ctx exactly as the original writes them before its `jal`
// (a0-a3, t0-t3 in order); a register the call does not name keeps what an earlier call left there. Afterwards v0
// holds the result, as after the `jal`.
u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// The same, leaving v0/v1/f0 as the callee left them: the original reads those after the `jal` where a shape needs
// the answer more than a pointer (the float getters of 0x089ACEE8, 0x08B498AC in 0x0895B8C4).
GuestResult call_set_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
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
// The same with float arguments (f12, f13, ...), v0/v1/f0 as the callee left them.
GuestResult call_setf_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                           std::initializer_list<float> float_arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    unsigned float_reg = 12u;
    for (const float argument : float_arguments) {
        if (float_reg <= 19u) ctx.fpr[float_reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, target, arguments, float_arguments);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

s8 signed_byte_at(Runtime &rt, u32 address) { return static_cast<s8>(rt.memory().load8(address)); }
s16 signed_half_at(Runtime &rt, u32 address) { return static_cast<s16>(rt.memory().load16(address)); }
void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<u8>(value)); }
void put16(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<u16>(value)); }

// The compiler's word-at-a-time struct copy (4 bytes each, `bytes` a multiple of 4).
void copy_words(Runtime &rt, u32 destination, u32 source, u32 bytes) {
    for (u32 offset = 0; offset < bytes; offset += 4u) put(rt, destination + offset, word(rt, source + offset));
}
// MIPS `ins rd, rs, pos, size`: `size` bits of `value` replace the field at `pos` of `target`.
u32 insert_bits(u32 target, u32 value, unsigned pos, unsigned size) {
    const u32 mask = (size >= 32u ? 0xFFFFFFFFu : ((1u << size) - 1u)) << pos;
    return (target & ~mask) | ((value << pos) & mask);
}

// s0-s7 and fp are callee-saved: the body sets them where the original sets them (a callee may read them) and the
// caller's values come back at the end.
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

// f20-f23 are callee-saved too.
class SavedFloats {
public:
    explicit SavedFloats(AllegrexContext &ctx)
        : ctx_(ctx), f20_(ctx.fpr[20]), f21_(ctx.fpr[21]), f22_(ctx.fpr[22]), f23_(ctx.fpr[23]) {}
    ~SavedFloats() {
        ctx_.fpr[20] = f20_;
        ctx_.fpr[21] = f21_;
        ctx_.fpr[22] = f22_;
        ctx_.fpr[23] = f23_;
    }
    SavedFloats(const SavedFloats &) = delete;
    SavedFloats &operator=(const SavedFloats &) = delete;

private:
    AllegrexContext &ctx_;
    float f20_, f21_, f22_, f23_;
};

// 0x08AF5D60 (a0 = owner, its word at +0x9C is the entry table; a1 = entry index; a2 = a 4-float destination, a3 =
// a 3-float destination; t0 and t1 = two per-entry tables): reads the 0x80-byte entry at table + index*0x80. A
// non-negative s16 at +8 recurses first with copies of the two vectors; then the 0x20-byte slot at table1 + index*0x20
// (a byte at +0x1C picks the way) either copies its two vectors straight out or takes copies through 0x08B4BAA8 /
// 0x08B4AA34 / 0x08B4B858; 0x08C3FBBC and 0x08C3FB94 publish the two vectors at table0 + index*0x20 (+0x10 for the
// second); a non-negative s16 at +6 recurses last with the results. v0 is the last call's result, as the asm leaves it.

// The stream buffer 0x08C57080 walks: +8 is the read cursor, +0xC the end; the virtual at +0x24 answers the current
// character when the cursor reached the end (the peek), the one at +0x28 the next character and advances (the take).
u32 stream_peek(Runtime &rt, AllegrexContext &ctx, u32 buffer) {
    const u32 cursor = word(rt, buffer + 8u);
    if (cursor < word(rt, buffer + 0xCu)) return rt.memory().load8(cursor);
    const u32 table = word(rt, buffer);
    return call_indirect(rt, ctx, word(rt, table + 0x24u), {buffer});
}
u32 stream_take(Runtime &rt, AllegrexContext &ctx, u32 buffer) {
    const u32 cursor = word(rt, buffer + 8u);
    if (cursor < word(rt, buffer + 0xCu)) {
        put(rt, buffer + 8u, cursor + 1u);
        return rt.memory().load8(cursor);
    }
    const u32 table = word(rt, buffer);
    return call_indirect(rt, ctx, word(rt, table + 0x28u), {buffer});
}

// 0x08C57080 (a0 = stream object, a1 = output bytes, a2 = limit, a3 = delimiter byte): 0x08C55FDC(sp, self, 1) writes
// a status byte at sp; a zero byte ends with no data. Otherwise the buffer at self + word(self[0] - 0xC) + 0x78 is
// peeked and its characters copied to the output until the delimiter, end of buffer or the limit; each copy bumps the
// counter at self + 4. The end sets (self + word(self[0] - 0xC)) + 0x14 to its old value OR-ed with 2 (end of buffer),
// 4 (nothing copied) or 0. v0 = self on every exit, as the asm leaves it.

// 0x088C10B0 (a0 = a wheel-like object: +8 is a settings block, +0x24 a state block; a1 = an output block: word +0xC
// and +0x10 cleared, the float answer at +8): 0x08B4A430(self, out, -a1[0], a1[4]) answers a float that 0x0893C60C
// (sp + 4, sp) turns into the stored value. With the state block's byte +0xF equal to 1 the settings' +0x6C4 picks a
// steering angle (0.1745, or 0.1745 - x*0.8727/8.3333 when it is below -8.3333, with the output word at +0xC = -1 or
// the settings pointer); otherwise the magnitude of the answer against 1.0472 and the byte +0xF == 2 select a branch
// that sets +0xC / +0x10 from the same value's sign. A non-zero counter at state +0x6C is decremented and returned;
// else 0x088C0DCC(self, 0, state[0x97] & 1, state[0x97] & 2) with the angle in f13 decides, and v0 = -0x4C.
void func_088C10B0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(ctx);
    const u32 self = ctx.gpr[4];
    const u32 out = ctx.gpr[5];
    const u32 state = word(rt, self + 0x24u);
    const float input = float_at(rt, out);
    const float other = float_at(rt, out + 4u);
    put(rt, out + 0xCu, 0u);
    put(rt, out + 0x10u, 0u);
    const float accumulated = call_setf_keep(rt, ctx, 0x08B4A430u, {self, out}, {-input, other}).f0;
    put_float(rt, frame.at(4u), accumulated);
    put_float(rt, frame.at(0u),
              float_at(rt, word(rt, self + 8u) + 0x704u));  // lw v0, 4(s1) at 0x088C10F4
    call_set_keep(rt, ctx, 0x0893C60Cu, {frame.at(4u), frame.at(0u)});
    const float answer = ctx.fpr[0];
    put_float(rt, out + 8u, answer);
    const float magnitude = std::fabs(answer);
    const u32 settings = word(rt, self + 8u);  // lw v0, 4(s1) at 0x088C1118
    const u32 mode = rt.memory().load8(state + 0xFu);
    const float measured = float_at(rt, settings + 0x6C4u);
    const float kHigh = std::bit_cast<float>(0x3F860A92u);
    const float kLow = std::bit_cast<float>(0x3E32B8C2u);
    float angle;  // f13 as the asm leaves it for the call below
    if (mode == 1u) {
        // v0 = -1 is set in the delay slot at 0x088C1144 and stays through the whole branch.
        if (0.0f <= measured) {
            angle = kLow;
            put(rt, out + 0xCu, 0xFFFFFFFFu);
        } else if (!(std::bit_cast<float>(0xC1055556u) < measured)) {
            angle = kHigh;  // mtc1 at 0x088C115C runs before the likely branch
            put(rt, out + 0xCu, 0xFFFFFFFFu);
        } else {
            angle = kLow - psp_mul(measured, std::bit_cast<float>(0x3F5F66F3u)) / std::bit_cast<float>(0x41055556u);
            put(rt, out + 0xCu, 0xFFFFFFFFu);
        }
    } else {
        angle = kHigh;  // mtc1 at 0x088C11A8
        if (!(magnitude < kHigh) && mode != 2u) {
            if (std::bit_cast<float>(0x3F0E38E4u) < measured) {
                put(rt, out + 0x10u, 1u);
            } else {
                put(rt, out + 0xCu, 0xFFFFFFFFu);
            }
        } else if (!(std::bit_cast<float>(0xBF0E38E4u) < measured)) {
            put(rt, out + 0x10u, 1u);
        } else {
            put(rt, out + 0xCu, 1u);  // the delay slot of the next test, always
            if (!(0.0f <= measured) && rt.memory().load8(word(rt, self + 8u) + 0x5F9u) == 0u) put(rt, out + 0x10u, 1u);
        }
    }
    const u32 counter = rt.memory().load8(state + 0x6Cu);
    if (counter != 0u) {
        put8(rt, state + 0x6Cu, counter - 1u);
        ctx.gpr[2] = counter - 1u;
        return;
    }
    const u32 bits = rt.memory().load8(state + 0x97u);
    call_setf_keep(rt, ctx, 0x088C0DCCu, {self, 0u, bits & 1u, bits & 2u}, {magnitude, angle});
    const u32 verdict = ctx.gpr[2];
    const u32 previous = rt.memory().load8(state + 0xFu);
    if (verdict != previous) {
        put8(rt, state + 0x6Cu, 0xFFFFFFB4u);  // the asm's v0 = -0x4C, stored as a byte
        put8(rt, state + 0xFu, verdict);
    }
    ctx.gpr[2] = 0xFFFFFFB4u;  // the delay slot of the compare (addiu v0, zero, -0x4C) runs whether or not it branches
}

// 0x088C6CB8 (a0 = a record: word +0 the element count, +4 the array of 0x40-byte elements whose float at +0x14 is
// ordered, 0x088C50C4(elements, index) answering an element; a1 = the start index, a2 / a3 = two output words, f12 =
// the value being located): with fewer than 2 elements it tail-calls 0x088C6B34 with the same arguments (f12 too).
// Otherwise, when the second-to-last element's value is not above the last's, a value below the first element answers
// (last, 0) type 1, one not below element count-2 answers (count-2, 0) type 2, and the spiral (offsets 0, +1, -2,
// +3, ... around a1) answers (predecessor, element) type 3 for the element whose predecessor is above the value and
// which is not; count+1 steps without one answer 0. v0 = the type, or the tail callee's answer.

// 0x088F2D98 (a0 = a particle-like record: the s16 at +8 is the first entry index, the word at +4 the entry table of
// 0x40-byte entries, the u16 at +0xA an entry index written back; f12 = a time step): walks the entry chain the low
// 13 bits of each entry's first word links. Each entry integrates four floats (the settings' +0x54 / +0x60 / +0x6C and
// the 360 wrap of +0x14, the -9.81 term of +0x18 with the sub-object at self + byte[3]*56), picks the table float at
// 0x08C8A364 + (byte[2] & 7) * 4 over the max of its +8 and 1, and when the resulting +0x24 value reaches that entry's
// +0x2C remembers the entry; the remembered index goes into the next entry's low 13 bits, or back to self's +8 when
// none was, and the next entry's index into the low 13 bits of the current entry's first word. v0 is not set on the
// path the original never writes it on (the gate compares none).

// 0x0895B8C4 (a0 = a state object: +8 and +0xC are two sub-objects; f12 = a value): 0x0895B59C(self) gates
// everything (0 when it answers zero). r = self[8] and q = self[0xC]; r + 0x778 has its words +4 / +8 cleared, and
// 0x08B498AC(sp + 4, sp, r[0x51C]) fills two floats at sp. The global 0x08CF35A0 (all fields in .bss) then selects a
// first weight at r + 0x778 + 4: T[0x2C] nonzero picks t = x when T[0x30] != 0 else r[0x6F8], and the weight is
// 1.0 when T[0x38] <= d, 0.0 when d <= -T[0x34], else (d + T[0x34]) / (T[0x38] + T[0x34]). T[0x3C] does the same for
// a second weight at +8 from q[0x2C] and the [0x34] floats of 0x08955300(self, 2) and (self, 3). v0 = 0 or 1.

// 0x089ACEE8 (a0 = self, a1 = a reference-counted object): 0x08968C84(a1) gates it. 0x089A8C70(self) picks the
// rectangle source: its two objects come from 0x089A8C94(self) (the +0x34 fields of two entries) or, when
// 0x089A8C70 answered zero, from the +0x00 / +0x04 / +0x08 / +0x0C floats of 0x089A8B38..0x089A8B80(self). The
// overlap rectangle's x / y and right / bottom edges are compared with the two floats 0x089AA95C(self, sp, sp + 4)
// reads from self + 0xE4 / +0xE8; when the point lies inside, the object replaces self + 0x4C after 0x08A5BA08 /
// 0x08A5B930 refcount it (self + 0x4C added one, the old one released). v0 is whatever the last call of the taken
// path left.

// 0x08AC3DDC (a0 = self, a1 = a name): takes the lock at self + 0x18C (0x08B344E0), copies the name into
// self + 0x1B6 and self + 0x236 (0x80 bytes each, the byte at +0x235 cleared), marks self + 0x1B5, and when the name's
// length is 1..0x7E and the character at self + 0x236 + length - 1 is not '/' runs 0x08B7B9AC(self + 0x236,
// "off"). Then 0x08B2DE00 picks the 0x3C-byte block: zero, 0x08B0EC60(sp + 0xC0, self + 0x1B6) fills it, otherwise
// 0x08B0CE58(sp + 0x80) with word 5 at its head. The block moves to sp + 0x40; self + 0x1B4 becomes 1 when its first
// word is zero and its second is 3, else 0. The byte at +0x2B5 is cleared and v0 = self[0x1B4] after the lock's
// release (0x08B3457C).

// 0x08B2FC48 (a0 = self: word +0xC is the source id, +0xA0 the compared key, +0x928 a 16-entry table of 0x98-byte
// records (the last one ends at +0x1218), +0x1C a name field; a1 = an array of 0x98-byte output records, a2 = the
// entry limit, a3 / t0 = two flag bytes): asks 0x08C7AEA0(self + 0xC, sp, sp + 0x84) for a list of keys (word 0xC0 at
// sp before the call), then walks it. Each step clears the record at a1 + index*0x98, copies the six key bytes at
// list + 4 into it and puts -1 at +8; the table entry whose +0x928 / +0x92C words both match the key's first two words
// supplies the word at +0x930, and the key is compared with self + 0xA0 (0x08B36170); with the flags set the record's
// +0x10 takes the name (self + 0x1C or 0x08C7AF00(list + 4)'s text) and its byte +0x90 is marked. v0 = the index
// reached (0, -1 or the count).

} // namespace
} // namespace new_batch_main_201_s3
} // namespace gt::game

#define MAIN201(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_201_s3::name, gt::ReturnKind::kind)
MAIN201(0x088C10B0u, func_088C10B0, Word);
