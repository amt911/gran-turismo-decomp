// ---- from main-session batch 289 (draft a85be5f7d8e766fcdeab20ac0ca3768eac413336) ----
// Main-session batch 289: functions the gate could not run with useful inputs, drafted from `tools.disasm` as
// structured C. 0x08C65724 is libstdc++ locale code (the facet at 0x08D77494 formatter); 0x08AAEE04 is the engine's
// own declaration collector (the MDeclModule/MDeclValue/MDumpModule type names it throws). Role words describe the
// access shape where no evidence names a field. The third candidate, 0x08C5E4B0, is a ~400-instruction two-range
// iterator scanner whose state flow could not be transcribed with confidence and is left for a later batch.
// Before registering: run the four audits (frame_audit, literal_check, sp_loads, arg_reads) and the synthetic gate.
// sp_loads lists the `lw $s0, off($sp)` in 0x08AAEE04; each is a stack local the C++ reads through `fp + off`.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_289 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// The empty std::string representation the locale code compares against.
constexpr u32 kEmptyString = 0x08D77498u;
// The byte the string code writes after the last character (the value-initialized CharT).
constexpr u32 kStringTerminator = 0x08CDBE28u;

// 0x08C65724 (a1 = handle: word +0 an object, byte +4 a flag; a2 = ios_base; a3 = fill character, sign-extended;
// t0 = pointer to the digit string): runs the locale facet 0x08D77494 over the digits into two temporary strings and
// returns {v0 = the handle's word, v1 = its flag (or 1 when the object's virtual slot 0x30 disagrees with the width)}.
// a0 is dead on entry. The facet has 0x44 bytes and is created lazily through the table at ios_base + 0x6C.

// 0x08AAEE04 (a0 = the caller's output handle, returned untouched; a1 = a module object; a2 = a flag container):
// collects the module's declarations (the map at +0x28 into the vector at +0x3C when that is empty, then sorted),
// wraps each one plus the module itself in 0x20/0x18-byte declaration values (vtables 0x08CD5E30 / 0x08CD5E80 /
// 0x08CD5E58) and appends them to the holder built at fp + 0x3C. The names thrown on a null declaration are the
// engine's own type names ("MDeclValue", "MDumpModule", "MDeclModule", at 0x08CB39CC / 0x08CB39D8 / 0x08CB39A4).

} // namespace
} // namespace new_batch_main_289
} // namespace gt::game

#define MAIN289(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_289::name, gt::ReturnKind::kind)

// ---- from main-session batch 290 (draft 663ffb0a1a049a1fbb976cc13e8354bc5a44e89f) ----
// New batch main-290 (draft, unverified): big functions the gate could not run with useful inputs, written as structured C
// from tools.disasm. 0x08C5EB14 is left out: its control flow is one loop body entered from a dozen places (each a
// different "next entry / virtual +0x24" flavour sharing 0xEC7C / 0xED58 / 0xEE00 / 0xEF54 / 0xEFCC), so no structured
// body reproduces it without guessing which block belongs to which state; it is skipped rather than drafted.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_290 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// 0x088B5670 (out = a0, object = a1, f12 = distance travelled): advances along the object's rail. It clears out's flags bit 0
// (an `ins` of zero), gives up when the virtual at vtable +0x18 does not accept mode 6, fills the buffer at sp+8 with
// 0x088C50B8 and picks an entry index with 0x088C50D4 (from the half at out+0x70 and the object's period at vtable +0x14,
// `travel` as its first float argument); 0x088C50C4 resolves the entry before it (chosen - 1, wrapped to count - 1) and the
// chosen one. The word at the before entry +0 picks the position: 0 walks from its x/z along the chosen entry's x/z (atan2 of
// the segment), otherwise the arc of the before entry's angle +0x24 and radius +0x18, whose angle delta is wrapped by pi and
// whose point is placed from the cosine and sine of the rotated angle, scaled by the radius. The heading is then wrapped
// into (-pi, pi] and stored at +0x10. Then it asks the object's virtual +0x1C for a holder, walks the entries from the chosen
// index (wrapping at the count) while their byte +0 is 0 storing their x at +0x14 and -z at +0x1C, and runs the two segment
// checks (modes 9/2 into +0x20 and 8/1 into +0x24). v0 = 0 when the object or the holder answers 0, the old half when the
// chosen index did not change, and the last callee's otherwise.

} // namespace
} // namespace new_batch_main_290
} // namespace gt::game

