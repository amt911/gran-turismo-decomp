// Hot batch 245: sixty-three-instruction functions no route reaches, written by hand from `tools.disasm` and verified by
// synthetic cases (handle-guarded calls through temporaries, projections and segment intersections).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace hot_batch_245 {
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

// Interpolates the segment at index i of the table at a0+0x1A8 (12-byte records, x, y, z floats) against the next record
// (index i+1, mod 4), with the coefficients at a0+0x1AC and the scale table at a0+0x1A4 (8-byte records). Writes four
// floats to a1 and leaves v0 = scale record i, v1 = scale record (i+1) mod 4.
void func_088F3304(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 out = ctx.gpr[5];
    const u32 table = word(rt, ctx.gpr[4] + 0x1A8u);
    const u32 coeff = word(rt, ctx.gpr[4] + 0x1ACu);
    const u32 scale = word(rt, ctx.gpr[4] + 0x1A4u);
    const u32 i = ctx.gpr[6];
    const u32 j = (i + 1u) & 3u;
    const u32 cur = table + 12u * i;
    const u32 next = table + 12u * j;
    const u32 scale_cur = scale + 8u * i;
    const u32 scale_next = scale + 8u * j;

    const float p0 = float_at(rt, cur);
    const float p4 = float_at(rt, cur + 4u);
    const float p8 = float_at(rt, cur + 8u);
    const float b0 = float_at(rt, coeff);
    const float b4 = float_at(rt, coeff + 4u);
    const float b8 = float_at(rt, coeff + 8u);
    const float b12 = float_at(rt, coeff + 0xCu);

    float sum = psp_mul(p0, b0);
    sum = sum + psp_mul(p4, b4);
    sum = sum + psp_mul(p8, b8);
    sum = sum + b12;
    sum = -sum;

    const float dx = float_at(rt, next) - p0;
    const float dy = float_at(rt, next + 4u) - p4;
    const float denom = psp_mul(dx, b0) + psp_mul(dy, b4);
    const float q = sum / denom;

    const float ex = float_at(rt, scale_next) - float_at(rt, scale_cur);
    const float ey = float_at(rt, scale_next + 4u) - float_at(rt, scale_cur + 4u);

    put_float(rt, out, p0 + psp_mul(dx, q));
    put_float(rt, out + 4u, float_at(rt, cur + 4u) + psp_mul(dy, q));
    put_float(rt, out + 8u, float_at(rt, cur + 8u));
    put_float(rt, out + 0xCu, float_at(rt, scale_cur) + psp_mul(ex, q));
    put_float(rt, out + 0x10u, float_at(rt, scale_cur + 4u) + psp_mul(ey, q));

    ctx.gpr[2] = scale_cur;
    ctx.gpr[3] = scale_next;
    ctx.gpr[6] = 8u * i;
    ctx.gpr[7] = 4u * j;
    ctx.gpr[8] = cur;
    ctx.gpr[9] = next;
    ctx.gpr[10] = coeff;
    ctx.fpr[0] = q;
}
// Releases two handles built from a0/a3 and a frame slot. With a2 <= 0 it returns at once (v0 unchanged). Otherwise 0x0881BD98
// fills sp+8 (its handle goes through 0x0881B068 and is released; an empty handle reports 0x08C98F48 first); the same is done
// for sp+4 with a3 as the second argument. 0x0881B820 combines the two results, 0x08A85B1C fills sp+0 from it, and sp+0 is
// released (0x08A5BAD8 for a0 when it differs from sp+0 first). v0 is that of the last call.
void func_0881E35C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 owner = ctx.gpr[4];
    const u32 count = ctx.gpr[6];
    const u32 arg3 = ctx.gpr[7];

    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x28u}, {19u, 0x1Cu}, {18u, 0x18u}, {17u, 0x14u}, {16u, 0x10u}, {20u, 0x20u}, {21u, 0x24u}});
    if (static_cast<s32>(count) <= 0) return;

    const u32 out = frame.at(0x0u);
    const u32 slot_a = frame.at(0x8u);
    const u32 slot_b = frame.at(0x4u);

    call_set(rt, ctx, 0x0881BD98u, {slot_a});
    const u32 first = word(rt, slot_a);
    if (first == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08C98F48u});
    const u32 first_value = call_set(rt, ctx, 0x0881B068u, {first});
    call_set(rt, ctx, 0x08A5B9ECu, {slot_a});

    call_set(rt, ctx, 0x0881BD98u, {slot_b, arg3});
    const u32 second = word(rt, slot_b);
    if (second == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08C98F48u});
    const u32 second_value = call_set(rt, ctx, 0x0881B068u, {second});
    call_set(rt, ctx, 0x08A5B9ECu, {slot_b});

    const u32 combined = call_set(rt, ctx, 0x0881B820u, {first_value, second_value, 0u});
    call_set(rt, ctx, 0x08A85B1Cu, {out, combined});
    if (owner != out) call_set(rt, ctx, 0x08A5BAD8u, {owner, word(rt, out)});
    call_set(rt, ctx, 0x08A5B9ECu, {out});
}
// Releases handles built in a frame: sp+4 comes from 0x088297A8 (empty reports 0x08C9A2F8) and is passed to 0x088294D0 (its
// result is kept) and released; sp+8 goes to 0x08A449B8 with a3, then its word X (empty reports 0x08C9A304, and the word is read
// again) gives the next word Y at +0x14 (read as the second argument) and the handle Y (empty reports 0x08C9A304 again), whose
// +0x18 word is the third argument of 0x0885E144(kept result, word(X+0x14), word(Y+0x18)). Its result goes to 0x08A97A6C(sp, r),
// sp is released (0x08A5BAD8 for a0 when different), then sp and sp+8 are released. A zero a2 returns at once (v0 unchanged).
void func_08833754(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 owner = ctx.gpr[4];
    const u32 count = ctx.gpr[6];
    const u32 arg3 = ctx.gpr[7];

    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x24u}, {19u, 0x1Cu}, {18u, 0x18u}, {17u, 0x14u}, {16u, 0x10u}, {20u, 0x20u}});
    if (static_cast<s32>(count) <= 0) return;

    const u32 slot0 = frame.at(0x0u);
    const u32 slot4 = frame.at(0x4u);
    const u32 slot8 = frame.at(0x8u);

    call_set(rt, ctx, 0x088297A8u, {slot4});
    const u32 first = word(rt, slot4);
    if (first == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08C9A2F8u});
    const u32 kept = call_set(rt, ctx, 0x088294D0u, {first});
    call_set(rt, ctx, 0x08A5B9ECu, {slot4});

    call_set(rt, ctx, 0x08A449B8u, {slot8, arg3});
    const u32 x = word(rt, slot8);
    u32 handle = x;
    if (x == 0u) {
        call_set(rt, ctx, 0x08A5BB7Cu, {0x08C9A304u});
        handle = word(rt, slot8);
    }
    const u32 next = word(rt, x + 0x14u);
    if (handle == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08C9A304u});

    const u32 r = call_set(rt, ctx, 0x0885E144u, {kept, next, word(rt, handle + 0x18u)});
    call_set(rt, ctx, 0x08A97A6Cu, {slot0, r});
    if (owner != slot0) call_set(rt, ctx, 0x08A5BAD8u, {owner, word(rt, slot0)});
    call_set(rt, ctx, 0x08A5B9ECu, {slot0});
    call_set(rt, ctx, 0x08A5B9ECu, {slot8});
}
// Transforms the point at a2 (x, y, z, with w = 1) by the 4x4 matrix at a0 + 64 * a1 + 0x4390, then by the one at + 0x4290,
// and maps the result to a [0, 1] range: out[0] = 0.5 + 0.5 * x / w, out[1] = 0.5 - 0.5 * y / w (returns 1). A point with
// z < 0 gives out = {0, 0} and returns 0. When t0 is non-null the transformed z is stored there first, always.
void func_08867150(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x40u); put(rt, frame.at(0x34u), G[31]); put(rt, frame.at(0x30u), G[20]); G[20] = G[8]; put(rt, frame.at(0x2Cu), G[19]); G[19] = G[7]; put(rt, frame.at(0x28u), G[18]); G[18] = frame.at(0x10u); put(rt, frame.at(0x24u), G[17]); G[17] = G[4]; put(rt, frame.at(0x20u), G[16]); G[16] = G[5] << 6; G[5] = G[16] + 0x4390u; ctx.fpr[0] = float_at(rt, G[6]); ctx.fpr[1] = float_at(rt, G[6] + 4u); ctx.fpr[2] = float_at(rt, G[6] + 8u); G[5] = G[4] + G[5]; G[6] = frame.at(0u); G[4] = G[18]; put_float(rt, frame.at(0u), ctx.fpr[0]); G[16] += 0x4290u; G[1] = 0x3F800000u; ctx.fpr[0] = std::bit_cast<float>(G[1]); put_float(rt, frame.at(4u), ctx.fpr[1]); put_float(rt, frame.at(8u), ctx.fpr[2]); put_float(rt, frame.at(0xCu), ctx.fpr[0]); call_here(rt, ctx, 0x08B4A774u); G[5] = G[17] + G[16]; G[6] = G[18]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08B4A774u); ctx.fpr[5] = std::bit_cast<float>(0u); ctx.fpr[2] = float_at(rt, frame.at(8u)); G[1] = 0x3F000000u; ctx.fpr[4] = std::bit_cast<float>(G[1]); G[2] = 0u; ctx.fpr[3] = float_at(rt, frame.at(0xCu)); ctx.fpr[0] = float_at(rt, frame.at(0u)); { const bool behind = ctx.fpr[2] < ctx.fpr[5]; ctx.fpr[1] = float_at(rt, frame.at(4u)); if (G[20] != 0u) put_float(rt, G[20], ctx.fpr[2]); if (behind) { put_float(rt, G[19] + 4u, ctx.fpr[5]); put_float(rt, G[19], ctx.fpr[5]); } else { ctx.fpr[0] = ctx.fpr[0] / ctx.fpr[3]; ctx.fpr[1] = ctx.fpr[1] / ctx.fpr[3]; G[2] = 1u; ctx.fpr[0] = psp_mul(ctx.fpr[0], ctx.fpr[4]); ctx.fpr[1] = psp_mul(ctx.fpr[1], ctx.fpr[4]); ctx.fpr[0] = ctx.fpr[0] + ctx.fpr[4]; ctx.fpr[1] = ctx.fpr[4] - ctx.fpr[1]; put_float(rt, G[19], ctx.fpr[0]); put_float(rt, G[19] + 4u, ctx.fpr[1]); } } G[20] = word(rt, frame.at(0x30u)); G[19] = word(rt, frame.at(0x2Cu)); G[18] = word(rt, frame.at(0x28u)); G[17] = word(rt, frame.at(0x24u)); G[16] = word(rt, frame.at(0x20u)); } } }
// Clips three parameter intervals against each other. For k = 0..2, with x = a1[k], d = a1[k+3], lo = a0[k] and hi = a0[k+3]:
// when |d| < 1e-5 the interval is empty and the function returns 0 if x < lo or hi < x; otherwise the bounds (hi - x) / d and
// (lo - x) / d (smaller first) narrow the running range [best_lo, best_hi] (starting at -FLT_MAX..FLT_MAX). An empty
// running range returns 0; otherwise it is written to a2 (lower) and a3 (upper) and the function returns 1. v1 is left at 3.
void func_08908260(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 lo_base = ctx.gpr[4];
    const u32 x_base = ctx.gpr[5];
    const u32 out_lo = ctx.gpr[6];
    const u32 out_hi = ctx.gpr[7];
    const float epsilon = std::bit_cast<float>(0x3727C5ACu);
    float best_lo = std::bit_cast<float>(0xFF7FFFFFu);
    float best_hi = std::bit_cast<float>(0x7F7FFFFFu);
    ctx.gpr[3] = 3u;
    for (u32 k = 0; k < 3u; ++k) {
        const float x = float_at(rt, x_base + 4u * k);
        const float d = float_at(rt, x_base + 4u * k + 0xCu);
        const float lo = float_at(rt, lo_base + 4u * k);
        const float hi = float_at(rt, lo_base + 4u * k + 0xCu);
        const float magnitude = d < 0.0f ? -d : d;
        if (magnitude < epsilon) {
            if (x < lo || hi < x) {
                ctx.gpr[2] = 0u;
                return;
            }
        }
        const float a = (hi - x) / d;
        const float b = (lo - x) / d;
        const float first = a < b ? a : b;
        const float second = a < b ? b : a;
        if (best_lo < first) best_lo = first;
        if (second < best_hi) best_hi = second;
        if (best_hi < best_lo) {
            ctx.gpr[2] = 0u;
            return;
        }
    }
    put_float(rt, out_lo, best_lo);
    put_float(rt, out_hi, best_hi);
    ctx.gpr[2] = 1u;
}
// Fills a table of pairs and a table of values: n = 0x0893205C() (its v0), and when n > 0 and count (a3) > 0, for each i < count
// the pair (first, second) = call 0x08932100(a0, i % n) is stored at a1 + 8i, k = call 0x08930458(first, second) is its
// divisor, and the value at a2 + 4i is (call 0x08B1ED60 if t0 != 0, else 0x08B1ECC8)(sp, second) % k for k > 0 (else 0).
// t0 is stored at sp+0 before the loop. Returns 0 when n <= 0 and 1 otherwise.
void func_089304D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 owner = ctx.gpr[4];
    const u32 pairs = ctx.gpr[5];
    const u32 values = ctx.gpr[6];
    const u32 count = ctx.gpr[7];
    const u32 flag = ctx.gpr[8];

    GuestFrame frame(ctx, 0x40u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x30u}, {23u, 0x2Cu}, {22u, 0x28u}, {21u, 0x24u}, {20u, 0x20u}, {19u, 0x1Cu}, {18u, 0x18u}, {17u, 0x14u}, {16u, 0x10u}});

    call_here(rt, ctx, 0x0893205Cu);
    const s32 n = static_cast<s32>(ctx.gpr[2]);
    if (n <= 0) {
        ctx.gpr[2] = 0u;
        return;
    }
    const u32 scratch = frame.at(0u);
    put(rt, scratch, flag);
    if (static_cast<s32>(count) <= 0) {
        ctx.gpr[2] = 1u;
        return;
    }

    const s32 total = static_cast<s32>(count);
    for (s32 i = 0; i < total; ++i) {
        const u32 index = static_cast<u32>(i);
        const u32 pair = pairs + 8u * index;
        const u32 value = values + 4u * index;

        call_set(rt, ctx, 0x08932100u, {owner, static_cast<u32>(i % n)});
        const u32 first = ctx.gpr[2];
        const u32 second = ctx.gpr[3];
        put(rt, pair, first);
        put(rt, pair + 4u, second);

        const u32 divisor = call_set(rt, ctx, 0x08930458u, {first, second});
        u32 result = 0u;
        if (static_cast<s32>(divisor) > 0) {
            if (flag != 0u) call_set(rt, ctx, 0x08B1ED60u, {scratch, second});
            else call_set(rt, ctx, 0x08B1ECC8u, {scratch, second});
            result = ctx.gpr[2] % divisor;
        }
        put(rt, value, result);
    }
    ctx.gpr[2] = 1u;
}
// Dispatch on a0 and a1 (must be 0xFFFF for anything but v0 = 0xFFFF). a0 other than 0 or 1 returns 1. a0 == 1 with a1 == 0xFFFF
// calls 0x08A92114 (table constants in a0..a3, t0, t1), 0x08B28DCC(0x08CF45FC), 0x0897D534 (constants), stores the words at
// 0x08C8C35C and 0x08C8C360 at sp+0 and sp+4, and returns the v0 of 0x08BF3358(0x08CF45EC, 0x08CA453C, sp, 0x08CF45C0).
// a0 == 0 with a1 == 0xFFFF tail-calls 0x08B28DC4(0x08CF45FC). Every other case returns 0xFFFF.
void func_08999784(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 selector = ctx.gpr[4];
    const u32 key = ctx.gpr[5];

    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x18u}, {17u, 0x14u}, {16u, 0x10u}});

    ctx.gpr[2] = 1u;
    if (selector != 0u && selector != 1u) return;
    ctx.gpr[2] = 0xFFFFu;
    if (key != 0xFFFFu) return;
    if (selector == 0u) {
        tail_call(ctx, 0x08B28DC4u, {0x08CF45FCu});
        return;
    }
    call_set(rt, ctx, 0x08A92114u, {0x08CF45D0u, 0x08CA4530u, 0x140u, 0x08999688u, 0x0899A654u, 0x089996ACu});
    call_set(rt, ctx, 0x08B28DCCu, {0x08CF45FCu});
    call_set(rt, ctx, 0x0897D534u, {0x08CF45C0u, 0x08CA4530u, 0x0899A818u, 0x0899A7D4u});
    put(rt, frame.at(0x0u), word(rt, 0x08C8C35Cu));
    put(rt, frame.at(0x4u), word(rt, 0x08C8C360u));
    call_set(rt, ctx, 0x08BF3358u, {0x08CF45ECu, 0x08CA453Cu, frame.at(0x0u), 0x08CF45C0u});
}
// Handle plumbing selected by a2. Mode 0: a handle is taken from 0x089AB370 into sp+8 and passed to 0x089AA544 (a zero handle
// first reports 0x08CA50C4); its result goes to sp+0, and 0x08A76AAC(sp+4, sp) fills sp+4, which is released after the
// original a0 is set through 0x08A5BAD8 when it differs from sp+4; then sp+4 and sp+8 are released. Mode 1: 0x08969244(sp+0xC,
// a3) fills sp+0xC, and 0x089B0284(handle, sp+0xC) uses the handle from sp+8, then sp+0xC and sp+8 are released. Any other
// mode returns 1 with no calls. v0 is that of the last call.
void func_089B04FC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 owner = ctx.gpr[4];
    const u32 mode = ctx.gpr[6];
    const u32 arg3 = ctx.gpr[7];

    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x1Cu}, {18u, 0x18u}, {17u, 0x14u}, {16u, 0x10u}});
    const u32 handle_slot = frame.at(0x8u);

    if (mode == 0u) {
        call_set(rt, ctx, 0x089AB370u, {handle_slot});
        const u32 handle = word(rt, handle_slot);
        if (handle == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CA50C4u});
        const u32 value = call_set(rt, ctx, 0x089AA544u, {handle});
        const u32 out_slot = frame.at(0x0u);
        const u32 temp_slot = frame.at(0x4u);
        put(rt, out_slot, value);
        call_set(rt, ctx, 0x08A76AACu, {temp_slot, out_slot});
        if (owner != temp_slot) call_set(rt, ctx, 0x08A5BAD8u, {owner, word(rt, temp_slot)});
        call_set(rt, ctx, 0x08A5B9ECu, {temp_slot});
        call_set(rt, ctx, 0x08A5B9ECu, {handle_slot});
        return;
    }
    if (mode == 1u) {
        const u32 scratch = frame.at(0xCu);
        call_set(rt, ctx, 0x089AB370u, {handle_slot});
        call_set(rt, ctx, 0x08969244u, {scratch, arg3});
        const u32 handle = word(rt, handle_slot);
        if (handle == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CA50C4u});
        call_set(rt, ctx, 0x089B0284u, {handle, word(rt, scratch)});
        call_set(rt, ctx, 0x08A5B9ECu, {scratch});
        call_set(rt, ctx, 0x08A5B9ECu, {handle_slot});
        return;
    }
    ctx.gpr[2] = 1u;
}
// Handle plumbing selected by a2. Mode 0: the handle at sp+4 comes from 0x08A343C4 (a zero handle first reports 0x08CACE80);
// 0x08A85B1C(sp+8, handle+0x1C) fills sp+8, which is then passed to 0x08A5BAD8 when a0 differs from it, and sp+8 and sp+4
// are released. Mode 1: the handle at sp sets a1 (its +0 word is the object's method table: the object is the word at a3,
// zero reports 0x08CACE20); the object's method at vtable+0x3C is called with the object, then 0x08A340CC(handle, result) and
// sp is released. Other modes return 1 with no calls. v0 is that of the last call.
void func_08A348C0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 owner = ctx.gpr[4];
    const u32 mode = ctx.gpr[6];
    const u32 value = ctx.gpr[7];

    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x1Cu}, {18u, 0x18u}, {17u, 0x14u}, {16u, 0x10u}});

    if (mode == 0u) {
        const u32 handle_slot = frame.at(0x4u);
        const u32 out = frame.at(0x8u);
        call_set(rt, ctx, 0x08A343C4u, {handle_slot});
        const u32 handle = word(rt, handle_slot);
        if (handle == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CACE80u});
        call_set(rt, ctx, 0x08A85B1Cu, {out, word(rt, handle + 0x1Cu)});
        if (owner != out) call_set(rt, ctx, 0x08A5BAD8u, {owner, word(rt, out)});
        call_set(rt, ctx, 0x08A5B9ECu, {out});
        call_set(rt, ctx, 0x08A5B9ECu, {handle_slot});
        return;
    }
    if (mode == 1u) {
        const u32 slot = frame.at(0x0u);
        call_set(rt, ctx, 0x08A343C4u, {slot});
        const u32 handle = word(rt, slot);
        if (handle == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CACE80u});
        const u32 object = word(rt, value);
        if (object == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CACE20u});
        const u32 method = word(rt, word(rt, object) + 0x3Cu);
        const u32 result = call_set(rt, ctx, method, {object});
        call_set(rt, ctx, 0x08A340CCu, {handle, result});
        call_set(rt, ctx, 0x08A5B9ECu, {slot});
        return;
    }
    ctx.gpr[2] = 1u;
}
// Handle plumbing selected by a2. Mode 0: the handle at sp+4 comes from 0x08A343C4 (a zero handle first reports 0x08CACE80);
// 0x08A85B1C(sp+8, handle+0x20) fills sp+8, which is then passed to 0x08A5BAD8 when a0 differs from it, and sp+8 and sp+4
// are released. Mode 1: the handle at sp sets a1 (its +0 word is the object's method table: the object is the word at a3,
// zero reports 0x08CACE20); the object's method at vtable+0x3C is called with the object, then 0x08A340CC(handle, result) and
// sp is released. Other modes return 1 with no calls. v0 is that of the last call.
void func_08A349BC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 owner = ctx.gpr[4];
    const u32 mode = ctx.gpr[6];
    const u32 value = ctx.gpr[7];

    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x1Cu}, {18u, 0x18u}, {17u, 0x14u}, {16u, 0x10u}});

    if (mode == 0u) {
        const u32 handle_slot = frame.at(0x4u);
        const u32 out = frame.at(0x8u);
        call_set(rt, ctx, 0x08A343C4u, {handle_slot});
        const u32 handle = word(rt, handle_slot);
        if (handle == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CACE80u});
        call_set(rt, ctx, 0x08A85B1Cu, {out, word(rt, handle + 0x20u)});
        if (owner != out) call_set(rt, ctx, 0x08A5BAD8u, {owner, word(rt, out)});
        call_set(rt, ctx, 0x08A5B9ECu, {out});
        call_set(rt, ctx, 0x08A5B9ECu, {handle_slot});
        return;
    }
    if (mode == 1u) {
        const u32 slot = frame.at(0x0u);
        call_set(rt, ctx, 0x08A343C4u, {slot});
        const u32 handle = word(rt, slot);
        if (handle == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CACE80u});
        const u32 object = word(rt, value);
        if (object == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CACE20u});
        const u32 method = word(rt, word(rt, object) + 0x3Cu);
        const u32 result = call_set(rt, ctx, method, {object});
        call_set(rt, ctx, 0x08A340D4u, {handle, result});
        call_set(rt, ctx, 0x08A5B9ECu, {slot});
        return;
    }
    ctx.gpr[2] = 1u;
}
// Blends two four-float vectors element by element: when all four floats of the first vector already equal the
// second's it returns untouched; otherwise each element goes through 0x089C1FDC with (first + i, second + i), the
// per-element factor read from the third vector, and the blend strength in f13 -- the last element as a tail call.
void func_089C2024(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 first = ctx.gpr[4], second = ctx.gpr[5], factors = ctx.gpr[6];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}, {52u, 0x10u}, {31u, 0xCu}});
    ctx.fpr[13] = ctx.fpr[12];
    ctx.gpr[18] = factors;
    ctx.gpr[17] = first;
    ctx.gpr[16] = second;
    ctx.fpr[20] = ctx.fpr[12];
    if (float_at(rt, first) == float_at(rt, second)
        && float_at(rt, first + 0x4u) == float_at(rt, second + 0x4u)
        && float_at(rt, first + 0x8u) == float_at(rt, second + 0x8u)
        && float_at(rt, first + 0xCu) == float_at(rt, second + 0xCu)) {
        return;
    }
    for (u32 offset = 0u; offset < 0xCu; offset += 4u) {
        ctx.fpr[13] = ctx.fpr[20];
        ctx.fpr[12] = float_at(rt, factors + offset);
        call_set(rt, ctx, 0x089C1FDCu, {first + offset, second + offset});
    }
    ctx.fpr[13] = ctx.fpr[20];
    ctx.fpr[12] = float_at(rt, factors + 0xCu);
    tail_call(ctx, 0x089C1FDCu, {first + 0xCu, second + 0xCu});
}
// Destructor of the object at a0: sets its vtable words (0x08CC93B0 at +0, 0x08CC9608 at +0x38). Unless the last record of
// the array at +0x1E0 (minus 0xC) is the 0x08D74FD0 sentinel, it calls 0x08B60804(array end - 4, -1) and, when that is not
// positive, 0x08B8542C(last record, sp+1). It then releases the members at +0x190, +0x18C, +0x188 and +0x184 and, while the
// pointer walks down from +0x180 to +0x168, releases each 12-byte record's first pointer (0x08C02614 with sp; then
// 0x08A5BC54(first, size, 4) when non-null, size = byte count between the record's two words, rounded down to 4). Finally
// it releases +0x15C and returns the v0 of 0x0899AFCC(this).
void func_089E68F8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x14u), G[17]); G[2] = 0x08CC93B0u; G[17] = G[4]; put(rt, frame.at(0x10u), G[16]); G[3] = 0x08CC9608u; put(rt, frame.at(0x1Cu), G[31]); put(rt, frame.at(0x18u), G[18]); G[4] = word(rt, G[4] + 0x1E0u); put(rt, G[17], G[2]); G[2] = 0x08D74FD0u; G[16] = G[4] - 0xCu; put(rt, G[17] + 0x38u, G[3]); if (G[16] != G[2]) { G[4] -= 4u; G[5] = 0xFFFFFFFFu; call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; if (static_cast<std::int32_t>(G[2]) <= 0) { G[5] = frame.at(1u); call_here(rt, ctx, 0x08B8542Cu); } } G[4] = G[17] + 0x190u; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[17] + 0x18Cu; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[17] + 0x188u; call_here(rt, ctx, 0x08A5B9ECu); G[18] = G[17] + 0x168u; G[4] = G[17] + 0x184u; call_here(rt, ctx, 0x08A5B9ECu); G[16] = G[17] + 0x180u; if (G[18] != 0u) { for (;;) { const bool last = G[16] == G[18]; G[16] -= 0xCu; if (last) break; G[4] = word(rt, G[16]); G[5] = word(rt, G[16] + 4u); G[6] = frame.at(0u); call_here(rt, ctx, 0x08C02614u); G[2] = word(rt, G[16]); G[5] = word(rt, G[16] + 8u); G[6] = 4u; G[4] = G[2]; G[5] -= G[2]; G[5] = sra(G[5], 2); G[5] <<= 2; if (G[2] != 0u) call_here(rt, ctx, 0x08A5BC54u); } } G[4] = G[17] + 0x15Cu; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[17]; call_here(rt, ctx, 0x0899AFCCu); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); } } }

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_245
} // namespace gt::game

#define HOT245(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_245::name, gt::ReturnKind::kind)
HOT245(0x088F3304u, func_088F3304, Word);
HOT245(0x0881E35Cu, func_0881E35C, Word);
HOT245(0x08833754u, func_08833754, Word);
// HOT245(0x08867150u, func_08867150, Word);  // no comparable synthetic case yet
HOT245(0x08908260u, func_08908260, Word);
HOT245(0x089304D0u, func_089304D0, Word);
HOT245(0x08999784u, func_08999784, Word);
HOT245(0x089B04FCu, func_089B04FC, Word);
HOT245(0x08A348C0u, func_08A348C0, Word);
HOT245(0x08A349BCu, func_08A349BC, Word);
HOT245(0x089C2024u, func_089C2024, Word);
// HOT245(0x089E68F8u, func_089E68F8, Word);  // no comparable synthetic case yet
