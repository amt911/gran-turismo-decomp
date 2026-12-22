// New batch, main session 189: functions nothing had taken, written as structured C by hand from `tools.disasm` (the
// recompiled original is the differential reference; docs/agents/decomp-workflow.md). Draft, unverified: the writer does
// not run the gate. No names: none has evidence yet.
//
// 25 of the 28 addresses of the batch are written here. Three of them are left out because they are not functions of
// their own in the original, and a decompiled body for them cannot behave like the original:
//   * 0x08B6250C - no epilogue: its 32 instructions end inside a `j`'s delay slot, and every path ends in 0x08B6459C,
//     which runs 0x08B64564 (a `jalr a0` into 0x08B77B04) and never returns. The code after the first 0x08B6459C call
//     reads `v1`/`a0` that only the (never returning) callee sets, and the original falls on into 0x08B6258C.
//   * 0x08BF9F3C - a loop-continuation label, not a function: its first instruction branches back to 0x08BF9ED4, which
//     is before it and inside the merge body the recompiler never gave a symbol of its own. `src/core/thunks.cpp` already
//     models the `j` from 0x08BF9ECC to it with GT_DECOMP_THUNK.
//   * 0x08B63AF8 - a fragment of the C++ exception machinery: two of its branches (0x08B63B74 -> 0x08B63BE4 and
//     0x08B63B94 -> 0x08B63BDC) leave its own range for the bodies of the following "functions", where one of them runs
//     on into 0x08B63BEC with this frame's `ra`. Its end state cannot be reproduced from a standalone body.
// The synthetic input shapes of the batch are in /tmp/claude-1000/shapes_main189.txt (one line per address that
// dereferences an argument or a global).
//
// Rules followed here, as the batch files do (docs/agents/decomp-workflow.md, "Structured C only"): a `jal`/`jalr`
// delay slot runs BEFORE the call, so a store or an arithmetic in a delay slot is written before the call; `v0` is set
// where the asm leaves it on every exit path, and a tail call (`j` out of the function or `jr` through a register a
// caller loaded) goes through `tail_call`; arithmetic shifts stay arithmetic; an argument register the callee may read
// is passed even when the original only inherited it.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_189_p16 {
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
// The same, keeping v1 and f0 (a caller that passes the callee's v1 on reads it after the jal).
GuestResult call_result(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
s32 signed_half(Runtime &rt, u32 address) { return static_cast<std::int16_t>(rt.memory().load16(address)); }
void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }

// The reference-counted string release the deallocators share: `data - 0xC` against the shared empty representation
// `empty`; otherwise `release(data - 4, -1)` and, when that count reaches zero or below, `free(data - 0xC, scratch)`
// (0x08B60804 / 0x08B8542C, and 08C74884 in the throw helper). `scratch` is a byte of the caller's frame the free
// helper takes the address of.
void release_string(Runtime &rt, AllegrexContext &ctx, u32 release, u32 free_storage, u32 empty, u32 data, u32 scratch) {
    const u32 count = data - 0xCu;
    if (count == empty) return;
    if (static_cast<s32>(call(rt, ctx, release, {data - 4u, 0xFFFFFFFFu})) <= 0)
        call(rt, ctx, free_storage, {count, scratch});
}

// The vector release two of the deallocators share (0x08A90B18, 0x0899796C): `prepare(begin, word(base + 4), scratch)`,
// then - when the begin pointer was not null - `0x08A5BC54(begin, ((word(base + 8) - begin) >> 2) << 2, 4)`.
void release_vector(Runtime &rt, AllegrexContext &ctx, u32 prepare, u32 base, u32 scratch) {
    call(rt, ctx, prepare, {word(rt, base), word(rt, base + 4u), scratch});
    const u32 begin = word(rt, base);
    if (begin == 0u) return;
    const u32 count = static_cast<u32>(static_cast<s32>(word(rt, base + 8u) - begin) >> 2);
    call(rt, ctx, 0x08A5BC54u, {begin, count << 2, 4u});
}

