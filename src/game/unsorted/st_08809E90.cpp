// Structured rewrites of functions from 08809E90 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08809E90 {

using namespace gt::game::structured;

// Initialises the object from option: clears four words at +0xC, stores 0x08969244(option) at +0xC, then builds three member
// objects (0x08A7BFD0 with the literals 0x08C98400 / 08 / 10) into +0x10, +0x14 and +0x18 and marks +8 ready (1).
void func_0880B184(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 option = argument(ctx, 2);
    GuestFrame frame(ctx, 0x40u);
    for (u32 i = 0u; i < 4u; ++i) put(rt, self + 0xCu + i * 4u, 0u);
    const u32 name_holder = frame.at(0xCu);
    const u32 text = frame.at(0x10u);
    call(rt, ctx, 0x08969244u, {name_holder, option});
    const u32 first = word(rt, frame.at(0xCu));
    call(rt, ctx, guest::holder_destroy, {name_holder});
    put(rt, self + 0xCu, first);
    // One entry: the literal lives in its own stack slot, and the member is stored before the literal is released.
    auto build = [&](u32 literal, u32 string_address, u32 object, u32 member) {
        call(rt, ctx, 0x08A69B3Cu, {literal, string_address});
        call(rt, ctx, 0x08969160u, {text});
        call(rt, ctx, 0x08A7BFD0u, {object, text, literal});
        const u32 value = word(rt, text);
        call(rt, ctx, guest::holder_destroy, {text});
        put(rt, self + member, value);
        call(rt, ctx, 0x08A69D68u, {literal});
    };
    build(frame.at(8u), 0x08C98400u, first, 0x10u);
    const u32 second = word(rt, self + 0x10u);
    build(frame.at(4u), 0x08C98408u, second, 0x14u);
    build(frame.at(0u), 0x08C98410u, second, 0x18u);
    put8(rt, self + 8u, 1u);
    give(ctx, 1u);
}

} // namespace st_08809E90
} // namespace gt::game

GT_DECOMP(0x0880B184u, gt::game::st_08809E90::func_0880B184, gt::ReturnKind::Word);
