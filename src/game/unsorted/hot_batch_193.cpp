// Hot batch 193: twenty-eight-instruction functions no route reaches, written by hand from `tools.disasm` and verified by
// synthetic cases (calls that set up an argument or adjust the result, guarded tail calls, fills and copies, copy loops and calls that keep a0 in s0).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace hot_batch_193 {
namespace {

using namespace gt::game::hot;

std::uint32_t sext(std::uint32_t value, unsigned bits) {
    const unsigned shift = 32u - bits;
    return static_cast<std::uint32_t>(static_cast<std::int32_t>(value << shift) >> shift);
}
std::uint32_t sra(std::uint32_t value, unsigned bits) { return static_cast<std::uint32_t>(static_cast<std::int32_t>(value) >> bits); }
void jump(psprecomp::AllegrexContext &ctx, std::uint32_t target) { ctx.pc = target; }
// A `jal` with the registers as they stand (the caller's frame already open); v0 / v1 / f0 back as the callee left them.
void call_here(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t target) {
    const GuestResult result = call_guest(rt, ctx, target, {}, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}

using u32 = std::uint32_t;
using s32 = std::int32_t;
u32 call(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// A virtual returning four packed bytes: the result is bounced through the frame slot and reassembled (it comes back unchanged).
void bounce_packed_result(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 vtable_offset, u32 slot) {
    const u32 self = ctx.gpr[4];
    const u32 packed = call_indirect(rt, ctx, word(rt, word(rt, self) + vtable_offset), {self});
    put(rt, slot, packed);
    ctx.gpr[2] = rt.memory().load8(slot) | (rt.memory().load8(slot + 1u) << 8) | (rt.memory().load8(slot + 2u) << 16) | (rt.memory().load8(slot + 3u) << 24);
}
// `0x08B35F60(a2) < limit` selects the tail call target(a0-relative table slot, a2); v0 is that comparison.
bool length_fits(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 limit) {
    const bool fits = call(rt, ctx, 0x08B35F60u, {ctx.gpr[6]}) < limit;
    ctx.gpr[2] = fits ? 1u : 0u;
    return fits;
}
// Copy `count` objects (`step` = 0x20 apart) with 0x0896418C(dest, source) and also the word at +0x10; null slots skipped.
void construct_with_extra_word(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    u32 dest = ctx.gpr[4];
    const u32 count = ctx.gpr[5];
    const u32 source = ctx.gpr[6];
    if (count == 0u) return;
    u32 done = 0u;
    do {
        ++done;
        if (dest != 0u) {
            call(rt, ctx, 0x0896418Cu, {dest, source});
            ctx.gpr[2] = word(rt, source + 0x10u);
            put(rt, dest + 0x10u, ctx.gpr[2]);
        }
        dest += 0x20u;
    } while (count != done);
}
// Skip the characters 0x08B38938(self) returns while they are blanks (space, tab, line breaks).
void skip_blanks(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    for (;;) {
        const u32 c = call(rt, ctx, 0x08B38938u, {self});
        if (c != 0xCu && c != 0x20u && c != 0xAu && c != 0xDu && c != 9u && c != 0xBu) break;
    }
}
// `read(a, b)` with the errno slot (0x08D774A8) cleared first; on -1 the slot's value (when set) is stored through `out`.
void call_with_errno(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    const u32 out = ctx.gpr[4];
    put(rt, 0x08D774A8u, 0u);
    const u32 result = call(rt, ctx, target, arguments);
    if (result == 0xFFFFFFFFu) {
        const u32 error = word(rt, 0x08D774A8u);
        if (error != 0u) put(rt, out, error);
    }
    ctx.gpr[2] = result;
}

using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call with the argument registers set like the original sets them before the jal (a0-a3, t0-t3 in order): what the callee
// does not take stays as the caller had it; v0 / v1 / f0 afterwards are the callee's.
u32 call_set(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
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

// The callee-saved registers (s0-s7, fp, f20-f31) a function keeps values in, and the stores of its prologue: the rewrite stores them where the asm
// does (a callee can read the stack below its caller's frame), sets the registers as the asm does because callees can read them too, and gives
// the caller's values back when it returns.
class SavedRegisters {
public:
    SavedRegisters(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, GuestFrame &frame, std::initializer_list<SavedSlot> slots) : ctx_(ctx) {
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
    psprecomp::AllegrexContext &ctx_;
    u32 gpr_[8];
    u32 fp_;
    float fpr_[12];
};

} // namespace

#define G ctx.gpr
#define load8(address) rt.memory().load8(address)
#define load16(address) rt.memory().load16(address)
#define store8(address, value) rt.memory().store8((address), static_cast<std::uint8_t>(value))
#define store16(address, value) rt.memory().store16((address), static_cast<std::uint16_t>(value))

// 0x088390FC: same as 0x088184F0 with the vtable 0x08CBDAB8 (see there).
void func_088390FC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CBDAB8u; G[17] = G[4] + 0x14u; G[16] = G[4]; put(rt, G[4], G[2]); G[3] = word(rt, G[17] + 4u); G[4] = G[3]; if (G[3] != 0u) { G[3] = word(rt, G[3]); G[2] = word(rt, G[3]); G[5] = word(rt, G[16] + 0x14u); call_here(rt, ctx, G[2]); put(rt, G[17] + 0x4u, 0u); put(rt, G[16] + 0x14u, 0u); } G[4] = G[16]; call_here(rt, ctx, 0x08A780B0u); G[4] = G[16]; G[5] = 0x1Cu; G[6] = 0x4u; } G[16] = s0; G[17] = s1; jump(ctx, 0x08A5BC54u); }
// 0x08B10CC4: calls 0x08B34888 on self + 0x14 and on a1 + 4, then 0x08B1FCD4(self + 0x58, a1 + 0x3C), clears the word at a1 + 0xA4,
// calls 0x08B34B24(a1 + 4). Tail-calls 0x08B34B24(self + 0x14).
void func_08B10CC4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[19] = G[4] + 0x14u; G[18] = G[5] + 4u; G[17] = G[4]; G[4] = G[19]; G[16] = G[5]; call_here(rt, ctx, 0x08B34888u); G[4] = G[18]; call_here(rt, ctx, 0x08B34888u); G[4] = G[17] + 0x58u; G[5] = G[16] + 0x3Cu; call_here(rt, ctx, 0x08B1FCD4u); G[4] = G[18]; put(rt, G[16] + 0xA4u, 0u); call_here(rt, ctx, 0x08B34B24u); G[4] = G[19]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; jump(ctx, 0x08B34B24u); }
// 0x08B11434: same as 0x08B10CC4 with self + 0x4C in place of self + 0x58 (see there).
void func_08B11434(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[19] = G[4] + 0x14u; G[18] = G[5] + 4u; G[17] = G[4]; G[4] = G[19]; G[16] = G[5]; call_here(rt, ctx, 0x08B34888u); G[4] = G[18]; call_here(rt, ctx, 0x08B34888u); G[4] = G[17] + 0x4Cu; G[5] = G[16] + 0x3Cu; call_here(rt, ctx, 0x08B1FCD4u); G[4] = G[18]; put(rt, G[16] + 0xA4u, 0u); call_here(rt, ctx, 0x08B34B24u); G[4] = G[19]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; jump(ctx, 0x08B34B24u); }
// 0x08B0D510: walks the list at 0x08D7734C (node: +0 next, +4 object). For each object calls its vtable[0x44]() and adds to the total
// the result r as (carry + the callee's v1) << 22 | (r + 0x3FF) >> 10, carry = 1 when r + 0x3FF wraps. Returns the total in v0.
void func_08B0D510(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[16] = word(rt, 0x08D7734Cu); G[17] = 0u; while (G[16] != 0u) { G[4] = word(rt, G[16] + 4u); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x44u); call_here(rt, ctx, G[2]); G[4] = G[2] + 0x3FFu; G[6] = G[4] < G[2] ? 1u : 0u; G[5] = G[6] + G[3]; G[16] = word(rt, G[16]); G[2] = G[5] << 22; G[4] >>= 10; G[4] |= G[2]; G[17] += G[4]; } G[2] = G[17]; } G[16] = s0; G[17] = s1; }
// 0x08B0D790: same as 0x08B0D510 with vtable[0x40] in place of vtable[0x44] (see there).
void func_08B0D790(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[16] = word(rt, 0x08D7734Cu); G[17] = 0u; while (G[16] != 0u) { G[4] = word(rt, G[16] + 4u); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x40u); call_here(rt, ctx, G[2]); G[4] = G[2] + 0x3FFu; G[6] = G[4] < G[2] ? 1u : 0u; G[5] = G[6] + G[3]; G[16] = word(rt, G[16]); G[2] = G[5] << 22; G[4] >>= 10; G[4] |= G[2]; G[17] += G[4]; } G[2] = G[17]; } G[16] = s0; G[17] = s1; }
// 0x08A5A28C: the target is word(a1 + 0x1C); when that is 0 it is word(word(a1 + 0x18) + 0xC), and when word(a1 + 0x18) is 0 first
// 0x08A5BB7C reports 0x08CAFA9C. When the word at a2 holds an object, its vtable[0x34]() result is stored as a byte at the target.
void func_08A5A28C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[2] = word(rt, G[5] + 0x1Cu); G[17] = G[6]; G[16] = G[2]; if (G[2] == 0u) { G[16] = word(rt, G[5] + 0x18u); G[4] = 0x08CAFA9Cu; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[16] = word(rt, G[16] + 0xCu); } G[3] = word(rt, G[17]); G[4] = G[3]; if (G[3] != 0u) { G[3] = word(rt, G[3]); G[2] = word(rt, G[3] + 0x34u); call_here(rt, ctx, G[2]); store8(G[16], G[2]); } } G[16] = s0; G[17] = s1; }
// 0x08AAC738: same as 0x08A5A28C with the constant 0x08CB32D4 and vtable[0x30]() in place of vtable[0x34]() (see there).
void func_08AAC738(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[2] = word(rt, G[5] + 0x1Cu); G[17] = G[6]; G[16] = G[2]; if (G[2] == 0u) { G[16] = word(rt, G[5] + 0x18u); G[4] = 0x08CB32D4u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[16] = word(rt, G[16] + 0xCu); } G[3] = word(rt, G[17]); G[4] = G[3]; if (G[3] != 0u) { G[3] = word(rt, G[3]); G[2] = word(rt, G[3] + 0x30u); call_here(rt, ctx, G[2]); store8(G[16], G[2]); } } G[16] = s0; G[17] = s1; }
// Calls 0x0886B2F4(word(a0)) and takes its result as an object. When that is not null: 0x0886A950(object, 0x08CA008C) and, when it returns
// nonzero, 0x0886AB7C(object, that a1). Then tail-calls 0x08879E14(a0, a1) with the arguments as they came. Keeps v0/v1/f0/a1 as the callees left them.
void func_08879FC8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[5]; G[17] = G[4]; G[4] = word(rt, G[4]); call_here(rt, ctx, 0x0886B2F4u); G[5] = 0x08CA008Cu; G[16] = G[2]; G[4] = G[2]; if (G[2] != 0u) { call_here(rt, ctx, 0x0886A950u); G[4] = G[16]; if (G[2] != 0u) call_here(rt, ctx, 0x0886AB7Cu); } G[4] = G[17]; G[5] = G[18]; } G[16] = s0; G[17] = s1; G[18] = s2; jump(ctx, 0x08879E14u); }
// Stores the vtable 0x08CC10C8 at a0, calls 0x0886AA0C(a0, 2); when the word at a0+0x74 is non-null, calls its virtual at +0 (the callee
// gets that object and the word at a0+0x70) and clears the words at a0+0x74 and a0+0x70; then tail-calls 0x08B64654(a0) after 0x0886A858(a0).
void func_0887E908(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CC10C8u; G[5] = 2u; G[17] = G[4] + 0x70u; G[16] = G[4]; put(rt, G[4], G[2]); call_here(rt, ctx, 0x0886AA0Cu); G[3] = word(rt, G[17] + 4u); G[4] = G[3]; if (G[3] != 0u) { G[3] = word(rt, G[3]); G[2] = word(rt, G[3]); G[5] = word(rt, G[16] + 0x70u); call_here(rt, ctx, G[2]); put(rt, G[17] + 4u, 0u); put(rt, G[16] + 0x70u, 0u); } G[4] = G[16]; call_here(rt, ctx, 0x0886A858u); G[4] = G[16]; } G[16] = s0; G[17] = s1; jump(ctx, 0x08B64654u); }
// Calls 0x08B344E0 on the owner's +0xEC part, then the object's virtual slot 0x50 with -1. A non-null result gets the two
// arguments (a2, a3 of this call) stored at +0x28 / +0x2C. Tail-calls 0x08B3457C on the owner's +0xEC part.
void func_088E6A9C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x10u); G[19] = G[7]; G[18] = G[6]; G[16] = G[4]; G[4] = word(rt, G[4]) + 0xECu; call_here(rt, ctx, 0x08B344E0u); G[4] = word(rt, G[16]); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x50u); G[5] = 0xFFFFFFFFu; call_here(rt, ctx, G[2]); if (G[2] != 0u) { put(rt, G[2] + 0x28u, G[18]); put(rt, G[2] + 0x2Cu, G[19]); } G[4] = word(rt, G[16]) + 0xECu; } G[16] = s0; G[18] = s2; G[19] = s3; jump(ctx, 0x08B3457Cu); }
// Calls 0x08B344E0 on the owner's +0xEC part, then the object's virtual slot 0x50 with the second argument. When that returns a
// pointer, the result is its signed halfword at +0x1C, else 0. Then 0x08B3457C runs on the owner's +0xEC part and the value is returned.
void func_088E6F94(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = 0u; G[17] = G[4]; G[16] = G[5]; G[4] = word(rt, G[4]) + 0xECu; call_here(rt, ctx, 0x08B344E0u); G[4] = word(rt, G[17]); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x50u); G[5] = G[16]; call_here(rt, ctx, G[2]); if (G[2] != 0u) G[18] = sext(load16(G[2] + 0x1Cu), 16u); G[4] = word(rt, G[17]) + 0xECu; call_here(rt, ctx, 0x08B3457Cu); G[2] = G[18]; } G[16] = s0; G[17] = s1; G[18] = s2; }
// Clears a holder whose first word is set to 0x08CC3B48 and then to 0x08CBF518: 0x088F1C98 runs on the holder first. When the
// inner object at +0xC is set, its virtual slot 0 is called with the word at +8 as argument and both links are cleared (the
// inner pointer at +0xC and the word at +8). Tail-calls 0x08B64654 on the holder.
void func_088F1CC0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CC3B48u; G[17] = G[4] + 8u; G[16] = G[4]; put(rt, G[4], G[2]); call_here(rt, ctx, 0x088F1C98u); G[3] = word(rt, G[17] + 4u); G[4] = G[3]; if (G[3] != 0u) { G[3] = word(rt, G[3]); G[2] = word(rt, G[3]); G[5] = word(rt, G[16] + 8u); call_here(rt, ctx, G[2]); put(rt, G[17] + 4u, 0u); } put(rt, G[16] + 8u, 0u); G[2] = 0x08CBF518u; put(rt, G[16], G[2]); G[4] = G[16]; } G[16] = s0; G[17] = s1; jump(ctx, 0x08B64654u); }
// Calls 0x08AF12A4 on the word at +4 of the object, then on the word at +8 when it is set (each with the second argument), and
// tail-calls 0x08AF12A4 on the word at +0xC when that is set (returns 0 otherwise).
void func_08909928(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; bool tail = false; { GuestFrame frame(ctx, 0x10u); G[17] = G[5]; G[16] = G[4]; G[4] = word(rt, G[4] + 4u); call_here(rt, ctx, 0x08AF12A4u); G[2] = word(rt, G[16] + 8u); G[5] = G[17]; G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x08AF12A4u); G[2] = word(rt, G[16] + 0xCu); G[5] = G[17]; G[4] = G[2]; tail = G[2] != 0u; } G[16] = s0; G[17] = s1; if (tail) jump(ctx, 0x08AF12A4u); }
// Reserves a stack block sized from the record at a0+4 (its word at +0x18 plus 0x1E, rounded down to 16), calls 0x089393B4 on it
// with a0 and a1 as given, then 0x089396F8 with a0, the block and the caller's a2. The stack is restored afterwards.
void func_08939828(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t fp = G[30]; { GuestFrame frame(ctx, 0x30u); G[30] = G[29]; G[18] = G[6]; G[17] = G[4]; G[3] = word(rt, G[4] + 4u); G[2] = word(rt, G[3] + 0x18u) + 0x1Eu; G[2] = G[2] >> 4 << 4; G[29] -= G[2]; G[6] = G[29]; call_here(rt, ctx, 0x089393B4u); G[4] = G[17]; G[5] = G[29]; G[6] = G[18]; call_here(rt, ctx, 0x089396F8u); G[29] = G[30]; } G[16] = s0; G[17] = s1; G[18] = s2; G[30] = fp; }
// 0x089BF71C: runs 0x08B344E0(self+0x2B0), then calls the method at slot 0x78 of the object stored at self+0x264 with
// (object, arg). A missing object is reported through 0x08A5BB7C first. Tail-jumps to 0x08B3457C with self+0x2B0.
// Fills a 0x30-byte frame with the float arguments f12/f13 and their sums with f14/f15, then calls the vtable slot 0x10C of the word at
// 0x08C8CC14's object (a1 = that object, a2 = 4, a3 = the frame, t0 = t1 = 0). No value is returned by this function itself.
// Initialises an object: 0x08A02B98 first, then the vtable words 0x08CBB320 (+0), 0x08CBB578 (+0x38) and 0x08D74FDC (+0x118),
// 0x08A03794 on its +0x11C block with 0x08CF6ED8, 0x08B487AC on +0x120, and bit 8 is set in the word at +0x60 (returned).
void func_089BF71C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4] + 0x2B0u; G[16] = G[4]; G[4] = G[17]; G[18] = G[5]; call_here(rt, ctx, 0x08B344E0u); G[4] = 0x08CA5EA4u; G[16] = word(rt, G[16] + 0x264u); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[4] = G[16]; G[2] = word(rt, G[3] + 0x78u); G[5] = G[18]; call_here(rt, ctx, G[2]); G[4] = G[17]; } G[16] = s0; G[17] = s1; G[18] = s2; jump(ctx, 0x08B3457Cu); }
// 0x089E63F0: stores a2 in the frame, calls 0x08969188(slot, frame) and 0x089E6218(self, arg, slot), then
// 0x08A5B9EC(slot), where slot is sp+4. Sets self+0x1A4 to self+0x19C and self+0x1D8 to 2. Returns 2.
void func_089E63F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[16] = frame.at(4u); G[18] = G[5]; G[5] = frame.at(0u); G[17] = G[4]; G[4] = G[16]; put(rt, frame.at(0u), G[6]); call_here(rt, ctx, 0x08969188u); G[4] = G[17]; G[5] = G[18]; G[6] = G[16]; call_here(rt, ctx, 0x089E6218u); G[4] = G[16]; call_here(rt, ctx, 0x08A5B9ECu); G[3] = word(rt, G[17] + 0x19Cu); G[2] = 2u; put(rt, G[17] + 0x1D8u, G[2]); put(rt, G[17] + 0x1A4u, G[3]); } G[16] = s0; G[17] = s1; G[18] = s2; }
// 0x08A15534 (leaf): walks the box list at self+0x3C..0x40 back to its last 16-byte entry. When that box has a positive
// x extent and then a positive y extent, copies it to a1 (four floats, when a1 is not the box itself) and returns 1; else 0.
void func_08A15534(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 dest = ctx.gpr[5];
    const u32 first = word(rt, self + 0x3Cu);
    const u32 last = word(rt, self + 0x40u);
    const u32 box = last - 0x10u;
    u32 found = 0u;
    float f0 = ctx.fpr[0];
    if (first != last) {
        const float x0 = float_at(rt, box);
        const float x1 = float_at(rt, box + 8u);
        f0 = x1 - x0;
        if (0.0f < f0) {
            const float y1 = float_at(rt, box + 0xCu);
            const float y0 = float_at(rt, box + 4u);
            f0 = y1 - y0;
            if (0.0f < f0) {
                found = 1u;
                if (box != dest) {
                    put_float(rt, dest + 0xCu, y1);
                    put_float(rt, dest, x0);
                    put_float(rt, dest + 4u, y0);
                    put_float(rt, dest + 8u, x1);
                }
            }
        }
    }
    ctx.fpr[0] = f0;
    ctx.gpr[2] = found;
}
// 0x08A39B70: 0x08A39AF0(sp) yields an object at sp+0. Without one, reports 0x08CAD480 through 0x08A5BB7C. Then runs
// 0x08B344E0 on object+0x124, clears three words at object+0x14 (+0x4, +0x8, +0xC) and calls 0x08B3457C on object+0x124.
// Finishes with 0x08A5B9EC(sp).
void func_08A39B70(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A39AF0u); G[4] = 0x08CAD480u; G[2] = word(rt, frame.at(0u)); G[17] = G[2] + 0x124u; G[16] = G[2] + 0x14u; if (G[2] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[17]; call_here(rt, ctx, 0x08B344E0u); G[4] = G[17]; put(rt, G[16] + 0xCu, 0u); put(rt, G[16] + 4u, 0u); put(rt, G[16] + 8u, 0u); call_here(rt, ctx, 0x08B3457Cu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; }
// 0x08AAD510: 0x08AACE40(self, 0), 0x08B28DC4(self+0x84) and 0x08C345A8(self+0x68, word at self+0x70). When self is set
// and differs from self+0x68, 26 backwards steps of 4 bytes from self+0x64 each call 0x08A69D68.
void func_08AAD510(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[5] = 0u; G[17] = G[4]; call_here(rt, ctx, 0x08AACE40u); G[16] = G[17] + 0x68u; G[4] = G[17] + 0x84u; call_here(rt, ctx, 0x08B28DC4u); G[5] = word(rt, G[16] + 8u); G[4] = G[16]; call_here(rt, ctx, 0x08C345A8u); if (G[17] != 0u && G[17] != G[16]) { G[17] = 0x1Au; G[16] -= 4u; do { G[17] -= 1u; G[4] = G[16]; call_here(rt, ctx, 0x08A69D68u); G[16] -= 4u; } while (G[17] != 0u); } } G[16] = s0; G[17] = s1; }
// 0x08AC38AC: 0x08B344E0(self+0x18C). When the byte at self+0x1B4 is set, 0x08AC381C(self) runs and the result of
// 0x08AC2DEC(self) is returned; otherwise the result is -1. Then 0x08B3457C(self+0x18C) runs and v0 is that result.
void func_08AC38AC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4] + 0x18Cu; G[16] = G[4]; G[4] = G[17]; G[18] = 0xFFFFFFFFu; call_here(rt, ctx, 0x08B344E0u); G[4] = G[16]; G[2] = load8(G[16] + 0x1B4u); if (G[2] != 0u) { call_here(rt, ctx, 0x08AC381Cu); G[4] = G[16]; call_here(rt, ctx, 0x08AC2DECu); G[18] = G[2]; } G[4] = G[17]; call_here(rt, ctx, 0x08B3457Cu); G[2] = G[18]; } G[16] = s0; G[17] = s1; G[18] = s2; }
// Object at a0 (this): calls 0x08B34888(this + 8); when the float at +0x560 is 0.0 clears the byte at +0x566. Takes the
// pointer at +0x56C and clears it, calls 0x08B34B24(this + 8) and, when that pointer was set, 0x08AC69C0(pointer). Clears +0x5A4.
void func_08AC77B0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4] + 8u; G[17] = G[4]; G[4] = G[16]; call_here(rt, ctx, 0x08B34888u); ctx.fpr[0] = 0.0f; ctx.fpr[1] = float_at(rt, G[17] + 0x560u); G[4] = G[16]; if (ctx.fpr[1] == ctx.fpr[0]) store8(G[17] + 0x566u, 0u); G[16] = word(rt, G[17] + 0x56Cu); put(rt, G[17] + 0x56Cu, 0u); call_here(rt, ctx, 0x08B34B24u); G[4] = G[16]; if (G[16] != 0u) call_here(rt, ctx, 0x08AC69C0u); put(rt, G[17] + 0x5A4u, 0u); } G[16] = s0; G[17] = s1; }
// Object a1: sets its flag byte +0xE8 and, through setup_record (flags 0x800, table 0x08ACD7E8, arg -2), stores the
// result at +0xE4.
void func_08ACE96C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x20u); G[2] = 1u; G[3] = 0x800u; G[4] = 3u; G[16] = G[5]; store8(G[5] + 0xE8u, G[2]); G[5] = 0xFFFFFFFEu; G[2] = 0x08ACD7E8u; put(rt, frame.at(4u), G[3]); put(rt, frame.at(0xCu), G[16]); put(rt, frame.at(8u), G[2]); put(rt, frame.at(0u), 0u); call_here(rt, ctx, 0x08B2E314u); G[4] = G[2]; call_here(rt, ctx, 0x08B2E134u); G[6] = G[2]; G[4] = frame.at(8u); G[5] = frame.at(0u); G[7] = 0u; call_here(rt, ctx, 0x08B1B92Cu); put(rt, G[16] + 0xE4u, G[2]); } G[16] = s0; }
// Object a0: calls its vtable slot 0x74 with (0x08B41AD0, this), slot 0x78 with (0x08B447B0, this), then tail-jumps
// through slot 0x6C with (0x08B45EB8, this). The object is the one at +0xB0 of this.
void func_08B40080(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[5] = 0x08B41AD0u; G[16] = G[4]; G[4] = word(rt, G[4] + 0xB0u); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x74u); G[6] = G[16]; call_here(rt, ctx, G[2]); G[4] = word(rt, G[16] + 0xB0u); G[6] = G[16]; G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x78u); G[5] = 0x08B447B0u; call_here(rt, ctx, G[2]); G[4] = word(rt, G[16] + 0xB0u); G[6] = G[16]; G[2] = word(rt, G[4]); G[25] = word(rt, G[2] + 0x6Cu); G[5] = 0x08B45EB8u; } G[16] = s0; jump(ctx, G[25]); }
void func_08B805F8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    call_with_errno(rt, ctx, 0x08B77954u, {ctx.gpr[5]});
}
void func_08C70078(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; bool tail = false; { GuestFrame frame(ctx, 0x10u); G[17] = G[4]; G[3] = word(rt, G[4]); G[2] = word(rt, G[3] - 0xCu); G[2] = G[4] + G[2]; G[4] = word(rt, G[2] + 0x78u); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x30u); G[16] = G[6]; call_here(rt, ctx, G[2]); if (G[16] != G[2]) { G[2] = word(rt, G[17]); G[4] = word(rt, G[2] - 0xCu); G[4] = G[17] + G[4]; G[5] = word(rt, G[4] + 0x14u) | 1u; tail = true; } } G[16] = s0; G[17] = s1; if (tail) jump(ctx, 0x08C54CFCu); }
void func_08C73368(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[18] = G[5] + 0x1Cu; G[16] = G[5]; G[5] = G[18]; G[19] = G[4]; G[17] = G[6]; call_here(rt, ctx, 0x08B5C450u); G[4] = G[16]; G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 8u); G[5] = G[17]; call_here(rt, ctx, G[2]); G[4] = G[18]; G[5] = G[17]; call_here(rt, ctx, 0x08B5D1E0u); G[2] = G[19]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_193
} // namespace gt::game

