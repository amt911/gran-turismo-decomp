// New batch main 184 (main session): functions no src/ file defines or registers, written by hand from
// `tools.disasm` as structured C. Draft batch, not yet verified by the differential gate.
// Three shapes dominate and share a helper each:
//  - the *conditional copy assignment* (14 instances, 0x30-byte frame): a0 = the destination holder, a1 = a source
//    holder whose word is the object; an accessor builds a handle from (a0, 0), a comparison call decides whether the
//    source word moves into the destination, and a temporary built on the stack is moved in when the comparison
//    answers zero. v0 = 1 when something was moved in, else 0.
//  - the *angle pair builders* (four instances at 0x08C53A04..0x08C53BFC): a0 = a parameter block of floats, three
//    output floats; one call clamps a value to [-1, 1], the next completes the angle, and a zero angle writes one
//    output to 0 and computes one angle, a non-zero one computes two.
//  - the *constructors/destructors* at 0x0887AFB4, 0x089C9528, 0x08A13E70/0x08A13F1C and 0x08A142C8: a vtable store,
//    a run of member calls and a tail call (the original's `j target` after the frame is popped).
// Skipped here: 0x08B7B2E4, 0x08B7B34C and 0x08B17104 are setjmp/longjmp-shaped (they store or reload s0-s7, sp, fp,
// ra and f20-f31 in a record), which does not decompile into a call without modelling the guest's own return address.
// No names: none of these has evidence. Branches the routes may not take were compared with the asm by hand; the
// delay-slot notes are on each body.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "gt/vfpu.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_184_p16 {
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
// The same leaving v0/v1/f0 as the callee left them (the float helpers below read the callee's f0 and keep v0/v1).
GuestResult call_keepf(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                       std::initializer_list<float> float_arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, float_arguments);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

// --- the conditional copy assignment (0x08A5BAD8 / 0x08A76F20 / 0x08A76AA0 / 0x08A5B9EC) ---
// a0 = the destination holder, a1 = the source holder. The source word at +0 is the object: null moves null into the
// destination and answers 1. Otherwise `accessor(a0, 0)` builds a handle, 0x08A76F20(object, handle) answers whether
// the source's object can be adopted (non-zero: 0x08A5BAD8(destination, source word) and 1), and the fallback builds
// a temporary at sp (0x08A76AA0), moves its word into the destination when it is not null (answering 1) and releases
// it (0x08A5B9EC). v0 = the flag the original keeps in s3.
void assign_from_holder(Runtime &rt, AllegrexContext &ctx, u32 accessor) {
    GuestFrame frame(ctx, 0x30u);
    const u32 destination = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    const u32 object = word(rt, source);
    if (object == 0u) {
        call(rt, ctx, 0x08A5BAD8u, {destination, 0u});
        ctx.gpr[2] = 1u;
        return;
    }
    const u32 handle = call(rt, ctx, accessor, {destination, 0u});
    if (call(rt, ctx, 0x08A76F20u, {object, handle}) != 0u) {
        call(rt, ctx, 0x08A5BAD8u, {destination, word(rt, source)});
        ctx.gpr[2] = 1u;
        return;
    }
    // 08A76AA0 sets its own a1 (lui a1, 0x08CF6ED8): the original leaves the previous callee's a1, which it ignores.
    call(rt, ctx, 0x08A76AA0u, {frame.at(0)});
    u32 moved = 0u;
    if (word(rt, frame.at(0)) != 0u) {
        call(rt, ctx, 0x08A5BAD8u, {destination, word(rt, frame.at(0))});
        moved = 1u;
    }
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0)});
    ctx.gpr[2] = moved;
}

// --- the vtable constructors/destructors ---

// 0x08B54104 (VFPU): v0 = the bit pattern of |m * (a0, 1) transformed by E100 twice| and f0 = f12 * that length.
// a0 = three words (a 3-vector), a1 = a 4x4 matrix in VFPU M200, a2 = a 4x4 matrix in VFPU M100. The result is the
// distance between the two transformed points, scaled by the incoming f12 (mul.s in the `jr $ra` delay slot).

// 0x0887AFB4 (a0 = an object): the vtable 0x08CBFDA8, a 0x56C-byte record allocated (0x08B62344) and built
// (0x0887AE54) into +4, and the global 0x08D753F0 stored at +8. When the byte at 0x08D753E8 is zero, 0x08B6441C
// decides: non-zero stores the shared 0x08CBFE28 at 0x08D753F0 and runs 0x08B64494 on it either way.
// v0 = the last call's result, or the address pair's `lui` half (0x08D70000) when the byte was already set.

// 0x0881EF0C (a0 = the output holder, a1 = a source the first callee keeps): 0x0881BD98 builds a handle at sp
// (checked against 0x08C98F48), 0x0881B068 resolves it, 0x0881AA7C reads a value, 0x08A950D0 builds a 0x10-byte
// record at sp+4 from that value, and 0x0881B324 takes the resolved object with the record's word at +0x14. The
// output is released (0x08A5BAD8) when it is not sp+4, then the record (0x08A5B9EC): v0 = that release's answer.
// `lw s0, 0x0(sp)` (tools.sp_loads) is the frame slot the first callee filled, not a register reload: it is the
// `word(rt, handle)` below.

// 0x088D0CCC (a0 = the output object, a1 = an index the first callee reads, a2 = a value): 0x088DCD28(a2, a1) names
// an object; its virtual at vtable +0x8C gives a count, and for every index below it the virtual at vtable +0x90
// runs: a non-zero answer increments the word at +0x5C of the output, a zero answer lowers the flag (s4) to 0. The
// byte at +0x5B becomes the flag, and v0 = the last virtual answer or the incremented counter.

