// Structured rewrites of functions from 089D0358 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0896.hpp"
#include "gt/types/089D.hpp"
#include "gt/functions/0899.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Asks 0x08C03524 for an object and, while its field_14 is zero, hands self on to 0x089959D4.
GT_FUNCTION(0x089D0358u, func_089D0358, Word, (Game &game, Ptr<Object_0896E9F4_1> self)) {
    {
        Frame frame(game, 0x10u);
        const Ptr<Object_089D0358_object> object = func_08C03524(game);
        if (object->f14 != 0u) return object;
    }
    return func_089959D4(game, pointer_cast<Object_08994FD4>(self));
}

// (destination, unused, mode, source handle): mode 0 assigns destination a new float object made from the float at +0x138 of the
// object from 0x089CD62C; mode 1 stores two virtual +0x54 results of the source object at +0x138 and +0x13C of that object.
GT_FUNCTION(0x089D15E0u, func_089D15E0, Word, (Game &game, u32 destination, u32 a1, u32 mode, Ptr<Object_089D15E0_3> source)) {
    Frame frame(game, 0x30u);
    const u32 temporary = frame.at(0u);
    const u32 holder = frame.at(4u);
    if (mode == 0u) {
        func_089CD62C(game, holder, a1);
        const Ptr<Object_089D15E0_object> object = word(game, holder);
        if (object == 0u) gt_core_null_object_check(game);
        adhoc_new_float_object(game, temporary, object->f138);
        const u32 created = word(game, temporary);
        if (destination != temporary) gt_core_holder_reset(game, destination, created);
        gt_core_holder_destroy(game, temporary);
        return gt_core_holder_destroy(game, holder);
    }
    if (mode != 1u) {
        return 1u;
    }
    func_089CD62C(game, holder, a1);
    for (u32 offset = 0x138u; offset <= 0x13Cu; offset += 4u) {
        const u32 owner = word(game, holder);
        if (owner == 0u) gt_core_null_object_check(game);
        const Ptr<Object_089D15E0_object_v2> object = source->f0;
        if (object == 0u) gt_core_null_object_check(game);
        const u32 method = object->f0->f54;
        low_word_before(game, method);
        const float value = call_pointer(game, method, {object}).f0;
        put_float(game, owner + offset, value);
    }
    return gt_core_holder_destroy(game, holder);
}

// Calls 0x089D31C0 on the global object pointer at 0x08CF4F8C.
GT_FUNCTION(0x089D3CB0u, func_089D3CB0, Word, (Game &game)) {
    return func_089D31C0(game, word(game, 0x08CF4F8Cu));
}

// Calls 0x089D4D10 with (1, 0xFFFF).
GT_FUNCTION(0x089D4D60u, func_089D4D60, Word, (Game &game)) {
    return func_089D4D10(game, 1u, 0xFFFFu);
}

// Calls 0x089D4D6C on the global object pointer at 0x08CF5170.
GT_FUNCTION(0x089D4E34u, func_089D4E34, Word, (Game &game)) {
    return func_089D4D6C(game, word(game, 0x08CF5170u));
}

// Calls 0x089D50BC with (1, 0xFFFF).
GT_FUNCTION(0x089D510Cu, func_089D510C, Word, (Game &game)) {
    return func_089D50BC(game, 1u, 0xFFFFu);
}

// Calls 0x089D52D0 on the global object pointer at 0x08CF518C.
GT_FUNCTION(0x089D53B0u, func_089D53B0, Word, (Game &game)) {
    return func_089D52D0(game, word(game, 0x08CF518Cu));
}

// Calls 0x089D551C with (1, 0xFFFF).
GT_FUNCTION(0x089D556Cu, func_089D556C, Word, (Game &game)) {
    return func_089D551C(game, 1u, 0xFFFFu);
}

// Calls 0x089D5970 on the global object pointer at 0x08CF51A8.
GT_FUNCTION(0x089D5A84u, func_089D5A84, Word, (Game &game)) {
    return func_089D5970(game, word(game, 0x08CF51A8u));
}

// Calls 0x089D5C34 with (1, 0xFFFF).
GT_FUNCTION(0x089D5C84u, func_089D5C84, Word, (Game &game)) {
    return func_089D5C34(game, 1u, 0xFFFFu);
}

// (target, key): 0x089D5DF4 makes a value object for the key; its node at +0x24, if the node's +4 is set, is turned by
// 0x08A76AAC into a second object, which is assigned to target.
GT_FUNCTION(0x089D60F4u, func_089D60F4, Word, (Game &game, u32 target, u32 key)) {
    Frame frame(game, 0x20u);
    const u32 first = frame.at(0u);
    const u32 node_slot = frame.at(4u);
    const u32 second = frame.at(8u);
    func_089D5DF4(game, first, key);
    const Ptr<Object_089D60F4_value> value = word(game, first);
    if (value == 0u) gt_core_null_object_check(game);
    Ptr<Object_089D60F4_node> node = value->f24;
    if (node != 0u) {
        const u32 field_4 = node->f4;
        if (field_4 == 0u) node = 0u;
    }
    put(game, node_slot, node);
    func_08A76AAC(game, second, node_slot);
    if (target != second) gt_core_holder_reset(game, target, word(game, second));
    gt_core_holder_destroy(game, second);
    return gt_core_holder_destroy(game, first);
}

// Calls 0x089D64B8 on the global object pointer at 0x08CF51C4.
GT_FUNCTION(0x089D6608u, func_089D6608, Word, (Game &game)) {
    return func_089D64B8(game, word(game, 0x08CF51C4u));
}

} // namespace gt::game
