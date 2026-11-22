// Main-session batch 558: 15 functions of 376-388 bytes, written by hand from `tools.disasm` as structured C (if/while,
// named typed locals) and started from the batch-22 drafts, re-read instruction by instruction against the asm (the drafts
// had the argument lists and the delay-slot values wrong in places). Not verified yet (draft): no case compared them.
// Delay slots are read as "before the branch / call". The callee-saved registers the original keeps values in are set
// where the asm sets them (a callee may read them) and put back at the end; `v0` ends as the asm leaves it on every exit.
// A call leaves v0, v1 and a1 as the callee did (a recompiled callee may read the caller-saved ones).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_558 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;
using u16 = std::uint16_t;
using s16 = std::int16_t;
using u8 = std::uint8_t;
using s8 = std::int8_t;

// A guest call; afterwards v0/v1 and a1 hold the callee's, as after the original's `jal`.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.gpr[5] = result.a1;
    return result.v0;
}
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
         std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.gpr[5] = result.a1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}
// A call whose answer is a float in f0.
float call_float(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.gpr[5] = result.a1;
    ctx.fpr[0] = result.f0;
    return result.f0;
}

s8 signed_byte_at(Runtime &rt, u32 address) { return static_cast<s8>(rt.memory().load8(address)); }
s16 signed_half_at(Runtime &rt, u32 address) { return static_cast<s16>(rt.memory().load16(address)); }
u16 half_at(Runtime &rt, u32 address) { return static_cast<u16>(rt.memory().load16(address)); }
u8 byte_at(Runtime &rt, u32 address) { return rt.memory().load8(address); }
void put_byte(Runtime &rt, u32 address, u8 value) { rt.memory().store8(address, value); }

// Allegrex `trunc.w.s`: toward zero; NaN and out of range give 0x7FFFFFFF.
s32 trunc_w_s(float value) {
    if (!(value >= -2147483648.0f && value < 2147483648.0f)) return 0x7FFFFFFF;
    return static_cast<s32>(value);
}

// The value a `lui` puts in a register for the pair that resolves to `address` (the asm holds it across calls).
constexpr u32 lui_of(u32 address) { return (address + 0x8000u) & 0xFFFF0000u; }

// s0-s7 and fp are callee-saved: the body sets them where the original does (a callee may read them) and the caller's
// values come back at the end.
class SavedRegisters {
public:
    explicit SavedRegisters(AllegrexContext &ctx) : ctx_(ctx), fp_(ctx.gpr[30]) {
        for (unsigned i = 0u; i < 8u; ++i) saved_[i] = ctx.gpr[16u + i];
    }
    ~SavedRegisters() {
        for (unsigned i = 0u; i < 8u; ++i) ctx_.gpr[16u + i] = saved_[i];
        ctx_.gpr[30] = fp_;
    }
    SavedRegisters(const SavedRegisters &) = delete;
    SavedRegisters &operator=(const SavedRegisters &) = delete;

private:
    AllegrexContext &ctx_;
    u32 fp_;
    u32 saved_[8];
};

// 0x088619A8 (a0 = this, a1 = a name kept aside, a2 = a name, a3 = an argument, t0 = a pointer that is optional): the
// objects at this's word + 0x3F88 and + 0x3F90 are looked up (0x08894098, 0x08893C40), a state at sp is opened
// (0x088D441C) and given t0 when it is set (0x088D44BC); 0x08B0979C() and 0x08B0980C(object) answer a manager whose
// 0x08B08A0C(manager, 0) count (stored at sp + 0x7C when positive) and byte (0x08B08A58, stored at sp + 0x80) are
// recorded, 0x088618E8(this's word, 0) runs and 0x088D4824(word + 0x5AC + 4, a1) when a1 is set; 0x088DFA68(word + 0x5AC, sp,
// 1) opens a session that, when non-null, marks this's byte +0x5A9 and sets the object at word +0x5B8's +0x30 (this), +0x2C,
// +0x24, +0x20 and +0x28 (0x08860B3C, 0x0885F550, 0x08861FD0, 0x08860C2C) before 0x0885E7DC(this) runs. The state is
// closed with 0x088D435C(sp) and v0 = the session.

