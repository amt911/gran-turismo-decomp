// New batch 183 (main session): 30 emitted functions of 37-42 instructions that no src/ file registers, written by
// hand from `tools/disasm` as structured C. This is a DRAFT batch: nothing here has passed the differential gate yet.
// Role words in the comments describe access shapes; none of them is a game name (none has evidence).
//
// Conventions (the same as the later hot batches): every call passes the argument registers the original sets before
// the jal (a0-a3, t0-t3 in order, f12-f15 for the float ones) through `call_set` / `call_setf`; a register the call
// does not pass keeps the caller's value, as it does in the original. The callee-saved registers are never written here
// (the originals save and restore them), so there is no SavedRegs. The delay slot of a `jal` runs BEFORE the call; the
// delay slot of a branch-likely (`bc1fl`, `bc1tl`, `bnel`, `bgtzl`) runs only when the branch is taken (MIPS32
// semantics, which the PSP's Allegrex implements: the delay slot is nullified when the branch is not taken), so those
// effects sit inside the taken path here. v0 (and v1 / f0 where a caller could read them) is left as the original
// leaves it on every path; dead stack is not reproduced, the frames callees read or write are (`GuestFrame`).
//
// Branches the routes do not take are listed per function; each one was read against the asm by hand.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_183_p7 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call whose results stay in the registers like the original's: v0 / v1 / f0 of the callee are what the next
// instruction sees, and a callee that sets no v0 hands the previous one on to the code after it.
inline GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments,
                             std::initializer_list<float> float_arguments) {
    const GuestResult result = call_guest(rt, ctx, address, arguments, float_arguments);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
inline GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 address,
                             std::initializer_list<u32> arguments = {}) {
    return call_keep(rt, ctx, address, arguments, {});
}
// ---------------------------------------------------------------------------------------------------------------
// 0x08A1C408 (a0 = the destination value object): build the value object at sp+4 through 0x08A1C370, report a null
// word through 0x08A5BB7C(0x08CAA224), unwrap it with 0x08A1C0F4, destroy the temporary, turn the result into text
// with 0x08A1C11C, build the message at sp through 0x08A85B1C(sp, text), assign it to a0 and destroy sp.
// v0 = the last destroy's. Branches: the null holder (the report), and a0 == sp (the assignment is skipped).

// ---------------------------------------------------------------------------------------------------------------
// 0x08AE074C (a0 = an index into the global object table, f12 = a float): look the object up with
// 0x08ADDCD4(a0, 0x08C91180); a null answer returns v0 = 0. Otherwise clamp the float to [0, float at 0x08CB60B0]
// (the upper bound first: a NaN fails `x < bound` and becomes the bound), scale it by the float at 0x08CB60B4,
// truncate toward zero and hand it to 0x08AD8CB0(object + 0x3C, 10, value). v0 = that call's result.
// Branches: the null lookup; the three clamp outcomes (below zero, inside, not below the upper bound). The
// `mov.s f1, f0` in the bc1fl delay slot runs only when the branch is taken, so it is the "x >= bound" answer;
// the compare's answer is not re-read where the branch was taken.

// ---------------------------------------------------------------------------------------------------------------
// 0x08B17570 (a0 = the object): construct the base with 0x08B18264(a0, sp) over a frame pair (0x08D59100, 0x8000),
// store the vtable 0x08CD91A0 at +0, initialise the six 0x2C-byte sub-objects at +0x18D4..+0x19B0 through
// 0x08B28D34, and clear +0x19FC (word), +0x19DC / +0x19DD (bytes) and +0x19E4..+0x19F0 (four words).
// v0 = the last 0x08B28D34 result (nothing after the calls writes v0).

// ---------------------------------------------------------------------------------------------------------------
// 0x08BC1FE8 (a0 = the object): s0 = object->+0x10, lock = s0 + 0x6C, table = s0 + 8. Lock (0x08B34888), refill
// the table with object->+0xC (0x08B2CE7C), and when 0x08B2D1A8(table) equals s0->+0x68 run 0x08B34CA0(lock);
// unlock (0x08B34B24). Then a tail jump to 0x08BBEA18(object->+0x10 + 0x98, s0).
// Branches: the equality (0x08B34CA0 is not run when they differ).

// ---------------------------------------------------------------------------------------------------------------
// 0x08C064C8 (a0 = self, a1 = the object, a2 = the extra argument): the two-table dispatch of a pointer-to-member
// call. The word at self+0x18 is the this-adjustment: with its low bit clear the first callee is self->+0x14,
// otherwise word(self->+0x14 + word(object + (adjustment >> 1))); it runs with a0 = object + (adjustment >> 1),
// a1 = object, a2 = self->+0x14. Its answer is the second adjustment: with the low bit of self+0x28 set the tail
// callee is word(self->+0x24 + word(answer + (adjustment >> 1))) and v0 / v1 keep the address sum / self->+0x24,
// otherwise the tail callee is self->+0x24 with v0 = 0 and v1 = adjustment >> 1. The tail runs with
// a0 = answer + (adjustment2 >> 1) and a1 = the extra argument.
// Branches: the virtual form of each pointer (both are taken only for an object whose table entry has the low bit).

