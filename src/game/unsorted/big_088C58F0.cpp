// 0x088C58F0 (a0 = the collision object, a1 / a2 = two float outputs, a3 = a third float output, t0 / t1 / t2 = three word
// outputs, $f12-$f15 = x / y / z / angle, plus two words on the caller's stack top): a ground-patch probe. It
// initialises a 0x30-byte query record (0x089545BC) at sp+0x18 with the point (x, z, -y) and the two stack words as the
// record's id pair, asks the object's virtual at slot 8 to fill it, and (when the record's flag byte +0x2C is clear)
// takes the centre height (+0xC), the surface kind (0x08954618) and a type byte from it. The four corners of a patch
// of half-size 0.5 rotated by the angle (sin and cos through 0x08B49CC8 / 0x08B499B8) are then queried with
// 0x088C5834 (each answers a hit flag at sp+0/4/8/0xC and a height); depending on which corners hit, the two height
// differences are turned into slopes with 0x08B4A430 and stored. v0 = 1 when both slopes were produced, else 0.
// Written by hand from tools.disasm (draft reps-088C58F0-1).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_088C58F0 {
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
    ctx.gpr[5] = result.a1;  // a1 as the callee left it: a later call the original makes without setting a1 reads it
    return result.v0;
}
GuestResult call_result(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    ctx.gpr[5] = result.a1;
    return result;
}
// A `lw v0, slot(vtable); jalr v0` call: the callee starts with v0 = its own address and v1 = the vtable.
u32 call_slot(Runtime &rt, AllegrexContext &ctx, u32 vtable, u32 target, std::initializer_list<u32> arguments) {
    ctx.gpr[2] = target;
    ctx.gpr[3] = vtable;
    return call(rt, ctx, target, arguments);
}

float call_float(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                 std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    ctx.gpr[5] = result.a1;
    return result.f0;
}

} // namespace
} // namespace big_088C58F0
} // namespace gt::game

