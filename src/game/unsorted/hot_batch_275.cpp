// Hot batch 275: sixty-three- and sixty-four-instruction functions no route reaches, written by hand from
// `tools.disasm` and verified by synthetic cases (element copies with nested vectors, a vector erase over 48-byte
// records, a lock-guarded counter, a stream reset, a header-checked block copy and per-entry pair setup).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>
#include <utility>

namespace gt::game {
namespace hot_batch_275 {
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

void func_08C10EE8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x30u); auto &F = ctx.fpr; put(rt, frame.at(0x18u), G[22]); G[7] = G[4]; G[22] = G[5]; put(rt, frame.at(0u), G[16]); G[16] = G[6]; put(rt, frame.at(0x20u), G[31]); put(rt, frame.at(0x1Cu), G[23]); put(rt, frame.at(0x14u), G[21]); put(rt, frame.at(0x10u), G[20]); put(rt, frame.at(0xCu), G[19]); put(rt, frame.at(8u), G[18]); put(rt, frame.at(4u), G[17]); if (G[4] != G[5]) { G[2] = 0x08CD0000u; G[23] = 0x08CCFF88u; G[21] = G[4]; do { G[18] = G[16] + 0x20u; G[17] = G[7] + 0x20u; G[4] = G[18]; G[5] = G[17]; G[20] = G[7] + 0x40u; G[19] = G[16] + 0x40u; if (G[16] != 0u) { G[2] = word(rt, G[7] + 4u); G[3] = word(rt, G[7] + 8u); F[0] = float_at(rt, G[7] + 0xCu); F[1] = float_at(rt, G[7] + 0x10u); F[2] = float_at(rt, G[7] + 0x14u); F[3] = float_at(rt, G[7] + 0x18u); F[4] = float_at(rt, G[7] + 0x1Cu); put(rt, G[16] + 4u, G[2]); put(rt, G[16] + 8u, G[3]); put_float(rt, G[16] + 0xCu, F[0]); put_float(rt, G[16] + 0x10u, F[1]); put_float(rt, G[16] + 0x14u, F[2]); put_float(rt, G[16] + 0x18u, F[3]); put_float(rt, G[16] + 0x1Cu, F[4]); put(rt, G[16], G[23]); call_here(rt, ctx, 0x0896418Cu); G[4] = G[19]; G[2] = word(rt, G[17] + 0x10u); G[5] = G[20]; put(rt, G[18] + 0x10u, G[2]); call_here(rt, ctx, 0x0896418Cu); G[2] = word(rt, G[20] + 0x10u); put(rt, G[19] + 0x10u, G[2]); } G[7] = G[21] + 0x60u; G[21] = G[7]; G[16] += 0x60u; } while (G[7] != G[22]); } G[2] = G[16]; G[23] = word(rt, frame.at(0x1Cu)); G[22] = word(rt, frame.at(0x18u)); G[21] = word(rt, frame.at(0x14u)); G[20] = word(rt, frame.at(0x10u)); G[19] = word(rt, frame.at(0xCu)); G[18] = word(rt, frame.at(8u)); G[17] = word(rt, frame.at(4u)); G[16] = word(rt, frame.at(0u)); } } }
// 0x08B34890 (a0 = the object, a1 = a flag byte): keys the object's count by 0x08B2E6DC(object). The first call stores the key (+0x18)
// and the count 1 (+0x20); a repeat of the same key counts up. Answers 1 when the key was new or repeated, else 0. With the flag set it
// also asks 0x08B2E0B0 for an extra value, which is stored at +0x1C when +0x24 is negative (with the old count stored at +0x24), and goes
// to 0x08B2E0A4 when the key did not match.
void func_08B34890(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{21u, 0x14u}, {18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}, {31u, 0x18u}, {20u, 0x10u}, {19u, 0xCu}});
    const u32 object = ctx.gpr[4];
    const bool flag = (ctx.gpr[5] & 0xFFu) != 0u;
    u32 extra = 0xFFFFFFFFu;
    call_here(rt, ctx, 0x08B2E6DCu);
    const u32 key = ctx.gpr[2];
    if (flag) {
        call_here(rt, ctx, 0x08B2E0B0u);
        extra = ctx.gpr[2];
    }
    call_here(rt, ctx, 0x08C7A888u);
    ctx.gpr[4] = ctx.gpr[2];
    const u32 count = word(rt, object + 0x20u);
    bool matched = false;
    u32 answer = 0u;
    if (count == 0u) {
        put(rt, object + 0x18u, key);
        put(rt, object + 0x20u, 1u);
        matched = true;
        answer = 1u;
    } else if (key == word(rt, object + 0x18u)) {
        put(rt, object + 0x20u, count + 1u);
        matched = true;
        answer = 1u;
    }
    if (flag && matched && static_cast<s32>(word(rt, object + 0x24u)) < 0) {
        put(rt, object + 0x24u, count);
        put(rt, object + 0x1Cu, extra);
    }
    call_here(rt, ctx, 0x08C7A8A8u);
    if (flag && !matched) {
        ctx.gpr[4] = extra;
        call_here(rt, ctx, 0x08B2E0A4u);
    }
    ctx.gpr[2] = answer;
}
void func_08BE5A78(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x20u); auto &F = ctx.fpr; put(rt, frame.at(0x18u), G[18]); G[2] = 0xAAAAAAABu; put(rt, frame.at(0x14u), G[17]); G[18] = G[6]; G[17] = G[4]; put(rt, frame.at(0x10u), G[16]); G[16] = G[5]; G[5] = G[4] + 4u; put(rt, frame.at(0x1Cu), G[31]); G[3] = word(rt, G[4] + 4u); G[3] -= G[6]; G[3] = sra(G[3], 4); const std::int64_t p = static_cast<std::int64_t>(static_cast<std::int32_t>(G[3])) * static_cast<std::int64_t>(static_cast<std::int32_t>(G[2])); ctx.lo = static_cast<std::uint32_t>(p); ctx.hi = static_cast<std::uint32_t>(static_cast<std::uint64_t>(p) >> 32); G[9] = ctx.lo; G[4] = G[16]; if (static_cast<std::int32_t>(G[9]) > 0) { G[8] = 0u; G[7] = G[16] + 0x2Cu; G[6] += 0x2Cu; do { F[0] = float_at(rt, G[6] - 0x20u); F[1] = float_at(rt, G[6] - 0x1Cu); G[2] = word(rt, G[6] - 0x28u); G[3] = word(rt, G[6] - 0x24u); F[2] = float_at(rt, G[6] - 0x18u); F[3] = float_at(rt, G[6] - 0x14u); F[4] = float_at(rt, G[6] - 0x10u); put(rt, G[7] - 0x28u, G[2]); G[8] += 1u; G[4] += 0x30u; put(rt, G[7] - 0x24u, G[3]); put_float(rt, G[7] - 0x20u, F[0]); put_float(rt, G[7] - 0x1Cu, F[1]); put_float(rt, G[7] - 0x18u, F[2]); put_float(rt, G[7] - 0x14u, F[3]); put_float(rt, G[7] - 0x10u, F[4]); F[0] = float_at(rt, G[6] - 0xCu); put_float(rt, G[7] - 0xCu, F[0]); F[1] = float_at(rt, G[6] - 8u); put_float(rt, G[7] - 8u, F[1]); F[0] = float_at(rt, G[6] - 4u); put_float(rt, G[7] - 4u, F[0]); F[1] = float_at(rt, G[6]); G[6] += 0x30u; put_float(rt, G[7], F[1]); G[7] += 0x30u; } while (G[9] != G[8]); } G[5] = word(rt, G[5]); G[6] = frame.at(0u); call_here(rt, ctx, 0x08BE58F0u); G[3] = word(rt, G[17] + 4u); G[2] = (G[18] - G[16]) & ~0xFu; G[3] -= G[2]; put(rt, G[17] + 4u, G[3]); G[2] = G[16]; G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); } } }
// 0x08C78130 (a0 = the object): when 0x08B61534(object + 0x24) is set, fills the object's block at +0x24 from 0x08C76B7C / 0x08C76AFC
// and copies its words (+0x30..+0x44, +0x78) into +0x4..+0x74, then answers the object when 0x08B61674(object + 0x24) is set and 0x08C76B7C
// answered non-zero; otherwise 0.
void func_08C78130(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}});
    const u32 object = ctx.gpr[4];
    const u32 block = object + 0x24u;
    ctx.gpr[4] = block;
    call_here(rt, ctx, 0x08B61534u);
    u32 result = 0u;
    if (ctx.gpr[2] != 0u) {
        ctx.gpr[4] = object;
        call_here(rt, ctx, 0x08C76B7Cu);
        const bool first_zero = ctx.gpr[2] == 0u;
        ctx.gpr[4] = object;
        put(rt, object + 0x2Cu, 0u);
        store8(object + 0x8Cu, 0u);
        call_here(rt, ctx, 0x08C76AFCu);
        ctx.gpr[4] = block;
        const u32 head = word(rt, object + 0x78u);
        const u32 values[6] = {word(rt, object + 0x30u), word(rt, object + 0x34u), word(rt, object + 0x38u),
                               word(rt, object + 0x3Cu), word(rt, object + 0x40u), word(rt, object + 0x44u)};
        put(rt, object + 0xCu, head);
        for (unsigned i = 0; i < 6; ++i) put(rt, object + 0x60u + 4u * i, values[i]);
        store8(object + 0x81u, 0u);
        store8(object + 0x82u, 0u);
        put(rt, object + 4u, head);
        put(rt, object + 8u, head);
        put(rt, object + 0x14u, 0u);
        put(rt, object + 0x10u, 0u);
        put(rt, object + 0x18u, 0u);
        for (unsigned i = 0; i < 6; ++i) put(rt, object + 0x48u + 4u * i, values[i]);
        call_here(rt, ctx, 0x08B61674u);
        result = (ctx.gpr[2] != 0u && !first_zero) ? object : 0u;
    }
    ctx.gpr[2] = result;
}
void func_0885D110(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x18u), G[22]); G[22] = G[4]; put(rt, frame.at(0x20u), G[31]); put(rt, frame.at(0x1Cu), G[23]); put(rt, frame.at(0x14u), G[21]); put(rt, frame.at(0x10u), G[20]); put(rt, frame.at(0xCu), G[19]); put(rt, frame.at(8u), G[18]); put(rt, frame.at(4u), G[17]); put(rt, frame.at(0u), G[16]); G[4] = word(rt, G[4]); G[2] = word(rt, G[4] + 4u); if (static_cast<std::int32_t>(G[2]) > 0) { G[21] = 0u; G[20] = 0u; G[23] = 0xFFFFFFFFu; do { G[2] = word(rt, G[4]); G[17] = G[2] + G[20]; G[3] = load8(G[17] + 0x16u); bool go = false; if (G[3] != 0u) { G[18] = word(rt, G[17] + 0x1Cu); go = G[18] != G[23]; } if (go) { G[16] = word(rt, G[22] + 4u); G[4] = G[17]; call_here(rt, ctx, 0x0885D54Cu); G[6] = G[2]; G[4] = G[16]; G[5] = G[18]; G[19] = 0u; call_here(rt, ctx, 0x0885EC80u); G[16] = 2u; G[5] = G[19]; do { G[4] = G[17]; call_here(rt, ctx, 0x0885D56Cu); G[7] = G[2]; G[6] = G[19]; G[5] = G[18]; G[19] += 1u; if (G[2] != 0u) { G[4] = word(rt, G[22] + 4u); call_here(rt, ctx, 0x0885ED58u); } G[5] = G[19]; } while (G[19] != G[16]); G[4] = word(rt, G[22]); } G[2] = word(rt, G[4] + 4u); G[21] += 1u; G[2] = static_cast<std::int32_t>(G[21]) < static_cast<std::int32_t>(G[2]) ? 1u : 0u; G[20] += 0x188u; } while (G[2] != 0u); } G[23] = word(rt, frame.at(0x1Cu)); G[22] = word(rt, frame.at(0x18u)); G[21] = word(rt, frame.at(0x14u)); G[20] = word(rt, frame.at(0x10u)); G[19] = word(rt, frame.at(0xCu)); G[18] = word(rt, frame.at(8u)); G[17] = word(rt, frame.at(4u)); G[16] = word(rt, frame.at(0u)); } } }
void func_088D30B0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x10u); put(rt, frame.at(8u), G[18]); put(rt, frame.at(4u), G[17]); put(rt, frame.at(0u), G[16]); G[16] = G[4]; put(rt, frame.at(0xCu), G[31]); G[2] = word(rt, G[4]); G[18] = G[2] + 4u; call_here(rt, ctx, 0x088D2B34u); G[3] = word(rt, G[16] + 4u); G[2] = word(rt, G[3]); G[17] = word(rt, G[2] + 8u); call_here(rt, ctx, 0x088B1330u); if (G[2] != 0u) { call_here(rt, ctx, 0x088B1330u); G[3] = word(rt, G[2]); G[4] = G[2]; G[2] = word(rt, G[3] + 8u); G[5] = 0u; call_here(rt, ctx, G[2]); if (G[2] != 0u) { call_here(rt, ctx, 0x088B1330u); G[3] = word(rt, G[2]); G[4] = G[2]; G[2] = word(rt, G[3] + 8u); G[5] = 0u; call_here(rt, ctx, G[2]); G[17] = G[2]; } } G[16] = 0u; if (G[17] != 0u) { G[4] = G[18]; call_here(rt, ctx, 0x088D6358u); G[3] = 3u; if (G[2] == G[3]) { G[3] = load8(G[17] + 0x1Au); G[2] = G[3] << 2; G[16] = G[2] + G[3]; } else G[16] = load8(G[17] + 0x24u); } G[4] = G[18]; call_here(rt, ctx, 0x088D4FA8u); G[5] = 0u; if (static_cast<std::int32_t>(G[2]) >= 0) { G[4] = G[18]; call_here(rt, ctx, 0x088D4FA8u); G[5] = 0u - G[2]; } G[4] = G[18]; call_here(rt, ctx, 0x088D4E34u); if (G[2] == 0u) { G[2] = 0x50u; if (G[16] == 0u) G[16] = G[2]; } else G[16] = G[2]; G[2] = G[16]; G[18] = word(rt, frame.at(8u)); G[17] = word(rt, frame.at(4u)); G[16] = word(rt, frame.at(0u)); } } }
// 0x08A065A0 (a0 = the object): sets the object's two vtable words (0x08CC71A0 at +0, 0x08CC738C at +0x38), then builds a block at
// object + 0xA8 with 0x08A5BC20(0, 4) and 0x089D76A8 and runs 0x08BE78E8 on it with -1 / 1.0 parameters, then 0x089D6684. Answers the block's
// first word (+0xA8), which is also written to +0xAC, and clears +0xB4.
void func_08A065A0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x90u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x70u}, {17u, 0x74u}, {18u, 0x78u}, {19u, 0x7Cu}, {20u, 0x80u}, {31u, 0x84u}});
    const u32 object = ctx.gpr[4];
    const u32 block = object + 0xA8u;
    const u32 scratch = frame.at(0x10u);
    const u32 table = 0x08CCFF88u;
    ctx.gpr[17] = object;
    ctx.gpr[19] = block;
    ctx.gpr[18] = table;
    ctx.gpr[20] = scratch;
    call_here(rt, ctx, 0x089D8E2Cu);
    put(rt, object, 0x08CC71A0u);
    put(rt, object + 0x38u, 0x08CC738Cu);
    ctx.gpr[4] = 0u;
    ctx.gpr[5] = 4u;
    put(rt, object + 0xA8u, 0u);
    put(rt, block + 4u, 0u);
    put(rt, block + 8u, 0u);
    call_here(rt, ctx, 0x08A5BC20u);
    const u32 buffer = ctx.gpr[2];
    ctx.gpr[16] = buffer;
    put(rt, object + 0xA8u, buffer);
    ctx.gpr[4] = scratch;
    put(rt, block + 4u, buffer);
    put(rt, block + 8u, buffer);
    call_here(rt, ctx, 0x089D76A8u);
    ctx.gpr[1] = 0x3F800000u;
    ctx.fpr[0] = std::bit_cast<float>(ctx.gpr[1]);
    ctx.gpr[2] = 0xFFFFFFFFu;
    ctx.gpr[4] = buffer;
    ctx.gpr[5] = 0u;
    ctx.gpr[6] = scratch;
    ctx.gpr[7] = frame.at(0u);
    put(rt, frame.at(0x60u), ctx.gpr[2]);
    put(rt, frame.at(0x40u), ctx.gpr[2]);
    put_float(rt, frame.at(0x50u), ctx.fpr[0]);
    put(rt, frame.at(0x10u), table);
    for (const std::uint32_t off : {0x3Cu, 0x38u, 0x34u, 0x30u, 0x5Cu, 0x58u, 0x54u}) put_float(rt, frame.at(off), ctx.fpr[0]);
    call_here(rt, ctx, 0x08BE78E8u);
    ctx.gpr[4] = scratch;
    put(rt, frame.at(0x10u), table);
    call_here(rt, ctx, 0x089D6684u);
    const u32 state = word(rt, object + 0xA8u);
    put(rt, block + 4u, state);
    put(rt, object + 0xB4u, 0u);
    ctx.gpr[2] = state;
}
void func_08A26F3C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x20u); auto &F = ctx.fpr; put(rt, frame.at(4u), G[17]); G[17] = G[4]; put(rt, frame.at(0xCu), G[19]); G[19] = G[5] & 0xFFu; put(rt, frame.at(8u), G[18]); put(rt, frame.at(0x10u), G[31]); put(rt, frame.at(0u), G[16]); call_here(rt, ctx, 0x08B344E0u); G[18] = load8(G[17] + 0x2Cu); if (G[18] != 0u) { call_here(rt, ctx, 0x08B0D4B8u); G[16] = 0u - G[2]; if (G[16] == 0u) { G[2] = load8(G[17] + 0x2Du); G[16] = G[2] != 0u ? 0u : 0xFFFFFFFEu; } } else { G[16] = 0u; if (G[19] == 0u) { call_here(rt, ctx, 0x08B0D678u); G[1] = 0x42C80000u; F[1] = std::bit_cast<float>(G[1]); F[0] = F[0] * F[1]; G[1] = 0x461C4000u; F[2] = std::bit_cast<float>(G[1]); G[2] = 0x000F423Fu; F[0] = F[0] * F[2]; G[3] = trunc_w_s(F[0]); F[0] = std::bit_cast<float>(G[3]); G[3] = static_cast<std::int32_t>(G[3]) < static_cast<std::int32_t>(G[2]) ? G[3] : G[2]; put(rt, G[17] + 0x34u, G[3]); } } G[4] = G[17]; call_here(rt, ctx, 0x08B3457Cu); G[2] = word(rt, G[17] + 0x28u); if (G[2] != 0u) { bool tail = false; if (G[19] != 0u) { call_here(rt, ctx, 0x08B0D828u); tail = true; } else tail = G[18] != 0u; if (tail) { G[4] = G[17]; call_here(rt, ctx, 0x08A26ED8u); } } if (G[16] == 0u) G[16] = word(rt, G[17] + 0x34u); G[2] = G[16]; G[19] = word(rt, frame.at(0xCu)); G[18] = word(rt, frame.at(8u)); G[17] = word(rt, frame.at(4u)); G[16] = word(rt, frame.at(0u)); } } }
void func_08AC406C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4], source = ctx.gpr[5], length = ctx.gpr[6];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x0u}});
    u32 result = 0u;
    if (!(static_cast<s32>(length) < 0x118) && word(rt, source) == 0x53423031u) {
        const u32 destination = object + 0xC94u;
        const bool unaligned = ((source | destination) & 0x3u) != 0u;
        // a misaligned 32-bit read is the original's `lwl`/`lwr` pair: four bytes, little-endian
        auto load_word = [&](u32 address) {
            return load8(address) | (load8(address + 0x1u) << 8) | (load8(address + 0x2u) << 16) | (load8(address + 0x3u) << 24);
        };
        auto copy_word = [&](u32 to, u32 from) {
            if (unaligned) put(rt, to, load_word(from));
            else put(rt, to, word(rt, from));
        };
        u32 from = source, to = destination;
        do {
            copy_word(to, from);
            copy_word(to + 0x4u, from + 0x4u);
            copy_word(to + 0x8u, from + 0x8u);
            copy_word(to + 0xCu, from + 0xCu);
            from += 0x10u;
            to += 0x10u;
        } while (from != source + 0x110u);
        copy_word(to, from);
        copy_word(to + 0x4u, from + 0x4u);
        store8(object + 0xD2Bu, 0u);
        result = call_set(rt, ctx, 0x08AC3DDCu, {object + 0x9DCu, object + 0xCACu}) != 0u ? 1u : 0u;
    }
    ctx.gpr[2] = result;
}
// 0x08AE8EAC (a0 = the object; v0 = the frame word): with the signed byte at +0x36 above zero its entries at +0x38, 2 bytes apart, are walked: a non-negative
// one goes through 0x08AE9EB8(entry) and its answer is or-ed into the frame word at sp (the byte at +0x36 is read again after each call). Bit 1 of the frame word
// then also sets bit 6. When the byte at +0x36 is above zero and the entry at +0x38 is not negative, the object's word +0x28 being set runs 0x08AE9EFC(entry)
// and 0x08AE1D6C(object's word +0x10's +0x10's +8, +0x54, +0x58, +0x2C, +0x30, +0x3C, that answer, sp), whose answer is stored at +0x3C and returned.
// Loads a script-header block: with a length of at least 0x118 and the magic "SB01" (0x53423031) at the source it
// copies 0x110 bytes into object + 0xC94 a word at a time (an unaligned source read through the original's
// `lwl`/`lwr` pair), copies the two words after them, clears the +0xD2B byte and validates the block with
// 0x08AC3DDC (object + 0x9DC, object + 0xCAC). Answers 1 only when that validation succeeded.
void func_08AE8EAC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {31u, 0x1Cu}});
    const u32 object = ctx.gpr[4];
    const u32 flags_at = frame.at(0u);
    put(rt, flags_at, 0u);
    u32 count = 0u;
    if (static_cast<s32>(sext(load8(object + 0x36u), 8)) > 0) {
        u32 entry = object + 0x38u;
        u32 value = sext(load16(entry), 16);
        for (;;) {
            count += 1u;
            entry += 2u;
            if (static_cast<s32>(value) >= 0) {
                ctx.gpr[4] = value;
                ctx.gpr[5] = load8(object + 0x36u);
                call_here(rt, ctx, 0x08AE9EB8u);
                put(rt, flags_at, word(rt, flags_at) | ctx.gpr[2]);
            }
            if (static_cast<s32>(count) >= static_cast<s32>(sext(load8(object + 0x36u), 8))) break;
            value = sext(load16(entry), 16);
        }
    }
    const u32 flags = word(rt, flags_at);
    ctx.gpr[3] = flags;
    if ((flags & 2u) != 0u) put(rt, flags_at, flags | 0x40u);
    if (static_cast<s32>(sext(load8(object + 0x36u), 8)) > 0) {
        ctx.gpr[4] = sext(load16(object + 0x38u), 16);
        if (static_cast<s32>(ctx.gpr[4]) >= 0 && word(rt, object + 0x28u) != 0u) {
            call_here(rt, ctx, 0x08AE9EFCu);
            const u32 link = word(rt, object + 0x10u);
            const u32 owner = word(rt, link + 0x10u);
            ctx.gpr[4] = word(rt, owner + 8u);
            ctx.gpr[5] = word(rt, object + 0x54u);
            ctx.gpr[6] = word(rt, object + 0x58u);
            ctx.gpr[7] = word(rt, object + 0x2Cu);
            ctx.gpr[8] = word(rt, object + 0x30u);
            ctx.gpr[9] = word(rt, object + 0x3Cu);
            ctx.gpr[10] = ctx.gpr[2];
            ctx.gpr[11] = flags_at;
            call_here(rt, ctx, 0x08AE1D6Cu);
            put(rt, object + 0x3Cu, ctx.gpr[2]);
        }
    }
    ctx.gpr[2] = word(rt, flags_at);
}

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_275
} // namespace gt::game

#define HOT275(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_275::name, gt::ReturnKind::kind)
// HOT275(0x08C10EE8u, func_08C10EE8, Word);  // no comparable synthetic case yet
HOT275(0x08B34890u, func_08B34890, Word);
// HOT275(0x08BE5A78u, func_08BE5A78, Word);  // no comparable synthetic case yet
HOT275(0x08C78130u, func_08C78130, Word);
// HOT275(0x0885D110u, func_0885D110, Word);  // no comparable synthetic case yet
// HOT275(0x088D30B0u, func_088D30B0, Word);  // no comparable synthetic case yet
HOT275(0x08A065A0u, func_08A065A0, Word);
// HOT275(0x08A26F3Cu, func_08A26F3C, Word);  // no comparable synthetic case yet
HOT275(0x08AC406Cu, func_08AC406C, Word);
HOT275(0x08AE8EACu, func_08AE8EAC, Word);
