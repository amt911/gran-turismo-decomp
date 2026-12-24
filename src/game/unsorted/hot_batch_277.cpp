// Hot batch 277: sixty-five-instruction functions no route reaches, written by hand from `tools.disasm` and verified
// by synthetic cases (a corner quad from four axes, a bounded per-entry fit, a constructor over a temporary, a binary
// search over strings, a filtered list collect, a size-class lookup, a quaternion product and a retried draw).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>
#include <utility>

namespace gt::game {
namespace hot_batch_277 {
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

} // namespace

#define G ctx.gpr
#define load8(address) rt.memory().load8(address)
#define load16(address) rt.memory().load16(address)
#define store8(address, value) rt.memory().store8((address), static_cast<std::uint8_t>(value))
#define store16(address, value) rt.memory().store16((address), static_cast<std::uint16_t>(value))

// 0x0895469C (a0 = the object; +0x8 points at a float pair, +0xC at a table of float pairs): four steps, i = 0..3. Each calls
// 0x08955300(object, i) for a destination, stores two floats there (the object's +0x28/+0x2C scaled by the table entry at
// (i >> 1) * 4 + table + 0x28, negated for even i), then adds (i < 2) or subtracts the object's +0x1C/+0x20 products with the
// entry's +0x10 float. v0 = table + 4 at the end, f0 / f1 = the last destination's pair.
void func_0895469C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x20u); auto &F = ctx.fpr; put(rt, frame.at(0x10u), G[20]); G[20] = 4u; put(rt, frame.at(8u), G[18]); G[18] = G[4]; put(rt, frame.at(0u), G[16]); G[16] = 0u; put(rt, frame.at(0x14u), G[31]); put(rt, frame.at(0xCu), G[19]); put(rt, frame.at(4u), G[17]); G[17] = word(rt, G[4] + 8u); G[19] = word(rt, G[4] + 0xCu); G[5] = G[16]; do { G[4] = G[18]; call_here(rt, ctx, 0x08955300u); G[4] = G[2]; G[2] = sra(G[16], 1); G[5] = G[2] << 2; G[3] = G[5] + G[19]; F[2] = float_at(rt, G[3] + 0x28u); F[0] = float_at(rt, G[17] + 0x28u); F[1] = float_at(rt, G[17] + 0x2Cu); G[2] = G[16] & 1u; F[0] = F[0] * F[2]; F[1] = F[2] * F[1]; if (G[2] == 0u) { F[0] = -F[0]; F[1] = -F[1]; } put_float(rt, G[4], F[0]); put_float(rt, G[4] + 4u, F[1]); G[2] = G[5] + G[19]; F[0] = float_at(rt, G[2] + 0x10u); F[2] = float_at(rt, G[17] + 0x1Cu); F[1] = float_at(rt, G[17] + 0x20u); G[3] = static_cast<std::int32_t>(G[16]) < 2 ? 1u : 0u; F[2] = F[2] * F[0]; F[3] = F[0] * F[1]; F[0] = float_at(rt, G[4]); F[1] = float_at(rt, G[4] + 4u); if (G[3] != 0u) { F[0] = F[2] + F[0]; F[1] = F[3] + F[1]; } else { F[0] = F[0] - F[2]; F[1] = F[1] - F[3]; } put_float(rt, G[4], F[0]); put_float(rt, G[4] + 4u, F[1]); G[16] += 1u; G[5] = G[16]; } while (G[16] != G[20]); G[20] = word(rt, frame.at(0x10u)); G[19] = word(rt, frame.at(0xCu)); G[18] = word(rt, frame.at(8u)); G[17] = word(rt, frame.at(4u)); G[16] = word(rt, frame.at(0u)); } } }

