
// ===== merged from draft batch 209 (mergedrafts.sh) =====
// New batch, main session 209: functions the recompiler emitted that no file had decompiled yet, written by hand as
// structured C from `tools.disasm`. Draft only: the differential gate (fast, sabotage, synthetic) is run by the
// verifier, not here.
//
// Conventions, as in new_batch_3: a `jal` passes the argument registers the original sets before it (the rest keep the
// caller's value); the delay slot of a `jal` runs BEFORE the call; a `bnel` / `beql` / `bc1fl` delay slot only runs
// when the branch is taken; a plain branch's delay slot runs on both paths. `v0` is set as the original leaves it on
// every exit path. The frames callees read or write are `GuestFrame`s, size = the original's `addiu sp, sp, -N`.
// Callee-saved registers the body uses are saved and restored, because the harness compares them.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_209 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
u32 half_u(Runtime &rt, u32 address) { return rt.memory().load16(address); }
void put16(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }

// `lw v1, off(v0); jalr v1` after `lw v0, 0(object)`: the callee starts with v0 = the vtable and v1 = its own address.
u32 call_slot(Runtime &rt, AllegrexContext &ctx, u32 object, u32 offset, std::initializer_list<u32> arguments) {
    const u32 table = word(rt, object);
    const u32 target = word(rt, table + offset);
    ctx.gpr[2] = table;
    ctx.gpr[3] = target;
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

// The callee-saved registers the batch's bodies use (s0-s7 and fp).
struct SavedRegisters {
    AllegrexContext &ctx;
    u32 saved[9];
    explicit SavedRegisters(AllegrexContext &c) : ctx(c) {
        for (unsigned i = 0u; i < 8u; ++i) saved[i] = c.gpr[16u + i];
        saved[8] = c.gpr[30];
    }
    ~SavedRegisters() {
        for (unsigned i = 0u; i < 8u; ++i) ctx.gpr[16u + i] = saved[i];
        ctx.gpr[30] = saved[8];
    }
};

// 0x08B3F4D0 (a0 = a four-slot map, a1 = the key): the map is {slot values at +0..+0xF, keys at +0x10..+0x1F, active
// flags (bytes) at +0x20..+0x23, word count at +0x24, word used at +0x28, an owner pointer at +0x2C}. Nothing happens
// with a zero count. Otherwise the first active slot whose key is a1 is looked up twice (the asm repeats the same
// search). A null slot value answers the slot's address. Otherwise the slot is cleared (value 0, flag 0), the used word
// drops by one, and the removed node's links are repaired: the nearest active slot before the removed one (or, when
// there is none, the first active slot after it, whose +4 becomes 0) is linked to the first active slot after it
// (before->+8 = after and after->+4 = before; before->+8 = 0 when there is no after), then 0x08B2CE7C(owner, node[0])
// runs and the node itself goes to 0x08B2CE7C as a tail call.

// 0x08A9A704 (a0 = the output object, a1 = a container: word +0x14 = begin and word +0x18 = end of an array of object
// pointers): builds the text of the container in a frame builder (sp + 8: 0x08AAB5DC constructs it, 0x08AABA8C appends
// a literal / an object and 0x08AAB8F0 an integer) — a first literal (0x08CB23D4), the answer of the container's
// virtual at +0x24 through 0x08A7BDB0, the literal again, the element count, 0x08CB23D8 and 0x08CB23DC — then each
// element (separated by 0x08CB23E0; a null element appends 0x08CB23E4, otherwise the element's virtual at +0xC fills
// the frame handle at sp + 4 and it is appended and released) until the text reaches 0x81 bytes (which appends
// 0x08CB23E8 and stops). It closes with 0x08CB23F0 and 0x08CB23F4, hands the text to 0x08B88F44(a0, text) and
// releases the builder. v0 = a0.

// A reference-counted record release, as 0x08BA42D0's tail has it three times: the count at +4 drops by one and, when
// it reached zero, the virtual at +8 runs (a0 = the record), then the count at +8 drops and the virtual at +0xC runs
// when that reached zero too. v0 ends as the original leaves it: 1 when no virtual ran, else the last one's result.
void release_record(Runtime &rt, AllegrexContext &ctx, u32 record) {
    if (record == 0u) return;
    const u32 first = word(rt, record + 4u);
    put(rt, record + 4u, first - 1u);
    ctx.gpr[2] = 1u;
    if (first != 1u) return;
    call_indirect(rt, ctx, word(rt, word(rt, record) + 8u), {record});
    const u32 second = word(rt, record + 8u);
    put(rt, record + 8u, second - 1u);
    ctx.gpr[2] = 1u;
    if (second != 1u) return;
    call_indirect(rt, ctx, word(rt, word(rt, record) + 0xCu), {record});
}

// 0x08BA42D0 (a0 = a pair {object word, control word}): builds the two reference-counted temporaries with the allocator
// 0x08B62344 (0x2C bytes through 0x088B1214, and 0x68 bytes through 0x088B0418 with the incremented pair at sp + 0x10
// and the 0x2C block at sp + 8), each with a 0x10-byte record {vtable, 1, 1, the block} handed to 0x08B8E380 /
// 0x08B97820, releases the 0x68 block through 0x088B0C18, then releases the three records from the frame. v0 as the
// last of those leaves it.

// 0x088CC988 (a0 = the scene/object, a1 = a mode (4 or not), a2 = a descriptor word, a3 = an instance index, t0 and t1
// = two words the function answers back in v0 / v1, t2 = an optional object, f12 and f13 = two floats): the state at
// +0x63C answers its virtual at +0x1C, and that answer's virtual at +8 receives the descriptor block the function
// builds in the frame at sp + 0x48 ({3, mode == 4 ? 2 : 0, mode, a2, f12, 0}). The block's floats at +0x28/+0x2C/+0x30
// and 0x089545BC's matrix at sp + 0x10 (with the byte at +0x2C set to 1 first, which the optional t2's virtual at
// +0x18 may clear) fill the instance at a0 + 40 * a3: the position at +0x38/+0x3C/+0x40, the vector at +0x44..+0x4C
// (normalised through 0x08B4A720 / 0x08B4A5E8 unless the byte was cleared), and the two words at +0x50/+0x54. The
// vector is scaled by 0.04 into the frame and added to itself with 0x08B4AA34. v0 / v1 = t0 / t1.

// 0x08C36114 (a0 = a heap array of 12-byte elements {word value at +0, string at +4, flag byte at +8}, a1 = the hole
// index, a2 = the element count, a3 = the value about to be pushed): the sift-down of a heap, children 2i+1 and 2i+2.
// Each level picks the right child unless its string's word at +0x14 is below the left one's; on equal lengths
// 0x08B35FD8(right value, left value) breaks the tie (a negative answer picks the left). The chosen element is copied
// into the hole (the value word, 0x08A5BAD8 for the string, the flag byte), and the hole moves down. A right child
// index equal to the count moves the last element (count - 1) into the hole once. The tail builds the value's copy in
// the frame (value word, 0x08AAE214 for the string, flag byte), hands it to 0x08C35F34(array, hole, a1, copy) and
// destroys the copy's string.

// 0x08B81630 (a0 = the allocator/owner, a1 and a2 = two bignums: word +0x10 = the number of 32-bit words, each holding
// two base-2^16 digits (low half first), the digits at +0x14): the larger of the two is kept as `big`, `total` is the sum
// of the word counts, and 0x08B82260(owner, word(big + 4) + (word(big + 8) < total)) gives the result block, whose
// +0x14 is zeroed for `total` words. Each word of `small` then folds its low and its high digit over `big` with the
// two 16-bit halves of the accumulate (the `mtlo`/`madd`/`mflo` pairs: LO = value + digit * half, mod 2^32, which is
// plain u32 arithmetic), carrying between digits, and each pass stores its final carry in the following word. The tail
// trims the trailing zero words into the size at +0x10 and answers the block.

// 0x08A155B8 (a0 = object, a1 = point, a2 = point, a3 = float out, t0 = float out): returns 0 when the point is behind
// the object's slope (0.5 * (+0x14 + +0x1C) against 0.5 * (a1.x + a1.z), read from +0x10 swapped). Otherwise it picks
// the smaller of |a2.x - low + 1| and |a2.z - low + 1| (high for the swapped layout), compares the pair along +0x18
// or +0x20, and either answers 1 with the larger non-negative component at a3, or asks 0x08B66FBC for the angle of the
// distance (f12) at that component (f13): a3 = the distance, t0 = the angle / pi * 180, and v0 = (that angle < +0xC).

// 0x08AFBFEC (a0 = a vertex array of 12-byte xyz triples, a1..t1 = five indices): builds the four edge vectors from the
// vertex at a1 (to the ones at a2, a3, t0 and t1) in the frame and folds them with 0x08AFBF8C three times (into the
// frame at sp, sp + 0xC and sp + 0x18, against sp + 0x24), which gives three values. The global block at 0x08D47308
// holds a cached tolerance, refreshed from the values' magnitude times -0.0001 through 0x08B6441C / 0x08B64494; the
// point is inside when each value lies between -tolerance and +tolerance. v0 = 1 or 0.

// 0x08A1CB1C (a0 = the object): 0x08ACB4F8(a0) first, then the word at +0x24 (a 0x8011xxxx kind) selects a small
// number through the binary decision tree the compiler built. Every leaf of the tree is an equality (the ranges the
// tree narrows are single values), so the whole tree is a switch; 0xD is its default, 0, 1 and 2 answer themselves.
// 0x307, 0x383, 0x385 and 0x3C7 are not immediates of the asm: they are the single values of the ranges the tree
// narrows around 0x306 / 0x308, 0x382 / 0x384, 0x384 / 0x386 and 0x3C6 / 0x3C8.
constexpr u32 kind_code(u32 low) { return 0x80110000u | low; }

// 0x08B114CC (a0 = the caller's object, a1 = the state object): 0x08B0DD88(a1) first; when it answers 0 nothing else
// runs. The word at +0x7C of the state object picks a virtual (0x4C / 0x50 / 0x64 / 0x54 / 0x58 / 0x5C / 0x60 / 0x70
// with (a0, a1), or 0x48 checked first for states 0 / 1), and everything but the 0 / 1 failure path also calls
// 0x08B114A4 and marks s3. A state 0xE or above stores 2 at +0xA8. Then the state object's own update sequence
// (0x08B0E31C, 0x08B34888 on +4, and one of 0x08B11434 / 0x08B10CC4 picked by the s4 flag when +0xE9 is zero and
// +0xA4 is not 3, a default 1 at +0xA8, 0x08B10A40 when s3 is clear, 0x08B34B24 on +4) and, with s3 set, a tail call
// of the virtual at +0x24 of the state object.

} // namespace
} // namespace new_batch_main_209
} // namespace gt::game

