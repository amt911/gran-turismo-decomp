// Functions from 08A24000 on, in address order.
#include "gt/globals/08CAB.hpp"
#include "gt/globals/08CD0.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D69.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/globals/08D77.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/08A2.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A2.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08A24008u, get_first_string, Word, (Game &game, u32 value, Ptr<Object_08A24008_1> object)) {
    GT_FRAME(0x10u);
    {
        const u32 self = value;
        String_copy(game, self, address_of(object->first_string_holder->f64));
        return self;
    }
}

// Builds a string from the arguments and assigns it to the output (a1 <= 0: nothing).
GT_FUNCTION(0x08A242F8u, MEngineSound_unloadPreset, Void, (Game &game, u32 output, s32 count, Ptr<u32> values)) {
    if (count <= 0) return;
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    convert_to_string(game, &local_C, values);
    const Ptr<Object_08ABBB20> formatter = query_listeners_by_name(game, 0u);
    const Ptr<Object_08A242F8_source> source = local_C;
    if (source == 0u) gt_core_null_object_check(game);
    const Ptr<Object_08A242F8_table> table = source->method_table;
    call_pointer(game, table->method, {address_of(local_8), source});
    const u32 result = forward_query_to_object(game, formatter, local_8);
    const u32 text = local_8;
    const u32 header = text - 0xCu;
    if (header != &g_empty_string_sentinel) {
        if (static_cast<s32>(exchange_and_add(game, text - 4u, 0xFFFFFFFFu)) <= 0)
            String_free_block(game, header);
    }
    adhoc_new_bool_object(game, address_of(local_4), result);
    if (output != address_of(local_4)) gt_core_holder_reset(game, output, local_4);
    gt_core_holder_destroy(game, &local_4);
    gt_core_holder_destroy(game, &local_C);
}

GT_FUNCTION(0x08A24A54u, MEngineSound_getMufflerToneInfo, Word, (Game &game, u32 out, u32 key)) {
    // Builds a string for a1 through two temporaries and assigns it to the string at a0.
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    hArray_new_object(game, &local_4);
    mEngineSound_holder_from(game, &local_0, key);
    const Ptr<Object_08A24A4C> object = local_0;
    if (object == 0u) gt_core_null_object_check(game);
    func_08A24A4C(game, object, address_of(local_4));
    gt_core_holder_destroy(game, &local_0);
    if (out != address_of(local_4)) gt_core_holder_reset(game, out, local_4);
    return gt_core_holder_destroy(game, &local_4);
}

// MEngineSound_getMufflerToneInfo with other constants:
GT_FUNCTION(0x08A24B0Cu, MEngineSound_getEngineToneInfo, Word, (Game &game, u32 out, u32 key)) {
    // Builds a string for a1 through two temporaries and assigns it to the string at a0.
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    hArray_new_object(game, &local_4);
    mEngineSound_holder_from(game, &local_0, key);
    const Ptr<Object_08A24B04> object = local_0;
    if (object == 0u) gt_core_null_object_check(game);
    func_08A24B04(game, object, address_of(local_4));
    gt_core_holder_destroy(game, &local_0);
    if (out != address_of(local_4)) gt_core_holder_reset(game, out, local_4);
    return gt_core_holder_destroy(game, &local_4);
}

GT_FUNCTION(0x08A24B9Cu, destroy_sound_buffer_and_members, Void, (Game &game, Ptr<Object_08A237A8> self)) {
    GT_FRAME(0x20u);
    free_buffer_3(game, self);
    const auto release = [&](Ptr<Object_08A24B9C_address_release> address, u32 stack_slot) {
        const u32 data = address->f0;
        const u32 representation = data - 0xCu;
        if (representation == &g_empty_string_sentinel) return;
        if (static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu)) <= 0)
            String_free_block(game, representation);
    };
    release(address_of(self->second_release), frame.at(1u));
    release(address_of(self->first_release), frame.at(0u));
    Class_08CD5F28_destroy(game, address_of(self->f34));
    Class_08CD5F28_destroy(game, address_of(self->f10));
    func_08AB9118(game);
}

