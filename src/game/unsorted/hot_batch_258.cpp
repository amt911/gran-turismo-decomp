// Hot batch 258: seventy-one-instruction functions no route reaches, written by hand from `tools.disasm` and verified
// by synthetic cases (float clamps, a recursive hierarchy walk, code-length runs, file reads with seeks, list relinks,
// signed and unsigned divisions by three and handle-guarded calls).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>
#include <utility>

namespace gt::game {
namespace hot_batch_258 {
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
    if (!(value >= -2147483648.0f && value < 2147483648.0f)) return 0x7FFFFFFF;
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

// Turns a distance into a 0..1 fade: the incoming float is offset by 0x3E0E38E4 and, when the bias at +0x57C plus
// the scale at +0x580 is positive, divided by a factor read from the table at object + 0 and indexed by the +0x5F8
// byte; the limit at +0x6C4 (negated when that byte is clear) and the base at +0x6AC feed it. The answer is clamped
// to 0..1, and the output pointer (when given) gets the leftover over 0x3FB1C71D, divided by 0x4031C71D and clamped.
void func_088BCB80(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4], output = ctx.gpr[5];
    const u32 block = word(rt, object + 0x4u);
    const float one = std::bit_cast<float>(0x3F800000u);
    const float zero = 0.0f;
    const float reference = std::bit_cast<float>(0x3FB1C71Du);
    ctx.fpr[12] = ctx.fpr[12] + std::bit_cast<float>(0x3E0E38E4u);
    float value = ctx.fpr[12];
    const u32 flags = load8(block + 0x5F8u);
    float limit = float_at(rt, block + 0x6C4u);
    if (flags == 0u) limit = -limit;
    const float scale = float_at(rt, block + 0x580u);
    const float bias = float_at(rt, block + 0x57Cu) + scale;
    ctx.fpr[1] = one;
    if (!(bias <= zero)) {
        const float base = float_at(rt, block + 0x6ACu);
        const float factor = float_at(rt, (flags << 2) + word(rt, object) + 0x2F0u);
        value = limit - value;
        ctx.fpr[1] = (base + psp_mul(scale, factor)) / psp_mul(bias, factor) - value / reference;
        if (one < ctx.fpr[1]) ctx.fpr[1] = one;
        else if (ctx.fpr[1] < zero) ctx.fpr[1] = zero;
        if (output != 0u) {
            value = value - reference;
            if (value < zero) {
                put_float(rt, output, zero);
            } else {
                value = value / std::bit_cast<float>(0x4031C71Du);
                put_float(rt, output, value);
                if (one < value) put_float(rt, output, one);
            }
        }
    }
    ctx.fpr[0] = ctx.fpr[1];
}
// 0x088CAB30 (a0 = the object, with a count at +0x28): for each of the count entries, two 0x088FDC78 / 0x088FDB9C values (taken with the
// entry index) feed four 0x088CA740 calls on the four tables at +0x60, +0xA0, +0xE0 and +0x120 (stepping 0x108 per entry); the two results
// are stored at +0x160 and +0x164 of the entry. The answer is the loop's exit flag.
void func_088CAB30(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame,
                         {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {20u, 0x10u}, {21u, 0x14u}, {22u, 0x18u}, {31u, 0x1Cu}, {52u, 0x20u}, {53u, 0x24u}});
    ctx.gpr[2] = word(rt, self + 0x28u);
    if (static_cast<s32>(ctx.gpr[2]) > 0) {
        u32 index = 0u;
        u32 entry = self;
        u32 table_a = self + 0x60u, table_b = self + 0xA0u, table_c = self + 0xE0u, table_d = self + 0x120u;
        auto blend = [&](float value, u32 table, u32 flag) {
            ctx.fpr[12] = value;
            ctx.gpr[4] = self;
            ctx.gpr[5] = table;
            ctx.gpr[6] = flag;
            call_here(rt, ctx, 0x088CA740u);
        };
        do {
            ctx.gpr[4] = word(rt, self + 0x10u);
            ctx.gpr[5] = index;
            call_here(rt, ctx, 0x088FDC78u);
            const float first = ctx.fpr[0];
            ctx.gpr[4] = word(rt, self + 0x10u);
            ctx.gpr[5] = index;
            index += 1u;
            call_here(rt, ctx, 0x088FDB9Cu);
            const float second = ctx.fpr[0];
            blend(first, table_a, 1u);
            blend(first, table_b, 0u);
            blend(second, table_c, 1u);
            blend(second, table_d, 0u);
            put_float(rt, entry + 0x160u, first);
            table_a += 0x108u;
            table_b += 0x108u;
            put_float(rt, entry + 0x164u, second);
            table_c += 0x108u;
            table_d += 0x108u;
            ctx.gpr[2] = word(rt, self + 0x28u);
            ctx.gpr[2] = static_cast<s32>(index) < static_cast<s32>(ctx.gpr[2]) ? 1u : 0u;
            entry += 0x108u;
        } while (ctx.gpr[2] != 0u);
    }
}
// 0x089030EC (a0 = the object, a1 = a point, a2 and a3 = two points): when the lists at +0x8C and +0x90 are both set, the point a1 is
// searched through 0x088FB8F8 with +0x20 as the object, and on a non-zero answer 0x08901DB8 runs with the count at +0x94 less one.
// Otherwise the difference of the two points goes to 0x08B79BAC twice (once into the frame's local, once into a second slot) and
// 0x08908A14 finishes. The answer is the last callee's.
void func_089030EC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x50u); auto &F = ctx.fpr; const std::uint32_t local = frame.at(0u); put(rt, frame.at(0x40u), G[20]); G[3] = G[6]; G[20] = frame.at(0x18u); put(rt, frame.at(0x38u), G[18]); G[9] = G[7]; G[18] = G[5]; put(rt, frame.at(0x30u), G[16]); G[16] = G[4]; G[6] = 0xCu; put(rt, frame.at(0x44u), G[31]); G[4] = G[20]; put(rt, frame.at(0x3Cu), G[19]); put(rt, frame.at(0x34u), G[17]); G[2] = word(rt, G[16] + 0x8Cu); G[5] = G[3]; bool search = false; if (G[2] != 0u) { G[2] = word(rt, G[16] + 0x90u); G[17] = G[16] + 0x20u; G[19] = frame.at(0xCu); G[7] = G[3]; G[8] = G[9]; search = G[2] != 0u; } if (!search) { F[2] = float_at(rt, G[9] + 8u); F[1] = float_at(rt, G[9]); F[5] = float_at(rt, G[3]); F[0] = float_at(rt, G[9] + 4u); F[3] = float_at(rt, G[3] + 4u); F[4] = float_at(rt, G[3] + 8u); F[1] = F[1] - F[5]; F[0] = F[0] - F[3]; F[2] = F[2] - F[4]; put_float(rt, local, F[1]); put_float(rt, local + 4u, F[0]); put_float(rt, local + 8u, F[2]); call_here(rt, ctx, 0x08B79BACu); G[4] = frame.at(0x24u); G[5] = local; G[6] = 0xCu; call_here(rt, ctx, 0x08B79BACu); G[4] = G[18]; G[5] = G[16]; G[6] = G[20]; call_here(rt, ctx, 0x08908A14u); } else { G[4] = G[17]; G[5] = local; G[6] = G[19]; call_here(rt, ctx, 0x088FB8F8u); G[4] = G[16]; G[5] = G[18]; G[6] = G[17]; G[8] = G[19]; G[7] = local; G[9] = 0u; G[11] = 0u; if (G[2] != 0u) { G[10] = word(rt, G[16] + 0x94u) - 1u; call_here(rt, ctx, 0x08901DB8u); } } G[31] = word(rt, frame.at(0x44u)); G[20] = word(rt, frame.at(0x40u)); G[19] = word(rt, frame.at(0x3Cu)); G[18] = word(rt, frame.at(0x38u)); G[17] = word(rt, frame.at(0x34u)); G[16] = word(rt, frame.at(0x30u)); } } }
// 0x08926D84 (a0 = the object, f12 = a float; f0 = a scaled float): 0x08B1ED60(0x08CF28A8) then 0x08B1EFF8(its answer) gives a value; with the byte at
// 0x08CF28AC set the answer is the object's float at +4 times 0.00390625. Otherwise the word at +0x2C counts to 2 (and resets to 0) and, on the reset with the
// value above 0.836, 0x08B1ED60 / 0x08B1EFF8 run again and the object's +8 float becomes their answer times 256.0; f12 above 1.0 also sets +8 to 256.0. Then
// 0x08926564(object) runs with f12 = (+8) - (+4), and +4 becomes itself plus (+0xC times 0x08CDDD68), the answer being that sum times 0.00390625.
void func_08926D84(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{17u, 0x4u}, {16u, 0x0u}, {31u, 0x8u}, {52u, 0x10u}});
    ctx.gpr[16] = self;
    ctx.fpr[20] = ctx.fpr[12];
    call_set(rt, ctx, 0x08B1ED60u, {0x08CF28A8u});
    call_set(rt, ctx, 0x08B1EFF8u, {ctx.gpr[2]});
    const float level = ctx.fpr[0];
    if (load8(0x08CF28ACu) != 0u) {
        ctx.fpr[0] = psp_mul(float_at(rt, self + 0x4u), std::bit_cast<float>(0x3B800000u));
        return;
    }
    const u32 counter = word(rt, self + 0x2Cu);
    const bool loud = std::bit_cast<float>(0x3F55F92Du) < level;
    if (static_cast<s32>(counter) < 2) {
        put(rt, self + 0x2Cu, counter + 1u);
    } else {
        put(rt, self + 0x2Cu, 0u);
        if (loud) {
            call_set(rt, ctx, 0x08B1ED60u, {0x08CF28A8u});
            call_set(rt, ctx, 0x08B1EFF8u, {ctx.gpr[2]});
            put_float(rt, self + 0x8u, psp_mul(ctx.fpr[0], std::bit_cast<float>(0x43800000u)));
        }
    }
    if (1.0f < ctx.fpr[20]) put_float(rt, self + 0x8u, std::bit_cast<float>(0x43800000u));
    ctx.fpr[12] = float_at(rt, self + 0x8u) - float_at(rt, self + 0x4u);
    call_set(rt, ctx, 0x08926564u, {self});
    const float increment = psp_mul(float_at(rt, self + 0xCu), float_at(rt, 0x08CDDD68u));
    const float total = float_at(rt, self + 0x4u) + increment;
    ctx.fpr[0] = psp_mul(total, std::bit_cast<float>(0x3B800000u));
    put_float(rt, self + 0x4u, total);
}
// 0x089277E8 (a0 = the object, a1 = a value): when 0x089273B4 answers 0, the value at +0x1FB0 is checked by 0x088E1ADC and clamped
// through 0x088DA168 (written back minus one when it is not below the bound). The mode at +0x1FB8 is then matched against 4, 12 and 10,
// else against the states 2, 8 and 9 answered by 0x089277BC; with no match the object tail-calls 0x08927148(object, 4). A value that
// 0x088E1ADC accepts is tail-called to 0x08927440(object, +0x1FB0) when it differs from +0x1FB0. The answer is the call's answer.
void func_089277E8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    u32 target = 0u;
    {
        const u32 self = ctx.gpr[4];
        const u32 arg = ctx.gpr[5];
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}});
        const u32 index = word(rt, self + 0x1FB0u);
        call_here(rt, ctx, 0x089273B4u);
        if (ctx.gpr[2] == 0u) {
            bool clamp = true;
            if (static_cast<s32>(index) >= 0) {
                ctx.gpr[4] = arg;
                ctx.gpr[5] = index;
                call_here(rt, ctx, 0x088E1ADCu);
                if (ctx.gpr[2] == 0u) {
                    clamp = false;
                    const u32 current = word(rt, self + 0x1FB0u);
                    if (index != current) {
                        ctx.gpr[4] = self;
                        ctx.gpr[5] = current;
                        target = 0x08927440u;
                    }
                }
            }
            if (clamp) {
                ctx.gpr[4] = arg;
                call_here(rt, ctx, 0x088DA168u);
                if (static_cast<s32>(index) >= static_cast<s32>(ctx.gpr[2])) {
                    ctx.gpr[4] = arg;
                    call_here(rt, ctx, 0x088DA168u);
                    put(rt, self + 0x1FB0u, ctx.gpr[2] - 1u);
                }
                const u32 mode = word(rt, self + 0x1FB8u);
                bool done = false;
                for (u32 candidate : {4u, 0xCu, 0xAu}) {
                    ctx.gpr[2] = candidate;
                    if (mode == candidate) {
                        done = true;
                        break;
                    }
                }
                if (!done) {
                    for (u32 state : {2u, 8u, 9u}) {
                        ctx.gpr[4] = self;
                        call_here(rt, ctx, 0x089277BCu);
                        if (ctx.gpr[2] == state) {
                            done = true;
                            break;
                        }
                    }
                    if (!done) {
                        ctx.gpr[4] = self;
                        ctx.gpr[5] = 4u;
                        target = 0x08927148u;
                    }
                }
            }
        }
    }
    if (target != 0u) jump(ctx, target);
}
// 0x089591A0: after 0x08959180 returns a block of counts, the values at +0xAC..+0xC8 are split into thirds (or divided by 3n, n being the
// count at +0xA4) and stored at the six outputs (a2, a3, t0, t1, t2, t3). The answer is 1 when the count is not zero, else 0; with a count
// below 2 the last two outputs are zeroed instead of computed.
void func_089591A0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 out0 = ctx.gpr[6], out1 = ctx.gpr[7], out2 = ctx.gpr[8];
    const u32 out3 = ctx.gpr[9], out4 = ctx.gpr[10], out5 = ctx.gpr[11];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{21u, 0x14u}, {20u, 0x10u}, {19u, 0xCu}, {18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}, {31u, 0x18u}});
    auto divu_lo = [](u32 a, u32 b) -> u32 { return b == 0u ? 0xFFFFFFFFu : a / b; };
    auto mulhi = [](u32 x, u32 y) -> u32 {
        const std::int64_t product = static_cast<std::int64_t>(static_cast<s32>(x)) * static_cast<s32>(y);
        return static_cast<u32>(static_cast<std::uint64_t>(product) >> 32);
    };
    const u32 magic = 0x55555556u;
    auto third = [&](u32 value) -> u32 { return mulhi(value, magic) - sra(value, 31); };

    call_here(rt, ctx, 0x08959180u);
    const u32 block = ctx.gpr[2];
    const u32 count = word(rt, block + 0xA4u);
    const u32 denom = count * 3u;
    u32 result = 0u;
    if (count != 0u) {
        result = 1u;
        put(rt, out0, divu_lo(word(rt, block + 0xACu), denom));
        put(rt, out1, third(word(rt, block + 0xB0u)));
        put(rt, out2, divu_lo(word(rt, block + 0xB8u), denom));
        put(rt, out3, third(word(rt, block + 0xBCu)));
        if (static_cast<s32>(count) < 2) {
            put(rt, out4, 0u);
            put(rt, out5, 0u);
        } else {
            put(rt, out4, divu_lo(word(rt, block + 0xC4u), denom - 3u));
            put(rt, out5, third(word(rt, block + 0xC8u)));
        }
    }
    ctx.gpr[2] = result;
}
void func_0897B6E4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x30u); const std::uint32_t handle = frame.at(0u); G[5] = 0x08CF6ED8u; put(rt, frame.at(0x14u), G[17]); G[17] = G[4]; G[4] = handle; put(rt, frame.at(0x20u), G[20]); G[20] = 0x08CA0000u; put(rt, frame.at(0x1Cu), G[19]); G[19] = 1u; put(rt, frame.at(0x18u), G[18]); G[18] = G[17] + 0x74u; put(rt, frame.at(0x24u), G[31]); put(rt, frame.at(0x10u), G[16]); call_here(rt, ctx, 0x08A76AB4u); G[4] = G[17]; for (;;) { G[5] = handle; call_here(rt, ctx, 0x0897B5C0u); G[4] = 0x08CA2F7Cu; if (G[2] == 0u) break; G[16] = word(rt, handle); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x108u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[3] = word(rt, G[18] + 0xCu); G[6] = word(rt, G[18] + 8u); G[2] = G[3] - 1u; G[5] = sra(G[2], 31); G[4] = static_cast<std::int32_t>(G[2]) < 0 ? 1u : 0u; G[5] >>= 27; G[3] += 0x1Eu; if (G[4] == 0u) G[3] = G[2]; G[2] += G[5]; G[3] = sra(G[3], 5); G[2] &= 0x1Fu; G[2] -= G[5]; G[3] <<= 2; G[3] += G[6]; G[4] = G[2]; if (static_cast<std::int32_t>(G[2]) < 0) { G[4] = G[2] + 0x20u; G[3] -= 4u; } G[3] = word(rt, G[3]); G[2] = G[19] << (G[4] & 31u); G[2] &= G[3]; G[4] = G[17]; if (G[2] == 0u) break; } G[4] = G[17]; call_here(rt, ctx, 0x08977260u); G[16] = G[2]; G[4] = G[2]; call_here(rt, ctx, 0x089ABF68u); G[4] = G[16]; call_here(rt, ctx, 0x089A9570u); store8(G[17] + 0x1B5u, 0u); G[4] = handle; call_here(rt, ctx, 0x08A5B9ECu); G[31] = word(rt, frame.at(0x24u)); G[20] = word(rt, frame.at(0x20u)); G[19] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); } } }
// 0x08997C1C (a0 = the object, a1 and a2 = two values passed on): 0x08969330 decides first. When it answers 0, the head at +0x154 is
// relinked by 0x089966DC if it is live (its +4 word not zero). Otherwise 0x089BD4DC and 0x089A3130 find a first node and 0x08968C84 /
// 0x08965CE0 walk the list until one node answers; that node replaces the head at +0x154 (the old head goes through 0x08A5B930, the
// node through 0x08A5BA08) and 0x089966DC runs. The answer is 1 when 0x089966DC ran, else 0.
void func_08997C1C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 a1in = ctx.gpr[5];
    const u32 a2in = ctx.gpr[6];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {31u, 0x10u}});
    auto relink = [&](u32 node) {
        ctx.gpr[4] = self;
        ctx.gpr[5] = node;
        ctx.gpr[6] = a1in;
        ctx.gpr[7] = a2in;
        call_here(rt, ctx, 0x089966DCu);
    };
    u32 result = 0u;
    call_here(rt, ctx, 0x08969330u);
    if (ctx.gpr[2] == 0u) {
        const u32 head = word(rt, self + 0x154u);
        if (head != 0u && word(rt, head + 4u) != 0u) {
            relink(head);
            result = 1u;
        }
    } else {
        ctx.gpr[4] = self;
        call_here(rt, ctx, 0x089BD4DCu);
        if (ctx.gpr[2] != 0u) {
            ctx.gpr[4] = ctx.gpr[2];
            call_here(rt, ctx, 0x089A3130u);
            u32 node = ctx.gpr[2];
            bool found = false;
            while (node != 0u) {
                ctx.gpr[4] = node;
                call_here(rt, ctx, 0x08968C84u);
                if (ctx.gpr[2] != 0u) {
                    found = true;
                    break;
                }
                ctx.gpr[4] = node;
                call_here(rt, ctx, 0x08965CE0u);
                node = ctx.gpr[2];
            }
            if (found) {
                ctx.gpr[4] = node;
                call_here(rt, ctx, 0x08A5BA08u);
                const u32 old = word(rt, self + 0x154u);
                if (old != 0u) {
                    ctx.gpr[4] = old;
                    call_here(rt, ctx, 0x08A5B930u);
                }
                put(rt, self + 0x154u, node);
                relink(node);
                result = 1u;
            }
        }
    }
    ctx.gpr[2] = result;
}
// 0x089A1F58 (a0 = the list owner, a1 = an index): an index below the count from the owner's vtable slot +0x1C8 erases the element at
// begin + index * 40 through 0x08BF5450. Otherwise an item is built on the stack by 0x089D76A8 (vtable 0x08CCE6E0, fields +0x20 and +0x24
// zero) and appended at the list's end: copied field by field when the end is not null, end += 40; or passed to 0x08BF5120 when the end
// equals the capacity. 0x089D6684 finishes the item in both cases.
void func_089A1F58(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 index = ctx.gpr[5];
    GuestFrame frame(ctx, 0x40u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x30u}, {17u, 0x34u}, {31u, 0x38u}});
    const u32 item = frame.at(0u);
    const u32 list = self + 0xA8u;
    bool erase = false;
    if (static_cast<s32>(index) >= 0) {
        call_here(rt, ctx, word(rt, word(rt, self) + 0x1C8u));
        erase = static_cast<s32>(index) < static_cast<s32>(ctx.gpr[2]);
    }
    if (erase) {
        const u32 element = word(rt, list) + index * 0x28u;
        ctx.gpr[4] = list;
        ctx.gpr[5] = element;
        ctx.gpr[6] = element;
        call_here(rt, ctx, 0x08BF5450u);
        return;
    }
    ctx.gpr[4] = item;
    call_here(rt, ctx, 0x089D76A8u);
    ctx.gpr[5] = word(rt, list + 4u);
    const u32 cap = word(rt, list + 8u);
    put(rt, item, 0x08CCE6E0u);
    put(rt, item + 0x20u, 0u);
    put(rt, item + 0x24u, 0u);
    if (ctx.gpr[5] == cap) {
        ctx.gpr[4] = list;
        ctx.gpr[6] = item;
        call_here(rt, ctx, 0x08BF5120u);
    } else {
        const u32 end = ctx.gpr[5];
        if (end != 0u) {
            put_float(rt, end + 0xCu, float_at(rt, item + 0xCu));
            put_float(rt, end + 0x10u, float_at(rt, item + 0x10u));
            put_float(rt, end + 0x14u, float_at(rt, item + 0x14u));
            put(rt, end + 4u, word(rt, item + 4u));
            put(rt, end + 8u, word(rt, item + 8u));
            put_float(rt, end + 0x18u, float_at(rt, item + 0x18u));
            put_float(rt, end + 0x1Cu, float_at(rt, item + 0x1Cu));
            put_float(rt, end + 0x24u, float_at(rt, item + 0x24u));
            put_float(rt, end + 0x20u, float_at(rt, item + 0x20u));
            put(rt, end, 0x08CCE6E0u);
        }
        ctx.gpr[5] = end + 0x28u;
        put(rt, list + 4u, ctx.gpr[5]);
    }
    put(rt, item, 0x08CCE6E0u);
    ctx.gpr[4] = item;
    call_here(rt, ctx, 0x089D6684u);
}
void func_089A5AB0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x20u); G[2] = 0x08CBAD20u; put(rt, frame.at(0x10u), G[16]); G[16] = G[4]; put(rt, frame.at(0x1Cu), G[31]); G[4] += 0x16Cu; put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x14u), G[17]); put(rt, G[16], G[2]); G[2] = 0x08CBAF78u; put(rt, G[16] + 0x38u, G[2]); G[5] = word(rt, G[4] + 8u); call_here(rt, ctx, 0x08BF7980u); G[4] = G[16] + 0x154u; G[5] = word(rt, G[4] + 8u); call_here(rt, ctx, 0x08BF738Cu); G[4] = G[16] + 0x150u; call_here(rt, ctx, 0x08A5B9ECu); G[4] = word(rt, G[16] + 0x144u); if (G[4] != 0u) call_here(rt, ctx, 0x08A5B930u); G[4] = G[16] + 0x13Cu; call_here(rt, ctx, 0x08BF5ADCu); G[2] = 0x08D70000u; G[18] = 0x08D74FD0u; static constexpr std::uint32_t fields[3] = {0x130u, 0x12Cu, 0x128u}; for (unsigned i = 0; i < 3u; ++i) { G[4] = word(rt, G[16] + fields[i]); G[17] = G[4] - 0xCu; if (i == 2u) G[4] -= 4u; if (G[17] == G[18]) continue; if (i != 2u) G[4] -= 4u; G[5] = 0xFFFFFFFFu; call_here(rt, ctx, 0x08B60804u); if (i == 2u) G[4] = G[17]; if (static_cast<std::int32_t>(G[2]) > 0) continue; G[4] = G[17]; G[5] = frame.at(2u - i); call_here(rt, ctx, 0x08B8542Cu); } G[4] = G[16]; call_here(rt, ctx, 0x089A29E4u); G[31] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); } } }
void func_089C4DE0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x1850u); const std::uint32_t stream = frame.at(0u); put(rt, frame.at(0x1840u), G[20]); put(rt, frame.at(0x183Cu), G[19]); G[19] = G[4]; put(rt, frame.at(0x1838u), G[18]); put(rt, frame.at(0x1830u), G[16]); G[16] = G[5]; put(rt, frame.at(0x1844u), G[31]); put(rt, frame.at(0x1834u), G[17]); G[2] = sext(load8(G[5] + 1u), 8); G[3] = sext(load8(G[5]), 8); G[5] = sext(load8(G[5] + 2u), 8); G[7] = sext(load8(G[16] + 3u), 8); G[2] <<= 8; G[3] |= G[2]; G[5] <<= 16; G[3] |= G[5]; G[7] <<= 24; G[3] |= G[7]; G[2] = 0x0008113Bu; G[3] += G[2]; G[20] = G[3] < 1u ? 1u : 0u; G[18] = G[6]; if (G[20] != 0u) { G[2] = load8(G[16] + 4u) | (load8(G[16] + 5u) << 8) | (load8(G[16] + 6u) << 16) | (static_cast<std::uint32_t>(load8(G[16] + 7u)) << 24); G[18] = 0u - G[2]; } G[4] = G[18]; call_here(rt, ctx, 0x08B35DA0u); G[17] = G[2]; G[6] = G[16]; G[4] = stream; G[5] = G[2]; G[7] = 1u; if (G[20] != 0u) { call_here(rt, ctx, 0x08B26B74u); G[4] = stream; call_here(rt, ctx, 0x08B24DB4u); } else { G[5] = G[16]; G[6] = G[18]; G[4] = G[2]; call_here(rt, ctx, 0x08B79A88u); } G[4] = G[19]; G[5] = 0u; call_here(rt, ctx, 0x089E4C2Cu); G[16] = word(rt, G[19]); G[4] = 0x08CA6340u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[4] = G[16]; G[5] = G[17]; G[2] = word(rt, G[3] + 0x1Cu); G[6] = G[18]; G[7] = 1u; call_here(rt, ctx, G[2]); G[2] = G[19]; G[31] = word(rt, frame.at(0x1844u)); G[20] = word(rt, frame.at(0x1840u)); G[19] = word(rt, frame.at(0x183Cu)); G[18] = word(rt, frame.at(0x1838u)); G[17] = word(rt, frame.at(0x1834u)); G[16] = word(rt, frame.at(0x1830u)); } } }
void func_089F83A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x50u); put(rt, frame.at(0x38u), G[18]); G[18] = G[4]; put(rt, frame.at(0x30u), G[16]); G[16] = G[5]; put(rt, frame.at(0x40u), G[31]); put(rt, frame.at(0x3Cu), G[19]); put(rt, frame.at(0x34u), G[17]); auto object = [&](std::uint32_t handle) { G[4] = handle; call_here(rt, ctx, 0x089F7E5Cu); G[16] = word(rt, handle); if (G[16] == 0u) { G[4] = 0x08CA8554u; call_here(rt, ctx, 0x08A5BB7Cu); } G[4] = G[16]; }; if (G[6] == 0u) { G[19] = frame.at(4u); object(G[19]); G[5] = 0u; call_here(rt, ctx, 0x089F7D1Cu); G[17] = frame.at(0xCu); G[4] = G[17]; G[5] = G[2]; G[16] = frame.at(8u); call_here(rt, ctx, 0x089FA280u); G[4] = G[16]; G[5] = G[17]; call_here(rt, ctx, 0x08C0C384u); G[5] = word(rt, frame.at(8u)); if (G[18] != G[16]) { G[4] = G[18]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[16]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[17]; call_here(rt, ctx, 0x089F9B74u); G[4] = G[19]; call_here(rt, ctx, 0x08A5B9ECu); } else { G[2] = 1u; if (G[6] == G[2]) { G[17] = frame.at(0x1Cu); G[5] = G[7]; G[4] = G[17]; call_here(rt, ctx, 0x08C0C3C4u); G[5] = G[16]; object(frame.at(0u)); G[5] = G[17]; call_here(rt, ctx, 0x089F7BD4u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[17]; call_here(rt, ctx, 0x089F9B74u); } } G[31] = word(rt, frame.at(0x40u)); G[19] = word(rt, frame.at(0x3Cu)); G[18] = word(rt, frame.at(0x38u)); G[17] = word(rt, frame.at(0x34u)); G[16] = word(rt, frame.at(0x30u)); } } }
void func_089F84C4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x50u); put(rt, frame.at(0x38u), G[18]); G[18] = G[4]; put(rt, frame.at(0x30u), G[16]); G[16] = G[5]; put(rt, frame.at(0x40u), G[31]); put(rt, frame.at(0x3Cu), G[19]); put(rt, frame.at(0x34u), G[17]); auto object = [&](std::uint32_t handle) { G[4] = handle; call_here(rt, ctx, 0x089F7E5Cu); G[16] = word(rt, handle); if (G[16] == 0u) { G[4] = 0x08CA8554u; call_here(rt, ctx, 0x08A5BB7Cu); } G[4] = G[16]; }; if (G[6] == 0u) { G[19] = frame.at(4u); object(G[19]); G[5] = 0u; call_here(rt, ctx, 0x089F7D30u); G[17] = frame.at(0xCu); G[4] = G[17]; G[5] = G[2]; G[16] = frame.at(8u); call_here(rt, ctx, 0x089FA280u); G[4] = G[16]; G[5] = G[17]; call_here(rt, ctx, 0x08C0C384u); G[5] = word(rt, frame.at(8u)); if (G[18] != G[16]) { G[4] = G[18]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[16]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[17]; call_here(rt, ctx, 0x089F9B74u); G[4] = G[19]; call_here(rt, ctx, 0x08A5B9ECu); } else { G[2] = 1u; if (G[6] == G[2]) { G[17] = frame.at(0x1Cu); G[5] = G[7]; G[4] = G[17]; call_here(rt, ctx, 0x08C0C3C4u); G[5] = G[16]; object(frame.at(0u)); G[5] = G[17]; call_here(rt, ctx, 0x089F7C44u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[17]; call_here(rt, ctx, 0x089F9B74u); } } G[31] = word(rt, frame.at(0x40u)); G[19] = word(rt, frame.at(0x3Cu)); G[18] = word(rt, frame.at(0x38u)); G[17] = word(rt, frame.at(0x34u)); G[16] = word(rt, frame.at(0x30u)); } } }
// 0x08ACAEB0 (a0 = the object, a1 = a key, a2 = a list): a zero key or a key that 0x08ACA4BC refuses, a null list or a list without room
// (+4 not zero is needed) answers 0x80001000. Otherwise 0x08ACA674 looks the key up; a non-negative answer goes on through 0x08ACADA8,
// 0x08ACAE20 and, when the list's +4 word is not below the count found, 0x08ACA880. The local word is handed to 0x08C7A840 when not
// negative. A count above the list's +4 answers 0x80001003.
void func_08ACAEB0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 arg = ctx.gpr[5];
    const u32 list = ctx.gpr[6];
    GuestFrame frame(ctx, 0xB0u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x90u}, {17u, 0x94u}, {18u, 0x98u}, {19u, 0x9Cu}, {31u, 0xA0u}});
    const u32 local = frame.at(0u);
    const u32 slot = frame.at(8u);
    bool proceed = false;
    if (arg != 0u) {
        ctx.gpr[4] = arg;
        call_here(rt, ctx, 0x08ACA4BCu);
        proceed = ctx.gpr[2] != 0u && list != 0u && word(rt, list + 4u) != 0u;
    }
    if (!proceed) {
        ctx.gpr[2] = 0x80001000u;
        return;
    }
    ctx.gpr[4] = self;
    ctx.gpr[5] = arg;
    ctx.gpr[6] = slot;
    ctx.gpr[7] = 0x81u;
    call_here(rt, ctx, 0x08ACA674u);
    u32 answer = ctx.gpr[2];
    if (static_cast<s32>(answer) >= 0) {
        ctx.gpr[4] = self;
        ctx.gpr[5] = slot;
        ctx.gpr[6] = local;
        call_here(rt, ctx, 0x08ACADA8u);
        answer = ctx.gpr[2];
        if (static_cast<s32>(answer) >= 0) {
            ctx.gpr[4] = self;
            ctx.gpr[5] = word(rt, local);
            ctx.gpr[6] = local + 4u;
            put(rt, local + 4u, 0u);
            call_here(rt, ctx, 0x08ACAE20u);
            answer = ctx.gpr[2];
            if (static_cast<s32>(answer) >= 0) {
                const u32 found = word(rt, local + 4u);
                if (word(rt, list + 4u) < found) {
                    answer = 0x80001003u;
                } else {
                    ctx.gpr[4] = self;
                    ctx.gpr[5] = word(rt, local);
                    ctx.gpr[6] = word(rt, list);
                    ctx.gpr[7] = found;
                    ctx.gpr[8] = list + 8u;
                    call_here(rt, ctx, 0x08ACA880u);
                    answer = ctx.gpr[2];
                }
            }
        }
        const u32 first = word(rt, local);
        if (static_cast<s32>(first) >= 0) {
            ctx.gpr[4] = first;
            call_here(rt, ctx, 0x08C7A840u);
        }
        ctx.gpr[2] = answer;
    }
}
void func_08ACF010(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x10u); auto &F = ctx.fpr; auto madd = [&](std::uint32_t x, std::uint32_t y) { std::uint64_t acc = (static_cast<std::uint64_t>(ctx.hi) << 32) | ctx.lo; acc += static_cast<std::uint64_t>(static_cast<std::int64_t>(static_cast<std::int32_t>(x)) * static_cast<std::int32_t>(y)); ctx.lo = static_cast<std::uint32_t>(acc); ctx.hi = static_cast<std::uint32_t>(acc >> 32); }; G[6] = 0x08D00440u; put(rt, frame.at(8u), G[31]); G[3] = 1u; put(rt, frame.at(4u), G[17]); G[17] = G[4]; put(rt, frame.at(0u), G[16]); G[16] = G[17] + 0xFCu; G[7] = word(rt, G[6] + 0xCu); G[5] = word(rt, G[6] + 8u); G[3] -= G[7]; G[2] = (G[3] << 2) + G[6]; G[4] = word(rt, G[2]); put(rt, G[6] + 0xCu, G[3]); call_here(rt, ctx, 0x08B5908Cu); call_here(rt, ctx, 0x08B58F84u); G[3] = load8(G[16] + 0x426u); G[4] = word(rt, G[17] + 0xF8u); G[2] = 0xD4u; ctx.lo = G[16]; madd(G[4], G[2]); if (G[3] != 0u) { G[3] = ctx.lo; G[4] = G[3] + 0x1A8u; } else G[4] = ctx.lo; call_here(rt, ctx, 0x08AFA9F8u); G[4] = G[16] + 0x350u; call_here(rt, ctx, 0x08AFAA10u); call_here(rt, ctx, 0x08AFAA04u); G[3] = word(rt, G[2]); G[4] = G[2]; G[2] = word(rt, G[3] + 0x18u); call_here(rt, ctx, G[2]); G[3] = word(rt, G[17] + 0x18u); G[3] = static_cast<std::int32_t>(G[3]) < 2 ? 1u : 0u; G[2] = 0u; if (G[3] != 0u) { F[1] = float_at(rt, G[17] + 0xF0u); G[1] = 0x358637BDu; F[0] = std::bit_cast<float>(G[1]); F[2] = static_cast<float>(static_cast<std::int32_t>(bits_of(F[1]))); G[1] = 0x3C8CA11Cu; F[1] = std::bit_cast<float>(G[1]); F[2] = psp_mul(F[2], F[0]); if (!(F[1] <= F[2])) G[2] = word(rt, G[17] + 0xF8u); } G[2] <<= 6; G[4] = G[2] + 0x08CDFA88u; call_here(rt, ctx, 0x08B571F4u); G[31] = word(rt, frame.at(8u)); G[17] = word(rt, frame.at(4u)); G[16] = word(rt, frame.at(0u)); G[4] = 0x6Du; } jump(ctx, 0x08B58874u); } }
void func_08ADA528(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x1Cu), G[31]); put(rt, frame.at(0x14u), G[21]); put(rt, frame.at(0x10u), G[20]); put(rt, frame.at(0xCu), G[19]); put(rt, frame.at(8u), G[18]); put(rt, frame.at(4u), G[17]); put(rt, frame.at(0u), G[16]); put(rt, frame.at(0x18u), G[22]); G[22] = 0x08C90000u; for (;;) { G[5] = 0x08C90C44u; call_here(rt, ctx, 0x08AD9E74u); G[16] = G[2]; if (G[2] == 0u) break; G[18] = 0u; call_here(rt, ctx, 0x08AEB808u); G[2] = load16(G[16] + 0x10u); G[5] = 0x08D40000u; G[2] -= 1u; G[3] = sext(G[2], 16); G[20] = 0u; G[19] = 0u; G[17] = 0xFFFFFFFFu; store16(G[16] + 0x10u, G[2]); G[21] = 0u; if (static_cast<std::int32_t>(G[3]) <= 0) { G[4] = word(rt, G[16]); put(rt, G[16] + 0xCu, 0u); G[6] = 0x08D40610u; G[18] = word(rt, G[16] + 0x18u); G[20] = word(rt, G[16] + 0x44u); G[19] = word(rt, G[16] + 0x1Cu); G[17] = sext(load16(G[16] + 0x12u), 16); G[21] = word(rt, G[16] + 0x24u); if (G[4] != G[16]) { G[2] = word(rt, G[16] + 4u); put(rt, G[4] + 4u, G[2]); G[3] = word(rt, G[16] + 4u); put(rt, G[16] + 4u, G[16]); put(rt, G[3], G[4]); put(rt, G[16], G[16]); } G[3] = word(rt, 0x08D40610u); put(rt, G[16] + 4u, G[6]); put(rt, G[3] + 4u, G[16]); G[2] = word(rt, G[16] + 4u); put(rt, G[16], G[3]); put(rt, G[2], G[16]); } call_here(rt, ctx, 0x08AEB82Cu); G[4] = G[18]; if (G[18] != 0u) { G[19] = 0u; call_here(rt, ctx, 0x08AD85C8u); } G[4] = G[19]; G[5] = G[21]; if (G[20] != 0u) call_here(rt, ctx, G[20]); G[4] = G[17]; if (static_cast<std::int32_t>(G[17]) < 0) break; } G[31] = word(rt, frame.at(0x1Cu)); G[22] = word(rt, frame.at(0x18u)); G[21] = word(rt, frame.at(0x14u)); G[20] = word(rt, frame.at(0x10u)); G[19] = word(rt, frame.at(0xCu)); G[18] = word(rt, frame.at(8u)); G[17] = word(rt, frame.at(4u)); G[16] = word(rt, frame.at(0u)); } } }
void func_08AF5A4C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0xB0u); put(rt, frame.at(0xA0u), G[30]); G[2] = G[5] << 7; G[30] = frame.at(0x40u); put(rt, frame.at(0x9Cu), G[23]); G[23] = G[4]; put(rt, frame.at(0x94u), G[21]); put(rt, frame.at(0x90u), G[20]); G[20] = G[8]; put(rt, frame.at(0x8Cu), G[19]); G[19] = G[7]; put(rt, frame.at(0x88u), G[18]); put(rt, frame.at(0x84u), G[17]); G[17] = G[5]; put(rt, frame.at(0x80u), G[16]); G[16] = G[6]; put(rt, frame.at(0xA4u), G[31]); put(rt, frame.at(0x98u), G[22]); G[3] = word(rt, G[4] + 0x9Cu); G[4] = G[30]; G[18] = G[3] + G[2]; G[22] = sext(load16(G[18] + 8u), 16); G[3] = G[5] << 3; G[2] = G[5] << 5; G[2] -= G[3]; G[5] = G[6]; G[21] = G[2] + G[8]; auto child = [&](std::uint32_t index, std::uint32_t matrix) { call_here(rt, ctx, 0x08B4E734u); G[4] = G[23]; G[5] = index; G[6] = matrix; G[7] = G[19]; G[8] = G[20]; call_here(rt, ctx, 0x08AF5A4Cu); }; if (static_cast<std::int32_t>(G[22]) >= 0) child(G[22], G[30]); G[8] = load8(G[18] + 0xCu); G[5] = G[21]; G[7] = G[21] + 0xCu; G[4] = G[16]; G[6] = G[18] + 0x40u; call_here(rt, ctx, 0x08AF5830u); G[4] = (G[17] << 6) + G[19]; G[5] = G[16]; G[6] = 0x40u; call_here(rt, ctx, 0x08B79BACu); G[17] = sext(load16(G[18] + 6u), 16); G[5] = G[16]; G[4] = frame.at(0u); if (static_cast<std::int32_t>(G[17]) >= 0) child(G[17], frame.at(0u)); G[31] = word(rt, frame.at(0xA4u)); G[30] = word(rt, frame.at(0xA0u)); G[23] = word(rt, frame.at(0x9Cu)); G[22] = word(rt, frame.at(0x98u)); G[21] = word(rt, frame.at(0x94u)); G[20] = word(rt, frame.at(0x90u)); G[19] = word(rt, frame.at(0x8Cu)); G[18] = word(rt, frame.at(0x88u)); G[17] = word(rt, frame.at(0x84u)); G[16] = word(rt, frame.at(0x80u)); } } }
// 0x08B27488 (a0 = the object, with a 16-bit count at +0x3E): while the count is not zero it is reduced by a step, each step calling
// 0x08B27474 / 0x08B27444 with the object: a count of 1 or 2 runs the two [+0x3C] calls (2 means 2 more pairs), the 3..10 steps run
// the pair with 0x11 and 0x08B27474(count - 3), and larger ones the pair with 0x12 and 0x08B27474 with 0x7F or count - 11. The count is zeroed at the end.
void func_08B27488(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x10u), G[20]); G[20] = 2u; put(rt, frame.at(0xCu), G[19]); G[19] = 1u; put(rt, frame.at(4u), G[17]); G[17] = G[4]; put(rt, frame.at(0x14u), G[31]); put(rt, frame.at(8u), G[18]); put(rt, frame.at(0u), G[16]); G[5] = load16(G[4] + 0x3Eu); auto emit = [&](std::uint32_t target, std::uint32_t value) { G[4] = G[17]; G[5] = value; call_here(rt, ctx, target); }; unsigned tail = 0; for (;;) { G[16] = G[5] & 0xFFFFu; G[2] = G[16] < 0xBu ? 1u : 0u; if (G[16] == G[19]) { tail = 1; break; } G[5] = 0x11u; G[4] = G[17]; G[18] = G[16] & 0xFFFFu; if (G[16] == 0u) break; if (G[16] == G[20]) { G[5] = load16(G[17] + 0x3Cu); tail = 2; break; } if (G[2] != 0u) { emit(0x08B27474u, 0x11u); emit(0x08B27444u, 0x11u); emit(0x08B27474u, G[16] - 3u); } else { emit(0x08B27474u, 0x12u); emit(0x08B27444u, 0x12u); G[2] = G[16] < 0x8Bu ? 1u : 0u; G[18] = 0x8Au; G[4] = G[17]; G[5] = 0x7Fu; if (G[2] != 0u) { G[18] = G[16] & 0xFFFFu; G[5] = G[16] - 0xBu; } call_here(rt, ctx, 0x08B27474u); } G[5] = load16(G[17] + 0x3Eu); G[2] = G[5] - G[18]; G[5] = G[2]; store16(G[17] + 0x3Eu, G[2]); } if (tail == 2) { G[4] = G[17]; call_here(rt, ctx, 0x08B27474u); emit(0x08B27444u, load16(G[17] + 0x3Cu)); } if (tail != 0) { emit(0x08B27474u, load16(G[17] + 0x3Cu)); emit(0x08B27444u, load16(G[17] + 0x3Cu)); } store16(G[17] + 0x3Eu, 0u); G[31] = word(rt, frame.at(0x14u)); G[20] = word(rt, frame.at(0x10u)); G[19] = word(rt, frame.at(0xCu)); G[18] = word(rt, frame.at(8u)); G[17] = word(rt, frame.at(4u)); G[16] = word(rt, frame.at(0u)); } } }
// 0x08B2FAD0 (a0 = the object, a1 = a table of records, a2 = a flag): nothing happens when the flag is below 4. Otherwise a table of
// 1..16 records (count at +0 of a1, 16-byte entries from +4) is copied to the object's block at +0x928 (stride 0x98) through 0x08B344E0 and
// 0x08B36018, and a record that matches the words at +0xA0 / +0xA4 sets +0x12A8. Then 0x08B3457C runs; when the value at +0x12A8 was -1
// before and is not negative now, the answer tail-calls 0x08B2F690(object). Out-of-range counts answer 0.
void func_08B2FAD0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    bool tail = false;
    {
        const u32 self = ctx.gpr[4];
        const u32 table = ctx.gpr[5];
        const bool below_four = static_cast<s32>(ctx.gpr[6]) < 4;
        GuestFrame frame(ctx, 0x20u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {20u, 0x10u}, {31u, 0x14u}});
        if (!below_four) {
            const u32 count = word(rt, table);
            ctx.gpr[2] = (count - 1u) < 0x10u ? 1u : 0u;
            if (ctx.gpr[2] != 0u) {
                const u32 block = self + 0x8FCu;
                const u32 sentinel = word(rt, self + 0x12A8u);
                ctx.gpr[4] = block;
                call_here(rt, ctx, 0x08B344E0u);
                ctx.gpr[4] = self + 0x928u;
                ctx.gpr[5] = 0u;
                ctx.gpr[6] = 0x980u;
                call_here(rt, ctx, 0x08B36018u);
                u32 record = table + 4u;
                u32 dst = self;
                for (u32 i = 0u; i < count; ++i) {
                    const u32 w0 = word(rt, record);
                    const u32 w1 = word(rt, record + 4u);
                    const u32 w2 = word(rt, record + 8u);
                    put(rt, dst + 0x928u, w0);
                    put(rt, dst + 0x92Cu, w1);
                    put(rt, dst + 0x930u, w2);
                    if (w0 == word(rt, self + 0xA0u) && w1 == word(rt, self + 0xA4u)) {
                        put(rt, self + 0x12A8u, word(rt, record + 8u));
                    }
                    dst += 0x98u;
                    record += 0x10u;
                }
                ctx.gpr[4] = block;
                ctx.gpr[5] = record;
                call_here(rt, ctx, 0x08B3457Cu);
                if (sentinel == 0xFFFFFFFFu) {
                    ctx.gpr[2] = word(rt, self + 0x12A8u);
                    if (static_cast<s32>(ctx.gpr[2]) >= 0) {
                        ctx.gpr[4] = self;
                        tail = true;
                    }
                }
            }
        }
    }
    if (tail) jump(ctx, 0x08B2F690u);
}
void func_08B33F44(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0u), G[16]); G[5] = 1u; G[16] = G[6]; G[6] = 0u; put(rt, frame.at(0x1Cu), G[23]); G[23] = 0u; put(rt, frame.at(0x18u), G[22]); G[22] = G[10]; put(rt, frame.at(0x14u), G[21]); G[21] = G[9]; put(rt, frame.at(0x10u), G[20]); G[20] = G[8]; put(rt, frame.at(0xCu), G[19]); put(rt, frame.at(8u), G[18]); put(rt, frame.at(4u), G[17]); put(rt, frame.at(0x20u), G[31]); G[17] = G[7]; call_here(rt, ctx, 0x08B33C0Cu); G[19] = G[2]; G[18] = G[2]; if (static_cast<std::int32_t>(G[2]) >= 0) { G[2] = G[16] | G[17]; G[5] = G[20]; bool read = G[2] == 0u; if (!read) { G[4] = G[19]; G[6] = G[16]; G[7] = G[17]; G[8] = 0u; call_here(rt, ctx, 0x08B33B30u); G[4] = G[19]; if (static_cast<std::int32_t>(G[3]) < 0) { G[18] = G[2]; call_here(rt, ctx, 0x08B33A24u); } else { bool same = false; if (G[2] == G[16]) { G[5] = G[20]; same = G[3] == G[17]; } if (same) read = true; else { G[4] = G[19]; call_here(rt, ctx, 0x08B33A24u); G[3] = 0x80020000u; G[18] = 0x80020324u; G[23] = 0u; } } } if (read) { G[6] = G[21]; G[4] = G[19]; call_here(rt, ctx, 0x08B33D3Cu); G[18] = G[2]; G[23] = 0u; if (static_cast<std::int32_t>(G[2]) >= 0) { G[23] = G[2]; G[18] = 0u; } G[4] = G[19]; call_here(rt, ctx, 0x08B33A24u); if (G[18] == 0u) G[18] = G[2]; } } if (G[22] != 0u) put(rt, G[22], G[18]); G[2] = G[23]; G[31] = word(rt, frame.at(0x20u)); G[23] = word(rt, frame.at(0x1Cu)); G[22] = word(rt, frame.at(0x18u)); G[21] = word(rt, frame.at(0x14u)); G[20] = word(rt, frame.at(0x10u)); G[19] = word(rt, frame.at(0xCu)); G[18] = word(rt, frame.at(8u)); G[17] = word(rt, frame.at(4u)); G[16] = word(rt, frame.at(0u)); } } }

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_258
} // namespace gt::game

