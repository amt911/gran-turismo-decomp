// Functions from 08834000 on, in address order.
#include "gt/globals/08C88.hpp"
#include "gt/globals/08C9B.hpp"
#include "gt/globals/08CBD.hpp"
#include "gt/globals/08CDF.hpp"
#include "gt/globals/08CE2.hpp"
#include "gt/globals/08CEA.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/0883.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0882.hpp"
#include "gt/functions/0883.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/0890.hpp"
#include "gt/functions/0891.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

// 0x08834104 (a0 = output, count = selector, a3 = pointer to the source object): resolves an object, feeds the source's
// virtual slot 0x3C (or zero for selector <= 0) through 0x0885E22C and builds the output with 0x08A97A6C.
GT_FUNCTION(0x08834104u, MOrganizer_getDrivingLineDispFlag, Void, (Game &game, u32 out, u32 receiver, u32 count, Ptr<Object_08834104_3> source)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32[2], sp, 0u);
    mOrganizer_holder_from(game, &sp[1], receiver);
    const Ptr<Object_0881B068> object = sp[1];
    if (object == 0u) gt_core_null_object_check(game);
    const u32 first = func_088294D0(game, object);
    gt_core_holder_destroy(game, &sp[1]);
    u32 argument_value = 0u;
    if (static_cast<s32>(count) > 0) {
        const Ptr<Object_08834104_node> node = source->f0;
        if (node == 0u) gt_core_null_object_check(game);
        argument_value = call_pointer(game, node->method_table->f3C, {node}).v0;
    }
    const u32 value = get_driving_line_disp_flag(game, first, argument_value);
    adhoc_new_bool_object(game, address_of(sp[0]), value);
    if (out != address_of(sp[0])) gt_core_holder_reset(game, out, sp[0]);
    gt_core_holder_destroy(game, &sp[0]);
}

GT_FUNCTION(0x088350A0u, mRaceFadeActor_the_class, Word, (Game &game)) {
    return g_mracefadeactor_class;
}

GT_FUNCTION(0x088350ACu, mRaceFadeActor_holder_class, Word, (Game &game)) {
    return mRaceFadeActor_the_class(game);
}

GT_FUNCTION(0x088350B4u, mRaceFadeActor_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_mracefadeactor_class = result;
    return result;
}

GT_FUNCTION(0x088350D8u, mRaceFadeActor_forget_class, Word, (Game &game)) {
    g_mracefadeactor_class = 0u;
    return ((data_race_fade_actor_class) & 0xFFFF0000u);
}

GT_FUNCTION(0x088350E4u, func_088350E4, Void, (Game &game, Ptr<mRaceFadeActor> self, Ptr<Object_08808D54> value)) {
    self->target = value;
}

GT_FUNCTION(0x088350ECu, func_088350EC, Word, (Game &game, Ptr<mRaceFadeActor> self, u32 style)) {
    return mActor_set_style(game, pointer_cast<Object_08A0FEC8>(self), style);
}

// With flag 0x200 of +0x60, passes what 0x08A0F8C8 answers to 0x088350E4.
GT_FUNCTION(0x088350F4u, mRaceFadeActor_forward_first_unflagged_object, Void, (Game &game, Ptr<mRaceFadeActor> self)) {
    u32 value = 0u;
    {
        GT_FRAME(0x10u);
        const u32 flag = self->flags & 0x200u;
        if (flag == 0u) return;
        value = query_first_unflagged_object(game, pointer_cast<Object_08A0F8C8>(self));
    }
    func_088350E4(game, self, value);
}

GT_FUNCTION(0x08835140u, func_08835140, Void, (Game &)) {
}

GT_FUNCTION(0x08835148u, func_08835148, Void, (Game &)) {
}

// The flag byte at +0x81, inverted.
GT_FUNCTION(0x08835150u, func_08835150, Word, (Game &game, Ptr<mRaceFadeActor> self)) {
    return u8_at(game, self + 0x81u) ^ 0x1u;
}

// Stores the inverted flag at +0x81.
GT_FUNCTION(0x0883515Cu, func_0883515C, Void, (Game &game, Ptr<mRaceFadeActor> self, u32 visible)) {
    put8(game, self + 0x81u, static_cast<u8>(visible ^ 0x1u));
}