GT_FUNCTION(0x08A25054u, func_08A25054, Void, (Game &game, Ptr<Object_08A25054> self)) {
    refresh_stream_name_strings(game, self->stream_name_object);
}

// MUpdateContext_clearTickCallback with other constants:
GT_FUNCTION(0x08A2505Cu, MEngineSound_load, Word, (Game &game, u32, u32 source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    mEngineSound_holder_from(game, &local_0, source);
    const Ptr<Object_08A25054> object = local_0;
    if (object == 0u) gt_core_null_object_check(game);
    func_08A25054(game, object);
    return gt_core_holder_destroy(game, &local_0);
}

// Constructor: vtable 0x08CD06F8u at +0; a member of 0x8Cu bytes from 0x08B62344, built by 0x08A24D04u, at +0x14u.
// Its function-local static at 0x08D77140u (guard byte 0x08D77138u; first use: 0x08B6441C takes the guard, then vtable 0x08CD0DE8u and 0x08B64494 releases it)
// is stored at +0x14u+4. v0/v1 are 0x08D70000u unless a call left them.
GT_FUNCTION(0x08A25158u, mEngineSound_construct, Void, (Game &game, Ptr<mEngineSound> self)) {
    GT_FRAME(0x10u);
    {
        SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
    }
    self->method_table = methods_of_mEngineSound;
    const Ptr<Object_08A24D04> member = static_cast<u32>(operator_new(game, 0x8Cu));
    construct_engine_sound_member(game, member);
    self->handle.f0 = member;
    const Ptr<Object_08A25158_handle> handle = address_of(self->handle);
    const Ptr<s8> guard = table_engine_sound_is_ready;
    const Ptr<u32> object = table_engine_sound_object;
    const u32 flag = static_cast<u32>(*guard);
    if (flag == 0u) {
        const u32 acquired = static_cast<u32>(cxa_guard_acquire(game, guard));
        if (acquired != 0u) {
            *object = methods_08CD0DE8;
            cxa_guard_release(game, pointer_cast<Object_08B64494>(guard));
        }
    }
    handle->f4 = object;
}

GT_FUNCTION(0x08A25208u, mEngineSound_new_object, Void, (Game &game, Ptr<u32> out)) {
    GT_FRAME(0x20u);
    const Ptr<mEngineSound> object = allocate_memory(game, 0x1Cu, 0x4u);
    mEngineSound_construct(game, object);
    put(game, frame.at(0u), object);
    Holder_copy(game, out, frame.at(0u));
}

GT_FUNCTION(0x08A25258u, mEngineSound_new_into, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, made, 0u);
    mEngineSound_new_object(game, &made);
    if (out != address_of(made)) gt_core_holder_reset(game, out, made);
    return gt_core_holder_destroy(game, &made);
}

GT_FUNCTION(0x08A25A48u, MUnit_IsCalendarTypeDayFirst, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, slot, 0u);
    const u32 mode = func_08B49688(game, g_language_setting->language_index);
    adhoc_new_integer_object(game, address_of(slot), (mode ^ 1u) == 0u ? 1u : 0u);
    {
        if (out != address_of(slot)) gt_core_holder_reset(game, out, slot);
        return gt_core_holder_destroy(game, &slot);
    }
}

