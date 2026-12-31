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

// Byte accessor for the field at object + 0x131: a0 = text holder, count = direction (> 0 writes), a3 = object holder.
// Writes the byte from the virtual accessor (+0x3C) when writing, else reads it into a new integer object.
GT_FUNCTION(0x088527A0u, mCarParameter_FrontCamber, Word, (Game &game, u32 text, Ptr<Object_0881BF5C_2> source, u32 count, Ptr<Object_088527A0_3> holder)) {
    GT_FRAME(0x20u);
    if (signed_of(count) > 0) {
        GT_LOCAL(u32, handle, 8u);
        mCarParameter_holder_from(game, &handle, source);
        const Ptr<Object_0881B068> owner = handle;
        if (owner == 0u) gt_core_null_object_check(game);
        const u32 container = func_08854678(game, owner);
        gt_core_holder_destroy(game, &handle);
        const Ptr<Object_088527A0_object> object = CarParameter_selected_block_address(game, container);
        const u32 subject = holder->front_camber;
        if (subject == 0u) gt_core_null_object_check(game);
        const u32 value = call_virtual(game, subject, 0x3Cu, {subject}).v0;
        object->f131 = value;
        return value;
    }
    GT_LOCAL(u32, handle, 4u);
    mCarParameter_holder_from(game, &handle, source);
    const Ptr<Object_0881B068> owner = handle;
    if (owner == 0u) gt_core_null_object_check(game);
    const u32 container = func_08854678(game, owner);
    gt_core_holder_destroy(game, &handle);
    const Ptr<Object_088527A0_object_v2> object = get_selected_parameter_block(game, container);
    const u32 value = object->f131;
    GT_LOCAL(u32, buffer, 0u);
    adhoc_new_integer_object(game, address_of(buffer), value);
    const u32 temporary = buffer;
    if (text != address_of(buffer)) gt_core_holder_reset(game, text, temporary);
    return gt_core_holder_destroy(game, &buffer);
}

// Byte accessor for the field at object + 0x132: a0 = text holder, count = direction (> 0 writes), a3 = object holder.
// Writes the byte from the virtual accessor (+0x3C) when writing, else reads it into a new integer object.
GT_FUNCTION(0x088528A4u, mCarParameter_RearCamber, Word, (Game &game, u32 text, Ptr<Object_0881BF5C_2> source, u32 count, Ptr<Object_088528A4_3> holder)) {
    GT_FRAME(0x20u);
    if (signed_of(count) > 0) {
        GT_LOCAL(u32, handle, 8u);
        mCarParameter_holder_from(game, &handle, source);
        const Ptr<Object_0881B068> owner = handle;
        if (owner == 0u) gt_core_null_object_check(game);
        const u32 container = func_08854678(game, owner);
        gt_core_holder_destroy(game, &handle);
        const Ptr<Object_088528A4_object> object = CarParameter_selected_block_address(game, container);
        const u32 subject = holder->rear_camber;
        if (subject == 0u) gt_core_null_object_check(game);
        const u32 value = call_virtual(game, subject, 0x3Cu, {subject}).v0;
        object->f132 = value;
        return value;
    }
    GT_LOCAL(u32, handle, 4u);
    mCarParameter_holder_from(game, &handle, source);
    const Ptr<Object_0881B068> owner = handle;
    if (owner == 0u) gt_core_null_object_check(game);
    const u32 container = func_08854678(game, owner);
    gt_core_holder_destroy(game, &handle);
    const Ptr<Object_088528A4_object_v2> object = get_selected_parameter_block(game, container);
    const u32 value = object->f132;
    GT_LOCAL(u32, buffer, 0u);
    adhoc_new_integer_object(game, address_of(buffer), value);
    const u32 temporary = buffer;
    if (text != address_of(buffer)) gt_core_holder_reset(game, text, temporary);
    return gt_core_holder_destroy(game, &buffer);
}

// Byte accessor for the field at object + 0x126: a0 = text holder, count = direction (> 0 writes), a3 = object holder.
// Writes the byte from the virtual accessor (+0x3C) when writing, else reads it into a new integer object.
GT_FUNCTION(0x088529A8u, mCarParameter_Param4WD, Word, (Game &game, u32 text, Ptr<Object_0881BF5C_2> source, u32 count, Ptr<Object_088529A8_3> holder)) {
    GT_FRAME(0x20u);
    if (signed_of(count) > 0) {
        GT_LOCAL(u32, handle, 8u);
        mCarParameter_holder_from(game, &handle, source);
        const Ptr<Object_0881B068> owner = handle;
        if (owner == 0u) gt_core_null_object_check(game);
        const u32 container = func_08854678(game, owner);
        gt_core_holder_destroy(game, &handle);
        const Ptr<Object_088529A8_object> object = CarParameter_selected_block_address(game, container);
        const u32 subject = holder->param_4wd;
        if (subject == 0u) gt_core_null_object_check(game);
        const u32 value = call_virtual(game, subject, 0x3Cu, {subject}).v0;
        object->f126 = value;
        return value;
    }
    GT_LOCAL(u32, handle, 4u);
    mCarParameter_holder_from(game, &handle, source);
    const Ptr<Object_0881B068> owner = handle;
    if (owner == 0u) gt_core_null_object_check(game);
    const u32 container = func_08854678(game, owner);
    gt_core_holder_destroy(game, &handle);
    const Ptr<Object_088529A8_object_v2> object = get_selected_parameter_block(game, container);
    const u32 value = object->f126;
    GT_LOCAL(u32, buffer, 0u);
    adhoc_new_integer_object(game, address_of(buffer), value);
    const u32 temporary = buffer;
    if (text != address_of(buffer)) gt_core_holder_reset(game, text, temporary);
    return gt_core_holder_destroy(game, &buffer);
}

} // namespace gt::game
