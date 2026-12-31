// Structured rewrites of functions from 08806C44 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CE2.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/0880.hpp"
#include "gt/functions/0880.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// First-use setup of the static table 0x08CE2918 (three functions built by the guard 0x08B6441C / 0x08B64494), then for each
// non-zero entry of the table registers it on the object at *this, and finishes with 0x08809738, 0x08809730 and a tail call 0x08809980.
GT_FUNCTION(0x08809650u, define_face_and_render_classes, Word, (Game &game, Ptr<Object_08809650> self)) {
    const Ptr<u8> guard = table_face_render_classes_is_ready;
    const Ptr<Object_08809650_cursor> table = &g_face_render_class_table;
    {
        GT_FRAME(0x20u);
        const u32 flag = *guard;
        if (flag == 0u) {
            const u32 acquired = static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(guard)));
            if (acquired != 0u) {
                table->display_face_class[0u] = mRaceDisplayFace_the_class(game);
                table->display_face_class[1u] = mRenderControl_the_class(game);
                table->scene_face_class = mSceneFace_the_class(game);
                cxa_guard_release(game, pointer_cast<Object_08B64494>(guard));
            }
        }
        if (table->display_face_class[0u] != 0u) {
            u32 cursor = table;
            for (;;) {
                const Ptr<Object_08808D54> object = self->f0;
                if (object == 0u) gt_core_null_object_check(game);
                const Ptr<Object_08808D54> entry = word(game, cursor);
                define_object_by_name(game, object, entry);
                if (word(game, cursor + 4u) == 0u) break;
                cursor += 4u;
            }
        }
        func_08809738(game);
        func_08809730(game);
    }
    return register_named_native_member(game);
}

