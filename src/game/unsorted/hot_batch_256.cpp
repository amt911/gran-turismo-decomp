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
// Allegrex `trunc.w.s`: toward zero; NaN and out of range give 0x7FFFFFFF.
std::int32_t trunc_w_s(float value) {
    if (value < -2147483648.0f) return static_cast<std::int32_t>(0x80000000u);  // Allegrex saturates both ways
    if (!(value < 2147483648.0f)) return 0x7FFFFFFF;
    return static_cast<std::int32_t>(value);
}
// A `jal` with the registers as they stand (the caller's frame already open); v0 / v1 / f0 back as the callee left them.
void call_here(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t target) {
    const GuestResult result = call_guest(rt, ctx, target, {}, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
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

// 0x08938CB4 (a0 = the object, a1 = a key, a2 = a value): 0x08B344E0(object + 0x3C) runs, then 0x0893A414(object + 0x28, key, value) says
// whether the entry is already known (its word +0x2C then answers); 0x08938684(object, key) gives an index into the table at object->word +4
// and, inside its count, the record at +0x14 / +0xC (its word +4's low bit picks 0x08938940(object, object+0x24 + offset, value) or
// 0x08B79A88(value, value, record)) before 0x0893A4AC(object + 0x28, key, index, value) closes it; 0x08B3457C(object + 0x3C) always runs.
void func_08938CB4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x18u), G[22]); G[22] = G[4] + 0x3Cu; put(rt, frame.at(0x10u), G[20]); G[20] = G[6]; put(rt, frame.at(0xCu), G[19]); G[19] = G[4] + 0x28u; put(rt, frame.at(8u), G[18]); G[18] = G[5]; put(rt, frame.at(0u), G[16]); G[16] = G[4]; G[4] = G[22]; put(rt, frame.at(0x1Cu), G[31]); put(rt, frame.at(0x14u), G[21]); put(rt, frame.at(4u), G[17]); call_here(rt, ctx, 0x08B344E0u); G[4] = G[19]; G[5] = G[18]; G[6] = G[20]; call_here(rt, ctx, 0x0893A414u); G[4] = G[16]; G[5] = G[18]; if (G[2] != 0u) G[17] = word(rt, G[19] + 4u); else { G[17] = 0u; call_here(rt, ctx, 0x08938684u); G[7] = word(rt, G[16] + 4u); G[21] = G[2]; G[3] = G[2] << 3; G[2] = word(rt, G[7] + 8u); G[2] = G[21] < G[2] ? 1u : 0u; G[3] += G[7]; if (G[2] != 0u) { G[5] = word(rt, G[3] + 0x14u); G[2] = load16(G[7] + 4u); G[3] = word(rt, G[16] + 0x24u); G[4] = G[16]; G[2] &= 1u; G[3] += G[5]; G[6] = G[20]; G[5] = G[3]; G[17] = word(rt, G[7] + 0xCu); if (G[2] != 0u) call_here(rt, ctx, 0x08938940u); else { G[4] = G[20]; G[6] = G[17]; call_here(rt, ctx, 0x08B79A88u); } G[4] = G[19]; G[5] = G[18]; G[6] = G[21]; G[7] = G[20]; call_here(rt, ctx, 0x0893A4ACu); } } G[4] = G[22]; call_here(rt, ctx, 0x08B3457Cu); G[2] = G[17]; G[31] = word(rt, frame.at(0x1Cu)); G[22] = word(rt, frame.at(0x18u)); G[21] = word(rt, frame.at(0x14u)); G[20] = word(rt, frame.at(0x10u)); G[19] = word(rt, frame.at(0xCu)); G[18] = word(rt, frame.at(8u)); G[17] = word(rt, frame.at(4u)); G[16] = word(rt, frame.at(0u)); } } }
// 0x08983A18 (a0 = the object, a2 = the source): the source's word +0 is asked its virtual +0x3C into the object's +0xE0, then the source's
// +4 / +8 / +0xC / +0x10 objects are asked their virtual +0x54 into the float list at the object's +0xE4 (+0, +4, +8 and +0xC); an empty
// object calls 0x08A5BB7C(0x08CA383C) before its missing method.
void func_08983A18(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0u), G[16]); G[16] = word(rt, G[6]); put(rt, frame.at(8u), G[18]); G[18] = G[6]; put(rt, frame.at(4u), G[17]); G[17] = G[4]; put(rt, frame.at(0x10u), G[31]); put(rt, frame.at(0xCu), G[19]); auto member = [&](std::uint32_t slot) { if (G[16] == 0u) { G[4] = 0x08CA383Cu; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + slot); G[4] = G[16]; call_here(rt, ctx, G[2]); }; member(0x3Cu); put(rt, G[17] + 0xE0u, G[2]); for (std::uint32_t i = 1u; i <= 3u; ++i) { G[16] = word(rt, G[18] + 4u * i); G[19] = word(rt, G[17] + 0xE4u); member(0x54u); put_float(rt, G[19] + 4u * (i - 1u), ctx.fpr[0]); } G[16] = word(rt, G[18] + 0x10u); G[17] = word(rt, G[17] + 0xE4u); member(0x54u); put_float(rt, G[17] + 0xCu, ctx.fpr[0]); G[31] = word(rt, frame.at(0x10u)); G[19] = word(rt, frame.at(0xCu)); G[18] = word(rt, frame.at(8u)); G[17] = word(rt, frame.at(4u)); G[16] = word(rt, frame.at(0u)); } } }
// 0x08B33D3C (a0 = the object, a1 = start, a2 = size): the range start..start+size is rounded to 64-byte blocks — the partial head
// (0x08C7AAF0), the whole middle (0x08C7AAE8) and the partial tail — then 0x08B33AF4, 0x08B33ACC(object), 0x08C7A830(object, start, size) and
// 0x08B33A7C(object) run until the answer is not negative; a zero answer also asks 0x08B2DE00 and a busy one gives 0x80020321.
void func_08B33D3C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0u), G[16]); G[16] = (G[5] + 0x3Fu) & ~0x3Fu; G[2] = G[5] + G[6]; put(rt, frame.at(0xCu), G[19]); G[19] = G[5]; G[5] &= ~0x3Fu; put(rt, frame.at(0x10u), G[20]); G[3] = G[5] < G[16] ? 1u : 0u; G[20] = (G[2] + 0x3Fu) & ~0x3Fu; put(rt, frame.at(4u), G[17]); G[17] = G[2] & ~0x3Fu; put(rt, frame.at(0x14u), G[21]); G[21] = G[6]; put(rt, frame.at(8u), G[18]); G[18] = G[4]; put(rt, frame.at(0x18u), G[31]); if (G[3] != 0u) { G[4] = G[5]; G[5] = 0x40u; call_here(rt, ctx, 0x08C7AAF0u); } const bool middle = G[16] < G[17]; G[2] = G[17] < G[20] ? 1u : 0u; if (middle) { G[4] = G[16]; G[5] = G[17] - G[16]; call_here(rt, ctx, 0x08C7AAE8u); G[2] = G[17] < G[20] ? 1u : 0u; } G[4] = G[17]; if (G[2] != 0u) { G[5] = 0x40u; call_here(rt, ctx, 0x08C7AAF0u); } for (;;) { call_here(rt, ctx, 0x08B33AF4u); G[4] = G[18]; call_here(rt, ctx, 0x08B33ACCu); G[4] = G[18]; G[5] = G[19]; G[6] = G[21]; call_here(rt, ctx, 0x08C7A830u); G[4] = G[18]; G[17] = G[2]; call_here(rt, ctx, 0x08B33A7Cu); G[16] = G[2] != 0u ? 1u : 0u; if (G[16] == 0u) { call_here(rt, ctx, 0x08B2DE00u); const bool busy = G[2] != 0u; G[2] = 0x80020000u; if (busy) { G[17] = 0x80020321u; break; } } G[2] = G[17]; if (static_cast<std::int32_t>(G[17]) >= 0) break; if (G[16] == 0u) break; } G[2] = G[17]; G[31] = word(rt, frame.at(0x18u)); G[21] = word(rt, frame.at(0x14u)); G[20] = word(rt, frame.at(0x10u)); G[19] = word(rt, frame.at(0xCu)); G[18] = word(rt, frame.at(8u)); G[17] = word(rt, frame.at(4u)); G[16] = word(rt, frame.at(0u)); } } }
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
#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_256
} // namespace gt::game

#define HOT256(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_256::name, gt::ReturnKind::kind)
// HOT256(0x08938CB4u, func_08938CB4, Word);  // no comparable synthetic case yet
// HOT256(0x08983A18u, func_08983A18, Word);  // no comparable synthetic case yet
// HOT256(0x08B33D3Cu, func_08B33D3C, Word);  // no comparable synthetic case yet
// HOT256(0x0885CA48u, func_0885CA48, Word);  // no comparable synthetic case yet
// HOT256(0x08890E8Cu, func_08890E8C, Word);  // no comparable synthetic case yet