// The shared body of 0x08B895E0 / 0x08C0DBBC (a0 = container with an end pointer at +4, a1 = destination, a2 = source):
// copies whole 0x20-byte elements of [source, word(a0+4)) (each copied through `element_copy` with its +0x10 word, and
// only when the two addresses differ), finishes the range through `finish` and shrinks the container's size by the
// copied byte count with the low five bits cleared. v0 = a1.
void copy_elements_and_shrink(Runtime &rt, AllegrexContext &ctx, u32 element_copy, u32 finish) {
    const u32 self = ctx.gpr[4];
    const u32 destination = ctx.gpr[5];
    const u32 source = ctx.gpr[6];
    GuestFrame frame(ctx, 0x40u);
    const s32 count = static_cast<s32>(word(rt, self + 4u) - source) >> 5;
    u32 out = destination;
    if (count > 0) {
        u32 from = source;
        for (s32 index = 0; index < count; ++index) {
            if (from != out) {
                call(rt, ctx, element_copy, {out, from});
                put(rt, out + 0x10u, word(rt, from + 0x10u));
            }
            from += 0x20u;
            out += 0x20u;
        }
    }
    call(rt, ctx, finish, {out, word(rt, self + 4u), frame.at(0u)});
    put(rt, self + 4u, word(rt, self + 4u) - ((source - destination) & ~31u));
    ctx.gpr[2] = destination;
}

// 0x144 (0x08B5AA30, a0 = text): builds a string at sp+4 through 0x08C74A68, allocates an 8-byte exception object
// (0x08B61E98), runs 0x08B5B4F4(object, &text), drops the string's storage (0x08B60804 / 0x08C74884, the shared empty
// representation 0x08D77498) and throws the object with 0x08B62498(object, 0x08CDAE10, 0x08B5B5FC). Nothing returns.

// 0x196 (0x08B0C8D8, a0 = self, a1..a3 and t0 as given): 0x08B0C778 with all five, then 0x08B0EA48(self + 0x20, a1)
// stored at self+8. A null block leaves mode 2 at +4 and answers -1; otherwise block+0x54 = self, 0x08B0DE84(block),
// block+0x7C = a3, block+0x94 = t0, 0x08B0DF0C(block), then 0x08B0C880(self) and - when negative - 0x08B0C358(self).
// v0 = that status (-1 when the block was refused).

// 0x196 (0x08C122C8, a0 = vector with its end pointer at +4, a1 = destination, a2 = source): moves
// (word(a0+4) - a2) / 0x10 records of 0x10 bytes from a2 on to a1 through 0x089FB570, then 0x08C12284(next, end, &temp)
// and shrinks the end pointer by (source - destination) with the low four bits cleared. v0 = the destination.

// 0x200 (0x089EFA48, a0 = object): stores the two vtables (0x08CBF080 at +0, 0x08CBF2BC at +0x38), destroys the two
// members at +0x244 and +0x240 (0x08A5B9EC), releases the strings at +0x23C and +0x238 (0x08B60804 / 0x08B8542C, the
// shared empty representation 0x08D74FD0) and goes on in 0x089E2430(object). v0 = its answer.

// 0x200 (0x08B2EBE4, a0 = a function, a1 = its argument): when 0x08C7A9E8() answers the word at 0x08D690F0 the function
// runs directly with the argument (a zero function answers nothing). Otherwise the frame keeps the two at sp+0x30 /
// sp+0x34 and sp itself at 0x08D690C0 between 0x08B28D34() and the 0x08D690C4 dispatches 0x08B34888, 0x08B34B24,
// 0x08B34888, 0x08B34C1C and 0x08B34B24, then 0x08B28C44(sp + 4) and 0x08B28BE0(sp + 4) run. v0 = the last result.

// 0x200 (0x08C65E3C, a0, a1 = a two-word source, a2 = a flags byte, a3, t0, t1): copies word(a1) and the byte at a1+4
// into the frame at sp+8 / sp+0xC and calls 0x08C6500C (flag byte set) or 0x08C65724 (clear) with
// (a0, &copy, a3, sign-extended byte of t0, t1, t1, word(a1), flags). v0 = the callee's v0 and v1 = the byte of its v1.