#define MAIN209(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_209::name, gt::ReturnKind::kind)

// ===== merged from draft batch 210 (mergedrafts.sh) =====
// New batch 210 (main session): emitted functions that no src/ file defines or registers, written by hand
// from `tools/disasm` as structured C. Draft batch: no gate was run on them here (a separate pass verifies),
// so no name has evidence and every function keeps func_XXXXXXXX. The synthetic-input shapes of the eight
// functions are in /tmp/claude-1000/shapes_main210.txt (one line per address).
//
// 0x08C65F04 is left out on purpose: it moves sp by a size computed from a variadic argument list
// (`addiu $sp, $sp, -0x150` twice, a float block built at sp and a printf-like call at 0x08C6F354), the
// shape that has to be read together with its caller.
// 0x08B649D4 is left out too: its recorded size (604 bytes in recomp/analysis/functions.tsv) ends at
// 0x08B64C30, but the tail blocks at 0x08B64C08-0x08B64C64 jump back into the middle of its byte-refill
// loop, so the code the function really runs reaches past the recorded boundary and which part the
// recompiled original covers is ambiguous.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_210 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call whose results stay in the registers like the original's: v0 / v1 / f0 of the callee are what
// the next instruction sees, and a callee that sets no v0 hands the previous one on to the code after it.
GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {},
                      std::initializer_list<float> float_arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, float_arguments);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// A virtual call: `lw v1, (object); lw v0, slot(v1); jalr v0` with a0 = object. v1 and v0 hold the vtable and
// the target as the callee starts, and its v0 / v1 / f0 stay afterwards.
u32 call_slot(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot) {
    const u32 vtable = word(rt, object);
    const u32 target = word(rt, vtable + slot);
    ctx.gpr[3] = vtable;
    ctx.gpr[2] = target;
    return call_keep(rt, ctx, target, {object}).v0;
}

// The callee-saved registers s0-s7 and fp as at entry (the original saves them in its frame and restores them
// before it returns or tail-calls).
class SavedRegs {
public:
    explicit SavedRegs(AllegrexContext &ctx) : ctx_(ctx) {
        for (unsigned i = 0; i < 8u; ++i) saved_[i] = ctx.gpr[16u + i];
        saved_fp_ = ctx.gpr[30];
    }
    ~SavedRegs() {
        for (unsigned i = 0; i < 8u; ++i) ctx_.gpr[16u + i] = saved_[i];
        ctx_.gpr[30] = saved_fp_;
    }
    SavedRegs(const SavedRegs &) = delete;
    SavedRegs &operator=(const SavedRegs &) = delete;

private:
    AllegrexContext &ctx_;
    u32 saved_[8];
    u32 saved_fp_;
};

// A callee-saved floating-point register as at entry ($f20-$f25 in these functions).
class SavedFloat {
public:
    SavedFloat(AllegrexContext &ctx, unsigned index) : ctx_(ctx), index_(index), saved_(ctx.fpr[index]) {}
    ~SavedFloat() { ctx_.fpr[index_] = saved_; }
    SavedFloat(const SavedFloat &) = delete;
    SavedFloat &operator=(const SavedFloat &) = delete;

private:
    AllegrexContext &ctx_;
    unsigned index_;
    float saved_;
};

u32 byte_u(Runtime &rt, u32 address) { return rt.memory().load8(address); }
void put_byte(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }

// The ll / sc decrement of a counter (one thread: a plain load and store). The old value is left in a0, v0 = 1
// (the sc's success flag, which the delay slot of its retry branch re-sets) and v1 the address.
u32 decrement_counter(Runtime &rt, AllegrexContext &ctx, u32 address) {
    const u32 old = word(rt, address);
    put(rt, address, old - 1u);
    ctx.gpr[3] = address;
    ctx.gpr[4] = old;
    ctx.gpr[2] = 1u;
    return old;
}

// The Allegrex `div` of a signed pair: a zero divisor leaves LO all ones for a non-negative dividend and 1
// for a negative one (the instruction raises no exception), where C++ division would trap.
s32 mips_div(s32 dividend, s32 divisor) {
    if (divisor == 0) return dividend < 0 ? 1 : -1;
    if (divisor == -1) return static_cast<s32>(0u - static_cast<u32>(dividend));
    return dividend / divisor;
}

// ---------------------------------------------------------------------------------------------------
// 0x08BB0608 (a0 = object): a destructor. It stores three vtables in turn (0x08CC2FC0 at +0, then
// 0x08CC2FE0 and finally 0x08CC3000) and lets the reference-counted members go: the list at +0x58 goes to
// 0x08B60804(list - 4, -1) and, when that answer is not positive, to 0x08B93554(list - 0xC, sp); the four
// objects at +0x54, +0x4C, +0x3C and +0x2C have a strong counter at +4 (slot 8 of the vtable) and a weak
// one at +8 (slot 0xC), and object +0x24 only the weak one at +8. A counter whose old value was 1 releases
// the object. v0 ends as 0x08CC3000.

