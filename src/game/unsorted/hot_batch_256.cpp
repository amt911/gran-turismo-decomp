// Hot batch 256: sixty-nine- and seventy-instruction functions no route reaches, written by hand from `tools.disasm`
// and verified by synthetic cases (map insertion, a stdio putc, a bit-vector clear, nearest-point search, byte
// swaps, flag packing and handle-guarded calls).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>
#include <utility>

namespace gt::game {
namespace hot_batch_256 {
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

// 0x0886C638 (a0 = the owner, a1 = the new key): 0x08B93AB0 searches the ordered map at the owner's word +0x1C4. When the key sits below the
// found node's +0x10 (or no node was found) a sentinel node (0x08D75298) is made at frame +0xC by 0x08B9432C and linked by 0x08B94ED0; each old
// node is released through its count (0x08B60804, then 0x08B93554 with the frame byte), and the answer is the linked node's word +0x14.
void func_0886C638(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x40u); put(rt, frame.at(0x28u), G[18]); put(rt, frame.at(0x24u), G[17]); put(rt, frame.at(0x10u), G[5]); G[5] = frame.at(0x10u); put(rt, frame.at(0x30u), G[31]); put(rt, frame.at(0x2Cu), G[19]); put(rt, frame.at(0x20u), G[16]); G[16] = word(rt, G[4] + 4u); G[18] = G[16] + 0x1C4u; G[4] = G[18]; call_here(rt, ctx, 0x08B93AB0u); G[16] += 0x1C8u; G[17] = G[2]; bool insert = true; if (G[16] != G[2]) { G[3] = G[2]; G[6] = word(rt, frame.at(0x10u)); G[2] = word(rt, G[2] + 0x10u); G[2] = static_cast<std::int32_t>(G[6]) < static_cast<std::int32_t>(G[2]) ? 1u : 0u; if (G[2] == 0u) { G[2] = word(rt, G[3] + 0x14u); insert = false; } else G[2] = 0x08D70000u; } else { G[6] = word(rt, frame.at(0x10u)); G[2] = 0x08D70000u; } if (insert) { G[19] = 0x08D75298u; G[3] = G[19] + 0xCu; G[4] = frame.at(0xCu); G[5] = frame.at(4u); put(rt, frame.at(4u), G[3]); put(rt, frame.at(8u), G[6]); call_here(rt, ctx, 0x08B9432Cu); G[4] = G[18]; G[5] = G[17]; G[6] = frame.at(8u); call_here(rt, ctx, 0x08B94ED0u); G[4] = word(rt, frame.at(0xCu)); G[16] = G[4] - 0xCu; G[17] = G[2]; auto release = [&](std::uint32_t spare) { G[4] -= 4u; G[5] = 0xFFFFFFFFu; call_here(rt, ctx, 0x08B60804u); return static_cast<std::int32_t>(G[2]) > 0 ? false : (G[4] = G[16], G[5] = spare, true); }; if (G[16] != G[19]) { if (release(frame.at(1u))) call_here(rt, ctx, 0x08B93554u); } G[4] = word(rt, frame.at(4u)); G[16] = G[4] - 0xCu; G[3] = G[17]; if (G[19] != G[16]) { if (release(frame.at(0u))) call_here(rt, ctx, 0x08B93554u); G[3] = G[17]; } G[2] = word(rt, G[3] + 0x14u); } G[31] = word(rt, frame.at(0x30u)); G[19] = word(rt, frame.at(0x2Cu)); G[18] = word(rt, frame.at(0x28u)); G[17] = word(rt, frame.at(0x24u)); G[16] = word(rt, frame.at(0x20u)); } } }
// 0x0889B394 (a0 = the object, a1 = its owner): four slots of 0xD4 bytes from +0x78 get -1 at +0xCC and zero at +0xD0 / +0xD1, then
// 0x0889B1FC(object, owner) runs. Four times over: 0x08B569A0, 0x0889AB88(owner, index, the owner's word +0x58 -> +0x10) and
// 0x08899D84(owner, index), an odd index sets f12 = 180 and calls 0x08B5606C, 0x08B567F4(slot + 0x14) runs, a byte at slot +0xDA sets
// f12 = f13 = 1 and f14 = -1 and calls 0x08B562E0, and 0x08B567F4(slot + 0x54) then 0x08B56940 close the slot.
void func_0889B394(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x20u); auto &F = ctx.fpr; put(rt, frame.at(0u), G[16]); G[16] = G[4]; G[3] = 0u; put(rt, frame.at(8u), G[18]); G[4] = 4u; G[18] = G[5]; put(rt, frame.at(0x14u), G[31]); G[5] = 0xFFFFFFFFu; G[2] = G[16] + 0x78u; put(rt, frame.at(0x10u), G[20]); put(rt, frame.at(0xCu), G[19]); put(rt, frame.at(4u), G[17]); do { G[3] += 1u; put(rt, G[2] + 0xCCu, G[5]); store8(G[2] + 0xD0u, 0u); store8(G[2] + 0xD1u, 0u); G[2] += 0xD4u; } while (G[3] != G[4]); G[4] = G[16]; G[5] = G[18]; call_here(rt, ctx, 0x0889B1FCu); G[2] = word(rt, G[16] + 0x58u); G[20] = 0u; if (G[2] != 0u) G[20] = word(rt, G[2] + 0x10u); G[16] += 0x70u; G[17] = 0u; G[19] = 4u; do { call_here(rt, ctx, 0x08B569A0u); G[5] = G[17]; G[4] = G[18]; G[6] = G[20]; call_here(rt, ctx, 0x0889AB88u); G[5] = G[17]; G[4] = G[18]; call_here(rt, ctx, 0x08899D84u); G[2] = G[17] & 1u; G[1] = 0x43340000u; F[12] = std::bit_cast<float>(G[1]); G[17] += 1u; if (G[2] != 0u) call_here(rt, ctx, 0x08B5606Cu); G[4] = G[16] + 0x14u; call_here(rt, ctx, 0x08B567F4u); G[2] = load8(G[16] + 0xDAu); G[1] = 0x3F800000u; F[12] = std::bit_cast<float>(G[1]); G[1] = 0xBF800000u; F[14] = std::bit_cast<float>(G[1]); F[13] = F[12]; if (G[2] != 0u) call_here(rt, ctx, 0x08B562E0u); G[4] = G[16] + 0x54u; call_here(rt, ctx, 0x08B567F4u); G[16] += 0xD4u; call_here(rt, ctx, 0x08B56940u); } while (G[17] != G[19]); G[31] = word(rt, frame.at(0x14u)); G[20] = word(rt, frame.at(0x10u)); G[19] = word(rt, frame.at(0xCu)); G[18] = word(rt, frame.at(8u)); G[17] = word(rt, frame.at(4u)); G[16] = word(rt, frame.at(0u)); } } }
// 0x088EB530 (a0 = the object): the object's virtual +0x50(object, -1) gives a record; 0x08B344E0(object + 0xEC) follows, and with a
// record the object's word +0x538 virtual +0x98 sets the record's half at +0x1C, its first four bytes are counted (against the bytes at
// +8 / +9) into two byte flags at +4 / +5, and four slots at +0x5A8 decide two more bytes at the object's +0x5B8 / +0x5B9;
// 0x08B3457C(object + 0xEC) is the tail.
void func_088EB530(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x10u); put(rt, frame.at(8u), G[18]); G[5] = 0xFFFFFFFFu; G[18] = G[4] + 0xECu; put(rt, frame.at(4u), G[17]); put(rt, frame.at(0u), G[16]); put(rt, frame.at(0xCu), G[31]); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x50u); G[17] = G[4]; call_here(rt, ctx, G[2]); G[16] = G[2]; G[4] = G[18]; call_here(rt, ctx, 0x08B344E0u); G[4] = G[18]; if (G[16] != 0u) { G[4] = word(rt, G[17] + 0x538u); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x98u); call_here(rt, ctx, G[2]); store16(G[16] + 0x1Cu, G[2]); G[3] = G[16]; G[5] = 0u; G[4] = 0u; G[6] = 4u; do { G[2] = load8(G[3]); G[4] += 1u; G[3] += 1u; G[2] = G[2] != 0u ? 1u : 0u; G[5] += G[2]; } while (G[4] != G[6]); G[3] = load8(G[16] + 9u); G[2] = load8(G[16] + 8u); G[4] = G[17]; G[3] = (static_cast<std::int32_t>(G[5]) < static_cast<std::int32_t>(G[3]) ? 1u : 0u) ^ 1u; G[2] = (static_cast<std::int32_t>(G[5]) < static_cast<std::int32_t>(G[2]) ? 1u : 0u) ^ 1u; store8(G[16] + 5u, G[2]); G[8] = 1u; G[6] = 1u; store8(G[16] + 4u, G[3]); G[5] = 0u; G[7] = 4u; do { G[3] = word(rt, G[4] + 0x5A8u); if (G[3] != 0u) { G[2] = load8(G[3] + 6u); if (G[2] == 0u) { G[2] = load8(G[3] + 4u); if (G[2] == 0u) G[8] = 0u; else { G[2] = load8(G[3] + 5u); if (G[2] == 0u) G[6] = 0u; } } } G[5] += 1u; G[4] += 4u; } while (G[5] != G[7]); store8(G[17] + 0x5B9u, G[6]); store8(G[17] + 0x5B8u, G[8]); G[4] = G[18]; } G[31] = word(rt, frame.at(0xCu)); G[18] = word(rt, frame.at(8u)); G[17] = word(rt, frame.at(4u)); G[16] = word(rt, frame.at(0u)); } jump(ctx, 0x08B3457Cu); } }
// 0x088F3140 (a0 = the object, a1 = a source of three floats): 0x088F3084(object) runs first, and the block at object + 4, (source's word +0xC) << 6 bytes on,
// gives f12 = its float at +0x14 and a scale at +8. 0x08B580F0(sp, sp + 4) then splits into two values (low at sp, high at sp + 4): their sum and difference
// times the scale, against the source's x, y and z, fill a 3x4 matrix on the frame at +8 — rows (difference + x, sum + y, z, x - sum), (difference + y, z,
// sum + x, y - difference), (z, x - difference, y - sum, z). 0x088F2F90(object, sp + 8, (byte at +2 >> 6) << 5 + 0x08C8A2A0, the first call's answer, the
// same, 4) draws it.
void func_088F3140(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4], source = ctx.gpr[5];
    GuestFrame frame(ctx, 0x60u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x54u}, {20u, 0x50u}, {19u, 0x4Cu}, {17u, 0x44u}, {18u, 0x48u}, {16u, 0x40u}});
    const u32 local = frame.at(0x0u);
    ctx.gpr[19] = self;
    ctx.gpr[17] = source;
    const u32 block = word(rt, self + 0x4u) + (word(rt, source + 0xCu) << 6u);
    ctx.gpr[16] = block;
    call_set(rt, ctx, 0x088F3084u, {self, source});
    const u32 produced = ctx.gpr[2];
    ctx.gpr[20] = produced;
    ctx.fpr[12] = float_at(rt, block + 0x14u);
    ctx.gpr[18] = (load8(block + 0x2u) >> 6u) << 5u;
    call_set(rt, ctx, 0x08B580F0u, {local, local + 0x4u});
    const float low = float_at(rt, local);
    const float high = float_at(rt, local + 0x4u);
    const float scale = float_at(rt, block + 0x8u);
    const float x = float_at(rt, source);
    const float y = float_at(rt, source + 0x4u);
    const float z = float_at(rt, source + 0x8u);
    const float sum = psp_mul(scale, high + low);
    const float difference = psp_mul(high - low, scale);
    const float r0c0 = difference + x;
    const float r0c1 = sum + y;
    const float r0c3 = x - sum;
    const float r1c0 = difference + y;
    const float r1c2 = sum + x;
    const float r1c3 = y - difference;
    const float r2c1 = x - difference;
    const float r2c2 = y - sum;
    put_float(rt, local + 0x8u, r0c0);
    put_float(rt, local + 0xCu, r0c1);
    put_float(rt, local + 0x10u, z);
    put_float(rt, local + 0x14u, r0c3);
    put_float(rt, local + 0x18u, r1c0);
    put_float(rt, local + 0x1Cu, z);
    put_float(rt, local + 0x20u, r1c2);
    put_float(rt, local + 0x24u, r1c3);
    put_float(rt, local + 0x28u, z);
    put_float(rt, local + 0x2Cu, r2c1);
    put_float(rt, local + 0x30u, r2c2);
    put_float(rt, local + 0x34u, z);
    call_set(rt, ctx, 0x088F2F90u, {self, local + 0x8u, ctx.gpr[18] + 0x08C8A2A0u, produced, produced, 4u});
}
// 0x08909B60 (a0 = the grid, f12 / f13 / f14 = a point): the row and column come from (f12 - grid+0x18) * grid+0x28 and (f14 - grid+0x1C) *
// grid+0x2C, each scaled by the grid's +0x10 / +0x12 counts and truncated, then clamped inside those counts; the cell list at
// [grid+0x14 + 4 * (row + rows * column)] is walked and its node at +4 / +8 / +0xC nearest the point wins (v0, v1 = the node, v0 = 0 for none).
void func_08909B60(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const float x = ctx.fpr[12], y = ctx.fpr[13], z = ctx.fpr[14];
    const u32 rows = load16(self + 0x10u);
    const u32 columns = load16(self + 0x12u);
    const auto truncated = [](float value) { return static_cast<u32>(trunc_w_s(value)); };
    const auto multiply = [&](u32 left, u32 right) {
        const std::int64_t product = static_cast<std::int64_t>(static_cast<s32>(left)) * static_cast<s32>(right);
        ctx.lo = static_cast<u32>(product);
        ctx.hi = static_cast<u32>(static_cast<std::uint64_t>(product) >> 32);
    };
    u32 row = truncated(psp_mul(psp_mul(x - float_at(rt, self + 0x18u), static_cast<float>(static_cast<s32>(rows))), float_at(rt, self + 0x28u)));
    u32 column = truncated(psp_mul(psp_mul(z - float_at(rt, self + 0x1Cu), static_cast<float>(static_cast<s32>(columns))), float_at(rt, self + 0x2Cu)));
    if (static_cast<s32>(row) < 0) {
        row = 0u;
    } else {
        const u32 last = rows - 1u;
        row = static_cast<s32>(row) < static_cast<s32>(last) ? row : last;
    }
    u32 cell = 0u;
    if (static_cast<s32>(column) >= 0) {
        const u32 last = columns - 1u;
        const bool beyond = static_cast<s32>(last) < static_cast<s32>(column);
        multiply(rows, last);
        if (!beyond) multiply(rows, column);
        cell = ctx.lo;
    }
    u32 cursor = word(rt, word(rt, self + 0x14u) + 4u * (row + cell));
    u32 best = word(rt, cursor);
    u32 chosen = best;
    if (best != 0u) {
        ctx.gpr[1] = 0x7F7FFFFFu;
        float nearest = std::bit_cast<float>(ctx.gpr[1]);
        float left = float_at(rt, best + 4u);
        for (;;) {
            const float up = float_at(rt, best + 8u) - y;
            const float depth = float_at(rt, best + 0xCu) - z;
            left -= x;
            const float distance = psp_mul(left, left) + psp_mul(up, up) + psp_mul(depth, depth);
            cursor += 4u;
            if (distance < nearest) {
                nearest = distance;
                chosen = best;
            }
            best = word(rt, cursor);
            if (best == 0u) break;
            left = float_at(rt, best + 4u);
        }
    }
    ctx.gpr[3] = chosen;
    ctx.gpr[2] = chosen;
}
// 0x08938CB4 (a0 = the object, a1 = a key, a2 = a value): 0x08B344E0(object + 0x3C) runs, then 0x0893A414(object + 0x28, key, value) says
// whether the entry is already known (its word +0x2C then answers); 0x08938684(object, key) gives an index into the table at object->word +4
// and, inside its count, the record at +0x14 / +0xC (its word +4's low bit picks 0x08938940(object, object+0x24 + offset, value) or
// 0x08B79A88(value, value, record)) before 0x0893A4AC(object + 0x28, key, index, value) closes it; 0x08B3457C(object + 0x3C) always runs.
void func_08938CB4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x18u), G[22]); G[22] = G[4] + 0x3Cu; put(rt, frame.at(0x10u), G[20]); G[20] = G[6]; put(rt, frame.at(0xCu), G[19]); G[19] = G[4] + 0x28u; put(rt, frame.at(8u), G[18]); G[18] = G[5]; put(rt, frame.at(0u), G[16]); G[16] = G[4]; G[4] = G[22]; put(rt, frame.at(0x1Cu), G[31]); put(rt, frame.at(0x14u), G[21]); put(rt, frame.at(4u), G[17]); call_here(rt, ctx, 0x08B344E0u); G[4] = G[19]; G[5] = G[18]; G[6] = G[20]; call_here(rt, ctx, 0x0893A414u); G[4] = G[16]; G[5] = G[18]; if (G[2] != 0u) G[17] = word(rt, G[19] + 4u); else { G[17] = 0u; call_here(rt, ctx, 0x08938684u); G[7] = word(rt, G[16] + 4u); G[21] = G[2]; G[3] = G[2] << 3; G[2] = word(rt, G[7] + 8u); G[2] = G[21] < G[2] ? 1u : 0u; G[3] += G[7]; if (G[2] != 0u) { G[5] = word(rt, G[3] + 0x14u); G[2] = load16(G[7] + 4u); G[3] = word(rt, G[16] + 0x24u); G[4] = G[16]; G[2] &= 1u; G[3] += G[5]; G[6] = G[20]; G[5] = G[3]; G[17] = word(rt, G[7] + 0xCu); if (G[2] != 0u) call_here(rt, ctx, 0x08938940u); else { G[4] = G[20]; G[6] = G[17]; call_here(rt, ctx, 0x08B79A88u); } G[4] = G[19]; G[5] = G[18]; G[6] = G[21]; G[7] = G[20]; call_here(rt, ctx, 0x0893A4ACu); } } G[4] = G[22]; call_here(rt, ctx, 0x08B3457Cu); G[2] = G[17]; G[31] = word(rt, frame.at(0x1Cu)); G[22] = word(rt, frame.at(0x18u)); G[21] = word(rt, frame.at(0x14u)); G[20] = word(rt, frame.at(0x10u)); G[19] = word(rt, frame.at(0xCu)); G[18] = word(rt, frame.at(8u)); G[17] = word(rt, frame.at(4u)); G[16] = word(rt, frame.at(0u)); } } }
// 0x0895FE5C (a0 = the destination): the table at 0x08CDE508 fills the floats — its signed byte +0x1E0 (/100 -> +0x3A8), the difference of
// byte +0x1E1 and it (/100 -> +0x3AC), byte +0x1E2 (/100 -> +0x3B0), 1 / (0.2778 * (byte +0x167 or 50)) -> +0x3B4, bytes +0x161 / +0x162
// (/100 -> +0x3B8 / +0x3BC), and bytes +0x131 (pi/180 -> +0x3C8), +0x132 / +0x133 (0.01 -> +0x3C0 / +0x3C4).
void func_0895FE5C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 table = 0x08CDE508u;
    const auto as_float = [](u32 bits) { return static_cast<float>(static_cast<s32>(bits)); };
    ctx.fpr[2] = std::bit_cast<float>(0x42C80000u); // 100
    ctx.fpr[3] = std::bit_cast<float>(0x42480000u); // 50
    ctx.fpr[5] = std::bit_cast<float>(0x3C23D70Au); // 0.01
    ctx.fpr[0] = as_float(sext(load8(table + 0x1E0u), 8)) / ctx.fpr[2];
    put_float(rt, self + 0x3A8u, ctx.fpr[0]);
    const u32 first = sext(load8(table + 0x1E0u), 8);
    ctx.fpr[0] = as_float(load8(table + 0x1E1u) - first) / ctx.fpr[2];
    put_float(rt, self + 0x3ACu, ctx.fpr[0]);
    ctx.fpr[0] = as_float(load8(table + 0x1E2u)) / ctx.fpr[2];
    put_float(rt, self + 0x3B0u, ctx.fpr[0]);
    ctx.fpr[4] = ctx.fpr[2];
    if (load8(table + 0x167u) != 0u) ctx.fpr[3] = as_float(load8(table + 0x167u));
    ctx.fpr[1] = psp_mul(ctx.fpr[3], std::bit_cast<float>(0x3E8E38E4u));
    ctx.fpr[0] = std::bit_cast<float>(0x3F800000u) / ctx.fpr[1];
    put_float(rt, self + 0x3B4u, ctx.fpr[0]);
    ctx.fpr[2] = std::bit_cast<float>(0x3C8EFA35u); // pi / 180
    ctx.fpr[0] = as_float(load8(table + 0x161u)) / ctx.fpr[4];
    put_float(rt, self + 0x3B8u, ctx.fpr[0]);
    ctx.fpr[0] = as_float(load8(table + 0x162u)) / ctx.fpr[4];
    put_float(rt, self + 0x3BCu, ctx.fpr[0]);
    ctx.gpr[2] = load8(table + 0x131u);
    ctx.fpr[0] = psp_mul(as_float(ctx.gpr[2]), ctx.fpr[2]);
    put_float(rt, self + 0x3C8u, ctx.fpr[0]);
    ctx.fpr[0] = psp_mul(as_float(load8(table + 0x132u)), ctx.fpr[5]);
    put_float(rt, self + 0x3C0u, ctx.fpr[0]);
    ctx.fpr[0] = psp_mul(as_float(load8(table + 0x133u)), ctx.fpr[5]);
    put_float(rt, self + 0x3C4u, ctx.fpr[0]);
}
// 0x089785BC (a0 = the object, a1 = a bit index): clears that bit of the bit vector at the object's +0x74 (its words +0x74, its count +0x80,
// with +0x7C / +0x78 folding in), a negative index only acting on -1 (the last bit); v0 is the mask, the index below the count for an
// out-of-range one, or -1 for another negative index.
void func_089785BC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 index = ctx.gpr[5];
    const auto clear_bit = [&](u32 bit, u32 words, u32 biased) {
        const u32 sign = sra(bit, 31) >> 27;
        const u32 negative = static_cast<s32>(bit) < 0 ? 1u : 0u;
        u32 word_index = negative == 0u ? bit : biased;
        const u32 position = (bit + sign) & 0x1Fu;
        u32 slot = words + (sra(word_index, 5) << 2u);
        u32 low = position - sign;
        if (static_cast<s32>(low) < 0) {
            low += 0x20u;
            slot -= 4u;
        }
        const u32 mask = ~(1u << (low & 31u));
        put(rt, slot, word(rt, slot) & mask);
        return mask;
    };
    if (static_cast<s32>(index) >= 0) {
        const u32 base = word(rt, self + 0x78u);
        const u32 count = word(rt, self + 0x80u) + ((word(rt, self + 0x7Cu) - word(rt, self + 0x74u)) << 3u) - base;
        if (static_cast<s32>(index) < static_cast<s32>(count)) {
            const u32 bit = base + index;
            ctx.gpr[2] = clear_bit(bit, word(rt, self + 0x74u), bit + 0x1Fu);
        } else {
            ctx.gpr[2] = base + index;
        }
    } else {
        ctx.gpr[2] = 0xFFFFFFFFu;
        if (index == 0xFFFFFFFFu) {
            const u32 count = word(rt, self + 0x80u);
            ctx.gpr[2] = clear_bit(count - 1u, word(rt, self + 0x7Cu), count + 0x1Eu);
        }
    }
}
// 0x08983A18 (a0 = the object, a2 = the source): the source's word +0 is asked its virtual +0x3C into the object's +0xE0, then the source's
// +4 / +8 / +0xC / +0x10 objects are asked their virtual +0x54 into the float list at the object's +0xE4 (+0, +4, +8 and +0xC); an empty
// object calls 0x08A5BB7C(0x08CA383C) before its missing method.
void func_08983A18(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0u), G[16]); G[16] = word(rt, G[6]); put(rt, frame.at(8u), G[18]); G[18] = G[6]; put(rt, frame.at(4u), G[17]); G[17] = G[4]; put(rt, frame.at(0x10u), G[31]); put(rt, frame.at(0xCu), G[19]); auto member = [&](std::uint32_t slot) { if (G[16] == 0u) { G[4] = 0x08CA383Cu; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + slot); G[4] = G[16]; call_here(rt, ctx, G[2]); }; member(0x3Cu); put(rt, G[17] + 0xE0u, G[2]); for (std::uint32_t i = 1u; i <= 3u; ++i) { G[16] = word(rt, G[18] + 4u * i); G[19] = word(rt, G[17] + 0xE4u); member(0x54u); put_float(rt, G[19] + 4u * (i - 1u), ctx.fpr[0]); } G[16] = word(rt, G[18] + 0x10u); G[17] = word(rt, G[17] + 0xE4u); member(0x54u); put_float(rt, G[17] + 0xCu, ctx.fpr[0]); G[31] = word(rt, frame.at(0x10u)); G[19] = word(rt, frame.at(0xCu)); G[18] = word(rt, frame.at(8u)); G[17] = word(rt, frame.at(4u)); G[16] = word(rt, frame.at(0u)); } } }
// 0x089B6698 (a0 = the object): 0x089A2528(object) first, then the two tables 0x08CCAC10 / 0x08CCAE6C go to +0 / +0x38, +0x120..+0x128 are
// cleared, three text slots at +0x12C / +0x130 / +0x134 are emptied by 0x08A76AA0, the block at +0x138 / +0x148 / +0x168 gets its counts and
// bytes, 0x0896A9C4(object, 0, 0, sp+4, sp) sees 128 and 24 on the frame, and +0xE0 gains 0x20000 while +0x110 loses bit 0.
void func_089B6698(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x18u}, {17u, 0x14u}, {16u, 0x10u}});
    ctx.gpr[4] = self;
    call_here(rt, ctx, 0x089A2528u);
    put(rt, self + 0x0u, 0x08CCAC10u);
    put(rt, self + 0x38u, 0x08CCAE6Cu);
    const u32 list = self + 0x138u;
    put(rt, self + 0x120u, 0u);
    put(rt, self + 0x124u, 0u);
    put(rt, self + 0x128u, 0u);
    ctx.gpr[4] = self + 0x12Cu;
    call_here(rt, ctx, 0x08A76AA0u);
    ctx.gpr[4] = self + 0x130u;
    call_here(rt, ctx, 0x08A76AA0u);
    ctx.gpr[4] = self + 0x134u;
    call_here(rt, ctx, 0x08A76AA0u);
    const u32 one = 1u;
    put(rt, list + 8u, one);
    store8(list + 0xCu, one);
    put(rt, list + 4u, 0u);
    store8(list + 0xDu, 0u);
    put(rt, self + 0x138u, 0u);
    put(rt, self + 0x148u, 0u);
    put(rt, self + 0x14Cu, 0u);
    put(rt, self + 0x150u, 0u);
    put(rt, self + 0x168u, 0u);
    store8(self + 0x15Au, one);
    put(rt, self + 0x154u, 0u);
    store8(self + 0x158u, 0u);
    store8(self + 0x159u, 0u);
    put(rt, self + 0x15Cu, 0u);
    put(rt, self + 0x160u, 0u);
    put(rt, self + 0x164u, 0u);
    put(rt, self + 0x170u, 0u);
    put(rt, self + 0x16Cu, 0u);
    put(rt, self + 0x174u, 0u);
    put_float(rt, frame.at(4u), 128.0f);
    put_float(rt, frame.at(0u), 24.0f);
    call_set(rt, ctx, 0x0896A9C4u, {self, 0u, 0u, frame.at(4u), frame.at(0u)});
    ctx.gpr[2] = word(rt, self + 0x110u) & ~1u;
    put(rt, self + 0x110u, ctx.gpr[2]);
    put(rt, self + 0xE0u, word(rt, self + 0xE0u) | 0x20000u);
    store8(list + 0xCu, 0u);
}
// 0x08A4E084 (a0 = the object, a1 = a first value, a2 = a count): with a positive count the frame slot +0 holds a1, and while
// 0x08A4DF6C(frame, frame + 8) gives values the object's word +0x20 gets each at +0x70, the sizes add up, 0x08A4F5C0(previous) answers a
// word that frame +0xC / +0x20 take and frame +0x10 takes its low half, and 0x08A4F3CC(object->word+0x20, frame + 0xC, byte +0x24) runs
// (nonzero gives -1 at once); the object's +0x70 is cleared at the end and v0 is the sum.
void func_08A4E084(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4], first = ctx.gpr[5], count = ctx.gpr[6];
    GuestFrame frame(ctx, 0x50u);
    SavedRegisters saved(rt, ctx, frame,
                         {{19u, 0x3Cu}, {18u, 0x38u}, {31u, 0x4Cu}, {22u, 0x48u}, {21u, 0x44u}, {20u, 0x40u}, {17u, 0x34u}, {16u, 0x30u}});
    const u32 cursor = frame.at(0u);
    u32 total = 0u;
    if (static_cast<s32>(count) > 0) {
        put(rt, cursor, first);
        ctx.gpr[4] = cursor;
        ctx.gpr[5] = cursor + 4u;
        call_here(rt, ctx, 0x08A4DF6Cu);
        u32 current = ctx.gpr[2];
        total = word(rt, cursor + 4u);
        bool stopped = false;
        for (; current != 0u;) {
            ctx.gpr[5] = cursor + 8u;
            ctx.gpr[4] = cursor;
            call_here(rt, ctx, 0x08A4DF6Cu);
            const u32 next = ctx.gpr[2];
            const u32 holder = word(rt, self + 0x20u);
            const u32 size = word(rt, cursor + 8u);
            ctx.gpr[4] = current;
            put(rt, holder + 0x70u, next);
            total += size;
            current = next;
            const u32 owner = word(rt, self + 0x20u);
            call_here(rt, ctx, 0x08A4F5C0u);
            const u32 packed = ctx.gpr[2];
            ctx.gpr[7] = packed;
            store16(cursor + 0x24u, size);
            ctx.gpr[6] = load8(self + 0x24u);
            ctx.gpr[4] = owner;
            ctx.gpr[5] = cursor + 0xCu;
            put(rt, cursor + 0xCu, packed);
            store16(cursor + 0x10u, load16(cursor + 0x24u));
            put(rt, cursor + 0x20u, packed);
            call_here(rt, ctx, 0x08A4F3CCu);
            const bool stop = ctx.gpr[2] != 0u;
            const u32 following = word(rt, cursor + 8u);
            if (stop) {
                stopped = true;
                total = 0xFFFFFFFFu;
                break;
            }
            put(rt, cursor + 4u, following);
        }
        if (!stopped) {
            put(rt, word(rt, self + 0x20u) + 0x70u, 0u);
        }
    }
    ctx.gpr[2] = total;
}
// 0x08A818A0 (a0 = the destination holder, a1 = the source, a2 = the slot holder; v0 = a0): with a text at the slot holder's +0 the source's word +0x28
// decides: when it is clear the text is assigned to the source's +0x30 (0x08A5BAD8 unless it already lives there) and then given to the destination
// (0x08A76ABC). When it is set, the object at the source's +0x30 (a null one ends without a text) is asked its virtual +0x24 and 0x08A76F20(text, answer)
// says whether the text is taken as it is (same assignment) or 0x08A76F20's missing path runs: the object at the source's +0x30 again (a null one calls
// 0x08A5BB7C(0x08CB15A0)), its virtual +0x68(sp, object, holder) into the frame slot, and a non-empty slot is given to the destination (0x08A76ABC) and
// released (0x08A5B9EC); an empty one is just released. With no text at all (or none left) 0x08A76AA0(destination) runs.
void func_08A818A0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4], source = ctx.gpr[5], holder = ctx.gpr[6];
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{19u, 0x1Cu}, {18u, 0x18u}, {16u, 0x10u}, {31u, 0x20u}, {17u, 0x14u}});
    const u32 local = frame.at(0x0u);
    const u32 text = word(rt, holder);
    ctx.gpr[19] = self;
    ctx.gpr[18] = holder;
    ctx.gpr[17] = text;
    ctx.gpr[16] = source;
    bool empty = true;
    if (text != 0u) {
        bool assign = false;
        if (word(rt, source + 0x28u) == 0u) {
            const u32 slot = source + 0x30u;
            if (holder != slot) call_set(rt, ctx, 0x08A5BAD8u, {slot, text});
            assign = true;
        } else {
            const u32 object = word(rt, source + 0x30u);
            if (object != 0u) {
                const u32 table = word(rt, object);
                const u32 method = word(rt, table + 0x24u);
                ctx.gpr[2] = method;
                const u32 answer = call_set(rt, ctx, method, {object});
                if (call_set(rt, ctx, 0x08A76F20u, {text, answer}) != 0u) {
                    assign = true;
                } else {
                    const u32 next = word(rt, source + 0x30u);
                    ctx.gpr[16] = next;
                    if (next == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CB15A0u});
                    const u32 next_table = word(rt, next);
                    const u32 write = word(rt, next_table + 0x68u);
                    ctx.gpr[2] = next_table;
                    call_set(rt, ctx, write, {local, next, holder});
                    if (word(rt, local) != 0u) {
                        call_set(rt, ctx, 0x08A76ABCu, {self, local});
                        call_set(rt, ctx, 0x08A5B9ECu, {local});
                        empty = false;
                    } else {
                        call_set(rt, ctx, 0x08A5B9ECu, {local});
                    }
                }
            }
        }
        if (assign) {
            call_set(rt, ctx, 0x08A76ABCu, {self, holder});
            empty = false;
        }
    }
    if (empty) call_set(rt, ctx, 0x08A76AA0u, {self});
    ctx.gpr[2] = self;
}
// 0x08B33D3C (a0 = the object, a1 = start, a2 = size): the range start..start+size is rounded to 64-byte blocks — the partial head
// (0x08C7AAF0), the whole middle (0x08C7AAE8) and the partial tail — then 0x08B33AF4, 0x08B33ACC(object), 0x08C7A830(object, start, size) and
// 0x08B33A7C(object) run until the answer is not negative; a zero answer also asks 0x08B2DE00 and a busy one gives 0x80020321.
void func_08B33D3C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0u), G[16]); G[16] = (G[5] + 0x3Fu) & ~0x3Fu; G[2] = G[5] + G[6]; put(rt, frame.at(0xCu), G[19]); G[19] = G[5]; G[5] &= ~0x3Fu; put(rt, frame.at(0x10u), G[20]); G[3] = G[5] < G[16] ? 1u : 0u; G[20] = (G[2] + 0x3Fu) & ~0x3Fu; put(rt, frame.at(4u), G[17]); G[17] = G[2] & ~0x3Fu; put(rt, frame.at(0x14u), G[21]); G[21] = G[6]; put(rt, frame.at(8u), G[18]); G[18] = G[4]; put(rt, frame.at(0x18u), G[31]); if (G[3] != 0u) { G[4] = G[5]; G[5] = 0x40u; call_here(rt, ctx, 0x08C7AAF0u); } const bool middle = G[16] < G[17]; G[2] = G[17] < G[20] ? 1u : 0u; if (middle) { G[4] = G[16]; G[5] = G[17] - G[16]; call_here(rt, ctx, 0x08C7AAE8u); G[2] = G[17] < G[20] ? 1u : 0u; } G[4] = G[17]; if (G[2] != 0u) { G[5] = 0x40u; call_here(rt, ctx, 0x08C7AAF0u); } for (;;) { call_here(rt, ctx, 0x08B33AF4u); G[4] = G[18]; call_here(rt, ctx, 0x08B33ACCu); G[4] = G[18]; G[5] = G[19]; G[6] = G[21]; call_here(rt, ctx, 0x08C7A830u); G[4] = G[18]; G[17] = G[2]; call_here(rt, ctx, 0x08B33A7Cu); G[16] = G[2] != 0u ? 1u : 0u; if (G[16] == 0u) { call_here(rt, ctx, 0x08B2DE00u); const bool busy = G[2] != 0u; G[2] = 0x80020000u; if (busy) { G[17] = 0x80020321u; break; } } G[2] = G[17]; if (static_cast<std::int32_t>(G[17]) >= 0) break; if (G[16] == 0u) break; } G[2] = G[17]; G[31] = word(rt, frame.at(0x18u)); G[21] = word(rt, frame.at(0x14u)); G[20] = word(rt, frame.at(0x10u)); G[19] = word(rt, frame.at(0xCu)); G[18] = word(rt, frame.at(8u)); G[17] = word(rt, frame.at(4u)); G[16] = word(rt, frame.at(0u)); } } }
// 0x08B80324 (a0 = a byte, a1 = the stream): 0x08B796C4(a0) must have a word +0x38 (else a second 0x08B796C4 and 0x08B78430 on it); the byte
// (masked to 8 bits) goes into the stream at its +0 word, its +8 count drops by one, and when +0x14 equals the new position, or the stream
// is line-buffered and the byte is a newline, 0x08B7807C(stream) flushes it; a failing flush, or 0x08B804B0(stream) failing to prepare a
// writable buffer first, gives -1.
void func_08B80324(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 value = ctx.gpr[4], stream = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{17u, 0x4u}, {16u, 0x0u}, {31u, 0x8u}});
    call_here(rt, ctx, 0x08B796C4u);
    if (word(rt, ctx.gpr[2] + 0x38u) == 0u) {
        call_here(rt, ctx, 0x08B796C4u);
        ctx.gpr[4] = ctx.gpr[2];
        call_here(rt, ctx, 0x08B78430u);
    }
    const u32 byte = value & 0xFFu;
    put(rt, stream + 8u, word(rt, stream + 0x18u));
    const u32 flags = load16(stream + 0xCu);
    u32 used = word(rt, stream + 0x10u);
    if ((flags & 8u) == 0u || used == 0u) {
        ctx.gpr[4] = stream;
        call_here(rt, ctx, 0x08B804B0u);
        if (ctx.gpr[2] != 0u) {
            ctx.gpr[2] = 0xFFFFFFFFu;
            return;
        }
        used = word(rt, stream + 0x10u);
    }
    u32 position = word(rt, stream);
    const u32 pending = position - used;
    u32 index = pending + 1u;
    if (static_cast<s32>(pending) >= static_cast<s32>(word(rt, stream + 0x14u))) {
        ctx.gpr[4] = stream;
        call_here(rt, ctx, 0x08B7807Cu);
        index = 1u;
        if (ctx.gpr[2] != 0u) {
            ctx.gpr[2] = 0xFFFFFFFFu;
            return;
        }
        position = word(rt, stream);
    }
    put(rt, stream + 8u, word(rt, stream + 8u) - 1u);
    store8(position, byte);
    put(rt, stream, position + 1u);
    if (word(rt, stream + 0x14u) != index && ((load16(stream + 0xCu) & 1u) == 0u || byte != 0x0Au)) {
        ctx.gpr[2] = byte;
        return;
    }
    ctx.gpr[4] = stream;
    call_here(rt, ctx, 0x08B7807Cu);
    ctx.gpr[2] = ctx.gpr[2] != 0u ? 0xFFFFFFFFu : byte;
}
// 0x08BBFE68 (a1 = the list): 0x08B5C094(list), then every node reached from list + 0x18 (its +4 next) gets an entry at frame +4 and is
// described by 0x08BBD1B8(list + 0x10, frame + 4) into frame +8 / +0x20, after which its virtual +4 runs; the reference at list + 0x10 loses
// a count and its virtual +0xC on the last one, the buffer at list + 8 is released through 0x08B60804 / 0x08B93554 unless it is the
// 0x08D75298 sentinel, and 0x08B35254(list) ends it with the word at list as the answer.
void func_08BBFE68(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x50u); const std::uint32_t entry = frame.at(4u); put(rt, frame.at(0x3Cu), G[19]); G[4] = G[5]; G[19] = G[5]; put(rt, frame.at(0x38u), G[18]); G[18] = G[19] + 8u; put(rt, frame.at(0x34u), G[17]); put(rt, frame.at(0x44u), G[31]); put(rt, frame.at(0x40u), G[20]); put(rt, frame.at(0x30u), G[16]); G[20] = word(rt, G[5]); call_here(rt, ctx, 0x08B5C094u); G[17] = word(rt, G[19] + 0x18u); G[2] = 0u; for (;;) { G[4] = G[18] + 0x10u; G[5] = entry; if (G[17] == 0u) break; G[16] = word(rt, G[17] + 4u); put(rt, entry, G[17]); put(rt, entry + 4u, G[2]); call_here(rt, ctx, 0x08BBD1B8u); put(rt, entry + 8u, G[2]); put(rt, entry + 0xCu, G[3]); put(rt, frame.at(0x20u), G[2]); put(rt, frame.at(0x24u), G[3]); G[2] = word(rt, G[17]); G[3] = word(rt, G[2] + 4u); G[4] = G[17]; call_here(rt, ctx, G[3]); G[2] = G[17]; G[17] = G[16]; } G[4] = word(rt, G[18] + 8u); G[3] = G[4] + 8u; if (G[4] != 0u) { G[5] = word(rt, G[3]); put(rt, G[3], G[5] - 1u); G[2] = 1u; if (G[5] == G[2]) { G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0xCu); call_here(rt, ctx, G[2]); } } G[4] = word(rt, G[18]); G[2] = 0x08D75298u; G[16] = G[4] - 0xCu; G[4] -= 4u; if (G[16] != G[2]) { G[5] = 0xFFFFFFFFu; call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; if (static_cast<std::int32_t>(G[2]) <= 0) { G[5] = frame.at(0u); call_here(rt, ctx, 0x08B93554u); } } G[4] = G[19]; call_here(rt, ctx, 0x08B35254u); G[2] = G[20]; G[31] = word(rt, frame.at(0x44u)); G[20] = word(rt, frame.at(0x40u)); G[19] = word(rt, frame.at(0x3Cu)); G[18] = word(rt, frame.at(0x38u)); G[17] = word(rt, frame.at(0x34u)); G[16] = word(rt, frame.at(0x30u)); } } }
// 0x0883EC3C (a0 = the destination, a1 = a count, a2 = the source): with a positive count, 0x0883B848(source) and the virtual +0x3C of
// source+4 / source+8 feed 0x0883A3DC(first, second, first virtual, second virtual), whose answer and 0x0883A2F4(frame) go to
// 0x08838E68(destination->word, ?, answer...), and a nonzero one is assigned to the destination (0x08A5BAD8 unless it is its own
// frame) before 0x08A5B9EC(frame); an empty source+4 / +8 or frame calls 0x08A5BB7C.
void func_0883EC3C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 target = ctx.gpr[4], count = ctx.gpr[5], source = ctx.gpr[6];
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame,
                         {{21u, 0x24u}, {17u, 0x14u}, {31u, 0x28u}, {20u, 0x20u}, {19u, 0x1Cu}, {18u, 0x18u}, {16u, 0x10u}});
    const u32 value = frame.at(0u);
    if (static_cast<s32>(count) > 0) {
        const auto member = [&](u32 at) {
            const u32 object = word(rt, at);
            if (object == 0u) {
                ctx.gpr[4] = 0x08C9BD48u;
                call_here(rt, ctx, 0x08A5BB7Cu);
            }
            const u32 table = word(rt, object);
            const u32 method = word(rt, table + 0x3Cu);
            ctx.gpr[4] = object;
            call_here(rt, ctx, method);
        };
        ctx.gpr[4] = source;
        call_here(rt, ctx, 0x0883B848u);
        const u32 first = ctx.gpr[2], second = ctx.gpr[3];
        member(source + 4u);
        const u32 fourth = ctx.gpr[2];
        member(source + 8u);
        ctx.gpr[4] = first;
        ctx.gpr[5] = second;
        ctx.gpr[6] = fourth;
        ctx.gpr[7] = ctx.gpr[2];
        call_here(rt, ctx, 0x0883A3DCu);
        const u32 left = ctx.gpr[2], right = ctx.gpr[3];
        ctx.gpr[4] = value;
        call_here(rt, ctx, 0x0883A2F4u);
        const u32 object = word(rt, value);
        if (object == 0u) {
            ctx.gpr[4] = 0x08C9C4C8u;
            call_here(rt, ctx, 0x08A5BB7Cu);
        }
        ctx.gpr[4] = object;
        ctx.gpr[6] = left;
        ctx.gpr[7] = right;
        call_here(rt, ctx, 0x08838E68u);
        if (ctx.gpr[2] != 0u) {
            const u32 taken = word(rt, value);
            if (target != value) {
                ctx.gpr[4] = target;
                ctx.gpr[5] = taken;
                call_here(rt, ctx, 0x08A5BAD8u);
            }
        }
        ctx.gpr[4] = value;
        call_here(rt, ctx, 0x08A5B9ECu);
    }
}
// 0x0885CA48 (a0 = the object, a1 = an index): the record at the object's word + 0x188 * index has a list at +0x1C (all -1 means nothing
// to do); twice over 0x0885D56C(record, i) gives values that 0x08860FF8(object + 4, list, kept, value) takes while kept counts them, and
// when fewer than two were kept the same run of 0x0885DA7C(record, i) / 0x08860FF8 / 0x0885D8CC(record, kept, i) runs; v0 is the last
// count test or call result.
void func_0885CA48(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x14u), G[21]); G[3] = G[5] << 6; G[5] <<= 3; put(rt, frame.at(0xCu), G[19]); G[3] -= G[5]; G[21] = G[4]; put(rt, frame.at(0x1Cu), G[31]); G[2] = G[3] << 3; G[2] -= G[3]; put(rt, frame.at(0x18u), G[22]); put(rt, frame.at(0x10u), G[20]); put(rt, frame.at(8u), G[18]); put(rt, frame.at(4u), G[17]); put(rt, frame.at(0u), G[16]); G[6] = word(rt, G[4]); G[4] = word(rt, G[6]); G[19] = G[4] + G[2]; G[20] = word(rt, G[19] + 0x1Cu); G[2] = 0xFFFFFFFFu; G[17] = 0u; if (G[20] != G[2]) { G[16] = 0u; G[22] = 2u; G[5] = G[16]; do { G[4] = G[19]; call_here(rt, ctx, 0x0885D56Cu); G[16] += 1u; G[18] = G[17] + 1u; G[6] = G[17]; G[7] = G[2]; G[5] = G[20]; if (G[2] != 0u) { G[4] = word(rt, G[21] + 4u); G[17] = G[18]; call_here(rt, ctx, 0x08860FF8u); } G[5] = G[16]; } while (G[16] != G[22]); G[2] = static_cast<std::int32_t>(G[17]) < 2 ? 1u : 0u; if (G[2] != 0u) { G[16] = 0u; G[18] = 2u; G[5] = G[16]; do { G[4] = G[19]; call_here(rt, ctx, 0x0885DA7Cu); G[7] = G[2]; G[6] = G[17]; G[5] = G[20]; if (G[2] != 0u) { G[4] = word(rt, G[21] + 4u); call_here(rt, ctx, 0x08860FF8u); G[5] = G[17]; G[4] = G[19]; G[6] = G[16]; G[17] += 1u; call_here(rt, ctx, 0x0885D8CCu); } G[16] += 1u; G[5] = G[16]; } while (G[16] != G[18]); } } G[31] = word(rt, frame.at(0x1Cu)); G[22] = word(rt, frame.at(0x18u)); G[21] = word(rt, frame.at(0x14u)); G[20] = word(rt, frame.at(0x10u)); G[19] = word(rt, frame.at(0xCu)); G[18] = word(rt, frame.at(8u)); G[17] = word(rt, frame.at(4u)); G[16] = word(rt, frame.at(0u)); } } }
// 0x08890E8C (a0 = the object, a1 = the owner, a2 = a mode byte): 0x08890CC8 runs first, then 0x0888F548(object) gives the record — its
// +0x64 takes the mode byte, its +0xE0 the owner's word +0x38 (all byte-swapped) — 0x08B2DEE4's two words go swapped to +0x18 / +0x1C, and
// four times 0x088DF13C(owner, i) gives words +0x70 / +0x7C (swapped to the list at +0x78...) with 0x088DA1C8(owner, i)'s half at +0x70...;
// the owner's word +0x628 (when the mode is set) goes semi-swapped to +0x6C, zero otherwise.
void func_08890E8C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x20u); auto wsbw = [](std::uint32_t v) { return __builtin_bswap32(v); }; auto wsbh = [](std::uint32_t v) { return ((v & 0x00FF00FFu) << 8) | ((v >> 8) & 0x00FF00FFu); }; put(rt, frame.at(0u), G[16]); G[16] = G[4]; put(rt, frame.at(0x1Cu), G[31]); put(rt, frame.at(0x18u), G[22]); G[22] = G[6] & 0xFFu; put(rt, frame.at(0x14u), G[21]); G[21] = 4u; put(rt, frame.at(0x10u), G[20]); G[20] = G[5]; put(rt, frame.at(0xCu), G[19]); put(rt, frame.at(8u), G[18]); G[18] = 0u; put(rt, frame.at(4u), G[17]); call_here(rt, ctx, 0x08890CC8u); G[4] = G[16]; call_here(rt, ctx, 0x0888F548u); G[19] = G[2]; G[2] = wsbw(G[22]); put(rt, G[19] + 0x64u, G[2]); G[17] = G[19] + 0x70u; G[16] = G[19] + 0x88u; G[2] = wsbw(word(rt, G[20] + 0x38u)); put(rt, G[19] + 0xE0u, G[2]); call_here(rt, ctx, 0x08B2DEE4u); G[4] = wsbw(G[3]); G[2] = wsbw(G[2]); put(rt, G[19] + 0x18u, G[4]); put(rt, G[19] + 0x1Cu, G[2]); do { G[5] = G[18]; G[4] = G[20]; call_here(rt, ctx, 0x088DF13Cu); G[3] = word(rt, G[2] + 0x70u); G[5] = G[18]; G[4] = G[20]; G[3] = wsbw(G[3]); put(rt, G[16] - 0x10u, G[3]); G[18] += 1u; G[3] = wsbw(word(rt, G[2] + 0x7Cu)); put(rt, G[16], G[3]); call_here(rt, ctx, 0x088DA1C8u); G[2] = wsbh(G[2]); store16(G[17], G[2]); G[16] += 4u; G[17] += 2u; } while (G[18] != G[21]); G[4] = word(rt, G[20] + 0x628u); G[2] = 0u; if (G[22] != 0u && G[4] != 0u) call_here(rt, ctx, 0x088CEF68u); G[2] = wsbw(G[2]); put(rt, G[19] + 0x6Cu, G[2]); G[31] = word(rt, frame.at(0x1Cu)); G[22] = word(rt, frame.at(0x18u)); G[21] = word(rt, frame.at(0x14u)); G[20] = word(rt, frame.at(0x10u)); G[19] = word(rt, frame.at(0xCu)); G[18] = word(rt, frame.at(8u)); G[17] = word(rt, frame.at(4u)); G[16] = word(rt, frame.at(0u)); } } }
// 0x08918D88 (a1 = the destination, a2 = the source): the flags word at the destination's +0x9C is rebuilt — 0x4000 when the source's
// +0x10 float is positive, 0x2000 for +0xC, 0x1000 for +0x24, and 0x100 / 0x200 / 0x400 for the source word's 0x2000 / 0x4000 / 0x8000 —
// then +0x80 takes trunc(+0x1C * [0x08C8A884]) (eight times that when +0x1C is below one), and +0xB4 / +0xB8 / +0x94 take the source's
// +0x18 / +0x14 / +0x20 floats.
void func_08918D88(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 destination = ctx.gpr[5], source = ctx.gpr[6];
    const auto truncated = [](float value) { return std::bit_cast<float>(static_cast<u32>(trunc_w_s(value))); };
    const auto set = [&](u32 bit) { put(rt, destination + 0x9Cu, word(rt, destination + 0x9Cu) | bit); };
    put(rt, destination + 0x9Cu, 0u);
    ctx.fpr[1] = 0.0f;
    ctx.fpr[0] = float_at(rt, source + 0x10u);
    if (ctx.fpr[1] < ctx.fpr[0]) put(rt, destination + 0x9Cu, 0x4000u);
    ctx.fpr[0] = float_at(rt, source + 0xCu);
    if (ctx.fpr[1] < ctx.fpr[0]) set(0x2000u);
    ctx.fpr[0] = float_at(rt, source + 0x24u);
    if (ctx.fpr[1] < ctx.fpr[0]) set(0x1000u);
    static constexpr u32 tests[3][2] = {{0x2000u, 0x100u}, {0x4000u, 0x200u}, {0x8000u, 0x400u}};
    for (const auto &test : tests) {
        if ((word(rt, source) & test[0]) != 0u) set(test[1]);
    }
    ctx.fpr[3] = float_at(rt, 0x08C8A884u);
    ctx.fpr[0] = psp_mul(float_at(rt, source + 0x1Cu), ctx.fpr[3]);
    put_float(rt, destination + 0x80u, truncated(ctx.fpr[0]));
    ctx.gpr[2] = 0x08C90000u;
    ctx.fpr[0] = std::bit_cast<float>(0x3F800000u);
    ctx.fpr[2] = float_at(rt, source + 0x1Cu);
    if (ctx.fpr[2] < ctx.fpr[0]) {
        ctx.fpr[0] = psp_mul(ctx.fpr[3], std::bit_cast<float>(0x41000000u));
        put_float(rt, destination + 0x80u, truncated(ctx.fpr[0]));
    }
    put_float(rt, destination + 0xB4u, float_at(rt, source + 0x18u));
    put_float(rt, destination + 0xB8u, float_at(rt, source + 0x14u));
    put_float(rt, destination + 0x94u, float_at(rt, source + 0x20u));
}
// 0x089B3DC0 (a0 = the destination, a2 = a count, a3 = the source holder): with a positive count 0x089B3840(frame + 0x10) gives an owned
// object, the object at the source's word asks its virtual +0xC into frame + 0xC, 0x089B3A9C(owned, frame + 0xC) answers, the buffer at
// frame + 0xC is released through 0x08B60804 / 0x08B8542C unless it is the 0x08D74FD0 sentinel, and 0x089A32B4(frame + 8, answer) goes to
// the destination through 0x08A5BAD8 unless it lives there; both frames are released by 0x08A5B9EC.
void func_089B3DC0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 target = ctx.gpr[4], count = ctx.gpr[6], source = ctx.gpr[7];
    GuestFrame frame(ctx, 0x40u);
    SavedRegisters saved(rt, ctx, frame, {{19u, 0x2Cu}, {16u, 0x20u}, {31u, 0x34u}, {20u, 0x30u}, {18u, 0x28u}, {17u, 0x24u}});
    if (static_cast<s32>(count) > 0) {
        const u32 first = frame.at(0x10u);
        const u32 second = frame.at(0xCu);
        const u32 third = frame.at(8u);
        ctx.gpr[4] = first;
        call_here(rt, ctx, 0x089B3840u);
        const u32 owned = word(rt, first);
        if (owned == 0u) {
            ctx.gpr[4] = 0x08CA567Cu;
            call_here(rt, ctx, 0x08A5BB7Cu);
        }
        const u32 object = word(rt, source);
        if (object == 0u) {
            ctx.gpr[4] = 0x08CA5650u;
            call_here(rt, ctx, 0x08A5BB7Cu);
        }
        const u32 table = word(rt, object);
        const u32 method = word(rt, table + 0xCu);
        ctx.gpr[4] = second;
        ctx.gpr[5] = object;
        call_here(rt, ctx, method);
        ctx.gpr[4] = owned;
        ctx.gpr[5] = second;
        call_here(rt, ctx, 0x089B3A9Cu);
        const u32 answer = ctx.gpr[2];
        const u32 storage = word(rt, second);
        if (storage - 0xCu != 0x08D74FD0u) {
            ctx.gpr[4] = storage - 4u;
            ctx.gpr[5] = 0xFFFFFFFFu;
            call_here(rt, ctx, 0x08B60804u);
            if (static_cast<s32>(ctx.gpr[2]) <= 0) {
                ctx.gpr[4] = storage - 0xCu;
                ctx.gpr[5] = frame.at(0u);
                call_here(rt, ctx, 0x08B8542Cu);
            }
        }
        ctx.gpr[4] = third;
        ctx.gpr[5] = frame.at(4u);
        put(rt, frame.at(4u), answer);
        call_here(rt, ctx, 0x089A32B4u);
        const u32 taken = word(rt, third);
        if (target != third) {
            ctx.gpr[4] = target;
            ctx.gpr[5] = taken;
            call_here(rt, ctx, 0x08A5BAD8u);
        }
        ctx.gpr[4] = third;
        call_here(rt, ctx, 0x08A5B9ECu);
        ctx.gpr[4] = first;
        call_here(rt, ctx, 0x08A5B9ECu);
    }
}

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_256
} // namespace gt::game

