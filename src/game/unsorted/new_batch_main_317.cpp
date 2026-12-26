// ---- from main-session batch 302 (draft 253cebfa6061d9fc7469f18ccfaeb12bb511db7d) ----
// New batch main-302 (draft, unverified): two functions whose sizes kept them out of earlier drafts.
// 0x08C48488 is the 0xF0-byte-element vector insert (the same algorithm as func_08C0A8A0, hot_batch_102, with a bigger
// element and its own copy/allocate/destroy helpers); 0x08AF6474 is the bytecode interpreter that runs on the tables of
// a0, with a 178-entry jump table at 0x08C92764 (57 real entries, the rest are the no-op handler).
// Written by hand from `tools.disasm` as structured C. A `jal`'s delay slot runs before the callee; callee-saved s0-s7 are
// put back; v0 ends as the asm leaves it on every exit. Input shapes for the synthetic generator: /tmp/claude-1000/shapes_main302.txt.
#include "gt/fpu.hpp"
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>
#include <limits>

namespace gt::game {
namespace new_batch_main_302 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;
using u16 = std::uint16_t;
using s16 = std::int16_t;

// A guest call with the argument registers set like the original sets them before the jal (a0-a3, t0-t3 in order).
u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// s0-s7 are callee-saved: the caller's values come back.
class SavedRegisters {
public:
    explicit SavedRegisters(AllegrexContext &ctx) : ctx_(ctx) {
        for (unsigned i = 0u; i < 8u; ++i) saved_[i] = ctx.gpr[16u + i];
    }
    ~SavedRegisters() {
        for (unsigned i = 0u; i < 8u; ++i) ctx_.gpr[16u + i] = saved_[i];
    }
    SavedRegisters(const SavedRegisters &) = delete;
    SavedRegisters &operator=(const SavedRegisters &) = delete;

private:
    AllegrexContext &ctx_;
    u32 saved_[8];
};

// 0x08C48488 (vector = a0, position = a1, value = a2): insert a copy of *value before `position` in a vector of 0xF0-byte
// elements. Room left: the last element is copied into the new end slot, finish moves up one element, the value is copied to
// a stack temporary, the tail [position, last) is moved up one element and the temporary is copied into position; v0 = the
// word at +0xE0 of the temporary (the copy loop's last load). No room: the length is (finish - begin) / 0xF0 (a size of
// 0x01111111 reports through 0x08B5ADDC(0x08CB4AD4)); the new capacity is 1 element, twice the size, or the maximum when it
// overflows; 0x08B35DA0 allocates capacity * 0xF0 bytes, 0x08C481C8 copies the head [begin, position) (its result is where
// the value is copied), then the tail [position, old finish) behind it; the old range is walked with 0x08C47014 (an empty
// 0xF0-stride destructor loop), the old storage is released with 0x08B35254 when it exists, and the vector becomes
// (new block, new finish, new block + capacity bytes); v0 = the new end of storage.
//
// Branches the routes may not take (read against the asm by hand): the empty-vector path (finish == 0 with finish != end of
// storage, which stores finish = 0xF0 without copying a last element), both in-place copies when finish == 0, the length
// error and the capacity-overflow path, the zero-capacity path, the in-place insert with a non-empty tail, and the destroy
// walk of a non-empty old range.

// ---------------------------------------------------------------------------------------------------------------
// 0x08AF6474 (vm = a0, code offset = a1, object = a2): a stack bytecode interpreter.
//
// vm + 0x00 = code base (the code pointer is base + offset), vm + 0x04 / + 0x08 = the two global word tables (a 15-bit
// index with bit 15 selecting the table). a2 is an optional object for the two call opcodes. The data stack lives in
// [sp + 0x10, sp + 0x410); s1 (stack) starts at sp + 0x14, s4 (frame base) and s7 (stack low bound) at sp + 0x10. At most
// 10000 instructions run. Opcode bytes outside [0x10, 0xC1] and the 121 reserved jump-table slots are a one-byte nop.
//
// Operands: 0x10/0x13 use a sign-extended 16-bit local index (high byte first at ip+2); 0x11/0x12/0x14 and the call
// opcodes use little-endian 16/32-bit fields (low byte first at ip+1). Stack pushes store at the new s1 (s1 += 4 first);
// binary operators read s1-4 and s1 and leave the result at s1-4, popping by 4.
//
// The exits and their v0: the instruction budget leaves v0 = (s1 < s7); an underflow leaves v0 = sp + 0x410; an overflow
// leaves v0 = 0; the return opcode at its outermost frame leaves v0 = its jump-table entry (0x08C927B0).
// The opcode bytes are indices into the dispatch table at 0x08C92764 (opcode - 0x10 selects the entry); the names say
// what the handler does, decoded from its instructions.
enum Opcode : u32 {
    kPushLocal = 0x10u,
    kPushImmediate = 0x11u,
    kPushTable = 0x12u,
    kPopLocal = 0x13u,
    kPopTable = 0x14u,
    kReserve = 0x20u,
    kPushFrameBase = 0x21u,
    kCall = 0x22u,
    kReturn = 0x23u,
    kJumpAbsolute = 0x24u,
    kJumpRelative = 0x25u,
    kJumpZero = 0x26u,
    kJumpNonZero = 0x27u,
    kPop = 0x28u,
    kAdd = 0x30u,
    kSub = 0x31u,
    kMul = 0x32u,
    kDiv = 0x33u,
    kMod = 0x34u,
    kLess = 0x35u,
    kLessEqual = 0x36u,
    kGreater = 0x37u,
    kGreaterEqual = 0x38u,
    kEqual = 0x39u,
    kNotEqual = 0x3Au,
    kNegate = 0x3Bu,
    kIntToFloat = 0x3Cu,
    kAnd = 0x40u,
    kOr = 0x41u,
    kXor = 0x42u,
    kShiftLeft = 0x44u,
    kShiftRight = 0x45u,
    kBitwiseNot = 0x46u,
    kFloatAdd = 0x80u,
    kFloatSub = 0x81u,
    kFloatMul = 0x82u,
    kFloatDiv = 0x83u,
    kFloatMod = 0x84u,
    kFloatLess = 0x85u,
    kFloatLessEqual = 0x86u,
    kFloatGreater = 0x87u,
    kFloatGreaterEqual = 0x88u,
    kFloatEqual = 0x89u,
    kFloatNotEqual = 0x8Au,
    kFloatNegate = 0x8Bu,
    kFloatToInt = 0x8Cu,
    kRandom = 0xA0u,
    kSin = 0xA1u,
    kCos = 0xA2u,
    kTan = 0xA3u,
    kSqrt = 0xA4u,
    kHalfCosine = 0xA5u,
    kPow = 0xB0u,
    kAtan2 = 0xB1u,
    kFraction = 0xB2u,
    kCallWord = 0xC0u,
    kCallFloat = 0xC1u,
};

} // namespace
} // namespace new_batch_main_302
} // namespace gt::game

