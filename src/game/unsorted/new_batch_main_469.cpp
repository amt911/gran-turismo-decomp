// New batch 469 (main session): functions that had no draft or whose draft mismatched in the gate, written by
// hand as structured C from `tools.disasm`. This is a draft: the differential gate has not run on it.
//
// 0x08B6300C is statically linked libstdc++ code (its address is only a slot of the .rodata vtable cluster at
// 0x08CDC010, beside the `St9exception` / `St13bad_exception` / `N9__gnu_cxx14recursive_initE` typeinfo), but
// the merge state machine below is transcribed from its own instructions. Two things in it cannot be checked
// statically and are the places to look first if its cases mismatch:
//   - Its two indirect calls pass 8 register arguments (a0-a3, t0-t3) *and* five stack words at the caller's
//     sp+0..+0x10; the callee reads and writes those words back (sp+0, +4, +8, +0xC are out words the code
//     reads after the call). They live in this frame at +0..+0x10 and are read back from guest memory.
//   - The vtable slot +0x20 calls (0x08B634FC / 0x08B63530) only set a0, a1, a3 and t0: a2 is the value the
//     asm leaves in it (word(sp+0) for the first, the knot's word(st+0) for the second), and t1/t2/t3 are the
//     leftovers of the slot +0x1C call (word(sp+0x3C), fp, sp). They are passed as such here.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_469 {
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

// 0x088046AC (a0 = selector, a1 = the mode word): the script-class registration table of one class, 21 rows.
// a0 = 1 with a1 = 0xFFFF builds it: for each row 0x08B1D5B0 (or 0x08B1D4DC with 2 for the one row that does
// not bind the same way) registers `row.object + 0x18` under `row.name`, then 0x08B1DDEC binds `row.object` to
// the common 0x08D68A94 with `row.second_name` and `row.object + 0x18`; the last row is a tail call. a0 = 0
// with a1 = 0xFFFF destroys the 21 objects at 0x08CE1450 + 0x28 * i in ascending order (the reverse of the
// build order) through the empty 0x08B1DE1C; the last one is a tail call. Any other selector, or any other a1,
// answers 0xFFFF (v0 = the delay slot's `ori` on those paths, and the tail callee's v0 on the two table
// paths). s0/s1/s2 only cache the table addresses' `lui` halves in the original and are put back before every
// exit; the frame is 0x10 bytes with ra/s2/s1/s0 at +0xC/+8/+4/+0.
namespace registrations_088046AC {
struct Row {
    u32 object;       // the object the second call binds; the first call registers object + 0x18
    u32 name;         // first call's a1 (the `2` of the 0x08B1D4DC row is its a1, not a name)
    u32 second_name;  // 0x08B1DDEC's a2
    bool add_two;     // the first call is 0x08B1D4DC(object + 0x18, 2) instead of 0x08B1D5B0(object + 0x18, name)
};
constexpr Row kRows[] = {
    {0x08CE1770u, 0x08C97760u, 0x08C97768u, false},
    {0x08CE1748u, 0x08C97760u, 0x08C97774u, false},
    {0x08CE1720u, 0x08C97784u, 0x08C97788u, false},
    {0x08CE16F8u, 0x08C977A0u, 0x08C977ACu, false},
    {0x08CE16D0u, 0x08C977A0u, 0x08C977C0u, false},
    {0x08CE16A8u, 0x08C977A0u, 0x08C977D4u, false},
    {0x08CE1680u, 0x08C977E8u, 0x08C977F4u, false},
    {0x08CE1658u, 0x08C977E8u, 0x08C9780Cu, false},
    {0x08CE1630u, 0x08C977E8u, 0x08C97824u, false},
    {0x08CE1608u, 0x08C9783Cu, 0x08C97860u, false},
    {0x08CE15E0u, 0x08C9786Cu, 0x08C97870u, false},
    {0x08CE15B8u, 0x08C9786Cu, 0x08C97880u, false},
    {0x08CE1590u, 0x00000002u, 0x08C97890u, true},
    {0x08CE1568u, 0x08C978A0u, 0x08C978A4u, false},
    {0x08CE1540u, 0x08C978B8u, 0x08C978C0u, false},
    {0x08CE1518u, 0x08C9786Cu, 0x08C978D0u, false},
    {0x08CE14F0u, 0x08C978E0u, 0x08C978E4u, false},
    {0x08CE14C8u, 0x08C978F4u, 0x08C978FCu, false},
    {0x08CE14A0u, 0x08C97910u, 0x08C97918u, false},
    {0x08CE1478u, 0x08C97928u, 0x08C97930u, false},
    {0x08CE1450u, 0x08C9793Cu, 0x08C97958u, false},
};
constexpr u32 kRowCount = 21u;
constexpr u32 kRegistered = 0x18u;    // the first call's object, row.object + 24
constexpr u32 kBinding = 0x08D68A94u; // the second call's a1 for every row
constexpr u32 kDestroyBase = 0x08CE1450u;
constexpr u32 kDestroyStride = 0x28u;
} // namespace registrations_088046AC