#define NEW290(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_290::name, gt::ReturnKind::kind)

// ---- from main-session batch 291 (draft 51b1c851c3ff74129d18d3f604597eed54042b3d) ----
// Main-session batch 291: three 1,720-byte functions, hand-written from `tools.disasm` (structured C, no register
// emitter). They were never comparable before because their arguments are chained through a struct, a pool node and a
// pair of objects: the input shapes they need are in `shapes_main291` (see config/synth_shapes.txt for the format).
//   * func_08A3BE8C — a script method that appends one map per music track to a value array (config/symbol_addrs.txt
//     names it MMusic::getMusics; the func_ name stays until the naming pass).
//   * func_08ADEBA0 — takes a block out of one of the pool's intrusive lists, initialises a 0xF8-byte object on it and
//     links the object into the usage list.
//   * func_088ADD60 — a two-object contact test: box and radius filters, then an 8x8 sweep over both objects' 0x28-byte
//     sub-records, remembering the closest hit in the receiver (+0x3C8..+0x3F4, +0x439..+0x43D).
// Before registering: the four audits (frame_audit, literal_check, sp_loads, arg_reads) and the synthetic gate.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <initializer_list>
#include <utility>

namespace gt::game {
namespace new_batch_main_291 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;
using u16 = std::uint16_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
GuestResult call_f(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                   std::initializer_list<float> floats = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
// `lw v1, 0(object); lw v0, slot(v1); jalr v0` — the callee starts with v0 = its own address.
u32 call_virtual(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments) {
    ctx.gpr[3] = word(rt, object);
    ctx.gpr[2] = word(rt, ctx.gpr[3] + slot);
    return call_indirect(rt, ctx, ctx.gpr[2], arguments);
}
// The `addiu v0, zero, -1` func_08ADEBA0 stores as a byte / halfword (no 0xFF immediate appears in its words).
constexpr u32 kByteMinusOne = 0xFFu;
constexpr u32 kHalfMinusOne = 0xFFFFu;
// `ext v0, s4, 16, 8` (an ext instruction, so no 0xFF immediate exists in the words).
constexpr u32 kByteField = 0xFFu;
// The 0x08A5xxxx value library's string temporary at `slot`: the block header sits 0xC bytes before the text, the
// reference count 4 before it. The shared empty block is left alone; an exhausted count goes to func_08B8542C.
void release_string(Runtime &rt, AllegrexContext &ctx, u32 slot, u32 empty, u32 release, u32 frame_base) {
    const u32 text = word(rt, slot);
    const u32 block = text - 0xCu;
    ctx.gpr[4] = text - 4u;
    ctx.gpr[5] = 0xFFFFFFFFu;
    if (block == empty) return;
    if (static_cast<s32>(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) > 0) return;
    (void)call(rt, ctx, release, {block, frame_base});
}

// --- 0x08ADEBA0 ------------------------------------------------------------------------------------------------
// The pool's node lists: next link at +0, previous at +4, block size at +8 (a negative size marks the end of a walk).
// 0x08D40678 / 0x08D40688 are list sentinels, 0x08D4067C and 0x08D4068C head node pointers; 0x08D40674 + 0x18 is the
// list the node for an allocation is taken from, +0x134/+0x138 hold its size range per index, +0x28 the count.
u32 live_node(Runtime &rt, u32 node) { return static_cast<s32>(word(rt, node + 8u)) < 0 ? 0u : node; }
void unlink_node(Runtime &rt, u32 node) {
    const u32 next = word(rt, node);
    if (next == node) return;
    const u32 previous = word(rt, node + 4u);
    put(rt, next + 4u, previous);
    put(rt, node + 4u, node);
    put(rt, previous, next);
    put(rt, node, node);
}
void link_front(Runtime &rt, u32 sentinel, u32 node) {
    const u32 first = word(rt, sentinel);
    put(rt, node + 4u, sentinel);
    put(rt, first + 4u, node);
    put(rt, node, first);
    put(rt, word(rt, node + 4u), node);
}
} // namespace
} // namespace new_batch_main_291
} // namespace gt::game

#define MAIN291(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_291::name, gt::ReturnKind::kind)