void func_089D9A84(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x30u); auto &F = ctx.fpr; put(rt, frame.at(0x10u), G[31]); put(rt, frame.at(0xCu), G[19]); put(rt, frame.at(4u), G[17]); G[17] = 0u; put(rt, frame.at(0u), G[16]); G[16] = G[4]; put(rt, frame.at(8u), G[18]); put_float(rt, frame.at(0x20u), F[20]); put(rt, G[4] + 0x94u, 0u); call_here(rt, ctx, 0x089D83F4u); G[3] = word(rt, G[16]); put_float(rt, G[16] + 0x98u, F[0]); G[2] = word(rt, G[3] + 0x1C8u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[19] = G[2]; put(rt, G[16] + 0xA4u, 0u); bool reload = true; if (static_cast<std::int32_t>(G[2]) > 0) { while (true) { F[20] = float_at(rt, G[16] + 0x98u); G[3] = word(rt, G[16]); G[2] = load8(G[16] + 0x8Cu); put_float(rt, G[16] + 0x94u, F[20]); G[4] = G[16]; G[5] = G[17]; G[18] = word(rt, G[3] + 0x1D4u); if (G[2] != 0u) { G[2] = word(rt, G[3] + 0x1C8u); call_here(rt, ctx, G[2]); G[2] -= G[17]; G[5] = G[2] - 1u; } G[4] = G[16]; call_here(rt, ctx, G[18]); F[0] = float_at(rt, G[2] + 0xCu); F[1] = float_at(rt, G[2] + 0x10u); F[2] = float_at(rt, G[2] + 0x14u); F[3] = float_at(rt, G[16] + 0x90u); F[0] = F[0] + F[1]; F[0] = F[0] + F[2]; F[0] = F[20] + F[0]; const bool over = F[3] < F[0]; put_float(rt, G[16] + 0x98u, F[0]); if (over) break; G[17] = word(rt, G[16] + 0xA4u); G[17] += 1u; G[2] = static_cast<std::int32_t>(G[17]) < static_cast<std::int32_t>(G[19]) ? 1u : 0u; put(rt, G[16] + 0xA4u, G[17]); if (G[2] == 0u) { reload = false; break; } } } if (reload) G[17] = word(rt, G[16] + 0xA4u); if (G[19] == G[17]) { G[2] = G[17] - 1u; put(rt, G[16] + 0xA4u, G[2]); } G[19] = word(rt, frame.at(0xCu)); G[18] = word(rt, frame.at(8u)); G[17] = word(rt, frame.at(4u)); G[16] = word(rt, frame.at(0u)); F[20] = float_at(rt, frame.at(0x20u)); } } }
// 0x08ADE3A8 (a0 = output array, a1 = argument, a2 = flag): walks the list that starts at the global 0x08D4067C (skipped when
// its +8 is negative) through +4, and for each node whose +0x8B has bit 1 clear (and, when a2 == 0, whose signed byte +0xE9
// is <= 0) with a nonzero +0x94, calls the selector (0x08AD8AF0 or 0x08AD8A84, by 0x08AD8BD0(a1) != 0) with (a1, +0x94);
// a nonzero result stores the node in the output array. v0 = the number of stored nodes.
void func_08ADE3A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 out = ctx.gpr[4];
    const u32 arg = ctx.gpr[5];
    const u32 flag = ctx.gpr[6];
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x18u}, {21u, 0x14u}, {20u, 0x10u}, {19u, 0xCu}, {18u, 0x8u}, {17u, 0x4u}, {16u, 0u}});
    const u32 selector = call_set(rt, ctx, 0x08AD8BD0u, {arg}) != 0u ? 0x08AD8AF0u : 0x08AD8A84u;
    const u32 head = word(rt, 0x08D4067Cu);
    u32 node = static_cast<s32>(word(rt, head + 0x8u)) < 0 ? 0u : head;
    u32 count = 0u;
    u32 dest = out;
    if (node != 0u) {
        do {
            if ((load8(node + 0x8Bu) & 2u) == 0u) {
                bool test = true;
                if (flag == 0u) test = static_cast<s32>(sext(load8(node + 0xE9u), 8)) <= 0;
                if (test) {
                    const u32 hook = word(rt, node + 0x94u);
                    if (hook != 0u && call_set(rt, ctx, selector, {arg, hook}) != 0u) {
                        put(rt, dest, node);
                        dest += 4u;
                        count += 1u;
                    }
                }
            }
            const u32 next = word(rt, node + 0x4u);
            node = static_cast<s32>(word(rt, next + 0x8u)) < 0 ? 0u : next;
        } while (node != 0u);
    }
    ctx.gpr[2] = count;
}
// 0x08B4B6B0 (a0 = out, a1 = A, a2 = B; four floats each at +0/+4/+8/+C): the quaternion product out = A * B, component
// by component (x, y, z, w). Every component rereads its inputs, as the asm does, so an out that aliases A or B behaves the same.
void func_08B4B6B0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    const u32 a = ctx.gpr[5];
    const u32 b = ctx.gpr[6];
    const auto fa = [&](u32 k) { return float_at(rt, a + k); };
    const auto fb = [&](u32 k) { return float_at(rt, b + k); };
    put_float(rt, out, ((fb(0xCu) * fa(0x0u) + fa(0xCu) * fb(0x0u)) - fb(0x4u) * fa(0x8u)) + fa(0x4u) * fb(0x8u));
    put_float(rt, out + 0x4u, ((fb(0xCu) * fa(0x4u) + fa(0xCu) * fb(0x4u)) + fb(0x0u) * fa(0x8u)) - fa(0x0u) * fb(0x8u));
    put_float(rt, out + 0x8u, ((fa(0x0u) * fb(0x4u) - fb(0x0u) * fa(0x4u)) + fb(0xCu) * fa(0x8u)) + fa(0xCu) * fb(0x8u));
    put_float(rt, out + 0xCu, ((fa(0xCu) * fb(0xCu) - fa(0x0u) * fb(0x0u)) - fa(0x4u) * fb(0x4u)) - fa(0x8u) * fb(0x8u));
}
#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_277
} // namespace gt::game

#define HOT277(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_277::name, gt::ReturnKind::kind)
// HOT277(0x089D9A84u, func_089D9A84, Word);  // no comparable synthetic case yet
HOT277(0x0895469Cu, func_0895469C, Word);
HOT277(0x08ADE3A8u, func_08ADE3A8, Word);
HOT277(0x08B4B6B0u, func_08B4B6B0, Word);
