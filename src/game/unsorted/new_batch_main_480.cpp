// ---- from main-session batch 466 (draft cdf64585a24e4b5731a9f2fe0cbb6524dc3bba9b) ----
// New batch, main session 466: two functions drafted by hand from `tools.disasm` as structured C (no emitter bodies),
// re-drafted from the drafts the gate had rejected. Not verified by the differential gate yet (draft-only pass;
// Claude runs the gate).
//
//  0x0881FEF4  walks the scene behind an object and fills an output block: a 16-byte value through the object's
//              vtable, a 0x3C-byte parse, two lookups through the block's +4 / +8 words, then per element an
//              identifier pair and a float into 0x0881FB28; every smart pointer on the frame is released at the end.
//              The mode test is `slti a1, a1, 5; bnez`: below 5 the function returns before touching its block. The
//              previous draft had that test inverted, ran the body for a negative mode and dereferenced the block —
//              the fault ("Guest memory access outside PSP RAM at 0x00000005") the gate reported.
//  0x0894FE10  the two normalised per-car ratios and the 0..2 gain of one car, into four output pointers.
//              The first gain curve (the record at table +0x10 / +0xC / +0x14) is taken when `ratio * limit <= 0`,
//              not when it is positive: the previous draft had the two curve blocks swapped, so it stored the wrong
//              curve's value at car+0x564 — the RAM mismatch ("original 9E, decompiled 00") the gate reported.
//
// Not written: 0x08C67F3C (with its twin 0x08C66844, 306 instructions each), which three drafting passes have now left
// recompiled. It is libstdc++'s formatted-output path: four data-dependent stack buffers (`subu sp, sp, v0`, whose
// sizes come from the precision argument, a length 0x08B64C80 answers and the field width), a sink object at [a2+0x6C]
// whose state byte +0x1C (0, 1, 2) drives the entry branches, virtual calls through the objects at [a1] and [a2], and a
// {word, byte} pair answered in v0/v1 (ReturnKind::DoubleWord, the byte read back out of a 4-byte frame slot). The
// synthetic arena gives it no live sink — the vtable words it calls are garbage, so the *original* faults and every
// case is "not comparable" — so a guessed body could never be verified; it needs a captured stream object as input.
#include "gt/fpu.hpp"
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_466 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call: afterwards v0 / v1 / f0 hold the callee's, as after the `jal` (v1 and f0 are compared too).
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.gpr[5] = result.a1;  // a caller-saved register a later call may read, as the original leaves it
    ctx.fpr[0] = result.f0;
    return result.v0;
}
// --- 0x0881FEF4 ---------------------------------------------------------------------------------------------------
// a1 = a mode, a2 = the output block (a pointer at +0 and four slots at +4 / +8 / +0xC / +0x10 to fill).
//
// Evidence, from the asm: `slti a1, a1, 5; bnez` returns for every mode below 5. The word at *(a2) is asserted and
// asked through vtable +0xC for a 16-byte value (a0 = sp + 0x18), which 0x08B88F44 converts and 0x08B10204 parses
// into the 0x3C-byte block at sp + 0x90; that block is copied to sp + 0x48. A non-zero first word takes
// 0x08A40C14(sp + 0x1C, 0x08CF6ED8); a zero one builds a fresh list through 0x08A32A94 / 0x08A32350 (its data word
// sp + 0x68 and its size word sp + 0x58, the data released by 0x08B35254) and 0x08A40C24(sp + 0x1C, list + 0x14).
// The block's +4 and +8 words are then looked up (0x08A76ABC) and read through the object's +0x70 virtual
// (0x08A40CF8, 0x08A41258 for the first, 0x08A5BAD8 for the second). The element count from 0x08A40BF8 goes to
// 0x0881FAF8 with the block at +0x34. Per element: 0x08A41258(list, index) -> 0x08A5BAD8 -> 0x08A419E0, then the two
// argument slots name fields of it through its +0x9C virtual; the first field's text becomes a 64-bit number
// (0x08930170) and the second's +0x54 virtual a float, and 0x0881FB28(index, &{number, float, index}) keeps them.
// Every holder is released last: 0x08A5B9EC for a slot, and for the reference-counted ones 0x08B60804 decides (a
// count; 0 or less releases) before 0x08B8542C. The frame words at sp + 1 / +2 / +0 are the second argument of those
// releases (each release gets the address of the byte it writes).

