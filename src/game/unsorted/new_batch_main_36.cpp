// New batch 36 (main session): ten long functions the extra seeds made emittable, hand-written as structured C from `tools.disasm`
// (no emitter body, no recompiler output). They are 254-258 instructions each: one tag dispatcher over the animation node format,
// four functions of the counted-object (shared_ptr-shaped) protocol with its `ll`/`sc` refcount bumps, one node/string vector
// insert, a node-list constructor, two float geometry passes, an audio mixing loop and a key-sorted node list.
// Note: every delay slot of a `jal` runs before its call, so a value moved there is the *previous* call's result; `v0` is left at
// every exit with what the asm leaves there (a callee's result, or the constant the compare built).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_36 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call with the argument registers set like the original sets them before the jal (a0-a3, t0-t3 in order): what the callee
// does not take stays as the caller had it; v0 / v1 / f0 afterwards are the callee's.
u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

// A `jalr $v0` through a vtable slot: the callee starts with v0 = its own address, as after the original's `lw v0, slot(vtable)`.
u32 call_at(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    ctx.gpr[2] = target;
    return call_set(rt, ctx, target, arguments);
}

// Where the prologue of a function stores a callee-saved register: `reg` 0-31 is a general register, 32-63 a floating one (32 + its number).
struct SavedSlot {
    unsigned reg;
    u32 offset;
};

// The callee-saved registers (s0-s7, fp, f20-f31) a function keeps values in, and the stores of its prologue: the rewrite stores them
// where the asm does (a callee can read the stack below its caller's frame), sets the registers as the asm does because callees can
// read them too, and gives the caller's values back when it returns.
class SavedRegisters {
public:
    SavedRegisters(Runtime &rt, AllegrexContext &ctx, GuestFrame &frame, std::initializer_list<SavedSlot> slots) : ctx_(ctx) {
        for (unsigned i = 0; i < 8; ++i) gpr_[i] = ctx.gpr[16 + i];
        fp_ = ctx.gpr[30];
        for (unsigned i = 0; i < 12; ++i) fpr_[i] = ctx.fpr[20 + i];
        for (const SavedSlot &slot : slots) {
            if (slot.reg < 32u) put(rt, frame.at(slot.offset), ctx.gpr[slot.reg]);
            else put_float(rt, frame.at(slot.offset), ctx.fpr[slot.reg - 32u]);
        }
    }
    ~SavedRegisters() {
        for (unsigned i = 0; i < 8; ++i) ctx_.gpr[16 + i] = gpr_[i];
        ctx_.gpr[30] = fp_;
        for (unsigned i = 0; i < 12; ++i) ctx_.fpr[20 + i] = fpr_[i];
    }
    SavedRegisters(const SavedRegisters &) = delete;
    SavedRegisters &operator=(const SavedRegisters &) = delete;

private:
    AllegrexContext &ctx_;
    u32 gpr_[8];
    u32 fp_;
    float fpr_[12];
};

std::uint32_t sra(std::uint32_t value, unsigned bits) { return static_cast<std::uint32_t>(static_cast<std::int32_t>(value) >> bits); }

// 0x088F20E4 (a0 = the renderer, a1 = a settings block, f12 = a scale): the point at settings +0/+4/+8 is moved back along the
// direction at settings +0x1C/+0x20/+0x24 by `scale` (the direction, normalised through 0x08B4A720 / sqrt / 0x08B4A5E8, stays at
// frame +0xC); f22 = 1 + byte(+0x42) * 0xBB808081. Then for each of byte(+0x40) slots: the phase (halfword +0x46 - 40) / 30 clamped
// to 0..1 is compared with 0x08BB9130(renderer +0x840, 0, 1) and, when the gate is at or below it, two more 0x08BB9130 reads scale
// 150 and 0.001 * +0x44 give the two distances (f27, f26). With byte(+0x41) set, 0x08B1ED60 / 0x08B1EFF8 give a turn and a radius:
// 0x08B4C0F8 builds a rotation into the frame matrix, 0x08B4BA68 turns the frame point by it, 0x08B4A720 / sqrt / 0x08B4A5E8
// normalise that point and 0x08B4FE74 / 0x08B4BAA8 put it back. Both 0x08BB9130 reads with -1 then scale settings +0x28/+0x2C/+0x30
// and +0x34/+0x38/+0x3C onto the point, which 0x088F5D20 hands to the renderer's +0x844 with (f27, f26) and settings +0xC.
// v0 = byte(+0x40) when no slot is to be done, 0 after the loop.