#define HOT258(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_258::name, gt::ReturnKind::kind)
HOT258(0x088BCB80u, func_088BCB80, Float);
HOT258(0x088CAB30u, func_088CAB30, Word);
HOT258(0x089030ECu, func_089030EC, Word);
HOT258(0x08926D84u, func_08926D84, Float);
HOT258(0x089277E8u, func_089277E8, Word);
HOT258(0x089591A0u, func_089591A0, Word);
// HOT258(0x0897B6E4u, func_0897B6E4, Word);  // no comparable synthetic case yet
HOT258(0x08997C1Cu, func_08997C1C, Word);
HOT258(0x089A1F58u, func_089A1F58, Word);
// HOT258(0x089A5AB0u, func_089A5AB0, Word);  // no comparable synthetic case yet
HOT258(0x089C4DE0u, func_089C4DE0, Word);
HOT258(0x089F83A8u, func_089F83A8, Word);
HOT258(0x089F84C4u, func_089F84C4, Word);
HOT258(0x08ACAEB0u, func_08ACAEB0, Word);
HOT258(0x08ACF010u, func_08ACF010, Word);
HOT258(0x08ADA528u, func_08ADA528, Word);
// HOT258(0x08AF5A4Cu, func_08AF5A4C, Word);  // no comparable synthetic case yet
HOT258(0x08B27488u, func_08B27488, Word);
HOT258(0x08B2FAD0u, func_08B2FAD0, Word);
HOT258(0x08B33F44u, func_08B33F44, Word);