// ---------------------------------------------------------------------------------------------------
// 0x0895C140 (a0 = self): q = self[0xC], r = self[8], P = q + 0x270 (per-side data: bytes at P + 0x14 + i,
// floats at P + 0x1C + 4 * i). When P[0] == 7, 0x08948324(self, 7) runs first. For the sides i = 0, 1
// (a = 2 * i, b = a ^ 1) whose byte P[0x14 + i] - 6 is 0 or 1 and while r[0x6C4] is not below 0x4031C71D:
// g = the float 0x0895B5B0(self, sp) wrote to sp when it answers non-zero, otherwise (while r[0x6C4] is not
// above 0x42480001) g = min(|r[0x520]| * 0x40747645, 1.0f); p = P[0x1C + 4 * i] * g (nothing when p is
// 0.0f); A = 0x08955300(self, a), B = 0x08955300(self, b), m = (A[0x34] + B[0x34]) * 0.5f raised by m / 8
// when r[0x520] > 0 and lowered by m / 8 when r[0x520] < 0; B[0x34] < m gives B[0x9C] += p * 0x3EE00000 and
// A[0x9C] -= p * 0x3F100000, m < B[0x34] gives B[0x9C] -= p * 0x3F100000 and A[0x9C] += p * 0x3EE00000.
// v0 ends as 2 (the loop test's `addiu v0, zero, 2`), the value the compared cases of batch 96 left.

// ---------------------------------------------------------------------------------------------------
// 0x089CF330 (a0 = self, a1 = key, a2 = value, a3 = holder): when 0x089CE09C(self, key) answers 0 nothing
// happens (v0 = 0). Otherwise 0x08B344E0 locks 0x08CF5134 and 0x089CE1F4(self, key)'s word at +0xC is
// compared with word(a3): equal unlocks and returns, and a zero word(a3) skips to the second half. With a
// non-zero word(a3) a temporary is built at sp + 4 from (a3) through 0x08969178 and a node is filled:
// 0x089BA6CC(node, self + 0xE8), 0x089687D8(node, 0x089CF134(self, key)), 0x08968850(node,
// 0x089CF084(self, key)), node[0x60] |= 8 and, when a2 is not 0, 0x089BAA60(node, a2); the temporary is
// destroyed. The second half builds another temporary at sp from 0x08CF6ED8 through 0x08969188, unlocks,
// copies the element 0x089CE1F4(self, key) + 0xC into it (over the slot when they differ) and, when key
// differs from self[0x198], sets self[0x1C0] = 1; then unlocks, and when the temporary's word is not 0
// (after the assertion 0x08CA6984) releases it with 0x089BA4D8(holder) and 0x089BA6CC(0) and destroys it.
// Every assertion is 0x08A5BB7C(0x08CA6984) followed by the same work with the value a null read gave.
// The seven `lw $s0, 4($sp)` / `lw $s0, 0($sp)` of `tools.sp_loads` are the temporary's word being re-read
// (word(rt, frame.at(4u)) / word(rt, frame.at(0u))) before each use, as the original does.
void func_089CF330(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4], key = ctx.gpr[5], value = ctx.gpr[6], holder = ctx.gpr[7];
    const u32 assertion = 0x08CA6984u, lock = 0x08CF5134u;
    {
        GuestFrame frame(ctx, 0x30u);
        SavedRegs saved(ctx);
        ctx.gpr[17] = self;
        ctx.gpr[19] = key;
        ctx.gpr[20] = value;
        ctx.gpr[18] = holder;
        if (call_keep(rt, ctx, 0x089CE09Cu, {self, key}).v0 == 0u) return;
        (void)call_keep(rt, ctx, 0x08B344E0u, {lock});
        const u32 found = call_keep(rt, ctx, 0x089CE1F4u, {self, key}).v0;
        if (word(rt, holder) == word(rt, found + 0xCu)) {
            (void)call_keep(rt, ctx, 0x08B3457Cu, {lock});
            return;
        }
        const u32 temporary = frame.at(4u);
        if (word(rt, holder) != 0u) {
            // Each use re-reads the temporary's word and, when it is 0, runs the assertion first.
            const auto checked = [&]() {
                const u32 node = word(rt, temporary);
                if (node == 0u) (void)call_keep(rt, ctx, 0x08A5BB7Cu, {assertion});
                return node;
            };
            (void)call_keep(rt, ctx, 0x08969178u, {temporary, holder});
            (void)call_keep(rt, ctx, 0x089BA6CCu, {checked(), self + 0xE8u});
            (void)call_keep(rt, ctx, 0x089687D8u, {checked(), call_keep(rt, ctx, 0x089CF134u, {self, key}).v0});
            (void)call_keep(rt, ctx, 0x08968850u, {checked(), call_keep(rt, ctx, 0x089CF084u, {self, key}).v0});
            const u32 node = checked();
            put(rt, node + 0x60u, word(rt, node + 0x60u) | 8u);  // the store is the delay slot of the value's test
            if (value != 0u) (void)call_keep(rt, ctx, 0x089BAA60u, {checked(), value});
            (void)call_keep(rt, ctx, 0x08A5B9ECu, {temporary});
        }
        (void)call_keep(rt, ctx, 0x08969188u, {frame.at(0u), 0x08CF6ED8u});
        (void)call_keep(rt, ctx, 0x08B344E0u, {lock});
        const u32 element = call_keep(rt, ctx, 0x089CE1F4u, {self, key}).v0 + 0xCu;
        if (frame.at(0u) != element) (void)call_keep(rt, ctx, 0x08A5BAD8u, {frame.at(0u), word(rt, element)});
        if (holder != element) (void)call_keep(rt, ctx, 0x08A5BAD8u, {element, word(rt, holder)});
        if (key != word(rt, self + 0x198u)) put(rt, self + 0x1C0u, 1u);
        (void)call_keep(rt, ctx, 0x08B3457Cu, {lock});
        u32 released = word(rt, frame.at(0u));
        if (released != 0u) {
            if (value != 0u) {
                (void)call_keep(rt, ctx, 0x089BA4D8u, {released, value});
                released = word(rt, frame.at(0u));
            }
            if (released == 0u) {
                (void)call_keep(rt, ctx, 0x08A5BB7Cu, {assertion});
                released = 0u;
            }
            (void)call_keep(rt, ctx, 0x089BA6CCu, {released, 0u});
        }
        (void)call_keep(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
    }
}

// ---------------------------------------------------------------------------------------------------
// 0x08C2E514 (a0 = first, a1 = middle, a2 = last, pointers to 4-byte reference-counted elements): the
// gcd-cycle rotate. first == middle returns with v0 untouched; last == middle returns v0 = last - first.
// Otherwise k = (middle - first) / 4 and l = (last - first) / 4 - k; k == l is swap_ranges(first, middle,
// middle) through 0x08C2E14C (which returns the moved-to end) and returns its v0. Else d = gcd(n, k)
// (0x08BF8BD4) and the classic cycle loop runs d times: a temporary built from *first by 0x08A76ABC, then,
// for k < l, l / d steps of `if (p > first + l) { *p = *(p - l); p -= l; } *p = *(p + k); p += k;` and
// otherwise k / d - 1 steps of `if (p < last - k) { *p = *(p + k); p += k; } *p = *(p - l); p -= l;`,
// ending with *p = temporary; first and first + l advance one element per cycle. Every element store is the
// 0x08A5BAD8(destination, *source) assignment and the temporary is destroyed by 0x08A5B9EC; v0 ends as the
// last 0x08A5B9EC answer.

// ---------------------------------------------------------------------------------------------------
// 0x08A01C8C (a0 = owner, a1 = a byte flag, a2 = a step, f12 / f13 = two floats): 0x08A01014(owner, sp,
// sp + 4) answers n; with the flag set s3 = step and s2 = (n - 1) / step, without it s2 = step and
// s3 = (n - 1) / step. sp + 8 = s3 * sp[0] + 2 * f12 + (s3 - 1) * f13 and sp + 0xC = 2 * f12 + s2 * sp[4] +
// (s2 - 1) * f13 go to 0x0896A9C4(owner, 0, 0, sp + 8, sp + 0xC). Then for each node of the list at
// owner[0xF4]: a node whose word +0xE0 does not have bit 0x1000 asks 0x0896A35C(node, 0, 0, sp + 8, sp + 0xC)
// and hands 0x0896A9C4(node, sp + 0x14, sp + 0x10, 0, 0) the two floats (f20 + *sp/2, f21 + *(sp+4)/2) of
// the values it read; with the flag set the walk counts along x (f21 advances by f13 + sp[0] each node,
// re-seeding f21 = f12 + sp[0] / 2 and advancing f20 by f13 + sp[4] every s3 nodes), without it along y (the
// same with f20 / sp[4] / f12 / f13 / s2 swapped). 0x08968A38(node) gives the next node. v0 ends as the
// last 0x08968A38 answer, or as s3 - 1 when the list is empty.

