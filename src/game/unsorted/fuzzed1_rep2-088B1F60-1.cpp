// New batch, main session 561: functions the recompiler emitted that no file had decompiled yet, written by hand as
// structured C from `tools.disasm`. Draft only: the differential gate (fast, sabotage, synthetic) is run by the
// verifier, not here.
//
// Conventions, as in new_batch_main_22_f1: `call_set` writes the argument registers the original sets before the `jal`
// (a0-a3, t0-t3 in order); the ones it leaves alone keep the caller's value. The delay slot of a `jal` runs BEFORE
// the call; a `beql` / `bnel` / `bc1fl` delay slot only runs when the branch is taken; a plain branch's delay slot
// runs on both paths. `v0` is set as the original leaves it on every exit path (an early exit that does not write
// it leaves it as it came in). The dead stack is not reproduced; the frames callees read or write are
// (`GuestFrame`, size = the original's `addiu sp, sp, -N`). Atomic `ll` / `sc` counts are modelled as the plain
// load-add-store they net out to (`hot_batch_118`).
//
// Static audits (draft): tools.frame_audit 0 wrong; tools.arg_reads 0 missing; tools.literal_check's four hits
// (088B1F60 0x2E0 / 0x308 / 0x30C, 088D8CA8 0x698) are offsets taken from a register the body builds
// (0x2DC + 4, 0x300 + 8 / + 0xC, 0x678 + 0x20), not immediates; tools.sp_loads' one hit (0884B224 `lw s0, 0x18(sp)`)
// is the handle 0x08847008 fills at sp+0x18, not a saved register.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_561_f1 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments,
                      std::initializer_list<float> float_arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, address, arguments, float_arguments);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
// A direct call with the argument registers set as the original sets them: a0-a3, t0-t3 in order.
u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, address, arguments).v0;
}
u32 call_set_float(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments,
                   std::initializer_list<float> float_arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    unsigned freg = 12u;
    for (const float argument : float_arguments) {
        if (freg <= 15u) ctx.fpr[freg++] = argument;
    }
    return call_keep(rt, ctx, address, arguments, float_arguments).v0;
}
// A virtual call as the compiler issues it: v1 = the object's vtable (object[0]), v0 = the slot's function, then
// `jalr v0` with the arguments given (a0 = the object unless the shape passes another).
u32 call_virtual(Runtime &rt, AllegrexContext &ctx, u32 object, u32 offset, std::initializer_list<u32> arguments) {
    const u32 table = word(rt, object);
    const u32 function = word(rt, table + offset);
    ctx.gpr[3] = table;
    return call_indirect(rt, ctx, function, arguments);
}
// `v0 = object[0]; v1 = v0[offset]; jalr v1`: the slot is called through v1, so the callee starts with v0 = the
// object's vtable (not its own address).
u32 call_slot(Runtime &rt, AllegrexContext &ctx, u32 object, u32 offset, std::initializer_list<u32> arguments) {
    const u32 table = word(rt, object);
    const u32 function = word(rt, table + offset);
    ctx.gpr[2] = table;
    ctx.gpr[3] = function;
    return call_keep(rt, ctx, function, arguments).v0;
}

inline u32 byte_u(Runtime &rt, u32 address) { return rt.memory().load8(address); }
inline void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
inline void put16(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }
inline s32 signed_byte(Runtime &rt, u32 address) { return static_cast<std::int8_t>(rt.memory().load8(address)); }
inline u32 insert_bit(u32 value, u32 source, unsigned position) {
    return (value & ~(1u << position)) | ((source & 1u) << position);
}
// `ll` / `sc`: add `delta` to the word and answer the value it had (the retry loop nets out to this).
u32 atomic_add(Runtime &rt, u32 address, s32 delta) {
    const u32 old = word(rt, address);
    put(rt, address, old + static_cast<u32>(delta));
    return old;
}
// A 16-byte block copy in the original's order: all four loads, then the four stores (the report's unaligned
// `lwl` / `lwr` pair at +3 / +0 is a plain word load).
void copy_block(Runtime &rt, u32 destination, u32 source) {
    const u32 words[4] = {word(rt, source), word(rt, source + 4u), word(rt, source + 8u), word(rt, source + 0x0Cu)};
    for (unsigned index = 0; index < 4u; ++index) put(rt, destination + index * 4u, words[index]);
}

// ---- functions ----

// 0x08905594 (a0 = the result, a1 = the point, a2 / a3 / t0 / t1 = four vertices, 12-byte xyz triples): the segment /
// triangle test. The first two vertices give two barycentric parameters from the point's xz and the edges to a3 / t0 /
// t1, stored at out[0] / out[1] (the degenerate case, no xz extent at all, divides directly); the point's missing y is
// interpolated into out[2]; v0 = 1 when the point lies inside. The four early exits answer 0; the one that only tests
// the third edge leaves v0 as it came in.

