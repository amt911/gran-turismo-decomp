// Hot batch 278: sixty-three to sixty-six-instruction functions no route reaches, written by hand from `tools.disasm`
// and verified by synthetic cases (a bit-count tail call, list teardown, stream flush, table regeneration and
// one-shot dispatchers).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>
#include <utility>

namespace gt::game {
namespace hot_batch_278 {
namespace {

using namespace gt::game::hot;

std::uint32_t sext(std::uint32_t value, unsigned bits) {
    const unsigned shift = 32u - bits;
    return static_cast<std::uint32_t>(static_cast<std::int32_t>(value << shift) >> shift);
}
std::uint32_t sra(std::uint32_t value, unsigned bits) { return static_cast<std::uint32_t>(static_cast<std::int32_t>(value) >> bits); }
// `ins value, source, position, 1`: the bit at `position` replaced by source's lowest bit.
constexpr std::uint32_t ins(std::uint32_t value, std::uint32_t source, unsigned position) {
    return (value & ~(1u << position)) | ((source & 1u) << position);
}
// The `lui` half of an address whose `lo` is added as a signed 16-bit immediate.
constexpr std::uint32_t high_half(std::uint32_t address) { return (address + 0x8000u) & 0xFFFF0000u; }
std::uint32_t bits_of(float value) { return std::bit_cast<std::uint32_t>(value); }
void jump(psprecomp::AllegrexContext &ctx, std::uint32_t target) { ctx.pc = target; }
// Allegrex `trunc.w.s`: toward zero; NaN and out of range give 0x7FFFFFFF.
std::int32_t trunc_w_s(float value) {
    if (value < -2147483648.0f) return static_cast<std::int32_t>(0x80000000u);  // Allegrex saturates both ways
    if (!(value < 2147483648.0f)) return 0x7FFFFFFF;
    return static_cast<std::int32_t>(value);
}
// `div`: lo the quotient, hi the remainder, both toward zero; INT_MIN / -1 gives INT_MIN and 0 (no host trap), and a
// zero divisor leaves hi = the dividend and lo = -1 (dividend >= 0) or 1, as Allegrex does.
void divide(psprecomp::AllegrexContext &ctx, std::uint32_t dividend, std::uint32_t divisor) {
    const auto a = static_cast<std::int32_t>(dividend);
    const auto b = static_cast<std::int32_t>(divisor);
    if (b == 0) { ctx.lo = a >= 0 ? 0xFFFFFFFFu : 1u; ctx.hi = dividend; return; }
    if (b == -1) { ctx.lo = static_cast<std::uint32_t>(0u - dividend); ctx.hi = 0u; return; }
    ctx.lo = static_cast<std::uint32_t>(a / b);
    ctx.hi = static_cast<std::uint32_t>(a % b);
}
// A `jal` with the registers as they stand (the caller's frame already open); v0 / v1 / f0 back as the callee left them.
void call_here(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t target) {
    const GuestResult result = call_guest(rt, ctx, target, {}, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}
// The same inside a frame of `bytes` (`addiu sp, sp, -bytes; sw ra; jal; ...; jr ra`).
void call_with(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t target, std::uint32_t bytes) {
    GuestFrame frame(ctx, bytes);
    call_here(rt, ctx, target);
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

u32 signed_byte(psprecomp::Runtime &rt, u32 address) {
    return static_cast<u32>(static_cast<s32>(static_cast<std::int8_t>(rt.memory().load8(address))));
}
u32 signed_half(psprecomp::Runtime &rt, u32 address) {
    return static_cast<u32>(static_cast<s32>(static_cast<std::int16_t>(rt.memory().load16(address))));
}

// A `jal` with a0.. loaded from `arguments` first; v0 / v1 / f0 as the callee left them.
std::uint32_t call_args(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t target,
                        std::initializer_list<std::uint32_t> arguments) {
    unsigned reg = 4u;
    for (const std::uint32_t argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    call_here(rt, ctx, target);
    return ctx.gpr[2];
}

} // namespace

#define G ctx.gpr
#define load8(address) rt.memory().load8(address)
#define load16(address) rt.memory().load16(address)
#define store8(address, value) rt.memory().store8((address), static_cast<std::uint8_t>(value))
#define store16(address, value) rt.memory().store16((address), static_cast<std::uint16_t>(value))

void func_0884FE7C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x1Cu), G[31]); G[17] = frame.at(4u); G[18] = G[4]; G[4] = G[17]; call_here(rt, ctx, 0x088547C4u); G[16] = word(rt, frame.at(4u)); if (G[16] == 0u) { G[4] = 0x08C9D3BCu; call_here(rt, ctx, 0x08A5BB7Cu); } G[4] = G[16]; call_here(rt, ctx, 0x08854678u); G[16] = G[2]; G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16]; call_here(rt, ctx, 0x088A5D0Cu); G[4] = 0x38u; G[16] = G[2]; call_here(rt, ctx, 0x08B2B5E0u); G[6] = G[2]; G[7] = G[2]; G[8] = G[16] + 0x30u; do { G[2] = word(rt, G[16]); G[3] = word(rt, G[16] + 4u); G[4] = word(rt, G[16] + 8u); G[5] = word(rt, G[16] + 0xCu); put(rt, G[7], G[2]); G[16] += 0x10u; G[7] += 0x10u; put(rt, G[7] - 0xCu, G[3]); put(rt, G[7] - 8u, G[4]); put(rt, G[7] - 4u, G[5]); } while (G[16] != G[8]); G[2] = word(rt, G[16] + 4u); G[3] = word(rt, G[16]); put(rt, G[7] + 4u, G[2]); G[8] = 0x0884F734u; put(rt, G[7], G[3]); G[4] = frame.at(0u); G[7] = 0xFFFFFFFFu; G[5] = word(rt, 0x08CE2D08u); G[9] = 0u; call_here(rt, ctx, 0x08A52AB8u); if (G[18] != frame.at(0u)) { G[4] = G[18]; G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } else G[5] = word(rt, frame.at(0u)); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[2] = word(rt, 0x08CE2CECu); G[2] += 1u; put(rt, 0x08CE2CECu, G[2]); G[17] = word(rt, frame.at(0x14u)); G[18] = word(rt, frame.at(0x18u)); G[16] = word(rt, frame.at(0x10u)); }  } }
void func_0885046C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x1Cu), G[31]); G[17] = frame.at(4u); G[18] = G[4]; G[4] = G[17]; call_here(rt, ctx, 0x088547C4u); G[16] = word(rt, frame.at(4u)); if (G[16] == 0u) { G[4] = 0x08C9D3BCu; call_here(rt, ctx, 0x08A5BB7Cu); } G[4] = G[16]; call_here(rt, ctx, 0x08854678u); G[16] = G[2]; G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16]; call_here(rt, ctx, 0x088A5D0Cu); G[16] = G[2]; G[2] = load8(G[2] + 0x300u); G[4] = 0x18u; G[17] = G[16] + 0x300u; if (G[2] != 0u) { call_here(rt, ctx, 0x08B2B5E0u); G[4] = word(rt, G[16] + 0x300u); G[5] = word(rt, G[17] + 8u); G[9] = word(rt, G[17] + 0xCu); G[11] = word(rt, G[17] + 0x14u); G[3] = word(rt, G[17] + 4u); G[10] = word(rt, G[17] + 0x10u); G[6] = G[2]; put(rt, G[2], G[4]); G[8] = 0x0884F734u; G[4] = frame.at(0u); put(rt, G[2] + 0xCu, G[9]); G[7] = 0xFFFFFFFFu; put(rt, G[2] + 4u, G[3]); G[9] = 0u; put(rt, G[2] + 8u, G[5]); put(rt, G[2] + 0x10u, G[10]); put(rt, G[2] + 0x14u, G[11]); G[5] = word(rt, 0x08CE2CF0u); call_here(rt, ctx, 0x08A52AB8u); if (G[18] != frame.at(0u)) { G[4] = G[18]; G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } else G[5] = word(rt, frame.at(0u)); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[2] = word(rt, 0x08CE2CECu); G[2] += 1u; put(rt, 0x08CE2CECu, G[2]); } G[17] = word(rt, frame.at(0x14u)); G[18] = word(rt, frame.at(0x18u)); G[16] = word(rt, frame.at(0x10u)); }  } }
// 0x08B1EDE8 (a0 = the state block): regenerates the 624-word table in place (227 words, then 396, then the last one).
// Each new word is the one 397 ahead, xored with its high bit joined to the next word's low 31 bits shifted right, and with
// the seed picked by that value's low bit; the two seeds sit in the frame, and v0 is left at the seed slot last used.
static u32 mt_twist(u32 upper, u32 lower, u32 far, u32 seed0, u32 seed1) {
    const u32 y = (upper & 0x80000000u) | (lower & 0x7FFFFFFFu);
    const u32 mag = (y & 1u) ? seed1 : seed0;
    return far ^ (y >> 1) ^ mag;
}
void func_08B1EDE8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 seed0 = word(rt, 0x08C93344u);
    const u32 seed1 = word(rt, 0x08C93348u);
    put(rt, frame.at(0u), seed0);
    put(rt, frame.at(4u), seed1);
    const u32 state = G[4];
    for (u32 k = 0; k < 0xE3u; ++k) {
        const u32 at = state + 4u * k;
        put(rt, at, mt_twist(word(rt, at), word(rt, at + 4u), word(rt, at + 0x634u), seed0, seed1));
    }
    for (u32 k = 0; k < 0x18Cu; ++k) {
        const u32 at = state + 0x38Cu + 4u * k;
        put(rt, at, mt_twist(word(rt, at), word(rt, at + 4u), word(rt, state + 4u * k), seed0, seed1));
    }
    const u32 upper = word(rt, state + 0x9BCu);
    const u32 lower = word(rt, state);
    put(rt, state + 0x9BCu, mt_twist(upper, lower, word(rt, state + 0x630u), seed0, seed1));
    put(rt, state + 0x9C0u, 0u);
    G[2] = frame.at(0u) + ((((upper & 0x80000000u) | (lower & 0x7FFFFFFFu)) & 1u) << 2);
}
// 0x08BD344C (a0 = the output block, a1..a2 = a range of halfwords, a3 = a block of the context): for each halfword in the
// range, 0x089063A8 (a0 = the block's +0xC, a1 = its +0x8) decides; when it answers non-zero, 0x08BD32A8 gets the halfword,
// 0x08906304 gets a pointer computed from the halfword (+0x30 of the block, 60 times the halfword, plus 4) and 0x08AF10C4
// follows. The output block gets the context words and returns as the output pointer.
void func_08BD344C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    auto &F = ctx.fpr;
    GuestFrame frame(ctx, 0x50u);
    put(rt, frame.at(0x40u), G[30]);
    put(rt, frame.at(0x38u), G[22]);
    put(rt, frame.at(0x34u), G[21]);
    put(rt, frame.at(0x2Cu), G[19]);
    put(rt, frame.at(0x3Cu), G[23]);
    put(rt, frame.at(0x30u), G[20]);
    put(rt, frame.at(0x28u), G[18]);
    put(rt, frame.at(0x44u), G[31]);
    put(rt, frame.at(0x24u), G[17]);
    put(rt, frame.at(0x20u), G[16]);
    const u32 first_word = word(rt, G[7]);
    put(rt, frame.at(0x10u), first_word);
    const u32 fp = word(rt, G[7] + 0x10u);
    const u32 context_c = word(rt, G[7] + 0xCu);
    const u32 context_4 = word(rt, G[7] + 0x4u);
    const u32 context_8 = word(rt, G[7] + 0x8u);
    const u32 out = G[4];
    const u32 end = G[6];
    u32 cursor = G[5];
    while (cursor != end) {
        const u32 index = load16(cursor);
        G[4] = context_c;
        G[5] = context_8;
        G[6] = index;
        call_here(rt, ctx, 0x089063A8u);
        cursor += 2u;
        if (G[2] == 0u) continue;
        store16(frame.at(0x0u), index);
        G[4] = context_4;
        G[5] = frame.at(0x0u);
        call_here(rt, ctx, 0x08BD32A8u);
        const u32 slot = G[2];
        const u32 block = word(rt, context_c + 0x30u) + ((index << 6) - (index << 4)) + 4u;
        G[4] = fp;
        G[5] = block;
        call_here(rt, ctx, 0x08906304u);
        F[12] = F[0];
        G[4] = first_word;
        G[5] = slot;
        call_here(rt, ctx, 0x08AF10C4u);
    }
    G[2] = out;
    G[3] = first_word;
    put(rt, out + 0x10u, fp);
    put(rt, out + 0x4u, context_4);
    put(rt, out + 0x8u, context_8);
    put(rt, out, first_word);
    put(rt, out + 0xCu, context_c);
    G[31] = word(rt, frame.at(0x44u));
}

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_278
} // namespace gt::game

#define HOT278(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_278::name, gt::ReturnKind::kind)
// HOT278(0x0884FE7Cu, func_0884FE7C, Word);  // no comparable synthetic case yet
// HOT278(0x0885046Cu, func_0885046C, Word);  // no comparable synthetic case yet
HOT278(0x08B1EDE8u, func_08B1EDE8, Word);
HOT278(0x08BD344Cu, func_08BD344C, Word);