// 0x08869514 (a0 = this): the state at this + 0x90 is reset (0x0890B56C, 0x0890B3D8) and, when 0x08869E84(this + 0x1B0,
// 0) answers non-zero, 0x08869EC0(this + 0x1B0) and 0x08869ECC(this + 0x1B0, 0) answer a count that 0x0890B3E0 takes with 1.0
// and that lands in the state's word +0x30; a non-zero count also reaches 0x0890B00C(count, state + 0x20, state + 8, count,
// state + 0xFC != 0). Then 0x08869ECC(this + 0x1B0, 0) answers what a 0x30-byte record at sp holds (this + 0x1A0, state's
// words +0x20, +8, +0x10, +0x18, +0x28, that answer, 0, 0, state + 0xE0, a zero byte, 0) that 0x089098B8 takes; the object at
// this + 0x1C0 gets its virtuals +0x30(&record) and +0x14(), and 0x08B344E0(this) / 0x08B3457C(this) bracket them, with a
// final +0x30(object, 0).

// 0x08AE6268 (a0 = this, a1 = an argument): the node at this + 0x18 (when its word +8 is negative) walks its chain through
// word +4: for each node, this + 0x10's float +0xFC scaled by 0x08CB6130 is truncated and taken off the node's word +0x4C,
// the node's bytes +0x84..+0x89 take the state's bytes +0xE4..+0xE7 split into their high and low nibbles, 0x08D40974 is
// set to 1 while the node's word +0x28 (this, node, argument) runs, then 0x08AE8658(node's halfword +0x1A)'s bit 6 sets
// this's word +0xC bit 6, and when the node's signed byte +0x55 is set with bit 1 clear 0x08AE34A8(node) runs. v0 = that
// byte / that call's answer, or 0 on the entry whose byte +8 is clear.

// 0x08C4B5C8 (a0 = this, a1 = a 3-float vector, a2 = a 3x3 matrix): the matrix times the vector, row after row
// (`v0 * m[0] + v1 * m[1] + v2 * m[2]`, the first product added to zero), stored into this. The original has two copies
// because this may be the matrix itself: it reads every element first. v0/v1/a0 are the first/second/third result's words
// when this is the matrix (the original loads them back from the stack), untouched otherwise.
void func_08C4B5C8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 vector = ctx.gpr[5];
    const u32 matrix = ctx.gpr[6];
    GuestFrame frame(ctx, 0x30u);
    float elements[9];
    for (unsigned index = 0u; index < 9u; ++index) elements[index] = float_at(rt, matrix + index * 4u);
    const float x = float_at(rt, vector);
    const float y = float_at(rt, vector + 4u);
    const float z = float_at(rt, vector + 8u);
    float result[3];
    for (unsigned row = 0u; row < 3u; ++row) {
        result[row] = psp_mul(x, elements[row * 3u]) + 0.0f;
        result[row] = result[row] + psp_mul(y, elements[row * 3u + 1u]);
        result[row] = result[row] + psp_mul(z, elements[row * 3u + 2u]);
    }
    put_float(rt, self, result[0]);
    put_float(rt, self + 4u, result[1]);
    put_float(rt, self + 8u, result[2]);
    if (self == matrix) {
        ctx.gpr[2] = std::bit_cast<u32>(result[0]);
        ctx.gpr[3] = std::bit_cast<u32>(result[2]);
        ctx.gpr[4] = std::bit_cast<u32>(result[1]);
    }
}

// 0x0890FC28 (a0 = a destination kept in s2, a1 = an object, a2 unused, a3 = a source object, f12 = a scale): the source's
// virtual +0xC(source, 0, 0) answers a node that, when its +8 virtual answers a positive count, is replaced by the answer
// of its +0xC virtual; 0x0890FAD0(a0, a1, node, scale) runs, then the node's +0x60 virtual decides 0x08AB8774(a1, 2 or 0);
// the node's +0x74 virtual answers another node whose +0x18 virtual (2.0 and 10.0) or, failing, whose +0x1C (1.5 and 10.0)
// or +0x20 (1.5 and 10.0 when set, 1.0 and 30.0 when clear) settle the two scales; 0x08AB8970(a1, a0's signed byte +0x28,
// the first scale) runs and 0x08AB8768(a1, the second scale) finishes (a tail call).