// --- 0x0894FE10 ---------------------------------------------------------------------------------------------------
// a0 = the object (word +8 is the car data, word +0xC the state block), a1 = float* ratio, a2 = byte* flag,
// a3 = float* span (kept on the frame at sp + 0), t0 = float* other, f12 = an input scale.
//
// Evidence, from the asm: the sum of the four +0x54 values 0x08955300(a0, i) is `f20`; when it is zero, or when the
// car's +0x6C4 scale does not exceed 2.777 (0x4031C71D), the function stores 0.0 through a1, a zero byte through a2,
// car+0x520 through t0, 1.0 at car+0x564 and returns 0. Otherwise 0x0894268C(record, i, byte 0xE9 of slot i) sums
// `f24`, 0x0895BB08(a0) decides whether the +0x51C angle moves by the input times table +4 or +8, 0x08B49F68 gives
// its sine (half the angle, 0x3F00), and the two ratios are `f21` = scale * sine / record[0] and `f20` = f24 /
// (scale * 4). `f20` goes through a3, the +0x520 value through t0, and a saturation in either direction sets the
// flag byte, writes twice the 0x08B4A430 angle through t0 and, when enabled, replaces `f21` by ±`f20`. The gain comes
// from two three-word curve records in the table at 0x08CF2F54: when `f21 * car+0x6F8 <= 0` from the record at
// +0x10 / mode +0xC / +0x14 on |scale * car+0x6F8 * 4 / f24|, otherwise from the record at +0x1C / +0x18 / +0x20 on
// |scale * (car+0x6F8 - f21) * 4 / f24| when f21 lies between 0 and car+0x6F8; otherwise the linear gain
// `car+0x6F8 / f21`, scaled by the curve between table +0x28 and +0x2C (squared when table+0x24 is 2) and by
// 1 - f21. `f21` goes through a1 and the gain to car+0x564 before 0x0895B8C4(a0, *a1); the result is 1 (or 0 on the
// early path).

} // namespace
} // namespace new_batch_main_466
} // namespace gt::game

#define MAIN466(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_466::name, gt::ReturnKind::kind)

// ---- from main-session batch 468 (draft 8191f197055a891c590cd1c43100f36002c498de) ----
// Main-session batch 468: functions whose earlier drafts mismatched the differential gate. Written by hand as
// structured C from `tools/disasm` (m2c / Ghidra pseudocode as reading aids only). Draft, unverified here: the
// writer does not run the gate. Every body keeps the original's call order, the value a `jal` delay slot stores
// (it happens BEFORE the call), every argument register a callee reads, and v0 / v1 as the asm leaves them on
// every exit path. Callee-saved registers are set only where the asm sets them and the caller's values come back.
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_468 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call: v0 / v1 / f0 of the callee are what the next instruction sees.
GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

// s0-s7, fp and ra are callee-saved: the body sets them where the asm sets them, the caller's values come back.
class SavedRegisters {
public:
    explicit SavedRegisters(AllegrexContext &ctx) : ctx_(ctx) {
        for (unsigned i = 0u; i < 8u; ++i) saved_[i] = ctx.gpr[16u + i];
        fp_ = ctx.gpr[30];
        ra_ = ctx.gpr[31];
    }
    ~SavedRegisters() {
        for (unsigned i = 0u; i < 8u; ++i) ctx_.gpr[16u + i] = saved_[i];
        ctx_.gpr[30] = fp_;
        ctx_.gpr[31] = ra_;
    }
    SavedRegisters(const SavedRegisters &) = delete;
    SavedRegisters &operator=(const SavedRegisters &) = delete;

private:
    AllegrexContext &ctx_;
    u32 saved_[8];
    u32 fp_;
    u32 ra_;
};

// 0x088C7948 (a0 unused, a1 = four 16-byte vertices, a2 = a flag masked to a byte): the second vertex variant is
// taken when the low byte of a2 is set, and the alpha is the frame's 0x18 value scaled by 1/8 under 8.0.

// 0x088C9918 (a0 unused, a1 = four 16-byte vertices, a2 = the variant flag): the same submission with the alpha
// scaled by 1/12 under 12.0 and the second variant taken when a2 is zero.

} // namespace
} // namespace new_batch_main_468
} // namespace gt::game

#define MAIN468(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_468::name, gt::ReturnKind::kind)

