// Hot batch 173: nine-instruction functions no route reaches, written by hand from `tools.disasm` and verified by
// synthetic cases (calls that set up an argument or adjust the result, guarded tail calls, fills and copies, small float helpers).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace hot_batch_173 {
namespace {

using namespace gt::game::hot;

using u32 = std::uint32_t;
using s32 = std::int32_t;
u32 call(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
u32 half_at(psprecomp::Runtime &rt, u32 address) { return rt.memory().load16(address); }
void set_half(psprecomp::Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }

// Families of identical shape: each registration keeps its own thin function (and its own frame), the constants differ.
u32 sign8(u32 value) { return static_cast<u32>(static_cast<s32>(static_cast<std::int8_t>(value))); }
u32 sign16(u32 value) { return static_cast<u32>(static_cast<s32>(static_cast<std::int16_t>(value))); }
// `0x08A2DF..`: the result of `0x08B09A04(word(0x08CF6648))` becomes the argument of the tail call.
u32 global_object(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    return call(rt, ctx, 0x08B09A04u, {word(rt, 0x08CF6648u)});
}
// Store the halfword at `offset` when it differs from a1 and flag the change (bit 3 of word +0xE4).
void set_half_flagged(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 offset) {
    const u32 self = ctx.gpr[4];
    const u32 value = ctx.gpr[5];
    const u32 current = sign16(half_at(rt, self + offset));
    ctx.gpr[2] = current;
    if (current != value) {
        const u32 flags = word(rt, self + 0xE4u) | 8u;
        set_half(rt, self + offset, value);
        put(rt, self + 0xE4u, flags);
        ctx.gpr[2] = flags;
    }
}
// word(self + 0x48) of a non-null `self`; the tail call happens only when that is non-zero.
u32 inner_object(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    if (self == 0u) return 0u;
    ctx.gpr[2] = word(rt, self + 0x48u);
    return ctx.gpr[2];
}
// Low nibble of word +0xE0 replaced by `(flag ? bit : 0) | (old & keep)`.
void set_nibble(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 bit, u32 keep) {
    const u32 self = ctx.gpr[4];
    const u32 flag = ctx.gpr[5] & 0xFFu;
    const u32 state = word(rt, self + 0xE0u);
    const u32 value = (flag == 0u ? 0u : bit) | (state & keep);
    ctx.gpr[3] = state & keep;
    ctx.gpr[2] = value;
    put(rt, self + 0xE0u, (state & ~0xFu) | (value & 0xFu));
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

void func_08805AF8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x10u); call_here(rt, ctx, 0x08B19FA4u); G[4] = G[2]; call_here(rt, ctx, 0x08B19F60u); } jump(ctx, 0x08805C0Cu); }
void func_0880AA94(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store8(G[4] + 8u, 0u); G[2] = 0u; G[3] = 4u; do { G[2] += 1u; put(rt, G[4] + 0xCu, 0u); G[4] += 4u; } while (G[2] != G[3]); }
void func_0880B72C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[4] += 0x30u; G[5] = word(rt, G[5]); call_with(rt, ctx, 0x08869230u, 0x10u); G[2] = 1u; }
void func_08874BE0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[6] = G[5]; G[5] = word(rt, G[4] + 8u); G[4] = word(rt, G[4] + 0xCu); call_with(rt, ctx, 0x08874820u, 0x10u); }
void func_08890B20(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { call_with(rt, ctx, 0x08890AC0u, 0x10u); G[2] = __builtin_bswap32(word(rt, G[2])); }
void func_08930864(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[4] = 0u; G[5] = 0u; call_with(rt, ctx, 0x089306DCu, 0x10u); G[2] = G[2] != 0u ? 1u : 0u; }
void func_089593B8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = 0u; G[3] = 3u; do { G[2] += 1u; put(rt, G[4] + 0x7Cu, 0u); put(rt, G[4] + 0x8Cu, 0u); G[4] += 4u; } while (G[2] != G[3]); }
void func_08AC4440(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = 0u; G[3] = 0u; put(rt, G[4] + 0x120u, 0u); put(rt, G[4] + 0x124u, 0u); put(rt, G[4] + 0x128u, 0u); put(rt, G[4] + 0x12Cu, 0u); put(rt, G[4] + 0x130u, 0u); G[4] += 8u; jump(ctx, 0x08B0C99Cu); }
void func_08AD9E08(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::int64_t product = static_cast<std::int64_t>(static_cast<std::int32_t>(word(rt, G[4]))) * 0x0019660D; ctx.lo = static_cast<std::uint32_t>(product); ctx.hi = static_cast<std::uint32_t>(static_cast<std::uint64_t>(product) >> 32); G[3] = ctx.lo + 1u; G[2] = (G[3] >> 12) & 0x7FFFu; put(rt, G[4], G[3]); }
void func_08B218A4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { call_with(rt, ctx, 0x08B21894u, 0x10u); G[3] = load16(G[2]); G[2] += G[3]; }
void func_08B322A0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { call_with(rt, ctx, 0x08C7ADF0u, 0x10u); G[3] = high_half(0x08D6916Cu); store8(0x08D6916Cu, 0u); }
void func_08B5DF1C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { call_with(rt, ctx, 0x08B5DE48u, 0x10u); G[2] = 0x08D726D8u; }
void func_08B8A6D8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[3] = load16(G[6]); if (G[5] == G[4]) return; G[2] = G[4]; do { store16(G[4], G[3]); G[4] = G[2] + 2u; G[2] = G[4]; } while (G[5] != G[4]); }
void func_08BAA4E0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CC1AA8u); if (G[4] == G[5]) return; G[2] = 0x08CC1AA8u; put(rt, G[4] + 0xA4u, G[2]); for (;;) { G[4] += 0xACu; if (G[5] == G[4]) break; put(rt, G[4] + 0xA4u, G[2]); } }
#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_173
} // namespace gt::game

#define HOT173(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_173::name, gt::ReturnKind::kind)
// HOT173(0x08805AF8u, func_08805AF8, Word);  // no comparable synthetic case yet
HOT173(0x0880AA94u, func_0880AA94, Word);
// HOT173(0x0880B72Cu, func_0880B72C, Word);  // no comparable synthetic case yet
// HOT173(0x08874BE0u, func_08874BE0, Word);  // no comparable synthetic case yet
// HOT173(0x08890B20u, func_08890B20, Word);  // no comparable synthetic case yet
// HOT173(0x08930864u, func_08930864, Word);  // no comparable synthetic case yet
HOT173(0x089593B8u, func_089593B8, Word);
// HOT173(0x08AC4440u, func_08AC4440, Word);  // no comparable synthetic case yet
HOT173(0x08AD9E08u, func_08AD9E08, Word);
HOT173(0x08B218A4u, func_08B218A4, Word);
// HOT173(0x08B322A0u, func_08B322A0, Word);  // no comparable synthetic case yet
HOT173(0x08B5DF1Cu, func_08B5DF1C, Word);
// HOT173(0x08B8A6D8u, func_08B8A6D8, Word);  // no comparable synthetic case yet
// HOT173(0x08BAA4E0u, func_08BAA4E0, Word);  // no comparable synthetic case yet
