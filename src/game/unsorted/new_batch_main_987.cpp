// New batch main 987 (main-session draft, unverified): functions a previous draft or the gate saw mismatch, or that were
// skipped, rewritten from tools.disasm. Structured C: named typed locals, G[n] only at the call boundary, the delay slot
// before the call/branch, v0 as the asm leaves it on every exit path.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_987 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A `jal`: a0-a3/t0-t3 from `arguments`, and the callee's v0 / v1 / f0 / a1 kept as the machine leaves them (v1 is
// scratch and a1 is caller-saved, but the next call of the original sees exactly those values).
GuestResult invoke(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.gpr[5] = result.a1;
    ctx.fpr[0] = result.f0;
    return result;
}
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    return invoke(rt, ctx, target, arguments).v0;
}
// A `lw v0, slot(vtable); jalr v0`: v0 starts as the target, as the callee expects.
u32 call_slot(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    ctx.gpr[2] = target;
    return invoke(rt, ctx, target, arguments).v0;
}
// A call with float arguments ($f12, $f13, ...) whose $f0 is the answer.
float call_float(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                 std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.gpr[5] = result.a1;
    ctx.fpr[0] = result.f0;
    return result.f0;
}
u32 unsigned_byte(Runtime &rt, u32 address) { return rt.memory().load8(address); }

// 0x08A1CB1C (a0 = the object): 0x08ACB4F8(a0) first, then the word at +0x24 (a 0x8011xxxx kind) selects a small number
// through the binary decision tree the compiler built for the switch. `0x8011xxxx` kinds are negative as signed ints, so
// the tree's `slt` is a signed comparison: the 80801103C8 arm catches 0, 1 and 2 as well as the 0x3C9.. kinds. v0 = a1 =
// that number; v1 keeps the kind word.

// 0x08AFBFEC (a0 = a 12-byte xyz vertex array, a1..t1 = five indices): the four edge vectors from the vertex at a1 to the
// ones at a2, a3, t0 and t1 go into the frame, and 0x08AFBF8C folds them three times (frames at sp, sp + 0xC and sp + 0x18
// against sp + 0x24). The global block at 0x08D47308 holds a cached tolerance, refreshed once from the three values'
// magnitude times -1e-4 (0x08B6441C asks whether it needs computing, 0x08B64494 marks it done); the point counts as inside
// when each value lies between -tolerance and +tolerance. v0 = 1 or 0 on every exit.

// 0x08B114CC (a0 = the owner, a1 = the object): 0x08B0DD88(a1) gates everything. The object's state at +0x7C then picks a
// virtual slot of the owner's vtable (0,1: an owner slot +0x48 whose zero answer turns into 0x08B10B38 and the object's own
// slot +0x1C; 2/3, 4, 5, 6, 7, 8/9, 10/11, 13: owner slots +0x4C/+0x50/+0x64/+0x54/+0x58/+0x5C/+0x60/+0x70; 12 and anything
// past 13: state 2 at +0xA8), each followed by 0x08B114A4. Two flags then choose 0x08B11434 or 0x08B10CC4, +0xA8 is bumped
// to 1, 0x08B10A40 runs when the owner branch was not the object one, and after 0x08B34B24 the object's slot +0x24 is the
// tail call. v0 = the last callee's, as the tail call replaces the return.

// 0x08A155B8 (a0 = the object, a1 / a2 = two xz(y) points, a3 = distance out, t0 = angle out): *t0 = 0 and *a3 = 10000.0f
// up front. When the a1 span's midpoint is at or right of the object's +0x14 / +0x1C midpoint the point at a2 is folded:
// the axial offsets (+1) are biased by the byte at +0x10 (swap), the nearer of the two is kept, and the radial difference
// to the ring at +0x18 (or, past it, the one at +0x20) goes through 0x08B66FBC with that offset: the answer is scaled from
// radians to degrees and *t0 gets it, *a3 the distance, and v0 = 1 only when the angle is below the object's +0xC.
// Outside the outer ring only the biased offsets' signs and the smaller one decide, with *a3 that value. v0 = 0 otherwise.

// The reference-count release the 0x08BA42D0 chain ends with: the count at +4 falls by one and, when it was 1 (the new
// zero), the virtual at +8 of the object runs and then its count at +8 decides the virtual at +0xC. v0 ends as 1 unless
// that last virtual answered; a null object leaves v0 as the previous block left it.
u32 release_reference(Runtime &rt, AllegrexContext &ctx, u32 object, u32 previous) {
    if (object == 0u) return previous;
    const u32 old = word(rt, object + 4u);
    put(rt, object + 4u, old - 1u);
    if (old != 1u) return 1u;
    call_slot(rt, ctx, word(rt, word(rt, object) + 8u), {object});
    const u32 shared = word(rt, object + 8u);
    put(rt, object + 8u, shared - 1u);
    if (shared != 1u) return 1u;
    return call_slot(rt, ctx, word(rt, word(rt, object) + 0xCu), {object});
}

// 0x08BA42D0 (a0 = a holder of two words): a 0x2C context block (0x08B62344 then 0x088B1214) and a 0x10 reference block
// over the vtable 0x08CC0F70 (+4 / +8 at one, +0xC the context) go to 0x08B8E380 through a frame slot. The holder's +0
// word and its +4 object (whose count at +4 rises) then feed a 0x68 block through 0x088B0418, a second 0x10 block over the
// vtable 0x08CBFBF8 (+0xC the 0x68 block, its +0x20 as the target) goes to 0x08B97820, 0x088B0C18 runs on the 0x68 block,
// and the three references are released. v0 = the last release's (1 unless its +0xC virtual answered).

// 0x0881B40C (a0 = the destination object, a1 = the source block): 0x0881A774(a0) and 0x0881A7AC(a0, word(a1)) reset the
// destination, then 0x30 bytes are copied from a1, the count word at a0 (from the source's +0) times 34 bytes are handed
// to 0x08B79A88 with the destination's +0x30 word as the target, two 0x190-byte blocks move (from a1 + 0x30 + count * 34)
// to +0x34 and +0x1C4, and 30 calls of 0x088A6DE4 chain from a1 + 0x30 + count * 34 + 0x320 over +0x354 (8 bytes each),
// each one's answer feeding the next as a1. v0 = the last chain call's.

} // namespace
} // namespace new_batch_main_987
} // namespace gt::game

#define NEW987(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_987::name, gt::ReturnKind::kind)
