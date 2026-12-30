// ---- from main-session batch 229 (draft 3b9a182b09d3b5c7ff2bd81e972214c1019955e7) ----
// Main-session batch 229: hand-written structured C from `tools.disasm`.
// Draft only — nothing here is gate-verified yet; the input shapes live in /tmp/claude-1000/shapes_main229.txt.
// 0x0886D5A0's body comes from the main-64 draft (new_batch_main_64.cpp, `destroy_with_subobject`); fixed here: the
// sub-object word is read before the four 0x0886B600() calls (as the asm loads it), and the no-sub-object path keeps
// the last call's v0 instead of 0 (the original returns on its own there).
//
// Delay slots: `beql`/`bnel` (and every `bc1tl`) NULLIFY their delay slot when the branch is not taken, so the
// instruction there belongs to the taken path only; a plain `beq`/`bne`/`beqz`/`bnez`/`bltz`/`bgtz`/`blez` always
// executes it. 0x08B5FB4C's error flags (ios eofbit 2 / failbit 4) and 0x08ACD920's `s4 += 0x140` both ride on that
// distinction. A `jal`'s delay slot runs before the callee, and v0 of a call that sets nothing is what the caller
// passed to the previous one (the calls below go through `call_keep`, which stores v0 / v1 / f0 like the original).
//
// Left out on purpose (both statically linked SDK code, AGENTS.md § Target — game code first):
//   0x089B14F0  libstdc++ internals: an iterator-range vector copy followed by a map/tree insert built on
//               operator new (0x08B62344) and the tree rebalancing helpers 0x08BF9104 / 0x08BF99BC.
//   0x08C67BD8  the printf core: `alloca` on the argument list (ins/`subu sp, sp, v0`), `va_arg` walks and the
//               format dispatch through 0x08C5B850 / 0x08C59E34 / 0x08C5F858.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_229 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call; afterwards v0 / v1 / f0 hold what the callee left, as after the original's `jal`.
GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {},
                      std::initializer_list<float> float_arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, float_arguments);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    return call_keep(rt, ctx, target, arguments).v0;
}

[[nodiscard]] u32 byte_u(Runtime &rt, u32 address) { return rt.memory().load8(address); }
[[nodiscard]] s32 signed_byte(Runtime &rt, u32 address) { return static_cast<std::int8_t>(rt.memory().load8(address)); }
[[nodiscard]] s32 signed_half(Runtime &rt, u32 address) { return static_cast<std::int16_t>(rt.memory().load16(address)); }
// ---------------------------------------------------------------------------------------------------------------
// ---------------------------------------------------------------------------------------------------------------
// 0x08ACD920 (a0 = owner, a1 = state block): a submission/poll loop. Under the lock at state+0x80: byte +0xD4 clear
// (else return with the unlock's result) and word +0xCC picks the path — 0 runs the platform::mpeg_get_atrac_au dispatch and its
// 0x08ACCD54 / 0x08B2440C / 0x08B24580 follow-up, 1 runs up to 16 attempts of the platform::mpeg_get_pcm_au dispatch with a
// 0x140-byte record per attempt at sp+0xC (0x08B79A88 copies word(word(state+0xB8)+0x10) / +0x14 into it, 0x1388 ms
// apart), anything else sleeps 20 s. The two words at sp+0x200C / sp+0x2010 (0x2000 / 0x1400 and the +0xC4 counter)
// and sp+0 are written exactly as the asm writes them. A null dispatch answer retries (LOOP), 0x80618001 with the
// owner's byte +0x304 set sleeps 10 s and raises byte state+0xC9, without it 0x08ACD86C(owner, state) runs, and any
// other answer clears byte state+0xD4 and returns.

