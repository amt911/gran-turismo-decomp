// Structured rewrites of functions from 08A10268 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C8E.hpp"
#include "gt/globals/08CA9.hpp"
#include "gt/globals/08CB9.hpp"
#include "gt/globals/08CD0.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08CFF.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08B8.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/089F.hpp"
#include "gt/types/08A1.hpp"
#include "gt/types/08C1.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A2.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A10268 {

using namespace gt::game::structured;

namespace {

// Drops the temporary string whose data pointer is stored at `text` (the shared empty string is left alone).
static void release_text_357(Runtime &rt, AllegrexContext &ctx, u32 text, u32 scratch) {
    const u32 data = word(rt, text);
    const u32 header = data - 0xCu;
    give(ctx, &g_empty_string_sentinel);
    if (header == &g_empty_string_sentinel) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {header, scratch});
}

// Makes `handle` the weakly held object at object+0x38: retains it and releases the one held before.
static void replace_held_357(Runtime &rt, AllegrexContext &ctx, u32 object, u32 handle) {
    if (handle != 0u) call(rt, ctx, guest::object_retain_weak, {handle});
    const u32 old = word(rt, object + 0x38u);
    give(ctx, old);
    if (old != 0u) call(rt, ctx, guest::object_release_weak, {old});
    put(rt, object + 0x38u, handle);
}

} // namespace

} // namespace st_08A10268
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08A10268;

// When a2 > 0: reads a string holder, asks *a3 (virtual +0x3C) and stores whether the answer is non-zero at string+offset.
static void store_answer_357(Game &game, u32 source, s32 count, u32 holder, u32 offset) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    if (count <= 0) return;
    mStream_holder_from(game, &local_0, source);
    const u32 string = local_0;
    if (string == 0u) gt_core_null_object_check(game);
    const u32 object = word(game, holder);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 flag = call_virtual(game, object, 0x3Cu, {object}).v0 != 0u ? 1u : 0u;
    put8(game, string + offset, flag);
    gt_core_holder_destroy(game, &local_0);
}

// Destructor of the object in a0: resets its two vtables, releases the weak object at +0x74 and the four holders at
// +0x64..+0x70, then goes on into 0x089BBAC8.
GT_FUNCTION(0x08A10268u, mActor_destroy, Word, (Game &game, Ptr<mActor> self)) {
    {
        GT_FRAME(0x10u);
        const u32 owner = word(game, self + 0x74u);
        self->method_table = methods_of_mActor;
        self->second_method_table = methods_08CB92DC;
        if (owner != 0u) gt_core_object_release_weak(game, owner);
        gt_core_holder_destroy(game, self + 0x70u);
        gt_core_holder_destroy(game, self + 0x6Cu);
        gt_core_holder_destroy(game, self + 0x68u);
        gt_core_holder_destroy(game, address_of(self->core_holder));
    }
    return mNode_destroy_2(game, pointer_cast<mNode>(self));
}

// Set-up of the screen object in a0: its virtual +0x108 gets a formatted string, a new handle replaces the one at
// +0x38 and two handlers are registered.
GT_FUNCTION(0x08A11D04u, mActivateEvent_register_members, Word, (Game &game, Ptr<Object_08808D54> self)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08B85EB8, text, 4u);
    const u32 method = self->method_table->registration_method;
    String_from_text(game, &text, text_08CA98D8, frame.at(1u));
    call_pointer(game, method, {self, address_of(text)});
    release_text_357(game.rt, game.ctx, address_of(text), frame.at(0u));
    const u32 handle = mWidgetEvent_the_class(game);
    replace_held_357(game.rt, game.ctx, self, handle);
    register_method_by_symbol(game, self, &g_method_symbol, 0x08A11C60u);
    return register_value_member_with_pair(game, self, table_member_registrations, 0x08A11A98u);
}

// a2 > 0 enables it; a3 is a holder of the object asked. The yes/no answer goes to byte +0x1D of the string.
GT_FUNCTION(0x08A12190u, set_loop_flag, Void, (Game &game, u32, u32 source, s32 count, u32 holder)) {
    store_answer_357(game, source, count, holder, 0x1Du);
}

// a2 > 0 enables it; a3 is a holder of the object asked. The yes/no answer goes to byte +0x1E of the string.
GT_FUNCTION(0x08A12218u, store_yes_no_answer_byte, Void, (Game &game, u32, u32 source, s32 count, u32 holder)) {
    store_answer_357(game, source, count, holder, 0x1Eu);
}

