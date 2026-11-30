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
