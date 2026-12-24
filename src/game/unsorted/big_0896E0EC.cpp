// 0x0896E0EC (a0 = result holder, a1 = a pointer to the Ref holding `self`, a2 = argc, a3 = argv): an Adhoc native that reads or writes the four floats
// (a vec4) of the object 0x08969244 hands back:
//   * argc == 0: the object's four floats (0x0896B260 into the frame) are returned as a new Adhoc array of four
//     Float objects (0x08A98C1C, element k = 0x08A87EEC(float k) assigned with 0x08A5BAD8);
//   * argc == 1: argv[0] is cast to an array (0x08A98674); its four elements are asked for their float (vtable
//     slot 0x54) and the vec4 is stored in the object (0x0896B324);
//   * any other argc does nothing.
// A null element or object sends the error 0x08A5BB7C. Every Ref in the frame is destroyed with 0x08A5B9EC; the
// return is the last call's v0.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_0896E0EC {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

constexpr u32 kGetObjectRef = 0x08969244u;
constexpr u32 kReadVector = 0x0896B260u;
constexpr u32 kWriteVector = 0x0896B324u;
constexpr u32 kNullCheck = 0x08A5BB7Cu;
constexpr u32 kNewArray = 0x08A98C1Cu;
constexpr u32 kCastToArray = 0x08A98674u;
constexpr u32 kNewFloatObject = 0x08A87EECu;
constexpr u32 kAssign = 0x08A5BAD8u;
constexpr u32 kDestroy = 0x08A5B9ECu;
constexpr u32 kObjectText = 0x08CA2880u;
constexpr u32 kElementText = 0x08CA2878u;
constexpr u32 kToFloatSlot = 0x54u;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

} // namespace
} // namespace big_0896E0EC
} // namespace gt::game