#define HOT256(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_256::name, gt::ReturnKind::kind)
HOT256(0x0886C638u, func_0886C638, Word);
HOT256(0x0889B394u, func_0889B394, Word);
HOT256(0x088EB530u, func_088EB530, Word);
HOT256(0x088F3140u, func_088F3140, Word);
HOT256(0x08909B60u, func_08909B60, Word);
// HOT256(0x08938CB4u, func_08938CB4, Word);  // no comparable synthetic case yet
HOT256(0x0895FE5Cu, func_0895FE5C, Word);
HOT256(0x089785BCu, func_089785BC, Word);
// HOT256(0x08983A18u, func_08983A18, Word);  // no comparable synthetic case yet
HOT256(0x089B6698u, func_089B6698, Word);
HOT256(0x08A4E084u, func_08A4E084, Word);
HOT256(0x08A818A0u, func_08A818A0, Word);
// HOT256(0x08B33D3Cu, func_08B33D3C, Word);  // no comparable synthetic case yet
HOT256(0x08B80324u, func_08B80324, Word);
HOT256(0x08BBFE68u, func_08BBFE68, Word);
HOT256(0x0883EC3Cu, func_0883EC3C, Word);
// HOT256(0x0885CA48u, func_0885CA48, Word);  // no comparable synthetic case yet
// HOT256(0x08890E8Cu, func_08890E8C, Word);  // no comparable synthetic case yet
HOT256(0x08918D88u, func_08918D88, Word);
HOT256(0x089B3DC0u, func_089B3DC0, Word);
