// Structured rewrites of functions from 08A5586C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CF6.hpp"
#include "gt/types/08A5.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Runs 0x08A55774 on the object held in the global at 0x08CF6DE8.
GT_FUNCTION(0x08A5586Cu, stString_fill_class, Word, (Game &game)) {
    return stString_register_members(game, g_ststring_class);
}

// Runs 0x08A558BC with the constants (1, 0xFFFF).
GT_FUNCTION(0x08A5590Cu, stShort_enlist_at_start, Word, (Game &game)) {
    return stShort_enlist_class(game, 1u, 0xFFFFu);
}

// Runs 0x08A55BB8 on the object held in the global at 0x08CF6E04.
GT_FUNCTION(0x08A55C98u, stShort_fill_class, Word, (Game &game)) {
    return stShort_register_members(game, g_stshort_class);
}

// Runs 0x08A561E0 with the constants (1, 0xFFFF).
GT_FUNCTION(0x08A56230u, stRecord_enlist_at_start, Word, (Game &game)) {
    return stRecord_enlist_class(game, 1u, 0xFFFFu);
}

// (result, object): if the object's virtual +0x28 answers 0, 0x08A76E0C fills the result. Otherwise 0x08A56884 builds a
// held value from the object and that value's virtual +0x5C writes the result. Returns result.
GT_FUNCTION(0x08A56A24u, stRecord_to_symbol, Word, (Game &game, Ptr<Object_08A54104_1> result, Ptr<Object_08A54104_1> object)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    if (call_virtual(game, object, 0x28u, {object}).v0 == 0u) {
        hObject_to_symbol(game, pointer_cast<u32>(result));
    } else {
        build_held_value_from_object(game, pointer_cast<stArray>(&local_0), object);
        const u32 value = local_0;
        if (value == 0u) gt_core_null_object_check(game);
        call_virtual(game, value, 0x5Cu, {result, value});
        gt_core_holder_destroy(game, &local_0);
    }
    return result;
}

// (result, owner, source holder): the source's virtual +0x5C builds a temporary, which the virtual +0x148 of the object at
// owner+0x14 receives as (result, object, owner, temporary). The temporary is destroyed; returns result.
GT_FUNCTION(0x08A56F80u, stRecord_get_member_by_object, Word, (Game &game, Ptr<Object_08A54104_1> result, Ptr<Object_08A56F80_1> owner, Ptr<Object_08A56F80_2> source_holder)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    const Ptr<Object_08A56F80_target> target = owner->target;
    if (target == 0u) gt_core_null_object_check(game);
    const Ptr<Object_08A56F80_table> table = target->method_table;
    const u32 source = source_holder->f0;
    const u32 method = table->method;
    if (source == 0u) gt_core_null_object_check(game);
    call_virtual(game, source, 0x5Cu, {address_of(local_0), source});
    call_address(game, method, {result, target, owner, address_of(local_0)});
    Symbol_release(game, &local_0);
    return result;
}

// (result, object): if the object's virtual +0x28 answers 0, 0x08A78490 fills the result. Otherwise 0x08A56884 builds a
// held value from the object and that value's virtual +0xC writes the result. Returns result.
GT_FUNCTION(0x08A5767Cu, stRecord_to_string, Word, (Game &game, Ptr<Object_08A54104_1> result, Ptr<Object_08A54104_1> object)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    if (call_virtual(game, object, 0x28u, {object}).v0 == 0u) {
        hObject_to_string(game, result, object);
    } else {
        build_held_value_from_object(game, pointer_cast<stArray>(&local_0), object);
        const u32 value = local_0;
        if (value == 0u) gt_core_null_object_check(game);
        call_virtual(game, value, 0xCu, {result, value});
        gt_core_holder_destroy(game, &local_0);
    }
    return result;
}

// (holder): puts into the holder a new integer object with the number that virtual +0x7C of the object from
// 0x08A57854 returns.
GT_FUNCTION(0x08A57E50u, stRecord_size, Word, (Game &game, u32 holder, u32 object_source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, source, 0u);
    GT_LOCAL(u32, integer, 4u);
    stRecord_holder_from_2(game, &source, object_source);
    const u32 object = source;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 number = call_virtual(game, object, 0x7Cu, {object}).v0;
    adhoc_new_integer_object(game, address_of(integer), number);
    if (holder != address_of(integer)) gt_core_holder_reset(game, holder, integer);
    gt_core_holder_destroy(game, &integer);
    return gt_core_holder_destroy(game, &source);
}

// Runs 0x08A58118 on the object held in the global at 0x08CF6E24.
GT_FUNCTION(0x08A582C4u, stRecord_fill_class, Word, (Game &game)) {
    return stRecord_register_members(game, g_strecord_class);
}

// (stream, offset, destination, length): copies from the stream's data (+0x1C, else +0xC of the object at +0x18) at
// offset to destination, cutting the length to the size from virtual +0x120 of the object at +0x14.
GT_FUNCTION(0x08A58794u, stRecord_copy_bytes, Word, (Game &game, Ptr<Object_08A54104_1> stream, u32 offset, Ptr<u8> destination, u32 length)) {
    u32 data;
    {
        GT_FRAME(0x20u);
        const auto size = [&] {
            const Ptr<Object_08A56358_result> object = stream->object_ref;
            if (object == 0u) gt_core_null_object_check(game);
            return call_virtual(game, object, 0x120u, {object}).v0;
        };
        if (offset >= size()) {
            return 0u;
        }
        const u32 end = offset + length;
        if (size() < end) length = size() - offset;
        data = stream->f1C;
        if (data == 0u) {
            const Ptr<Object_08A54104_owner> buffer = stream->data_buffer;
            if (buffer == 0u) gt_core_null_object_check(game);
            data = buffer->base_address;
        }
    }
    return gt_libc_memcpy(game, data + offset, destination, length);
}

// (unused, object): releases one strong reference of the object, if there is one.
GT_FUNCTION(0x08A58910u, func_08A58910, Void, (Game &game, Ptr<Object_08A58910>, u32 object)) {
    if (object != 0u) gt_core_object_release(game, object);
}

// (owner, value): calls virtual +4 of the object at owner+0x38, if there is one, then stores value there.
GT_FUNCTION(0x08A58928u, replace_attached_object, Void, (Game &game, Ptr<Object_08A58928> owner, Ptr<Object_08A58910> value)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08A58910> object = owner->attached_object;
    if (object != 0u) {
        const Ptr<Object_08A58928_table> table = object->method_table;
        low_word_before(game, table);
        call_address(game, table->method, {object, value});
    }
    owner->attached_object = value;
}

} // namespace gt::game
