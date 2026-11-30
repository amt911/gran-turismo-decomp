// ---- from main-session batch 459 (draft c3320e81ac2363cf2e13331802c7d9e710407e7f) ----
// Main-session batch 459: functions drafted before (and mismatched the gate) or skipped as too hard, all re-read from
// tools.disasm. Draft only: not through the differential gate.
//  - 0x08C78E68 takes the old draft of commit 0c7c062 (new_batch_main_26.cpp) as a starting point; the gate saw v0
//    differ (original 0, draft 1) and the asm writes v0 on every exit (-1 from the descriptor setup, the stream pointer
//    after the reset, the fill's new end-of-area), so every exit sets it here.
//  - 0x08C515B4, 0x08A8CE2C, 0x08B43B3C are new: the tree insert with its inlined key comparator, the visitor erase with
//    the delay slots that carry the previous call's result, and the per-slot dispatch with its 64-bit window test.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_459 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using u16 = std::uint16_t;
using s32 = std::int32_t;
using s16 = std::int16_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// 0x08C515B4 (a0 = the map, a1 = the key): the unique insert, the (node, inserted) pair in v0 / v1 like the original.
// The key object is a marker byte at +0, a signed length at +8 and the characters the word at +4 points to; the ordering
// is marker first, then the length, then the bytes (a marker-zero key sorts lowest). The tree object holds its header at
// +4 (the end node), the root at +8 (the header's parent) and begin() at +0xC; a node is colour +0, parent +4, left +8,
// right +0xC and its key at +0x10.
// The descended position y is the header itself when the tree is empty; when the last step went left the predecessor is
// taken first (0x08B5F174); the insert itself is 0x08C51360(x = 0, y, key).
// The bool of the pair is written as one byte to the frame and read back as the whole word (the original does `sb` then
// `lw`), so v1 carries what the rest of that word held.

// 0x08C78E68 (a0 = the stream buffer, a1 = the container the lookup index comes from): the buffer's underflow. The index
// from 0x08B5C2B0(0x08D721C8) picks an element out of a1's table twice: a failed first lookup leaves the element zero and
// skips the second, a failed second one reports through 0x08B5A9FC (which either returns and stores the element or resets
// the area). 0x08B61534(self + 0x24) then decides whether the buffer still runs; the element is grown through the object
// at +0x90 (its virtual +0x14) and, per the bytes at +0x81 / +0x82, either the read area is filled (the object's virtuals
// +0x18 / +0x1C) or reset, or an eight-word descriptor from self's virtual +0x10 decides between the element and zero.
// The element lands at +0x90. v0 is what the asm leaves on each exit: the last call's result, the stream pointer
// (0x08C78FE8) after the reset, the new end of the read area after the fill, -1 after the descriptor setup.

// 0x08A8CE2C (a0 = the result slot, a1 = the container, a2 = the key): the container's erase-if-found with a visitor.
// The result slot first takes a reference to the shared default (0x08CF6ED8); two lookups (0x08A759E0 building an
// iterator at sp + 0x14 / + 0x10) against the end marks 0x08CF6F04 / 0x08CF6F18 decide whether it becomes the
// container's +0x24 / +0x20 member instead. Otherwise the elements of the container's +0x20 bucket are walked
// (0x08AAE3A8), each element's +0x24 asked through 0x08C2B010 for the key and its answer compared with the element's
// +0x28: a hit takes the element's +0x14 into the result slot and erases that element while the key's own container
// still holds two entries or more. The tail then loops the container's count (0x08A759BC) from 1, asks the result
// slot's virtual +0x18 for a sub-iterator, and on the sub-iterator's own +0x28 hit resets the slot to the shared
// default and stops. v0 = the result slot on every exit.
// The results of 0x08C2B010 (not 0x08A69D68) are the ones compared: the `move` after 0x08C2B010 sits in the delay slot
// of the 0x08A69D68 call, so it runs before that call.

// 0x08B43B3C (a0 = the message object, a2 / a3 = the 64-bit stamp): the per-slot dispatch of a message. self's own
// object at +0xB0 answers its virtual +0x3C, which gives the 32-bit pair the record carries. The slot is the first set
// byte among the count at +0x8D4 flags starting at +0x854, and the slot's list at +0x454 holds nodes (target at +0,
// next at +8). A node whose target answers 0x08B3E6E8 and holds a word at +0x10 passes the 64-bit window test against
// the stamp (|stamp - node[+0x20 / +0x24]| >= node[+0x10], in magnitude); it then has to answer self's virtual +0x90
// with its own half at +0x16. On a hit the stamp is latched at +0x20 / +0x24, 0x08B3E6BC / 0x08B3E65C run and a record
// is built and filled from the node (0x08B47AB8 / 0x08B47AD4 / 0x08B47B40, 0x08B79A88); with either byte +0x14 / +0x15
// set, 0x08B42A90 sends it (args a0 = self, a1 = 0x4E29, a2 = record, a3 = half(sp), t0 = 0, t1 = 1, t2 = 0, t3 = 0).
// Otherwise 0x08B3F3C8(self + 0x8DC) gives a list of sub-nodes and each of those whose half at +0 does not match self's
// virtual +0x90 and whose byte at +5 is set goes to 0x08B42618(self, node, sp, 1). The temporary at sp is destroyed
// through 0x08B47ACC.
// v0 is tracked as the last value the asm writes: the first virtual's result (no slots at all), the byte past the flag
// block (no flag set), the slot's list address (no node), then whatever the last call left.

} // namespace
} // namespace new_batch_main_459
} // namespace gt::game

#define NEW459(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_459::name, gt::ReturnKind::kind)

