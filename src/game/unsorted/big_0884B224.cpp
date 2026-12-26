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

} // namespace
} // namespace big_0884B224
} // namespace gt::game