GT_FUNCTION(0x088351BCu, mRaceFadeActor_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_race_fade_actor_class_record, text_08C9B570, 0x88u, 0x088350B4u, 0x08835928u, 0x088350D8u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x0883544Cu, func_0883544C, Word, (Game &game, u32 target, u32 source)) {
    return func_08A0FD20(game, target, source);
}

GT_FUNCTION(0x08835454u, func_08835454, Word, (Game &game, u32 target, u32 source)) {
    return func_08A0FD20(game, target, source);
}

GT_FUNCTION(0x0883545Cu, func_0883545C, Word, (Game &game, u32 target, u32 source)) {
    return func_08A0FD30(game, target, source);
}

GT_FUNCTION(0x08835464u, func_08835464, Word, (Game &game, u32 target, u32 source)) {
    return func_08A0FD30(game, target, source);
}

GT_FUNCTION(0x0883546Cu, mRaceFadeActor_holder_from, Void, (Game &game, u32 out, u32 source)) {
    func_08A0FD20(game, out, &g_empty_holder);  // a holder that holds nothing
    mRaceFadeActor_take_or_empty(game, out, source);
}

// Constructor: the parent takes this/a1/a2/a3; two vtable words at +0 and +0x38, +0x78 cleared, the block at +0x7C
// built with the global name, the float +0x84 set to 4.0 and the two bytes at +0x80/+0x81 cleared; v0 is the build's
// answer.
GT_FUNCTION(0x088354ECu, mRaceFadeActor_construct_2, Word, (Game &game, Ptr<mRaceFadeActor> self)) {
    GT_FRAME(0x10u);
    mActor_construct(game, pointer_cast<mActor>(self));
    self->method_table = methods_of_mRaceFadeActor;
    self->second_method_table = methods_08CBDFB4;
    self->target = 0u;
    const u32 result = func_08829680(game, address_of(self->source), &g_empty_holder);
    self->speed = 4.0f;
    put8(game, self + 0x80u, 0u);
    put8(game, self + 0x81u, 0u);
    return result;
}

GT_FUNCTION(0x088356C0u, mRaceFadeActor_new_object, Word, (Game &game, u32 self)) {
    GT_FRAME(0x20u);
    const Ptr<mRaceFadeActor> block = allocate_memory(game, 0x88u, 4u);
    mRaceFadeActor_construct(game, block);
    put(game, frame.at(0u), block);
    return func_08A0FD20(game, self, frame.at(0u));
}

GT_FUNCTION(0x08835710u, mRaceFadeActor_new_object_2, Void, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    const Ptr<mRaceFadeActor> object = allocate_memory(game, 0x88u, 0x4u);
    mRaceFadeActor_construct(game, object);
    put(game, frame.at(0u), object);
    func_08A0FD20(game, out, frame.at(0u));
}

GT_FUNCTION(0x08835760u, mRaceFadeActor_new_into, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, made, 0u);
    mRaceFadeActor_new_object_2(game, address_of(made));
    if (out != address_of(made)) gt_core_holder_reset(game, out, made);
    return gt_core_holder_destroy(game, &made);
}

GT_FUNCTION(0x08835934u, mRaceSound_the_class, Word, (Game &game)) {
    return g_mracesound_class;
}

GT_FUNCTION(0x08835940u, mRaceSound_holder_class, Word, (Game &game)) {
    return mRaceSound_the_class(game);
}

GT_FUNCTION(0x08835948u, mRaceSound_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_mracesound_class = result;
    return result;
}

GT_FUNCTION(0x0883596Cu, mRaceSound_forget_class, Word, (Game &game)) {
    g_mracesound_class = 0u;
    return ((data_race_sound_class) & 0xFFFF0000u);
}

GT_FUNCTION(0x08835978u, mRaceSound_construct, Void, (Game &game, Ptr<mRaceSound> self)) {
    {
        GT_FRAME(0x10u);
        {
            SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
            self->method_table = methods_of_mRaceSound;
        }
    }
    reset_mrace_sound_state(game, address_of(self->f18));
}