// ---- from main-session batch 461 (draft b638ef5f0e4f038cca1f9d440d5486c82e2d902e) ----
// New batch (main session 461): functions earlier drafts mismatched in the gate or left untouched, rewritten by hand from
// `tools.disasm`. DRAFT ONLY — nothing here has been through the differential gate yet.
//
//  0x089006DC  constructor: three vtable words, then one member constructor per sub-object, then a tail call. The earlier
//              draft (commit 4428e4c) omitted the func_08BA1BA8(object + 0x10) call, which is the one that sets the
//              function-local static behind 0x08D75498 / 0x08D75C68 — the gate's whole RAM difference.
//  0x08AFFECC  quaternion/matrix update of a node: reads bit 0 of the halfword +0xE2, builds a rotation from the
//              quaternion at +0xB0, multiplies it into the two quaternions the engine hands back, then picks the child
//              0x08B03124 returns with the smallest +4 and composes the result with +0x20.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_461 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call with a0-a3 (then t0-t3) set like the original's `jal`, and the float arguments in f12 upwards. The
// callee's v0, v1 and f0 are the caller's afterwards, as after the `jal` (the context holds them too).
GuestResult call_result(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments = {},
                        std::initializer_list<float> float_arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, address, arguments, float_arguments);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
u32 call(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments = {}) {
    return call_result(rt, ctx, address, arguments).v0;
}

s32 signed_min(s32 a, s32 b) { return a < b ? a : b; }
// `sllv` takes the shift amount modulo 32; the host shift must not be undefined behaviour for a table-driven amount.
u32 shift_mask(u32 bits) { return (1u << (bits & 31u)) - 1u; }

// 0x089006DC (a0 = the object): constructor. The three vtable words go to +0, +4 and +8, then the member constructors run
// one after another on `object + offset` (each field is defaulted right where the asm stores it — a store in a `jal`'s
// delay slot happens before that call), and the body ends in a tail call to 0x089000CC, whose result is v0.
//
// The call order and the argument of every call are the whole contract here: 0x08BA1BA8 — called with the object's +0x10
// (the callee ignores it) between 0x08BA1E24 and 0x08BA1704 — builds the function-local static guarded by 0x08D75498.

// 0x08AFFECC (a0 = the node): when bit 0 of the halfword at +0xE2 is clear, nothing happens and v0 is that zero bit.
// Otherwise:
//  - the quaternion at +0xB0 gives w = *(node + 0xB4). With w >= 1.0 the rotation vector is the identity (0, 0, 0, 1);
//    below 1.0 it is cos/sin of the half angle (sqrt of the (1±w)/2 halves) fed through 0x08BDCC84/0x08BDCC98/0x08BDCCA0:
//    the axis (0, 1, 0) rotated, passed through 0x08BAE2B0 (dest = frame + 0x74, source = *(*(*(result))) shuffled into
//    frame + 0x68, and *(*(result)) as the third argument), then 0x08BBBEF8 / 0x08BBBECC combine it with frame + 0x34 into
//    frame + 0x50; frame + 0x80 gets those three floats and the half-angle cosine at +0x8C.
//  - 0x08BAC248(frame + 0x80, node) hands back two quaternions; their Hamilton product (w last: +0xC) is stored at node
//    +0, +4, +8, +0xC. Each product component follows the asm's own mul/sub/add order — the sums are not reassociated.
//  - then every child of the object at *(node + 0xD8) (its halfword +0x7E of them, 0x200 apart from +0x80) goes through
//    0x08B03124, and the child with the smallest float at +4 is kept (v1 is the previous pick; the `bc1fl` keeps it when
//    the new +4 is not smaller).
//  - 0x08C45D7C(&pick) → 0x08BAE278(node, ·) → 0x08BAC284(frame + 0x44, ·) → 0x08BDCCB8(node + 0x20, frame + 0x44) →
//    0x08BAE2FC(frame + 0x68, ·, ·, ·, node + 0xB0 on the stack) → 0x08BBBEC4(frame + 0x68, frame + 0x74), and the
//    scalar ((dot + *(node + 0xBC)) / *(node + 0xB4)) is subtracted from +0x24 before 0x08AFFCF4(node), whose v0 is
//    returned.

// 0x08B2811C (a0 = the compressor object, a1 = the input bytes, a2 = the bytes available): one LZ77 step. Returns the
// length of the symbol it emitted, or -1 when the output ring refused a push.
//
// The object: +0x10 is the byte ring (0x8000 long), +0x1C the current ring position, +0x14 the hash chain heads (an s16
// per input byte, the last ring position where that byte was written — which is why the first byte always matches),
// +0x18 the chain of the same heads (four bytes per node), +0x30 the search budget. A candidate at ring position `node`
// is compared with the input for at most (pos - node) + 1 bytes; when the whole candidate matches and the input repeats
// its own first byte, the comparison may run on across the repetition. The longest match wins, but only for lengths 3..:
// below 3 the function emits the first byte as a literal.
//
// The pushes go through 0x08B273A0(obj, value) (returns 0 when the ring is full), with 0x08B2740C/0x08B27428 counting
// the length/distance symbol (they read a1 as the symbol index) and 0x08B272D4(obj, byte) copying a matched byte.

} // namespace
} // namespace new_batch_main_461
} // namespace gt::game

#define NEW461(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_461::name, gt::ReturnKind::kind)