// ---------------------------------------------------------------------------------------------------------------
// 0x08C73C00 (a0 = a value object holding a string cell, a1 = the compare's first argument, a2 = the start index,
// a3 = the compare's third argument): scan [start, length) of the string with 0x08B79998(a1, byte, a3) and return
// the index of the first byte where it answers ZERO; object->+0xC-relative length = word(word(*a0) - 0xC).
// v0 = the index, or -1 when the range is empty or no byte matched. Branches: the range test and the answer test.

// ---------------------------------------------------------------------------------------------------------------
// 0x08C73A98 (a0 = a value object holding a string cell, a1 = the compare's first argument, a2 = the start index,
// a3 = the compare's third argument): scan [start, length) with 0x08B79998(a1, byte, a3) and return the index of the
// first byte where it answers NON-ZERO. A zero third argument short-circuits to -1 before the string is read.
// v0 = the index, or -1 when the range is empty or no byte matched. Branches: a3 == 0, the range test, the answer.

// ---------------------------------------------------------------------------------------------------------------
// 0x089C9670 (a0 = the object): destructor-shaped. Store the vtable 0x08CBB888 at +0, release the list at +0x1C
// through 0x08C012FC(a0 + 0x14, word(a0 + 0x1C)), point the pair at +0x20 / +0x24 to +0x2C, clear +0x1C / +0x24 /
// +0x28/+0x2C's tail word, run 0x089C946C(a0), release +0x50 (0x08C01C34(a0 + 0x48, word(a0 + 0x50))), destroy the
// value objects at +0x40 / +0x3C / +0x38 (0x08A5B9EC), release the block at +0x30 (0x08C00980), release the list
// again (0x08C012FC(a0 + 0x14, word(a0 + 0x1C))) and tail-jump to 0x08A780B0(a0).
// v0 = the tail call's. Branches: none.

// ---------------------------------------------------------------------------------------------------------------
// 0x08B0957C (a0 = destination, a1 = source): copy 0x24 bytes (nine words) forward from a1 to a0. The original picks
// an unaligned `lwl`/`lwr` path when either pointer is not word-aligned; both paths copy the same bytes, so only the
// result matters. v0 = the last word read (the one at source + 0x20). No branches, no calls.

// ---------------------------------------------------------------------------------------------------------------
// 0x0882E98C (a0 = the destination value object): build a handle at sp+4 (0x088297A8), report a null word through
// 0x08A5BB7C(0x08C9A2F8), unwrap it (0x088294D0), destroy the temporary, chain 0x0885E710(handle) and
// 0x08917918(first, 1), build the message at sp with 0x08A85B1C(sp, second), assign it to a0 and destroy sp.
// v0 = the last destroy's. Branches: the null holder and a0 == sp (assignment skipped).

// ---------------------------------------------------------------------------------------------------------------
// 0x0897BB68 (a0 = the object): set byte +0x88 = 1, run 0x08977260(object), hand its answer to 0x089B17B8, whose
// answer goes to 0x089FD934 (which ignores a0), then 0x0897BB18(object, that answer) and 0x0897851C(object).
// Then clear the bitmap range [object->+0x74:bit at +0x78, object->+0x7C:bit at +0x80): each bit is cleared in its
// word (the word is rewritten for every bit) and the position moves to bit 0 of the next word after bit 31.
// v0 = 1 << the final bit index (sllv masks it to five bits), the value the return test computed.
// Branches: the every-0x20-bit word advance and the range-end test.

// ---------------------------------------------------------------------------------------------------------------
// 0x08B4DFF4 (a0 = a 4x4 matrix of floats at +0x00..+0x3C): recompute it in place. The corner products are
// multiplied and subtracted as the asm does (neg.s on three inputs, mul.s five times), then +0x10 / +0x20 / +0x04 /
// +0x08 / +0x18 / +0x24 receive the words that were at +0x04 / +0x08 / +0x10 / +0x20 / +0x24 / +0x18, and +0x30 /
// +0x34 / +0x38 receive the computed values. No calls, no branches, v0 untouched.