// ---- from main-session batch 470 (draft 6b9b23d21bb29bbe19d565b5b813ffaa27f20d47) ----
// New batch 470 (main session): two functions an earlier draft mismatched the original on
// (0x089FA8B4 faulted on a missing array holder, 0x088F7D54 returned a stale v0), rewritten from
// `tools.disasm`. Unverified until the differential gate runs.
//
// Every call passes the argument registers the original sets before the jal; a jal's delay slot runs
// before the callee (a store there is overwritten by the callee, not after it); v0 is set where the
// original sets it and left alone elsewhere, so every exit returns what the asm returns; frames the
// callees read are reproduced (GuestFrame), the dead stack is not.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "gt/vfpu.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_470 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call; afterwards v0 holds its result, as after the original's jal (a callee that never
// writes v0 leaves it what it was called with, and call_guest does the same).
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// --- 0x089FA8B4 ---

// --- 0x088F7D54 ---

} // namespace
} // namespace new_batch_main_470
} // namespace gt::game

#define MAIN470(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_470::name, gt::ReturnKind::kind)

// ---- from main-session batch 471 (draft 84443d2c06784c553b07aeb25370e2a855ac58fc) ----
// New batch, main session 471: two functions drafted from `tools.disasm`, each replacing an earlier draft that never
// passed the gate.
//
//  - 0x08B7E8D8 (tzset): the TZ string parser. Sketched only in comments by main batch 131, never written. It reads the
//    string through 0x08B807B8, caches a copy, and parses "STD<offset>[DST[<offset>]][,rule[,rule]]" where a rule is
//    "Mm.w.d[/time]", "Jn[/time]" or "n[/time]".
//  - 0x08B907F8 (constructor): re-drafted from the new_batch_main_53.cpp draft the gate rejected (RAM at self+0x8E and
//    +0x4626 differed, 818 bytes in all: the draft's `for (offset = 0x7C; offset <= 0x98; offset += 4)` loop cleared
//    +0x8C after it had been set to 0x00020000, and it wrote 80.0f where the asm's `lui $at, 0x4250` is 52.0f).
//
// Both leave v0 as the original does on every exit, including the exits whose delay-slot load overwrites it (a `blez`
// followed by `lw v0, 0xC($sp)`) and the empty lock/unlock stubs at 0x08B7E8C8 / 0x08B7E8D0, which never write v0.
// Neither is verified: the differential gate runs after this draft.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_471 {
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

// ---- 0x08B7E8D8: tzset ----------------------------------------------------------------------------------------------
//
// a0 is the tag 0x08B35DAC allocates the cached string with. The whole parse happens under the (empty) lock
// 0x08B7E8C8 / unlock 0x08B7E8D0 pair, which write nothing — so every path that ends in the unlock returns whatever v0
// held when the unlock was issued: the `lui` at 0x08B7EDB8 (0x08D70000) when there is no string, the `addiu` making
// 0x08CE1238 when the destination name fails to scan, and the comparison result on the normal path.

// ---- 0x08B907F8: constructor of a 0x46A8-byte object ---------------------------------------------------------------
//
// 0x08AD023C builds the base, then the two vtables (+0 and +0x64), the fixed words at +0x68..+0x8C, one member
// construction per sub-object, and the scalars between them. The two 0x1C38-byte units at +0x608 are built in a loop,
// four 8-byte records at +0x3FEC and four slot tables at +0x4260 clear in loops. The GCC 4.0.4 build keeps the
// uninitialised fields of the arithmetic structs at +0x3FEC/+0x4260 cleared with a fixed-step loop (`addiu`, `sw`,
// `bne`, delay `addiu`): four iterations there, and the two no-op `addiu` countdown loops after them touch nothing.

} // namespace
} // namespace new_batch_main_471
} // namespace gt::game

#define NEW_MAIN471(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_471::name, gt::ReturnKind::kind)

