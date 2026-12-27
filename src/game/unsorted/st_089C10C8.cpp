// Structured rewrites of functions from 089C10C8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0896.hpp"
#include "gt/types/089C.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// When count (a2) is 2 or more, builds three smart pointers (one by itself, one from source (a3), one from source+4), checks
// the first and third for null, passes them to 0x089C1440 and destroys them.
GT_FUNCTION(0x089C151Cu, MMovieFace_load, Void, (Game &game, u32, u32 a1, s32 count, Ptr<Object_089C151C_3> source)) {
    if (count < 2) return;
    Frame frame(game, 0x30u);
    const u32 first_holder = frame.at(0u);
    const u32 second_holder = frame.at(4u);
    const u32 third_holder = frame.at(8u);
    func_089BEE4C(game, first_holder, a1);
    func_089AB370(game, second_holder, pointer_cast<Object_089AB2C4_1>(source));
    func_08A6C410(game, third_holder, address_of(source->f4));
    const Ptr<Object_089C1440> first = word(game, first_holder);
    if (first == 0u) gt_core_null_object_check(game);
    const Ptr<Object_08A6BFFC> third = word(game, third_holder);
    const u32 second = word(game, second_holder);
    if (third == 0u) gt_core_null_object_check(game);
    const Ptr<u8> converted = func_08A6BFFC(game, third);
    func_089C1440(game, first, second, converted);
    gt_core_holder_destroy(game, third_holder);
    gt_core_holder_destroy(game, second_holder);
    gt_core_holder_destroy(game, first_holder);
}

// Jumps to 0x089C17B4 with (1, 0xFFFF).
GT_FUNCTION(0x089C19DCu, func_089C19DC, Word, (Game &game)) {
    return func_089C17B4(game, 1u, 0xFFFFu);
}

// Calls 0x089C1A1C on the object (a0) with its field at +0x90 and the float at +0xA0.
GT_FUNCTION(0x089C1AD4u, func_089C1AD4, Void, (Game &game, Ptr<Object_089C172C> object)) {
    func_089C1A1C(game, object, address_of(object->f90), object->fA0);
}

// Asks 0x08C00754 for its record; when the record's word at +0x14 is zero, jumps to 0x08A10154 with the object (a0).
GT_FUNCTION(0x089C2CA8u, func_089C2CA8, Word, (Game &game, Ptr<Object_089C172C> object)) {
    {
        Frame frame(game, 0x10u);
        const Ptr<Object_089C2CA8_record> record = func_08C00754(game);
        if (record->f14 != 0u) return record;
    }
    return func_08A10154(game, pointer_cast<Object_0896BA38>(object));
}

// Jumps to 0x089C2D2C with the global object at 0x08CF4DA4.
GT_FUNCTION(0x089C2FA0u, func_089C2FA0, Word, (Game &game)) {
    return func_089C2D2C(game, word(game, 0x08CF4DA4u));
}

// Jumps to 0x089C3754 with (1, 0xFFFF).
GT_FUNCTION(0x089C37A4u, func_089C37A4, Word, (Game &game)) {
    return func_089C3754(game, 1u, 0xFFFFu);
}

// Jumps to 0x089C37B0 with the global object at 0x08CF4E40.
GT_FUNCTION(0x089C38B0u, func_089C38B0, Word, (Game &game)) {
    return func_089C37B0(game, word(game, 0x08CF4E40u));
}

// Runs the call sequence for mode (a1): 0 and 1 use 0x08B58874 / 0x08B584D0 / 0x08B58744, 2 uses 0x08B54FB8; both finish by
// jumping with 0x6F. Any other mode returns 2.
GT_FUNCTION(0x089C4810u, func_089C4810, Word, (Game &game, Ptr<Object_08809BB0_1>, u32 mode)) {
    u32 last_function = 0u;
    {
        Frame frame(game, 0x10u);
        if (mode == 1u) {
        } else {
            if (mode != 2u && mode != 0u) return 2u;
        }
        if (mode == 2u) {
            func_08B54FB8(game, 0x8002u);
            last_function = 0x08B54FB8u;
        } else {
            func_08B58874(game, 0x8002u);
            func_08B584D0(game, 0x400u, 0x302u, mode == 1u ? 1u : 0x303u);
            func_08B58744(game, 6u, 0u, 0xFFu);
            last_function = 0x08B58874u;
        }
    }
    return call_address(game, last_function, {0x6Fu}).v0;
}

// Recurses into every item of every group in the object's list at +0x44 (groups link at +0x18, items start at group+0xC and
// link at +0x54), then jumps to 0x08A7D24C with the object (a0).
GT_FUNCTION(0x089C4BB0u, func_089C4BB0, Void, (Game &game, Ptr<Object_089675A0> object)) {
    {
        Frame frame(game, 0x10u);
        for (Ptr<Object_089C4BB0_group> group = word(game, object + 0x44u); group != 0u; group = group->f18) {
            for (Ptr<Object_089675A0> item = group->fC; item != 0u; item = word(game, item + 0x54u)) {
                func_089C4BB0(game, item);
            }
        }
    }
    func_08A7D24C(game, object);
}

// Jumps to 0x089C4CD0 with (1, 0xFFFF).
GT_FUNCTION(0x089C4DC0u, func_089C4DC0, Word, (Game &game)) {
    return func_089C4CD0(game, 1u, 0xFFFFu);
}

} // namespace gt::game