void func_088046AC(Runtime &rt, AllegrexContext &ctx) {
    using namespace registrations_088046AC;
    GuestFrame frame(ctx, 0x10u);
    const u32 saved_s0 = ctx.gpr[16];
    const u32 saved_s1 = ctx.gpr[17];
    const u32 saved_s2 = ctx.gpr[18];
    const u32 saved_ra = ctx.gpr[31];
    const auto leave = [&](u32 result) {
        ctx.gpr[16] = saved_s0;
        ctx.gpr[17] = saved_s1;
        ctx.gpr[18] = saved_s2;
        ctx.gpr[31] = saved_ra;
        ctx.gpr[2] = result;
    };
    const u32 selector = ctx.gpr[4];
    if (selector != 1u && selector != 0u) {
        leave(0xFFFFu); // the `ori v0, zero, 0xFFFF` in the bnez's delay slot
        return;
    }
    if (ctx.gpr[5] != 0xFFFFu) {
        leave(0xFFFFu);
        return;
    }
    if (selector == 1u) {
        for (u32 row = 0u; row + 1u < kRowCount; ++row) {
            const Row &entry = kRows[row];
            const u32 object = entry.object + kRegistered;
            if (entry.add_two) (void)call(rt, ctx, 0x08B1D4DCu, {object, entry.name});
            else (void)call(rt, ctx, 0x08B1D5B0u, {object, entry.name});
            (void)call(rt, ctx, 0x08B1DDECu, {entry.object, kBinding, entry.second_name, object});
        }
        // The last row: its registration is a `jal`, then the epilogue restores the registers and the work
        // goes on in the tail call (its `addiu sp` sits in the `j`'s delay slot, the frame is popped below).
        const Row &last = kRows[kRowCount - 1u];
        const u32 object = last.object + kRegistered;
        (void)call(rt, ctx, 0x08B1D5B0u, {object, last.name});
        ctx.gpr[16] = saved_s0;
        ctx.gpr[17] = saved_s1;
        ctx.gpr[18] = saved_s2;
        ctx.gpr[31] = saved_ra;
        tail_call(ctx, 0x08B1DDECu, {last.object, kBinding, last.second_name, object});
    } else {
        ctx.gpr[2] = 0xFFFFu;  // the destructors write no v0
        for (u32 index = 0u; index + 1u < kRowCount; ++index)
            (void)call(rt, ctx, 0x08B1DE1Cu, {kDestroyBase + index * kDestroyStride});
        const u32 last_object = kDestroyBase + (kRowCount - 1u) * kDestroyStride;
        ctx.gpr[16] = saved_s0;
        ctx.gpr[17] = saved_s1;
        ctx.gpr[18] = saved_s2;
        ctx.gpr[31] = saved_ra;
        tail_call(ctx, 0x08B1DE1Cu, {last_object});
    }
}

enum Stage : u32 {
    kStageKnotZeroF,
    kStagePermit,
    kStageMergeFrame4,
    kStageStoreAnswer,
    kStageAnswerDone,
    kStageMachine,
    kStageNextValue,
    kStageTests,
    kStageBelowFour,
    kStageRestart,
    kStageStoreState,
    kStageEntry,
    kStageSmallTest,
    kStageSmallOdd,
    kStageReadA2,
    kStageReadA2Negative,
    kStageTestNext,
    kStageNextOdd,
    kStageResume,
    kStageResumeNegative,
    kStageResumeTest,
    kStageLoop,
};

// 0x08B6300C (a0 = a character/record buffer, a1 = a signed mode or sentinel, a2, a3, t0, t1 and t2 = an end
// value, t3 = a state record): a merge state machine. The buffer holds a count at +0xC and `count` eight-byte
// entries from +0x10 (an object pointer at +0, a flags word at +4); the machine walks them from the last one
// back to the first, and for every entry calls the object's vtable slot +0x1C with
// (object, a1, a2, a3, t0, t1, end, sp) plus five stack words, then merges the callee's out words
// (sp+8 into st+8, sp+0xC as the new state, sp+0/sp+4 into st+0/st+4) through a knot of state tests, which
// either takes the next entry or ends the walk. A small second state machine over the <4 values the callee
// answers (s2/s3/s4, from st+0xC, the out state and the entry's flags) decides whether an entry is walked at
// all and where the walk resumes; both its slot +0x20 calls answer a replacement value. v0 is 0, 1 or the
// walk's accumulated answer (the frame word at sp+0x2C) on the exits the asm takes. The entry state also seeds
// merged state when the machine reaches the tests without having set s2 (the registers are callee-saved and
// read before their first write on those paths).
} // namespace
} // namespace new_batch_main_469
} // namespace gt::game

#define MAIN469(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_469::name, gt::ReturnKind::kind)
MAIN469(0x088046ACu, func_088046AC, Word);
