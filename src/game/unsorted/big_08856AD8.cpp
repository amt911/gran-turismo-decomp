// 0x08856AD8: an Adhoc script native (a0 = result slot, a1 = pointer to the Ref holding `self`, a2 = argc,
// a3 = argv) that formats a measurement as text. `self` is cast by 0x088547C4 (-> 0x08854718) into a Ref at sp+0xC;
// its object at +0x14 (0x08854678) gives, through 0x088A5A6C, a float (sp+0x10) and a halfword (sp+0x14). With
// argc > 0, argv[0]'s vtable slot 0x3C picks the long form. The float is scaled by the unit settings at 0x08D6950C
// (0x08B48F54 value, 0x08B48CB8 unit name, 0x08B48CFC second name), truncated, and printed into a 0x80-byte frame
// buffer with 0x08B3767C (format 0x08C9E518: value, unit; or 0x08C9E520: value, unit, the halfword, second name), copied into
// a std::string (0x08B85EB8) and wrapped by 0x08A6D2D4 into a Ref that goes to the result slot. The string body
// is released unless it is the shared empty one 0x08D74FD0. 0x08A5BB7C is the null-object error stub (`jr ra`).
// f20 is saved and restored by the original (no net effect).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08856AD8 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call that also hands on v0/v1/f0 as the callee left them.
GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {},
                      std::initializer_list<float> float_arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, float_arguments);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

void func_08856AD8(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 kEmptyString = 0x08D74FD0u;
    constexpr u32 kUnits = 0x08D6950Cu;
    GuestFrame frame(ctx, 0xD0u);
    const u32 result_slot = ctx.gpr[4];
    const u32 holder = ctx.gpr[5];
    const s32 argc = static_cast<s32>(ctx.gpr[6]);
    const u32 argv = ctx.gpr[7];
    call_keep(rt, ctx, 0x088547C4u, {frame.at(0xC), holder});  // the cast of self
    const u32 self = word(rt, frame.at(0xC));
    if (self == 0u) call_keep(rt, ctx, 0x08A5BB7Cu, {0x08C9E188u});
    const u32 source = call_keep(rt, ctx, 0x08854678u, {self}).v0;
    call_keep(rt, ctx, 0x088A5A6Cu, {source, frame.at(0x10), frame.at(0x14)});
    call_keep(rt, ctx, 0x08A5B9ECu, {frame.at(0xC)});
    bool long_form = false;
    if (argc > 0) {
        const u32 object = word(rt, argv);
        if (object == 0u) call_keep(rt, ctx, 0x08A5BB7Cu, {0x08C9E14Cu});
        const u32 table = word(rt, object);
        const u32 method = word(rt, table + 0x3Cu);
        ctx.gpr[3] = table;
        ctx.gpr[2] = method;
        long_form = call_keep(rt, ctx, method, {object}).v0 != 0u;
    }
    const float value = std::bit_cast<float>(word(rt, frame.at(0x10)));
    const float scaled = call_keep(rt, ctx, 0x08B48F54u, {kUnits}, {value}).f0;
    const u32 unit = call_keep(rt, ctx, 0x08B48CB8u, {kUnits}).v0;
    const u32 whole = static_cast<u32>(ctx.fpu_float_to_word(scaled, 1u));  // trunc.w.s
    if (!long_form) {
        call_keep(rt, ctx, 0x08B3767Cu, {frame.at(0x18), 0x80u, 0x08C9E518u, whole, unit});
    } else {
        const u32 halfword = word(rt, frame.at(0x14));  // lw s1, 0x14(sp) before the call
        const u32 second = call_keep(rt, ctx, 0x08B48CFCu, {kUnits}).v0;
        call_keep(rt, ctx, 0x08B3767Cu, {frame.at(0x18), 0x80u, 0x08C9E520u, whole, unit, halfword, second});
    }
    call_keep(rt, ctx, 0x08B85EB8u, {frame.at(4), frame.at(0x18), frame.at(1)});
    call_keep(rt, ctx, 0x08A6D2D4u, {frame.at(8), frame.at(4)});
    if (result_slot != frame.at(8)) call_keep(rt, ctx, 0x08A5BAD8u, {result_slot, word(rt, frame.at(8))});
    call_keep(rt, ctx, 0x08A5B9ECu, {frame.at(8)});
    const u32 text = word(rt, frame.at(4));
    ctx.gpr[2] = kEmptyString;
    if (text - 0xCu != kEmptyString) {
        const s32 count = static_cast<s32>(call_keep(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu}).v0);
        if (count <= 0) call_keep(rt, ctx, 0x08B8542Cu, {text - 0xCu, frame.at(0)});
    }
}

} // namespace
} // namespace big_08856AD8
} // namespace gt::game

GT_DECOMP(0x08856AD8u, gt::game::big_08856AD8::func_08856AD8, gt::ReturnKind::Word);