// With level > 0 builds the holder 0x0880B8F8 at sp+4, checks it (0x08C9848C) and calls 0x0880C0AC on its +0xE8 member with ref,
// releases the holder and sets the flag to 1 (else 0); then 0x08A85B1C(out, flag), copies sp to out if out != sp (0x08A5BAD8) and releases sp.
GT_FUNCTION(0x0880C134u, MSceneFace_setSignalHandler, Word, (Game &game, u32 out, u32 source, s32 level, Ptr<Object_0880C0AC_1> ref)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    u32 flag = 0u;
    if (level > 0) {
        GT_LOCAL(u32, holder, 4u);
        mSceneFace_holder_from_2(game, address_of(holder), source);
        const Ptr<Object_0880C134_object> object = holder;
        if (object == 0u) gt_core_null_object_check(game);
        set_signal_handler(game, object->member, ref);
        gt_core_holder_destroy(game, &holder);
        flag = 1u;
    }
    adhoc_new_integer_object(game, address_of(local_0), flag);
    if (out != address_of(local_0)) gt_core_holder_reset(game, out, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

// With level > 0 builds the holder 0x0880B8F8 at sp+4, calls *ref's virtual slots 0xD8 and 0xDC (0x08C98418 null check), then
// 0x0880BA98 on the holder object's +0xE8 with the slot 0xDC result, releases the holder and flags 1 (else 0); then 0x08A85B1C(out, flag),
// copies sp to out if out != sp and releases sp.
GT_FUNCTION(0x0880C1DCu, MSceneFace_setExternalEnvTextureSet, Word, (Game &game, u32 out, u32 source, s32 level, Ptr<Object_0880C1DC_3> ref)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    u32 flag = 0u;
    if (level > 0) {
        GT_LOCAL(u32, holder, 4u);
        mSceneFace_holder_from_2(game, address_of(holder), source);
        u32 object = ref->f0;
        if (object == 0u) gt_core_null_object_check(game);
        call_virtual(game, object, 0xD8u, {object});
        object = ref->f0;
        if (object == 0u) gt_core_null_object_check(game);
        const u32 answer = call_virtual(game, object, 0xDCu, {object, 0u}).v0;
        const Ptr<Object_0880C1DC_target> target = holder;
        if (target == 0u) gt_core_null_object_check(game);
        set_named_object_enabled_2(game, target->member, answer);
        gt_core_holder_destroy(game, &holder);
        flag = 1u;
    }
    adhoc_new_integer_object(game, address_of(local_0), flag);
    if (out != address_of(local_0)) gt_core_holder_reset(game, out, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

// With count > 0 builds the holder 0x0880B8F8 at sp+8, calls the virtual slot 0xC of args[0] and args[1] into the strings at sp+0xC
// and sp+0x10, calls slot 0x54 of args[2] (float result), then 0x0880BB94 on the holder object's +0xE8 with the two strings and that
// float, releases the strings and the holder and sets the flag 1 (else 0); then 0x08A85B1C(out, flag), copies sp+4 to out if out != sp+4
// and releases sp+4.
GT_FUNCTION(0x0880C9B8u, MSceneFace_setEntityRotateVelocityY, Word, (Game &game, u32 out, u32 source, s32 count, Ptr<Object_0880C9B8_3> args)) {
    GT_FRAME(0x50u);
    const u32 p0 = frame.at(0u);
    const u32 p1 = frame.at(1u);
    GT_LOCAL(u32, p4, 4u);
    GT_LOCAL(u32, p8, 8u);
    const u32 pC = frame.at(0xCu);
    const u32 p10 = frame.at(0x10u);
    const u32 empty = &g_empty_string_sentinel;
    u32 flag = 0u;
    if (count > 0) {
        mSceneFace_holder_from_2(game, address_of(p8), source);
        const u32 first = args->first_key;
        if (first == 0u) gt_core_null_object_check(game);
        call_virtual(game, first, 0xCu, {pC, first});
        const u32 second = args->second_key;
        if (second == 0u) gt_core_null_object_check(game);
        call_virtual(game, second, 0xCu, {p10, second});
        const Ptr<Object_0880C9B8_third> third = args->scale_source;
        if (third == 0u) gt_core_null_object_check(game);
        const float scale = call_pointer(game, third->method_table->f54, {third}).f0;
        const Ptr<Object_0880C9B8_unit> unit = p8;
        if (unit == 0u) gt_core_null_object_check(game);
        set_part_angle_locked(game, unit->member, pC, p10, scale);
        // Release the string cells: nothing for the shared empty cell 0x08D74FD0 + 0xC.
        const u32 data_b = word(game, p10);
        const u32 header_b = data_b - 0xCu;
        if (header_b != empty && static_cast<s32>(exchange_and_add(game, data_b - 4u, 0xFFFFFFFFu)) <= 0) {
            String_free_block(game, header_b);
        }
        const u32 data_a = word(game, pC);
        const u32 header_a = data_a - 0xCu;
        if (header_a != empty && static_cast<s32>(exchange_and_add(game, data_a - 4u, 0xFFFFFFFFu)) <= 0) {
            String_free_block(game, header_a);
        }
        gt_core_holder_destroy(game, &p8);
        flag = 1u;
    }
    adhoc_new_integer_object(game, address_of(p4), flag);
    if (out != address_of(p4)) gt_core_holder_reset(game, out, p4);
    return gt_core_holder_destroy(game, &p4);
}

// With count > 0 builds the holder 0x0880B8F8 at sp+8, calls the virtual slot 0xC of objects[0] and objects[1] into the strings at
// sp+0xC and sp+0x10, calls slot 0x54 of objects[2] (float result), then 0x0880BAD8 on the holder object's +0xE8 with the two
// strings and that float, releases the strings and the holder and sets the flag 1 (else 0); then 0x08A85B1C(out, flag), copies sp+4
// to out if out != sp+4 and releases sp+4.
GT_FUNCTION(0x0880CB68u, MSceneFace_setEntityRotateY, Word, (Game &game, u32 out, u32 source, s32 count, Ptr<Object_0880CB68_3> objects)) {
    GT_FRAME(0x50u);
    const u32 p0 = frame.at(0u);
    const u32 p1 = frame.at(1u);
    GT_LOCAL(u32, p4, 4u);
    GT_LOCAL(u32, p8, 8u);
    const u32 pC = frame.at(0xCu);
    const u32 p10 = frame.at(0x10u);
    const u32 empty = &g_empty_string_sentinel;
    u32 flag = 0u;
    if (count > 0) {
        mSceneFace_holder_from_2(game, address_of(p8), source);
        const u32 object0 = objects->f0;
        if (object0 == 0u) gt_core_null_object_check(game);
        call_virtual(game, object0, 0xCu, {pC, object0});
        const u32 object1 = objects->f4;
        if (object1 == 0u) gt_core_null_object_check(game);
        call_virtual(game, object1, 0xCu, {p10, object1});
        const Ptr<Object_0880CB68_object2> object2 = objects->f8;
        if (object2 == 0u) gt_core_null_object_check(game);
        const float scale = call_pointer(game, object2->f0->f54, {object2}).f0;
        const Ptr<Object_0880CB68_buffer_object> buffer_object = p8;
        if (buffer_object == 0u) gt_core_null_object_check(game);
        set_entity_rotation_locked(game, buffer_object->entity, pC, p10, scale);
        // Release the string cells: nothing for the shared empty cell 0x08D74FD0 + 0xC.
        const u32 data_b = word(game, p10);
        const u32 header_b = data_b - 0xCu;
        if (header_b != empty && static_cast<s32>(exchange_and_add(game, data_b - 4u, 0xFFFFFFFFu)) <= 0) {
            String_free_block(game, header_b);
        }
        const u32 data_a = word(game, pC);
        const u32 header_a = data_a - 0xCu;
        if (header_a != empty && static_cast<s32>(exchange_and_add(game, data_a - 4u, 0xFFFFFFFFu)) <= 0) {
            String_free_block(game, header_a);
        }
        gt_core_holder_destroy(game, &p8);
        flag = 1u;
    }
    adhoc_new_integer_object(game, address_of(p4), flag);
    if (out != address_of(p4)) gt_core_holder_reset(game, out, p4);
    return gt_core_holder_destroy(game, &p4);
}

} // namespace gt::game