// 0x088359AC: 0x08A76ACC(a0), the vtable 0x08CBDCD8 at +0, then a tail call of 0x0890FA6C(a0 + 0x18).
GT_FUNCTION(0x088359ACu, mRaceSound_construct_2, Word, (Game &game, Ptr<mRaceSound> self)) {
    GT_FRAME(0x10u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
    self->method_table = methods_of_mRaceSound;
    frame.close();
    return reset_mrace_sound_state(game, address_of(self->f18));
}

GT_FUNCTION(0x088359E0u, mRaceSound_initializeGlobalParameter, Word, (Game &game)) {
    return initialize_sound_global_tables(game);
}

GT_FUNCTION(0x088359E8u, mRaceSound_enlist_class, Void, (Game &game, u32 initialize, u32 priority)) {
    // Static constructor for this unit (initialize == 1, priority == 0xFFFF): registers its globals.
    if (initialize != 1u || priority != 0xFFFFu) return;
    {
        GT_FRAME(0x10u);
        func_08B2095C(game, pointer_cast<Object_08B2095C>(&g_racesound_camera_se_volume_first_map), data_racesound_volume_first_entries, 5u);
        func_08B2095C(game, pointer_cast<Object_08B2095C>(&g_racesound_camera_se_volume_second_map), data_racesound_volume_second_entries, 0x18u);
        ClassRecord_enlist(game, &g_race_sound_class_record, text_08C9B780, 0xC0u, 0x08835948u, 0x08836838u, 0x0883596Cu);
    }
    func_08B2095C(game, &g_racesound_value_map, data_racesound_value_entries, 4u);
}

GT_FUNCTION(0x08835AA0u, func_08835AA0, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08835AA8u, func_08835AA8, Void, (Game &game, Ptr<u32> target, u32 kEmptyName)) {
    Holder_copy(game, target, kEmptyName);
}

GT_FUNCTION(0x08835AB0u, func_08835AB0, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

// func_08835AB8(...): Holder_copy_4(...) (tail call).
GT_FUNCTION(0x08835AB8u, func_08835AB8, Void, (Game &game, u32 sound, u32 source)) {
    Holder_copy_4(game, sound, source);
}

GT_FUNCTION(0x08835AC0u, mRaceSound_take_if_class, Word, (Game &game, u32 out, Ptr<Object_08835AC0_1> source)) {
    GT_FRAME(0x10u);
    const u32 object = source->f0;
    if (object == 0u) return 0u;
    const u32 type = mRaceSound_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, source->f0);
    return 1u;
}

GT_FUNCTION(0x08835BD8u, mRaceSound_holder_from, Void, (Game &game, Ptr<u32> out, u32 source)) {
    Holder_copy(game, out, &g_empty_holder);  // a holder that holds nothing
    mRaceSound_take_or_empty(game, out, source);
}

// 0x08835C18: call 0x08A76AB4(a0, 0x08CF6ED8); tail 0x08835B2C(a0, a1).
GT_FUNCTION(0x08835C18u, mRaceSound_holder_from_2, Word, (Game &game, Ptr<u32> self, u32 other)) {
    {
        GT_FRAME(0x10u);
        Holder_copy(game, self, &g_empty_holder);
    }
    return mRaceSound_take_or_empty(game, self, other);
}

// mRaceSound_start(this, _, n, x): with n > 0: a holder made by mRaceSound_holder_from; the byte +0x19 of its object = the virtual +0x30 of
// the object *x; released.
GT_FUNCTION(0x08835C58u, mRaceSound_start, Void, (Game &game, u32, u32 source, u32 n, Ptr<Object_08835C58_3> x)) {
    if (static_cast<s32>(n) <= 0) return;
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    (void)mRaceSound_holder_from(game, &local_0, source);
    const Ptr<Object_08835C58_holder_object> holder_object = local_0;
    if (holder_object == 0u) (void)gt_core_null_object_check(game);
    const Ptr<Object_08835C58_object> object = x->f0;
    if (object == 0u) (void)gt_core_null_object_check(game);
    const u32 result = call_pointer(game, object->method_table->f30, {object}).v0;
    holder_object->start_result = result;
    (void)gt_core_holder_destroy(game, &local_0);
}

GT_FUNCTION(0x08835CE0u, mRaceSound_new_object, Word, (Game &game, Ptr<u32> self)) {
    GT_FRAME(0x20u);
    const Ptr<mRaceSound> block = allocate_memory(game, 0xC0u, 4u);
    mRaceSound_construct(game, block);
    put(game, frame.at(0u), block);
    return Holder_copy(game, self, frame.at(0u));
}

GT_FUNCTION(0x08835D30u, mRaceSound_new_object_2, Void, (Game &game, Ptr<u32> out)) {
    GT_FRAME(0x20u);
    const Ptr<mRaceSound> object = allocate_memory(game, 0xC0u, 0x4u);
    mRaceSound_construct(game, object);
    put(game, frame.at(0u), object);
    Holder_copy(game, out, frame.at(0u));
}

GT_FUNCTION(0x08835D80u, func_08835D80, Word, (Game &game, Ptr<mRaceSound> self)) {
    self->method_table = methods_of_mRaceSound;
    return SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
}

GT_FUNCTION(0x08835D90u, mRaceSound_destroy, Word, (Game &game, Ptr<mRaceSound> self)) {
    self->method_table = methods_of_mRaceSound;
    return SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
}

// Class_08CD45C8_destroy_and_free with other constants:
GT_FUNCTION(0x08835DA0u, mRaceSound_destroy_and_free, Void, (Game &game, Ptr<mRaceSound> self)) {
    self->method_table = methods_of_mRaceSound;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A780B0u, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08835DDCu, mRaceSound_new_into, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, made, 0u);
    mRaceSound_new_object_2(game, &made);
    if (out != address_of(made)) gt_core_holder_reset(game, out, made);
    return gt_core_holder_destroy(game, &made);
}