// ---- from main-session batch 292 (draft b5b029a6e61f956f9d94d7c92a4442a6c0aa987d) ----
// New batch main 292 (draft, unverified): functions too large / too float-heavy for the hot batches, written by hand from
// `tools.disasm` with Ghidra's pseudocode as a reading aid only. Structured C: named typed locals, `G[n]` nowhere (arguments
// read from ctx once), every guest call through call_guest with the argument registers the callee reads.
// Before registering: run the four audits (frame_audit, literal_check, sp_loads, arg_reads) and the synthetic gate.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_292 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u16 = std::uint16_t;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// The s16 sprite extents scale by 0x3F22E8BA (0.6363636) before the object's +0x20 / +0x24 factors.
constexpr float kTexelScale = 0.6363636f;

// $f20-$f31 are callee-saved: saved at entry and put back on every return.
struct SavedFloats {
    AllegrexContext &ctx;
    float saved[12];
    explicit SavedFloats(AllegrexContext &c) : ctx(c) {
        for (unsigned i = 0; i < 12u; ++i) saved[i] = c.fpr[20u + i];
    }
    ~SavedFloats() {
        for (unsigned i = 0; i < 12u; ++i) ctx.fpr[20u + i] = saved[i];
    }
    SavedFloats(const SavedFloats &) = delete;
    SavedFloats &operator=(const SavedFloats &) = delete;
};

// 0x08A4E6F4 (a0 = sprite list object, a1 = a flag byte, a2 = a flag byte): updates a run of sprite entries, drawing the
// ones that survive the scroll/box tests. Two entry kinds: type 2 is textured (through the object at +0xA4) and any other
// goes through the sprite-table object at +0x78; both draw a shadow pass, a four-quad outline pass and the sprite.
// Scroll: +0xA0 is a pending dip; when it is positive the entries shift the other way for one frame.
// 0x088DFF0C (a0 = race object, a2/a3 = the new "now" as a 64-bit value, t0 = the frame duration; a1 is unused): the
// race's per-frame update. Pass 1 counts the entries at +0xC0 (0x2F8 bytes each) into the three halfwords of the state at
// +0x130, then the state's "now" (+0x38/+0x3C) and "next" (+0x40/+0x44) marks are normalised. 0x088DAA84(self) picks the
// branch: while the byte at +0x1C is set the update runs against the marks and the +0x134 callback's vtable slots 0x40 /
// 0x48 / 0x4C / 0x54; otherwise it starts or advances the run (the helper at +0x620 counts the objects under +0xC0). Both
// branches end in the same tail: 0x088DFDA0(self, running), the +0x134 slot-0x54 release, and 0x088D9CCC(self), which
// when it answers 0 adds the frame duration to +0x98.
// 0x08AACE40 (a0 = container object, a1 = a mode byte): mode 0 empties the container's slots; any other mode fills them.
// The static record table at 0x08CDF80C holds 0xC-byte records {index, text1, text2}; a record's word at +0x10 is the next
// record's text1, and a zero there ends the run. For every record the container gets a new node {refcount 0, string
// text1, index} at self[index], and the map at self+0x68 gets two insertions (text1 -> node and text2 -> node). After the
// table, a node for the constant text 0x08CB3374 with index 0x1A replaces self+0x80 and is inserted under the same text.
// The nodes are refcounted: 0x08A69520(0xC) allocates one, 0x08A69798(slot, value) stores it and bumps the count,
// 0x08A69D68(slot) releases the slot's node, 0x08A69638(node) bumps and 0x08A69D3C(node) drops a count.
namespace {
constexpr u32 kRecordTable = 0x08CDF80Cu;
constexpr u32 kEmptyRep = 0x08D74FD0u;  // the shared empty string's rep, the one the string dtor test compares against
constexpr u32 kConstantText = 0x08CB3374u;

// An inlined std::map insertion: find `key` in the map ending at `end_marker` (0x08C34770), and when its hash (at
// slots.hash) and the string compare say it is absent, copy the key into `slots.copy` with the hash and a zero and let
// 0x08C34C58 make room; then store `value` at node+0x18. The compare's length scratch is slots.len_a/len_b.
struct MapSlots {
    u32 key;
    u32 copy;
    u32 hash;
    u32 release;
    u32 len_a;
    u32 len_b;
};
} // namespace

} // namespace
} // namespace new_batch_main_292
} // namespace gt::game

#define NEW292(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_292::name, gt::ReturnKind::kind)

