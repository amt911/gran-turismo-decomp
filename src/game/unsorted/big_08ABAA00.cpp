// 0x08ABAA00 (a0 = object): under the recursive lock at +0x14 (0x08B34888 / 0x08B34B24), copies the flags of the
// global list at 0x08CFFA54 (sizes at +0x14 and +0x18) into a freshly allocated byte buffer and calls the object's
// virtual +0x28 with the list item (0x08C3C3C8) of every zero flag; then clears the pointer at +0x40 and, when it
// was set, resets the byte at +0x4C, unlocks and tail-calls 0x08B1B99C with that pointer.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08ABAA00 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

} // namespace
} // namespace big_08ABAA00
} // namespace gt::game