// 0x204 (0x089ECBAC, a0 = object, a1 = a source object): stores the vtable 0x08CCFA30 at +0, runs the source's virtual
// +0x108 twice - on the word at word(a1) with this+4, then with this+8 (an assert 0x08A5BB7C(0x08CA7CD0) when it is
// null) - sets +0xC to 1, 0x08A71E28(this + 0x10, a1), and clears +0x14..+0x1C, the byte at +0x24, +0x20, +0x28 and the
// byte at +0x2C. v0 = this + 0x14.

// 0x208 (0x08ACB3B4, a0 = object): takes the 0x08B34888 lock on this+0x60, asks 0x08C7B1A8 for a state and, when the byte
// at +0x8C is set and the state is not 1..4, asks 0x08C7B190(word at +0x94) for a value (+0x90 = it, byte +0x8D = 1 when
// it is not null) and clears +0x8C. Otherwise state 2 runs 0x08C7B1D8(1), state 3 0x08C7B1C0, and state 0 clears +0x8D
// with 0x08B34CA0 when it was set. The lock is released by 0x08B34B24, which the function jumps to with this+0x60.

// 0x208 (0x08ACEE34, a0 = object): stores the vtable 0x08CD6B28 at +0 and runs 0x08ACDD14, 0x08C7AD80 and 0x08B2EE2C
// on +0x2C, +0x18 and +4. Unless this+0x420 is the address of its second half (+0x510) it also runs 0x08B28DC4 on
// +0x4A0, 0x08B28BE0 on +0x474 and +0x448 and 0x08B28DC4 on +0x420; unless this+0x334 is that same address, 0x08B28DC4
// on +0x3B8 and 0x08B28BE0 on +0x38C, +0x360 and +0x334. 0x08B28DC4(+0x164) runs either way and the work goes on in
// 0x08B0C808(this + 0x40).

// 0x212 (0x0883B600, a0, a1 = a count, a2 = pointer to an object): with a positive count and an object, the object's
// virtual +0xC runs into a temporary at sp+4, which 0x08B855E0 turns into the value at sp+8; a head at 0x08D74FD0 means
// two shared temporaries need their reference counts dropped. v0 = the last call's.

// 0x212 (0x08A641F4, a0 = object, a1 = pointer to the source object, a2, a3): 0x08A615D4 / 0x08A61BC0 set the object up
// from sp, the source's virtual +0xD0 runs with the temporary at sp+4, and 0x08A63F1C runs; when the object's +0x50 is
// 1 the two teardown calls follow. v0 = the temporary's destroy.

// 0x212 (0x08B0E6B0, a0 = object): under the 0x08B34888 lock on this+4, +0xEC / +0x104 / +0x108 are cleared and the list
// at +0xFC is walked (each node's object runs its virtual +8 and +0x104 counts the nodes); an empty list runs the
// object's own virtual +0x24 with the byte at +0x68 cleared instead and keeps that byte. When it was set the work goes
// on in 0x08B0DEB0(this).

// 0x212 (0x08B327AC, a0 = object, a1 = a kind): a repeat of the kind recorded at 0x08D69168 answers 1 at once; otherwise
// 0x08B324CC runs and kind 0 takes 0x08B2DBF0 with the word at 0x08CE0C80, kind 1 / 2 ask 0x08B322CC / 0x08B3265C about
// the object (0 answers 0), anything else (and a positive answer) runs 0x08B2DC70, raises 0x08CE0C80 to the signed
// maximum with 0xDE as 0x08B2DBF0's argument and records the kind. v0 = 1 or 0.

// 0x212 (0x08B895E0) and 0x212 (0x08C0DBBC): the 0x20-byte element twin of 0x08C122C8.