// ---- from main-session batch 462 (draft cb25c14a166f0214f8545c0070cc28384c886b21) ----
// New batch (main session 462): functions an earlier draft got wrong in the gate (or that two drafters skipped), written as
// structured C from `tools.disasm` (no recompiler output was read). Each body keeps the original's order of calls and stores
// (a store in a `jal`'s delay slot happens before the call, and the callee may read it), leaves v0 as the original leaves it on
// every exit path, and reproduces the frame a callee reads or writes through (GuestFrame). No names: none of these has evidence.
//
// What the gate saw on the previous drafts of these addresses, and what it was:
// - 0x08900A38: the shared constructor body (byte for byte the words of 0x089006DC) skipped the call of 0x08BA1BA8, the
//   one-time static initializer of a global table: RAM at 0x08D75498 / 0x08D75AC0 / 0x08D75C68 stayed unwritten.
// - 0x088AA774: the render block's field base is the *record's* base s4 = object + 0xDC, not the memset's object + 0x5C, so
//   every write sat 0x80 bytes too high (the points at object + 0xDC were never written).
// - 0x08BE241C: the destructor ended with the shared-holder teardown only; the original also calls 0x08B64654(this) last and
//   returns that call's v0, not 0x08CC3000.
// - 0x08C677D4: not drafted (see the note at the end of this file).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_462 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call with the argument registers set like the original sets them before its `jal` (a0-a3, t0-t3 in order); v0 holds
// the result afterwards, as after the `jal`.
u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments = {}) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    ctx.gpr[2] = call_guest(rt, ctx, address, arguments);
    return ctx.gpr[2];
}
// The same with single-precision operands in f12-f15; v0 / v1 / f0 afterwards are the callee's.
GuestResult call_setf(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments,
                      std::initializer_list<float> float_arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    unsigned freg = 12u;
    for (const float argument : float_arguments) {
        if (freg <= 15u) ctx.fpr[freg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, address, arguments, float_arguments);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
inline u32 byte_u(Runtime &rt, u32 address) { return rt.memory().load8(address); }
inline void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
inline s32 signed_byte(Runtime &rt, u32 address) { return static_cast<std::int8_t>(rt.memory().load8(address)); }
// The `ins` instruction: `size` bits of `value` replace the same bits of `destination` from `position` up.
inline u32 insert_bits(u32 destination, u32 value, unsigned position, unsigned size) {
    const u32 mask = ((1u << size) - 1u) << position;
    return (destination & ~mask) | ((value << position) & mask);
}

// ---- 0x08900A38 ----

// 0x08900A38 (a0 = the object; the instruction words are byte for byte those of 0x089006DC): constructor of a 0x4B8-byte
// object. Three vtable words go to +0, +4, +8, then the member constructors run one after another on this + offset (each field
// is defaulted before or after its own constructor exactly where the asm stores it), 0x08BA1BA8 runs the one-time init of the
// global table it owns, and the body ends in a tail call to 0x089000CC with a0 = the object and v0 = the last call's result.

// ---- 0x088AA774 ----

// 0x088AA774 (a0 = object, a1 = a position vector, f12-f15 = four scale values): rebuilds the object's render block from the
// data record at word[word[a0+0x4C]+0x14]. The memset covers object+0x5C .. +0x2DC (0x280 bytes), and everything written after
// it is relative to s4 = object + 0xDC: the (at most 127) 4-word points at +0xDC (source stride 0x18, w = 1), the bit field
// word at +0x2D8 (the record's three signed row counts at bits 0/4/8, 12 and 16, the pair count at 20 and 25), the second row
// group at +0x1BC (stride 0x10 from data+0x184, the fourth word plus 0x08BAE7C8's answer), the byte pairs at +0x29C, the two
// 4-float vectors at +0x27C / +0x28C (relative to the position, w = 1) for 0x08BAE824, and finally the object's own defaults
// (0x80..0x88 from the position, 0x8C/0xA0/0xB4/0xBC = 1/scale, 0xC0/0xC4 = 0.5, 0xC8 = 0.05, halfword 0xDA = 1, byte 0x2DC =
// 1). v0 = 1, or 0 when the object has no record.

// ---- 0x08BE241C ----

// The ll/sc decrement of a shared holder's use count: stores old - 1, leaves v1 = the address, a0 = the old value and v0 = 1
// (the successful sc), and answers whether the count reached zero.
bool count_down(Runtime &rt, AllegrexContext &ctx, u32 address) {
    const u32 old = word(rt, address);
    put(rt, address, old - 1u);
    ctx.gpr[3] = address;
    ctx.gpr[4] = old;
    ctx.gpr[2] = 1u;
    return old == 1u;
}
// `lw v1, 0(holder); lw v0, offset(v1); jalr v0` with a0 = the holder; v0 / v1 / f0 afterwards are the callee's.
void call_vtable(Runtime &rt, AllegrexContext &ctx, u32 holder, u32 offset) {
    const u32 table = word(rt, holder);
    ctx.gpr[3] = table;
    call_indirect(rt, ctx, word(rt, table + offset), {holder});
}
// One member of a chain of shared holders: release the count at +4 and, when that was the last reference, run the object's
// vtable +8 virtual and then the second count at +8 and the +0xC virtual.
void release_holder(Runtime &rt, AllegrexContext &ctx, u32 holder) {
    if (holder == 0u) return;
    if (!count_down(rt, ctx, holder + 4u)) return;
    call_vtable(rt, ctx, holder, 8u);
    if (!count_down(rt, ctx, holder + 8u)) return;
    call_vtable(rt, ctx, holder, 0xCu);
}
// A string-ish block: its header sits 0xC bytes before the data (the shared empty header 0x08D75298 is never freed), and the
// reference count 4 bytes before the data decides whether 0x08B93554 frees it.
void release_string(Runtime &rt, AllegrexContext &ctx, u32 data, u32 scratch) {
    const u32 header = data - 0xCu;
    if (header == 0x08D75298u) return;
    if (static_cast<s32>(call_set(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) > 0) return;
    call_set(rt, ctx, 0x08B93554u, {header, scratch});
}

// 0x08BE241C (a0 = the object): destructor of a class holding a chain of shared holders: 0x84, 0x7C, 0x74, the string block at
// 0x50, 0x4C, 0x44, 0x3C and 0x2C are released, the vtable moves from 0x08CC6868 to 0x08CC6888 halfway and to 0x08CC3000 at the
// end, the last holder at 0x24 only releases its +8 count through the +0xC virtual, and the function then calls 0x08B64654(this)
// and returns that call's v0.

// 0x08C677D4 is deliberately not drafted: it is a formatted-output core (a format-string scan that hands wide characters to
// 0x08C59E34, runs 0x08C5B850/0x08C5F858 on the raw bytes, calls a vtable +0x30 writer and sizes dynamic stack buffers with
// `subu $sp, $sp, $v0`), and its exit value is a word of the stack slot at fp+0x8 that only a byte of it was stored into. Two
// drafters skipped it; drafting it without a gate run would only add another mismatch.

} // namespace
} // namespace new_batch_main_462
} // namespace gt::game

#define NEW462(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_462::name, gt::ReturnKind::kind)

