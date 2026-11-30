// Main-session batch 270: three long functions (415 / 415 / 416 instructions) that earlier batches left alone because the
// gate could not run them on usable inputs; their input shapes are in the batch's shape file so the synthetic generator can.
// Written from `tools.disasm` one function at a time, structured C: named locals, `G[n]` only where a helper hands the
// argument registers to a callee, v0 (and v1 / f0 where the asm leaves them) as the original leaves it on every exit.
// The `ll`/`sc` reference-count steps are single-threaded here (the host never preempts inside one case), so a count is a
// plain read-modify-write that leaves the same registers the original's loop leaves (a0 = the old count, v1 = the address,
// v0 = 1, the successful `sc`). All three spill their callee-saved registers into the frame and reload them from it (the
// `tools.sp_loads` lines of this file): they are C++ locals here, except 0x08BD4A8C's sp+4 / sp+0xC, which are guest memory
// a callee writes (`word(rt, frame.at(..))`).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_270 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A direct `jal`: v0 / v1 / f0 of the callee stay in the context, as the instruction after the delay slot sees them.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}
// A `lw v1, 0(object); lw v0, offset(v1); jalr v0` call: v0 starts as the target, which an empty virtual returns.
u32 call_virtual(Runtime &rt, AllegrexContext &ctx, u32 object, u32 offset, std::initializer_list<u32> arguments = {}) {
    const u32 table = word(rt, object);
    const u32 target = word(rt, table + offset);
    ctx.gpr[3] = table;
    ctx.gpr[2] = target;
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

// One `ll/sc` count down of the word at `address`: true when the old value was 1 (the count reached zero). Leaves
// a0 = the old value, v1 = the address and v0 = 1, like the loop's last pass.
bool count_down(Runtime &rt, AllegrexContext &ctx, u32 address) {
    const u32 old = word(rt, address);
    put(rt, address, old - 1u);
    ctx.gpr[4] = old;
    ctx.gpr[3] = address;
    ctx.gpr[2] = 1u;
    return old == 1u;
}
// The same as a count up; a0 is not written (every increment loop here takes its `ll` into v0).
u32 count_up(Runtime &rt, AllegrexContext &ctx, u32 address) {
    const u32 old = word(rt, address);
    put(rt, address, old + 1u);
    ctx.gpr[3] = address;
    ctx.gpr[2] = 1u;
    return old;
}
// The shared-object release the destructors repeat: the use count (+4) goes down and, when that was the last use, the
// virtual slot 8 runs; then the weak count (+8) goes down and, when that was the last one, slot 0xC runs (a0 = object).
void release_shared(Runtime &rt, AllegrexContext &ctx, u32 object) {
    if (object == 0u) return;
    if (!count_down(rt, ctx, object + 4u)) return;
    (void)call_virtual(rt, ctx, object, 8u, {object});
    if (!count_down(rt, ctx, object + 8u)) return;
    (void)call_virtual(rt, ctx, object, 0xCu, {object});
}

// 0x08913570 (a0 = object): the object's destructor. 0x0891352C runs first (the sub-object vtables and the base tear-down),
// then the four shared-object members at +0x34, +0x2C, +0x1C and +0xC of every 0x40-byte element from +0x8C0 down to
// +0x800 (the loop stops when its cursor reaches object + 0x800; a null element pointer skips that member), then the
// members at +0x110, +0x108, +0x100, +0xF8 and +0xF0 of the object, then the two descending 8-byte ranges +0xEC..+0xE4 and
// +0xE4..+0xDC (each entry's +4), then +0xD8, then the four sub-objects at +0xB0, +0x8C, +0x68 and +0x44 through
// 0x08AB9194, then +0x40 and +0x38; it ends with the tail call 0x08B28DC4(object) after the frame is gone (a0 = object).
// The first `beql` skips the element loop entirely when object + 0x800 is zero, which is the compiler's guard on the
// element range's end pointer and is kept as the asm has it.

// 0x08BD4A8C (a0 = object): one step of a task object. A scoped reference to the object's member at +0x20 / +0x24 is built
// in the frame (0x08BD3C3C), the object's virtual slot 0xC runs with (object, 0) (a `jalr $v1`, so an empty override answers
// the vtable), and the word at +4 picks the step: 0 (start: 0x08AC04B4(object, 0, object + 0x3C, 1, 0), the state becomes
// 0xFA, slot 0xC(object, &reference), then the virtual slot 8 of the word at +8), 0xFA (the worker path: the holder at +8's
// member at +0xA8 is looked at, a copy of the record member at +0xB8 goes to +0x7C, then under the lock at +0x6C of the
// object 0x089624EC(word(+0x38) + 4) answers a record whose members at +0 and +4 are copied (0x08B2CB18, 0x80 bytes) into
// the object's +8, a 0x18-byte holder {0x08CC2F90, 1, 1, the copy's answer, the record's +0, the record's +4} is allocated
// (0x08B62344), and the new reference is put at +0x84 after releasing the old one; 0x08B8E380(&holder, value, value) runs
// and stores the holder at +0x80, then the state becomes 0x107 and 0x08AC0448(object, +0x80, +0x7C, &reference) ends the
// step) and 0x107 (0x08AF771C(+0x80, 0), 0x08AF7B0C(+0x80, -1), then word(+0x38)'s +0x13C takes the word at +0x80 and its
// +0x140 takes the shared object at +0x84, releasing the old one). Every arm ends in the epilogue, which releases the
// reference's +4 with the two-count release; the arm that is not one of the three states does nothing else.

// `wsbw` / `wsbh`: the bytes of the word reversed / the bytes of each halfword swapped. These records are big-endian.
u32 swapped(u32 value) { return __builtin_bswap32(value); }
u32 swapped_halves(u32 value) { return ((value & 0x00FF00FFu) << 8) | ((value >> 8) & 0x00FF00FFu); }

// 0x0888F558 (a0 = a parameter record {+0: the output block, +4: a word compared against +0x1C}, a1 = the object the
// lookups are made on, a2..t3 = further frame values, and a ninth argument on the stack: a byte). It writes a graphics
// block into a0's +0: the 0xFC-byte header (the "PRLY" tag and the two version words, the lookups' answers byte-reversed,
// a 0x40-byte copy of the table the constant getter 0x08936410 answers, four 0xFFFF halfwords and the 0x78-byte zero block
// at +0x100), then one
// 0x20-byte element per index in the range t3 (four when t3 is negative) with the three lookups' addresses relative to
// the block, each element carrying up to two 0x10-byte entries made by 0x088984CC / 0x088975D0 / the object's virtual slot
// 0x6C, then `t2` elements of 0x20 bytes and two of 0x10 bytes. v0 is the byte-reversed address the last of those two
// elements took, which is the last thing the original leaves in v0.

} // namespace
} // namespace new_batch_main_270
} // namespace gt::game

#define NEW270(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_270::name, gt::ReturnKind::kind)
