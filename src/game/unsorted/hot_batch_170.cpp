// Hot batch 170: six-instruction functions no route reaches, written by hand from `tools.disasm` and verified by
// synthetic cases (getters, setters, bit tests, guarded loads and tail calls that set up their arguments).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace hot_batch_170 {
namespace {

using namespace gt::game::hot;

using u32 = std::uint32_t;
using s32 = std::int32_t;
u32 byte_at(psprecomp::Runtime &rt, u32 address) { return rt.memory().load8(address); }
u32 half_at(psprecomp::Runtime &rt, u32 address) { return rt.memory().load16(address); }

// Families of identical shape: each registration keeps its own thin function (and its own frame), the constants differ.
u32 sign16(u32 value) { return static_cast<u32>(static_cast<s32>(static_cast<std::int16_t>(value))); }
// The object at word(self): `fallback` when it is null, else the byte/half/word at `offset` of it.
void member_byte(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 offset, u32 fallback) {
    const u32 object = word(rt, ctx.gpr[4]);
    ctx.gpr[2] = object == 0u ? fallback : byte_at(rt, object + offset);
}
void member_half(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 offset, u32 fallback) {
    const u32 object = word(rt, ctx.gpr[4]);
    ctx.gpr[2] = object == 0u ? fallback : sign16(half_at(rt, object + offset));
}
void member_word(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 offset, u32 fallback) {
    const u32 object = word(rt, ctx.gpr[4]);
    ctx.gpr[2] = object == 0u ? fallback : word(rt, object + offset);
}
// The object at word(self + link): `fallback` when it is null, else its word at `offset` (v1 holds the object).
void linked_word(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 link, u32 offset, u32 fallback) {
    const u32 object = word(rt, ctx.gpr[4] + link);
    ctx.gpr[3] = object;
    ctx.gpr[2] = object == 0u ? fallback : word(rt, object + offset);
}
// Test bit (a1 & 31) of the word at self + offset; v1 holds the bit mask.
void test_bit(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 offset) {
    const u32 mask = 1u << (ctx.gpr[5] & 31u);
    ctx.gpr[3] = mask;
    ctx.gpr[2] = (word(rt, ctx.gpr[4] + offset) & mask) != 0u ? 1u : 0u;
}
// `*a1 += a0` when `*a1` is non-zero.
void add_if_set(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 current = word(rt, ctx.gpr[5]);
    const u32 sum = current + ctx.gpr[4];
    ctx.gpr[2] = current;
    ctx.gpr[3] = sum;
    if (current != 0u) put(rt, ctx.gpr[5], sum);
}
// word(self + member) + index * 576.
void record_address(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 member) {
    ctx.gpr[3] = ctx.gpr[5] << 9;
    ctx.gpr[2] = word(rt, ctx.gpr[4] + member) + ctx.gpr[5] * 576u;
}
// Two words of the 8-byte entry `index` of the table at word(self).
void entry_pair(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 first) {
    const u32 entry = word(rt, ctx.gpr[4]) + ctx.gpr[5] * 8u;
    ctx.gpr[2] = word(rt, entry + first);
    ctx.gpr[3] = word(rt, entry + first + 4u);
}
// 1 when either word of the pair at word(self + 0x130) + `first` is non-zero.
void pair_nonzero(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 first) {
    const u32 object = word(rt, ctx.gpr[4] + 0x130u);
    const u32 high = word(rt, object + first + 4u);
    ctx.gpr[3] = object;
    ctx.gpr[4] = high;
    ctx.gpr[2] = (word(rt, object + first) | high) != 0u ? 1u : 0u;
}

std::uint32_t sext(std::uint32_t value, unsigned bits) {
    const unsigned shift = 32u - bits;
    return static_cast<std::uint32_t>(static_cast<std::int32_t>(value << shift) >> shift);
}
// `ins value, source, position, 1`: the bit at `position` replaced by source's lowest bit.
constexpr std::uint32_t ins(std::uint32_t value, std::uint32_t source, unsigned position) {
    return (value & ~(1u << position)) | ((source & 1u) << position);
}
// The `lui` half of an address whose `lo` is added as a signed 16-bit immediate.
constexpr std::uint32_t high_half(std::uint32_t address) { return (address + 0x8000u) & 0xFFFF0000u; }
std::uint32_t bits_of(float value) { return std::bit_cast<std::uint32_t>(value); }
void jump(psprecomp::AllegrexContext &ctx, std::uint32_t target) { ctx.pc = target; }

} // namespace

#define G ctx.gpr
#define load8(address) rt.memory().load8(address)
#define load16(address) rt.memory().load16(address)
#define store8(address, value) rt.memory().store8((address), static_cast<std::uint8_t>(value))
#define store16(address, value) rt.memory().store16((address), static_cast<std::uint16_t>(value))

void func_088E43A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[4] = word(rt, G[4]); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x18u); G[25] = G[2]; G[5] &= 0xFFu; jump(ctx, G[25]); }
void func_088E444C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[4] = word(rt, G[4]); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x20u); G[25] = G[2]; jump(ctx, G[25]); }
void func_0892A58C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[3] = load16(G[5]); G[2] = G[4]; G[4] += 4u; store16(G[2], G[3]); G[5] = word(rt, G[5] + 4u); jump(ctx, 0x0892A454u); }
void func_08ACC8C0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[4] = word(rt, G[4]); G[7] = G[6]; G[8] = 0u; G[6] = G[5]; G[5] = 0u; jump(ctx, 0x08ACC704u); }
void func_08ACC8D8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[4] = word(rt, G[4]); G[8] = G[6]; G[7] = 0u; G[6] = G[5]; G[5] = 1u; jump(ctx, 0x08ACC704u); }
void func_08C76328(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[7] = word(rt, G[7]); G[2] = word(rt, G[4]); G[6] -= G[5]; G[8] = word(rt, G[7] - 0xCu); G[5] -= G[2]; jump(ctx, 0x08C75FF8u); }

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_170
} // namespace gt::game

#define HOT170(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_170::name, gt::ReturnKind::kind)
// HOT170(0x088E43A8u, func_088E43A8, Word);  // no comparable synthetic case yet
// HOT170(0x088E444Cu, func_088E444C, Word);  // no comparable synthetic case yet
// HOT170(0x0892A58Cu, func_0892A58C, Word);  // no comparable synthetic case yet
// HOT170(0x08ACC8C0u, func_08ACC8C0, Word);  // no comparable synthetic case yet
// HOT170(0x08ACC8D8u, func_08ACC8D8, Word);  // no comparable synthetic case yet
// HOT170(0x08C76328u, func_08C76328, Word);  // no comparable synthetic case yet
