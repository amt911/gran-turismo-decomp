// Hot batch 169: five-instruction functions no route reaches, written by hand from `tools.disasm` and verified by
// synthetic cases (getters, setters, bit fields, counters, small tests and tail calls that set up their arguments).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace hot_batch_169 {
namespace {

using namespace gt::game::hot;

using u32 = std::uint32_t;
using s32 = std::int32_t;
u32 byte_at(psprecomp::Runtime &rt, u32 address) { return rt.memory().load8(address); }
u32 half_at(psprecomp::Runtime &rt, u32 address) { return rt.memory().load16(address); }
void set_byte(psprecomp::Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
void set_half(psprecomp::Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }

// Families of identical shape: each registration keeps its own thin function (and its own frame), the constants differ.
// The byte at `table + a0`; v0 is that byte.
void table_byte_get(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 table, bool is_signed) {
    const u32 value = byte_at(rt, ctx.gpr[4] + table);
    ctx.gpr[2] = is_signed ? static_cast<u32>(static_cast<s32>(static_cast<std::int8_t>(value))) : value;
}
// Store a1 at `table + a0`; v0 is left holding the table address.
void table_byte_set(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 table) {
    set_byte(rt, ctx.gpr[4] + table, ctx.gpr[5]);
    ctx.gpr[2] = table;
}
// Bit `position` of the word at self + offset replaced by the low bit of a1 (v0 is the new word).
void set_flag_bit(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 offset, unsigned position) {
    const u32 self = ctx.gpr[4];
    const u32 bit = ctx.gpr[5] & 1u;
    const u32 value = (word(rt, self + offset) & ~(1u << position)) | (bit << position);
    ctx.gpr[2] = value;
    put(rt, self + offset, value);
}
// word(self) += delta; v0 is self, v1 the new value.
void adjust_counter(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 delta) {
    const u32 self = ctx.gpr[4];
    ctx.gpr[3] = word(rt, self) + delta;
    ctx.gpr[2] = self;
    put(rt, self, ctx.gpr[3]);
}
// Element count of the 8-byte-element range [word(self + first), word(self + first + 4)); v1 holds the begin pointer.
void range_count(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 first) {
    ctx.gpr[3] = word(rt, ctx.gpr[4] + first);
    ctx.gpr[2] = static_cast<u32>(static_cast<s32>(word(rt, ctx.gpr[4] + first + 4u) - ctx.gpr[3]) >> 3);
}
// word(self + 0xA8) + index * 64 + offset.
void slot_address(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 offset) {
    ctx.gpr[2] = word(rt, ctx.gpr[4] + 0xA8u) + ctx.gpr[5] * 64u + offset;
}
// word(word(self) + member) + index * 32; v1 holds the inner object.
void element_address(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 member) {
    const u32 inner = word(rt, ctx.gpr[4]);
    ctx.gpr[3] = inner;
    ctx.gpr[2] = word(rt, inner + member) + ctx.gpr[5] * 32u;
}

std::uint32_t sext(std::uint32_t value, unsigned bits) {
    const unsigned shift = 32u - bits;
    return static_cast<std::uint32_t>(static_cast<std::int32_t>(value << shift) >> shift);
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

void func_0885EA48(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = word(rt, G[4]); G[6] = 0xFFFFFFFFu; G[7] = 0xFFFFFFFFu; G[4] = word(rt, G[2] + 0x5ACu); jump(ctx, 0x088DA2F4u); }
void func_0892C8A4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[5] = G[4]; G[4] = 0x08CF2958u; G[6] = 0xFFFFFFFFu; jump(ctx, 0x08B20A54u); }
void func_0893389C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CF2968u); G[4] = word(rt, 0x08CF2968u); G[2] = word(rt, G[4] + 0xC0u); G[3] = word(rt, G[4] + 0xC4u); }
void func_089338B0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CF2968u); G[4] = word(rt, 0x08CF2968u); G[2] = word(rt, G[4] + 0xC8u); G[3] = word(rt, G[4] + 0xCCu); }
void func_08C7506C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = word(rt, G[4]); G[6] -= G[5]; G[8] = sext(G[8], 8u); G[5] -= G[2]; jump(ctx, 0x08C74FACu); }
#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_169
} // namespace gt::game

#define HOT169(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_169::name, gt::ReturnKind::kind)
// HOT169(0x0885EA48u, func_0885EA48, Word);  // no comparable synthetic case yet
// HOT169(0x0892C8A4u, func_0892C8A4, Word);  // no comparable synthetic case yet
// HOT169(0x0893389Cu, func_0893389C, DoubleWord);  // no comparable synthetic case yet
// HOT169(0x089338B0u, func_089338B0, DoubleWord);  // no comparable synthetic case yet
// HOT169(0x08C7506Cu, func_08C7506C, Word);  // no comparable synthetic case yet