// ---- from main-session batch 463 (draft 2361a6f668c904687f6143add2f0de1e2e6dddb8) ----
// New batch (main session 463): functions the recompiler emitted that had no decompiled body, hand-written as structured C
// from `tools.disasm` (no recompiler output was read). Every body keeps the original's order of calls and memory accesses
// (a store in a `jal`'s delay slot happens before the call, and the callee may read it), leaves v0 as the original leaves
// it on every exit path, and reproduces the frame a callee reads or writes through (GuestFrame).
//
// Two of these continue earlier drafts and carry the fix the differential gate asked for:
//   0x0895FA54 (draft 4428e4c, new_batch_main_27.cpp): the first table's byte is doubled (`sll v0, v0, 1` at 0x0895FAB4)
//     before the 1/3.6 factor. Without it every second word of the block came out half the original's (the gate's RAM
//     diff at object+0x12: original 0x42..2E.., decompiled 0x41..; a factor of two).
//   0x0888D9A8 (draft 6857839, new_batch_main_28.cpp): the last call is 0x088936DC, not 0x089936DC. The latter is not a
//     function entry, and the harness stopped there with "Unsupported Allegrex instruction ... invalid internal function
//     entry"; 0x088936DC is a two-instruction forwarder (`j 0x0889362C; lw a0, 0(a0)`).
// 0x08AFDCD8 had no body in the tree: the batch 90 draft (3cbd732) is the starting point, rewritten here to model every
// frame store the callees read through. Its gate run faulted at guest address 0x00000030, which is exactly the address of
// the `swc1 f0, 0x30(record)` store with a zero record: 0x08B01F0C answers 0 when it creates nothing, and the original
// (`beqz v0 -> 0x08AFE08C`) ends the walk there instead of touching the record.
// No names: none of these has evidence for one.
//
// Not drafted: 0x088F82D0 (238 instructions). It is a ~90-operation VFPU pass (lv.s, vsub.q, vdot.t, vexp2.t, vscl.q,
// vone.q, vdiv.s over columns C000-C030 / E000-E030, with mfc1/mtc1 round trips) whose declared row reads the VFPU
// register file through transposed (E) and scalar (S) operands; the gate compares the whole VFPU state and the ctrl words,
// so a hand draft of it is not something to hand in blind (both earlier drafters skipped it too). 0x0895FA54 covers the
// same curve-table family without VFPU.
//
// Audit notes (the tools flag these by address order, not by flow):
//   tools.sp_loads lists func_08AFDCD8's `lw s6, 0x168(sp)` (0x08AFDD1C): that is the third stack argument, modelled as
//   `mask = word(rt, entry + 8u)` (entry is sp before GuestFrame lowers it), not a reload of a callee-saved save.
//   tools.arg_reads lists 0x0888A878 (a2/a3 at 0x0888A880-0x0888A894): it only writes those registers with lwl/lwr
//   pairs, both halves written before the first read, so the incoming values never show. It also lists 0x088DA1C8 (a3 at
//   0x088DA20C), a loop counter that 0x088DA238 clears before the first read on every path that reaches the loop.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_463 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call whose argument registers are set like the original sets them before its `jal` (a0-a3, t0-t3 in order, so a
// callee that reads one of them sees this call's value and not a previous callee's leftover); v0 afterwards holds its result.
u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// The same for a call whose v1 the caller reads (a 64-bit answer split over v0 / v1).
GuestResult call_full(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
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

inline u32 byte_at(Runtime &rt, u32 address) { return rt.memory().load8(address); }
inline u32 half_at(Runtime &rt, u32 address) { return rt.memory().load16(address); }
inline void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
inline void put_half(Runtime &rt, u32 address, u32 value) {
    rt.memory().store16(address, static_cast<std::uint16_t>(value));
}
inline s32 signed_byte(Runtime &rt, u32 address) { return static_cast<std::int8_t>(rt.memory().load8(address)); }
inline s32 signed_half(Runtime &rt, u32 address) { return static_cast<std::int16_t>(rt.memory().load16(address)); }

// ---------------------------------------------------------------------------------------------------------------
// 0x0895FA54 (a0 = a parameter block, a1 = a selector): fills the block from the tables at 0x08CDE508 — the byte count at
// +0x23 selects rows of the speed tables at 0x08CDE52C / 0x08CDE534 (the first one doubled, `sll v0, v0, 1`, times
// 1/3.6; the second times 1/1000), then 0x08946734(object, rows, object+0xC, object+0x2C, 0, 0) normalises them. Two rows
// of the tables at 0x08CDE514 / +6 / +0xC give 0x50 / 0x58 / 0x60 (times 0.005), the bytes at +0x11 / +0x17 / +0x1D the
// same factor, and +0x4C / 0x134 / 0x138 / 0x13C / 0x140 / 0x144 scale factors from the bytes at +0x34 / +0x1E / +0x1F /
// +0x20 / +0x21 / +0x22. A 24-row pass over the byte tables at 0x08CDE540 / 0x08CDE558 fills 0x74, 0xD4, 0x148, 0x1A8,
// 0x208 (stride 4) and 0x268, 0x280 (stride 1); a selector of 3 maps row 5 of that pass to row 15 (row 2 of the table
// walk). v0 = the byte at +0xC8 of the pass's last row (23).

// ---------------------------------------------------------------------------------------------------------------
// 0x0888D9A8 (a0 = object, a1 = handed to 0x088D62FC, a2 = the request). One request entry of the object's table at +0x34
// (168 bytes each, entries at +0xD78; ids at +0x1018; 432-byte counters at +0x1560): the entry's state is copied to a
// stack block, patched from the request, run through the id lookups, and copied back. sp+0..sp+8 is the three-word
// argument block the update calls take; `fresh` is the request's byte at +5.
void update_entry(Runtime &rt, AllegrexContext &ctx, u32 self, u32 argument, u32 request, u32 stack) {
    const u32 buffer = stack + 0x10u;                                // s7
    const s32 index = signed_half(rt, request);                      // s2
    const u32 table = word(rt, self + 0x34u);                        // v1, re-read where the asm does
    const u32 offset = static_cast<u32>(index) * 168u;               // sll/subu chain at 0x0888DA00
    const u32 holder = word(rt, self + 4u);
    // 0x0888D9F4: the state comes out of the table entry into the stack block.
    call_set(rt, ctx, 0x0888A878u, {buffer, table + offset + 0xD78u});
    // 0x0888DA20: patch the block: a flag byte, the request's halfword, a count of one, and the counter byte.
    const s32 byte4 = signed_byte(rt, request + 4u);
    const s32 byte5 = signed_byte(rt, request + 5u);
    const u32 half2 = half_at(rt, request + 2u);
    const u32 old_counter = byte_at(rt, buffer + 0x13u);
    const u32 fresh = byte5 != 0 ? 1u : 0u;  // s4: `sltu s4, zero, v0`
    u32 counter_byte = (static_cast<u32>(byte4) + 1u) & 0xFFu;
    if (fresh != 0u) counter_byte = 0u;  // movn
    put8(rt, buffer + 0x11u, 1u);
    const u32 count = old_counter + 1u;  // a0
    put8(rt, buffer + 0x13u, counter_byte);
    put_half(rt, buffer + 0x14u, half2);
    put8(rt, buffer + 0x12u, fresh);
    // 0x0888DA54: a new request carries its own 64-bit pair (sign-extended from its word at +8), an old one keeps the block's.
    u32 pair_low;
    u32 pair_high;
    if (fresh != 0u) {
        pair_low = word(rt, request + 8u);
        pair_high = static_cast<u32>(static_cast<s32>(pair_low) >> 31);
    } else {
        pair_low = word(rt, buffer + 0x20u);
        pair_high = word(rt, buffer + 0x24u);
    }
    put(rt, buffer + 0x20u, pair_low);
    put(rt, buffer + 0x24u, pair_high);
    // 0x0888DA90: `count` words from the request's +0x10 and `count` halfwords from its +0x50 into the block.
    if (static_cast<s32>(count) > 0) {
        for (u32 i = 0u; i < count; ++i) {
            put(rt, buffer + 0x28u + i * 4u, word(rt, request + 0x10u + i * 4u));
            put(rt, buffer + 0x68u + i * 4u,
                static_cast<u32>(signed_half(rt, request + 0x50u + i * 2u)));
        }
    }
    // 0x0888DAB4: the entry's id, then either the state it already had (a new request) or its stored one.
    const u32 moved = call_set(rt, ctx, 0x088DA788u, {holder, static_cast<u32>(index)});  // s3
    const u32 request_word = word(rt, request + 0x70u);
    if (fresh != 0u) {
        const u32 entry = table + offset + 0x1018u;
        // 0x0888DAE8: the stored pair decides whether the request replaces it (the byte at +0x1C35 flips the sense).
        if (byte_at(rt, entry + 0x11u) != 0u) {
            const u32 stored_low = word(rt, entry + 0x20u);
            const u32 stored_high = word(rt, entry + 0x24u);
            bool replace;
            if (stored_low == pair_low && stored_high == pair_high) {
                replace = false;  // the same pair: nothing to write back
            } else {
                bool flag;  // a1
                if (pair_high < stored_high) flag = true;
                else if (pair_high != stored_high) flag = false;
                else flag = pair_low < stored_low;
                replace = byte_at(rt, table + 0x1C35u) != (flag ? 1u : 0u);
            }
            if (replace) {
                call_set(rt, ctx, 0x0888A878u, {entry, buffer});
                call_set(rt, ctx, 0x0888AF70u, {table, buffer});
            }
        }
        // 0x0888DB48: the argument block, then the update of the moved entry (s3).
        put(rt, stack, static_cast<u32>(index));
        put(rt, stack + 4u, request_word);
        put(rt, stack + 8u, static_cast<u32>(signed_half(rt, request + 2u)) + 1u);
        put(rt, moved + 0x38u, call_set(rt, ctx, 0x088D2774u, {word(rt, holder + 0x618u), stack, holder}));
        call_set(rt, ctx, 0x088D0934u, {moved, static_cast<u32>(byte4), request_word});
        call_set(rt, ctx, 0x088D097Cu, {moved, word(rt, request + 8u)});
        put(rt, moved + 0x194u, request_word);
        put(rt, moved + 0x70u, request_word);
        // 0x0888DBB4: the counter by index, wrapped to a halfword; its remainder modulo 100 picks the slot at +0x1C.
        const u32 counter = table + static_cast<u32>(index) * 432u + 0x1560u;
        const u32 wrapped = static_cast<u32>(signed_half(rt, counter + 2u) + half_at(rt, request + 2u));
        put_half(rt, counter + 4u, wrapped);
        const s32 slot = static_cast<s32>(wrapped - 1u);
        put(rt, counter + 0x1Cu + static_cast<u32>(slot % 100) * 4u, pair_low);
    } else {
        // 0x0888DC1C: an old request only fills the argument block and refreshes the moved entry once.
        put(rt, stack, static_cast<u32>(index));
        put(rt, stack + 4u, request_word);
        put(rt, stack + 8u, static_cast<u32>(signed_half(rt, request + 2u)));
        put(rt, moved + 0x38u,
            call_set(rt, ctx, 0x088D26B4u, {word(rt, holder + 0x618u), stack, static_cast<u32>(byte4)}));
        call_set(rt, ctx, 0x088D0934u, {moved, static_cast<u32>(byte4), request_word});
    }
    // 0x0888DC58: the block goes back, then the two id lookups must agree before the last call.
    call_set(rt, ctx, 0x0888A878u, {table + offset + 0xD78u, buffer});
    call_set(rt, ctx, 0x0888AD94u, {table, static_cast<u32>(index), buffer});
    if (call_set(rt, ctx, 0x088D62FCu, {argument}) != 0u) return;
    if (call_set(rt, ctx, 0x088DA1C8u, {holder, static_cast<u32>(index)}) != 1u) return;
    const u32 first = call_full(rt, ctx, 0x0888CAFCu, {self, static_cast<u32>(index), fresh, 1u}).v0;
    const u32 second = ctx.gpr[3];  // v1 of that call, compared at 0x0888DD20
    put(rt, stack, first);
    put(rt, stack + 4u, second);
    put(rt, stack + 0xC0u, first);
    put(rt, stack + 0xC4u, second);
    u32 selected;
    if (fresh != 0u) {
        selected = word(rt, word(rt, holder + 0x618u) + 0x20Cu);
    } else {
        // 0x0888DCE8: (index * 12 - 0xC) picks the slot, and the load at +0xC of it is the entry at index * 12.
        const u32 slot_index = word(rt, moved + 0x2Cu);
        selected = word(rt, word(rt, holder + 0x618u) + slot_index * 12u);
    }
    if (call_set(rt, ctx, 0x08918438u, {word(rt, self + 8u), selected, 0u}) == 0u) return;
    if (second != 0u) return;
    call_set(rt, ctx, 0x0888B24Cu, {self, 0u, 0u, stack});
}

// 0x0888DD40: v0 = the request's byte at +5 (sign-extended); when it is set, 0x088936DC(self->+0x18) answers instead.
void finish_request(Runtime &rt, AllegrexContext &ctx, u32 self, u32 request) {
    const u32 flag = static_cast<u32>(signed_byte(rt, request + 5u));
    ctx.gpr[2] = flag;
    if (flag != 0u) ctx.gpr[2] = call_set(rt, ctx, 0x088936DCu, {word(rt, self + 0x18u)});
}


// ---------------------------------------------------------------------------------------------------------------
// 0x08AFDCD8 (a0 = object, a1/a2/a3/t1/t3 = passed on, t0 = the vector table, t2 = the other object, stack +0 = the slot
// index of the other object, +4 = a word the record creator writes, +8 = a mask of vector indices to skip): walks the pairs
// of vector indices in the other object's slot (+0xD8 + index * 0x200 + 0x80, the 5-bit count at +0x1FC), and for each
// pair not masked out builds a segment from the two vectors, has 0x08B032A8 / 0x08B036F8 place it, clamps the parameter at
// frame +0x2C, and has 0x08B01F0C create the record (its 0 means the walk ends). v0 = the word at stack +4 on every path.

} // namespace
} // namespace new_batch_main_463
} // namespace gt::game