// 0x216 (0x089C1368, a3 = pointer to a source): a temporary at sp+8 comes from 0x089BEE4C, the source's virtual +0xC
// fills sp+4 with an object of its own, 0x089C12F4 turns that into the target, the head at sp+4 drops its count and the
// temporary at sp+8 is destroyed. v0 = the last destroy's.
void func_089C1368(Runtime &rt, AllegrexContext &ctx) {
    const u32 source = ctx.gpr[7];
    GuestFrame frame(ctx, 0x30u);
    call(rt, ctx, 0x089BEE4Cu, {frame.at(8u)});
    const u32 first = word(rt, frame.at(8u));
    if (first == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA5EB4u});
    const u32 object = word(rt, source);  // read after the first assert, as the original does
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA5E6Cu});
    call_indirect(rt, ctx, word(rt, word(rt, object) + 0xCu), {frame.at(4u), object});
    call(rt, ctx, 0x089C12F4u, {first, frame.at(4u)});
    // The release is written out: a1 (-1 set before the branch, sp from the `bgtz` delay slot) is still live at the
    // final destroy on the two paths that skip the free.
    const u32 data = word(rt, frame.at(4u));
    const u32 storage = data - 0xCu;
    if (storage == 0x08D74FD0u) {
        call(rt, ctx, 0x08A5B9ECu, {frame.at(8u), 0xFFFFFFFFu});
    } else if (static_cast<s32>(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) > 0) {
        call(rt, ctx, 0x08A5B9ECu, {frame.at(8u), frame.at(0u)});
    } else {
        call(rt, ctx, 0x08B8542Cu, {storage, frame.at(0u)});
        call(rt, ctx, 0x08A5B9ECu, {frame.at(8u)});
    }
}
// func_089C1368 with other constants:
void func_08A89F5C(Runtime &rt, AllegrexContext &ctx) {
    const u32 source = ctx.gpr[7];
    GuestFrame frame(ctx, 0x30u);
    call(rt, ctx, 0x08A89AA0u, {frame.at(8u)});
    const u32 first = word(rt, frame.at(8u));
    if (first == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB1B60u});
    const u32 object = word(rt, source);  // read after the first assert, as the original does
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB1AD4u});
    call_indirect(rt, ctx, word(rt, word(rt, object) + 0xCu), {frame.at(4u), object});
    call(rt, ctx, 0x08A89F54u, {first, frame.at(4u)});
    // The release is written out: a1 (-1 set before the branch, sp from the `bgtz` delay slot) is still live at the
    // final destroy on the two paths that skip the free.
    const u32 data = word(rt, frame.at(4u));
    const u32 storage = data - 0xCu;
    if (storage == 0x08D74FD0u) {
        call(rt, ctx, 0x08A5B9ECu, {frame.at(8u), 0xFFFFFFFFu});
    } else if (static_cast<s32>(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) > 0) {
        call(rt, ctx, 0x08A5B9ECu, {frame.at(8u), frame.at(0u)});
    } else {
        call(rt, ctx, 0x08B8542Cu, {storage, frame.at(0u)});
        call(rt, ctx, 0x08A5B9ECu, {frame.at(8u)});
    }
}

// 0x216 (0x08C49A28, a0 = container with an end pointer at +4, a1 = destination, a2 = source): copies the whole range
// [a2, word(a0+4)) in 240-byte elements (each as fifteen 4-word chunks), appends through 0x08C47014 and shrinks the
// container's size by the copied byte count with the low four bits cleared. The count is the asm's `mult`/`mflo` by
// 0xEEEEEEEF (the low product), so a signed `> 0` test decides. v0 = a1.

// 0x220 (0x088692E8, a0 = object): sets a 0x1000-byte allocation up around the object's +0x74 / +0x1B0 halves through
// the 0x0886xxxx helpers and goes on in 0x08869D58 with +0x1B0.

// 0x220 (0x08936DF4, a0 = object): stores the vtable 0x08CC67B8 and runs the virtual +4 of the 44 pointers at +0x8C and
// at +0x13C (four bytes apart, the first one before the count), then of +0x1EC and +0x1F0; 0x08938FCC runs on +0x2D0
// and the work goes on in it with +0x1F4.