// ---------------------------------------------------------------------------------------------------------------
// 0x08B95080 (a0 = the owner, a1 = a node): walk the chain at node + 8. For each node: recurse into the subtree at
// node + 0xC (same owner), then release the holder node + 0x14: unless its cell (data - 0xC) is the shared empty
// 0x08D75298, 0x08B60804(data - 4, -1) drops the count and 0x08B93554(cell, sp) frees it when the count is not
// positive; finally 0x08B35254(node). A null node returns at once. v0 = the last 0x08B35254 result (or the caller's
// when the list is empty). Branches: the null node, the empty cell, the count test.

// ---------------------------------------------------------------------------------------------------------------
// 0x08BDD7D8 (a0 = first record, a1 = one past the last): destroy the 0x1C-byte records of [first, last). For each
// record, with s0 = record + 4: 0x08BDD7C8(s0->+0xC, s0->+0x10, sp+1), release s0->+0xC when not null (0x08B35254),
// 0x08BDD7B8(s0->+0, s0->+4, sp) and release s0->+0 when not null. An empty range does nothing and leaves v0 alone.
// v0 = the last 0x08B35254 result (or the last 0x08BDD7B8 when the final head word is null).

// ---------------------------------------------------------------------------------------------------------------
// 0x0887F3B4 (a0 = the object): destructor-shaped. Store 0x08CC1130 at +0 and 0x08CC116C at +0x70, run
// 0x0886AA0C(a0, 5), (a0, 2), (a0, 4) and (a0, 3), then when +0x78 is not null call its first virtual with
// a1 = word(a0 + 0x74) and clear +0x78 / +0x74; store 0x08CC1180 at +0x70 and tail-jump to 0x0886A858(a0).
// v0 = the tail call's. Branches: the null +0x78 (the virtual call and both clears are skipped).

// ---------------------------------------------------------------------------------------------------------------
// 0x08ABA868 (a0 = the object): allocate one 0x80-byte block per 0x08C1A1B8(0x08CFFA70) entry
// (0x08B2B4D8(0x80, count << 7)), register it with 0x08B2B760(0x08CFFA54, block, size, 0x80) and 0x08AD3E70(),
// set byte +0x4C = 1, then build the two-word record at sp (handler 0x08ABAD68, this) and register it:
// 0x08B2E314(6, -0x40), 0x08B2E134(that) and 0x08B1B96C(sp, that, 0), stored at +0x40. v0 = that last call's.
// No branches.

// ---------------------------------------------------------------------------------------------------------------
// 0x08C73920 (a0 = a value object holding a string cell, a1 = the compare's first argument, a2 = the start index,
// a3 = the count): the backward scan of the same family as 0x08C73A98 / 0x08C73C00. With length = word(*a0 - 0xC),
// a count larger than the length returns -1 at once. Otherwise the start is min(a2, length - count) and the loop
// calls 0x08B36170(a1, byte, a3) at each position from there down to 0, returning the position where it answers
// ZERO; -1 when none did. v0 = the position or -1. Branches: the length test, the answer test, the position test.
// The current position is kept in a C local instead of the original's sp+0x10 slot (dead stack, not compared).

// ---------------------------------------------------------------------------------------------------------------
// The three 0x08C538xx helpers share a shape: f1 = 0.0f; 0x08C5250C clamps the object's input float to [-1, 1];
// its answer is stored at the FIRST output pointer in the delay slot of the next call, 0x08B499B8 turns it into an
// angle; a zero angle stores 0.0f at the SECOND output and one 0x08B4A430 product goes to the THIRD, otherwise two
// 0x08B4A430 products do (the second output first). The `neg.s` in a jal delay slot negates the float before the
// call (the delay slot runs before it). 0x08B4A430(a, b) multiplies two floats.

// 0x08C5380C (a0 = the object, a1 / a2 / a3 = three float outputs): input at +0x14; at a non-zero angle the outputs
// are 0x08B4A430(-+0x08, +0x20) and 0x08B4A430(-+0x0C, +0x10); at zero, 0x08B4A430(+0x04, +0x00). Nothing writes v0.

// 0x08C538B4 (a0 = the object, a1 = the object again as the third output, a2 = the second output, a3 = the first):
// input at -+0x0C; at a non-zero angle the outputs are 0x08B4A430(+0x18, +0x00) and 0x08B4A430(+0x14, +0x10); at
// zero, 0x08B4A430(-+0x1C, +0x20). Nothing writes v0.

// 0x08C5395C (a0 = the object, a1 = the first output, a2 = the third output, a3 = the second output): input at
// -+0x1C; at a non-zero angle the outputs are 0x08B4A430(+0x04, +0x10) and 0x08B4A430(+0x18, +0x20); at zero,
// 0x08B4A430(-+0x08, +0x00). Nothing writes v0.

}  // namespace
}  // namespace new_batch_main_183_p7
}  // namespace gt::game

#define NEW183(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_183_p7::name, gt::ReturnKind::kind)