GT_FUNCTION(0x08835F04u, mRaceSound_audience_volume, Void, (Game &game, u32 self, u32, u32 n, Ptr<Object_08835F04_3> x)) {
    GT_FRAME(0x20u);
    if (static_cast<s32>(n) > 0) {
        const Ptr<Object_08835F04_object> object = x->f0;
        if (object == 0u) (void)gt_core_null_object_check(game);
        const float value = call_pointer(game, object->method_table->f54, {object}).f0;
        (void)func_08910C0C(game, value);
        return;
    }
    const float value = func_08910C18(game);
    (void)adhoc_new_float_object(game, frame.at(0u), value);
    {
        u32 source = frame.at(0u);
        if (self != source) (void)gt_core_holder_reset(game, self, word(game, source));
        (void)gt_core_holder_destroy(game, source);
    }
}

GT_FUNCTION(0x08835F8Cu, mRaceSound_ambience_volume, Void, (Game &game, u32 self, u32, u32 n, Ptr<Object_08835F8C_3> x)) {
    GT_FRAME(0x20u);
    if (static_cast<s32>(n) > 0) {
        const Ptr<Object_08835F8C_object> object = x->f0;
        if (object == 0u) (void)gt_core_null_object_check(game);
        const float value = call_pointer(game, object->method_table->f54, {object}).f0;
        (void)func_08910C24(game, value);
        return;
    }
    const float value = func_08910C30(game);
    (void)adhoc_new_float_object(game, frame.at(0u), value);
    {
        u32 source = frame.at(0u);
        if (self != source) (void)gt_core_holder_reset(game, self, word(game, source));
        (void)gt_core_holder_destroy(game, source);
    }
}

GT_FUNCTION(0x08836014u, mRaceSound_audience_ref_distance, Void, (Game &game, u32 self, u32, u32 n, Ptr<Object_08836014_3> x)) {
    GT_FRAME(0x20u);
    if (static_cast<s32>(n) > 0) {
        const Ptr<Object_08836014_object> object = x->f0;
        if (object == 0u) (void)gt_core_null_object_check(game);
        const float value = call_pointer(game, object->method_table->f54, {object}).f0;
        (void)func_08910C54(game, value);
        return;
    }
    const float value = func_08910C48(game);
    (void)adhoc_new_float_object(game, frame.at(0u), value);
    {
        u32 source = frame.at(0u);
        if (self != source) (void)gt_core_holder_reset(game, self, word(game, source));
        (void)gt_core_holder_destroy(game, source);
    }
}

