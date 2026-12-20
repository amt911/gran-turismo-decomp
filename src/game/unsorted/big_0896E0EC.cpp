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

void func_0896E0EC(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x50u);
    const u32 result = ctx.gpr[4];
    const u32 self_ref = ctx.gpr[5];
    const s32 argc = static_cast<s32>(ctx.gpr[6]);
    const u32 argv = ctx.gpr[7];
    const u32 object_ref = frame.at(0x10u);
    const u32 array_ref = frame.at(0x14u);
    const u32 vector = frame.at(0x18u);
    (void)call(rt, ctx, kGetObjectRef, {object_ref, self_ref});
    if (argc == 0) {
        u32 object = word(rt, object_ref);
        if (object == 0u) (void)call(rt, ctx, kNullCheck, {kObjectText});
        (void)call(rt, ctx, kReadVector, {vector, object});
        (void)call(rt, ctx, kNewArray, {array_ref, 4u});
        static constexpr u32 kTemps[4] = {0x0Cu, 0x08u, 0x04u, 0x00u};
        for (u32 k = 0u; k != 4u; ++k) {
            const u32 value_bits = word(rt, vector + 4u * k);
            const u32 slot = word(rt, word(rt, array_ref) + 0x14u) + 4u * k;
            const u32 temp = frame.at(kTemps[k]);
            const GuestResult made = call_guest(rt, ctx, kNewFloatObject, {temp}, {std::bit_cast<float>(value_bits)});
            ctx.gpr[2] = made.v0;
            if (slot != temp) (void)call(rt, ctx, kAssign, {slot, word(rt, temp)});
            (void)call(rt, ctx, kDestroy, {temp});
        }
        if (result != array_ref) (void)call(rt, ctx, kAssign, {result, word(rt, array_ref)});
        (void)call(rt, ctx, kDestroy, {array_ref});
    } else if (argc == 1) {
        (void)call(rt, ctx, kCastToArray, {array_ref, argv});
        for (u32 k = 0u; k != 4u; ++k) rt.memory().store32(vector + 4u * k, 0u);
        for (u32 k = 0u; k != 4u; ++k) {
            const u32 element = word(rt, word(rt, word(rt, array_ref) + 0x14u) + 4u * k);
            if (element == 0u) (void)call(rt, ctx, kNullCheck, {kElementText});
            const GuestResult number = call_indirect(rt, ctx, word(rt, word(rt, element) + kToFloatSlot), {element}, {});
            rt.memory().store32(vector + 4u * k, std::bit_cast<u32>(number.f0));
        }
        u32 object = word(rt, object_ref);
        if (object == 0u) (void)call(rt, ctx, kNullCheck, {kObjectText});
        (void)call(rt, ctx, kWriteVector, {object, vector});
        (void)call(rt, ctx, kDestroy, {array_ref});
    }
    (void)call(rt, ctx, kDestroy, {object_ref});
}

} // namespace
} // namespace big_0896E0EC
} // namespace gt::game

GT_DECOMP(0x0896E0ECu, gt::game::big_0896E0EC::func_0896E0EC, gt::ReturnKind::Word);
