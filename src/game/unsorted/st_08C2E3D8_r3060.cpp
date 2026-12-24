// Structured rewrites of functions from 08C2E3D8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C2E3D8_r3060 {

using namespace gt::game::structured;

// Calls two member-function pointers kept in `holder` (the second on what the first returns), converts the string they make
// and stores it in `output`. `block` points to the object of the first call; the last two arguments go to 0x08AA27A4.
void func_08C2E3D8(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = argument(ctx, 0);
    const u32 output = argument(ctx, 1);
    const u32 block = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    const u32 input = frame.at(0xCu);
    call(rt, ctx, 0x08AA27A4u, {input, argument(ctx, 4), block, argument(ctx, 3)});

    // A member pointer: bit 0 of the second word marks a virtual function, the rest is the offset of `this`.
    const u32 getter_step = word(rt, holder + 0x18u);
    const u32 base = word(rt, block);
    u32 getter = word(rt, holder + 0x14u);
    const u32 getter_this = base + static_cast<u32>(signed_of(getter_step) >> 1);
    const u32 getter_slot = getter;
    if ((getter_step & 1u) != 0u) getter = word(rt, word(rt, getter_this) + getter_slot);
    const u32 object = call_pointer(rt, ctx, getter, {getter_this, getter_slot});

    const u32 maker_step = word(rt, holder + 0x20u);
    const u32 maker_this = object + static_cast<u32>(signed_of(maker_step) >> 1);
    u32 maker;
    if ((maker_step & 1u) != 0u) {
        maker = word(rt, word(rt, maker_this) + word(rt, holder + 0x1Cu));
        give(ctx, maker_this);
    } else {
        maker = word(rt, holder + 0x1Cu);
        give(ctx, 0u);
    }
    const u32 made = frame.at(4u);
    const u32 converted = frame.at(8u);
    call(rt, ctx, maker, {made, maker_this, input});
    call(rt, ctx, 0x08C2DC0Cu, {converted, made});

    const u32 value = word(rt, converted);
    if (output != converted) call(rt, ctx, guest::holder_reset, {output, value});
    call(rt, ctx, guest::holder_destroy, {converted, value});
    call(rt, ctx, guest::holder_destroy, {made});

    // The input string is released unless it is the shared empty one.
    const u32 text = word(rt, input);
    const u32 header = text - 0xCu;
    give(ctx, 0x08D74FD0u);
    if (header != 0x08D74FD0u) {
        if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0)
            call(rt, ctx, 0x08B8542Cu, {header, frame.at(0u)});
    }
}

} // namespace st_08C2E3D8_r3060
} // namespace gt::game

GT_DECOMP(0x08C2E3D8u, gt::game::st_08C2E3D8_r3060::func_08C2E3D8, gt::ReturnKind::Word);