GT_FUNCTION(0x0883609Cu, mRaceSound_ambience_ref_distance, Void, (Game &game, u32 self, u32, u32 n, Ptr<Object_0883609C_3> x)) {
    GT_FRAME(0x20u);
    if (static_cast<s32>(n) > 0) {
        const Ptr<Object_0883609C_object> object = x->f0;
        if (object == 0u) (void)gt_core_null_object_check(game);
        const float value = call_pointer(game, object->method_table->f54, {object}).f0;
        (void)func_08910C3C(game, value);
        return;
    }
    const float value = func_08910C60(game);
    (void)adhoc_new_float_object(game, frame.at(0u), value);
    {
        u32 source = frame.at(0u);
        if (self != source) (void)gt_core_holder_reset(game, self, word(game, source));
        (void)gt_core_holder_destroy(game, source);
    }
}

// Loads one car-like record (and up to eight sub-records) of a table from a data node, when its version is 4 or more.
// `version` must be at least 4; `node` is the data node.
GT_FUNCTION(0x08836844u, mRaceSound_setRoadAttributeSoundParameter, Void, (Game &game, u32, u32 version, Ptr<Object_08836844_2> node)) {
    if (static_cast<s32>(version) < 4) return;
    GT_FRAME(0xA0);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    GT_LOCAL(u32, local_10, 0x10u);
    GT_LOCAL(u32, local_20, 0x20u);
    GT_LOCAL(u32, local_24, 0x24u);
    GT_LOCAL(u32, local_2C, 0x2Cu);
    GT_LOCAL(u32, local_30, 0x30u);
    GT_LOCAL(u32, local_50, 0x50u);
    const auto require = [&](u32 value) {
        if (value == 0u) gt_core_null_object_check(game);
    };

    const u32 tag = node->tag;
    require(tag);
    const u32 expected = hInt_holder_class(game);
    if (gt_game_isInstanceOf(game, tag, expected) == 0u) return;

    u32 object = node->f0;
    require(object);
    const u32 group = call_virtual(game, object, 0x3Cu, {object}).v0;
    object = node->tag;
    require(object);
    const u32 slot = call_virtual(game, object, 0x3Cu, {object}).v0;

    GT_LOCAL(Object_08836844_parent_find, root, 0x34u);
    GT_LOCAL(u32, children, 0x38u);
    GT_LOCAL(u32, field, 0x3Cu);
    Holder_copy_3(game, address_of(root), address_of(node->holder));
    hArray_holder_from(game, &children, node + 0xCu);
    Ptr<u8> record = &g_road_attribute_sound_table + group * 0x798u + slot * 0x288u;
    Holder_make_empty(game, address_of(field));

    // Looks `name` up under the node of `parent` into `child`; true when it is there.
    const auto find = [&](Ptr<Object_08836844_parent_find> parent, u32 child, Ptr<u32> key, u32 name) {
        const u32 owner = parent->f0;
        require(owner);
        Symbol_from_text(game, pointer_cast<Object_08A69B3C>(key), name);
        const u32 found = get_attribute_value(game, owner, child, key);
        Symbol_release(game, key);
        return found != 0u;
    };
    const auto integer_of = [&](Ptr<u32> child) {
        const u32 value = *child;
        require(value);
        return call_virtual(game, value, 0x3Cu, {value}).v0;
    };
    const auto float_of = [&](u32 value) {
        require(value);
        return call_virtual(game, value, 0x54u, {value}).f0;
    };

    if (find(&root, address_of(field), &local_30, text_08C9B990)) {
        record[15u] = integer_of(&field);
    }
    if (find(&root, address_of(field), &local_2C, text_08C9B998)) {
        const u32 value = field;
        require(value);
        GT_LOCAL(u32, text, 0x28u);
        call_virtual(game, value, 0xCu, {address_of(text), value});
        libc_strncpy(game, record, text, 0xEu);
        const u32 characters = text;
        const u32 rep = characters - 0xCu;
        if (rep != &g_empty_string_sentinel) {
            const s32 left = static_cast<s32>(exchange_and_add(game, characters - 4u, 0xFFFFFFFFu));
            if (left <= 0) String_free_block(game, rep);
        }
        record[14u] = 0u;
    }
    if (find(&root, address_of(field), &local_24, text_08C9B9A0)) put_float(game, record + 0x18u, float_of(field));
    if (find(&root, address_of(field), &local_20, text_08C9B9A8)) put_float(game, record + 0x1Cu, float_of(field));

    Ptr<Object_08836844_list> list = children;
    require(list);
    const s32 available = static_cast<s32>(list->end - list->start) >> 2;
    put(game, frame.at(0x18), 8u);
    put(game, frame.at(0x1C), static_cast<u32>(available));
    const s32 entries = available < 9 ? available : 8;
    local_50 = static_cast<u32>(entries);
    if (entries > 0) {
        record += 0x20u;
        GT_LOCAL(Object_08836844_parent_find, child, 0x40u);
        GT_LOCAL(Object_0881E0AC_3, value, 0x44u);
        GT_LOCAL(u32, points, 0x48u);
        GT_LOCAL(u32, point, 0x4Cu);
        s32 index = 0;
        do {
            Holder_copy_3(game, address_of(child), word(game, children + 0x14u) + static_cast<u32>(index) * 4u);
            Holder_make_empty(game, address_of(value));
            if (find(&child, address_of(value), frame.at(0x14), text_08C9B990)) {
                record[70u] = integer_of(&value.f0);
            }
            if (find(&child, address_of(value), &local_10, text_08C9B9B0)) {
                record[71u] = integer_of(&value.f0);
            }
            if (find(&child, address_of(value), &local_C, text_08C9B9BC)) {
                record[72u] = integer_of(&value.f0);
            }
            if (find(&child, address_of(value), &local_8, text_08C9B9C4)) {
                record[73u] = integer_of(&value.f0);
            }
            if (find(&child, address_of(value), &local_4, text_08C9B9CC)) {
                // A table of pairs of floats, its size first.
                hArray_holder_from(game, &points, &value);
                const Ptr<Object_08836844_table> table = points;
                require(table);
                const s32 size = static_cast<s32>(table->end - table->start) >> 2;
                record[68u] = static_cast<u32>(size - 1);
                for (s32 at = 0;;) {
                    const Ptr<Object_08836844_current> current = points;
                    require(current);
                    if (at >= static_cast<s32>(current->end - current->start) >> 2) break;
                    hArray_holder_from(game, &point, word(game, points + 0x14u) + static_cast<u32>(at) * 4u);
                    const float first = float_of(word(game, word(game, point + 0x14u)));
                    const float second = float_of(word(game, word(game, point + 0x14u) + 4u));
                    const u32 offset = static_cast<u32>(at) * 16u;
                    put_float(game, word(game, record + 0x40u) + offset, first);
                    ++at;
                    put_float(game, word(game, record + 0x40u) + offset + 4u, second);
                    gt_core_holder_destroy(game, &point);
                }
                gt_core_holder_destroy(game, &points);
            }
            compute_segment_slopes(game, pointer_cast<Object_08910864>(record));
            gt_core_holder_destroy(game, &value.f0);
            gt_core_holder_destroy(game, &child.f0);
            ++index;
            record += 0x4Cu;
        } while (index != entries);
    }
    gt_core_holder_destroy(game, &field);
    gt_core_holder_destroy(game, &children);
    gt_core_holder_destroy(game, &root.f0);
}