// 0x0881B40C (a0 = the destination record, a1 = the source record): the record copy. The 0x30-byte head is copied
// (the original copies it with unaligned loads when either address is not word-aligned), then `count` entries of 34
// bytes (count = the head's first word) go from the source's +0x30 into the destination's own buffer at
// `word(destination + 0x30)`, then the two 0x190-byte blocks that follow the source's entry table land at +0x34 and
// +0x1C4, and finally 30 calls from +0x354 each receive the previous answer (the first one gets the source's
// +0x320). v0 = the last of those answers.

// 0x0884B224 (a0 = the object released at the end): builds the six-channel block. 0x08847008 fills the handle at
// sp+0x18 (a null one is reported through 0x08A5BB7C with the string at 0x08C9CBBC), 0x08846E50 opens it, the handle
// is dropped, six getters (two each through 0x088D4E4C / 0x088D4EC8 / 0x088D4F2C with the index 0 / 1) give the six
// values, and the 6-entry container 0x08A98C1C builds at sp+0x1C receives each value into the slot
// `word(container + 0x14) + 4 * index` through 0x08A85B1C's temporary (dropped again with 0x08A5B9EC, the old slot
// released through 0x08A5BAD8). The object is released against the container and the container dropped; v0 = the last
// drop's answer.

// 0x088CD9C8 (a0 = the record, a1 = the source object, a2 = count): copies the source object's virtual getters into
// the record: the byte from slot 0x8 at +1, eight one-bit flags in the word at +0 (slots 0xC, 0x10, 0x14, 0x3C,
// 0x40, 0x44, 0x48, 0x4C in bits 0..7), the byte from 0x18 at +2, the half from 0x1C at +4, the words from 0x20 /
// 0x24 / 0x28 / 0x2C / 0x30 at +8 / +0xC / +0x10 / +0x14 / +0x18, the float from 0x50 at +0x9C, the byte from 0x58
// at +0xA1 and two more one-bit flags in the word at +0xA0 (slot 0x54 in bit 0, slot 0x5C in bit 16, slot 0x60 in
// bit 17); then, for each of `count` indices, [+0x1C] = slot 0x34(index) and [+0x5C] = slot 0x38(index) with the
// record advancing 4 bytes per index. v0 = the last getter's answer (the 0x60 one when the loop does not run).

// 0x088D8CA8 (a0 = the destination record, a1 = the source record): the record's four refcounted members. The plain
// words at +0x678 / +0x680 / +0x688 / +0x690 come from the source's +0 / +8 / +0x10 / +0x18, and the pointers at
// +0x67C / +0x684 / +0x68C / +0x694 from the source's +4 / +0xC / +0x14 / +0x1C through the counted assignment (the
// source's count raised first, the old pointer's dropped, its destructor slots 0x8 / 0xC run when its two counts
// reach zero). Then the two members at +0x698 / +0x69C... are 0x08B90024's business: the function ends with a tail
// jump to it with destination + 0x698 and source + 0x20.

