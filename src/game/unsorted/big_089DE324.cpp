// 0x089DE324: resizes one of two vectors of float pairs to an Adhoc list's length and fills it. Written by hand from tools.disasm.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_089DE324 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using s32 = std::int32_t;
using u32 = std::uint32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// A `lw v1, 0(vtable); lw v0, slot(v1); jalr v0` call: v1 keeps the vtable and v0 the slot's address before the call,
// so a callee that never writes v0 answers its own address (as the original's caller then sees it).
GuestResult call_virtual_full(Runtime &rt, AllegrexContext &ctx, u32 object, u32 offset, std::initializer_list<u32> arguments) {
    const u32 table = word(rt, object);
    const u32 function = word(rt, table + offset);
    ctx.gpr[3] = table;
    const u32 value = call_indirect(rt, ctx, function, arguments);
    return GuestResult{value, ctx.fpr[0], ctx.gpr[3], ctx.gpr[5]};
}
u32 call_virtual(Runtime &rt, AllegrexContext &ctx, u32 object, u32 offset, std::initializer_list<u32> arguments) {
    return call_virtual_full(rt, ctx, object, offset, arguments).v0;
}

// A virtual call whose answer is a float in $f0 (the slot the original then stores with swc1).
float call_virtual_value(Runtime &rt, AllegrexContext &ctx, u32 object, u32 offset, std::initializer_list<u32> arguments) {
    (void)call_virtual(rt, ctx, object, offset, arguments);
    return ctx.fpr[0];
}

} // namespace
} // namespace big_089DE324
} // namespace gt::game