// Formats a name from two objects' strings and a measured value into the output string (only when the count is 2 or more).
GT_FUNCTION(0x0883712Cu, mRaceSound_getCameraSEVolume, Void, (Game &game, u32 out, s32 count, Ptr<Object_0883712C_2> pair_value)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_8, 8u);
    if (count < 2) return;
    u32 object = pair_value->f0;
    if (object == 0u) gt_core_null_object_check(game);
    call_pointer(game, Ptr<Object_0883712C_object>(object)->f0->fC, {address_of(local_8), object});
    const u32 key = get_value_or_default(game, &g_racesound_camera_se_volume_first_map, local_8, 0xFFFFFFFFu);
    object = pair_value->f4;
    if (object == 0u) gt_core_null_object_check(game);
    GT_LOCAL(u32, label, 4u);
    call_pointer(game, Ptr<Object_0883712C_object_v2>(object)->f0->fC, {frame.at(0xCu), object});
    const u32 name = get_value_or_default(game, &g_racesound_camera_se_volume_second_map, word(game, frame.at(0xCu)), 0xFFFFFFFFu);
    const float value = get_table_byte_as_float(game, key, name);
    adhoc_new_float_object(game, address_of(label), value);
    const u32 text = label;
    if (out != address_of(label)) gt_core_holder_reset(game, out, text);
    gt_core_holder_destroy(game, &label);
    const u32 second = word(game, frame.at(0xCu));
    if (second - 0xCu != &g_empty_string_sentinel) {
        const u32 refs = exchange_and_add(game, second - 0x4u, 0xFFFFFFFFu);
        if (static_cast<s32>(refs) <= 0) String_free_block(game, second - 0xCu);
    }
    const u32 first = local_8;
    if (first - 0xCu != &g_empty_string_sentinel) {
        const u32 refs = exchange_and_add(game, first - 0x4u, 0xFFFFFFFFu);
        if (static_cast<s32>(refs) <= 0) String_free_block(game, first - 0xCu);
    }
}

