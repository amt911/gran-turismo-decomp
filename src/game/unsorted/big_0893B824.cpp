// Big function 0x0893B824 (a0 = object, a1 = mode 0/1/other, a2 = passed on, f12 = value).
// Scales the value by the mode (0: divided by the float at word(+0xC)+0x68, 1: times 100), truncates it and sets the
// byte at +0x74E of the record at word(+8) to 13 when it is too large (>= 4 for mode 0, >= 40 for mode 1); when the
// byte at +0x74A is below 13 it calls 0x0893B6EC with the value. The value times 0x38D1B717 (capped at 1.0) is stored
// at +0x744 (with 0x18 in the byte at +0x74A) when it is at least 0.2 and above the stored one (or none is stored).
// v0 is left as the original leaves it on every exit.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_0893B824 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

constexpr u32 kPrepareRecord = 0x089596B0u;  // (word(self), record byte 0)
constexpr u32 kFinishRecord = 0x0895936Cu;   // (word(self), record byte 0)
constexpr u32 kApply = 0x0893B6ECu;          // (self, mode, argument, f12 = value)

u32 byte_at(Runtime &rt, u32 address) { return rt.memory().load8(address); }
void put_byte(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
s32 signed_byte_at(Runtime &rt, u32 address) { return static_cast<std::int8_t>(rt.memory().load8(address)); }
float float_bits(u32 bits) { return std::bit_cast<float>(bits); }

// A guest call as the compiler issues it: v0 / v1 / f0 keep the callee's values.
GuestResult call_full(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                      std::initializer_list<float> floats = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

void func_0893B824(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    const u32 self = ctx.gpr[4];
    const u32 mode = ctx.gpr[5];
    const u32 argument = ctx.gpr[6];
    const float value = ctx.fpr[12];
    const u32 record = word(rt, self + 8u);
    s32 kind = signed_byte_at(rt, record + 3u);
    if (kind == 4 && mode == 0u) {
        call_full(rt, ctx, kPrepareRecord, {word(rt, self), byte_at(rt, record)});
        kind = signed_byte_at(rt, record + 3u);
    }
    if (kind == 4 && mode < 2u) call_full(rt, ctx, kFinishRecord, {word(rt, self), byte_at(rt, record)});

    float scaled = value;
    if (mode == 0u) {
        scaled = value / float_at(rt, word(rt, self + 0xCu) + 0x68u);
    } else if (mode == 1u) {
        scaled = psp_mul(value, float_bits(0x42C80000u));
    }
    const s32 whole = static_cast<s32>(ctx.fpu_float_to_word(scaled, 1u));  // trunc.w.s
    ctx.fpr[0] = std::bit_cast<float>(whole);
    if ((mode == 0u && whole >= 4) || (mode == 1u && whole >= 0x28)) put_byte(rt, record + 0x74Eu, 0xDu);

    ctx.gpr[2] = byte_at(rt, record + 0x74Au) < 0xDu ? 1u : 0u;
    ctx.fpr[12] = value;
    if (ctx.gpr[2] != 0u) call_full(rt, ctx, kApply, {self, mode, argument}, {value});

    float limited = psp_mul(value, float_bits(0x38D1B717u));
    ctx.fpr[12] = limited;
    if (!(float_bits(0x3E4CCCCDu) <= limited)) return;
    if (float_bits(0x3F800000u) < limited) limited = float_bits(0x3F800000u);
    ctx.fpr[12] = limited;
    ctx.gpr[2] = 0x18u;
    if (byte_at(rt, record + 0x74Au) != 0u && !(float_at(rt, record + 0x744u) <= limited)) return;
    put_byte(rt, record + 0x74Au, 0x18u);
    put_float(rt, record + 0x744u, limited);
}

} // namespace
} // namespace big_0893B824
} // namespace gt::game

GT_DECOMP(0x0893B824u, gt::game::big_0893B824::func_0893B824, gt::ReturnKind::Word);