// ---------------------------------------------------------------------------------------------------------------
// ---------------------------------------------------------------------------------------------------------------
// 0x08B5FB4C (a0 = stream, a1 = buffer, a2 = size, a3 = delimiter as a signed char): istream::getline. The sentry at
// 0x08C55FDC(&sentry, stream, 1) decides; without it the buffer is only terminated and the state flags are merged.
// With it the streambuf at word(stream + word(word(stream) - 0xC) + 0x78) is drained one char at a time (0x24 is the
// underflow slot, 0x28 the one-char advance) up to size-1 chars, copying runs of 2+ with 0x08B79998 (find the
// delimiter) and 0x08B79A88 (copy), until the delimiter (consumed, cleared flags), end of file (eofbit 2) or a full
// buffer without a delimiter (failbit 4). The count at stream+4 rises per stored char; 0 leaves failbit set too, and
// 0x08C54CFC(stream + word(word(stream)-0xC), word(...+0x14) | flags) merges the flags. v0 = the stream.

} // namespace
} // namespace new_batch_main_229
} // namespace gt::game

#define NEW_MAIN229(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_229::name, gt::ReturnKind::kind)

// ---- from main-session batch 230 (draft 553fa8869d17a2565ec6b01e66593bb392729266) ----
// Main-session batch 230 — DRAFT ONLY, unverified (the gate is run by the main session).
//
// Written from `tools.disasm`; 0x08B04D98 starts from the body in hot_batch_97.cpp (written there, never registered) and was
// re-read against the asm word by word. Registers: arguments come in a0-a3 / t0-t1, results leave in v0 ("void" below means
// the original leaves no meaningful v0), every delay slot of a call is executed BEFORE the call, the delay slot of a
// `beql`/`bnel`/`bc1tl` only when the branch is taken. Float ops keep the original's order (psp_mul instead of `*` so the
// compiler cannot contract them into an fma and inf*0 gives the PSP's NaN).
//
// Left out of this batch (read, not written — unsure enough that a draft would guess):
//  - 0x08B6A844 and 0x08B69EBC: hand-written IEEE assembly from the linked libm (bit-field `ins` juggling, NaN/inf arms,
//    float arguments in f12/f13 and a double in a0/a1). A C transcription would have to reproduce NaN sign and rounding
//    choices the asm makes instruction by instruction; guessing them is worse than leaving the function recompiled.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <algorithm>
#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>
#include <utility>

namespace gt::game {
namespace new_batch_main_230 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call whose result lands in v0 (the asm's v0 after a `jal` that the code then reads).
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// ---------------------------------------------------------------------------------------------------------------------------
// ---------------------------------------------------------------------------------------------------------------------------
// 0x08B04D98(out, size, a, b): builds the 0x120-byte object o = 0x08B62344(0x120) and stores it in out[0]. The intrusive list
// heads (a halfword -1 at +2 of a node, the node's own address or a neighbour's at +8) and the counters are linked by hand,
// then the seven members are initialised: 0x08C4A6B0(o, n), 0x08C4A4AC(o + 0x2C, n), 0x08C4A3B8(o + 0xA8, k),
// 0x08C4A2C4(o + 0x38, 2), 0x08C4A8F8(o + 0x44, 0x20), 0x08C4A7CC(o + 0x60, 4k or 0x100) and 0x08C4A594(o + 0x7C, n), with
// n = a (0x40 when a is 0) and k = b (0x40 when b is 0, and then sp[0] = 0x100 instead of 4k). The tuning floats follow, then
// out[4] = the address of a function-local static (guard 0x08D77330: when its byte is 0 and 0x08B6441C(guard) answers non-zero
// the static is set to 0x08CD79B0 and 0x08B64494(guard) closes it). The work goes on in the tail call 0x08B039F8(out, size or
// 0x60, 0x10), so v0 is that callee's.

} // namespace
} // namespace new_batch_main_230
} // namespace gt::game

#define NEW230(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_230::name, gt::ReturnKind::kind)

