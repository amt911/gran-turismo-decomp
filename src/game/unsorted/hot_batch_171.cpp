// Hot batch 171: seven-instruction functions no route reaches, written by hand from `tools.disasm` and verified by
// synthetic cases (getters, setters, small float helpers, guarded tail calls and calls that set up one argument).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace hot_batch_171 {
namespace {

using namespace gt::game::hot;

using u32 = std::uint32_t;
using s32 = std::int32_t;
u32 call(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
u32 byte_at(psprecomp::Runtime &rt, u32 address) { return rt.memory().load8(address); }
u32 half_at(psprecomp::Runtime &rt, u32 address) { return rt.memory().load16(address); }

// Families of identical shape: each registration keeps its own thin function (and its own frame), the constants differ.
// The byte at `when_one` (a1 == 1) or `otherwise` of the record word(self) points at.
void flag_byte(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 when_one, u32 otherwise) {
    const u32 record = word(rt, ctx.gpr[4]);
    ctx.gpr[2] = byte_at(rt, record + (ctx.gpr[5] == 1u ? when_one : otherwise));
}
// word(self + 0xA8) + index * stride + offset.
void indexed_slot(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 stride, u32 offset) {
    ctx.gpr[2] = word(rt, ctx.gpr[4] + 0xA8u) + ctx.gpr[5] * stride + offset;
}
// Increment the counter at the start of the 16-byte entry `index` of the array at word(self + table).
void bump_counter(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 table) {
    const u32 entry = word(rt, ctx.gpr[4] + table) + ctx.gpr[5] * 16u;
    ctx.gpr[3] = word(rt, entry) + 1u;
    put(rt, entry, ctx.gpr[3]);
    ctx.gpr[2] = entry;
}
// A vtable and three zeroed fields (+4, +8, +0xC); v0 is left holding the vtable.
void construct_empty(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 vtable) {
    const u32 self = ctx.gpr[4];
    put(rt, self, vtable);
    for (const u32 offset : {0xCu, 4u, 8u}) put(rt, self + offset, 0u);
    ctx.gpr[2] = vtable;
}
// A vtable, a -1 at +8 and a zero at +4; v0 is the vtable, v1 the -1.
void construct_unbound(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 vtable) {
    const u32 self = ctx.gpr[4];
    put(rt, self + 8u, 0xFFFFFFFFu);
    put(rt, self, vtable);
    put(rt, self + 4u, 0u);
    ctx.gpr[3] = 0xFFFFFFFFu;
    ctx.gpr[2] = vtable;
}
// 1 when the first word of the object at word(self + 4) plus `addend` is zero.
void first_word_is(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 addend) {
    const u32 object = word(rt, ctx.gpr[4] + 4u);
    ctx.gpr[3] = object;
    ctx.gpr[2] = (word(rt, object) + addend) == 0u ? 1u : 0u;
}

std::uint32_t sra(std::uint32_t value, unsigned bits) { return static_cast<std::uint32_t>(static_cast<std::int32_t>(value) >> bits); }
// The `lui` half of an address whose `lo` is added as a signed 16-bit immediate.
constexpr std::uint32_t high_half(std::uint32_t address) { return (address + 0x8000u) & 0xFFFF0000u; }
std::uint32_t bits_of(float value) { return std::bit_cast<std::uint32_t>(value); }
void jump(psprecomp::AllegrexContext &ctx, std::uint32_t target) { ctx.pc = target; }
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

} // namespace

#define G ctx.gpr
#define load8(address) rt.memory().load8(address)
#define load16(address) rt.memory().load16(address)
#define store8(address, value) rt.memory().store8((address), static_cast<std::uint8_t>(value))
#define store16(address, value) rt.memory().store16((address), static_cast<std::uint16_t>(value))

// func_088057B0 with other constants:
void func_08B0EA08(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { call_with(rt, ctx, 0x08B0E9F8u, 0x10u); jump(ctx, 0x08B0EA00u); }
void func_08869CCC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = word(rt, G[4] + 4u); put(rt, G[2], G[5]); G[5] = 0u; G[4] = word(rt, G[4] + 4u); G[6] = word(rt, G[4]); G[4] += 0x4238u; jump(ctx, 0x0886C12Cu); }
void func_08869CE8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = word(rt, G[4] + 4u); put(rt, G[2] + 4u, G[5]); G[5] = 1u; G[4] = word(rt, G[4] + 4u); G[6] = word(rt, G[4] + 4u); G[4] += 0x4238u; jump(ctx, 0x0886C12Cu); }
void func_0888FBF8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0u), 0u); call_here(rt, ctx, 0x0888F558u); }
void func_088A258C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = word(rt, G[4] + 4u); G[4] = (G[5] << 7) - (G[5] << 2); G[5] <<= 2; G[4] = G[2] + G[4]; G[5] = G[6]; jump(ctx, 0x088A2544u); }
#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_171
} // namespace gt::game

#define HOT171(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_171::name, gt::ReturnKind::kind)
HOT171(0x08B0EA08u, func_08B0EA08, Word);
// HOT171(0x08869CCCu, func_08869CCC, Word);  // no comparable synthetic case yet
// HOT171(0x08869CE8u, func_08869CE8, Word);  // no comparable synthetic case yet
// HOT171(0x0888FBF8u, func_0888FBF8, Word);  // no comparable synthetic case yet
// HOT171(0x088A258Cu, func_088A258C, Word);  // no comparable synthetic case yet