#define MAIN463(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_463::name, gt::ReturnKind::kind)

// ---- from main-session batch 464 (draft 7db1513b18fa9928bdd97cac72b0ecdde62d5242) ----
// New batch, main session 464: three large functions drafted from `tools.disasm` as structured C. Two are re-drafts of
// earlier, gate-mismatching drafts (0x089DA994, 0x0886ECD4); the third (0x08A4E198) was skipped twice as too hard and is
// written here for the first time. Hand-written: no recompiler output was copied. No names: none has evidence yet.
//
// The three fixes the earlier gate runs pointed at:
//   0x089DA994  the selector that is neither 0 nor 1 returns v0 = 0xFFFF (the `ori v0, zero, 0xFFFF` in the bnez's delay
//               slot at 0x089DAD3C), not the entry's 1; the eleven-word table at 0x08CDEAB8 reads 0x08C8CC28 downwards in
//               steps of 4 (the old draft had steps of 8), stored in steps of 8.
//   0x0886ECD4  the third command tag is 0x414E494D ("ANIM"), not "DCIM": its handler is the tail at 0x0886EE88, and the
//               fall-through exit leaves that same constant in v0.
//   0x08A4E198  new; the count is accumulated at the exact points the asm adds to s3 (the loop-top parse, a second parse
//               inside the '%'-command and the '[' handlers, and the +1/+2 offsets those handlers add).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_464 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