// ---------------------------------------------------------------------------------------------------
// 0x0896108C (a0 = holder, a1 = the 0x30-byte element to place): the holder's word +0 is the array of
// element pointers, +4 its capacity and +8 its count (also stored at +0xC). With count 0 the element is
// copied onto word(array) and both counts become 1. Otherwise the array is walked from the start for the
// first pointer whose float at +0xC is above the element's (elements stay sorted by that float):
//   - found with count < capacity: the array's [position, end) shifts up one slot (the word at end, the
//     free slot's pointer, is saved), position gets it and the element is copied onto it; both counts + 1;
//   - found with count >= capacity: [start, position - 4) shifts down one slot and position - 4 gets the
//     start's old pointer, onto which the element is copied; the counts stay;
//   - not found (position == end): with capacity left the element is copied onto word(end); otherwise
//     [start, end - 4) shifts down, end - 4 gets the start's old pointer and the element is copied onto it.
// v0 = 1 (empty), the new count (copied) or 0 (a full array, nothing copied).

// ---------------------------------------------------------------------------------------------------
// 0x08C51360 (a0 = owner, a1 = a flag, a2 = an optional record with its flag at +0x10 and its string at
// +0x14 / +0x18, a3 = a record with its flag at +0 and its string at +4 / +8): computes the "before" flag
// fp for the tree insert and builds a 0x20-byte node from a3: node[0x10] = the byte at a3 + 0,
// node[0x14] = 0x08B6461C(node[0x18]) with the bytes of a3's string copied into it, node[0x18] = a3[8] and
// node[0x1C] = a3[0xC]. Then 0x08B5F2B8(fp, node, a2, owner + 4) runs and owner[0x14] += 1; v0 = the node.
// fp = 1 when a1 is not 0, when a2 is owner + 4, when a2's flag is set and a3's is clear, when a3's string
// is shorter than a2's, or when a3's string compares below a2's at the first difference; fp = 0 otherwise.
// A second loop re-reads both strings from the start (the order the original's inlined compare leaves) and
// always answers 0; both strings are read byte by byte up to the length they share.

// ---------------------------------------------------------------------------------------------------
// 0x08C356C8 (a0 = vector, a1 = the position to insert at, a2 = the 0xC-byte element to insert): inserts
// the element into the vector of {word, managed pointer at +4, byte at +8} elements (0 + begin, +4 + end,
// +8 + capacity end).
//   - end != capacity end: when end is not 0 the last element (end - 0xC) is constructed at end through
//     0x08AAE214(end + 4, end - 8) and end advances by one; then the temporary element is built at sp + 4
//     from (a2) (its +0 word stored, 0x08AAE214(sp + 8, a2 + 4), its byte at sp + 0xC), the elements
//     [position, end - 0x18] move up one through 0x08A5BAD8 (the +0 word stored, the pointer assigned, the
//     byte stored), the temporary goes into position and 0x08A5B9EC(sp + 8) destroys it; v0 = its answer;
//   - end == capacity end: the length (end - begin) / 12 is checked against 0x15555555 (0x08B5ADDC of
//     0x08CB398C), the new capacity is twice the length (1 when empty, -4 on the overflow path) and the
//     buffer 0x08A5BC20(capacity * 12, 4) is filled: 0x08C3564C(begin, position, buffer, sp + 2) moves the
//     elements before position, the new element is constructed, 0x08C3564C(position, end, place + 0xC,
//     sp + 1) moves the rest, 0x08C35198(begin, end, sp) destroys the old range and 0x08A5BC54(begin,
//     ((capacity end - begin) >> 2) << 2, 4) frees the old buffer. The vector's three words become the
//     buffer, the new end and buffer + capacity * 12, which is also v0.

} // namespace
} // namespace new_batch_main_210
} // namespace gt::game

#define NEW210(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_210::name, gt::ReturnKind::kind)
NEW210(0x089CF330u, func_089CF330, Word);

// ===== merged from draft batch 211 (mergedrafts.sh) =====
// New batch main 211 (draft): hand-written from `tools/disasm` as structured C. Not verified by the
// differential gate yet; the four audits and the gate run after the draft. Delay slots are read as "before the
// branch / call", v0 ends as the asm leaves it on every exit, and callee-saved registers are set where the asm
// sets them (a callee may read them) and put back at the end. No names: none of these has evidence.
//
// Skipped from the batch list: 0x08B758A4 (a setjmp-shaped body: it stores a0-a3, ra and sp into a record),
// 0x088EC7D8 (a dynamic `subu sp` alloca whose size comes from a global, plus a 0x40-byte parameter block),
// 0x089AFA10 (a lock guard and an inlined std::vector insert/grow over a temporary container) and 0x08A473D0
// (a copy-on-write std::string rewrite with three temporaries and their release paths). Those need a pass of
// their own; the five here are the ones read line by line against the asm.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_211 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using u16 = std::uint16_t;
using s32 = std::int32_t;
using s16 = std::int16_t;

