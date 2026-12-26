// Hot batch 168: four-instruction functions no route reaches, written by hand from `tools.disasm` and verified by
// synthetic cases (getters, setters, small tests, float helpers and tail calls that set up their arguments). No names:
// none has evidence. A few entries of the function table that hold two functions are left out.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace hot_batch_168 {
namespace {

using namespace gt::game::hot;

using u32 = std::uint32_t;
using s32 = std::int32_t;
u32 byte_at(psprecomp::Runtime &rt, u32 address) { return rt.memory().load8(address); }
u32 half_at(psprecomp::Runtime &rt, u32 address) { return rt.memory().load16(address); }
void set_byte(psprecomp::Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }

// Families of identical shape: each registration keeps its own thin function (and its own frame), the constants differ.
// self + offset when the flag byte at +0x16 is set, else 0 (v1 holds the flag).
void address_if_flagged(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 offset) {
    const u32 flag = byte_at(rt, ctx.gpr[4] + 0x16u);
    ctx.gpr[3] = flag;
    ctx.gpr[2] = flag != 0u ? ctx.gpr[4] + offset : 0u;
}
// word(self + member) + index * 8.
void element_8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 member) {
    ctx.gpr[2] = word(rt, ctx.gpr[4] + member) + ctx.gpr[5] * 8u;
}
// 1 when the word at offset `field` of the object at word(self) is non-zero (v1 holds the object).
void inner_field_set(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 field) {
    const u32 inner = word(rt, ctx.gpr[4]);
    ctx.gpr[3] = inner;
    ctx.gpr[2] = word(rt, inner + field) != 0u ? 1u : 0u;
}
// 1 when the word at self + offset equals `value`.
void word_is(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 offset, u32 value) {
    ctx.gpr[2] = word(rt, ctx.gpr[4] + offset) == value ? 1u : 0u;
}
// A constant stored at word 0 (v0 keeps the constant).
void store_magic(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 magic) {
    ctx.gpr[2] = magic;
    put(rt, ctx.gpr[4], magic);
}
// The constant `value` stored as a word at `field` of the object at word(self) (v0 keeps the constant, v1 the object).
void store_inner_word(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 field, u32 value) {
    const u32 inner = word(rt, ctx.gpr[4]);
    ctx.gpr[3] = inner;
    ctx.gpr[2] = value;
    put(rt, inner + field, value);
}
// word(self + offset) += 1; v0 is the old value, v1 the new one.
void post_increment(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 offset) {
    const u32 old = word(rt, ctx.gpr[4] + offset);
    ctx.gpr[2] = old;
    ctx.gpr[3] = old + 1u;
    put(rt, ctx.gpr[4] + offset, old + 1u);
}

// The `lui` half of an address whose `lo` is added as a signed 16-bit immediate.
constexpr std::uint32_t high_half(std::uint32_t address) { return (address + 0x8000u) & 0xFFFF0000u; }
std::uint32_t bits_of(float value) { return std::bit_cast<std::uint32_t>(value); }
// `wsbh`: the bytes swapped within each halfword.
constexpr std::uint32_t wsbh(std::uint32_t value) { return ((value & 0xFF00FF00u) >> 8) | ((value & 0x00FF00FFu) << 8); }
void jump(psprecomp::AllegrexContext &ctx, std::uint32_t target) { ctx.pc = target; }

} // namespace

#define G ctx.gpr
#define load8(address) rt.memory().load8(address)
#define load16(address) rt.memory().load16(address)
#define store8(address, value) rt.memory().store8((address), static_cast<std::uint8_t>(value))
#define store16(address, value) rt.memory().store16((address), static_cast<std::uint16_t>(value))

void func_088728B0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[5] = G[4] + 0xCu; G[4] = word(rt, G[4] + 0x5Cu); jump(ctx, 0x08872834u); }
void func_088A5CC0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = word(rt, G[4]); G[4] = word(rt, G[2] + 0x4C8u) + 0x690u; jump(ctx, 0x08944AACu); }
void func_08909AF0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { ctx.fpr[14] = float_at(rt, G[5] + 8u); ctx.fpr[12] = float_at(rt, G[5]); ctx.fpr[13] = float_at(rt, G[5] + 4u); jump(ctx, 0x08909A5Cu); }
void func_08A1C1E0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[4] = G[5]; G[5] = G[6]; G[6] = G[7]; jump(ctx, 0x08B2D61Cu); }
void func_08AD791C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { ctx.fpr[0] = float_at(rt, G[4] + 0x14u); ctx.fpr[14] = psp_mul(ctx.fpr[0], ctx.fpr[14]); ctx.fpr[13] = psp_mul(ctx.fpr[0], ctx.fpr[13]); jump(ctx, 0x08AD78C8u); }
void func_08C76264(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = word(rt, G[4]); G[6] -= G[5]; G[5] -= G[2]; jump(ctx, 0x08C75FF8u); }

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_168
} // namespace gt::game

#define HOT168(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_168::name, gt::ReturnKind::kind)
// HOT168(0x088728B0u, func_088728B0, Word);  // no comparable synthetic case yet
// HOT168(0x088A5CC0u, func_088A5CC0, Word);  // no comparable synthetic case yet
// HOT168(0x08909AF0u, func_08909AF0, Word);  // no comparable synthetic case yet
// HOT168(0x08A1C1E0u, func_08A1C1E0, Word);  // no comparable synthetic case yet
HOT168(0x08AD791Cu, func_08AD791C, Word);
// HOT168(0x08C76264u, func_08C76264, Word);  // no comparable synthetic case yet
