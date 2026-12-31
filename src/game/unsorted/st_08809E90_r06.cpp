// Structured rewrites of functions from 08809E90 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CDE.hpp"
#include "gt/types/0880.hpp"
#include "gt/functions/0880.hpp"
#include "gt/functions/0882.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// When argc > 0: creates an object from args[0], places it with the scaled floats that 0x08969B98 reads from the 0x08809DBC object, then stores
// it and args[1]'s virtual +0x3C result (0 when argc < 2) at that object's +0x118 pointer. Arguments: a2 = argc, a3 = args.
GT_FUNCTION(0x08809E90u, MRenderControl_begin, Void, (Game &game, u32, u32 source, s32 argc, Ptr<Object_08809E90_3> args)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(float, local_8, 8u);
    GT_LOCAL(float, local_C, 0xCu);
    GT_LOCAL(float, local_10, 0x10u);
    GT_LOCAL(float, local_14, 0x14u);
    if (argc <= 0) return;
    mRenderControl_holder_from(game, address_of(local_4), source);
    const Ptr<Object_08809E90_object> object = local_4;
    gt_core_holder_destroy(game, &local_4);
    const Ptr<Object_08809E90_target> target = object->target;
    mOrganizer_holder_from(game, &local_0, pointer_cast<Object_088296FC_1>(args));
    const Ptr<Object_0881B068> holder = local_0;
    if (holder == 0u) gt_core_null_object_check(game);
    const Ptr<Object_0885F3AC> created = func_088294D0(game, holder);
    gt_core_holder_destroy(game, &local_0);
    func_0885F3AC(game, created, 1u);
    get_screen_box(game, pointer_cast<Object_08965BE0>(object), &local_8, &local_C, &local_10, &local_14);
    const float scale_x = g_default_width;
    const float scale_y = g_default_height;
    const float first = local_8 / scale_x;
    const float third = local_10 / scale_x;
    const float fourth = local_14 / scale_y;
    const float second = local_C / scale_y;
    func_0885E314(game, created, first, second, third, fourth, 1.0f);
    u32 value = 0u;
    if (argc >= 2) {
        const u32 other = args->f4;
        if (other == 0u) gt_core_null_object_check(game);
        value = call_virtual(game, other, 0x3Cu, {other}).v0;
    }
    target->created_object = created;
    target->f4 = value;
}

} // namespace gt::game
