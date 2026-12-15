// New batch, main session 209: functions the recompiler emitted that no file had decompiled yet, written by hand as
// structured C from `tools.disasm`. Draft only: the differential gate (fast, sabotage, synthetic) is run by the
// verifier, not here.
//
// Conventions, as in new_batch_3_f14: a `jal` passes the argument registers the original sets before it (the rest keep the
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
namespace new_batch_main_209_f14 {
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
void func_088CC988(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const u32 mode = ctx.gpr[5];
    const u32 descriptor_word = ctx.gpr[6];
    const u32 index = ctx.gpr[7];
    const u32 answer_v0 = ctx.gpr[8];
    const u32 answer_v1 = ctx.gpr[9];
    const u32 optional = ctx.gpr[10];
    const float f12_in = ctx.fpr[12];
    const float f13_in = ctx.fpr[13];
    GuestFrame frame(ctx, 0xF0u);
    // The prologue's spills, in the asm's order: ra, fp, s7..s0 and f25..f20. They go to the frame words and are read
    // back before the return, as the asm reloads them, instead of living in C++ locals (SavedRegisters): a callee of
    // this function sees (and may write) the frame, and the callee-saved registers it answers with are whatever those
    // words hold after the last call, which is not the entry value.
    put(rt, frame.at(0xC4u), ctx.gpr[31]);
    put(rt, frame.at(0xC0u), ctx.gpr[30]);
    put(rt, frame.at(0xBCu), ctx.gpr[23]);
    put(rt, frame.at(0xB8u), ctx.gpr[22]);
    put(rt, frame.at(0xB4u), ctx.gpr[21]);
    put(rt, frame.at(0xB0u), ctx.gpr[20]);
    put(rt, frame.at(0xACu), ctx.gpr[19]);
    put(rt, frame.at(0xA8u), ctx.gpr[18]);
    put(rt, frame.at(0xA4u), ctx.gpr[17]);
    put(rt, frame.at(0xA0u), ctx.gpr[16]);
    put_float(rt, frame.at(0xE4u), ctx.fpr[25]);
    put_float(rt, frame.at(0xE0u), ctx.fpr[24]);
    put_float(rt, frame.at(0xDCu), ctx.fpr[23]);
    put_float(rt, frame.at(0xD8u), ctx.fpr[22]);
    put_float(rt, frame.at(0xD4u), ctx.fpr[21]);
    put_float(rt, frame.at(0xD0u), ctx.fpr[20]);
    const u32 matrix = frame.at(0x10u);
    const u32 descriptor = frame.at(0x48u);
    const u32 state = word(rt, object + 0x63Cu);
    const float one = 1.0f;
    const float shifted = f13_in + one;  // f21
    put_float(rt, descriptor + 0x10u, f12_in);
    put(rt, frame.at(0x54u), descriptor_word);
    put(rt, descriptor + 0x08u, mode);
    put(rt, descriptor + 0x00u, 3u);
    put(rt, descriptor + 0x04u, mode == 4u ? 2u : 0u);
    put(rt, descriptor + 0x14u, 0u);
    const u32 answer = call_indirect(rt, ctx, word(rt, word(rt, state) + 0x1Cu), {state});
    call_indirect(rt, ctx, word(rt, word(rt, answer) + 0x08u), {answer, word(rt, object + 0x63Cu), descriptor});
    const float from_70 = float_at(rt, descriptor + 0x28u);
    const float from_74 = -float_at(rt, descriptor + 0x2Cu);
    const float from_78 = float_at(rt, descriptor + 0x30u);
    call(rt, ctx, 0x089545BCu, {matrix});
    const u32 element = object + index * 40u;
    const u32 position = element + 0x30u;
    const u32 direction = position + 8u;
    rt.memory().store8(frame.at(0x3Cu), 1u);
    put_float(rt, frame.at(0x14u), shifted);
    put_float(rt, frame.at(0x10u), from_70);
    put_float(rt, frame.at(0x18u), from_74);
    put_float(rt, position + 8u, from_70);
    put_float(rt, position + 0x10u, from_74);
    put_float(rt, element + 0x58u, f12_in);
    put(rt, frame.at(0x40u), answer_v0);
    put(rt, frame.at(0x44u), answer_v1);
    if (optional != 0u) call_indirect(rt, ctx, word(rt, word(rt, optional) + 0x18u), {optional, matrix});
    // t0 / t1 in s4 / s5: the byte-cleared path reloads them from the frame, which the t2 virtual may have rewritten.
    u32 result_v0 = answer_v0;
    u32 result_v1 = answer_v1;
    if (rt.memory().load8(frame.at(0x3Cu)) != 0u) {
        put_float(rt, direction + 4u, from_78);
        put(rt, element + 0x50u, answer_v0);
        put(rt, element + 0x54u, answer_v1);
        put(rt, position + 0x14u, 0u);
        put_float(rt, position + 0x18u, one);
        put(rt, position + 0x1Cu, 0u);
    } else {
        put_float(rt, direction + 4u, float_at(rt, frame.at(0x1Cu)));
        const u32 vector = position + 0x14u;
        result_v0 = word(rt, frame.at(0x40u));
        result_v1 = word(rt, frame.at(0x44u));
        const float y = float_at(rt, frame.at(0x2Cu));
        const float z = float_at(rt, frame.at(0x30u));
        const float x = float_at(rt, frame.at(0x28u));
        put(rt, element + 0x50u, result_v0);
        put(rt, element + 0x54u, result_v1);
        put_float(rt, vector, x);
        put_float(rt, vector + 4u, y);
        put_float(rt, vector + 8u, z);
        const float squared = call_guest(rt, ctx, 0x08B4A720u, {vector}, {}).f0;
        const float length = __builtin_sqrtf(squared);
        call_guest(rt, ctx, 0x08B4A5E8u, {vector}, {one / length});
    }
    const u32 target = object + index * 40u + 0x30u;
    const u32 unit = frame.at(0x0u);
    put_float(rt, unit, float_at(rt, target + 0x14u));
    put_float(rt, unit + 4u, float_at(rt, target + 0x18u));
    put_float(rt, unit + 8u, float_at(rt, target + 0x1Cu));
    call_guest(rt, ctx, 0x08B4A5E8u, {unit}, {std::bit_cast<float>(0x3D23D70Au)});
    call(rt, ctx, 0x08B4AA34u, {direction, direction, unit});
    ctx.gpr[2] = result_v0;
    ctx.gpr[3] = result_v1;
    // The epilogue's reloads (ra, fp, s7..s0 and f25..f20 from the frame words the prologue wrote), after v0 / v1.
    ctx.gpr[31] = word(rt, frame.at(0xC4u));
    ctx.gpr[30] = word(rt, frame.at(0xC0u));
    ctx.gpr[23] = word(rt, frame.at(0xBCu));
    ctx.gpr[22] = word(rt, frame.at(0xB8u));
    ctx.gpr[21] = word(rt, frame.at(0xB4u));
    ctx.gpr[20] = word(rt, frame.at(0xB0u));
    ctx.gpr[19] = word(rt, frame.at(0xACu));
    ctx.gpr[18] = word(rt, frame.at(0xA8u));
    ctx.gpr[17] = word(rt, frame.at(0xA4u));
    ctx.gpr[16] = word(rt, frame.at(0xA0u));
    ctx.fpr[25] = float_at(rt, frame.at(0xE4u));
    ctx.fpr[24] = float_at(rt, frame.at(0xE0u));
    ctx.fpr[23] = float_at(rt, frame.at(0xDCu));
    ctx.fpr[22] = float_at(rt, frame.at(0xD8u));
    ctx.fpr[21] = float_at(rt, frame.at(0xD4u));
    ctx.fpr[20] = float_at(rt, frame.at(0xD0u));
}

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
} // namespace new_batch_main_209_f14
} // namespace gt::game

#define MAIN209(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_209_f14::name, gt::ReturnKind::kind)
MAIN209(0x088CC988u, func_088CC988, Word);