// 0x088B1F60 (a0 = the object, a1 = the parent, a2 = the source record): the object's init. The source's first word,
// when present, is asked through its own vtable slot 0x8 and a non-zero answer sets the flag at +0x328 (otherwise
// +0x328 = 0 and +0x329 = 2). The source's +4 goes to +0xC, 0x088BA61C's answer and 1 go to 088BADB4(self + 0x10),
// the four words at +0x14 go to +0x2CC, the source's +0xC to +0x2F8 and its +0x10 to +0x2FC with the split halves
// (+0x300 / +0x304, joined through 0x08B708C4 when either is set) into +0x308 / +0x30C; then the three descriptor
// records on the stack (0x088B448C / 0x088B4494 / 0x088B449C, each with the parent and the source's +8 / +0xC) are
// handed to 0x08BB0F28 / 0x08BB0FF0 / 0x08BB10B8 and 0x088B4100 takes self + 0x310. Finally +0x32A = 0,
// +0x32A = 0x088B1C94(word(self + 8), word(source + 8)). v0 = that last answer.
void func_088B1F60(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 parent = ctx.gpr[5];
    const u32 source = ctx.gpr[6];
    GuestFrame frame(ctx, 0xC0u);
    const u32 sp = frame.at(0u);
    const u32 entry = word(rt, source);
    put(rt, self + 8u, entry);
    if (entry != 0u && call_virtual(rt, ctx, entry, 0x08u, {entry}) != 0u) {
        put8(rt, self + 0x328u, 1u);
    } else {
        put8(rt, self + 0x328u, 0u);
    }
    put8(rt, self + 0x329u, 2u);
    const u32 second_word = word(rt, source + 4u);
    ctx.gpr[2] = 2u;
    ctx.gpr[3] = second_word;
    put(rt, self + 0x0Cu, second_word);
    const u32 made = call_set(rt, ctx, 0x088BA61Cu, {});
    call_set(rt, ctx, 0x088BADB4u, {self + 0x10u, made, 1u});
    for (u32 offset = 0u; offset < 0x10u; offset += 4u) put(rt, self + 0x2CCu + offset, word(rt, source + 0x14u + offset));
    put(rt, self + 0x2F8u, word(rt, source + 0x0Cu));
    const u32 low = word(rt, self + 0x300u);
    const u32 high = word(rt, self + 0x304u);
    const u32 packed = word(rt, source + 0x10u);
    u32 seed_low = (packed << 16) | 0x330Eu;
    u32 seed_high = packed >> 16;
    put(rt, self + 0x2FCu, packed);
    if ((low | high) != 0u) {
        ctx.gpr[2] = packed << 16;
        ctx.gpr[3] = seed_high;
        ctx.gpr[8] = low;
        ctx.gpr[9] = high;
        seed_low = call_set(rt, ctx, 0x08B708C4u, {seed_low, seed_high, low, high});
        seed_high = ctx.gpr[3];
    }
    put(rt, self + 0x308u, seed_low);
    put(rt, self + 0x30Cu, seed_high);
    const u32 span = word(rt, self + 0x2E0u) << 10;
    const u32 base = word(rt, self + 0x2DCu);
    put(rt, sp + 0x30u, 0x088B448Cu);
    put(rt, sp + 0x38u, parent);
    put(rt, sp + 0x68u, parent);
    put(rt, sp + 0x60u, 0x088B448Cu);
    put(rt, sp + 0x64u, 0u);
    put(rt, sp + 0x34u, 0u);
    ctx.gpr[2] = 0x088B448Cu;
    call_set(rt, ctx, 0x08BB0F28u, {sp + 0x70u, base, base + span, sp + 0x30u});

    // Each later record: the previous call's three result words are copied on, reads in the original's order.
    const u32 first_result0 = word(rt, sp + 0x70u);
    const u32 span1 = word(rt, self + 0x2E0u) << 10;
    const u32 base1 = word(rt, self + 0x2DCu);
    const u32 object = word(rt, self + 8u);
    const u32 first_result1 = word(rt, sp + 0x74u);
    put(rt, sp + 0x3Cu, first_result0);
    const u32 first_result2 = word(rt, sp + 0x78u);
    put(rt, sp + 0x40u, first_result1);
    put(rt, sp + 0x44u, first_result2);
    put(rt, sp + 0x18u, 0x088B4494u);
    put(rt, sp + 0x20u, object);
    put(rt, sp + 0x5Cu, object);
    put(rt, sp + 0x54u, 0x088B4494u);
    put(rt, sp + 0x58u, 0u);
    put(rt, sp + 0x1Cu, 0u);
    ctx.gpr[2] = first_result2;
    ctx.gpr[3] = first_result1;
    ctx.gpr[8] = 0x088B4494u;
    ctx.gpr[9] = object;
    call_set(rt, ctx, 0x08BB0FF0u, {sp + 0x80u, base1, base1 + span1, sp + 0x18u});

    const u32 second_result0 = word(rt, sp + 0x80u);
    const u32 span2 = word(rt, self + 0x2E0u) << 10;
    const u32 base2 = word(rt, self + 0x2DCu);
    const u32 owner = word(rt, self + 0x0Cu);
    const u32 second_result1 = word(rt, sp + 0x84u);
    put(rt, sp + 0x24u, second_result0);
    const u32 second_result2 = word(rt, sp + 0x88u);
    put(rt, sp + 0x00u, 0x088B449Cu);
    put(rt, sp + 0x08u, owner);
    put(rt, sp + 0x50u, owner);
    put(rt, sp + 0x48u, 0x088B449Cu);
    put(rt, sp + 0x28u, second_result1);
    put(rt, sp + 0x2Cu, second_result2);
    put(rt, sp + 0x4Cu, 0u);
    put(rt, sp + 0x04u, 0u);
    ctx.gpr[2] = second_result2;
    ctx.gpr[3] = second_result1;
    ctx.gpr[8] = 0x088B449Cu;
    ctx.gpr[9] = owner;
    call_set(rt, ctx, 0x08BB10B8u, {sp + 0x90u, base2, base2 + span2, sp});

    const u32 third_result0 = word(rt, sp + 0x90u);
    const u32 third_result1 = word(rt, sp + 0x94u);
    put(rt, sp + 0x0Cu, third_result0);
    const u32 third_result2 = word(rt, sp + 0x98u);
    put(rt, sp + 0x10u, third_result1);
    put(rt, sp + 0x14u, third_result2);
    ctx.gpr[2] = third_result2;
    ctx.gpr[3] = third_result1;
    call_set(rt, ctx, 0x088B4100u, {self + 0x310u});
    put8(rt, self + 0x32Au, 0u);
    put8(rt, self + 0x32Au, call_set(rt, ctx, 0x088B1C94u, {word(rt, self + 8u), word(rt, source + 8u)}));
}