#define HOT193(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_193::name, gt::ReturnKind::kind)
// HOT193(0x088390FCu, func_088390FC, Word);  // no comparable synthetic case yet
// HOT193(0x08B10CC4u, func_08B10CC4, Word);  // no comparable synthetic case yet
// HOT193(0x08B11434u, func_08B11434, Word);  // no comparable synthetic case yet
// HOT193(0x08B0D510u, func_08B0D510, Word);  // no comparable synthetic case yet
// HOT193(0x08B0D790u, func_08B0D790, Word);  // no comparable synthetic case yet
// HOT193(0x08A5A28Cu, func_08A5A28C, Word);  // no comparable synthetic case yet
// HOT193(0x08AAC738u, func_08AAC738, Word);  // no comparable synthetic case yet
// HOT193(0x08879FC8u, func_08879FC8, Word);  // no comparable synthetic case yet
// HOT193(0x0887E908u, func_0887E908, Word);  // no comparable synthetic case yet
// HOT193(0x088E6A9Cu, func_088E6A9C, Word);  // no comparable synthetic case yet
// HOT193(0x088E6F94u, func_088E6F94, Word);  // no comparable synthetic case yet
// HOT193(0x088F1CC0u, func_088F1CC0, Word);  // no comparable synthetic case yet
// HOT193(0x08909928u, func_08909928, Word);  // no comparable synthetic case yet
// HOT193(0x08939828u, func_08939828, Word);  // no comparable synthetic case yet
// HOT193(0x089BF71Cu, func_089BF71C, Word);  // no comparable synthetic case yet
// HOT193(0x089E63F0u, func_089E63F0, Word);  // no comparable synthetic case yet
HOT193(0x08A15534u, func_08A15534, Word);
// HOT193(0x08A39B70u, func_08A39B70, Word);  // no comparable synthetic case yet
// HOT193(0x08AAD510u, func_08AAD510, Word);  // no comparable synthetic case yet
// HOT193(0x08AC38ACu, func_08AC38AC, Word);  // no comparable synthetic case yet
// HOT193(0x08AC77B0u, func_08AC77B0, Word);  // no comparable synthetic case yet
// HOT193(0x08ACE96Cu, func_08ACE96C, Word);  // no comparable synthetic case yet
// HOT193(0x08B40080u, func_08B40080, Word);  // no comparable synthetic case yet
HOT193(0x08B805F8u, func_08B805F8, Word);
// HOT193(0x08C70078u, func_08C70078, Word);  // no comparable synthetic case yet
// HOT193(0x08C73368u, func_08C73368, Word);  // no comparable synthetic case yet