// 0x089B8F38 (a0 = this, a1 = a list node, a2 = a holder): 0x08A5BA28(node, node, holder) runs and the node's word +0x48,
// when set, goes through 0x089B8BAC(node + 0x48, node); this's word +4 gets its virtual +0x18C(node, holder) while
// 0x08B344EC(0x08CF4C2C) holds a lock, the node is spliced between holder's neighbours (word +0x50 and +0x54: the two ends
// are rewired, this's words +0xC and +0x10 take the node when they are missing, and the node's +0x50/+0x54 take the
// holder's, which are cleared) with 0x089BA6CC(node, this) and 0x089BA6CC(holder, 0) on either side;
// 0x08B34584(0x08CF4C2C) releases the lock, 0x08A7DE18(this's word +4, 0x08A7BCC0(holder)) registers, 0x08A5B970(holder)
// and 0x08A7BDB0(node) run, a local description (0x08B85EB8(&local, 0x08A7BDB0(node), &marker)) is handed to
// word(node's word + 0x108), the local's block is released and this's word +4 gets virtual +0x188(node).

// 0x08B8D5D8 (a0 = first, a1 = last, a2 = a needle, a3 = the needle's end, t0 = a predicate(position, needle)): the first
// position in [first, last) where the needle matches under the predicate (it returns non-zero on a match). A one-character
// needle is a plain scan; a longer one first scans for the first character, tests that hit a second time, then walks the
// remaining needle characters from the position after it, restarting from there when one fails. v0 = the position found,
// or last. (It dereferences no argument, but no synthetic input can bound a1 - a0 either, so its long-needle scan may hang.)

// The body of 0x08ABF0D0 / 0x08ABF410 (a0 = this): the vtable word 0x08CD6390 is stored, 0x08ABF6C0(this + 0x144) and
// 0x08B28DC4(this + 0x11C) run, and the 16 records ending at this + 0x110 (each 0x10 bytes down: a cleared word at +0x110,
// a counted array of 0x20-byte elements at +0x114, a block at +0x118) are released: for a set +0x118 word, the array's
// elements are destroyed from the last one down (its first virtual), the block at the last destroyed element - 4 is freed
// (0x08B61FC0), as is the +0x118 block, and +0x114 / +0x118 are cleared. The vtable word 0x08CD63D8 is stored last;
// v0 = that word, v1 = this.
void destroy_entry_array(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x40u);
    put(rt, self, 0x08CD6390u);
    call(rt, ctx, 0x08ABF6C0u, {self + 0x144u});
    call(rt, ctx, 0x08B28DC4u, {self + 0x11Cu});
    u32 flags = self + 0x118u;     // s4, s6 and fp
    u32 elements = self + 0x114u;  // s5, s7 and s2
    u32 cleared = self + 0x110u;   // s3
    for (u32 remaining = 16u; remaining != 0u; --remaining) {
        ctx.gpr[18] = elements;
        ctx.gpr[19] = cleared;
        ctx.gpr[20] = flags;
        ctx.gpr[21] = elements;
        ctx.gpr[22] = flags;
        ctx.gpr[23] = elements;
        ctx.gpr[30] = flags;
        const u32 flag = word(rt, flags);
        put(rt, cleared, 0u);  // the asm stores it in the branch's delay slot, so on both paths
        if (flag != 0u) {
            const u32 list = word(rt, elements);
            if (list != 0u) {
                const u32 end = list + (word(rt, list - 4u) << 5);
                u32 last = end;          // s0
                u32 next = end - 0x20u;  // s1
                if (list != end) {
                    for (;;) {
                        last = next;
                        const u32 vtable = word(rt, next);
                        call_indirect(rt, ctx, word(rt, vtable), {next});
                        next -= 0x20u;
                        if (word(rt, elements) == last) break;
                    }
                }
                call(rt, ctx, 0x08B61FC0u, {last - 4u});
                const u32 block = word(rt, flags);
                if (block != 0u) call(rt, ctx, 0x08B61FC0u, {block});
                put(rt, elements, 0u);
                put(rt, flags, 0u);
            }
        }
        flags -= 0x10u;
        elements -= 0x10u;
        cleared -= 0x10u;
    }
    put(rt, self, 0x08CD63D8u);
    ctx.gpr[2] = 0x08CD63D8u;
    ctx.gpr[3] = self;
}
// 0x08ABF410: the same body, then 0x08B64654(this) frees the object itself (a tail call).
void func_08ABF410(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    destroy_entry_array(rt, ctx);
    ctx.gpr[2] = 0x08CD63D8u;
    tail_call(ctx, 0x08B64654u, {self});
}