// 0x088D390C (a0 = p, a1 = self, a2 = out, a3 = mode, f12 = a, f13 = b): self's and out's three words are cleared; when
// 0x088DB5C4(p->+0) fails the function ends there. Two 0x088D2BC8(p) reads at (a + 2) + b and a - 2, and two 0x088D32E0(p, mode)
// vectors at frame +0x54 and +0x48: the first is the axis (kept at +0x90 / +0x88 ...), the second is copied to +0x3C / +0x9C, and
// 0x08B4AA68 gives their cross product at +0x3C. Its length (0x08B4A720, sqrt, 0x08B4A5E8) normalises it at +0x84: 0x08B66E88 of
// -y and 0x08B66FBC of (x, z) give out +0 and out +4. 0x08B4A9D0(+0x60, +0x6C = (0, 1, 0), +0x84) normalised to +0x24 / +0x6C,
// 0x08B4AA68(+0x30 = +0x90, +0x24) with +30 on y is +0xA8, 0x08B4A5E8(+0x0C) and 0x08B4AA34(+0x18 = +0x90, +0x0C) with +30 on y is
// +0xB4. 0x088FAB84(0x088DB5C4(p->+0), +0xC0, +0xA8) then (+0xB4) fill +0xC0, copied to +0x00 / +0xB4; 0x08B4AA68(+0x00, +0xA8)
// normalised to +0x6C and 0x08B4A9D0(+0x60, +0x84, +0x6C); 0x08B66FBC of (x, z) of +0x60 gives out +8, and self takes +0x90's three
// floats. The frame pair at +0xF0 / +0xF4 (0, -1) is written as the original does.

// 0x089B7574 (a0 = the object, a1 = a text): 0x08A36C3C builds a text token at frame +8 (an assert of 0x08CA5910 when it is
// empty), 0x08A34DA8 stores it under 0x08CA5918 and the token is released. With bit 2 of the object's +0x60 and the holder at
// +0x12C: three 0x08A76AA0 / 0x08A76AAC copies at frame +0xC / +0x10 / +4, the +0x10 one assigned from the +4 copy and both
// released, then the holder's vtable +0xCC virtual with (holder, frame +0xC, 1, frame +0x10) and both released. 0x0896A35C feeds
// frame +0x18, 0x089B7378 the object's +0x154, 0x0896A9C4 (+0x124, then +0x120) the frame pair at +0x14 / +0x18 with 0x0896A4E0
// between them. 0x089B5E10's answer, when non-null, is turned by 0x089BD4DC / 0x08969B98 into the frame quad +0x24..+0x30:
// the object's +0x164 / +0x160 take (y + z) - z/2 and z/2 + y, 0x0896A35C / 0x0896A9C4 (of the negated z) then 0x08969B98 (of
// +0x120). The advance (halfword +0x46 - 40) / 30 * -2 compared with +0x154 either latches the state at +0x168..+0x174 and byte
// +0x159 = 1 or clamps the frame +0x18 and runs 0x08969D2C. With +0x128 set, 0x0896A35C and 0x08B70F28 / 0x08B71328 (2.5) /
// 0x08B712B0 (2.9375) / 0x08B71EC8 (integer float words) give a value that 0x0896A9C4 takes with frame +0x34..+0x40. Finally
// byte +0x158 = 1, +0x15C = +0x138, 0x08967538 (+0x120, 0), 0x089AB114, 0x089C4558(1) and 0x089B601C(object, a1).

// 0x08BD837C (a0 = out, a1 = a {object, counted block} pair, a2 = an argument, t0 = another): out's two words are cleared, and so
// they stay when the pair's object is null or 0x08BD5D54(object, a2) answers object + 0x98. Otherwise, under object +0x6C's lock
// (0x08B34888 / 0x08B34B24), 0x08B2CB18(object + 8, 0x10, t0) gives a handle h: a null answer releases h through 0x08BBFF7C and
// 0x08BBCFA0. With h, its four words are cleared, the pair's block's use count rises by 4 and falls by 3 around a 0x18-byte control
// block {vtable 0x08CC55E0, counts 1 / 1, h, object, block} (0x08B62344); when that allocation failed, 0x08909D98(h), 0x08BBD3B4
// (object, h) and 0x08BBEA18(object + 0x98, block) run. 0x08B8E380(frame + 4, h, h) links the block, the object's +0xC takes h,
// the block's weak count rises and the handle object's +0x10 slot drops its old block's weak count (its vtable +0xC when it reaches
// zero) before taking the new one. out then takes the handle and the block (use count up), the temporary block is released and
// 0x08BBCFA0(pair) ends it. v0 = out.

} // namespace
} // namespace new_batch_main_36
} // namespace gt::game

#define NEWMAIN36(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_36::name, gt::ReturnKind::kind)