// 0x220 (0x08A90B18, a0 = object): stores the vtable 0x08CB6C98 at +0, runs 0x08A90888, destroys the member at +0x30
// and releases the two vectors at +0x24 and +0x18 (0x08C2AE8C / 0x08A5BC54), then the member at +0x14 when it is not
// null (0x08A5B930) and goes on in 0x08A780B0(object). v0 = its answer.

// 0x224 (0x0899796C, a0 = object): stores the two vtables (0x08CCBE20 at +0, 0x08CCC078 at +0x38), destroys the two
// members at +0x184 and +0x180 (0x08A5B9EC), releases the two 0xC-byte vectors at this+0x164 and this+0x158 in that
// order (0x08BF0F4C / 0x08A5BC54), the member at +0x154 when it is not null, and goes on in 0x08994D78(object).

// The shared body of 0x08B6518C / 0x08B6526C (a0 = object): vtable 0x08CDC170 at +0, the word at +4 from a boolean, the
// byte at +0xC from a boolean that only counts with a non-null pointer, +0x10 / +0x14 zero, the word at +0x18 from the
// pointer (0x08B64CC0() when it is null) and two 0x100-byte zeroed buffers at +0x1D and +0x11D (0x08B36018) with the
// bytes at +0x1C / +0x21D cleared. v0 = the last memset's answer.
void init_two_buffers(Runtime &rt, AllegrexContext &ctx, bool word_at_four, u32 pointer, bool flagged, u32 inherited) {
    const u32 self = ctx.gpr[4];
    put(rt, self, 0x08CDC170u);
    put(rt, self + 4u, word_at_four ? 1u : 0u);
    put8(rt, self + 0xCu, (pointer != 0u && flagged) ? 1u : 0u);
    put(rt, self + 0x10u, 0u);
    put(rt, self + 0x14u, 0u);
    put(rt, self + 0x18u, pointer != 0u ? pointer : call(rt, ctx, 0x08B64CC0u, {self, inherited}));
    call(rt, ctx, 0x08B36018u, {self + 0x1Du, 0u, 0x100u});
    put8(rt, self + 0x1Cu, 0u);
    call(rt, ctx, 0x08B36018u, {self + 0x11Du, 0u, 0x100u});
    put8(rt, self + 0x21Du, 0u);
}
// 0x224 (0x08B6518C, a0 = object, a1, a2 = the pointer, a3 = a flag byte, t0 = a boolean): the pointer is a2 and the
// flag a3's byte.
// 0x224 (0x08B6526C, a0 = object, a1 = the pointer, a2 = a flag byte, a3 = a boolean): a copy of 0x08B6518C whose
// arguments are all one register lower.

// 0x228 (0x08B04C78, a0 = object with an element array at +0x44, a1 = an index record with a halfword at +0xEC, a2, a3):
// a negative index answers the word at +0x44 unchanged. Otherwise the entry at word(object+0x44) + 8 * halfword(a1+0xEC)
// is walked: each one with a negative halfword at +2 goes through 0x08B046C0(object, a1, entry, a2) first, a negative
// halfword at +6 ends the walk and otherwise the next entry is word(object+0x44) + 8 * it. The frame's words at +0 ...
// +0x3C are four copies of (the word already at sp+0x10, this+0x44, the entry, 0) - the original reads that slot before
// writing it, and the copies are dead but written, so they are kept. v0 = the word at +0x44, or the halfword at +6.

// 0x232 (0x08AFAF44, a0 = object, a1..a3 / t0..t2 as given): the object's virtual +0x14 runs first, then +0x28 is t1
// (cleared when it is below 2), +0xC is t0, t2 goes to the outgoing argument slot at sp and 0x08B52B70(this+0x2C, a1, a2,
// a3, t0, t1, 0, 0) prepares the object. A non-zero answer stores a1 at +4 and a2 at +8 and runs the virtual +0x34 with
// (this, 0, 0, a1, a2). v0 = 1 when it prepared, else 0.

} // namespace
} // namespace new_batch_main_189_p16
} // namespace gt::game

#define NEW189(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_189_p16::name, gt::ReturnKind::kind)
NEW189(0x089C1368u, func_089C1368, Word);
NEW189(0x08A89F5Cu, func_08A89F5C, Word);
