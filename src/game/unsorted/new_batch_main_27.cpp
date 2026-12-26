// New batch (main session 27): functions the recompiler emitted that nothing has decompiled yet, written as structured C from
// `tools.disasm` (no recompiler output was read). Each body keeps the original's order of calls and stores (a store in a `jal`'s
// delay slot happens before the call, and the callee may read it), leaves v0 as the original leaves it on every exit path, and
// reproduces the frames a callee reads or writes through (GuestFrame). No names: none of these has evidence.
//
// Bodies shared by two addresses each (the instruction words are byte for byte the same; only the internal branch targets
// differ): 0x089006DC / 0x08900A38 (one constructor), 0x08BE207C / 0x08BE241C and 0x08BD9C44 / 0x08BDA004 (two destructor chains,
// the second one with an extra trailing call on 0x08BDA004).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_27 {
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

inline u32 byte_u(Runtime &rt, u32 address) { return rt.memory().load8(address); }
inline void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
inline s32 signed_half(Runtime &rt, u32 address) { return static_cast<std::int16_t>(rt.memory().load16(address)); }
// Four bytes in the order the asm assembles them: the lowest byte first.
inline u32 bytes4(u32 b0, u32 b1, u32 b2, u32 b3) {
    return (b0 & 0xFFu) | ((b1 & 0xFFu) << 8) | ((b2 & 0xFFu) << 16) | ((b3 & 0xFFu) << 24);
}

// A guest call with integer and float argument registers set like the original's `jal`; v0 / v1 / f0 stay in the context.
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
// The `ins` instruction: `size` bits of `value` replace the same bits of `destination` from `position` up.
inline u32 insert_bits(u32 destination, u32 value, unsigned position, unsigned size) {
    const u32 mask = ((1u << size) - 1u) << position;
    return (destination & ~mask) | ((value << position) & mask);
}
inline s32 signed_byte_u(u32 value) { return static_cast<std::int8_t>(static_cast<std::uint8_t>(value)); }

// ---- functions ----

// 0x0895FA54 (a0 = a parameter block, a1 = a selector): fills the block from the tables at 0x08CDE508 — a byte count at +0x23
// selects the rows of the speed tables at 0x08CDE52C / 0x08CDE534, then two 2-row tables at 0x08CDE514 / +0x51A / +0x520 and the
// byte fields at +0x11 .. +0x22 give scale factors, and a 24-row pass over the byte tables at 0x08CDE540 / 0x08CDE558 fills
// 0x74, 0xD4, 0x148, 0x1A8, 0x208 (stride 4) and 0x268, 0x280 (stride 1). A selector of 3 maps row 5 of that pass to row 15, and
// a selector of -1 becomes 0. v0 = the byte at row + 0xC8 of the pass's last row (23).

// 0x089006DC / 0x08900A38 (a0 = the object): constructor. Three vtable words go to +0, +4, +8, then the member constructors run
// one after another on this + offset (each field was defaulted just before its own constructor where the asm stores first), and
// the body ends in a tail call to 0x089000CC with a0 = the object and v0 = the last call's result.

