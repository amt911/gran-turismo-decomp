// Main-session batch 979: seven of the thirteen drafted here (previously failed in the gate, or twice skipped) re-read from
// tools.disasm and written as structured C. Delay slots are read as "before the branch / call"; every argument register a
// callee reads is set; v0 (f0 for the float one) ends as the asm leaves it on every exit path. This is a draft batch: the
// differential gate has not run yet.
// Skipped (unsure / out of reach of structured C): 0x08B57F2C (VFPU matrix inverse), 0x08BC1AFC (red-black tree insert),
// 0x08C6F004 and 0x08C74B68 (libstdc++ string internals), 0x08AB7754 (two jump tables of unread .rodata),
// 0x08A5159C (glyph walk with madd/mflo and a stack display struct).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_979 {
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
// A call whose float arguments ($f12, $f13, ...) and v1 / f0 the next instruction may read.
u32 call_floats(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}
// A `jalr` whose v0 holds something other than the target at the jump (the callee can read it).
u32 call_with_v0(Runtime &rt, AllegrexContext &ctx, u32 target, u32 v0, std::initializer_list<u32> arguments) {
    ctx.gpr[2] = v0;
    return call(rt, ctx, target, arguments);
}
inline u32 byte_u(Runtime &rt, u32 address) { return rt.memory().load8(address); }
inline u32 half_u(Runtime &rt, u32 address) { return rt.memory().load16(address); }
inline void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
// The `ll`/`sc` reference-count bump (single-threaded here: the store always succeeds, so the loop runs once).
inline void count_up(Runtime &rt, u32 address) { put(rt, address, word(rt, address) + 1u); }

// 0x08B5A344: the graphics library's state block (0x08D6CE00) comes up: a flag 1 at 0x08D6E0F0, func_08C7A9B0(0, 0x4000),
// the block cleared by func_08B36018(0x08D6CE00, 0, 0x12F0), its fields 0x400/2/1/4/0 and the float at 0x08CB620C set, the
// 0xC0..0xCB index table at 0x08D6D048 filled as index << 24, four more bytes, func_08C7AC00(0, 0x1E0, 0x110), the command
// words 0x08C95980 and the two buffer sizes from func_08C7AC30 / 0x08C7AC50, func_08C7AAB0(block, 0x08CB5774, 0x300),
// func_08B84B5C(0, 0x08B5A330, block), the four-word frame handed to func_08C7AC38 and kept at block + 0x30,
// func_08B56B70(0x08D6D0E0), and func_08B59C90(0x08D6DE70, block + 0x28's word, (block + 0x2C's word rounded up) >> 13 - 1).

// 0x08ACC704 (self = a0, mode = a1, third = a2, fourth = a3, fifth = t0): under the lock self + 0x60 (func_08B34888, released
// by the tail jump to func_08B34B24) the block at self + 0x98 is set up: func_08ACC640(self), the word self + 0x94 becomes -1,
// self + 0x90 zero, and the word at block + 4 takes 0 for a word 0x08D69524 of 13 or more, else from the table at
// 0x08C9070C (read: [0, 1, 1, 2, 3, 4, 5, 6, 7, 8, 9, 0xA, 0xB]). Then func_08B2ED74(9, block + 8), block[0] = 0x2C4,
// func_08B2E314(5, 1), (1, 2), (1, 1), (6, 0) into block + 0xC, +0x10, +0x14, +0x18, block + 0x23C = third, block + 0x38 =
// fourth, block + 0x34 = mode; for mode 1, func_08B7C830(block + 0x3C, fifth, 0x200) and the byte at block + 0x23B cleared.
// The bytes +0x284 and +0x244 and the word +0x240 are cleared, the self virtual slot 0x1C runs with self, and the byte
// self + 0x8C becomes 1. v0 = that virtual call's, and the tail jump keeps it.

// 0x0889F010 (self = a0, first = a1, source_a = a2, source_b = a3, second = t0, third = t1): a constructor. The vtable word
// 0x08CC2420, then two {pointer, control block} pairs from source_a (+0/+4, +8/+0xC) at self + 4/+8 and +0xC/+0x10 and two
// more from source_b (+0/+4, +8/+0xC) at self + 0x14/+0x18 and +0x1C/+0x20, each control block's count at +4 incremented.
// Then a 0x3C-byte object (func_08B62344, func_08B28D34) whose words +0x2C/+0x34/+0x38 and byte +0x30 are cleared, kept at
// self + 0x24, built by func_0889C2C0(self + 0x28, first, source_a, source_b, t0 & 0xFF, self + 0x24); func_08912E08(self
// + 0x30) runs and, unless t1 & 0xFF is set, the function ends in a tail jump to func_08911D80(self + 0x30, self + 0x24,
// source_a, first).

// 0x088FB728 (first = a0, second = a1, third = a2, fourth = a3, fifth = t0): three probes. The first float of `fourth` and of
// `first` at the running offset are compared: when the first is smaller and the float of `fifth` at its (separately advanced)
// offset is above zero, func_088FB274(second, fourth, fifth, index) runs with that float (then again for third with the float
// at first + 0xC) and func_088FB3D8(first, second, third, index + 1) answers, v0. Otherwise the float of `fifth` at the other
// pointer is zero and stops the entry (its own offset still advances), else func_08B79BAC(second, fourth, 0xC), one
// func_088FB274(third, fourth, fifth, index) with the float at first (its +0xC when the probe was negative), and the same
// func_088FB3D8 answer. v0 is 0 when the three entries run out.

// 0x088BF1FC (self = a0, mode = a1, untraced = a2, reference = a3, output = t0, f12 = a scale): probes, one when the scale is
// zero or below 5, ten from 5 up (the scale clamped to 5). func_088DF13C(self->+0xC, self->+0x10) gives the float at the frame
// word 0x10, the mode (1 for a byte +0x94 of 1) and the reference's three floats fill the frame, then the object at self + 0x1C
// answers an object through virtual slot 0x1C whose slot 8 fills the frame's position from the frame itself. The horizontal
// distance from the reference ends the loop at 25 and the scale grows by 1 per probe that continues. output[0] = dx,
// output[1] = dy, f0 = the scale.

} // namespace
} // namespace new_batch_main_979
} // namespace gt::game

#define NEW979(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_979::name, gt::ReturnKind::kind)
