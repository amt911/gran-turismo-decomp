// Structured rewrites of functions from 08A237A8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CAB.hpp"
#include "gt/globals/08CDE.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D69.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08A2.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A2.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A237A8 {

using namespace gt::game::structured;

namespace {

// Drops one reference to a library string (count at characters-4, record header at characters-0xC); the shared empty
// string 0x08D74FD0 is left alone. scratch is the stack byte the deallocation call receives.
static void release_string_360(Runtime &rt, AllegrexContext &ctx, u32 characters, u32 scratch) {
    const u32 record = characters - 0xCu;
    give(ctx, &g_empty_string_sentinel);
    if (record == &g_empty_string_sentinel) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {characters - 4u, 0xFFFFFFFFu})) <= 0) {
        call(rt, ctx, 0x08B8542Cu, {record, scratch});
    }
}
// Destroys and frees the object whose pointer is stored at `field`, if any, then clears the pointer.
static void delete_pointee_360(Runtime &rt, AllegrexContext &ctx, u32 field) {
    const u32 pointee = word(rt, field);
    give(ctx, pointee);
    if (pointee == 0u) return;
    call(rt, ctx, 0x08ABB678u, {pointee});
    call(rt, ctx, 0x08ABB5F0u, {word(rt, field)});
    put(rt, field, 0u);
}

} // namespace

} // namespace st_08A237A8
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08A237A8;

// If the object (argument 0) has a buffer at +0x6C: calls 0x08AB9144 on the object, frees the buffer and clears the pointer.
GT_FUNCTION(0x08A237A8u, free_buffer_3, Void, (Game &game, Ptr<Object_08A237A8> self)) {
    GT_FRAME(0x10u);
    const u32 buffer = self->buffer;
    if (buffer != 0u) {
        set_buffer_and_size(game, self, 0u, 0u);
        gt_libc_free(game, self->buffer);
        self->buffer = 0u;
    }
}

// Replaces the object's +0x6C buffer by a new one aligned to 0x80 with the size in argument 1, then tail-calls 0x08AB9144
// with the object, the buffer and the size.
GT_FUNCTION(0x08A237ECu, reallocate_aligned_buffer, Void, (Game &game, Ptr<Object_08A237A8> self, u32 size)) {
    u32 buffer;
    {
        GT_FRAME(0x10u);
        free_buffer_3(game, self);
        buffer = static_cast<u32>(gt_libc_memalign(game, 0x80u, size));
        self->buffer = buffer;
    }
    set_buffer_and_size(game, self, buffer, size);
}

// When the object's +0x58 pointer is set, deletes what its +0x5C and +0x60 pointers hold.
GT_FUNCTION(0x08A23838u, delete_held_objects, Void, (Game &game, Ptr<Object_08A23838> object)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08ABBB60> field_58 = object->holder;
    if (field_58 == 0u) return;
    delete_pointee_360(game.rt, game.ctx, object + 0x5Cu);
    delete_pointee_360(game.rt, game.ctx, object + 0x60u);
}

// When argument 2 is positive: 0x08A23C8C builds a holder on the stack, the object at *argument 3 has its virtual +0x3C
// called, and 0x08A23A1C gets the held pointer with that result.
GT_FUNCTION(0x08A23E10u, MEngineSound_allocate, Void, (Game &game, u32, u32 source, u32 count, Ptr<Object_08A23E10_3> object_slot)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    if (signed_of(count) <= 0) return;
    mEngineSound_holder_from(game, &local_0, source);
    const Ptr<Object_08A23A1C> held = local_0;
    if (held == 0u) gt_core_null_object_check(game);
    const u32 object = object_slot->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 value = call_virtual(game, object, 0x3Cu, {object}).v0;
    func_08A23A1C(game, held, value);
    gt_core_holder_destroy(game, &local_0);
}