// Refreshes the object in a0: the two scales at +0x1B0/+0x1B4 become the size read by 0x08ACCB50 divided by 512 (1.0
// when unavailable), then the part at +0x240 and the two timers are updated.
GT_FUNCTION(0x08A12B60u, update_scales_and_timers, Void, (Game &game, Ptr<Object_08A12AE0> self)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08A13B34_1, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    get_entry_word_pair(game, address_of(self->stream_control), 0u, &local_0, &local_4);
    const u32 record = self->f140.f8;
    const u32 available = func_08A197F0(game, address_of(self->f140));
    if (record != 0u && available != 0u) {
        const float width = static_cast<float>(s32_at(game, address_of(local_0)));
        const float height = static_cast<float>(s32_at(game, address_of(local_4)));
        self->f140.outline_value = width * float_of(0x3B000000u);
        put_float(game, self + 0x1B4u, height * float_of(0x3B000000u));
    } else {
        put_float(game, self + 0x1B4u, 1.0f);
        self->f140.outline_value = 1.0f;
    }
    func_08ACCB98(game);
    func_08A128E0(game, self + 0x1E0u, 0x3E9u, 0x7530u);
    func_08A128E0(game, self + 0x1CCu, 0x3E9u, 0xEA60u);
}

// Update of the object in a0 according to its state at +0xC (1: sets the byte at +0x40; 2: runs the part at +0x200),
// between 0x08B34888 and 0x08B34B24 on the part at +0x10.
GT_FUNCTION(0x08A1371Cu, update_by_state_locked, Void, (Game &game, Ptr<Object_08A12AE0> object)) {
    {
        GT_FRAME(0x10u);
        RecursiveLock_acquire(game, address_of(object->lock));
        const u32 state = object->state;
        if (state == 1u) {
            put8(game, object + 0x40u, state);
        } else if (state == 2u) {
            signal_waiter_locked(game, object + 0x200u);
        }
    }
    RecursiveLock_release(game, address_of(object->lock));
}

// Constructor of the object in a0 (a1-a3 go to the base constructor): vtable, members, sub-objects and default values.
GT_FUNCTION(0x08A13FC8u, Class_08CD0418_construct_2, Word, (Game &game, Ptr<Object_08A12AE0> self)) {
    const Ptr<Object_08ACCB50> view = address_of(self->stream_control);
    GT_FRAME(0x30u);
    GT_LOCAL(u32[2], local_0, 0u);
    Class_08CCEFF8_construct(game, pointer_cast<u32>(self));
    self->method_table = pointer_cast<Object_08A12AE0_0>(methods_08CD0418);
    self->state = 0u;
    RecursiveLock_reset(game, address_of(self->lock));

    put(game, frame.at(8u), 0x08A13BE0u);
    put(game, frame.at(0xCu), self);
    local_0[1] = 0x10000u;
    local_0[0] = 0u;
    const u32 first = get_ranged_priority(game, 3u, 0u);
    const u32 second = func_08B2E134(game, first);
    self->lock.node.f0 = create_tagged_thread_record(game, frame.at(8u), address_of(local_0[0]), second, 0u);

    put8(game, self + 0x40u, 0u);
    put8(game, self + 0x41u, 0u);
    for (u32 offset = 0x44u; offset <= 0x58u; offset += 4u) put(game, self + offset, 0u);
    Class_08CD04A0_construct(game, self + 0x5Cu);
    for (u32 offset = 0x78u; offset <= 0x9Cu; offset += 4u) put(game, self + offset, 0u);
    Class_08CD9600_construct_2(game, self + 0xA0u);
    Class_08CD0658_construct_2(game, self + 0x140u);
    Class_08CD0658_construct_2(game, self + 0x178u);

    put(game, self + 0x1B8u, 4u);
    put(game, self + 0x1C0u, 0u);
    put(game, self + 0x1C4u, 0u);
    self->f140.outline_value = 1.0f;
    put_float(game, self + 0x1B4u, 1.0f);
    put(game, self + 0x1BCu, 0u);
    put(game, self + 0x1C8u, 0u);
    for (u32 i = 0u; i < 8u; ++i) put8(game, self + 0x1F4u + i, 0u);
    self->f140.scale_x = 0.0f;
    RecursiveLock_reset(game, self + 0x200u);
    Class_08CD6B28_construct_2(game, view);

    put8(game, self + 0x780u, 0u);
    put8(game, self + 0x781u, 0u);
    put8(game, self + 0x782u, 0u);
    put(game, self + 0x784u, 0u);
    initialize_entries_with_slices(game, self + 0x78u, 1u, 0u, 0u);
    initialize_entries_with_slices(game, self + 0x8Cu, 1u, 0u, 0u);
    func_08A128E0(game, self + 0x1CCu, 0u, 0u);
    func_08A128E0(game, self + 0x1E0u, 0u, 0u);
    func_08ACCC38(game);
    set_mode_and_value_pair(game, view, 0u);
    return func_08ACF184(game, g_global_manager, 1u);
}