// A guest call whose result stays in v0/v1/f0 like the callee leaves them (the code after a `jal`/`jalr` sees them).
GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments = {},
                      std::initializer_list<float> floats = {}) {
    const GuestResult result = call_guest(rt, ctx, address, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
// A guest call with the argument registers set the way the original sets them before the `jal` (a0-a3, t0-t3 in
// order); v0 is its result.
u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments = {}) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, address, arguments).v0;
}
// `lw v1, 0(object); lw v0, slot(v1); jalr v0`: v0 holds the target at the call, so a virtual that never writes
// v0 answers its own address, and v1/f0 end as the callee left them.
GuestResult call_virtual(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot,
                         std::initializer_list<u32> arguments = {}, std::initializer_list<float> floats = {}) {
    const u32 table = word(rt, object);
    const u32 target = word(rt, table + slot);
    ctx.gpr[3] = table;
    ctx.gpr[2] = target;
    return call_keep(rt, ctx, target, arguments, floats);
}
u32 load_half(Runtime &rt, u32 address) { return rt.memory().load16(address); }
u32 load_byte(Runtime &rt, u32 address) { return rt.memory().load8(address); }
void put_half(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<u16>(value)); }
void put_byte(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
// `lh` / `lb`: the sign-extended value, as the register holds it.
u32 signed_half(Runtime &rt, u32 address) {
    return static_cast<u32>(static_cast<s32>(static_cast<s16>(rt.memory().load16(address))));
}
// `wsbh`: the low half of the result is the byte-swapped low half of the input (a `sh` stores only that).
u32 wsbh(u32 value) { return ((value & 0x00FF00FFu) << 8) | ((value >> 8) & 0x00FF00FFu); }
// Allegrex `trunc.w.s`: toward zero; NaN and out of range give 0x7FFFFFFF.
s32 trunc_w_s(float value) {
    if (!(value >= -2147483648.0f && value < 2147483648.0f)) return 0x7FFFFFFF;
    return static_cast<s32>(value);
}

// s0-s7 and $fp are callee-saved: the body sets them like the original and the caller's values come back.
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

// --- 0x088DC974: a selection sort of the object's entries ------------------------------------------------------
// The entry count is word(object + 0x59C) (0x088D9F80). The key of an entry starts at what 0x088DAA64 answers for it
// (the `s4 = v0` in the next call's delay slot holds that previous result), plus 1000 x the signed byte at
// word(object + 4) + entry + 0x58 (0x088D4D14) when that byte is positive, plus a category bias from 0x088DC90C
// (1,000,000 for 0, 2,000,000 for 3).
s32 entry_count(Runtime &rt, AllegrexContext &ctx, u32 object) {
    return static_cast<s32>(call_set(rt, ctx, 0x088D9F80u, {object}));
}
u32 entry_key(Runtime &rt, AllegrexContext &ctx, u32 object, u32 entry) {
    u32 key = call_set(rt, ctx, 0x088DAA64u, {object, entry});
    const u32 table = word(rt, object + 4u);
    const u32 value = static_cast<u32>(static_cast<s32>(static_cast<std::int8_t>(rt.memory().load8(table + entry + 0x58u))));
    if (static_cast<s32>(value) > 0) key += value * 1000u;
    const u32 category = call_set(rt, ctx, 0x088DC90Cu, {object, entry});
    if (category == 0u) key += 1000000u;
    else if (category == 3u) key += 2000000u;
    return key;
}

// (a0 = object, a1 = mode): mode 0 returns at once with v0 untouched. Otherwise the entries are ordered in an
// s16 array of indices at the frame's start and scattered into a second array at frame + 8 as byte-swapped
// halfwords, which 0x088D4D48(object + 4, it) receives. Mode 2 and 4 flip the comparison (the asm builds the
// flag as NOT(mode == 2 || mode == 4)); v0 is the last call's result.

// --- 0x08BB0860: the destructor of a class with five shared members --------------------------------------------
// An `ll`/`sc` decrement of a shared count (the runtime is single-threaded here): the old value comes back.
u32 decrement(Runtime &rt, u32 address) {
    const u32 old = word(rt, address);
    put(rt, address, old - 1u);
    return old;
}
// One member: the count at +4 goes down; when that was the last use the virtual at slot 8 runs, then the count
// at +8 goes down and slot 0xC runs when that was the last one (a0 = the member for both).
void release_member(Runtime &rt, AllegrexContext &ctx, u32 member) {
    if (member == 0u) return;
    if (decrement(rt, member + 4u) != 1u) return;
    call_virtual(rt, ctx, member, 8u, {member});
    if (decrement(rt, member + 8u) != 1u) return;
    call_virtual(rt, ctx, member, 0xCu, {member});
}

// (a0 = this): the vtable at +0 becomes 0x08CC2FC0 and the member at +0x58 goes through a guard call first
// (0x08B60804 on it - 4; when that answers <= 0, 0x08B93554 gets it - 0xC and the frame). Then the shared
// members at +0x54, +0x4C, +0x3C are released, the vtable becomes 0x08CC2FE0, +0x2C is released, the second
// count of +0x24 is released (only its slot 0xC), the vtable becomes 0x08CC3000 and 0x08B64654(this) runs:
// v0 is its result.
void func_08BB0860(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(ctx);
    const u32 self = ctx.gpr[4];
    ctx.gpr[17] = self;
    const u32 holder = word(rt, self + 0x58u);
    ctx.gpr[16] = holder - 0xCu;
    ctx.gpr[2] = 0x08CC2FC0u;
    put(rt, self, 0x08CC2FC0u);
    if (holder - 0xCu != 0x08D75298u) {
        if (static_cast<s32>(call_set(rt, ctx, 0x08B60804u, {holder - 4u, 0xFFFFFFFFu})) <= 0) {
            ctx.gpr[16] = holder - 0xCu;
            call_set(rt, ctx, 0x08B93554u, {holder - 0xCu, frame.at(0u)});
        }
    }
    release_member(rt, ctx, word(rt, self + 0x54u));
    release_member(rt, ctx, word(rt, self + 0x4Cu));
    release_member(rt, ctx, word(rt, self + 0x3Cu));
    ctx.gpr[2] = 0x08CC2FE0u;
    put(rt, self, 0x08CC2FE0u);
    release_member(rt, ctx, word(rt, self + 0x2Cu));
    const u32 last = word(rt, self + 0x24u);
    if (last != 0u && decrement(rt, last + 8u) == 1u) {
        const u32 table = word(rt, last);
        const u32 target = word(rt, table + 0xCu);
        ctx.gpr[3] = table;
        ctx.gpr[2] = target;
        call_keep(rt, ctx, target, {last});
    }
    put(rt, self, 0x08CC3000u);
    ctx.gpr[2] = call_set(rt, ctx, 0x08B64654u, {self});
}

// --- 0x08B6AB30: expf(x) (x in $f12, the result in $f0) -------------------------------------------------------
// Sony's libm: NaN/inf/range guards, range reduction by ln2 (a ±1 step for |x| <= 1.0397208, trunc(x/ln2 ± 0.5)
// above it), the odd polynomial P(x^2) and the `1 + 2x/(2-x-x^2P)` form, then the exponent rebuilt in the
// result's bits (+k as an exponent-field add, or (k+100) and a multiply by 2^-100 when k < -125). The constants
// are the .rodata floats the asm loads. Multiplies go through psp_mul (inf*0 is the PSP's NaN, not the host's).

// --- 0x08C4E448: which of the variant's types holds a non-zero payload, into a bool ---------------------------------
// (a0 = the variant, a1 = where the byte goes): word(a0) is compared with the type id each of the twelve
// 0x08B9.../0x08BC... leaves answers; the matching one reads the payload at word(a0 + 4) and stores a byte into
// a1. Returns 1 when a type matched, 0 otherwise (the last check alone returns 0 when its payload is missing).
enum class PayloadCheck { Byte, Half, Word, WordPair, FloatAgainstZero, CompareWords, RawByte };
struct TypeCheck {
    u32 type_function;
    PayloadCheck payload;
};
// The order is the asm's; the signed and unsigned byte/half loads all end in "the loaded value != 0" (the asm's
// `sltu v0, zero, v0`), so they share a row.
constexpr TypeCheck kTypeChecks[] = {
    {0x08B9DDB0u, PayloadCheck::FloatAgainstZero},
    {0x08C4D18Cu, PayloadCheck::CompareWords},
    {0x08BC473Cu, PayloadCheck::Byte},
    {0x08BC48B4u, PayloadCheck::Byte},
    {0x08BC45C4u, PayloadCheck::Half},
    {0x08BC444Cu, PayloadCheck::Half},
    {0x08BC42D4u, PayloadCheck::Word},
    {0x08B9E8D4u, PayloadCheck::Word},
    {0x08BC415Cu, PayloadCheck::WordPair},
    {0x08BC3FE4u, PayloadCheck::WordPair},
    {0x08B9CEBCu, PayloadCheck::RawByte},
};
constexpr u32 kLastTypeCheck = 0x08BC4A2Cu;


// --- 0x088C6EB4: a geometric helper over an interval provider ---------------------------------------------------
// a0 is not read. a1's virtual at slot 0x14 answers the interval's length (f0); a2 is the parameter block: word
// +0 flags, +8 and +0xC arguments, floats +0x10/+0x14 (the position), +0x28 an argument and +0x18..+0x24,
// +0x34..+0x3C results. The position is wrapped into [0, length), 0x088C50B8 builds a temporary at the frame's
// +0x14 from it, 0x088C6B34 (or 0x088C6CB8 with flag 0x40) picks an interval and writes two indices/objects to
// the frame (+0 and +4), 0x088C50C4 turns each into an object (s4, s1) and the rest interpolates between them.
// A mismatch of the pick (not 1, 2 or 3) with flags & 5 set ends the function with v0 = -1; otherwise v0 is the
// word the pick left at frame + 4.

} // namespace
} // namespace new_batch_main_211
} // namespace gt::game

#define NEW211(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_211::name, gt::ReturnKind::kind)
NEW211(0x08BB0860u, func_08BB0860, Word);

// ===== merged from draft batch 212 (mergedrafts.sh) =====
// New batch 212 (main session): three functions no src/ file defines, written by hand from `tools/disasm` as
// structured C. This is a draft batch: it has not been through the differential gate (it is verified afterwards).
//
//  0x08BD5600  the deleting destructor of an object with eight counted members
//  0x08B55BC0  the clip test of a box against the graphics library's current matrix (VFPU)
//  0x08B92F48  libstdc++'s __introsort_loop over 8-byte {float, s32} keys
//
// Not written from this list, and why:
//  0x089C8C70, 0x08B0B8CC  already written in src/game/unsorted/hot_batch_114.cpp (registered off, "compared 0").
//  0x08C64D48  allocates a variable-length frame (`subu $sp, $sp, $v0`) and builds a formatted string: the frame
//              size cannot be modelled and its callees are the stream formatting library.
//  0x08875F1C  a five-state hand-off over a double-buffered resource (`byte +0x25` picks the live view); the
//              interleaving of the state advance, the counted releases and the two tail paths is not clear enough
//              to write faithfully yet.
//  0x08B6E290  software (double + constant, compare against zero, then truncate / step one ulp) whose constant at
//              0x08CB68D8 and whose two-argument helpers are not identified; the branch structure reads as
//              floor/ceil but one path returns the value untouched, so a draft would be a guess.
//  0x089E778C  the Adhoc "icon box set item widget" (src/game/adhoc/ui_natives.cpp): a locked find-or-insert that
//              rebuilds its key, retries the lookup under the lock and owns four temporaries. Left for a careful
//              pass rather than a guess.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "gt/vfpu.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_212 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call; afterwards v0 holds its result (the batch files' convention).
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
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

