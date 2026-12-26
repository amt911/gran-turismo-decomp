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

} // namespace
} // namespace big_0893B824
} // namespace gt::game