// A guest call; afterwards v0 holds its result, as after the original's `jal`.
u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// The same, keeping the callee's v1 too: 0x08A4E198 stores that word's low half into the pair it hands on, and the
// original's `sh v1` after the `jal` reads the callee's v1, never a value it loaded before the call.
GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

// A guest call with float arguments in $f12..; returns v0 and leaves v0/v1/f0 as the callee left them.
u32 call_floats(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                std::initializer_list<float> float_arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, float_arguments);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

u32 byte_at(Runtime &rt, u32 address) { return rt.memory().load8(address); }
void put_half(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }

// ------------------------------------------------------------------------------------------------------------------
// 0x089DA994 (selector = a0, id = a1): an engine table setup chosen by the two arguments.
//   selector 1, id 0xFFFF: constructs the two statics at 0x08CF5428 / 0x08CF5400, hands the 0x1C0-byte descriptor at
//   0x08CF531C to 0x08A92114, fills 0x08CDEAB8 from eleven words of 0x08C8CC00..0x08C8CC28, passes the 0x0B-entry table
//   to 0x08B2095C, registers a callback pair with 0x0897D534 and then twelve (name, value) pairs through 0x08C0645C;
//   v0 is the last registration's result.
//   selector 0, id 0xFFFF: destroys 0x08CF5400 and tail-calls the destructor of 0x08CF5428.
//   Anything else: v0 = 0xFFFF (selectors 0 and 1 with another id, and every other selector).
// The arguments are only compared, never dereferenced.

// ------------------------------------------------------------------------------------------------------------------
// 0x08A4E198 (self = a0, input = a1): a text-command walker. word(self + 0x20) is the parser state (0x08A4DF6C reads
// one token and stores the consumed length at its a1), byte(self + 0x24) a flag; word(state + 0x70) keeps the latest
// token. Each step parses the lookahead, accumulates the consumed lengths, and dispatches on the token just read: '%'
// (0x25) and '#' (0x23) begin a command whose lookahead (0x25, 0x42 'B', 0x43 'C', 0x5B '[') picks a handler, and the
// '[' handler looks at the input byte. A handler that answers non-zero stops the walk with -1; a parse returning 0 ends
// it with the accumulated count, v0.

// ------------------------------------------------------------------------------------------------------------------
// 0x0886ECD4 (self = a0, arg = a1, command = a2): a camera/scene command dispatcher. a0 is the scene object, a1 an
// object whose first word leads to a callback, a2 the command text. The command is reduced to a four-character tag
// (0x08AC2690) and dispatched: DCOP, DCOT, CMOF and ANIM read two token payloads off the stack and hand them on,
// POSX/POSY/POSZ read two positions, CAMS copies three scalars into the scene at +0x7C/+0x80/+0x84. v0 is the entry
// guard's non-zero result, otherwise the tag constant a failed comparison left in v0, or the last handler's result.

