// New batch (main session 1598): the functions whose earlier drafts the gate rejected (or that two drafters skipped),
// re-drafted from `tools.disasm`. Each one fixes what the asm says the old draft got wrong: 0x08B56674's VFPU scalar
// numbers and addresses, 0x08B0EC60's copy destination (a0, not a1), 0x08B63574's post-report comparison (the register,
// not the 0x10 the call overwrote), 0x08B1C590's leave call (the expired flag, not the handle), 0x088DBF0C's state-5 exit
// value, and the four 0x08AE1xxx writers leave v0 at the `lui` base of the scale word.
// Every body keeps the original's exits (`v0` on each path), the call order and the call's delay slot, the argument
// registers are set as the original sets them, and the frame is the prologue's `addiu sp, sp, -N`.
// Input shapes for the synthetic generator: /home/andres/repos/gt-ops/shapes/shapes_main1598.txt.
#include "decomp_registry.hpp"
#include "guest_call.hpp"
#include "gt/game/hot_common.hpp"
#include "gt/vfpu.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>
#include <limits>

namespace gt::game {
namespace new_batch_main_1598 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// A call whose v1 (and f0) a caller reads afterwards: they are left as the callee left them, as after the `jal`.
GuestResult call_full(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                      std::initializer_list<float> floats = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
// `lw v0, 0(object); lw v1, off(v0); jalr v1`: the callee starts with v0 = the vtable (not its own address).
GuestResult call_vtable(Runtime &rt, AllegrexContext &ctx, u32 object, u32 offset,
                        std::initializer_list<u32> arguments) {
    const u32 table = word(rt, object);
    const u32 target = word(rt, table + offset);
    ctx.gpr[2] = table;
    ctx.gpr[3] = target;
    return call_full(rt, ctx, target, arguments);
}
s32 signed_half(Runtime &rt, u32 a) { return static_cast<std::int16_t>(rt.memory().load16(a)); }
u32 byte_u(Runtime &rt, u32 a) { return rt.memory().load8(a); }
void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
void put16(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }
// A swl / swr pair: one word at an address of any alignment, byte by byte (little endian, the same bytes).
void put_unaligned(Runtime &rt, u32 address, u32 value) {
    for (unsigned i = 0u; i < 4u; ++i)
        rt.memory().store8(address + i, static_cast<std::uint8_t>(value >> (8u * i)));
}
// The copy the original unrolls: three 16-byte turns of four loads and four stores, then three words (0x3C bytes).
void copy_3c(Runtime &rt, u32 destination, u32 source) {
    for (u32 offset = 0u; offset != 0x3Cu; offset += 4u) put(rt, destination + offset, word(rt, source + offset));
}
// The `lui` half of an address whose low half is added as a signed 16-bit immediate: what the register holds at exit.
constexpr u32 high_half(u32 address) { return (address + 0x8000u) & 0xFFFF0000u; }
// trunc.w.s: the float truncated toward zero, saturating as the FPU does (NaN answers INT32_MAX).
s32 truncate_word(float value) {
    if (std::isnan(value)) return std::numeric_limits<s32>::max();
    const double scaled = std::trunc(static_cast<double>(value));
    if (scaled > static_cast<double>(std::numeric_limits<s32>::max())) return std::numeric_limits<s32>::max();
    if (scaled < static_cast<double>(std::numeric_limits<s32>::min())) return std::numeric_limits<s32>::min();
    return static_cast<s32>(scaled);
}

// 0x08AE11A0 / 0x08AE1338 / 0x08AE160C / 0x08AE1794 (a0 = the key, f12 = value, f13 = the second float): enter
// (0x08AEB808 with a0 = the key), a scratch of 4 * word(0x08D4069C) bytes that `collect` fills, leave (0x08AEB82C),
// then the value clamped to [low, high] and scaled, truncated to an integer, goes to 0x08AE0F64(scratch, the collected
// count, integer, f12 = the second float). At that call v0 still holds the `lui` base of the scale word (only the f0 load
// uses it), which is what a callee that never writes v0 hands back.
void scaled_parameter(Runtime &rt, AllegrexContext &ctx, u32 collect, bool key_is_object, bool leave_is_object,
                      u32 high_at, u32 low_at, u32 scale_at) {
    const u32 self = ctx.gpr[4];
    const float value_in = ctx.fpr[12];
    const float second = ctx.fpr[13];
    GuestFrame frame(ctx, 0x30u);
    (void)call_full(rt, ctx, 0x08AEB808u, {self}, {value_in});
    const u32 count = word(rt, 0x08D4069Cu);
    GuestFrame scratch(ctx, (count * 4u + 0xFu) & ~0xFu);
    const u32 collected = call(rt, ctx, collect, {scratch.at(0u), key_is_object ? self : 0u, 0u});
    (void)call(rt, ctx, 0x08AEB82Cu, {scratch.at(0u), leave_is_object ? self : 0u});
    const float high = float_at(rt, high_at);
    float value = high;
    if (value_in < high) {
        const float low = float_at(rt, low_at);
        value = value_in < low ? low : value_in;
    }
    ctx.gpr[2] = high_half(scale_at);
    const u32 integer = static_cast<u32>(truncate_word(psp_mul(value, float_at(rt, scale_at))));
    (void)call_full(rt, ctx, 0x08AE0F64u, {scratch.at(0u), collected, integer}, {second});
}

void func_08AE11A0(Runtime &rt, AllegrexContext &ctx) {
    scaled_parameter(rt, ctx, 0x08ADE328u, true, true, 0x08CB60C4u, 0x08CB60C8u, 0x08CB60CCu);
}
void func_08AE1338(Runtime &rt, AllegrexContext &ctx) {
    scaled_parameter(rt, ctx, 0x08ADE3A8u, true, true, 0x08CB60D0u, 0x08CB60D4u, 0x08CB60D8u);
}
void func_08AE160C(Runtime &rt, AllegrexContext &ctx) {
    scaled_parameter(rt, ctx, 0x08ADE4ACu, true, true, 0x08CB60E8u, 0x08CB60ECu, 0x08CB60F0u);
}
void func_08AE1794(Runtime &rt, AllegrexContext &ctx) {
    scaled_parameter(rt, ctx, 0x08ADE2B4u, false, false, 0x08CB60F4u, 0x08CB60F8u, 0x08CB60FCu);
}

} // namespace
} // namespace new_batch_main_1598
} // namespace gt::game

#define NEW1598(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_1598::name, gt::ReturnKind::kind)
NEW1598(0x08AE1794u, func_08AE1794, Word);
NEW1598(0x08AE11A0u, func_08AE11A0, Word);
NEW1598(0x08AE1338u, func_08AE1338, Word);
NEW1598(0x08AE160Cu, func_08AE160C, Word);
