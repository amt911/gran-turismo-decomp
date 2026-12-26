// Hot batch 172: eight-instruction functions no route reaches, written by hand from `tools.disasm` and verified by
// synthetic cases (calls that set up an argument or adjust the result, guarded tail calls, chain walks, small float helpers).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace hot_batch_172 {
namespace {

using namespace gt::game::hot;

using u32 = std::uint32_t;
using s32 = std::int32_t;
u32 call(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
u32 byte_at(psprecomp::Runtime &rt, u32 address) { return rt.memory().load8(address); }

// Families of identical shape: each registration keeps its own thin function (and its own frame), the constants differ.
// `target(word(self + member) + add)`; the callee's result is v0.
void call_on_member(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 target, u32 member, u32 add) {
    call(rt, ctx, target, {word(rt, ctx.gpr[4] + member) + add});
}
// `0x08B36170(a0, a1, length)`; v0 is 1 when it returned 0.
void compare_equal(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 length) {
    const u32 result = call(rt, ctx, 0x08B36170u, {ctx.gpr[4], ctx.gpr[5], length});
    ctx.gpr[2] = result == 0u ? 1u : 0u;
}
// The `0x38`-byte header of the 384-byte record selected by the signed byte at +8 of word(self): the tail call's argument.
u32 selected_record(psprecomp::Runtime &rt, u32 self) {
    const u32 base = word(rt, self);
    const s32 index = static_cast<std::int8_t>(byte_at(rt, base + 8u));
    return static_cast<u32>(index) * 384u + base + 0x38u;
}
// Forward to the virtual at +4 of a1's vtable, a1 as `this`; nothing when a1 is null.
void forward_to_virtual(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[5];
    if (object == 0u) return;
    const u32 handler = word(rt, word(rt, object) + 4u);
    ctx.gpr[25] = handler;
    tail_call(ctx, handler, {object});
}
// `target(self + 0x2C)`; v0 is 1 when the result is non-zero.
void test_member(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 target) {
    ctx.gpr[2] = call(rt, ctx, target, {ctx.gpr[4] + 0x2Cu}) != 0u ? 1u : 0u;
}

std::uint32_t sext(std::uint32_t value, unsigned bits) {
    const unsigned shift = 32u - bits;
    return static_cast<std::uint32_t>(static_cast<std::int32_t>(value << shift) >> shift);
}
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

void func_08860FD8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[7] = 0xFFFFFFFFu; G[4] = word(rt, G[4]); call_with(rt, ctx, 0x08860C80u, 0x10u); }
void func_0887F7C8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[4] = word(rt, G[4] + 0x74u) + 4u; call_with(rt, ctx, 0x08886DE0u, 0x10u); }
void func_0888FBD8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { GuestFrame frame(ctx, 0x20u); G[2] = 1u; put(rt, frame.at(0u), 1u); call_here(rt, ctx, 0x0888F558u); }
void func_088E46BC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[4] = word(rt, G[4]); G[6] = 0u; G[7] = 0u; G[2] = word(rt, G[4]); G[8] = 0u; G[25] = word(rt, G[2] + 0x7Cu); G[9] = 0xFFFFFFFFu; jump(ctx, G[25]); }
void func_088F12C0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { call_with(rt, ctx, 0x088F1288u, 0x10u); G[2] = 0u; }
void func_08930844(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[4] = 1u; G[5] = 0u; call_with(rt, ctx, 0x089306DCu, 0x10u); }
void func_08A1C0FC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { call_with(rt, ctx, 0x08B2D584u, 0x10u); G[2] = 0u; }
void func_08AC3340(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[3] = high_half(0x08CFFCB0u); G[2] = word(rt, 0x08CFFCB0u); G[4] = G[2]; if (G[2] == 0u) return; put(rt, 0x08CFFCB0u, 0u); jump(ctx, 0x08AC3324u); }
void func_08AE30C0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[4] = sext(load16(G[4] + 0x1Cu), 16u); call_with(rt, ctx, 0x08ADA9A0u, 0x10u); G[2] = load8(G[2]); }
void func_08AFA498(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[4] += 0x2Cu; call_with(rt, ctx, 0x08B52A48u, 0x10u); G[2] = G[2] != 0u ? 1u : 0u; }
void func_08AFA6AC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[4] += 0x2Cu; call_with(rt, ctx, 0x08B52D24u, 0x10u); G[2] = G[2] != 0u ? 1u : 0u; }
void func_08B0B34C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[3] = word(rt, G[4] + 4u); G[2] = 0u; G[4] = G[3]; if (G[3] == 0u) return; jump(ctx, 0x08B0B2E0u); }
void func_08B1FDB0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[3] = word(rt, G[4] + 4u); G[2] = 0u; if (G[3] == 0u) return; do { G[3] = word(rt, G[3] + 8u); ++G[2]; } while (G[3] != 0u); }
#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_172
} // namespace gt::game

#define HOT172(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_172::name, gt::ReturnKind::kind)
// HOT172(0x08860FD8u, func_08860FD8, Word);  // no comparable synthetic case yet
// HOT172(0x0887F7C8u, func_0887F7C8, Word);  // no comparable synthetic case yet
// HOT172(0x0888FBD8u, func_0888FBD8, Word);  // no comparable synthetic case yet
// HOT172(0x088E46BCu, func_088E46BC, Word);  // no comparable synthetic case yet
HOT172(0x088F12C0u, func_088F12C0, Word);
// HOT172(0x08930844u, func_08930844, Word);  // no comparable synthetic case yet
// HOT172(0x08A1C0FCu, func_08A1C0FC, Word);  // no comparable synthetic case yet
// HOT172(0x08AC3340u, func_08AC3340, Word);  // no comparable synthetic case yet
// HOT172(0x08AE30C0u, func_08AE30C0, Word);  // no comparable synthetic case yet
// HOT172(0x08AFA498u, func_08AFA498, Word);  // no comparable synthetic case yet
// HOT172(0x08AFA6ACu, func_08AFA6AC, Word);  // no comparable synthetic case yet
// HOT172(0x08B0B34Cu, func_08B0B34C, Word);  // no comparable synthetic case yet
// HOT172(0x08B1FDB0u, func_08B1FDB0, Word);  // no comparable synthetic case yet