// --- 0x08BD5600 -----------------------------------------------------------------------------------------------
// A counted member's release as this destructor inlines it (src/core/refcount.cpp has the shared version): the
// strong count at object + 4 falls; the last one calls the virtual at vtable + 8 (dispose of the contents), then
// the weak count at object + 8 falls and the last one calls the virtual at vtable + 0xC (delete). The ll/sc pairs
// are plain read-modify-writes with one core. v0 ends as the successful `sc` left it (1), a0 as the object.
void release_counted(Runtime &rt, AllegrexContext &ctx, u32 object) {
    if (object == 0u) return;
    const u32 strong = word(rt, object + 4u);
    put(rt, object + 4u, strong - 1u);
    ctx.gpr[2] = 1u;  // the sc's success flag, as the delay slot leaves it
    ctx.gpr[3] = object + 4u;
    ctx.gpr[4] = strong;
    if (strong != 1u) return;
    call_indirect(rt, ctx, word(rt, word(rt, object) + 8u), {object});
    const u32 weak = word(rt, object + 8u);
    put(rt, object + 8u, weak - 1u);
    ctx.gpr[2] = 1u;
    ctx.gpr[3] = object + 8u;
    ctx.gpr[4] = weak;
    if (weak != 1u) return;
    call_indirect(rt, ctx, word(rt, word(rt, object) + 0xCu), {object});
}

// 0x08BD5600 (a0 = this): the deleting destructor of an 0x148-byte object. The vtable 0x08CC5488 is stored first
// (in the first branch's delay slot), then the member at +0x13C is destroyed (0x08AF75A0) and the one at +0x144
// finished (0x08909D98); the counted member at +0x140 is released; the eight member vtables 0x08CC1730 go to
// +0x110, +0xE4, +0xC8, +0x9C, +0x80, +0x64, +0x48 and +0x1C, each followed by 0x08AF20E8 on it; the counted
// members at +0x18, +0x10 and +8 are released; the vtable becomes 0x08CD7118 and the object is deleted through
// 0x08B64654 as a tail call.

// --- 0x08B55BC0 -----------------------------------------------------------------------------------------------
// VFPU register fields, named as the disassembly names them: C<m><c>0 is m * 4 + c, E<m>00 is m * 4 + 0x20 (the
// transposed matrix, the first row of each column), S<m><c><r> is m * 4 + c + r * 0x20.
constexpr u32 kC000 = 0x00u;
constexpr u32 kC010 = 0x01u;
constexpr u32 kS000 = 0x00u;
constexpr u32 kS001 = 0x20u;
constexpr u32 kS010 = 0x01u;
constexpr u32 kS011 = 0x21u;
constexpr u32 kS012 = 0x41u;
constexpr u32 kC400 = 0x10u;
constexpr u32 kC410 = 0x11u;
constexpr u32 kS400 = 0x10u;
constexpr u32 kS401 = 0x30u;
constexpr u32 kS402 = 0x50u;
constexpr u32 kS410 = 0x11u;
constexpr u32 kS411 = 0x31u;
constexpr u32 kS412 = 0x51u;
constexpr u32 kE100 = 0x24u;
// vpfxs W, W, W, W: every lane of the source reads lane 3 (the homogeneous w).
constexpr u32 kReplicateW = 0xFFu;
// lui 0x80 / ori 0x8080: the sign bit of each of the four packed bytes.
constexpr u32 kSignBytes = 0x00808080u;
// The eight corners, as the three scalars each one is built from: the box's first corner is in C400 (S400..S402),
// the second in C410 (S410..S412) — the caller leaves them there (0x08B54474 loads them into C000 / C010 and this
// function moves those to matrix 4).
constexpr u32 kCorners[8][3] = {
    {kS400, kS401, kS402}, {kS410, kS411, kS412}, {kS400, kS401, kS412}, {kS410, kS411, kS402},
    {kS400, kS411, kS402}, {kS410, kS401, kS412}, {kS400, kS411, kS412}, {kS410, kS401, kS402},
};

// 0x08B55BC0 (a0 = the graphics library's command block 0x08D6D0E0, the box in the VFPU): the block's current
// matrix (0x08B56C34) goes to matrix 1, and each of the eight corners of the box is transformed through it
// (vhtfm4 C000, E100, C010) into clip coordinates; with the w lane spread over all four, vsub / vadd give
// (w - x, w - y, w - z, 0) and (w + x, w + y, w + z, 2w), whose sign bytes (vi2c, then 0x00808080) are ANDed over
// the eight corners. A plane that stays negative at every corner rejects the box: v0 = 0 when either mask survives,
// 1 as soon as both have gone to zero. The scratch matrix 4 columns the corners use are saved and put back.

// --- 0x08B92F48 -----------------------------------------------------------------------------------------------
// The order the sort keeps: the 8-byte key's float at +0 first (`c.lt.s`), then its signed word at +4 (`slt`).
bool key_less(Runtime &rt, u32 a, u32 b) {
    const float x = float_at(rt, a);
    const float y = float_at(rt, b);
    if (x < y) return true;
    if (y < x) return false;
    return static_cast<s32>(word(rt, a + 4u)) < static_cast<s32>(word(rt, b + 4u));
}

// 0x08B92F48 (a0 = first, a1 = last, a2 = depth limit): libstdc++'s __introsort_loop over those 8-byte keys. A
// range of 16 elements or fewer is left to the insertion sort that closes the caller's sort; with no depth left
// the range is heap-sorted (0x08B92E58(first, last, last), a tail call). Otherwise the median of the first, the
// middle and the last key is the pivot (by value: its two words go to the frame and 0x08B92AA4(first, last,
// &pivot) partitions around them), the right part recurses with one level less, and the loop goes on with the
// left part (last = cut). The original counts the loop's rounds and heap-sorts when they reach the starting depth
// limit — the same point at which the depth would run out. The `subu` at the head of an exit leaves v0 as the byte
// distance of the remaining range; the function itself returns nothing.
void func_08B92F48(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = ctx.gpr[4];
    u32 last = ctx.gpr[5];
    const s32 depth_limit = static_cast<s32>(ctx.gpr[6]);
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x30u);
    ctx.gpr[22] = first;                          // s6
    ctx.gpr[17] = first;                          // s1
    ctx.gpr[21] = static_cast<u32>(depth_limit);  // s5
    ctx.gpr[18] = last;                           // s2
    ctx.gpr[16] = last;                           // s0
    s32 rounds = 0;                               // s4
    s32 count = (static_cast<s32>(last - first)) >> 3;
    if (count < 0x11) {
        ctx.gpr[2] = last - first;
        return;
    }
    if (depth_limit == 0) {
        tail_call(ctx, 0x08B92E58u, {first, last, last});
        return;
    }
    s32 remaining = depth_limit;  // s3
    for (;;) {
        // The pivot: `first + count / 2` elements (the original rounds the signed half-sum, which is the same for
        // the positive counts this loop sees), then the median of first, middle and last - 1.
        const u32 mid = first + static_cast<u32>(count / 2) * 8u;
        const u32 final = last - 8u;
        remaining -= 1;
        u32 chosen = first;
        if (key_less(rt, first, mid)) {
            if (key_less(rt, mid, final)) chosen = mid;
            else if (key_less(rt, first, final)) chosen = final;
        } else if (key_less(rt, first, final)) {
            chosen = first;
        } else if (key_less(rt, mid, final)) {
            chosen = final;
        } else {
            chosen = mid;
        }
        put(rt, frame.at(4u), word(rt, chosen + 4u));
        put(rt, frame.at(0u), word(rt, chosen));
        const u32 cut = call(rt, ctx, 0x08B92AA4u, {first, last, frame.at(0u)});
        call(rt, ctx, 0x08B92F48u, {cut, last, static_cast<u32>(remaining)});
        last = cut;
        count = (static_cast<s32>(last - first)) >> 3;
        if (count < 0x11) {
            ctx.gpr[2] = last - first;
            return;
        }
        rounds += 1;
        if (rounds != depth_limit) continue;
        tail_call(ctx, 0x08B92E58u, {first, last, last});
        return;
    }
}

} // namespace
} // namespace new_batch_main_212
} // namespace gt::game