GT_FUNCTION(0x08A261E0u, MUnit_GetUnitOfTemperature, Void, (Game &game, u32 destination)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, temp, 8u);
    GT_LOCAL(u32, text, 4u);
    const u32 integer = UnitSystem_get_unit_of_temperature(game, pointer_cast<Object_08B48DCC>(&g_unit_system));
    String_from_text(game, pointer_cast<Object_08B85EB8>(&text), integer, frame.at(1u));
    StringObject_make(game, &temp, &text);
    if (destination != address_of(temp)) gt_core_holder_reset(game, destination, temp);
    gt_core_holder_destroy(game, &temp);
    {
        u32 data = text;
        const u32 representation = data - 0xCu;
        if (representation != &g_empty_string_sentinel) {
            const s32 remaining = static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu));
            if (remaining <= 0) String_free_block(game, representation);
        }
    }
}

GT_FUNCTION(0x08A26290u, MUnit_GetUnitOfRpm, Void, (Game &game, u32 destination)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, temp, 8u);
    GT_LOCAL(u32, text, 4u);
    const u32 integer = UnitSystem_get_unit_of_rpm(game, pointer_cast<Object_08B48C30>(&g_unit_system));
    String_from_text(game, pointer_cast<Object_08B85EB8>(&text), integer, frame.at(1u));
    StringObject_make(game, &temp, &text);
    if (destination != address_of(temp)) gt_core_holder_reset(game, destination, temp);
    gt_core_holder_destroy(game, &temp);
    {
        u32 data = text;
        const u32 representation = data - 0xCu;
        if (representation != &g_empty_string_sentinel) {
            const s32 remaining = static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu));
            if (remaining <= 0) String_free_block(game, representation);
        }
    }
}

GT_FUNCTION(0x08A263E8u, MUnit_GetUnitOfTorque, Void, (Game &game, u32 destination)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, temp, 8u);
    GT_LOCAL(u32, text, 4u);
    const u32 integer = UnitSystem_get_unit_of_torque(game, pointer_cast<Object_08B48CB8>(&g_unit_system));
    String_from_text(game, pointer_cast<Object_08B85EB8>(&text), integer, frame.at(1u));
    StringObject_make(game, &temp, &text);
    if (destination != address_of(temp)) gt_core_holder_reset(game, destination, temp);
    gt_core_holder_destroy(game, &temp);
    {
        u32 data = text;
        const u32 representation = data - 0xCu;
        if (representation != &g_empty_string_sentinel) {
            const s32 remaining = static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu));
            if (remaining <= 0) String_free_block(game, representation);
        }
    }
}

GT_FUNCTION(0x08A26498u, MUnit_GetUnitOfPower, Void, (Game &game, u32 destination)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, temp, 8u);
    GT_LOCAL(u32, text, 4u);
    const u32 integer = UnitSystem_get_unit_of_power(game, pointer_cast<Object_08B48C30>(&g_unit_system));
    String_from_text(game, pointer_cast<Object_08B85EB8>(&text), integer, frame.at(1u));
    StringObject_make(game, &temp, &text);
    if (destination != address_of(temp)) gt_core_holder_reset(game, destination, temp);
    gt_core_holder_destroy(game, &temp);
    {
        u32 data = text;
        const u32 representation = data - 0xCu;
        if (representation != &g_empty_string_sentinel) {
            const s32 remaining = static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu));
            if (remaining <= 0) String_free_block(game, representation);
        }
    }
}

GT_FUNCTION(0x08A26548u, MUnit_GetUnitOfVelocity, Void, (Game &game, u32 destination)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, temp, 8u);
    GT_LOCAL(u32, text, 4u);
    const u32 integer = UnitSystem_get_unit_of_velocity(game, pointer_cast<Object_08B48BFC>(&g_unit_system));
    String_from_text(game, pointer_cast<Object_08B85EB8>(&text), integer, frame.at(1u));
    StringObject_make(game, &temp, &text);
    if (destination != address_of(temp)) gt_core_holder_reset(game, destination, temp);
    gt_core_holder_destroy(game, &temp);
    {
        u32 data = text;
        const u32 representation = data - 0xCu;
        if (representation != &g_empty_string_sentinel) {
            const s32 remaining = static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu));
            if (remaining <= 0) String_free_block(game, representation);
        }
    }
}