// 0x08A9C1C0 (a0 = a destination object, a1 = a source object, a2 and a3 = pointers to two objects, t0, t1 and t2 =
// three arguments): 0x08A76AA0(a0) runs first; with the object at (a2's object) + 0x30 holding a non-empty list (+0x1C to
// +0x20, 4-byte entries), the object at a3 is checked (0x08A7BDBC) and, when that answers 0, gets
// 0x08A7BE18(object, a1 + 0x34); 0x08A90BF4(object at a2, object at a3) runs, 0x08A62AB8(&local) answers a block that
// 0x08A64008(&record, block, a2, t0, t1, t2) takes, the destination is assigned the record (0x08A5BAD8) and both the record
// and the local are released. v0 = the destination.
void func_08A9C1C0(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = ctx.gpr[4];
    const u32 second = ctx.gpr[5];
    const u32 third = ctx.gpr[6];
    const u32 fourth = ctx.gpr[7];
    const u32 fifth = ctx.gpr[8];
    const u32 sixth = ctx.gpr[9];
    const u32 seventh = ctx.gpr[10];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x40u);
    ctx.gpr[19] = destination;  // s3
    ctx.gpr[20] = second;       // s4
    ctx.gpr[17] = third;        // s1
    ctx.gpr[18] = fourth;       // s2
    ctx.gpr[21] = fifth;        // s5
    ctx.gpr[22] = sixth;        // s6
    ctx.gpr[23] = seventh;      // s7
    call(rt, ctx, 0x08A76AA0u, {destination, second, third, fourth});
    if (word(rt, third) == 0u) {
        ctx.gpr[2] = destination;
        return;
    }
    const u32 holder = word(rt, word(rt, third) + 0x30u);  // s0
    ctx.gpr[16] = holder;
    if (holder == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB2580u});
    if (((word(rt, holder + 0x20u) - word(rt, holder + 0x1Cu)) >> 2) == 0u) {
        ctx.gpr[2] = destination;
        return;
    }
    const u32 object = word(rt, fourth);
    ctx.gpr[16] = object;
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB2570u});
    if (call(rt, ctx, 0x08A7BDBCu, {object}) == 0u) {
        const u32 other = word(rt, fourth);
        ctx.gpr[16] = other;
        if (other == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB2570u});
        call(rt, ctx, 0x08A7BE18u, {other, word(rt, second + 0x34u)});
    }
    const u32 first_object = word(rt, third);
    ctx.gpr[16] = first_object;
    if (first_object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB2588u});
    call(rt, ctx, 0x08A90BF4u, {first_object, word(rt, fourth)});
    call(rt, ctx, 0x08A62AB8u, {frame.at(4u)});
    ctx.gpr[18] = frame.at(4u);  // s2 becomes the local
    const u32 block = word(rt, frame.at(4u));
    ctx.gpr[16] = block;
    if (block == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB2590u});
    call(rt, ctx, 0x08A64008u, {frame.at(0u), block, third, fifth, sixth, seventh});
    if (destination != frame.at(0u)) call(rt, ctx, 0x08A5BAD8u, {destination, word(rt, frame.at(0u))});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(4u)});
    ctx.gpr[2] = destination;
}

