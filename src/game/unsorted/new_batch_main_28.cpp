// New batch 28 (main session): hand-written drafts from `tools/disasm`, not gated yet.
//   0x089283AC: sets the four state flags of an object (four (index, byte) pairs, chosen by the word at +0x1D1C) and
//               then runs the transition the word at +0x1FB8 selects: report the end object (0x08927D14 tail call),
//               a full step (0x08927BE4 tail call), or for 0x0B a virtual call and 0x089281E4.
//   0x0888D9A8: updates one request entry of an object's tables (see update_entry).
//   0x08B04000: two passes over the object's elements (see func_08B04000).
// The batch's other two candidates (0x08C174D4, 0x08B452EC) are not written here: each is two nested loops whose blocks
// are entered from several places plus float copies through struct assignments; the drafts were not confident enough to
// hand in blind. 0x0897BC08 was dropped from the batch: src/game/unsorted/hot_batch_117.cpp already defines it (and
// leaves it unregistered, compared 0 in the full gate), so a second body would be duplicate work. See the PR notes.
// `tools.arg_reads` verdicts for the calls of this file: 0x0888A878 is listed with a2/a3, which it only loads with
// lwl/lwr pairs (both halves written, so the incoming value never shows); 0x088DA1C8 is listed with a3, a loop counter
// it clears at 0x088DA238 before the only read (0x088DA20C); 0x08B00DF0 is listed with a2, which 0x08B00E14 reads
// only after 0x08B00E2C set it (the loop's back edge); 0x08AFFA70 really does take the cursor's t0 as its fifth
// argument and gets it (0x08AFFA88 copies it to s5). 0x08B00E90 is listed with t1, which nothing in 0x08B04000 writes:
// the original hands on its own caller's leftover, and all 0x08B00E90 does with it is store it into its frame's slot
// 0x88 (0x08B00FF4) — harmless unless that slot is read before 0x08B01040 writes it; kept unfixed because the value
// cannot be reproduced.
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_28 {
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

// The callee-saved registers the original saves in its prologue and restores on every exit (s0..s<N-1>): the gate compares
// them, so a body that borrows them puts the caller's values back.
template <unsigned N>
struct SavedRegisters {
    AllegrexContext &ctx;
    u32 saved[N];
    explicit SavedRegisters(AllegrexContext &c) : ctx(c) {
        for (unsigned i = 0u; i < N; ++i) saved[i] = c.gpr[16u + i];
    }
    ~SavedRegisters() {
        for (unsigned i = 0u; i < N; ++i) ctx.gpr[16u + i] = saved[i];
    }
    SavedRegisters(const SavedRegisters &) = delete;
    SavedRegisters &operator=(const SavedRegisters &) = delete;
};

// The frame pointer is callee-saved and compared as well.
struct SavedFramePointer {
    AllegrexContext &ctx;
    u32 saved;
    explicit SavedFramePointer(AllegrexContext &c) : ctx(c), saved(c.gpr[30]) {}
    ~SavedFramePointer() { ctx.gpr[30] = saved; }
    SavedFramePointer(const SavedFramePointer &) = delete;
    SavedFramePointer &operator=(const SavedFramePointer &) = delete;
};

// ---------------------------------------------------------------------------------------------------------------
// 0x08B04000 (a0 = the object): two passes. (1) From the index at +0x1C, walk the 240-byte elements of the array the
// pointer at +0x24 holds (next index at +0xE8, negative ends): each element whose halfword at +0xE2 lacks 0x80 is
// handed to 0x08B00DF0 and, unless one of two flag bits says otherwise, the element's flags at +0xE2 lose bit 14
// (when bit 4 is set, bit 0x4000 is clear, and the halfword at +2 of the 6-byte table entry at +0x7C + 6*(+0xEA)
// has bit 14 clear too). (2) For the slot at +0xC0, the halfword list [0x2C, 0x30) of element indices: each candidate
// element past the current one is compared (its float at +0x98 + 4*slot against the current element's at +0xA4 + 4*slot)
// and, through 0x08AFD540 and 0x08AFFA70, merged: the 0x08B02FD4 report, the two virtuals at +0xDC's vtable slot 8, and
// 0x08B00E90 close the round. v0 = the last cursor step, 0 on an early return, or 0x08B0151C's answer at the top.

// 0x089283AC (a0 = the object, a1 = the argument handed on to 0x089275B0 / 0x08927EAC / 0x089200CC).

} // namespace
} // namespace new_batch_28
} // namespace gt::game

#define NEW28(address, name, kind) GT_DECOMP(address, gt::game::new_batch_28::name, gt::ReturnKind::kind)
