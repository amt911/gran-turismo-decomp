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
void func_089030EC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x50u);
    SavedRegisters saved(rt, ctx, frame, {{20u, 0x40u}, {18u, 0x38u}, {16u, 0x30u}, {31u, 0x44u}, {19u, 0x3Cu}, {17u, 0x34u}});
    const u32 object = ctx.gpr[4];
    const u32 point = ctx.gpr[5];
    const u32 point_a = ctx.gpr[6];
    const u32 point_b = ctx.gpr[7];
    const u32 local = frame.at(0u);
    const u32 scratch = frame.at(0x18u);
    const u32 count_slot = frame.at(0xCu);
    ctx.gpr[16] = object;
    ctx.gpr[18] = point;
    ctx.gpr[20] = scratch;
    ctx.gpr[5] = point_a;
    bool search = false;
    if (word(rt, object + 0x8Cu) != 0u) {
        ctx.gpr[17] = object + 0x20u;
        ctx.gpr[19] = count_slot;
        ctx.gpr[7] = point_a;
        ctx.gpr[8] = point_b;
        search = word(rt, object + 0x90u) != 0u;
    }
    if (search) {
        ctx.gpr[4] = object + 0x20u;
        ctx.gpr[5] = local;
        ctx.gpr[6] = count_slot;
        call_here(rt, ctx, 0x088FB8F8u);
        ctx.gpr[4] = object;
        ctx.gpr[5] = point;
        ctx.gpr[6] = object + 0x20u;
        ctx.gpr[7] = local;
        ctx.gpr[8] = count_slot;
        ctx.gpr[9] = 0u;
        ctx.gpr[11] = 0u;
        if (ctx.gpr[2] != 0u) {
            ctx.gpr[10] = word(rt, object + 0x94u) - 1u;
            call_here(rt, ctx, 0x08901DB8u);
        }
    } else {
        const float dx = float_at(rt, point_b) - float_at(rt, point_a);
        const float dy = float_at(rt, point_b + 4u) - float_at(rt, point_a + 4u);
        const float dz = float_at(rt, point_b + 8u) - float_at(rt, point_a + 8u);
        put_float(rt, local, dx);
        put_float(rt, local + 4u, dy);
        put_float(rt, local + 8u, dz);
        ctx.gpr[4] = scratch;
        ctx.gpr[5] = point_a;
        ctx.gpr[6] = 12u;
        call_here(rt, ctx, 0x08B79BACu);
        ctx.gpr[4] = frame.at(0x24u);
        ctx.gpr[5] = local;
        ctx.gpr[6] = 12u;
        call_here(rt, ctx, 0x08B79BACu);
        ctx.gpr[4] = point;
        ctx.gpr[5] = object;
        ctx.gpr[6] = scratch;
        call_here(rt, ctx, 0x08908A14u);
    }
}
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
                        // 0x0892787C..0x08927888: the next constant is loaded in the branch's delay slot
                        if (candidate == 4u) ctx.gpr[2] = 0xCu;
                        else if (candidate == 0xCu) ctx.gpr[2] = 0xAu;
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
// 0x089C4DE0 (a0 = the holder, a1 = a four-byte block, a2 = a value): the block's bytes, signed and joined, plus 0x8113B make a key.
// When the key is zero the value becomes minus the word at block + 4. The value goes to 0x08B35DA0 and its answer to the
// stream at sp: a zero key runs 0x08B26B74 and 0x08B24DB4 on it, otherwise 0x08B79A88 gets the answer, the block and the value.
// Then 0x089E4C2C runs on the holder, and the object it points to has its vtable's +0x1C method called. The answer is the holder.
void func_089C4DE0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x1850u);
    SavedRegisters saved(rt, ctx, frame,
                         {{20u, 0x1840u}, {19u, 0x183Cu}, {18u, 0x1838u}, {16u, 0x1830u}, {31u, 0x1844u}, {17u, 0x1834u}});
    const u32 holder = ctx.gpr[4];
    const u32 block = ctx.gpr[5];
    const u32 value = ctx.gpr[6];
    const u32 stream = frame.at(0u);
    ctx.gpr[16] = block;
    ctx.gpr[19] = holder;
    const u32 key = (sext(load8(block), 8) | (sext(load8(block + 1u), 8) << 8) | (sext(load8(block + 2u), 8) << 16) |
                     (sext(load8(block + 3u), 8) << 24)) + 0x0008113Bu;
    const bool zero_key = key == 0u;
    u32 offset = value;
    if (zero_key) offset = 0u - word(rt, block + 4u);
    ctx.gpr[20] = zero_key ? 1u : 0u;
    ctx.gpr[18] = offset;
    ctx.gpr[4] = offset;
    call_here(rt, ctx, 0x08B35DA0u);
    const u32 result = ctx.gpr[2];
    ctx.gpr[17] = result;
    ctx.gpr[6] = block;
    ctx.gpr[4] = stream;
    ctx.gpr[5] = result;
    ctx.gpr[7] = 1u;
    if (zero_key) {
        call_here(rt, ctx, 0x08B26B74u);
        ctx.gpr[4] = stream;
        call_here(rt, ctx, 0x08B24DB4u);
    } else {
        ctx.gpr[4] = result;
        ctx.gpr[5] = block;
        ctx.gpr[6] = offset;
        call_here(rt, ctx, 0x08B79A88u);
    }
    ctx.gpr[4] = holder;
    ctx.gpr[5] = 0u;
    call_here(rt, ctx, 0x089E4C2Cu);
    const u32 object = word(rt, holder);
    ctx.gpr[16] = object;
    ctx.gpr[4] = 0x08CA6340u;
    if (object == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
    const u32 vtable = word(rt, object);
    ctx.gpr[3] = vtable;
    ctx.gpr[4] = object;
    ctx.gpr[5] = result;
    ctx.gpr[6] = offset;
    ctx.gpr[7] = 1u;
    call_here(rt, ctx, word(rt, vtable + 0x1Cu));
    ctx.gpr[2] = holder;
}
// 0x089F83A8 (a0 = the list, a1 = the object, a2 = the mode, a3 = a point): mode 0 resolves a handle through 0x089F7E5C (a null object
// is replaced by 0x08CA8554 through 0x08A5BB7C), asks 0x089F7D1C for the object, places it with 0x089FA280 and 0x08C0C384, then
// unlinks it with 0x08A5BAD8 (when the list is not the placed slot), 0x08A5B9EC and 0x089F9B74. Mode 1 places the point with
// 0x08C0C3C4, resolves the object, and runs 0x089F7BD4 and 0x08A5B9EC and 0x089F9B74. Other modes do nothing. The answer is the
// last callee's, or 1 for the modes that do nothing.
void func_089F83A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x50u);
    SavedRegisters saved(rt, ctx, frame, {{18u, 0x38u}, {16u, 0x30u}, {31u, 0x40u}, {19u, 0x3Cu}, {17u, 0x34u}});
    const u32 list = ctx.gpr[4];
    const u32 mode = ctx.gpr[6];
    ctx.gpr[18] = list;
    ctx.gpr[16] = ctx.gpr[5];
    auto resolve = [&](u32 handle) {
        ctx.gpr[4] = handle;
        call_here(rt, ctx, 0x089F7E5Cu);
        ctx.gpr[16] = word(rt, handle);
        if (ctx.gpr[16] == 0u) {
            ctx.gpr[4] = 0x08CA8554u;
            call_here(rt, ctx, 0x08A5BB7Cu);
        }
        ctx.gpr[4] = ctx.gpr[16];
    };
    if (mode == 0u) {
        ctx.gpr[19] = frame.at(4u);
        resolve(ctx.gpr[19]);
        ctx.gpr[5] = 0u;
        call_here(rt, ctx, 0x089F7D1Cu);
        ctx.gpr[17] = frame.at(0xCu);
        ctx.gpr[4] = ctx.gpr[17];
        ctx.gpr[5] = ctx.gpr[2];
        ctx.gpr[16] = frame.at(8u);
        call_here(rt, ctx, 0x089FA280u);
        ctx.gpr[4] = ctx.gpr[16];
        ctx.gpr[5] = ctx.gpr[17];
        call_here(rt, ctx, 0x08C0C384u);
        ctx.gpr[5] = word(rt, frame.at(8u));
        if (list != ctx.gpr[16]) {
            ctx.gpr[4] = list;
            call_here(rt, ctx, 0x08A5BAD8u);
        }
        ctx.gpr[4] = ctx.gpr[16];
        call_here(rt, ctx, 0x08A5B9ECu);
        ctx.gpr[4] = ctx.gpr[17];
        call_here(rt, ctx, 0x089F9B74u);
        ctx.gpr[4] = ctx.gpr[19];
        call_here(rt, ctx, 0x08A5B9ECu);
    } else {
        ctx.gpr[2] = 1u;
        if (mode == ctx.gpr[2]) {
            ctx.gpr[17] = frame.at(0x1Cu);
            ctx.gpr[5] = ctx.gpr[7];
            ctx.gpr[4] = ctx.gpr[17];
            call_here(rt, ctx, 0x08C0C3C4u);
            ctx.gpr[5] = ctx.gpr[16];
            resolve(frame.at(0u));
            ctx.gpr[5] = ctx.gpr[17];
            call_here(rt, ctx, 0x089F7BD4u);
            ctx.gpr[4] = frame.at(0u);
            call_here(rt, ctx, 0x08A5B9ECu);
            ctx.gpr[4] = ctx.gpr[17];
            call_here(rt, ctx, 0x089F9B74u);
        }
    }
}
// 0x089F84C4 (a0 = the list, a1 = the object, a2 = the mode, a3 = a point): the same as 0x089F83A8, with 0x089F7D30 for mode 0 and 0x089F7C44 for mode 1.
void func_089F84C4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x50u);
    SavedRegisters saved(rt, ctx, frame, {{18u, 0x38u}, {16u, 0x30u}, {31u, 0x40u}, {19u, 0x3Cu}, {17u, 0x34u}});
    const u32 list = ctx.gpr[4];
    const u32 mode = ctx.gpr[6];
    ctx.gpr[18] = list;
    ctx.gpr[16] = ctx.gpr[5];
    auto resolve = [&](u32 handle) {
        ctx.gpr[4] = handle;
        call_here(rt, ctx, 0x089F7E5Cu);
        ctx.gpr[16] = word(rt, handle);
        if (ctx.gpr[16] == 0u) {
            ctx.gpr[4] = 0x08CA8554u;
            call_here(rt, ctx, 0x08A5BB7Cu);
        }
        ctx.gpr[4] = ctx.gpr[16];
    };
    if (mode == 0u) {
        ctx.gpr[19] = frame.at(4u);
        resolve(ctx.gpr[19]);
        ctx.gpr[5] = 0u;
        call_here(rt, ctx, 0x089F7D30u);
        ctx.gpr[17] = frame.at(0xCu);
        ctx.gpr[4] = ctx.gpr[17];
        ctx.gpr[5] = ctx.gpr[2];
        ctx.gpr[16] = frame.at(8u);
        call_here(rt, ctx, 0x089FA280u);
        ctx.gpr[4] = ctx.gpr[16];
        ctx.gpr[5] = ctx.gpr[17];
        call_here(rt, ctx, 0x08C0C384u);
        ctx.gpr[5] = word(rt, frame.at(8u));
        if (list != ctx.gpr[16]) {
            ctx.gpr[4] = list;
            call_here(rt, ctx, 0x08A5BAD8u);
        }
        ctx.gpr[4] = ctx.gpr[16];
        call_here(rt, ctx, 0x08A5B9ECu);
        ctx.gpr[4] = ctx.gpr[17];
        call_here(rt, ctx, 0x089F9B74u);
        ctx.gpr[4] = ctx.gpr[19];
        call_here(rt, ctx, 0x08A5B9ECu);
    } else {
        ctx.gpr[2] = 1u;
        if (mode == ctx.gpr[2]) {
            ctx.gpr[17] = frame.at(0x1Cu);
            ctx.gpr[5] = ctx.gpr[7];
            ctx.gpr[4] = ctx.gpr[17];
            call_here(rt, ctx, 0x08C0C3C4u);
            ctx.gpr[5] = ctx.gpr[16];
            resolve(frame.at(0u));
            ctx.gpr[5] = ctx.gpr[17];
            call_here(rt, ctx, 0x089F7C44u);
            ctx.gpr[4] = frame.at(0u);
            call_here(rt, ctx, 0x08A5B9ECu);
            ctx.gpr[4] = ctx.gpr[17];
            call_here(rt, ctx, 0x089F9B74u);
        }
    }
}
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
// 0x08ACF010 (a0 = the object): steps the index at +0xC of the table at 0x08D00440 (down by one from 1, stored back) and calls 0x08B5908C
// on the entry it picks, then 0x08B58F84. The object's byte at +0x426 chooses the base of 0x08AFA9F8's argument: the word at +0xF8 times 0xD4,
// added to the word at +0xFC (+0x1A8 when the byte is set). Then 0x08AFAA10 and 0x08AFAA04 run on +0x44C, and the object of the answer's
// vtable +0x18 method is called. When the word at +0x18 is below 2, the answer is the word at +0xF8 unless the float at +0xF0 converted
// to float times 0x358637BD is at least 0x3C8CA11C. The object's index goes to 0x08B571F4 at 0x08CDFA88 + 64 * that word; the result
// tail-calls 0x08B58874 with a0 = 0x6D.
void func_08ACF010(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x10u); auto &F = ctx.fpr; auto madd = [&](std::uint32_t x, std::uint32_t y) { std::uint64_t acc = (static_cast<std::uint64_t>(ctx.hi) << 32) | ctx.lo; acc += static_cast<std::uint64_t>(static_cast<std::int64_t>(static_cast<std::int32_t>(x)) * static_cast<std::int32_t>(y)); ctx.lo = static_cast<std::uint32_t>(acc); ctx.hi = static_cast<std::uint32_t>(acc >> 32); }; G[6] = 0x08D00440u; put(rt, frame.at(8u), G[31]); G[3] = 1u; put(rt, frame.at(4u), G[17]); G[17] = G[4]; put(rt, frame.at(0u), G[16]); G[16] = G[17] + 0xFCu; G[7] = word(rt, G[6] + 0xCu); G[5] = word(rt, G[6] + 8u); G[3] -= G[7]; G[2] = (G[3] << 2) + G[6]; G[4] = word(rt, G[2]); put(rt, G[6] + 0xCu, G[3]); call_here(rt, ctx, 0x08B5908Cu); call_here(rt, ctx, 0x08B58F84u); G[3] = load8(G[16] + 0x426u); G[4] = word(rt, G[17] + 0xF8u); G[2] = 0xD4u; ctx.lo = G[16]; madd(G[4], G[2]); if (G[3] != 0u) { G[3] = ctx.lo; G[4] = G[3] + 0x1A8u; } else G[4] = ctx.lo; call_here(rt, ctx, 0x08AFA9F8u); G[4] = G[16] + 0x350u; call_here(rt, ctx, 0x08AFAA10u); call_here(rt, ctx, 0x08AFAA04u); G[3] = word(rt, G[2]); G[4] = G[2]; G[2] = word(rt, G[3] + 0x18u); call_here(rt, ctx, G[2]); G[3] = word(rt, G[17] + 0x18u); G[3] = static_cast<std::int32_t>(G[3]) < 2 ? 1u : 0u; G[2] = 0u; if (G[3] != 0u) { F[1] = float_at(rt, G[17] + 0xF0u); G[1] = 0x358637BDu; F[0] = std::bit_cast<float>(G[1]); F[2] = static_cast<float>(static_cast<std::int32_t>(bits_of(F[1]))); G[1] = 0x3C8CA11Cu; F[1] = std::bit_cast<float>(G[1]); F[2] = psp_mul(F[2], F[0]); if (!(F[1] <= F[2])) G[2] = word(rt, G[17] + 0xF8u); } G[2] <<= 6; G[4] = G[2] + 0x08CDFA88u; call_here(rt, ctx, 0x08B571F4u); G[31] = word(rt, frame.at(8u)); G[17] = word(rt, frame.at(4u)); G[16] = word(rt, frame.at(0u)); G[4] = 0x6Du; } jump(ctx, 0x08B58874u); } }
// 0x08ADA528: takes nodes one by one from 0x08AD9E74 (with 0x08C90C44) until there are none. Each pass counts the node's 16-bit count
// at +0x10 down by one; a count that is not positive moves the node to the front of the list at 0x08D40610 (head 0x08D40000 + 0x4110)
// after reading its fields +0x18, +0x44, +0x1C, +0x12 and +0x24. Then 0x08AEB82C runs; a node with a non-zero +0x18 runs 0x08AD85C8,
// and the callback at +0x44 (when set) runs with the node's +0x1C and +0x24. The loop goes on while the signed +0x12 is not negative.
// The answer is 0 when the search finds no node, else the last callee's.
void func_08ADA528(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame,
                         {{31u, 0x1Cu}, {21u, 0x14u}, {20u, 0x10u}, {19u, 0xCu}, {18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}, {22u, 0x18u}});
    ctx.gpr[22] = 0x08C90000u;
    for (;;) {
        ctx.gpr[5] = 0x08C90C44u;
        call_here(rt, ctx, 0x08AD9E74u);
        const u32 node = ctx.gpr[2];
        ctx.gpr[16] = node;
        if (node == 0u) break;
        ctx.gpr[18] = 0u;
        call_here(rt, ctx, 0x08AEB808u);
        const u32 remaining = load16(node + 0x10u) - 1u;
        store16(node + 0x10u, remaining);
        ctx.gpr[3] = sext(remaining, 16);
        ctx.gpr[20] = 0u;
        ctx.gpr[19] = 0u;
        ctx.gpr[17] = 0xFFFFFFFFu;
        ctx.gpr[21] = 0u;
        ctx.gpr[5] = 0x08D40000u;
        if (static_cast<s32>(ctx.gpr[3]) <= 0) {
            const u32 head = word(rt, node);
            ctx.gpr[4] = head;
            put(rt, node + 0xCu, 0u);
            ctx.gpr[6] = 0x08D40610u;
            ctx.gpr[18] = word(rt, node + 0x18u);
            ctx.gpr[20] = word(rt, node + 0x44u);
            ctx.gpr[19] = word(rt, node + 0x1Cu);
            ctx.gpr[17] = sext(load16(node + 0x12u), 16);
            ctx.gpr[21] = word(rt, node + 0x24u);
            if (head != node) {
                put(rt, head + 4u, word(rt, node + 4u));
                const u32 before = word(rt, node + 4u);
                put(rt, node + 4u, node);
                put(rt, before, head);
                put(rt, node, node);
            }
            const u32 list = word(rt, 0x08D40610u);
            put(rt, node + 4u, ctx.gpr[6]);
            put(rt, list + 4u, node);
            const u32 link = word(rt, node + 4u);
            put(rt, node, list);
            put(rt, link, node);
        }
        call_here(rt, ctx, 0x08AEB82Cu);
        ctx.gpr[4] = ctx.gpr[18];
        if (ctx.gpr[18] != 0u) {
            ctx.gpr[19] = 0u;
            call_here(rt, ctx, 0x08AD85C8u);
        }
        ctx.gpr[4] = ctx.gpr[19];
        ctx.gpr[5] = ctx.gpr[21];
        if (ctx.gpr[20] != 0u) call_here(rt, ctx, ctx.gpr[20]);
        ctx.gpr[4] = ctx.gpr[17];
        if (static_cast<s32>(ctx.gpr[17]) < 0) break;
    }
}
void func_08AF5A4C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0xB0u); put(rt, frame.at(0xA0u), G[30]); G[2] = G[5] << 7; G[30] = frame.at(0x40u); put(rt, frame.at(0x9Cu), G[23]); G[23] = G[4]; put(rt, frame.at(0x94u), G[21]); put(rt, frame.at(0x90u), G[20]); G[20] = G[8]; put(rt, frame.at(0x8Cu), G[19]); G[19] = G[7]; put(rt, frame.at(0x88u), G[18]); put(rt, frame.at(0x84u), G[17]); G[17] = G[5]; put(rt, frame.at(0x80u), G[16]); G[16] = G[6]; put(rt, frame.at(0xA4u), G[31]); put(rt, frame.at(0x98u), G[22]); G[3] = word(rt, G[4] + 0x9Cu); G[4] = G[30]; G[18] = G[3] + G[2]; G[22] = sext(load16(G[18] + 8u), 16); G[3] = G[5] << 3; G[2] = G[5] << 5; G[2] -= G[3]; G[5] = G[6]; G[21] = G[2] + G[8]; auto child = [&](std::uint32_t index, std::uint32_t matrix) { call_here(rt, ctx, 0x08B4E734u); G[4] = G[23]; G[5] = index; G[6] = matrix; G[7] = G[19]; G[8] = G[20]; call_here(rt, ctx, 0x08AF5A4Cu); }; if (static_cast<std::int32_t>(G[22]) >= 0) child(G[22], G[30]); G[8] = load8(G[18] + 0xCu); G[5] = G[21]; G[7] = G[21] + 0xCu; G[4] = G[16]; G[6] = G[18] + 0x40u; call_here(rt, ctx, 0x08AF5830u); G[4] = (G[17] << 6) + G[19]; G[5] = G[16]; G[6] = 0x40u; call_here(rt, ctx, 0x08B79BACu); G[17] = sext(load16(G[18] + 6u), 16); G[5] = G[16]; G[4] = frame.at(0u); if (static_cast<std::int32_t>(G[17]) >= 0) child(G[17], frame.at(0u)); G[31] = word(rt, frame.at(0xA4u)); G[30] = word(rt, frame.at(0xA0u)); G[23] = word(rt, frame.at(0x9Cu)); G[22] = word(rt, frame.at(0x98u)); G[21] = word(rt, frame.at(0x94u)); G[20] = word(rt, frame.at(0x90u)); G[19] = word(rt, frame.at(0x8Cu)); G[18] = word(rt, frame.at(0x88u)); G[17] = word(rt, frame.at(0x84u)); G[16] = word(rt, frame.at(0x80u)); } } }
// 0x08B27488 (a0 = the object, with a 16-bit count at +0x3E): while the count is not zero it is reduced by a step, each step calling
// 0x08B27474 / 0x08B27444 with the object: a count of 1 or 2 runs the two [+0x3C] calls (2 means 2 more pairs), the 3..10 steps run
// the pair with 0x11 and 0x08B27474(count - 3), and larger ones the pair with 0x12 and 0x08B27474 with 0x7F or count - 11. The count is zeroed at the end.
void func_08B27488(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{20u, 0x10u}, {19u, 0xCu}, {17u, 0x4u}, {31u, 0x14u}, {18u, 0x8u}, {16u, 0x0u}});
    const u32 self = ctx.gpr[4];
    ctx.gpr[20] = 2u;
    ctx.gpr[19] = 1u;
    ctx.gpr[17] = self;
    u32 count = load16(self + 0x3Eu);
    auto emit = [&](u32 target, u32 value) {
        ctx.gpr[4] = self;
        ctx.gpr[5] = value;
        call_here(rt, ctx, target);
    };
    int tail = 0;
    for (;;) {
        const u32 step = count & 0xFFFFu;
        ctx.gpr[16] = step;
        ctx.gpr[2] = step < 0xBu ? 1u : 0u;
        if (step == 1u) {
            tail = 1;
            break;
        }
        ctx.gpr[5] = 0x11u;
        ctx.gpr[4] = self;
        ctx.gpr[18] = step;
        if (step == 0u) break;
        if (step == 2u) {
            ctx.gpr[5] = load16(self + 0x3Cu);
            tail = 2;
            break;
        }
        if (ctx.gpr[2] != 0u) {
            emit(0x08B27474u, 0x11u);
            emit(0x08B27444u, 0x11u);
            emit(0x08B27474u, step - 3u);
        } else {
            emit(0x08B27474u, 0x12u);
            emit(0x08B27444u, 0x12u);
            ctx.gpr[2] = step < 0x8Bu ? 1u : 0u;
            ctx.gpr[18] = 0x8Au;
            ctx.gpr[4] = self;
            ctx.gpr[5] = 0x7Fu;
            if (ctx.gpr[2] != 0u) {
                ctx.gpr[18] = step;
                ctx.gpr[5] = step - 0xBu;
            }
            call_here(rt, ctx, 0x08B27474u);
        }
        count = load16(self + 0x3Eu) - ctx.gpr[18];
        store16(self + 0x3Eu, count);
    }
    if (tail == 2) {
        ctx.gpr[4] = self;
        call_here(rt, ctx, 0x08B27474u);
        emit(0x08B27444u, load16(self + 0x3Cu));
    }
    if (tail != 0) {
        emit(0x08B27474u, load16(self + 0x3Cu));
        emit(0x08B27444u, load16(self + 0x3Cu));
    }
    store16(self + 0x3Eu, 0u);
}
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
                ctx.gpr[2] = 0xFFFFFFFFu;  // 0x08B2FB94, v0 when the old value was not -1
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
// 0x08B33F44 (a0 = the source, a2 and a3 = two keys, t0 and t1 = two flags, t2 = an optional output word): 0x08B33C0C looks the source up
// with the second key; its answer (the handle) is kept. A negative handle ends there. Otherwise, when the keys are not both zero, 0x08B33B30 runs
// with t0 and the keys and t0 as its last argument; a negative second answer goes to 0x08B33A24 at once. A match of both keys (or both keys zero)
// takes the read path: 0x08B33D3C with t1, a non-negative answer becomes the result, then 0x08B33A24 runs and a zero handle takes its answer.
// Otherwise 0x08B33A24 runs and the handle is 0x80020324. The handle goes to the output word when one is given. The answer is the result.
void func_08B33F44(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame,
                         {{16u, 0x0u}, {23u, 0x1Cu}, {22u, 0x18u}, {21u, 0x14u}, {20u, 0x10u}, {19u, 0xCu}, {18u, 0x8u}, {17u, 0x4u}, {31u, 0x20u}});
    const u32 key_a = ctx.gpr[6];
    const u32 key_b = ctx.gpr[7];
    const u32 flag_t0 = ctx.gpr[8];
    const u32 flag_t1 = ctx.gpr[9];
    const u32 out = ctx.gpr[10];
    ctx.gpr[22] = out;
    ctx.gpr[21] = flag_t1;
    ctx.gpr[20] = flag_t0;
    ctx.gpr[16] = key_a;
    ctx.gpr[17] = key_b;
    ctx.gpr[23] = 0u;
    ctx.gpr[5] = 1u;
    ctx.gpr[6] = 0u;
    call_here(rt, ctx, 0x08B33C0Cu);
    const u32 handle = ctx.gpr[2];
    ctx.gpr[19] = handle;
    ctx.gpr[18] = handle;
    if (static_cast<s32>(handle) >= 0) {
        ctx.gpr[5] = flag_t0;
        bool read = (key_a | key_b) == 0u;
        if (!read) {
            ctx.gpr[4] = handle;
            ctx.gpr[6] = key_a;
            ctx.gpr[7] = key_b;
            ctx.gpr[8] = 0u;
            call_here(rt, ctx, 0x08B33B30u);
            const u32 value = ctx.gpr[2];
            const u32 second = ctx.gpr[3];
            ctx.gpr[4] = handle;
            if (static_cast<s32>(second) < 0) {
                ctx.gpr[18] = value;
                call_here(rt, ctx, 0x08B33A24u);
            } else {
                bool same = false;
                if (value == key_a) {
                    ctx.gpr[5] = flag_t0;
                    same = second == key_b;
                }
                if (same) {
                    read = true;
                } else {
                    ctx.gpr[4] = handle;
                    call_here(rt, ctx, 0x08B33A24u);
                    ctx.gpr[3] = 0x80020000u;
                    ctx.gpr[18] = 0x80020324u;
                    ctx.gpr[23] = 0u;
                }
            }
        }
        if (read) {
            ctx.gpr[6] = flag_t1;
            ctx.gpr[4] = handle;
            call_here(rt, ctx, 0x08B33D3Cu);
            ctx.gpr[18] = ctx.gpr[2];
            ctx.gpr[23] = 0u;
            if (static_cast<s32>(ctx.gpr[2]) >= 0) {
                ctx.gpr[23] = ctx.gpr[2];
                ctx.gpr[18] = 0u;
            }
            ctx.gpr[4] = handle;
            call_here(rt, ctx, 0x08B33A24u);
            if (ctx.gpr[18] == 0u) ctx.gpr[18] = ctx.gpr[2];
        }
    }
    if (out != 0u) put(rt, out, ctx.gpr[18]);
    ctx.gpr[2] = ctx.gpr[23];
}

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