#define NEW302(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_302::name, gt::ReturnKind::kind)

// ---- from main-session batch 303 (draft d35a55a2a4d506e9c0b05cbfe8f239d62ea7ae12) ----
// New batch main-303 (draft, unverified): two large functions (541 and 554 instructions) the earlier synthetic runs had no
// useful inputs for — main-146 left 0x088AFBA4 recompiled as "500+ instructions". Written by hand from `tools.disasm` as
// structured C. A `jal`'s delay slot runs before the callee and every value the asm stores in one is stored here first;
// callee-saved s0-s7/fp are put back at the end; `v0` ends as the asm leaves it (a status code for 0x088AFBA4).
// Input shapes for the synthetic generator (one line per address): /tmp/claude-1000/shapes_main303.txt.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_303 {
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
// s0-s7 and fp are callee-saved: the caller's values come back when the body ends.
class SavedRegisters {
public:
    explicit SavedRegisters(AllegrexContext &ctx) : ctx_(ctx) {
        for (unsigned i = 0u; i < 8u; ++i) saved_[i] = ctx.gpr[16u + i];
        saved_fp_ = ctx.gpr[30u];
    }
    ~SavedRegisters() {
        for (unsigned i = 0u; i < 8u; ++i) ctx_.gpr[16u + i] = saved_[i];
        ctx_.gpr[30u] = saved_fp_;
    }
    SavedRegisters(const SavedRegisters &) = delete;
    SavedRegisters &operator=(const SavedRegisters &) = delete;

private:
    AllegrexContext &ctx_;
    u32 saved_[8];
    u32 saved_fp_;
};

