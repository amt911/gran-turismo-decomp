// Big function 0x08830BFC: an Adhoc native taking (a0 = the result slot, a1 = a pointer to the Ref holding `self`,
// a2 = argc, a3 = argv, an array of Refs).
//
// 0x088297A8 casts the Ref to its class (null reports through 0x08A5BB7C) and 0x088294D0 reads the field +0x18 of the
// object (the viewer the call works on). With two or more arguments the second is asked for a number through its
// virtual slot +0x3C (the "count"); with one it stays zero; with none the first argument is not looked at. When the first
// Ref holds an object, 0x08847008 casts it and 0x08846E50 reads its field +0x14, which goes to 0x08860500 together with
// 0 and `count != 0`; otherwise 0x08860500 gets 0, 1 and `count != 0`. The answer becomes a boxed bool (0x08A85B1C),
// which is assigned to the result slot (0x08A5BAD8) before the local Refs are released (0x08A5B9EC).
// v0 is the last call's (0x08A5B9EC on the local result), as the original's epilogue leaves it.

#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08830BFC {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

GuestResult call_set(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments = {}) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, address, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

constexpr u32 kCastToSelf = 0x088297A8u;
constexpr u32 kViewer = 0x088294D0u;
constexpr u32 kCastToHolder = 0x08847008u;
constexpr u32 kHolderValue = 0x08846E50u;
constexpr u32 kApply = 0x08860500u;
constexpr u32 kBoxBool = 0x08A85B1Cu;
constexpr u32 kAssignRef = 0x08A5BAD8u;
constexpr u32 kReleaseRef = 0x08A5B9ECu;
constexpr u32 kNullRef = 0x08A5BB7Cu;

} // namespace

void func_08830BFC(Runtime &rt, AllegrexContext &ctx) {
    const u32 result_slot = ctx.gpr[4];
    const u32 self_ref = ctx.gpr[5];
    const s32 argc = static_cast<s32>(ctx.gpr[6]);
    const u32 argv = ctx.gpr[7];
    GuestFrame frame(ctx, 0x30u);
    const u32 result = frame.at(0u);  // the boxed result
    const u32 holder = frame.at(4u);  // the first argument cast
    const u32 self = frame.at(8u);    // `self` cast

    (void)call_set(rt, ctx, kCastToSelf, {self, self_ref, static_cast<u32>(argc), argv});
    if (word(rt, self) == 0u) (void)call_set(rt, ctx, kNullRef, {0x08C9A2F8u});
    const u32 viewer = call_set(rt, ctx, kViewer, {word(rt, self)}).v0;
    (void)call_set(rt, ctx, kReleaseRef, {self});

    u32 count = 0u;
    if (argc >= 2) {
        const u32 second = word(rt, argv + 4u);
        if (second == 0u) (void)call_set(rt, ctx, kNullRef, {0x08C9A2B4u});
        count = call_set(rt, ctx, word(rt, word(rt, second) + 0x3Cu), {second}).v0;
    }

    u32 answer;
    if (argc > 0 && word(rt, argv) != 0u) {
        (void)call_set(rt, ctx, kCastToHolder, {holder, argv});
        if (word(rt, holder) == 0u) (void)call_set(rt, ctx, kNullRef, {0x08C9A30Cu});
        const u32 value = call_set(rt, ctx, kHolderValue, {word(rt, holder)}).v0;
        answer = call_set(rt, ctx, kApply, {viewer, value, 0u, count != 0u ? 1u : 0u}).v0;
        (void)call_set(rt, ctx, kReleaseRef, {holder});
    } else {
        answer = call_set(rt, ctx, kApply, {viewer, 0u, 1u, count != 0u ? 1u : 0u}).v0;
    }

    (void)call_set(rt, ctx, kBoxBool, {result, answer != 0u ? 1u : 0u});
    if (result_slot != result) (void)call_set(rt, ctx, kAssignRef, {result_slot, word(rt, result)});
    (void)call_set(rt, ctx, kReleaseRef, {result});
}

} // namespace big_08830BFC
} // namespace gt::game

GT_DECOMP(0x08830BFCu, gt::game::big_08830BFC::func_08830BFC, gt::ReturnKind::Word);
