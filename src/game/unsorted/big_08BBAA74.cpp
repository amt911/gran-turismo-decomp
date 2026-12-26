// 0x08BBAA74 (a0 = self, a1 = actor), rewritten from the asm. Returns 0 when self[8] (the world) is null. Else
// 0x08B56790(1, frame + 0x3C, 0, 0) and 0x08B55140(0x65, 0xD, frame + 0xC); scale = the float at 0x08CE9ECC, its square
// the limit base; pos = 0x08AF26F0(actor), dir = 0x08AF2724(actor), value = world[0x68] -> 0x08AF8904(world, value).
// For each of the count (virtual slot 8 of self[0xC]) elements, slot 0xC(list, index, frame + 0x1C) fills a half at
// frame + 0x1C, a box pointer at frame + 0x20 and a point pointer at frame + 0x24. The record is
// *(world[0xA4] + 4 * half(world[0x30] + 96 * element + 0x2C)); the element is skipped when limit * radius^2 < the
// squared distance of the point to pos, or when the dot product of the offset with dir is below radius * -2. A passing
// element runs the transform calls (0x08B4B114, 0x08AF52E4 ... 0x08AF9E88) and always the closing set (0x08B569A0,
// 0x08B566BC, 0x08B56364, 0x08AF9E88, 0x08B56940). Last 0x08AF8434(world); v0 is that call's.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08BBAA74 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

GuestResult call_f(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                   std::initializer_list<float> floats = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    return call_f(rt, ctx, target, arguments).v0;
}

s32 half_s(Runtime &rt, u32 address) { return static_cast<std::int16_t>(rt.memory().load16(address)); }

} // namespace
} // namespace big_08BBAA74
} // namespace gt::game