// ---- from main-session batch 294 (draft 5c4b3904573e5ba73a715a911fcb20da03ceccfd) ----
// Main-session batch 294: functions the extra seeds emitted but the gate could not compare with useful inputs (the
// input shapes are as much of the work as the code). Structured C written from tools.disasm only, unverified until the
// synthetic gate runs: the shapes for the pointers each function dereferences are in
// /tmp/claude-1000/shapes_main294.txt (the same lines go into config/synth_shapes.txt).
//
// Written (2 of the 3 candidates): func_089823F8 (the 21-state driver) and func_08B67E04 (the soft-float
// arc-sine-shaped routine; it takes no pointer, so its shape line only says that). Left unwritten:
// 0x08C5C4B4 (495 instructions) — a variadic routine: it spills a3 / t0 / t3 into its frame at fp+0x24 / +0x28 /
// +0x2C and reads them back as arguments (08C5C588 sets bit 2 of the word *t3), builds a variable-size local array
// with `subu sp, sp, align16(4*t1 + 0x1E)` (its base stored at fp+0x30) and drives three iterator objects through
// their vtable slots +0x24 / +0x28 with -1 end sentinels. Reproducing that needs the frame layout and the alloca
// exactly (the spilled words are read as argument storage) and a reading of the iterator protocol that I could not
// make with confidence without a gate to check it — skipping it is cheaper than a draft the gate has to disprove.
//
// Conventions as in the other batch files: the delay slot of a `jal` runs BEFORE the call, the callee-saved registers
// are never written here (the original restores them), `$f20`-`$f23` are locals, and v0 / v1 / f0 are left as the
// original leaves them on every path (call_keep copies a callee's three results into the context, like the jal does).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_294 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// 0x08CF68E8 holds the frame clock object; its +0x20 is the frame length the states 0 and 20 scale by 96.
constexpr u32 kFrameClock = 0x08CF68E8u;
// The empty smart-pointer singleton the release path compares the handle's object against.
constexpr u32 kEmptyHandle = 0x08D74FD0u;

// Shape: reg:a0=struct:576 (the object runs to +0x23C; 0x1EC is the mode word the states compare with 2, 3, 4, 5).
//
// 0x089823F8 (a0 = self, a1 = context, f12 / f13 / f14 = floats): one frame of a 21-state driver over the sub-timers
// at +0x21C / +0x228 (word +0, float +4, float +8 each) and the timers at +0x214 / +0x218 / +0x23C. The state byte
// +0x206 indexes the jump table at 0x08C8BF38 (read from the ELF): 0 -> 0x08982468, 1 -> 0x089825E0,
// 2 -> 0x08982624, 3 -> 0x089826A8, 4 -> 0x08982718, 5 -> 0x08982790, 6 -> 0x089827CC, 7-9 -> 0x08982B3C,
// 10 -> 0x08982854, 11 -> 0x089828C8, 12 -> 0x08982928, 13-19 -> 0x08982B3C, 20 -> 0x08982A38; a state above 0x14
// (signed byte, compared unsigned) goes straight to the tail. f20 is the saved f14 (states 2 and 6), f21 the saved f12
// (state 0's timer) and f23 the saved f13 (the timer states 6 and 11 store).

// --- the soft-float double routines of 0x08B6xxxx-0x08B72xxx (evidence: hot_batch_112 and hot_batch_117 read the same
// four entry points as multiply / add / subtract / divide over (a0, a1) and (a2, a3), the answer in (v0, v1)) ---------

// A double as those helpers take it: the low word in a0 (v0 out), the high word in a1 (v1 out). Every constant is read
// from the ELF's table, as the original's `lui`/`lw` pairs do.
struct Double {
    u32 low;
    u32 high;
};

// The ten coefficients both polynomials use (0x08CB6660 pS5, +8 pS4, +0x10 pS3, +0x18 pS2, +0x20 pS1, +0x28 pS0,
// +0x30 qS4, +0x38 qS3, +0x40 qS2, +0x48 qS1; 0x08CB6658 the 1.0, 0x08CB66B0 the 0.5): the instructions after each
// call are read below, including the `sub` for the coefficients whose table entry is positive and whose asin term is
// negative. p and q are then p/q's numerator and denominator in the |x| < 0.5 and 0.5 <= |x| < 1 branches.
struct Quotient {
    Double p;
    Double q;
};