// 0x088E649C (a0 = a holder, a1 = a byte): with the lock 0x08B344E0 taken on the first object's block at +0xEC, its
// virtual at vtable +0x50 (a1 = -1) answers an object whose byte at +0xA takes the value; unlocked with 0x08B3457C.
// When the second object at +4 exists the same runs on its block, and the work continues in the tail call
// 0x08B3457C on that block. v0 = 0 on the early return (the loaded +4 word).

// 0x089C9528 (a0 = object): the destructor. Store the vtable 0x08CBB888, trim the array at +0x14 through
// 0x08C012FC, point its words at +0x10 / +0xC at +0x18 and clear +8 / +0x14, run 0x089C946C, release the arrays at
// +0x48 (0x08C01C34), +0x40, +0x3C and +0x38, release +0x30 (0x08C00980), trim +0x14 again, 0x08A780B0, and
// continue in the tail call 0x08A5BC54(a0, 0x80, 4).

// 0x08A13E70 and 0x08A13F1C (byte-identical bodies; a0 = object): store the vtable 0x08CD0418,
// 0x08ACF184(word(0x08CFFAAC), 0), the byte at +0x41 becomes 1, then 0x08A1371C, 0x08B28C74(+0x10),
// 0x08B1B99C(word(+0x3C)), 0x08A12AE0, 0x08ACEF04(+0x240), 0x08B28BE0(+0x200), 0x08A19DD4(+0x178),
// 0x08A19DD4(+0x140), 0x08B241A0(+0xA0), 0x08C15D30(+0x5C), 0x08B28BE0(+0x10), and continue in the tail call
// 0x089C16C8(a0).
void construct_with_shared_registry(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 sub = self + 0x10u;
        put(rt, self, 0x08CD0418u);
        call(rt, ctx, 0x08ACF184u, {word(rt, 0x08CFFAACu), 0u});
        rt.memory().store8(self + 0x41u, 1u);
        call(rt, ctx, 0x08A1371Cu, {self});
        call(rt, ctx, 0x08B28C74u, {sub});
        call(rt, ctx, 0x08B1B99Cu, {word(rt, self + 0x3Cu)});
        call(rt, ctx, 0x08A12AE0u, {self});
        call(rt, ctx, 0x08ACEF04u, {self + 0x240u});
        call(rt, ctx, 0x08B28BE0u, {self + 0x200u});
        call(rt, ctx, 0x08A19DD4u, {self + 0x178u});
        call(rt, ctx, 0x08A19DD4u, {self + 0x140u});
        call(rt, ctx, 0x08B241A0u, {self + 0xA0u});
        call(rt, ctx, 0x08C15D30u, {self + 0x5Cu});
        call(rt, ctx, 0x08B28BE0u, {sub});
    }
    tail_call(ctx, 0x089C16C8u, {self});
}

// 0x08A142C8 (a0 = object, a1 = a string cell): lock 0x08B34888(object + 0xAC); the word at +0x108 is compared and
// set to 1 with an ll/sc pair, and a non-zero word yields the lock back through 0x08B34B2C first. 0x08B7C830
// copies 0x1F bytes of the cell (the word at +(a1)) into +0x18D, 0x08B34B24 unlocks, 0x08B28C74 runs on +0xD8, and the
// work continues in the tail call 0x08B28C44(object + 0xAC).
void func_08A142C8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 cell = ctx.gpr[5];
    {
        GuestFrame frame(ctx, 0x20u);
        const u32 lock = self + 0xACu;
        const u32 counter = self + 0x108u;
        call(rt, ctx, 0x08B34888u, {lock});
        // The original's ll/sc compare-and-set of the word at +0x108 to 1: a non-zero word yields the lock back
        // (0x08B34B2C) once and re-reads it, then the store-conditional runs while the word still matches. One guest
        // thread runs, so the round succeeds at once and a zero word is set without the yield.
        u32 expected = word(rt, counter);
        for (;;) {
            if (expected != 0u) {
                call(rt, ctx, 0x08B34B2Cu, {lock});
                expected = word(rt, counter);
            }
            const u32 observed = word(rt, counter);  // ll
            if (observed == expected) break;         // sc succeeds
            expected = observed;
        }
        put(rt, counter, 1u);
        call(rt, ctx, 0x08B7C830u, {self + 0x18Du, word(rt, cell), 0x1Fu});
        call(rt, ctx, 0x08B34B24u, {lock});
        call(rt, ctx, 0x08B28C74u, {self + 0xD8u});
    }
    tail_call(ctx, 0x08B28C44u, {self + 0xACu});
}

// 0x08C53A04 (a0 = the parameter block, a1/a2/a3 = float outputs): a2 takes the clamped value, a3 the second angle
// on the non-zero path, and a1 the final angle on both paths. f0 = the last 0x08B4A430 result.

// 0x08C53AAC (a0 = the parameter block, a1/a2/a3 = float outputs): a1 takes the clamped value, a2 the second angle on
// the non-zero path, and a3 the final angle on both paths.

// 0x08C53B54 (a0 = the parameter block, a1/a2/a3 = float outputs): a3 takes the clamped value (negated before the
// first call), a2 the second angle on the non-zero path, and a1 the final angle on both paths.

// 0x08C53BFC (a0 = the parameter block, a1/a2/a3 = float outputs): a1 takes the clamped value (negated before the
// first call), a3 the second angle on the non-zero path, and a2 the final angle on both paths.

// --- the conditional copy assignments, one per accessor ---

} // namespace
} // namespace new_batch_main_184_p16
} // namespace gt::game

#define MAIN184(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_184_p16::name, gt::ReturnKind::kind)
MAIN184(0x08A142C8u, func_08A142C8, Word);
