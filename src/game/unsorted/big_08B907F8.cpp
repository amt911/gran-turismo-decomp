// 0x08B907F8: constructor of the 0x46A8-byte object that owns the scheduler lists at +0x4584 (a0 = the object).
// Written from tools.disasm as structured C: base constructor 0x08AD023C, the two vtables, the fixed words, one member
// construction per sub-object, four function-local singletons appended to the list at +0x4584, two vector reserves.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08B907F8 {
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
void put_byte(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
void put_half(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }

} // namespace
} // namespace big_08B907F8
} // namespace gt::game