#define NEW212(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_212::name, gt::ReturnKind::kind)
NEW212(0x08B92F48u, func_08B92F48, Word);

// ===== merged from draft batch 213 (mergedrafts.sh) =====
// New batch main 213: functions the main session emitted that no src/ file defines or registers, written by hand
// from `tools/disasm` as structured C. Draft only: the differential gate has not verified these yet. The input
// shapes they need are in the batch's shapes file (shapes_main213.txt, lines ready for config/synth_shapes.txt).
// Delay slots are read as "before the branch or call"; every callee-saved register the body keeps a value in is
// set where the asm sets it (a callee may read it) and put back at the end; v0 (f0 for the float ones) ends as the
// asm leaves it.
//
// Audits before the first gate run (draft, nothing verified yet):
//   frame_audit 0 wrong, literal_check 0 missing.
//   arg_reads: one line, `func_08BD75B4`'s call of func_08B8E380 passes three arguments and the callee reads
//   a3/t0-t3 too — harmless: 0x08B8E380 is a varargs register sink (`sw a1..t3` into its own frame, `jr $ra`),
//   its decompiled body (src/game/unsorted/hot_batch_101.cpp) is empty, so those registers are never read.
//   sp_loads: six lines in `func_08A3C6B8` (0x08A3C708, 0x08A3C720, 0x08A3C744, 0x08A3C874, 0x08A3C888,
//   0x08A3C898), all `lw $s0, 0xC($sp)` — not a restored register but the holder word the body keeps at sp+0xC:
//   every one of them is the `word(rt, holder)` read (word(rt, frame.at(0xCu))), modelled in the body.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_213 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// v0 / v1 / f0 after a call are what the next instruction sees.
inline void take(AllegrexContext &ctx, const GuestResult &result) {
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}
inline GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments) {
    const GuestResult result = call_guest(rt, ctx, address, arguments, {});
    take(ctx, result);
    return result;
}
// The same for callees that take floats in $f12-$f19.
inline GuestResult call_keepf(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments,
                              std::initializer_list<float> float_arguments) {
    const GuestResult result = call_guest(rt, ctx, address, arguments, float_arguments);
    take(ctx, result);
    return result;
}
// `lw v1, 0(object); lw v0, slot(v1); jalr v0` (the callee starts with v0 = its own address).
inline GuestResult call_virtual(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot,
                                std::initializer_list<u32> arguments) {
    ctx.gpr[3] = word(rt, object);
    ctx.gpr[2] = word(rt, ctx.gpr[3] + slot);
    return call_keep(rt, ctx, ctx.gpr[2], arguments);
}
inline void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }

// s0-s7 and $fp are callee-saved: the body sets them like the original and the caller's values come back.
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

// The `ll/sc` reference-count loops (single-threaded here, so a plain read-modify-write): v1 = the address and
// v0 = 1 (the successful `sc`) afterwards, and the decrement leaves a0 = the count before it.
inline void count_up(Runtime &rt, AllegrexContext &ctx, u32 address) {
    put(rt, address, word(rt, address) + 1u);
    ctx.gpr[3] = address;
    ctx.gpr[2] = 1u;
}
inline bool count_down(Runtime &rt, AllegrexContext &ctx, u32 address) {
    const u32 old = word(rt, address);
    ctx.gpr[3] = address;
    ctx.gpr[4] = old;
    ctx.gpr[2] = 1u;
    put(rt, address, old - 1u);
    return old == 1u;
}
// One use of a shared object released: the use count (+4) goes down; on the last use the object disposes of its
// contents (vtable slot 2) and then drops its weak reference (+8), whose last release runs vtable slot 3
// (a0 = the object for both).
inline void release_shared(Runtime &rt, AllegrexContext &ctx, u32 object) {
    if (!count_down(rt, ctx, object + 4u)) return;
    call_virtual(rt, ctx, object, 8u, {object});
    if (count_down(rt, ctx, object + 8u)) call_virtual(rt, ctx, object, 0xCu, {object});
}

// The two wrap loops of the sequencer (`c.le.s` / `c.lt.s`, so a NaN comparison is false and stops them).
inline float wrap_into_range(float value, float step) {
    while (step <= value) value = value - step;
    while (value < 0.0f) value = value + step;
    return value;
}

// --- 0x088928F4: a tail thunk ------------------------------------------------------------------------------------
// a0 points at the word holding the real object; func_08892684 runs in the caller's frame with that word.

// --- 0x08BD75B4: build a counted wrapper for the source's object and store it into the destination ---------------
// a0 = destination (two words), a1 = source (word +0 = the object asked through func_089625E0, word +4 = a shared
// object), a2/a3 = extra arguments for func_089625E0. The shared object's use count is bumped four times while the
// new 0x18-byte wrapper (vtable 0x08CC2FA8, holding the created object, the source's word and the shared object) is
// built and stored, and released three times on the way out, so it ends one higher; a release that finds the last
// use runs the dispose / delete slots. A zero source word stores two zeros instead. v0 = the destination.

// --- 0x08A760B4: the replace paths of a 4-byte-element container --------------------------------------------------
// The empty and the one-element source share one body: a scratch object is built at sp, the destination's storage
// is resized against its own end, the scratch is released and one element goes to 0x08A6A23C.
void resize_and_assign(Runtime &rt, AllegrexContext &ctx, u32 destination, u32 scratch, u32 element) {
    call_keep(rt, ctx, 0x08A696E4u, {scratch});
    const u32 begin = word(rt, destination);           // a1
    const u32 end = word(rt, destination + 4u);        // a0 (and a2, from the branch's delay slot)
    const u32 elements = (end - begin) >> 2;
    if (elements < 2u) {                               // sltiu v1, v0, 2
        call_keep(rt, ctx, 0x08C254A8u, {destination, end, 1u - elements, scratch});
    } else {
        call_keep(rt, ctx, 0x08C24FDCu, {destination, begin + 4u, end});
    }
    call_keep(rt, ctx, 0x08A69D68u, {scratch});
    ctx.gpr[2] = call_keep(rt, ctx, 0x08A6A23Cu, {word(rt, destination), element}).v0;
}

// a0 = destination container, a1 = source container (both begin/end at +0/+4, 4-byte elements). The source's
// element count picks the path: 0 and 1 replace the destination's single element, >= 2 insert the source into the
// destination at the count's position; a negative count returns 1 untouched.