// 0x088AFBA4 (a0 = object): three phases of virtual calls on the interface at +0x38 — each one reloads the interface, which a
// callee may replace. The status code ends in a0 (and v0): 1 ok, 2 the holder at +8 is busy, 3/4 a build step failed.
// The interface words the phases read are the vtable slots +0x14..+0x2C; the container at +0x48 gets four handles at +0x1C,
// +0x20, +0x24, +0x28 and +8, +0xC, +0x10, +0x14.

// 0x0888DD84 (a0 = owner, a1 = the course object the lookups take, a2 = u16 entry ids, a3 = count): for every id, snapshot
// the entry record into the frame, fix up that entry's tables, then run the per-entry checks; a second pass hands one
// descriptor per id to the list at +0x18. v0 is the list's answer of the last id (the asm leaves it), or the scene word / 0
// on the two early exits.
} // namespace
} // namespace new_batch_main_303
} // namespace gt::game

// ---- from main-session batch 305 (draft 2f561776764e8155436d90dc6a5ab8579887dbdb) ----
// New batch main 305 (two 563-instruction functions the gate could not run with useful inputs). Drafts written by hand
// from `tools.disasm`; the caller verifies. Structured C: named locals, `G[n]` only at the call boundary.
//
// Two traps read from the asm rather than copied: a delay slot runs before the call/branch it belongs to, and a
// branch-likely (`beql`, `bnel`, `bc1fl`) executes its delay slot only when the branch is taken — that is why the
// guards below look inverted against the asm's fall-through. `v0` is set on every exit path the asm exits on.
// The functions keep their float/callee-saved state in C++ locals; the guest-visible callee-saved registers are
// therefore left exactly as they entered, which is what the original's prologue saves and epilogue restores.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <algorithm>
#include <bit>
#include <cstdint>
#include <initializer_list>
#include <limits>

namespace gt::game {
namespace new_batch_main_305 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}
// ---------------------------------------------------------------------------------------------------------------------
// 0x088F4C70 (a0 = car object, a1 = car parameter/physics object, a2 = race/world object, a3 = car draw link).
//
// Writes the wheel/detail display-list packet of one car: it reads the car's +8 display list (a word-offset cursor at
// +0x404, each entry advancing it by the halfword at entry+4), builds a 0x13-word packet per wheel whose +0xC value is
// below 3 and that faces the view, then a second packet from the world's car record. The car's +0x10 == 3 is the
// "already released" early return. Evidence: the identical packet-cursor sequence at 0x088F5090 and the callers'
// signature (0x088F553C tail-calls it with r4, r5, r6, t0).
// ---------------------------------------------------------------------------------------------------------------------

} // namespace
} // namespace new_batch_main_305
} // namespace gt::game

#define NEW305(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_305::name, gt::ReturnKind::kind)