// DCOP / DCOT / CMOF: token 0 into one stack buffer, its payload into [sp] through 0x08AC2910, token 1 into a
// second buffer, its payload into [sp + 0x3C] through 0x08AC2A8C, then the scene, the payload byte and the
// second payload to `target`. v0 = target's result.
void dispatch_token_pair(Runtime &rt, AllegrexContext &ctx, const GuestFrame &frame, u32 self, u32 command,
                         u32 first_offset, u32 second_offset, u32 target) {
    const u32 first = frame.at(first_offset);
    call_set(rt, ctx, 0x08AC2730u, {first, command, 0u});
    call_set(rt, ctx, 0x08AC2910u, {first, frame.at(0u), 0u});
    call_set(rt, ctx, 0x08AC26DCu, {first});
    const u32 second = frame.at(second_offset);
    call_set(rt, ctx, 0x08AC2730u, {second, command, 1u});
    call_set(rt, ctx, 0x08AC2A8Cu, {second, frame.at(0x3Cu), 0u});
    call_set(rt, ctx, 0x08AC26DCu, {second});
    call_set(rt, ctx, target,
         {word(rt, self + 0x70u), rt.memory().load8(frame.at(0u)), word(rt, frame.at(0x3Cu))});
}

// POSX / POSY / POSZ: the same two-token read into two stack slots; the second token's payload pointer (v0 of
// 0x08AC2900) goes to 0x0886CBE8 with the scene part.
void dispatch_position(Runtime &rt, AllegrexContext &ctx, const GuestFrame &frame, u32 self, u32 command,
                       u32 first_offset, u32 second_offset) {
    const u32 first = frame.at(first_offset);
    call_set(rt, ctx, 0x08AC2730u, {first, command, 0u});
    call_set(rt, ctx, 0x08AC28E8u, {first});  // a float the original drops
    const u32 second = frame.at(second_offset);
    call_set(rt, ctx, 0x08AC26DCu, {first});
    call_set(rt, ctx, 0x08AC2730u, {second, command, 1u});
    const u32 payload = call_set(rt, ctx, 0x08AC2900u, {second});
    call_set(rt, ctx, 0x08AC26DCu, {second});
    call_set(rt, ctx, 0x0886CBE8u, {word(rt, self + 0x1Cu), frame.at(0x40u), payload});
}

// ANIM: with the object part present, the callback at word(word(a1) + 0xC) runs with the command's token length,
// then the scene's byte +0x7C is cleared, a bitfield in the stack word at +0x40 is set to 2 and the pair goes on
// to 0x0886F854 / 0x0886F894. v0 is the tag when the second object part is null, else 0x0886F894's result.
void dispatch_image(Runtime &rt, AllegrexContext &ctx, const GuestFrame &frame, u32 self, u32 arg, u32 command,
                    u32 part2, u32 part5) {
    if (part5 == 0u) {
        ctx.gpr[2] = 0x414E494Du;  // "ANIM"
        return;
    }
    if (part2 != 0u) {
        const u32 callback = word(rt, word(rt, arg) + 0xCu);  // read in the 0x08AC26BC call's delay slot
        const u32 length = call_set(rt, ctx, 0x08AC26BCu, {command});
        (void)call_floats(rt, ctx, callback, {arg, length}, {});
        const u32 scene = word(rt, self + 0x70u);
        ctx.fpr[12] = float_at(rt, scene + 0x80u);
        ctx.fpr[13] = ctx.fpr[0];
        ctx.fpr[14] = float_at(rt, scene + 0x84u);
        call_floats(rt, ctx, 0x088725E4u, {part2, rt.memory().load8(scene + 0x7Cu)},
                    {ctx.fpr[12], ctx.fpr[13], ctx.fpr[14]});
    }
    const u32 scene = word(rt, self + 0x70u);
    rt.memory().store8(scene + 0x7Cu, 0u);
    const u32 flags = word(rt, frame.at(0x40u));
    put(rt, frame.at(0x40u), (flags & ~0xE0u) | (2u << 5));
    call_set(rt, ctx, 0x0886F854u, {frame.at(0x40u), arg, command});
    call_set(rt, ctx, 0x0886F894u, {part5, frame.at(0x40u)});
}


} // namespace
} // namespace new_batch_main_464
} // namespace gt::game

#define NEWMAIN464(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_464::name, gt::ReturnKind::kind)

// ---- from main-session batch 465 (draft b3fb0f15a85d6ce6a35af231d8f50095c6f5d001) ----
// New batch, main session 465: two long functions whose first drafts mismatched the original in the gate, written again from
// `tools.disasm` as structured C. No names: none of the two has evidence for one; the comments describe the access shapes.
//
// What the gate saw on the first draft, and where this draft differs:
// - 0x08B02938 (commit 1e0dfee): "RAM at 0x09ED537C: original 63, decompiled F8" — that address is `container + 0x1C`, and
//   the draft wrote ONE index there. The asm computes two different ones with the same `sra 4` / `mult 0xEEEEEEEF` trick: the
//   index relative to `word(container + 0)` goes into the 2-byte list at +0x2C (0x08B02D30), and the index relative to
//   `*(word(container + 0x24))` into the halfwords at +0x1C / +0x1E (0x08B02CF8). The draft used the first one for both.
// - 0x088FD508 (commit 720e308): "v0: original 0x00000000, decompiled 0x00000001" with a2 = 0 — the first draft returned
//   0x089624FC's answer on that path. The asm zeroes v0 in the *delay slot* of `beqz $v0` (0x088FD544, a plain branch, so the
//   slot always runs), so `beqz $s1` at 0x088FD548 leaves the epilogue with v0 = 0. The rest of the body is the draft's,
//   re-read against the asm: the pair of `lw $a1, 0x4(...)` / `lw $a2, 0x0(...)` globals the 0x08BBC08C call passes in a1/a2
//   is now passed explicitly.
//
// Not drafted: 0x08C66844 (306 instructions, a number formatter). It addresses its locals through a frame pointer and a
// variable-length stack (`subu $sp, $sp, $ins(...)` at five sites, one of them inside a loop, plus an accumulated 0x100-byte
// table at fp + 0x20) and hands those buffers to its callees through a3/t2/t3. Reproducing the alloca'd buffers exactly is a
// precondition for every callee's behaviour and I could not pin it down with confidence: skipped, not guessed.
//
// tools.literal_check: 0xEEEEEEEF in 0x08B02938 needs `--allow 0x08B02938:0xEEEEEEEF` — the asm builds it as `lui $v1, 0xEEEE`
// then `ori $a1, $v1, 0xEEEF`, a pair into a register other than the lui's, which the tool cannot pair up.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_465 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;
using s16 = std::int16_t;