// 0x08B67E04 (a0:a1 = a double, a1 its high word): double -> double, a soft-float routine shaped like the arc sine of
// the C library: |x| == 1 answers x*pio2_hi + x*pio2_lo (0x08CB6640 / 0x08CB6648), |x| > 1 answers (x*x)/(x*x), the
// tiny |x| < 2^-27 answers x itself when huge + x (huge = 1e300 at 0x08CB6650) is above 1.0, |x| < 0.5 and
// 0.5 <= |x| < 1 evaluate the same rational polynomial of t (t = x*x / t = (1 - |x|)*0.5) and differ in what follows:
// x + x*(p/q), or the two branches at 0x08B68160 (|x| > 0.975: pio2_hi - (2*(s + s*(p/q)) - pio2_lo)) and 0x08B68454
// (as written there); both end in 0x08B681D4, which subtracts the result from 0x08CB6640 / 0x08CB66C0 and negates it
// when the argument's sign bit was set (`bgtz $fp`, $fp = the entry a1). The constants live in .rodata and are read
// through word() like the original's loads. No argument is dereferenced: no synthetic shape is needed.

} // namespace
} // namespace new_batch_main_294
} // namespace gt::game

#define MAIN294(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_294::name, gt::ReturnKind::kind)

// ---- from main-session batch 296 (draft e27bcfcabe2fc8b3e4f0be2cfcc27bfacea912b4) ----
// Main-session batch 296: one 496-instruction object-builder, present twice in the binary, word for word identical
// (0x0889C2C0 and 0x0889CA80 = 0x0889C2C0 + 0x7C0; the two bodies are byte-identical, so every constant below,
// including the call targets, is the same for both). Written by hand from `tools.disasm`; no names — none has evidence.
//
// What it does (a0 = a two-word output block, a1 = the manager object, a2/a3 = two {pointer, counted block} pair
// structs, t0 = a byte flag, t1 = an owner object):
//   object = allocate(0xBA0); construct(object, a2, a3); a0[0] = object;
//   holder = allocate(0x10)  (an intrusive {vtable, 1, 1, object} wrapper); a0[1] = holder;
//   if the holder allocation answered 0 the whole destructor of `object` runs and the object is freed — the
//   original's own `sw`s into the null holder happen first (they land at guest 0x0..0xF), so the stores below are
//   kept unconditional; no real heap ever takes this path;
//   then four parts under the manager: its vtable slot 0x104 answers the count, 0x088A0DD4 formats a label for each
//   (types 4/5 and 6/7 picked by the flag, then 0xA and 3) and the manager builds the parts through
//   0x0890A188 / 0x0890A78C / 0x08BAC9EC. Three of them pass a copy of {a0[0], a0[1]} on the stack, retaining the
//   counted block, and release that copy afterwards; slot 0xFC answers whether the last part is built at all.
// The counted objects are released inline: one strong reference off +4, the last one disposes through vtable slot 2,
// then one weak reference off +8, and the last one deletes through slot 3 (src/core/refcount.cpp has the semantics;
// the ll/sc loops are plain read-modify-write here, as there). v0 at every exit is the asm's: the last call's result,
// the counter loop's 1, or the 0 that ends the function when the manager's slot 0xFC answers 0.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_296 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

// The callee-saved registers s0-s7 and fp: the original saves them in its 0x80-byte frame and restores them at the
// end, so the decompiled body must leave the caller's values in them.
struct SavedRegisters {
    AllegrexContext &ctx;
    u32 saved[9];
    explicit SavedRegisters(AllegrexContext &c) : ctx(c) {
        for (unsigned i = 0u; i < 8u; ++i) saved[i] = c.gpr[16u + i];
        saved[8] = c.gpr[30u];
    }
    ~SavedRegisters() {
        for (unsigned i = 0u; i < 8u; ++i) ctx.gpr[16u + i] = saved[i];
        ctx.gpr[30] = saved[8];
    }
};

// 0x0889C2C0 = 0x0889CA80: the builder. Frame 0x80, locals at sp+0x04..sp+0x44; s7 keeps the byte flag, s6 the owner,
// s5 the manager, s4 a2's pair, fp a3's pair and s2 the object (later the manager's count).

// The same body again: 0x0889CA80 is a word-for-word copy of 0x0889C2C0 (checked against the ELF words).

} // namespace
} // namespace new_batch_main_296
} // namespace gt::game

#define MAIN296(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_296::name, gt::ReturnKind::kind)