// --- 0x08A05214: combine two of the object's four-float vectors and hand the result to its interface ------------
// Modes 1 and 2 of the dispatch: the interface object's vtable slot 0xE fills a four-float block at sp+scratch,
// the block is added to (mode 1) or multiplied with (mode 2) the value built at sp+0x90 and stored at sp+result
// with a -1 word after it; vtable slot 0xF of the object receives it with (object, the slot's own result, block).
void apply_blend(Runtime &rt, AllegrexContext &ctx, u32 self, const GuestFrame &frame, u32 scratch, u32 result,
                 bool multiply) {
    const u32 object = word(rt, self + 0xB4u);                        // v1 / s1
    const u32 table = word(rt, object);
    const u32 apply = word(rt, table + 0x3Cu);                        // s3: vtable slot 0xF
    ctx.gpr[17] = object;
    ctx.gpr[19] = apply;
    ctx.gpr[3] = object;
    ctx.gpr[2] = table;                                               // v0 at the `jal`
    const u32 argument = call_keep(rt, ctx, 0x08A0F8C8u, {self}).v0;   // s2
    const u32 reloaded = word(rt, self + 0xB4u);                      // s1: the asm reads the field again
    ctx.gpr[18] = argument;
    ctx.gpr[17] = reloaded;
    const u32 second_table = word(rt, reloaded);                      // v0 for the second `jal`
    const u32 fill = word(rt, second_table + 0x38u);                  // s0: vtable slot 0xE
    ctx.gpr[16] = fill;
    ctx.gpr[2] = second_table;
    const u32 filled = call_keep(rt, ctx, 0x08A0F8C8u, {self}).v0;
    call_keep(rt, ctx, fill, {frame.at(scratch), reloaded, filled});
    for (u32 i = 0u; i < 4u; ++i) {
        const float left = float_at(rt, frame.at(scratch) + 4u * i);
        const float right = float_at(rt, frame.at(0x90u) + 4u * i);
        put_float(rt, frame.at(result) + 4u * i, multiply ? psp_mul(left, right) : left + right);
    }
    put(rt, frame.at(result) + 0x10u, 0xFFFFFFFFu);
    call_keep(rt, ctx, apply, {object, reloaded, frame.at(result)});
}

// a0 = self. word(self + 0xB4) is the interface object; word(self + 0x7C) picks the path: 0 passes the value to
// the object's slot 0xF unwrapped, 1 adds the object's vector, 2 multiplies with it, anything else returns 2.

// --- 0x08A3C6B8: name a value built from the payload and hand it to the constructed holder ------------------------
// a0 is overwritten before it is read; a1 goes to the constructor 0x08A3A9D0(sp+0xC, a1, a2, a3) together with a2
// (the type tag) and a3 (the payload struct: +0 the named member, +4 / +8 / +0xC the tag's own members). Each
// member is read through its vtable (asserted non-null). The destination string at sp+8 starts empty
// (0x08D74FDC = the sentinel at 0x08D74FD0 + 0xC); a temporary string built by the member's vtable slot 0xC is
// formatted into it by 0x08B855E0 and released, then 0x08A3A5BC(holder, string, kind, size, f12 = value) runs and
// the holder plus the string are released. A tag of 0, a negative one, or one past 4 skips the naming step.
GuestResult call_member(Runtime &rt, AllegrexContext &ctx, u32 payload, u32 offset, u32 slot) {
    u32 object = word(rt, payload + offset);   // s0
    ctx.gpr[16] = object;
    if (object == 0u) {
        call_keep(rt, ctx, 0x08A5BB7Cu, {0x08CAD518u});
        object = word(rt, payload + offset);
        ctx.gpr[16] = object;
    }
    return call_virtual(rt, ctx, object, slot, {object});
}

// Release a temporary string: its block starts 0xC bytes before the text (0x08D74FD0 + 0xC is the empty sentinel),
// 0x08B60804 answers whether it is still shared, and 0x08B8542C frees it otherwise.
void release_text(Runtime &rt, AllegrexContext &ctx, u32 slot, u32 frame_base) {
    const u32 text = word(rt, slot);
    if (text - 0xCu == 0x08D74FD0u) return;
    if (static_cast<s32>(call_keep(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu}).v0) > 0) return;
    call_keep(rt, ctx, 0x08B8542Cu, {text - 0xCu, frame_base});
}


// --- 0x088CCBCC: the sequencer's stepped setup --------------------------------------------------------------------
// a0 = self, a1 = an object, a2 = an argument handed on to 0x088CC988 (its t2). Two vtable calls on the object
// (slots 0x18 and 0x1C, a1 = word(self + 0x2C)) gate the work: a zero from the second returns at once, a zero from
// the first returns the second's answer. The object at self + 0x63C's slot 0x14 answers f0 (the step), the first
// answer's slot 0x50 answers f21 (the base). 0x23 steps are wrapped into [0, step) and fed to 0x088CC988 with
// (self, word(self + 0x30), 0, step, word(self + 0x5F0), word(self + 0x5F4), a2) and (f12 = wrapped, f13 = float of
// self + 0x3C + 0x28 * (step - 1)); its v0/v1 are stored back into +0x5F0/+0x5F4 (+0x5F8/+0x5FC for the first
// step). v0 = 1 at the end, with byte self + 0x635 set.
void func_088CCBCC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];             // s1
    const u32 object = ctx.gpr[5];           // s0
    const u32 argument = ctx.gpr[6];         // s4
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x40u);
    ctx.gpr[17] = self;
    ctx.gpr[16] = object;
    ctx.gpr[20] = argument;
    const u32 first = call_virtual(rt, ctx, object, 0x18u, {object, word(rt, self + 0x2Cu)}).v0;  // s2
    ctx.gpr[18] = first;
    const u32 second = call_virtual(rt, ctx, object, 0x1Cu, {object, word(rt, self + 0x2Cu)}).v0;
    ctx.gpr[16] = second;                    // s0 = v0, in the `beqz`'s delay slot
    if (second == 0u) {
        ctx.gpr[2] = second;
        return;
    }
    if (first == 0u) {
        ctx.gpr[2] = second;
        return;
    }
    const u32 stepper = word(rt, self + 0x63Cu);
    const float step = call_virtual(rt, ctx, stepper, 0x14u, {stepper}).f0;   // f20
    const float scale = float_at(rt, self + 0x608u);                          // f1
    const float base = call_virtual(rt, ctx, second, 0x50u, {second}).f0;     // f21
    put(rt, self + 0x5D8u, 0x23u);
    put_float(rt, self + 0x5E0u, base + scale * 35.0f);
    put(rt, self + 0x5DCu, 0u);
    put_float(rt, self + 0x5E4u, base + psp_mul(scale, -0.0f));               // -0.0: the PSP's `lui 0x8000`
    put_float(rt, self + 0x5E8u, base);
    call_keep(rt, ctx, 0x088CBEB0u, {self});
    put(rt, self + 0x5F8u, 0u);
    put(rt, self + 0x5FCu, 0u);
    call_virtual(rt, ctx, second, 0x10u, {second, frame.at(0u)});
    // f13 of the first step is loaded in the first wrap test's delay slot, from sp+4 of the block just filled.
    const float element_first = float_at(rt, frame.at(4u));
    const GuestResult step1 =
        call_keepf(rt, ctx, 0x088CC988u,
                   {self, word(rt, self + 0x30u), 0u, 0u, word(rt, self + 0x5F8u), word(rt, self + 0x5FCu), argument},
                   {wrap_into_range(base - psp_mul(scale, 0.0f), step), element_first});
    put(rt, self + 0x5F8u, step1.v0);
    put(rt, self + 0x5FCu, step1.v1);
    put(rt, self + 0x5F0u, 0u);
    put(rt, self + 0x5F4u, 0u);
    float element = float_at(rt, self + 0x3Cu);   // f13 of the first loop step
    u32 cursor = self + 0x64u;                    // s0: the per-step float in the table at +0x64
    for (u32 index = 1u; index != 0x24u; ++index) {
        const float scaled = psp_mul(float_at(rt, self + 0x608u), static_cast<float>(static_cast<s32>(index)));
        const GuestResult stepped =
            call_keepf(rt, ctx, 0x088CC988u,
                       {self, word(rt, self + 0x30u), 0u, index, word(rt, self + 0x5F0u),
                        word(rt, self + 0x5F4u), argument},
                       {wrap_into_range(base + scaled, step), element});
        put(rt, self + 0x5F0u, stepped.v0);
        put(rt, self + 0x5F4u, stepped.v1);
        element = float_at(rt, cursor);
        cursor += 0x28u;                          // the branch's delay slot: it runs on the last pass too
        ctx.gpr[16] = cursor;
    }
    put8(rt, self + 0x635u, 1u);
    ctx.gpr[2] = 1u;
}

} // namespace
} // namespace new_batch_main_213
} // namespace gt::game

#define NEW213(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_213::name, gt::ReturnKind::kind)
NEW213(0x088CCBCCu, func_088CCBCC, Word);
