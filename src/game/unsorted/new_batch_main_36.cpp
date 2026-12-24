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

// The same with float arguments in $f12-$f15; v0 afterwards is the callee's, f0 its float result.
u32 call_setf(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
              std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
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

std::uint32_t sext(std::uint32_t value, unsigned bits) {
    const unsigned shift = 32u - bits;
    return static_cast<std::uint32_t>(static_cast<std::int32_t>(value << shift) >> shift);
}
// The `lui` half of an address whose low half is added as a signed 16-bit immediate.
constexpr std::uint32_t high_half(std::uint32_t address) { return (address + 0x8000u) & 0xFFFF0000u; }
// `ext rt, rs, position, size`: the `size` bits of rs from `position`.
constexpr std::uint32_t ext(std::uint32_t value, unsigned position, unsigned size) {
    return (value >> position) & (size >= 32u ? 0xFFFFFFFFu : (1u << size) - 1u);
}
// `ins rt, rs, position, size`: rt's `size` bits from `position` replaced by rs's low bits.
constexpr std::uint32_t ins(std::uint32_t value, std::uint32_t source, unsigned position, unsigned size) {
    const std::uint32_t mask = (size >= 32u ? 0xFFFFFFFFu : (1u << size) - 1u) << position;
    return (value & ~mask) | ((source << position) & mask);
}
std::uint32_t sra(std::uint32_t value, unsigned bits) { return static_cast<std::uint32_t>(static_cast<std::int32_t>(value) >> bits); }
// The four-character tags the original builds from a `lui` / `ori` pair, big-endian in the word ('LITD' -> 0x4C495444).
constexpr std::uint32_t tag_of(char a, char b, char c, char d) {
    return (static_cast<std::uint32_t>(a) << 24) | (static_cast<std::uint32_t>(b) << 16) |
           (static_cast<std::uint32_t>(c) << 8) | static_cast<std::uint32_t>(d);
}
float float_bits(std::uint32_t bits) { return std::bit_cast<float>(bits); }

// The counted objects of this batch (PSP libstdc++'s shared_ptr control block): two counts at +4 (strong) and +8 (weak), the object
// below, and the vtable's +8 / +0xC slots (dispose, destroy). The original bumps a count with a `ll`/`sc` retry loop; the harness'
// runs are single-threaded, so a plain read / write leaves the same word.
void retain_counted(Runtime &rt, u32 object) {
    if (object == 0u) return;
    put(rt, object + 4u, word(rt, object + 4u) + 1u);
}
// A bare `ll` / `sc` bump of the word at `address`.
void count_up(Runtime &rt, u32 address) { put(rt, address, word(rt, address) + 1u); }
// Drops the strong count and returns the value it had: 1 means it is now zero and the object must be disposed of.
u32 drop_strong_count(Runtime &rt, u32 object) {
    const u32 before = word(rt, object + 4u);
    put(rt, object + 4u, before - 1u);
    return before;
}
u32 drop_weak_count(Runtime &rt, u32 object) {
    const u32 before = word(rt, object + 8u);
    put(rt, object + 8u, before - 1u);
    return before;
}
// `if (--*strong == 0) { vtable[8](this); if (--*weak == 0) vtable[0xC](this); }`, the vtable reloaded for the second call as the asm does.
void release_counted(Runtime &rt, AllegrexContext &ctx, u32 object) {
    if (object == 0u) return;
    if (drop_strong_count(rt, object) != 1u) return;
    call_at(rt, ctx, word(rt, word(rt, object) + 8u), {object});
    if (drop_weak_count(rt, object) != 1u) return;
    call_at(rt, ctx, word(rt, word(rt, object) + 0xCu), {object});
}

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