// Constructor of the object in argument 0: its two list links (+0x10, +0x34), vtables, default fields and the resource
// 0x08ABB9E8 returns at +0x58; both links then point back to the object.
GT_FUNCTION(0x08A24D04u, construct_engine_sound_member, Void, (Game &game, Ptr<Object_08A24D04> self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08911ED8_2> first_link = address_of(self->first_link);
    func_08AB9270(game, self);
    const Ptr<Object_08911ED8_2> second_link = address_of(self->second_link);
    Class_08CD5F28_construct(game, first_link);
    Class_08CD5F28_construct(game, second_link);
    const u32 vtable = &g_empty_string_table;
    self->second_method_table = vtable;
    self->f88 = 1.0f;
    self->f58 = 0u;
    self->f5C = 0u;
    self->f60 = 0u;
    self->method_table = vtable;
    self->f6C = 0u;
    self->f70 = 0u;
    self->f74 = 1.0f;
    self->f78 = 0u;
    self->f7C = 1.0f;
    self->f80 = 1.0f;
    self->f84 = 0u;
    self->f58 = query_listeners_by_name(game, 0u);
    first_link->f10 = self;
    second_link->f10 = self;
}

// When argument 1 is positive: gets an owner for argument 2, looks up its language index and sets the unit system at
// 0x08D6950C from it.
GT_FUNCTION(0x08A25428u, MUnit_SetUnitSystemByLanguage, Void, (Game &game, u32, u32 count, Ptr<u32> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    if (signed_of(count) <= 0) return;
    convert_to_string(game, &local_0, source);
    const Ptr<Object_08A6BFFC> owner = local_0;
    if (owner == 0u) gt_core_null_object_check(game);
    const Ptr<u8> name = func_08A6BFFC(game, owner);
    const u32 language = UnitSystem_get_language_index(game, name);
    gt_core_holder_destroy(game, &local_0);
    UnitSystem_set_unit_system_by_language(game, &g_unit_system, language);
}

// Stores in the holder of argument 0 the value made from the string table (0x08CDEBF8) entry that the word at 0x08D6950C
// selects, releasing the temporary string.
GT_FUNCTION(0x08A26124u, MUnit_GetUnitKeywordOfVelocity, Void, (Game &game, u32 self)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, text, 4u);
    GT_LOCAL(u32, value, 8u);
    const u32 index = g_unit_system->state;
    String_from_text(game, pointer_cast<Object_08B85EB8>(&text), table_velocity_unit_keywords[index], frame.at(1u));
    StringObject_make(game, &value, &text);
    if (self != address_of(value)) gt_core_holder_reset(game, self, value);
    gt_core_holder_destroy(game, &value);
    release_string_360(game.rt, game.ctx, text, frame.at(0u));
}

// Static constructor/destructor dispatch: with priority (argument 1) 0xFFFF, phase (argument 0) 1 tail-calls 0x08A26D68
// and phase 0 tail-calls 0x08A26DA8, both on 0x08CF64FC.
GT_FUNCTION(0x08A26E3Cu, run_static_init_or_fini, Word, (Game &game, u32 phase, u32 priority)) {
    if (phase == 1u) {
        if (priority == 0xFFFFu) return construct_static_light_mutex(game, &g_system_patch_worker);
    } else if (phase == 0u) {
        if (priority == 0xFFFFu) return func_08A26DA8(game, &g_system_patch_worker);
    }
    return 0xFFFFu;
}

// When argument 1 is positive: the object at *argument 2 writes a string (virtual +0xC), 0x08ABDCBC consumes it and the
// string is released.
GT_FUNCTION(0x08A28D8Cu, MProductInformation_SetGameProductNumberShort, Void, (Game &game, u32, u32 count, Ptr<Object_08A28D8C_2> object_slot)) {
    GT_FRAME(0x20u);
    if (signed_of(count) <= 0) return;
    const u32 object = object_slot->f0;
    if (object == 0u) gt_core_null_object_check(game);
    call_virtual(game, object, 0xCu, {frame.at(4u), object});
    set_product_number(game, word(game, frame.at(4u)));
    release_string_360(game.rt, game.ctx, word(game, frame.at(4u)), frame.at(0u));
}

// Static constructor/destructor dispatch: with priority (argument 1) 0xFFFF, phase (argument 0) 1 constructs the objects
// at 0x08CF6558 and 0x08CF6540, phase 0 destroys them in reverse order.
GT_FUNCTION(0x08A29688u, dispatch_script_static_objects, Word, (Game &game, u32 phase, u32 priority)) {
    if (phase != 1u && phase != 0u) {
        return 1u;
    }
    if (priority != 0xFFFFu) return 0xFFFFu;
    if (phase == 1u) {
        {
            GT_FRAME(0x10u);
            Class_08CC56A8_construct(game, &g_08CF6558, text_08CAB9E0, 0u);
        }
        return Class_08CD0E18_construct(game, &g_08CF6540, text_08CAB9EC);
    } else {
        {
            GT_FRAME(0x10u);
            Class_08CD0E18_destroy(game, &g_08CF6540);
        }
        return Class_08CC56A8_destroy(game, &g_08CF6558);
    }
}

// Stores in the holder of argument 0 the value 0x08A76AAC makes from 0x08CF6ED8.
GT_FUNCTION(0x08A29A4Cu, MSystemConfiguration_GetDisplayResolution, Word, (Game &game, u32 self)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    Holder_copy_2(game, address_of(local_0), &g_empty_holder);
    if (self != address_of(local_0)) gt_core_holder_reset(game, self, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

} // namespace gt::game