// A guest call whose v0 / v1 / f0 stay in the registers as the original's `jal` leaves them.
GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    return call_keep(rt, ctx, target, arguments).v0;
}
// `lw v0, offset(vtable); jalr v0`: v1 holds the vtable the slot came from, as the original loads it.
GuestResult virtual_call(Runtime &rt, AllegrexContext &ctx, u32 vtable, u32 offset, std::initializer_list<u32> arguments) {
    const u32 target = word(rt, vtable + offset);
    ctx.gpr[3] = vtable;
    ctx.gpr[2] = target;
    return call_keep(rt, ctx, target, arguments);
}
inline u32 half_u(Runtime &rt, u32 address) { return rt.memory().load16(address); }
inline u32 byte_u(Runtime &rt, u32 address) { return rt.memory().load8(address); }
inline void put16(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }
// The ll / sc counters, one thread: a load, an add and a store. A decrement leaves the old value in a0 (its answer) and v0 = 1
// (the sc's success flag); the caller compares the old value, as the originals' `bne`/`bnel $a0, 1` does.
u32 atomic_decrement(Runtime &rt, AllegrexContext &ctx, u32 address) {
    const u32 old = word(rt, address);
    put(rt, address, old - 1u);
    ctx.gpr[3] = address;
    ctx.gpr[4] = old;
    ctx.gpr[2] = 1u;
    return old;
}
void atomic_increment(Runtime &rt, AllegrexContext &ctx, u32 address) {
    put(rt, address, word(rt, address) + 1u);
    ctx.gpr[3] = address;
    ctx.gpr[2] = 1u;
}
// The 0xF0-byte element copy: 16-byte chunks, the loads of a chunk before its stores (0x08B02A4C / 0x08B02C7C).
void copy_record(Runtime &rt, u32 destination, u32 source) {
    for (u32 offset = 0u; offset < 0xF0u; offset += 0x10u) {
        const u32 first = word(rt, source + offset);
        const u32 second = word(rt, source + offset + 4u);
        const u32 third = word(rt, source + offset + 8u);
        const u32 fourth = word(rt, source + offset + 0xCu);
        put(rt, destination + offset, first);
        put(rt, destination + offset + 4u, second);
        put(rt, destination + offset + 8u, third);
        put(rt, destination + offset + 0xCu, fourth);
    }
}

// 0x08B02938 (a0 = a container of 0xF0-byte elements, a1 = the element to copy in): inserts or appends one element and
// returns it (0 when an append lands at the container's null end). The halfword at +0x0C is the selector: -1 appends (the
// element goes to the end pointer at +4 when it differs from the limit at +8; a null end stores the literal size 0xF0 as the
// new end, an end equal to the limit asks 0x08C48488(container, end, value) to grow the vector and copy), anything else copies
// the element into the slot at `*(word(container + 0x14)) + selector * 0xF0` (a negative selector leaves the slot at 0 and the
// element at 0, and the copy then faults — as it does in the original). 0x08C48120(frame + 0x60, container + 0x0C,
// frame + 0x14) runs between, with the three iterator-shaped blocks at frame + 0x04 / 0x38 / 0x48 it reads; the two words it is
// handed from frame + 0x44 and frame + 0x34 are dead stack the original copies from the same slots.
//
// Both paths meet in the same tail: the old selector goes to element + 0xE8, the element's index (the `>> 4` times 15's
// inverse modulo 2^32, i.e. a division by 0xF0) is written through a halfword pair (+0x1E when the first was -1, then +0x1C)
// and the count at +0x20 rises; when bit 7 of the value's +0xE2 is clear the index goes into the 2-byte list at +0x2C
// (0x08C47EA4 grows it; a null end stores 2 as the new end without the store).

// 0x088FD508 (a0 = self, a1 = source, a2 = other): installs a new counted pair on self and a delegate. 0x089624FC(source,
// source, other) decides first (zero returns 0), and a null `other` returns 0 as well — the delay slot of that test zeroes v0.
// `other` answers virtual word 0x38 (v1 holds its vtable); two -1 answers return 0. A 0x548-byte object is allocated
// (0x08B62344), constructed by 0x088FCA30(object, source, other, 0) and given the vtable 0x08CC51A8; a 0x10-byte holder takes
// 0x08CC51B8 with the counts 1 / 1 and the object at +0x0C, and 0x08B8E380(frame + 4, object, object, 1) runs on it. The pair at
// self + 0x10 / 0x14 is replaced (the previous holder released through its counted vtable words 8 / 0x0C), the global pair at
// 0x08C8A4E8 is handed to 0x08BBC08C(frame + 8, ...), and the new object's owner word at +4 is locked (0x08B34888) and its
// +0x2C counter read: not zero builds a 0x14-byte node 0x08CC51D0 and links it into the owner's list at +0x34 / +0x38 (with the
// guarded static block 0x08D76498 behind the byte 0x08D761B8), zero invokes the delegate 0x08BBC08C answered with, where bit 0
// of its second word picks a member-function slot and the second word halved is the `this` adjustment. The owner is unlocked
// (0x08B34B24) and the holder released twice more. v0 = 1 on every later exit, 0 on the two early ones.
} // namespace
} // namespace new_batch_main_465
} // namespace gt::game

#define MAIN465(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_465::name, gt::ReturnKind::kind)