// The ll/sc decrement of a shared holder's use count: stores old - 1, leaves v1 = the address, a0 = the old value and v0 = 1 (the
// successful sc), and answers whether the count reached zero.
bool count_down(Runtime &rt, AllegrexContext &ctx, u32 address) {
    const u32 old = word(rt, address);
    put(rt, address, old - 1u);
    ctx.gpr[3] = address;
    ctx.gpr[4] = old;
    ctx.gpr[2] = 1u;
    return old == 1u;
}
// `lw v1, 0(holder); lw v0, offset(v1); jalr v0` with a0 = the holder; v0 / v1 / f0 afterwards are the callee's.
u32 call_vtable(Runtime &rt, AllegrexContext &ctx, u32 holder, u32 offset) {
    const u32 table = word(rt, holder);
    const u32 function = word(rt, table + offset);
    ctx.gpr[3] = table;
    ctx.gpr[2] = function;
    const GuestResult result = call_guest(rt, ctx, function, {holder}, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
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

// 0x08BE207C / 0x08BE241C (a0 = the object): destructor of a class holding a chain of shared holders: 0x84, 0x7C, 0x74, the
// string block at 0x50, 0x4C, 0x44, 0x3C and 0x2C are released, the vtable moves from 0x08CC6868 to 0x08CC6888 halfway and to
// 0x08CC3000 at the end, and the last holder at 0x24 only releases its +8 count through the +0xC virtual. v0 = 0x08CC3000.
void destroy_chain_08BE(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    put(rt, self, 0x08CC6868u);
    release_holder(rt, ctx, word(rt, self + 0x84u));
    release_holder(rt, ctx, word(rt, self + 0x7Cu));
    release_holder(rt, ctx, word(rt, self + 0x74u));
    release_string(rt, ctx, word(rt, self + 0x50u), frame.at(0u));
    release_holder(rt, ctx, word(rt, self + 0x4Cu));
    release_holder(rt, ctx, word(rt, self + 0x44u));
    release_holder(rt, ctx, word(rt, self + 0x3Cu));
    put(rt, self, 0x08CC6888u);
    release_holder(rt, ctx, word(rt, self + 0x2Cu));
    const u32 last = word(rt, self + 0x24u);
    if (last != 0u && count_down(rt, ctx, last + 8u)) call_vtable(rt, ctx, last, 0xCu);
    put(rt, self, 0x08CC3000u);
    ctx.gpr[2] = 0x08CC3000u;
}
// 0x08BD9C44 / 0x08BDA004 (a0 = the object): the same chain shape with 0x168, 0x160, 0x154, 0x14C, 0x144, the string block at
// 0x54, 0x50, 0x48 and 0x3C (the vtable 0x08CC5588 is installed first), then a call of 0x08BD6D84(this) and — for 0x08BDA004 only — 0x08B64654(this), whose result is v0.
void destroy_chain_08BD(Runtime &rt, AllegrexContext &ctx, bool trailing) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    put(rt, self, 0x08CC5588u);  // the class's vtable, before the members go
    release_holder(rt, ctx, word(rt, self + 0x168u));
    release_holder(rt, ctx, word(rt, self + 0x160u));
    release_holder(rt, ctx, word(rt, self + 0x154u));
    release_holder(rt, ctx, word(rt, self + 0x14Cu));
    release_holder(rt, ctx, word(rt, self + 0x144u));
    release_string(rt, ctx, word(rt, self + 0x54u), frame.at(0u));
    release_holder(rt, ctx, word(rt, self + 0x50u));
    release_holder(rt, ctx, word(rt, self + 0x48u));
    release_holder(rt, ctx, word(rt, self + 0x3Cu));
    call_set(rt, ctx, 0x08BD6D84u, {self});
    if (trailing) call_set(rt, ctx, 0x08B64654u, {self});
}
void func_08BD9C44(Runtime &rt, AllegrexContext &ctx) { destroy_chain_08BD(rt, ctx, false); }
// 0x088AA774 (a0 = object, a1 = a position vector, f12-f15 = four scale values): rebuilds the object's render block at +0x5C
// from the data record at word[word[a0+0x4C]+0x14]: it clears the 0x280-byte block, writes the (at most 127) 4-word points of
// the record relative to the position (w = 1), packs the record's three signed row counts into the bit field word at +0x1FC
// (4 bits each for the first two at 0, 4, 8 and 12, 16; 5 bits for the third at 20 and 25), fills the second group of rows
// (0xE0, stride 0x10, the fourth float plus 0x08BAE7C8's answer) and the byte pairs at 0x1C0, then the two 4-float vectors at
// 0x1A0 / 0x1B0 (relative to the position, w = 1) for 0x08BAE824, and finally the object's own defaults (0x80..0x88 from the
// position, 0x8C/0xA0/0xB4/0xBC = 1/scale, 0xC0/0xC4 = 0.5, 0xC8 = 0.05, halfword 0xDA = 1, byte 0x2DC = 1). v0 = 1, or 0 when
// the object has no record.

} // namespace
} // namespace new_batch_main_27
} // namespace gt::game


#define MAIN27(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_27::name, gt::ReturnKind::kind)
MAIN27(0x08BD9C44u, func_08BD9C44, Word);