// 0x0889E258 (a0 = the owner, a1 = the source pair {raw, control}): the counted insert. The control object's count at
// +4 is raised (it is taken twice for the owner's slot), the owner's lock+0x24 is taken and, when its +0x2C is set, a
// 16-byte node (vtable 0x08CC2530) records the owner, the raw word and the control object (its count raised again)
// and goes into the slot at +0x34, after the old slot's virtual slot 0x0 runs, with the once-guarded global at
// 0x08D75F08 / 0x08D75F10 (its vtable 0x08CC2560) at +0x38. When +0x2C is clear, 0x0889DE18(self) runs instead. The
// lock is released and the two references the owner took are dropped (destructor slots 0x8 / 0xC at count zero; the
// last one is a tail jump).

// 0x08A13BE0 (a0 = the state object): the state's body, run as a retry loop (the unconditional jump at its end goes
// back to the first call) that leaves through the flag at +0x41. Each pass: 0x08A1369C(self, 0) and 0x08B34888 with
// the flag at +0x1F9 set and cleared around 0x08B28C04 / 0x08B34B24 (all with self + 0x10); after 0x08A13604(self, 0)
// the record at self + 0x178 is set up (0x08A19AE4 with self + 0x140), the fields at +0x1C0 / +0x1C4 / +0xC and the
// three words at self + 0x60 cleared, the byte at self + 0x178 + 0x15 saved and cleared, 0x08A19A9C(self + 0x178,
// sp, 0x80) fills the stack buffer and the byte at self + 0x178 + 0x16 plus the pointer at self + 0x1A0 choose the
// arguments of 0x08ACCCA0 / 0x08ACDEF0(self + 0x240); when 0x08ACCCA8(self + 0x240) and 0x08A1369C(self, 2) are both
// non-zero the renderer path runs (0x08ACCD2C, 0x08ACE9DC with the words at +0x48 / +0x4C / +0x1BC, 0x08ACCDFC, and
// with 0x08ACCC60(self + 0x240, word(self + 0x784)) non-zero 0x08ACEB40 / 0x08ACCC50 / 0x08ACCC60 with self + 0xA0 and
// the saved byte, whose answer goes back to self + 0x178 + 0x15), then the common tail (0x08B34888, 0x08ACD174 with
// the float at self + 0x178 + 0x18, 0x08A13654(self, 1), 0x08B34B24, 0x08A13604(self, 1), 0x08B28C44(self + 0x200),
// 0x08ACE760(self + 0x240), 0x08A13654(self, 0), 0x08A1369C(self, 3), 0x08ACDD14(self + 0x240)). v0 = the flag byte on
// the exit, the last call's answer is dropped.

// 0x08A43958 (a0 = the output, a1 = the first input object, a2 = the second input object's holder): three cleanup
// paths chosen by the first input: with `word(a2)` set, 0x08A40AD0(output) is asked through 0x08A76F20(word(a2), .)
// and a non-zero answer takes the first path (the first input's virtual slot 0xC fills sp+0x18, 0x08A40E90 fills
// sp+0x14 from a2, 0x08A42F54(output, sp+0x18, sp+0x14) and 0x08A5B9EC drops sp+0x14); a zero answer takes the second
// (both inputs' slot 0xC fill sp+0x10 / sp+0xC, 0x08A436A0(output, sp+0x10, sp+0xC) and both are released); with
// word(a2) clear the third runs (the first input's slot 0xC fills sp+8, 0x08A40C14(sp+4, 0x08CF6ED8),
// 0x08A42F54(output, sp+8, sp+4) and 0x08A5B9EC drops sp+4). Each filled handle is then released inline: a block whose
// header sits 0xC below it and is not the 0x08D74FD0 sentinel has its count at -4 lowered through 0x08B60804 and is
// destroyed by 0x08B8542C when that reaches zero. v0 is the last answer on every exit (0x08D74FD0 on the two paths
// that load it before the first release).

} // namespace
} // namespace new_batch_main_561_f1
} // namespace gt::game
#define NEW561(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_561_f1::name, gt::ReturnKind::kind)
NEW561(0x088B1F60u, func_088B1F60, Word);
