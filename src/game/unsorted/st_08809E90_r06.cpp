// Structured rewrites of functions from 08809E90 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08809E90_r06 {

using namespace gt::game::structured;

// When argc > 0: creates an object from args[0], places it with the scaled floats that 0x08969B98 reads from the 0x08809DBC object, then stores
// it and args[1]'s virtual +0x3C result (0 when argc < 2) at that object's +0x118 pointer. Arguments: a2 = argc, a3 = args.
void func_08809E90(Runtime &rt, AllegrexContext &ctx) {
    const s32 argc = signed_of(argument(ctx, 2));
    const u32 args = argument(ctx, 3);
    GuestFrame frame(ctx, 0x40u);
    if (argc <= 0) return;
    call(rt, ctx, 0x08809DBCu, {frame.at(4u)});
    const u32 object = word(rt, frame.at(4u));
    call(rt, ctx, guest::holder_destroy, {frame.at(4u)});
    const u32 target = word(rt, object + 0x118u);
    call(rt, ctx, 0x088297A8u, {frame.at(0u), args});
    const u32 holder = word(rt, frame.at(0u));
    if (holder == 0u) call(rt, ctx, guest::null_object_check, {0x08C98248u});
    const u32 created = call(rt, ctx, 0x088294D0u, {holder});
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
    call(rt, ctx, 0x0885F3ACu, {created, 1u});
    call(rt, ctx, 0x08969B98u, {object, frame.at(8u), frame.at(0xCu), frame.at(0x10u), frame.at(0x14u)});
    const float scale_x = float_at(rt, 0x08CDE764u);
    const float scale_y = float_at(rt, 0x08CDE760u);
    const float first = float_at(rt, frame.at(8u)) / scale_x;
    const float third = float_at(rt, frame.at(0x10u)) / scale_x;
    const float fourth = float_at(rt, frame.at(0x14u)) / scale_y;
    const float second = float_at(rt, frame.at(0xCu)) / scale_y;
    call(rt, ctx, 0x0885E314u, {created}, {first, second, third, fourth, 1.0f});
    u32 value = 0u;
    give(ctx, argc < 2 ? 1u : 0u);
    if (argc >= 2) {
        const u32 other = word(rt, args + 4u);
        if (other == 0u) call(rt, ctx, guest::null_object_check, {0x08C981FCu});
        value = call_virtual(rt, ctx, other, 0x3Cu, {other});
    }
    put(rt, target, created);
    put(rt, target + 4u, value);
}

} // namespace st_08809E90_r06
} // namespace gt::game

GT_DECOMP(0x08809E90u, gt::game::st_08809E90_r06::func_08809E90, gt::ReturnKind::Word);