// ---- from main-session batch 231 (draft e633e2c01a95eacf1be328357174018ad04d7da8) ----
// New batch (main-session batch 231): functions the extra seeds made emittable, written as structured C from
// `tools.disasm`. Draft only — not through the differential gate yet. No names: none has evidence.
// Not drafted here (seen, left alone): 0x08882030 (its pivot loop walks 18 words from sp while only the first seven
// are written, so it reads its own saved registers and the caller's frame — the frame has to be modelled word for word
// before the gate can compare it) and 0x08B30A6C (it hands 0x08B308FC and 0x08B30660 an $a1 that only the preceding
// 0x08B2F774 call's leftover can supply, and both callees read $a1 before writing it).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_231 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u8 = std::uint8_t;
using u16 = std::uint16_t;
using u32 = std::uint32_t;

// A guest call; afterwards `v0` holds its result, as after the original's `jal`.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// A call whose answer is a two-word struct in $v0/$v1 (`lw a1, 0(v1)` and friends read the second word).
struct Pair {
    u32 v0;
    u32 v1;
};
Pair call_pair(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
               std::initializer_list<float> floats = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return {result.v0, result.v1};
}

// s0-s7, fp and f20-f31 are callee-saved: the original keeps values in them and gives the caller's back on every exit.
class SavedRegisters {
public:
    explicit SavedRegisters(AllegrexContext &ctx) : ctx_(ctx) {
        for (unsigned i = 0; i < 8u; ++i) gpr_[i] = ctx.gpr[16u + i];
        fp_ = ctx.gpr[30];
        for (unsigned i = 0; i < 12u; ++i) fpr_[i] = ctx.fpr[20u + i];
    }
    ~SavedRegisters() {
        for (unsigned i = 0; i < 8u; ++i) ctx_.gpr[16u + i] = gpr_[i];
        ctx_.gpr[30] = fp_;
        for (unsigned i = 0; i < 12u; ++i) ctx_.fpr[20u + i] = fpr_[i];
    }
    SavedRegisters(const SavedRegisters &) = delete;
    SavedRegisters &operator=(const SavedRegisters &) = delete;

private:
    AllegrexContext &ctx_;
    u32 gpr_[8];
    u32 fp_;
    float fpr_[12];
};

// 0x088C58F0 (a0 = object, a1/a2/a3 = three float outputs, t0/t1/t2 = three word outputs, $f12-$f15 = x/y/z/w, plus
// the two words at the caller's stack top): asks the object's virtual at +8 whether the point is inside, then resolves
// the four corner offsets through 0x088C5834 and writes the chosen distances out. v0 = 1 when the point was hit, else 0.

// 0x08A511E0 (a0 = object, a1 = a name/handle argument): fills the object from a 0xA8-byte descriptor the file helpers
// read into its frame, allocates the two strips and the two line tables, then starts the worker thread at 0x08A5176C.
// Every failure path logs 0x08CF6D34 and returns.

// 0x08A7A0D8 (a0 = map holder whose tree header sits at +0x10, a1 = key pointer, a2 = value holder pointer): the map's
// insert: an existing key gets the value assigned (a null value erases the node and frees it); when the value's object
// answers its +0x28 virtual the value goes through its +0x64 instead; a missing key gets a node built from the key and
// inserted at the lower bound, creating the tree header when the map is empty. When the map empties, the header is
// destroyed and the tree pointer cleared.

// 0x08C53264 (a0 = a 3x3 matrix in nine words, a1 = the three-float answer, a2 = the three-float right-hand side):
// solves the system on a frame copy — pivots by swapping the matrix's columns and the vector's entries (the pivot is the
// largest magnitude found in the step's column), eliminates below it with 0x08B4D650, then substitutes back into the
// answer. v0 = 1 when it solved, 0 when a pivot was exactly zero.
} // namespace
} // namespace new_batch_main_231
} // namespace gt::game

#define NEW231(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_231::name, gt::ReturnKind::kind)