GT_FUNCTION(0x088373F4u, mController_the_class, Word, (Game &game)) {
    return g_mcontroller_class;
}

GT_FUNCTION(0x08837400u, mController_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_mcontroller_class = result;
    return result;
}

GT_FUNCTION(0x08837424u, mController_forget_class, Word, (Game &game)) {
    g_mcontroller_class = 0u;
    return ((data_controller_class) & 0xFFFF0000u);
}

GT_FUNCTION(0x08837430u, mController_holder_class, Word, (Game &game)) {
    return mController_the_class(game);
}

GT_FUNCTION(0x08837438u, mController_construct_2, Word, (Game &game, Ptr<mController> self)) {
    GT_FRAME(0x10u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
    self->method_table = methods_of_mController;
    return methods_of_mController;
}

GT_FUNCTION(0x08837468u, mController_construct, Void, (Game &game, Ptr<mController> self)) {
    GT_FRAME(0x10u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
    self->method_table = methods_of_mController;
}

GT_FUNCTION(0x08837498u, func_08837498, Word, (Game &game, u32, Ptr<u8> name)) {
    return find_value_or_default(game, name);
}

GT_FUNCTION(0x088374A0u, func_088374A0, Word, (Game &game, u32, Ptr<u8> name)) {
    return find_value_or_default(game, name);
}

GT_FUNCTION(0x0883750Cu, func_0883750C, Word, (Game &game)) {
    return g_named_entry_kind_0b;
}

GT_FUNCTION(0x08837518u, mController_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_controller_class_record, text_08C9BA20, 0x14u, 0x08837400u, 0x08837DA4u, 0x08837424u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08837574u, mController_take_if_class, Word, (Game &game, u32 out, Ptr<Object_08837574_1> source)) {
    GT_FRAME(0x10u);
    const u32 object = source->f0;
    if (object == 0u) return 0u;
    const u32 type = mController_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, source->f0);
    return 1u;
}

GT_FUNCTION(0x088377E4u, mController_take_or_empty, Void, (Game &game, Ptr<u32> out, Ptr<Object_088377E4_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), 0u);
        return;
    }
    const u32 type = mController_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) != 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), source->f0);
        return;
    }
    GT_FRAME(0x30u);
    GT_LOCAL(u32, made, 0u);
    Holder_make_empty(game, address_of(made));
    const u32 value = made;
    if (value != 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), value);
    }
    gt_core_holder_destroy(game, &made);
}

GT_FUNCTION(0x08837890u, func_08837890, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08837898u, func_08837898, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x088378A0u, func_088378A0, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x088378A8u, func_088378A8, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x088378B0u, mController_holder_from, Void, (Game &game, Ptr<u32> out, u32 source)) {
    Holder_copy(game, out, &g_empty_holder);  // a holder that holds nothing
    mController_take_or_empty(game, out, source);
}

