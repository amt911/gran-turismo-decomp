// 0x08A3FE08 (a0 = result Ref slot, a1 = pointer to the Ref holding the source object): clones an object. The source is
// cast to its class by 0x08A3F76C -> 0x08A3F320 (class getter 0x08A3E9A4, a null Ref sends the error 0x08A5BB7C), a new
// 0x108-byte object is built into the second Ref by 0x08A3F988, the source's member at +0x14 has its vtable method +0x10
// called and the answer becomes the new object's +0x14, and the 0xED bytes at +0x18 are copied across (a word loop when
// both addresses are 4-aligned, else a halfword loop; the result is the same bytes). The new object goes to the result
// slot through 0x08A5BAD8 and both temporary Refs are released. The 0x08A5BB7C stub is a `jr ra` that leaves v0/v1/f0
// alone, so every call goes through call_keep.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08A3FE08 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

} // namespace
} // namespace big_08A3FE08
} // namespace gt::game