// ---- from main-session batch 232 (draft c21da963d682a7c35da4143d85520d02949a2cd0) ----
// New batch (main-session batch 232): functions written by hand from `tools/disasm` as structured C.
// Draft only — not through the differential gate yet. No names: none has evidence.
//
// Two of the functions (0x0886473C, 0x08A79DD4) start from the drafts of new_batch_main_26.cpp and are
// re-read against the asm here; the rest are new. All seven are refcounted-container or table-walk
// shapes: the intrusive holder helper (retain word +4, shared count +8, virtuals +8 / +0xC) recurs.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <array>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_232 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u8 = std::uint8_t;
using u16 = std::uint16_t;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call; afterwards v0 holds its result (the batch files' convention).
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// A guest call that leaves v0/v1/f0 as the callee left them: several shapes here read the callee's v1
// (the high word of a 64-bit result) after the call.
GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
// s0-s7 are callee-saved: the original keeps values in them and restores the caller's on every exit.
struct SavedCallee {
    AllegrexContext &ctx;
    std::array<u32, 8> saved;
    explicit SavedCallee(AllegrexContext &c) : ctx(c) {
        for (unsigned i = 0; i < 8u; ++i) saved[i] = c.gpr[16u + i];
    }
    ~SavedCallee() {
        for (unsigned i = 0; i < 8u; ++i) ctx.gpr[16u + i] = saved[i];
    }
    SavedCallee(const SavedCallee &) = delete;
    SavedCallee &operator=(const SavedCallee &) = delete;
};

s32 signed_half(Runtime &rt, u32 address) { return static_cast<std::int16_t>(rt.memory().load16(address)); }

// 0x0886473C (a0 = the owner object): destroys the range container at +0x4490 / +0x44A0. The three words
// at +0x44A0 are moved into a stack temporary and cleared, the range is destroyed (0x08B8FE44) and its
// first holder released, 0x08B90024 clears what is left; the temporary's words +0x1C / +0x20 / +0x24 /
// +0x28 go to +0x44AC / +0x44B0 (holder) / +0x44B4 / +0x44B8 (holder). Then the two temporary holders
// are released, the range is destroyed a second time and the sub-object at +0x4490 is destroyed.

// 0x08A79DD4 (a0 = map holder with its tree at +0x10, a1 = the value holder, a2 = the key, a3 = a pointer
// to the object the key maps to): an existing key copies the node's object into the holder — through the
// object's virtual at +0x60 when its +0x28 check answers, else by a plain holder assignment — and resets
// the holder to empty otherwise; a missing key inserts the value the object supplies at +0xCC / +0x60 once
// the holder is empty. Only an empty holder (word 0) reaches the insert. v0 = word(holder) until then.

// 0x08B43B3C (a0 = the owner object, a2 / a3 = the low / high word of a 64-bit key): walks the bucket
// table at +0x454 (+0x400: one flag byte per bucket, +0x480: the bucket count) for the first bucket whose
// flag byte is set, then the singly linked list hanging off that bucket (next at +8, item at +0). An item
// counts when 0x08B3E6E8 accepts it, its word +0x10 is set and the distance between the key and the item's
// 64-bit pair at +0x20 / +0x24 (absolute value, unsigned) is at least that word; the object's virtual at
// +0x90 must then answer the item's signed half at +0x16. The item stores the key at +0x20 / +0x24 and, when
// 0x08B3E6BC accepts it, 0x08B3E65C runs, the key goes to +0x18 / +0x1C and a request record is built at sp
// (word +0x14 = 0x4E29, +0x8 / +0xC = the first call's v0 / v1, then 0x08B47AD4 with word(item+0xC)+0x18 and
// 0x08B47B40); 0x08B79A88 fills the record's +0x18 from the item's +0x58. With the item's bytes +0x14 and
// +0x15 both clear the object's list at +0x8DC is walked (0x08B42618 per entry whose half differs from the
// object's virtual +0x90 and whose byte +5 is set); otherwise 0x08B42A90 takes the request with the half at
// sp+0. Both end with 0x08B47ACC(sp).

} // namespace
} // namespace new_batch_main_232
} // namespace gt::game