GT_FUNCTION(0x088378F0u, mController_holder_from_2, Void, (Game &game, Ptr<u32> out, u32 source)) {
    Holder_copy(game, out, &g_empty_holder);  // a holder that holds nothing
    mController_take_or_empty(game, out, source);
}

GT_FUNCTION(0x08837930u, mController_new_object, Word, (Game &game, Ptr<u32> self)) {
    GT_FRAME(0x20u);
    const Ptr<mController> block = allocate_memory(game, 0x14u, 4u);
    mController_construct(game, block);
    put(game, frame.at(0u), block);
    return Holder_copy(game, self, frame.at(0u));
}

GT_FUNCTION(0x08837980u, mController_new_object_2, Void, (Game &game, Ptr<u32> out)) {
    GT_FRAME(0x20u);
    const Ptr<mController> object = allocate_memory(game, 0x14u, 0x4u);
    mController_construct(game, object);
    put(game, frame.at(0u), object);
    Holder_copy(game, out, frame.at(0u));
}

GT_FUNCTION(0x088379D0u, func_088379D0, Word, (Game &game, Ptr<mController> self)) {
    self->method_table = methods_of_mController;
    return SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
}

GT_FUNCTION(0x088379E0u, mController_destroy, Word, (Game &game, Ptr<mController> self)) {
    self->method_table = methods_of_mController;
    return SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
}

GT_FUNCTION(0x088379F0u, mController_destroy_and_free, Void, (Game &game, Ptr<mController> self)) {
    self->method_table = methods_of_mController;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A780B0u, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08837A2Cu, mController_new_into, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, made, 0u);
    mController_new_object_2(game, &made);
    if (out != address_of(made)) gt_core_holder_reset(game, out, made);
    return gt_core_holder_destroy(game, &made);
}

GT_FUNCTION(0x08837A6Cu, MController_getVibration, Void, (Game &game, u32 self, u32 count, Ptr<Object_08837A6C_2> list)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    if (static_cast<s32>(count) <= 0) return;
    const Ptr<Object_08837A6C_object> object = list->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 value = call_pointer(game, object->method_table->f3C, {object}).v0;
    const u32 converted = func_0892B8F0(game, value);
    adhoc_new_integer_object(game, address_of(local_0), converted);
    if (self != address_of(local_0)) gt_core_holder_reset(game, self, local_0);
    gt_core_holder_destroy(game, &local_0);
}

GT_FUNCTION(0x08837AECu, MController_getFFBlevel, Void, (Game &game, u32 self, u32 count, Ptr<Object_08837AEC_2> list)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    if (static_cast<s32>(count) <= 0) return;
    const Ptr<Object_08837AEC_object> object = list->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 value = call_pointer(game, object->method_table->f3C, {object}).v0;
    const u32 converted = func_0892B918(game, value);
    adhoc_new_integer_object(game, address_of(local_0), converted);
    if (self != address_of(local_0)) gt_core_holder_reset(game, self, local_0);
    gt_core_holder_destroy(game, &local_0);
}

// `count > 0`: the virtual at +0x3C of the object at *list (klass 0x08C9BA2C) gives a value that 0x0892B940 converts, stored into
// the scratch string (0x08A85B1C), copied into `self` (0x08A5BAD8) when that is not the scratch, and the scratch is released.
GT_FUNCTION(0x08837B6Cu, MController_getFFBassist, Void, (Game &game, u32 self, u32 count, Ptr<Object_08837B6C_2> list)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    if (static_cast<s32>(count) <= 0) return;
    const Ptr<Object_08837B6C_object> object = list->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 value = call_pointer(game, object->method_table->f3C, {object}).v0;
    const u32 converted = func_0892B940(game, value);
    adhoc_new_integer_object(game, address_of(local_0), converted);
    if (self != address_of(local_0)) gt_core_holder_reset(game, self, local_0);
    gt_core_holder_destroy(game, &local_0);
}

} // namespace gt::game