// ---- from main-session batch 306 (draft ff6895b2c4e53728d9f1d6a10b2c3ef620d6afbe) ----
// Main-session batch 306: two large handler/initializer functions written by hand as structured C from
// `tools.disasm`. Draft only: no gate has verified them yet; every literal below is read from its own
// function's disassembly.
//
// 0x08964B48 is the callback 0x089645C4 (new_batch_main_52) registers with
// 0x08BE6154(holder, 0x08CA239C, 0, 0x08964B48): a0 unused, a1 = the method id (only 1 acts), a2 = the
// handler's argument block (its first word points at the object). For a method-1 call it walks the
// object's four colour components and hands them to 0x089FAFD4/0x089FB48C, or, when the object's
// `slot 0x78` answers non-zero, builds a four-pass table through 0x08B35840/0x08BE6028.
// 0x08911FAC is the (re)initializer of a large render/particle state object at a0: it copies the source
// object's (a2) transform values, keeps the six-float bounds of the source's element table, and sets up
// the state's sub-objects through 0x08911ED8/0x08911F48/0x08911D88.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_306 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;
using s8 = std::int8_t;

// A guest call; afterwards v0 holds its result, as after the original's `jal`.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// ---- 0x08964B48's shapes ----

// 0x08964B48 (a0 unused, a1 = method id, a2 = handler block): v0 = 1 unless a1 == 1.

// ---- 0x08911FAC's shapes ----

// 0x08911FAC (a0 = state object, a1 = owner/context, a2 = source object with a vtable).
// v0 is 0x08B3457C's answer on both exits.

} // namespace
} // namespace new_batch_main_306
} // namespace gt::game

#define MAIN306(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_306::name, gt::ReturnKind::kind)

// ---- from main-session batch 307 (draft e0cc8fc5ed284d9cfa5a3db18a4e4e7263f0fa43) ----
// New batch main 307: two large functions the synthetic gate could not run with useful inputs — a script command
// object's state machine, and the builder of the object's element list. Written from `tools.disasm`, structured C.
// The guest's smart-pointer and copy-on-write string bookkeeping (ll/sc count updates, dispose/destroy virtuals,
// `~basic_string`) is factored into the helpers below, so each case reads like the original's source would have.
//
// Branches: every case of the state machine and every path of the builder is written out (the gate ran neither
// function: the state machine calls through its vtable, which a synthetic case can only point at the arena).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_307 {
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

// ---- the counted blocks behind the engine's smart pointers ---------------------------------------------------------
// A counted object starts with vtable at +0, the strong count at +4 and the weak count at +8. The strong count is
// bumped with an `ll/sc` loop (a plain read-modify-write on one core); the last strong release disposes of the object
// through vtable slot 2 and then drops the weak count, whose last one destroys it through vtable slot 3. The loops
// leave v0 = 1 (the store's success flag), which callers read, so v0 is set here exactly where the original sets it.

// A vector of 16-byte elements (two smart pointers each), as func_08B904D8 / func_08B8F81C / func_08B8FE44 /
// func_08B90024 and func_08B35254 take it: begin at +0, end at +4, capacity at +8.

// ---- 0x08BE2F7C ----------------------------------------------------------------------------------------------------
// a0 = the script command object. One step of its state machine: the dispatch virtual runs first, then the word at +4
// picks the case. Every case looks the parameter named by the string at +0x54 up on the object at +0x40, stores the
// answer into the object's smart pointers (+0x70/+0x74, +0x78/+0x7C, +0x80/+0x84) and reports through vtable slot 3.
// The object's own smart pointer (+0x20/+0x24) is copied into a local for the duration of the step and released at
// the exit; v0 is the last call's answer, or the count flag the original's `ll/sc` loops leave.

// ---- 0x08863D8C ----------------------------------------------------------------------------------------------------
// a0 = the object, a1 = element count, a2/a3 and t0/t1 = the two halves of the range the elements come from. With
// the object's smart pointers at +0x4490..0x449C still empty: build the two holders from the range (func_08963418),
// reserve `count` elements, fill them one by one (func_08962AC0) and move the whole list (vector at +0x44A0, two
// holders at +0x44AC and +0x44B4) in place of the member's. v0 = the "already built" answer 1, else the last call's.

} // namespace
} // namespace new_batch_main_307
} // namespace gt::game