// 0x08B0BB3C (a0 = this, a1 = passed on, a2 = an object): when this's byte +8 is set, 0x08B0C9AC(object, a1, &header,
// this + 0x10) with the header {1, this + 0xC, this + 0x10} runs, else 0x08B0C99C(object, a1, 0, 0); a non-zero word +4 of
// the object ends it with 0. Two 16-byte reads (0x08B0C650) then check the size and the byte-swapped word 0x33627067;
// failing, 0x08B0C778(object) runs and the answer is 0. Otherwise 0x08B2B4D8(0x10, the byte-swapped size word) answers a
// record that takes the first read's 4 words and the second read's 4 words (its word +0x1C is the size word), and
// 0x08B0C650(object, &record + 0x20, size - 0x20) reads the payload before 0x08B0B1F8(record, record) runs; this's word +4
// becomes the record, this's word 0 is cleared and the answer is 1.

// 0x08B4665C (a0 = this, a1 = a packet with a header and a payload at this + 0x8D, a2 = a flag kept as a byte):
// 0x08B3FA98(&state, packet) runs, then 0x08C7AE30(packet's first word, &this + 0x8D, &length, 0, 1, 0x2400) with the
// length 0x2400: the end answers 0x80410709 (as do a negative answer and a set flag) and nothing else. 0x08B3F7CC(&state,
// packet + 0x1A) runs; a clear this's word +4 answers 0; when the packet's word +0x34 is set the buffer's tail is moved
// into place (0x08B79BAC), cleared (0x08B79A88) and added to the length. Then for every entry of the buffer (its first
// unsigned halfword plus 0x1C, masked to 16 bits) 0x08B79A88 fills the packet's word +0x40 and this's virtual +0xB0(this,
// &state, entry, size) runs; an entry longer than what is left stops it: a set word +0x34 answers itself, else
// 0x08B79A88(packet + 0x40, entry, left) fills the packet's word +0x34 with what is left.

// 0x08C58700 (a0 = this): 0x08B5C450(&state, this + word(this's first word - 0xC) + 0x6C) and 0x08B64C80(&state) answer a
// table (0x08B5D34C(&state) runs between them) whose word +0x18 holds character classes; the reader at
// this + word(-0xC) + 0x78 gives a character (its byte at its word +8 while below its word +0xC, else its virtual +0x24).
// A 0xFFFFFFFF marks the end: this's +0x14 word gets bit 1 through 0x08C54CFC and the answer is this; otherwise the
// character's class byte (signed) with bit 3 clear answers this too, and while it is set the reader's position advances and
// the next character is taken the same way until a 0xFFFFFFFF or a class without bit 3.

// 0x088ACBA0 (a0 = this, a1 = an argument of 0x08B4AD90, a2 = a vector, a3 = a vector + 8): 0x08B4AD90(&a, a2,
// a3 + this's word +0x3D0 * 0x28 + 0x284) and 0x08B4AC30(&a, &a, this + 8) run, then 0x08B4AC0C(&b, &b, &a) and
// 0x08B4AD90(&c, a1, this + this's word +0x3CC * 0x28 + 0x294) with 0x08B4ABCC(&c, &b) answering a float that takes this's
// word +0x3CC element's +0x29C added; a value not above zero ends it, else 0x08B4A560(&d, (0.5 * -value)) runs with
// 0x08B4AC0C(a3 + 8, a3 + 8, &d) and 0x08B4AC30(this + 8, this + 8, &d).

// 0x088E5E60 (a0 = this, a1 and a2 = two words, a3 = a pointer to five words that may be null): nothing when this's first
// word's +0x534 word is 1 (v0 = 0); 0x08B344E0(word + 0xEC) locks, the object's virtual +0x50(word + 0x548) and
// +0x50(-1) answer two records that must agree on their words +0x28 and +0x2C (else the second is dropped), the lock is
// released, and a zero record answers 0. Otherwise the +0xC4 locks (this's word 0's and, when set, its word +4's) are taken,
// 0x088ED374(this's word, 1) answers a record {a1, a2, byte +8 = 1, byte +9 = 0} that also takes a3's five words with its
// byte +9 set to 1, the locks are released and v0 = 1 (or 0 when the record is missing).
} // namespace
} // namespace new_batch_main_558
} // namespace gt::game

#define NEWMAIN558(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_558::name, gt::ReturnKind::kind)
NEWMAIN558(0x08C4B5C8u, func_08C4B5C8, Word);
NEWMAIN558(0x08A9C1C0u, func_08A9C1C0, Word);
NEWMAIN558(0x08ABF410u, func_08ABF410, Word);