GT_FUNCTION(0x08A26B98u, register_script_method, Void, (Game &game, Ptr<u32> self)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08A69B3C, local_0, 0u);
    (void)Symbol_from_text(game, &local_0, text_08CAB304);
    const Ptr<hModule> object = allocate_memory(game, 56u, 4u);
    (void)hModule_construct(game, object, &local_0.symbol);
    put(game, frame.at(4u), object);
    (void)Holder_copy(game, self, frame.at(4u));
    (void)Symbol_release(game, &local_0.symbol);
    const Ptr<Object_08A8220C> target = *self;
    if (target == 0u) (void)gt_core_null_object_check(game);
    (void)register_named_method(game, pointer_cast<Object_08808D54>(target), text_08CAB314, 0x08A26C38u);
}

// Calls 08B28DCC on self, then clears its fields: words at +0x28, +0x30, +0x34, bytes at +0x2C and +0x2D.
GT_FUNCTION(0x08A26D68u, construct_static_light_mutex, Word, (Game &game, Ptr<Object_08A26D68> self)) {
    GT_FRAME(0x10u);
    const u32 returned = LightMutex_create(game, address_of(self->f0));
    self->f0.channel.tail = 0u;
    self->f0.channel.waiters = 0u;
    put8(game, self + 0x2Cu, 0u);
    put8(game, self + 0x2Du, 0u);
    self->f0.channel.head = 0u;
    return returned;
}

GT_FUNCTION(0x08A26DA0u, func_08A26DA0, Word, (Game &game, u32 object)) {
    return LightMutex_delete_mutex(game, object);
}

GT_FUNCTION(0x08A26DA8u, func_08A26DA8, Word, (Game &game, u32 object)) {
    return LightMutex_delete_mutex(game, object);
}

GT_FUNCTION(0x08A26DB0u, start_system_patch_worker, Word, (Game &game, Ptr<Object_08A26DB0> self, u32 argument_value)) {
    u32 result = 0u;
    // Starts the object's worker: clears its state and creates it from a parameter block on the stack.
    GT_FRAME(0x20);
    GT_LOCAL(u32[2], local_0, 0u);
    self->f30 = argument_value;
    self->f2C = 0;
    self->f2D = 0;
    self->f34 = 0;
    local_0[1] = 0x10000u;
    put(game, frame.at(0xC), self);
    put(game, frame.at(0x8), 0x08A270A4u);
    local_0[0] = 0;
    const u32 first = get_ranged_priority(game, 1, 0);
    const u32 second = func_08B2E134(game, first);
    self->thread_record = (result = create_tagged_thread_record(game, frame.at(0x8), address_of(local_0[0]), second, 0));
    return result;
}

// Calls the helper with a constant object and function.
GT_FUNCTION(0x08A26E28u, MSystemPatch_startInstall, Word, (Game &game)) {
    static_cast<void>(game.rt);
    return start_system_patch_worker(game, pointer_cast<Object_08A26DB0>(&g_system_patch_worker), 0x08B0DAB8u);
}

GT_FUNCTION(0x08A26E98u, MSystemPatch_begin, Word, (Game &game)) {
    return begin_all_patches(game);
}

GT_FUNCTION(0x08A26EA0u, MSystemPatch_end, Word, (Game &game)) {
    return end_all_items_2(game);
}

GT_FUNCTION(0x08A26EA8u, MSystemPatch_clear, Word, (Game &game)) {
    return clear_all_items_2(game);
}

// MSystemPatch_startInstall with other constants:
GT_FUNCTION(0x08A26EB0u, MSystemPatch_startPrepare, Word, (Game &game)) {
    static_cast<void>(game.rt);
    return start_system_patch_worker(game, pointer_cast<Object_08A26DB0>(&g_system_patch_worker), 0x08B0D9B0u);
}