#define NEW307(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_307::name, gt::ReturnKind::kind)

// ---- from main-session batch 310 (draft 1e19d5dc5b9095554f9333f507e32a2a80837358) ----
// New batch (main session 310). `tools.disasm` drafts, structured C, no gate run yet (draft-only task).
//
// 0x08AE4BB0 is the SGX sequencer's SESQ message evaluator (`sgxseq.c`, the file name logged by its own default arm):
// a1 is the message object, a0 the interpreter context it hands to the handlers, a2 a nonzero flag. Its inline handler
// pointers sit at +0x34 / +0x38 of the object (not behind a vtable word), +0x48 is a word saved at entry and restored
// by three arms, +0x4C is cleared with it, +0x55 is the "unknown message" flag byte, and +0x10 is the object case 0xF9
// asks through +0x10 -> +8. The opcode comes from the object's fn_34 slot once it is >= 0xA0 (below that the object is
// expanded through fn_38 and re-asked); the table at 0x08C91574 maps opcodes 0xB0..0xFF to the arms below, the inner
// table 0x08C916B4 maps 0xE0..0xE8 to the arithmetic/bit operators.
//
// Every arm ends in the shared epilogue, which returns v1 (`addu v0, v1, zero`): 1 for "handled", 0 for "the handler took
// the message object over" (the arms that store +0x48/+0x4C). No arm falls through into another; the arms the table
// leaves out (0xB4..0xBF, 0xC4..0xCF, 0xD6..0xDF, 0xE9..0xEF, 0xFC..0xFD) run the "unknown SESQ message" arm.
//
// The reads of `func_08AE3DB4(self, default)` are in the order the calls run, not the order the delay slots write the
// saved registers: a `jal`'s delay slot runs before its callee, so the value moved into sN there is the *previous*
// call's result (the traps in docs/agents/decomp-workflow.md). Each evaluation's default is the a1 the arm sets.
//
// `tools.literal_check` reports the 37 arm labels (0xB1..0xFF): they are the handler table's own data at 0x08C91574, not
// an instruction operand of this function, so the tool cannot see them and they belong in its --allow list.
// `tools.sp_loads` / `tools.arg_reads` / `tools.frame_audit` are clean.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_310 {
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
// 0x08AE4BB0 (a0 = interpreter context, a1 = SESQ message object, a2 = flag): dispatch the object's message opcode.

// ----------------------------------------------------------------------------------------------------------------
// 0x08B7A3BC: qsort(base = a0, count = a1, size = a2, compare = a3) -- the Bentley & McIlroy qsort the PSP libc
// carries (insertion sort below 7 elements, median-of-three for 8..40, median-of-nine above 40, the partition with the
// pa/pb/pc/pd cursors, vecswap, then the smaller half recurses and the larger one loops). `swaptype` is SWAPINIT:
// 0 when base and size are 4-aligned and size == 4 (a bare word swap), 1 when both are 4-aligned and size is not 4
// (whole words), 2 otherwise (bytes).
//
// The function returns nothing (v0 is whatever the last comparator call left); the caller at hot_batch_88 ignores it,
// so it is registered Void. `swap_cnt` records that an element equal to the pivot was seen; a partition that saw none
// finishes with an insertion sort over the whole range instead of recursing (the `beqz s6` at 0x08B7A4E0).
//
// `tools.sp_loads` lists five `lw s0/s6, 0/4/8(sp)`: those slots are not saved callee-saved registers but the med3
// arguments spilled at 0x08B7A860 (pm - d) and 0x08B7A8A0 (pn - 2d) and the `base + size` copy at 0x08B7A4B0; the C
// keeps all three as locals, so the reloads have nothing to model. `tools.literal_check`, `tools.arg_reads` and
// `tools.frame_audit` are clean for this function.

} // namespace
} // namespace new_batch_main_310
} // namespace gt::game

#define MAIN310(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_310::name, gt::ReturnKind::kind)

