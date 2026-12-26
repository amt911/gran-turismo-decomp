// Big function 0x08A5B070 (a0 = the source object, a1 = the destination object, a2 = a pointer to the Adhoc reference
// that holds the argument object).
//
// The argument object's virtual 0x78 answers whether it is a sequence:
//   * yes: its virtual 0x7C answers the element count, limited to the word at +0x3C of the source; for each index the
//     source's buffer reference (+0x38) gives the element stride (virtual 0x120 of the referenced object), 0x08A57B54
//     builds a view of the buffer at the destination's data offset (+0x1C, or its +0x18 reference's +0xC when that is
//     zero) plus index * stride, the argument's virtual 0x84 fetches element `index` into a local reference, and the
//     view's virtual 0xF4 stores it; both references are released (0x08A5B9EC). v0 is the last release's result, or
//     (word +0x3C < count) when there is nothing to copy.
//   * no: when the argument's virtual 0xD4 answers non-zero the destination's virtual 0xE0 is called with
//     (destination, 0, argument virtual 0xDC(0), argument virtual 0xD8()); v0 is its result.
// A null reference reports through 0x08A5BB7C and goes on (that function does nothing).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08A5B070 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

constexpr u32 kNullReport = 0x08A5BB7Cu;
constexpr u32 kMakeView = 0x08A57B54u;   // (out reference, buffer reference, data reference, address)
constexpr u32 kRelease = 0x08A5B9ECu;
constexpr u32 kArgumentName = 0x08CAFB14u;
constexpr u32 kBufferName = 0x08CAFB04u;
constexpr u32 kDataName = 0x08CAFB0Cu;
constexpr u32 kViewName = 0x08CAFBB4u;

// A guest `jal` with its argument registers set as the original sets them before it; v0 is the callee's (a callee
// that never writes v0 hands the caller's current one on).
u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments = {}) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, address, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

// `lw v0, slot(vtable); jalr v0` with its argument registers set (a callee that never writes v0 returns its own address).
u32 virtual_call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_indirect(rt, ctx, target, arguments);
}

// The reference's object, reporting a null one (0x08A5BB7C does nothing, the original loads through it all the same).
u32 object_of(Runtime &rt, AllegrexContext &ctx, u32 reference, u32 name) {
    const u32 object = word(rt, reference);
    if (object == 0u) call_set(rt, ctx, kNullReport, {name});
    return object;
}

} // namespace
} // namespace big_08A5B070
} // namespace gt::game

#define BIG08A5B070(address, name, kind) GT_DECOMP(address, gt::game::big_08A5B070::name, gt::ReturnKind::kind)
