// 0x0884B224 (an Adhoc native: a0 = the result holder, a1 = a pointer to the Ref holding `self`, cast to its class by
// 0x08847008): builds the Adhoc array of six Int values that describes one record
// of the object 0x08847008 hands back (0x08846E50 reads its record; 0x088D4E4C, 0x088D4EC8 and 0x088D4F2C each answer
// a number for index 0 and for index 1):
//   * the array is created with 6 elements (0x08A98C1C, Ref in the frame at +0x1C);
//   * element k (k = 0..5) = Int(value k), with the values in the order 4E4C(0), 4E4C(1), 4EC8(0), 4EC8(1),
//     4F2C(0), 4F2C(1): each Int is built in a frame Ref (0x08A85B1C), assigned into the element slot
//     (0x08A5BAD8) and destroyed (0x08A5B9EC);
//   * the result holder receives the array object. The return is the last call's v0.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_0884B224 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

constexpr u32 kGetObjectRef = 0x08847008u;
constexpr u32 kRecordOf = 0x08846E50u;
constexpr u32 kValueA = 0x088D4E4Cu;
constexpr u32 kValueB = 0x088D4EC8u;
constexpr u32 kValueC = 0x088D4F2Cu;
constexpr u32 kNullCheck = 0x08A5BB7Cu;
constexpr u32 kNewArray = 0x08A98C1Cu;
constexpr u32 kNewIntObject = 0x08A85B1Cu;
constexpr u32 kAssign = 0x08A5BAD8u;
constexpr u32 kDestroy = 0x08A5B9ECu;
constexpr u32 kObjectText = 0x08C9CBBCu;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// element `offset` of the array behind `array_ref` = Int(value); the slot address is read before the Int is built.
void set_element(Runtime &rt, AllegrexContext &ctx, u32 temp, u32 array_ref, u32 offset, u32 value) {
    const u32 storage = word(rt, word(rt, array_ref) + 0x14u);
    (void)call(rt, ctx, kNewIntObject, {temp, value});
    const u32 element = storage + offset;
    if (element != temp) (void)call(rt, ctx, kAssign, {element, word(rt, temp)});
    (void)call(rt, ctx, kDestroy, {temp});
}

void func_0884B224(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x60u);
    const u32 result = ctx.gpr[4];
    const u32 self_ref = ctx.gpr[5];
    const u32 object_ref = frame.at(0x18u);
    (void)call(rt, ctx, kGetObjectRef, {object_ref, self_ref});
    u32 object = word(rt, object_ref);
    if (object == 0u) (void)call(rt, ctx, kNullCheck, {kObjectText});
    object = call(rt, ctx, kRecordOf, {object});
    (void)call(rt, ctx, kDestroy, {object_ref});
    u32 values[6];
    values[0] = call(rt, ctx, kValueA, {object, 0u});
    values[1] = call(rt, ctx, kValueA, {object, 1u});
    values[2] = call(rt, ctx, kValueB, {object, 0u});
    values[3] = call(rt, ctx, kValueB, {object, 1u});
    values[4] = call(rt, ctx, kValueC, {object, 0u});
    values[5] = call(rt, ctx, kValueC, {object, 1u});
    const u32 array_ref = frame.at(0x1Cu);
    (void)call(rt, ctx, kNewArray, {array_ref, 6u});
    static constexpr u32 kTemps[6] = {0x14u, 0x10u, 0x0Cu, 0x08u, 0x04u, 0x00u};
    for (u32 k = 0u; k != 6u; ++k) set_element(rt, ctx, frame.at(kTemps[k]), array_ref, 4u * k, values[k]);
    if (result != array_ref) (void)call(rt, ctx, kAssign, {result, word(rt, array_ref)});
    (void)call(rt, ctx, kDestroy, {array_ref});
}

} // namespace
} // namespace big_0884B224
} // namespace gt::game

GT_DECOMP(0x0884B224u, gt::game::big_0884B224::func_0884B224, gt::ReturnKind::Word);
