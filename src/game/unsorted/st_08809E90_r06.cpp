// Structured rewrites of functions from 08809E90 on, in address order (each was a register-style body before; same address, same behaviour).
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
GT_FUNCTION(0x08809E90u, MRenderControl_begin, Void, (Game &game, u32, u32 a1, s32 argc, Ptr<Object_08809E90_3> args)) {
    Frame frame(game, 0x40u);
    if (argc <= 0) return;
    func_08809DBC(game, frame.at(4u), a1);
    const Ptr<Object_08809E90_object> object = word(game, frame.at(4u));
    gt_core_holder_destroy(game, frame.at(4u));
    const Ptr<Object_08809E90_target> target = object->f118;
    func_088297A8(game, frame.at(0u), pointer_cast<Object_088296FC_1>(args));
    const Ptr<Object_0881B068> holder = word(game, frame.at(0u));
    if (holder == 0u) gt_core_null_object_check(game);
    const Ptr<Object_0885F3AC> created = func_088294D0(game, holder);
    gt_core_holder_destroy(game, frame.at(0u));
    func_0885F3AC(game, created, 1u);
    func_08969B98(game, pointer_cast<Object_08965BE0>(object), frame.at(8u), frame.at(0xCu), frame.at(0x10u), frame.at(0x14u));
    const float scale_x = float_at(game, 0x08CDE764u);
    const float scale_y = float_at(game, 0x08CDE760u);
    const float first = float_at(game, frame.at(8u)) / scale_x;
    const float third = float_at(game, frame.at(0x10u)) / scale_x;
    const float fourth = float_at(game, frame.at(0x14u)) / scale_y;
    const float second = float_at(game, frame.at(0xCu)) / scale_y;
    func_0885E314(game, created, first, second, third, fourth, 1.0f);
    u32 value = 0u;
    if (argc >= 2) {
        const u32 other = args->f4;
        if (other == 0u) gt_core_null_object_check(game);
        value = call_virtual(game, other, 0x3Cu, {other}).v0;
    }
    target->f0 = created;
    target->f4 = value;
}

} // namespace gt::game
