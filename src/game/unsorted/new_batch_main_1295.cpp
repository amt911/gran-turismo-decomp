// New batch main-1295 (draft, unverified): thirteen functions re-drafted from their earlier mismatched drafts, structured C
// from tools.disasm. Each one fixes the register or memory word the gate reported: 0x08A7593C / 0x08A84890 / 0x08A95050
// stored the fill's answer on the stack where the asm stores the block, 0x08B1A4F4 conflated the allocated block with the
// object built in it, 0x08AD2F20 left v0 at the last call instead of the address it computes, 0x08ABCEF0 answered the
// store's address instead of the `lui` base it holds at exit, 0x08ADDB6C / 0x08AE2580 answered the leave hook's value
// instead of the state call's, 0x08B4E878 read the matrix/vector/output from the wrong arguments, and the four
// 0x08AE1xxx writers pass the collector's key (and the leave call's a1) as the asm does.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_1295 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// A call with float arguments ($f12..) and a float answer; v0 / v1 / f0 come back as the callee left them.
GuestResult call_float(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                       std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
void put_half(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }
void put_byte(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
// The `lui` half of an address whose low half is added as a signed 16-bit immediate: the value the register holds at exit.
constexpr u32 high_half(u32 address) { return (address + 0x8000u) & 0xFFFF0000u; }

// 0x08A7593C / 0x08A84890 / 0x08A95050 (a0 = self, a1..a3 to the fill): a block of `bytes` is allocated, `fill` gets
// (block, a1, a2, a3), the block (not the fill's answer) is stored on the frame and `last` gets (self, &block); v0 is the
// last call's answer.
void alloc_fill_last(Runtime &rt, AllegrexContext &ctx, u32 bytes, u32 fill, u32 last) {
    const u32 self = ctx.gpr[4];
    const u32 a1 = ctx.gpr[5];
    const u32 a2 = ctx.gpr[6];
    const u32 a3 = ctx.gpr[7];
    GuestFrame frame(ctx, 0x30u);
    const u32 block = call(rt, ctx, 0x08A5BC20u, {bytes, 4u});
    (void)call(rt, ctx, fill, {block, a1, a2, a3});
    put(rt, ctx.gpr[29], block);
    (void)call(rt, ctx, last, {self, ctx.gpr[29]});
}

// 0x08AE11A0 / 0x08AE1338 / 0x08AE160C / 0x08AE1794 (a0 = object, f12 = value, f13 = second float): enter
// (0x08AEB808 with a0 = the object), a stack scratch of 4 x word(0x08D4069C) bytes that `collect` fills with
// (scratch, key, 0), leave (0x08AEB82C with a1 = `leave_a1`), then the value clamped to [low, high], scaled and truncated
// to the integer 0x08AE0F64(scratch, count, integer, f12 = the second float) takes; v0 is that last call's answer.
void scaled_parameter(Runtime &rt, AllegrexContext &ctx, u32 collect, bool object_is_key, bool leave_a1_is_object, u32 high_at,
                      u32 low_at, u32 scale_at) {
    const u32 self = ctx.gpr[4];
    const float value_in = ctx.fpr[12];
    const float second = ctx.fpr[13];
    GuestFrame frame(ctx, 0x30u);
    (void)call_float(rt, ctx, 0x08AEB808u, {self}, {value_in});
    const u32 count = word(rt, 0x08D4069Cu);
    GuestFrame scratch(ctx, (count * 4u + 0xFu) & ~0xFu);
    const u32 collected = call(rt, ctx, collect, {scratch.at(0u), object_is_key ? self : 0u, 0u});
    (void)call(rt, ctx, 0x08AEB82Cu, {scratch.at(0u), leave_a1_is_object ? self : 0u});
    const float high = float_at(rt, high_at);
    float value = high;
    if (value_in < high) {
        const float low = float_at(rt, low_at);
        value = value_in < low ? low : value_in;
    }
    const u32 integer = ctx.fpu_float_to_word(psp_mul(value, float_at(rt, scale_at)), 1u);
    (void)call_float(rt, ctx, 0x08AE0F64u, {scratch.at(0u), collected, integer}, {second});
}

// 0x08ADDB6C / 0x08AE2580: enter (0x08AEB808), the state reset 0x08AD8C5C(state, 0), leave (0x08AEB82C); v0 is the reset's
// answer, not the leave's.
void reset_then_leave(Runtime &rt, AllegrexContext &ctx, u32 state) {
    GuestFrame frame(ctx, 0x10u);
    (void)call(rt, ctx, 0x08AEB808u);
    const u32 result = call(rt, ctx, 0x08AD8C5Cu, {state, 0u});
    (void)call(rt, ctx, 0x08AEB82Cu, {state, 0u});
    ctx.gpr[2] = result;
}

} // namespace
} // namespace new_batch_main_1295
} // namespace gt::game

#define NEW1295(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_1295::name, gt::ReturnKind::kind)
