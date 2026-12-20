// 0x08850958 (a0 = the Adhoc result holder, a1 = unused, a2 = argc, a3 = argv): an Adhoc native taking two arguments,
// a value object (argv[0]) and an Adhoc array (argv[1], cast to its class by 0x08A98674 -> 0x08A985C8). The value's
// virtual method +0x3C answers the point count; the array's 11 elements each answer a halfword through their virtual
// method +0x3C and fill shorts[1..11] (shorts[0] is zero). 0x08949730(count, shorts, lows, highs) derives two 12-short
// tables from them (a scaled copy and a running minimum / maximum); both are boxed with 0x08A85B1C into two new 12-element
// arrays (0x08A98C1C), the two arrays go into a new 2-element array (0x08A98C1C) and that array is assigned to the
// result holder. The 0x08A5BB7C error stub is a `jr ra`, so a null object goes on and faults reading through null.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08850958 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

// Virtual method +0x3C of `object` (a0 = the object): the original loads the target into v0 and the table into v1.
u32 call_value(Runtime &rt, AllegrexContext &ctx, u32 object) {
    const u32 table = word(rt, object);
    const u32 target = word(rt, table + 0x3Cu);
    ctx.gpr[2] = target;
    ctx.gpr[3] = table;
    return call(rt, ctx, target, {object});
}

// `if (slot != &source) slot = source` for an Adhoc Ref: 0x08A5BAD8(slot, the Ref's object).
void assign(Runtime &rt, AllegrexContext &ctx, u32 slot, u32 source) {
    if (slot != source) call(rt, ctx, 0x08A5BAD8u, {slot, word(rt, source)});
}

void func_08850958(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0xA0u);
    const u32 argv = ctx.gpr[7];
    put(rt, frame.at(0x60u), ctx.gpr[4]);
    u32 object = word(rt, argv);
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9D394u});
    const u32 count = call_value(rt, ctx, object);
    call(rt, ctx, 0x08A98674u, {frame.at(0x8u), argv + 4u});
    const u32 shorts = frame.at(0x18u);
    rt.memory().store16(shorts, 0u);
    for (u32 index = 0u; index < 11u; ++index) {
        object = word(rt, word(rt, word(rt, frame.at(0x8u)) + 0x14u) + index * 4u);
        if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9D394u});
        const u32 value = call_value(rt, ctx, object);
        rt.memory().store16(shorts + 2u + index * 2u, value & 0xFFFFu);
    }
    const u32 lows = frame.at(0x30u);
    const u32 highs = frame.at(0x48u);
    call(rt, ctx, 0x08949730u, {count, shorts, lows, highs});

    const u32 low_array = frame.at(0xCu);
    const u32 high_array = frame.at(0x10u);
    call(rt, ctx, 0x08A98C1Cu, {low_array, 12u});
    call(rt, ctx, 0x08A98C1Cu, {high_array, 12u});
    const u32 box_low = frame.at(0x4u);
    const u32 box_high = frame.at(0x0u);
    for (u32 index = 0u; index < 11u; ++index) {
        const u32 offset = index * 2u;
        u32 slot = word(rt, word(rt, low_array) + 0x14u);
        const u32 low = static_cast<u32>(static_cast<std::int32_t>(static_cast<std::int16_t>(rt.memory().load16(lows + offset + 2u))));
        call(rt, ctx, 0x08A85B1Cu, {box_low, low});
        slot += offset * 2u;
        assign(rt, ctx, slot, box_low);
        call(rt, ctx, 0x08A5B9ECu, {box_low});

        slot = word(rt, word(rt, high_array) + 0x14u);
        const u32 high = static_cast<u32>(static_cast<std::int32_t>(static_cast<std::int16_t>(rt.memory().load16(highs + offset + 2u))));
        call(rt, ctx, 0x08A85B1Cu, {box_high, high});
        slot += offset * 2u;
        assign(rt, ctx, slot, box_high);
        call(rt, ctx, 0x08A5B9ECu, {box_high});
    }

    const u32 pair = frame.at(0x14u);
    call(rt, ctx, 0x08A98C1Cu, {pair, 2u});
    const u32 elements = word(rt, word(rt, pair) + 0x14u);
    assign(rt, ctx, elements, low_array);
    assign(rt, ctx, word(rt, word(rt, pair) + 0x14u) + 4u, high_array);
    assign(rt, ctx, word(rt, frame.at(0x60u)), pair);
    call(rt, ctx, 0x08A5B9ECu, {pair});
    call(rt, ctx, 0x08A5B9ECu, {high_array});
    call(rt, ctx, 0x08A5B9ECu, {low_array});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0x8u)});
}

} // namespace
} // namespace big_08850958
} // namespace gt::game

GT_DECOMP(0x08850958u, gt::game::big_08850958::func_08850958, gt::ReturnKind::Word);