GT_FUNCTION(0x08A26EC4u, MSystemPatch_startDownload, Word, (Game &game)) {
    static_cast<void>(game.rt);
    return start_system_patch_worker(game, pointer_cast<Object_08A26DB0>(&g_system_patch_worker), 0x08B0DA08u);
}

// 0x08A26ED8 (a0 = an object): 0x08B344E0(object), the member at +0x28 is taken and cleared in 0x08B3457C's delay slot,
// the frame is popped, and a non-null member is tail-called through 0x08B1B99C; otherwise v0 = 0x08B3457C's answer.
GT_FUNCTION(0x08A26ED8u, release_worker_thread_handle, Word, (Game &game, Ptr<Object_08A26ED8> self)) {
    u32 result = 0u;
    u32 member = 0u;
    {
        GT_FRAME(0x10u);
        gt_libc_page_heap_heap_lock(game, self);
        member = self->worker_thread_handle;
        self->worker_thread_handle = 0u;
        result = static_cast<u32>(gt_libc_page_heap_heap_unlock(game, self));
    }
    if (member == 0u) return result;
    return destroy_and_delete_global_thread(game, member);
}

GT_FUNCTION(0x08A26F30u, MSystemPatch_syncPrepare, Word, (Game &game)) {
    return release_worker_thread_handle(game, pointer_cast<Object_08A26ED8>(&g_system_patch_worker));
}

GT_FUNCTION(0x08A26F3Cu, get_patch_worker_progress, Word, (Game &game, Ptr<Object_08A26ED8> self, u32 keep_flag)) {
    GT_FRAME(0x20u);
    const bool keep = (keep_flag & 0xFFu) != 0u;

    (void)gt_libc_page_heap_heap_lock(game, self);
    const bool running = self->running != 0u;
    s32 result = 0;
    if (running) {
        result = -static_cast<s32>(find_first_nonzero_answer(game));
        if (result == 0) result = self->succeeded != 0u ? 0 : -2;
    } else if (!keep) {
        const float value = get_item_sum_ratio(game);
        const float scaled = value * 100.0f * 10000.0f;
        const s32 stored = static_cast<s32>(truncated_word(scaled));
        self->progress = static_cast<u32>(stored < 0xF423F ? stored : 0xF423F);
    }
    (void)gt_libc_page_heap_heap_unlock(game, self);

    if (self->worker_thread_handle != 0u) {
        if (keep) {
            (void)call_method_on_all_items_3(game);
            (void)release_worker_thread_handle(game, self);
        } else if (running) {
            (void)release_worker_thread_handle(game, self);
        }
    }
    return result != 0 ? static_cast<u32>(result) : u32(self->progress);
}

GT_FUNCTION(0x08A270A4u, func_08A270A4, Word, (Game &game, Ptr<Object_08A2703C> object)) {
    return run_callback_and_record_result(game, object);
}

GT_FUNCTION(0x08A2741Cu, MSystemPatch_existPatch, Word, (Game &game, u32 value)) {
    GT_FRAME(0x20u);
    {
        u32 out = value;
        u32 slot = frame.at(0x0u);
        adhoc_new_bool_object(game, slot, 0u);
        if (out != slot) gt_core_holder_reset(game, out, word(game, slot));
        return gt_core_holder_destroy(game, slot);
    }
}