// Gives the object at a0+0x18 a value: 0 when the flag in flag_word (low byte) is set, otherwise the one 0x089C4FD4 reads
// from the object fetched by 0x089C9C34.
GT_FUNCTION(0x08A14374u, update_value_unless_cleared, Void, (Game &game, Ptr<Object_08A14374> self, u32 flag_word)) {
    const u32 flag = flag_word & 0xFFu;
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    if (flag != 0u) {
        set_value_locked(game, address_of(self->f18), 0u);
        return;
    }
    get_shared_manager_singleton(game, address_of(local_0));
    const Ptr<Object_089C4FD4> object = local_0;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 value = func_089C4FD4(game, object);
    set_value_locked(game, address_of(self->f18), value);
    gt_core_holder_destroy(game, &local_0);
}

// Creates the 0x1B0-byte object with its default strings and hands it to the owner in a0 (0x08A2A218).
GT_FUNCTION(0x08A14778u, create_menu_object_manager, Void, (Game &game, u32 owner)) {
    GT_FRAME(0x30u);
    const Ptr<mMenuGameObjectManager> object = allocate_memory(game, 0x1B0u, 4u);
    mGameObjectManager_construct_2(game, pointer_cast<mGameObjectManager>(object));
    const Ptr<Object_08A1A8C0> member = address_of(object->embedded_object);
    object->method_table = methods_of_mMenuGameObjectManager;
    Class_08CD0698_construct_2(game, member);
    RecursiveLock_reset(game, object + 0xACu);
    RecursiveLock_reset(game, object + 0xD8u);

    const Ptr<u8> name = object + 0x10Du;
    const Ptr<u8> code = object + 0x18Du;
    put(game, object + 0x104u, 0u);
    put(game, object + 0x108u, 0u);
    put8(game, object + 0x10Cu, 0u);
    for (u32 offset = 0u; offset < 0x80u; offset += 4u) put_unaligned(game, name + offset, word(game, data_menu_object_manager_name + offset));
    for (u32 offset = 0u; offset < 0x20u; offset += 4u) put_unaligned(game, code + offset, word(game, &g_menu_object_manager_table + offset));
    gt_libc_memset(game, name, 0u, 0x80u);
    gt_libc_memset(game, code, 0u, 0x20u);
    libc_strncpy(game, name, text_08CA9A84, 0x80u);
    object->embedded_object_pointer = member;
    put(game, frame.at(0u), object);
    func_08A2A218(game, owner, frame.at(0u));
}

// Set-up of the screen object in a0: its virtual +0x108 gets a formatted string, a new handle replaces the one at
// +0x38 and the event handlers are registered.
GT_FUNCTION(0x08A14980u, mMenuGameObjectManager_register_members, Word, (Game &game, Ptr<Object_08808D54> self)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08B85EB8, text, 4u);
    const u32 method = self->method_table->registration_method;
    String_from_text(game, &text, text_08CA9A6C, frame.at(1u));
    call_pointer(game, method, {self, address_of(text)});
    release_text_357(game.rt, game.ctx, address_of(text), frame.at(0u));
    const u32 handle = mGameObjectManager_the_class(game);
    replace_held_357(game.rt, game.ctx, self, handle);
    register_method_by_symbol(game, self, &g_method_symbol, 0x08A14940u);
    register_native_method(game, self, text_08CA9AAC, 0x08A14FF0u);
    register_native_method(game, self, text_08CA9AB8, 0x08A146ECu);
    register_native_method(game, self, text_08CA9AC4, 0x08A14650u);
    register_native_method(game, self, text_08CA9AD0, 0x08A1503Cu);
    register_native_method(game, self, text_08CA9AE0, 0x08A1511Cu);
    register_native_method(game, self, text_08CA9AE8, 0x08A1424Cu);
    return register_native_method(game, self, text_08CA9AF0, 0x08A14254u);
}

// When the level in count is positive: builds a string from the object referenced by a3 (virtual +0xC) and passes it to
// 0x08A142B8 on the object that 0x08A14610 returns in a holder.
GT_FUNCTION(0x08A1503Cu, MMenuGameObjectManager_setProjectRoot, Void, (Game &game, u32, u32 object_reference, u32 count, Ptr<Object_08A1503C_3> reference)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, holder, 8u);
    GT_LOCAL(Object_08A142B8_1, text, 4u);
    if (signed_of(count) <= 0) return;
    mMenuGameObjectManager_holder_from(game, address_of(holder), object_reference);
    const Ptr<Object_08A142B8> target = holder;
    if (target == 0u) gt_core_null_object_check(game);
    const u32 source = reference->source;
    if (source == 0u) gt_core_null_object_check(game);
    call_virtual(game, source, 0xCu, {address_of(text), source});
    func_08A142B8(game, target, &text);
    release_text_357(game.rt, game.ctx, address_of(text), frame.at(0u));
    gt_core_holder_destroy(game, &holder);
}

} // namespace gt::game