#define NEW232(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_232::name, gt::ReturnKind::kind)

// ---- from main-session batch 233 (draft 1704b4361165b21509f23b6e47f349b7676fd91a) ----
// New batch main-233 (main session draft, unverified): functions the gate could not reach with useful inputs.
// Written by hand from `tools.disasm` as structured C; every call is a guest call, and v0 is what the asm leaves in it
// on every exit. Skipped, with the reason:
//   0x08B5F7EC, 0x08B5FE68: streambuf scan loops (an underflow at three places in the middle of the loop, the state
//     machine entered from four different points) — not written as structured C without the risk of a silent branch
//     difference the gate would only find once a route reaches them.
//   0x08BB404C: allocator plus red-black-tree insert (bnel chains, rotations) — unclear.
//   0x08A8CE2C: STL container assign/splice with iterator proxies and shared-null sentinels — unclear.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_233 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u16 = std::uint16_t;
using u32 = std::uint32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// 0x08A1D07C (a0 = object, a1 = mode, a2 = source words, a3 = record, t0 = value): constructs the base at a0+8, copies
// six blocks out of the source struct and fills the record words into the object. Mode 8 registers the two stack
// temporaries (sp+0x14 / sp+0x44 / sp+0x28) in the object at a0+0x5D0..+0x5D8 instead of copying into it and then
// measures the run, storing the size at a0+0x608; every other mode just runs the iteration.

// 0x08A1E0BC (a0 = object, a1 = output, a2 = source, a3 = mode, t0 = list): builds a formatted string out of the list's
// two entries and, in mode 3, out of the 20-byte records of the collection at list+8, then hands it to 0x08A1D398.
// The short path (mode < 2) passes no record array and no output struct at all.

} // namespace
} // namespace new_batch_main_233
} // namespace gt::game

#define NEW233(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_233::name, gt::ReturnKind::kind)

// ---- from main-session batch 234 (draft e8344e3bdb7bb316fe3a12c6e0b7259a6d78ecea) ----
// New batch 234 (main session): functions the recompiler emits that no src/ file defines or registers. Written by hand
// from `tools.disasm` (and its `[LO]` annotations, which carry the address the ELF relocation builds) as structured C.
// This is a draft batch, not yet verified by the differential gate.
//
// The three shapes here:
//  - 0x08C4DF20: a type-token chain that converts one property of a descriptor into a 64-bit value.
//  - 0x08B5B78C: the module initializer that installs five objects and their tables (straight-line stores + calls).
//  - 0x08B6A844: the two-argument libm routine behind compute_arctangent2_checked (the SVID wrapper): pi/2 and pi constants,
//    quadrant switches on the two sign bits, and calls to the already decompiled fabsf (0x08B663A4) / atanf (0x08B65F0C).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_234 {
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
// A guest call whose 64-bit (v0/v1) result the original stores; the argument registers are set like `call`.
GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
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
// The callee-saved registers a function body overwrites: the original restores them from its frame before it
// returns, so the state the caller sees must be the entry one.
struct Saved {
    AllegrexContext &ctx;
    u32 saved[7];  // s0-s6
    explicit Saved(AllegrexContext &c) : ctx(c) {
        for (unsigned i = 0; i < 7u; ++i) saved[i] = c.gpr[16u + i];
    }
    ~Saved() {
        for (unsigned i = 0; i < 7u; ++i) ctx.gpr[16u + i] = saved[i];
    }
};

s32 signed_byte(Runtime &rt, u32 address) { return static_cast<std::int8_t>(rt.memory().load8(address)); }
s32 signed_half(Runtime &rt, u32 address) { return static_cast<std::int16_t>(rt.memory().load16(address)); }

// --- 0x08B30A6C: the default message handler ----------------------------------------------------------------
// --- 0x08B6A844: atan2f's core ------------------------------------------------------------------------------------
} // namespace
} // namespace new_batch_main_234
} // namespace gt::game

#define NEW234(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_234::name, gt::ReturnKind::kind)