GT_FUNCTION(0x08A27460u, MSystemPatch_installedPatch, Word, (Game &game, u32 self)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 value = are_all_patches_installed(game);
    adhoc_new_bool_object(game, address_of(local_0), value);
    if (self != address_of(local_0)) gt_core_holder_reset(game, self, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

GT_FUNCTION(0x08A274A8u, MSystemPatch_freeKBSize, Word, (Game &game, u32 self)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 value = sum_freeable_pages(game);
    adhoc_new_integer_object(game, address_of(local_0), value);
    if (self != address_of(local_0)) gt_core_holder_reset(game, self, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

GT_FUNCTION(0x08A274F0u, MSystemPatch_needKBSize, Word, (Game &game, u32 self)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 value = sum_needed_pages(game);
    adhoc_new_integer_object(game, address_of(local_0), value);
    if (self != address_of(local_0)) gt_core_holder_reset(game, self, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

GT_FUNCTION(0x08A277C0u, MSystemPatch_postProcess, Word, (Game &game, u32 self)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, temporary, 0u);
    const u32 value = post_process_all_patches(game);
    adhoc_new_bool_object(game, address_of(temporary), value);
    if (self != address_of(temporary)) gt_core_holder_reset(game, self, temporary);
    return gt_core_holder_destroy(game, &temporary);
}

// Makes the product information script class for `holder`: the name symbol, a 0x38-byte object built from it and handed to the
// holder, then its 32 methods registered through register_named_method (an empty holder is reported first).
GT_FUNCTION(0x08A278B0u, register_product_info_methods, Void, (Game &game, Ptr<u32> holder)) {
    static constexpr u32 methods[][2] = {
        {text_08CAB594, 0x08A29408u}, {text_08CAB5B0, 0x08A29338u}, {text_08CAB5CC, 0x08A29268u},
        {text_08CAB5E8, 0x08A29190u}, {text_08CAB604, 0x08A290B8u}, {text_08CAB620, 0x08A29010u},
        {text_08CAB638, 0x08A28F68u}, {text_08CAB654, 0x08A28EC0u}, {text_08CAB66C, 0x08A28E18u},
        {text_08CAB688, 0x08A28D8Cu}, {text_08CAB6A4, 0x08A28CE4u}, {text_08CAB6B8, 0x08A28C3Cu},
        {text_08CAB6C4, 0x08A28B94u}, {text_08CAB6D8, 0x08A28AECu}, {text_08CAB6F0, 0x08A28A44u},
        {text_08CAB700, 0x08A2899Cu}, {text_08CAB710, 0x08A28884u}, {text_08CAB720, 0x08A27F20u},
        {text_08CAB734, 0x08A287DCu}, {text_08CAB744, 0x08A28734u}, {text_08CAB75C, 0x08A2868Cu},
        {text_08CAB770, 0x08A285E4u}, {text_08CAB784, 0x08A2853Cu}, {text_08CAB798, 0x08A28494u},
        {text_08CAB7B0, 0x08A283ECu}, {text_08CAB7C0, 0x08A28344u}, {text_08CAB7D0, 0x08A2829Cu},
        {text_08CAB7E0, 0x08A27F68u}, {text_08CAB7F0, 0x08A27FB0u}, {text_08CAB808, 0x08A281F4u},
        {text_08CAB824, 0x08A280D4u}, {text_08CAB838, 0x08A2811Cu},
    };
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08A69B3C, local_0, 0u);
    Symbol_from_text(game, &local_0, text_08CAB578);
    const Ptr<hModule> object = allocate_memory(game, 0x38u, 4u);
    hModule_construct(game, object, &local_0.symbol);
    put(game, frame.at(4u), object);
    Holder_copy(game, holder, frame.at(4u));
    Symbol_release(game, &local_0.symbol);
    for (const auto &method : methods) {
        const Ptr<Object_08A8220C> target = *holder;
        if (target == 0u) gt_core_null_object_check(game);
        register_named_method(game, pointer_cast<Object_08808D54>(target), method[0], method[1]);
    }
}

GT_FUNCTION(0x08A27F68u, MProductInformation_GetSVNRevision, Word, (Game &game, u32 self)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, temporary, 0u);
    const u32 value = get_svn_revision(game);
    adhoc_new_integer_object(game, address_of(temporary), value);
    if (self != address_of(temporary)) gt_core_holder_reset(game, self, temporary);
    return gt_core_holder_destroy(game, &temporary);
}

} // namespace gt::game
