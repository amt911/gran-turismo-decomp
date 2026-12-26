// 0x08C51058: synthetic-shape verified draft (equiv drafts, fixed against the asm). See config/synth_shapes.txt for the shapes.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"
#include <cstdint>
#include <initializer_list>
#include <bit>

namespace gt::game {
namespace big_08C51058 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}
u32 byte_at(Runtime &rt, u32 address) { return rt.memory().load8(address); }
void put_byte(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
bool less(u32 left, u32 right) { return static_cast<s32>(left) < static_cast<s32>(right); }

} // namespace
} // namespace big_08C51058
} // namespace gt::game