// ---- from main-session batch 473 (draft 3d7a92aec830528da4548d806dcd28bbc78074c3) ----
// Batch 473 (main session): two script-native functions of the Adhoc bridge, structured C from tools.disasm.
// Both are the same body compiled with different constants (descriptor table offsets, argument count, output slot and
// frame size), so the body is written once and parameterised; the two wrappers at the bottom are the originals.
//
// What the body does, from the asm (all offsets are the 0x08C5E4B0 variant's):
//  * It reserves a slot from the script engine (0x08B5C2B0 on the 0x08D77478 table), looks the slot up in the member
//    table at object+0x6C (else 0x08B5A9FC, which throws), reads the entry's descriptor (entry+8) and copies
//    `count` words of it (descriptor+0x48 / descriptor+0x94) into the frame.
//  * 0x08C5C4B4 (a 495-instruction parser, not decompiled yet) gets the two argument pairs (a1/a2), the object, the
//    error-flag word (t0) and the copied table, and returns a pair (v0, v1) plus an index at the frame word a3 points
//    to. The frame slots it writes through a1/a2 are re-stored with the results, as the original does.
//  * The pair is reduced to two "characters" (0xFFFFFFFF = none): if the flag word is zero and both are in the wrong
//    state, the text at table+4*index is walked against the streams (descriptor+0x2C / descriptor+0x64 is copied into
//    the frame again first); otherwise the pair is used directly.
//  * The tail reads one more character from each stream and sets bit 1 of the flag word when the two disagree about
//    being spent, then returns the value pair in v0/v1.
//
// Branches no input reaches: the original's second text walk (0x08C5E8F0-0x08C5EA08) only runs when the second
// strlen of the same text is larger than the first one, i.e. when a callee of the character read in between changed
// the text. It is kept here (it is two stream reads, a matching loop and the stream's scroll/consume operations).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_473 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    return result.v0;
}

struct NativeShape {
    u32 frame_size;    // the original's `addiu $sp, $sp, -N`
    u32 first_table;   // descriptor offset of the copy taken before 0x08C5C4B4
    u32 second_table;  // descriptor offset of the copy taken before the text walk
    u32 count;         // words in both copies (also the parser's argument count, t1)
    u32 output_slot;   // word index in the caller's output array (t1) that receives the parser's index
};

} // namespace

} // namespace new_batch_main_473
} // namespace gt::game

#define MAIN473(address, name) GT_DECOMP(address, gt::game::new_batch_main_473::name, gt::ReturnKind::DoubleWord)

// ---- from main-session batch 476 (draft 7b7ff57be26dfb55505faa64da0850b73228d4f3) ----
// New batch, main session 476: a function drafted before that mismatched the original in the synthetic gate (the four words it
// writes to its second argument differed in their top byte only: the draft's final value was built by a different sequence of
// operations). Written by hand from `tools/disasm`, structured C. Drafted unverified: run the four audits (frame_audit,
// literal_check, sp_loads, arg_reads) and the gate before registering.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_476 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

// The two words the object's vector helpers hand back in $v0 / $v1: an operand pair — a scalar (or a pointer to one) in `first`
// and the vector the helper applies it to in `second` — which the caller parks in its frame and passes on by address.
struct Pair {
    u32 first;
    u32 second;
};

// A guest call that leaves the callee's v0 / v1 / f0 in the registers like the original: the helpers below write only some of
// these, and a callee that sets no v0 hands the previous one on (call_guest starts it with the caller's).
GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                      std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
Pair pair_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
               std::initializer_list<float> floats = {}) {
    const GuestResult result = call_keep(rt, ctx, target, arguments, floats);
    return {result.v0, result.v1};
}
// 0x08AFED50 (a0 = object, a1 = quaternion output, a2 = vec3 output, f12 = an angle): nothing when the float at +0x60 of the
// object's +0xD8 member is zero (v0 = that member). Otherwise the vec3 out receives vec3(a0 + 0x20) + angle * vec3(a0 + 0x38) and
// the quaternion goes through four stages: each one scales the vec4 {a0[0x50..0x58], 0} by 0.5 and multiplies it into the quaternion
// of the previous stage, adds angle/2 (the full angle at the third) times that to `a0` read as a quaternion, normalizes, builds the
// matrix pair (0x08AFE3F8, then 0x08C45E2C with a0 + 0x44) and puts the first three floats of the product back into the vec4; the
// weights 1, 2, 2, 1 and the angle/6 confirm the four stages as the slopes of a fourth-order step. a1 receives the normalized sum.
// Branches: none after the first test; the early return leaves v0 = the +0xD8 member.

} // namespace
} // namespace new_batch_main_476
} // namespace gt::game

#define NEW_MAIN476(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_476::name, gt::ReturnKind::kind)

