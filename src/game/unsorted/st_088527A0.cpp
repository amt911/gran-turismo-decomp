// Structured rewrites of functions from 088527A0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0885.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Byte accessor for the field at object + 0x131: a0 = text holder, a2 = direction (> 0 writes), a3 = object holder.
// Writes the byte from the virtual accessor (+0x3C) when writing, else reads it into a new integer object.
GT_FUNCTION(0x088527A0u, func_088527A0, Word, (Game &game, u32 text, Ptr<Object_0881BF5C_2> a1, u32 a2, Ptr<Object_088527A0_3> holder)) {
    Frame frame(game, 0x20u);
    if (signed_of(a2) > 0) {
        const u32 handle = frame.at(8u);
        func_088547C4(game, handle, a1);
        const Ptr<Object_0881B068> owner = word(game, handle);
        if (owner == 0u) gt_core_null_object_check(game);
        const u32 container = func_08854678(game, owner);
        gt_core_holder_destroy(game, handle);
        const Ptr<Object_088527A0_object> object = CarParameter_selected_block_address(game, container);
        const u32 subject = holder->f0;
        if (subject == 0u) gt_core_null_object_check(game);
        const u32 value = call_virtual(game, subject, 0x3Cu, {subject}).v0;
        object->f131 = value;
        return value;
    }
    const u32 handle = frame.at(4u);
    func_088547C4(game, handle, a1);
    const Ptr<Object_0881B068> owner = word(game, handle);
    if (owner == 0u) gt_core_null_object_check(game);
    const u32 container = func_08854678(game, owner);
    gt_core_holder_destroy(game, handle);
    const Ptr<Object_088527A0_object_v2> object = func_088A65E8(game, container);
    const u32 value = object->f131;
    const u32 buffer = frame.at(0u);
    adhoc_new_integer_object(game, buffer, value);
    const u32 temporary = word(game, buffer);
    if (text != buffer) gt_core_holder_reset(game, text, temporary);
    return gt_core_holder_destroy(game, buffer);
}

// Byte accessor for the field at object + 0x132: a0 = text holder, a2 = direction (> 0 writes), a3 = object holder.
// Writes the byte from the virtual accessor (+0x3C) when writing, else reads it into a new integer object.
GT_FUNCTION(0x088528A4u, func_088528A4, Word, (Game &game, u32 text, Ptr<Object_0881BF5C_2> a1, u32 a2, Ptr<Object_088528A4_3> holder)) {
    Frame frame(game, 0x20u);
    if (signed_of(a2) > 0) {
        const u32 handle = frame.at(8u);
        func_088547C4(game, handle, a1);
        const Ptr<Object_0881B068> owner = word(game, handle);
        if (owner == 0u) gt_core_null_object_check(game);
        const u32 container = func_08854678(game, owner);
        gt_core_holder_destroy(game, handle);
        const Ptr<Object_088528A4_object> object = CarParameter_selected_block_address(game, container);
        const u32 subject = holder->f0;
        if (subject == 0u) gt_core_null_object_check(game);
        const u32 value = call_virtual(game, subject, 0x3Cu, {subject}).v0;
        object->f132 = value;
        return value;
    }
    const u32 handle = frame.at(4u);
    func_088547C4(game, handle, a1);
    const Ptr<Object_0881B068> owner = word(game, handle);
    if (owner == 0u) gt_core_null_object_check(game);
    const u32 container = func_08854678(game, owner);
    gt_core_holder_destroy(game, handle);
    const Ptr<Object_088528A4_object_v2> object = func_088A65E8(game, container);
    const u32 value = object->f132;
    const u32 buffer = frame.at(0u);
    adhoc_new_integer_object(game, buffer, value);
    const u32 temporary = word(game, buffer);
    if (text != buffer) gt_core_holder_reset(game, text, temporary);
    return gt_core_holder_destroy(game, buffer);
}

// Byte accessor for the field at object + 0x126: a0 = text holder, a2 = direction (> 0 writes), a3 = object holder.
// Writes the byte from the virtual accessor (+0x3C) when writing, else reads it into a new integer object.
GT_FUNCTION(0x088529A8u, func_088529A8, Word, (Game &game, u32 text, Ptr<Object_0881BF5C_2> a1, u32 a2, Ptr<Object_088529A8_3> holder)) {
    Frame frame(game, 0x20u);
    if (signed_of(a2) > 0) {
        const u32 handle = frame.at(8u);
        func_088547C4(game, handle, a1);
        const Ptr<Object_0881B068> owner = word(game, handle);
        if (owner == 0u) gt_core_null_object_check(game);
        const u32 container = func_08854678(game, owner);
        gt_core_holder_destroy(game, handle);
        const Ptr<Object_088529A8_object> object = CarParameter_selected_block_address(game, container);
        const u32 subject = holder->f0;
        if (subject == 0u) gt_core_null_object_check(game);
        const u32 value = call_virtual(game, subject, 0x3Cu, {subject}).v0;
        object->f126 = value;
        return value;
    }
    const u32 handle = frame.at(4u);
    func_088547C4(game, handle, a1);
    const Ptr<Object_0881B068> owner = word(game, handle);
    if (owner == 0u) gt_core_null_object_check(game);
    const u32 container = func_08854678(game, owner);
    gt_core_holder_destroy(game, handle);
    const Ptr<Object_088529A8_object_v2> object = func_088A65E8(game, container);
    const u32 value = object->f126;
    const u32 buffer = frame.at(0u);
    adhoc_new_integer_object(game, buffer, value);
    const u32 temporary = word(game, buffer);
    if (text != buffer) gt_core_holder_reset(game, text, temporary);
    return gt_core_holder_destroy(game, buffer);
}

} // namespace gt::game
