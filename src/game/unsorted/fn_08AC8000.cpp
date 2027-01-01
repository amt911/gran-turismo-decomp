// Functions from 08AC8000 on, in address order.
#include "gt/globals/08CB4.hpp"
#include "gt/globals/08CD6.hpp"
#include "gt/globals/08CDF.hpp"
#include "gt/globals/08CFF.hpp"
#include "gt/globals/08D00.hpp"
#include "gt/globals/08D40.hpp"
#include "gt/globals/08D69.hpp"
#include "gt/globals/08D70.hpp"
#include "gt/globals/08D77.hpp"
#include "gt/types/08A1.hpp"
#include "gt/types/08A2.hpp"
#include "gt/types/08AC.hpp"
#include "gt/types/08AD.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/dialogs.hpp"
#include "gt/platform/sound.hpp"

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08AC8484u, func_08AC8484, Word, (Game &game, Ptr<Object_08AC7E5C> self)) {
    return run_atrac_stream_loop(game, self);
}

// Pumps events while the busy flag stays set.
GT_FUNCTION(0x08AC848Cu, wait_while_busy, Word, (Game &game)) {
    GT_FRAME(0x10u);
    u32 busy = g_busy_flag;
    while (busy != 0u) {
        sleep_microseconds(game, 0x18D86u);
        const u32 result = is_headphone_connected(game);
        select_audio_output_entry(game, result);
        busy = g_busy_flag;
    }
    return busy;
}

// 0x08AC84E4: base constructor, vtable 0x08CD67A0 at +0, zero at +0x18; v0 = the vtable.
GT_FUNCTION(0x08AC84E4u, Class_08CD67A0_construct, Word, (Game &game, Ptr<Object_08AC84E4> self)) {
    GT_FRAME(0x10u);
    Class_08CD5F48_construct_2(game, pointer_cast<Object_08AB94E4>(self));
    self->method_table = methods_08CD67A0;
    self->f18 = 0u;
    return methods_08CD67A0;
}

// 0x08AC8518: same body as 0x08AC84E4.
GT_FUNCTION(0x08AC8518u, Class_08CD67A0_construct_2, Word, (Game &game, Ptr<Object_08AC84E4> self)) {
    GT_FRAME(0x10u);
    Class_08CD5F48_construct_2(game, pointer_cast<Object_08AB94E4>(self));
    self->method_table = methods_08CD67A0;
    self->f18 = 0u;
    return methods_08CD67A0;
}

// jal 0x08AB9BF4(this, a1), then a1 at +0x18 of this and the vtable 0x08CD67A0 at +0; v0 = the vtable.
GT_FUNCTION(0x08AC854Cu, Class_08CD67A0_construct_3, Word, (Game &game, Ptr<Object_08AC84E4> self, u32 arg)) {
    {
        GT_FRAME(0x10u);
        Class_08CD5F48_construct_2(game, pointer_cast<Object_08AB94E4>(self));
    }
    self->f18 = arg;
    self->method_table = methods_08CD67A0;
    return methods_08CD67A0;
}

GT_FUNCTION(0x08AC85CCu, func_08AC85CC, Word, (Game &game, Ptr<Object_08AC84E4> self)) {
    self->method_table = methods_08CD67A0;
    return func_08AB94E4(game, pointer_cast<Object_08AB94E4>(self));
}

GT_FUNCTION(0x08AC85DCu, Class_08CD67A0_destroy, Word, (Game &game, Ptr<Object_08AC84E4> self)) {
    self->method_table = methods_08CD67A0;
    return func_08AB94E4(game, pointer_cast<Object_08AB94E4>(self));
}

GT_FUNCTION(0x08AC85ECu, Class_08CD67A0_destroy_and_free, Void, (Game &game, Ptr<Object_08AC84E4> self)) {
    self->method_table = methods_08CD67A0;
    {
        GT_FRAME(0x10u);
        func_08AB94E4(game, pointer_cast<Object_08AB94E4>(self));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08AC8620u, func_08AC8620, Word, (Game &game, Ptr<Object_08AC84E4> self)) {
    return self->f18;
}

GT_FUNCTION(0x08AC8628u, func_08AC8628, Word, (Game &)) {
    return text_08CB477C;
}

// Rounds the size up to 16 and passes it on with alignment 16.
GT_FUNCTION(0x08AC8634u, func_08AC8634, Word, (Game &game, u32 requested_size)) {
    static_cast<void>(game.rt);
    const u32 size = (requested_size + 0xFu) & ~0xFu;
    return allocate_aligned_with_retry(game, 0x10u, size);
}

GT_FUNCTION(0x08AC8644u, func_08AC8644, Void, (Game &game, u32 ptr)) {
    gt_libc_free(game, ptr);
}

// Sets up the video system: memory blocks, the display set-up, callbacks and the first task.
GT_FUNCTION(0x08AC864Cu, Class_08CD67A0_initialize_video_and_sound, Word, (Game &game)) {
    GT_SHARED_FRAME(0x260u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    GT_LOCAL(u32, local_10, 0x10u);
    GT_LOCAL(u32, local_14, 0x14u);
    GT_LOCAL(u32, local_18, 0x18u);
    GT_LOCAL(u32, local_1C, 0x1Cu);
    GT_LOCAL(u32, local_20, 0x20u);
    GT_LOCAL(u32, local_24, 0x24u);
    GT_LOCAL(u32, local_28, 0x28u);
    GT_LOCAL(u32, local_2C, 0x2Cu);
    GT_LOCAL(u32, local_30, 0x30u);
    GT_LOCAL(u32[2], local_40, 0x40u);
    GT_LOCAL(u32[2], local_48, 0x48u);
    GT_LOCAL(s8, local_50, 0x50u);
    g_log_flags->flags = 0u;
    step_module_load(game, &g_module_entry_300);
    step_module_load(game, &g_module_entry_301);
    step_module_load(game, &g_module_entry_302);
    local_0 = 8u;
    local_18 = 0x20u;
    local_20 = 0x10u;
    local_1C = 0x10u;
    local_30 = 2u;
    local_8 = 1u;
    local_2C = 0x1000u;
    local_24 = 0x200u;
    local_4 = 0u;
    local_C = 0u;
    local_10 = 0u;
    local_14 = 0u;
    local_28 = 0u;
    gt_libc_sprintf(game, address_of(local_50), text_08CB4780, 0x90u, 0x20u, 0x18u, 0x18u, 0x20u, 0x30u);
    func_08AD9738(game, 0x08AC8634u);
    func_08AD9748(game, 0x08AC8644u);
    initialize_sound_system(game, &local_50);
    platform::atrac_reinit(game, 0, 2);
    apply_reverb_preset(game, 0u, 5u);
    set_clamped_reverb_volume(game, 0u, 0x23u, 0x23u);
    set_reverb_param(game, 0u, 0u, 0x1Eu);
    set_reverb_param(game, 0u, 1u, 0x1Eu);
    g_busy_flag = 1u;
    local_40[1] = 0x1000u;
    local_48[0] = 0x08AC848Cu;
    local_48[1] = 0u;
    local_40[0] = 0u;
    const u32 first = get_ranged_priority(game, 2u, 0u);
    const u32 size = func_08B2E134(game, first);
    const u32 thread = create_tagged_thread_record(game, address_of(local_48[0]), address_of(local_40[0]), size, 0u);
    g_worker_thread = thread;
    return func_08AEC01C(game, 0x08AC8928u);
}

GT_FUNCTION(0x08AC8880u, func_08AC8880, Word, (Game &game)) {
    return gt_libc_page_heap_heap_lock(game, &g_video_sound_lock);
}

GT_FUNCTION(0x08AC888Cu, func_08AC888C, Word, (Game &game)) {
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, &g_video_sound_lock));
}

GT_FUNCTION(0x08AC8898u, func_08AC8898, Void, (Game &)) {
}

GT_FUNCTION(0x08AC88F4u, func_08AC88F4, Word, (Game &game, u32 index, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, float f0)) {
    return steer_sound_phase(game, index, a1, a2, a3, a4, a5, a6, a7, f0);
}

GT_FUNCTION(0x08AC88FCu, func_08AC88FC, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08AC8904u, func_08AC8904, Word, (Game &game)) {
    return g_selected_request;
}

GT_FUNCTION(0x08AC8910u, func_08AC8910, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08AC8918u, func_08AC8918, Void, (Game &)) {
}

GT_FUNCTION(0x08AC8920u, func_08AC8920, Word, (Game &)) {
    return 0u;
}

// Calls the handler at +0x80 of a global object with the two arguments.
GT_FUNCTION(0x08AC8928u, call_global_handler, Word, (Game &game, u32 first, u32 second)) {
    const u32 target = g_global_handler;
    low_word_before(game, &g_audio_output_settings);
    return call_address(game, target, {&g_audio_output_settings, first, second}).v0;
}

// Sets the flag of the static object and applies it.
GT_FUNCTION(0x08AC8948u, Class_08CD67A0_set_flag_and_refresh, Word, (Game &game, Ptr<Object_08AC84E4>, u32 enabled)) {
    const u32 flag = (enabled & 0xFFu) != 0u ? 1u : 0u;
    g_08CFFEC4 = static_cast<u8>(flag);
    return refresh_cached_record_state(game, &g_audio_output_settings);
}

// Copies five words of the global block into the output and answers 1.
GT_FUNCTION(0x08AC8964u, Class_08CD67A0_copy_five_global_words, Word, (Game &game, Ptr<Object_08AC84E4>, Ptr<Object_08AC8964_1> out)) {
    const u32 fifth = g_08CFFED8;
    const u32 first = g_08CFFEC8;
    const u32 second = g_08CFFECC;
    const u32 third = g_08CFFED0;
    const u32 fourth = g_08CFFED4;
    out->f10 = fifth;
    out->f0 = first;
    out->f4 = second;
    out->f8 = third;
    out->fC = fourth;
    return 1u;
}

GT_FUNCTION(0x08AC8A58u, Class_08CD67A0_step_or_request_update, Void, (Game &game, float step)) {
    // Runs one step of the loop with the frame time in f12, or only flags that a step is wanted.
    if (g_busy_flag == 0u) {
        g_update_flag = 1u;
        return;
    }
    {
    GT_FRAME(0x20u);
    gt_libc_page_heap_heap_lock(game, &g_video_sound_lock);
    const u32 first = get_current_thread_id(game);
    func_08AD9784(game, first);
    run_first_callback_list(game);
    apply_changes_between_queue_drains(game);
    run_second_callback_list(game);
    gt_libc_page_heap_heap_unlock(game, &g_video_sound_lock);
    update_submodules_2(game, step);
    }
    func_08AB9610(game);
}

GT_FUNCTION(0x08AC8AF4u, Class_08CD67A0_select_handler_by_command, Word, (Game &game, Ptr<Object_08AC84E4>, u32 request, Ptr<Object_08AC84E4>, Ptr<Object_08AC84E4>, Ptr<Object_08AC84E4>, Ptr<Object_08AC84E4>, Ptr<Object_08AC84E4>, Ptr<Object_08AC84E4>)) {
    // Records the request, picks the handler by its command, and tail-calls the dispatcher.
    const u32 command = request & 0x3FF;
    const u32 mode = (request >> 10) & 0x3F;
    u32 flag = 1;
    g_selected_request = request;
    if (command == 1) {
        methods_08CDFA84[0u] = 0x08AC8898u;
        flag = 0;
    } else if (command == 2) {
        if (mode == 0) {
            methods_08CDFA84[0u] = 0x08AC88A0u;
        } else if (mode == 1) {
            methods_08CDFA84[0u] = 0x08AC88F4u;
        }
    }
    return set_current_index(game, flag);
}

// 0x08AC8BDC: base 0x08ABBB90, vtable 0x08CD67F0.
GT_FUNCTION(0x08AC8BDCu, Class_08CD67F0_construct, Word, (Game &game, Ptr<Object_08AC8BDC> self)) {
    GT_FRAME(0x10u);
    Class_08CD6140_construct_2(game, pointer_cast<u32>(self));
    self->method_table = pointer_cast<Object_08AC8BDC_0>(methods_08CD67F0);
    return methods_08CD67F0;
}

GT_FUNCTION(0x08AC8C0Cu, Class_08CD67F0_construct_2, Void, (Game &game, Ptr<Object_08AC8BDC> self)) {
    GT_FRAME(0x10u);
    Class_08CD6140_construct_2(game, pointer_cast<u32>(self));
    self->method_table = pointer_cast<Object_08AC8BDC_0>(methods_08CD67F0);
}

GT_FUNCTION(0x08AC8C3Cu, func_08AC8C3C, Word, (Game &game, Ptr<Object_08AC8BDC> self)) {
    self->method_table = pointer_cast<Object_08AC8BDC_0>(methods_08CD67F0);
    return func_08ABB390(game, pointer_cast<u32>(self));
}

GT_FUNCTION(0x08AC8C4Cu, Class_08CD67F0_destroy, Word, (Game &game, Ptr<Object_08AC8BDC> self)) {
    self->method_table = pointer_cast<Object_08AC8BDC_0>(methods_08CD67F0);
    return func_08ABB390(game, pointer_cast<u32>(self));
}

GT_FUNCTION(0x08AC8C5Cu, Class_08CD67F0_destroy_and_free, Void, (Game &game, Ptr<Object_08AC8BDC> self)) {
    self->method_table = pointer_cast<Object_08AC8BDC_0>(methods_08CD67F0);
    {
        GT_FRAME(0x10u);
        func_08ABB390(game, pointer_cast<u32>(self));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08AC8C90u, func_08AC8C90, Word, (Game &)) {
    return text_08CB48E8;
}

GT_FUNCTION(0x08AC8C9Cu, Class_08CD67F0_initialize_element_pool, Void, (Game &game)) {
    u32 size;
    u32 buffer;
    {
        GT_FRAME(0x10u);
        const u32 n = get_dynres_blob_second_value(game, pointer_cast<Object_08C1A1B8>(&g_element_pool_blob));
        size = (n << 5) + (n << 8);
        buffer = allocate_with_retry(game, size);
    }
    initialize_pool_2(game, pointer_cast<Object_08AD68C8>(&g_element_pool), buffer, size, 288u);
}

// 0x08AC8CF0: 0x08B2B6F4(0x08CFFFC8) makes a handle, 0x08B35254(handle) releases it, and 0x08AD34E0(0x08D00000)
// runs as a tail call. The first `lui a0` is hoisted above the prologue in the asm; only its value matters.
GT_FUNCTION(0x08AC8CF0u, Class_08CD67F0_release_pool_and_entries, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 handle = func_08B2B6F4(game, pointer_cast<Object_08AD68C8>(&g_element_pool));
    gt_libc_free(game, handle);
    frame.close();
    return release_all_entries_2(game, &g_named_entry_table);
}

// Class_08CD67F0_call_virtual_on_all_objects(): calls the virtual at +0x14 of every object in a global list (object at +0, next
// at +8), under its lock.
GT_FUNCTION(0x08AC8D20u, Class_08CD67F0_call_virtual_on_all_objects, Void, (Game &game)) {
    constexpr Ptr<Object_08AC8D20_kListHeadC> kListHeadC = &g_object_list_head_c;
    constexpr u32 kListLockC = data_object_list_lock;
    {
        GT_FRAME(0x10u);
        (void)gt_libc_page_heap_heap_lock(game, kListLockC);
        for (Ptr<Object_08AC8D20_node> node = kListHeadC->f0; node != 0u; node = node->next) {
            const Ptr<Object_08AC8D20_object> object = node->f0;
            call_pointer(game, object->method_table->f14, {object});
        }
    }
    gt_libc_page_heap_heap_unlock(game, kListLockC);
}

GT_FUNCTION(0x08AC8DA4u, func_08AC8DA4, Word, (Game &game, Ptr<Object_08AC8BDC>, Ptr<u8> name)) {
    return find_named_entry_in_table(game, pointer_cast<Object_08AD3310>(&g_named_entry_table), name);
}

// Fills the static pair (value, 0) and returns it.
GT_FUNCTION(0x08AC8DB0u, func_08AC8DB0, Word, (Game &game, Ptr<Object_08AC8BDC> value)) {
    g_08D00108 = value;
    g_08D0010C = 0u;
    return &g_08D00108;
}

// Hands the block at object+4 to 08AD35C8 when it starts with the "ESGX" magic.
GT_FUNCTION(0x08AC8DC8u, Class_08CD67F0_relocate_bank_if_valid, Word, (Game &game, Ptr<Object_08AC8BDC>, Ptr<Object_08AC8DC8_1> object)) {
    const Ptr<Object_08AD35C8> block = object->block;
    if (block == 0u) {
        return 0x58470000u;
    }
    const u32 magic = block->magic;
    if (magic == 0x58475345u) return relocate_sound_bank(game, block);
    return 0x58475345u;
}

GT_FUNCTION(0x08AC8DF4u, func_08AC8DF4, Word, (Game &)) {
    return text_08CB48EC;
}

GT_FUNCTION(0x08AC8E00u, func_08AC8E00, Void, (Game &)) {
}

GT_FUNCTION(0x08AC8E08u, func_08AC8E08, Void, (Game &)) {
}

GT_FUNCTION(0x08AC8E10u, func_08AC8E10, Void, (Game &)) {
}

GT_FUNCTION(0x08AC8E18u, func_08AC8E18, Void, (Game &)) {
}

// Stores a byte at +0x4C of the object the second argument holds.
GT_FUNCTION(0x08AC8E20u, func_08AC8E20, Word, (Game &game, Ptr<Object_08AC8BDC>, Ptr<Object_08AC8E20_1> holder, u32 value)) {
    const Ptr<Object_08AC8E20_result> object = holder->f4;
    object->f4C = static_cast<u8>(value);
    return object;
}

// 0x08AC8E2C (a0 = mode, a1 = value): v0 = 0xFFFF unless the 0xFFFF value picks an action. Mode 1 with 0xFFFF: eight 0x20-byte entries from 0x08D00008 are
// set up with 0x08AB94C4 (each one's byte at 0x08D00018 + 0x20 * i cleared after its call), the words 0x08D00000 = 0x08D00008 and 0x08D00004 = 8 are stored,
// 0x08C3C230(0x08CFFFE4, 0x08CB48F4, 0x10) and 0x08C3CD4C(0x08CFFFC8) run, and the function ends with the tail call 0x08B28DCC(0x08CFFFA0) (made after
// the frame is gone). Mode 0 with 0xFFFF: 0x08B28DC4(0x08CFFFA0), 0x08C3CD7C(0x08CFFFC8), 0x08C3C284(0x08CFFFE4), then 0x08AB9404 on the entries from the last
// (0x08D000E8) down to the first (0x08D00008); v0 is the last call's.
GT_FUNCTION(0x08AC8E2Cu, manage_eight_entry_table, Void, (Game &game, u32 mode, u32 value)) {
    bool tail = false;
    {
        GT_FRAME(0x20u);
        if (value != 0xFFFFu || mode > 1u) return;
        if (mode == 1u) {
            for (u32 i = 0; i < 8u; ++i) {
                Class_08CD5F38_construct_2(game, data_eight_entry_table + 0x20u * i);
                put8(game, data_08D00018 + 0x20u * i, 0u);
            }
            g_eight_entry_table_count = 8u;
            g_named_entry_table->buffer = data_eight_entry_table;
            Class_08CD6090_construct(game, &g_element_pool_blob, text_08CB48F4, 0x10u);
            Class_08CD6870_construct(game, pointer_cast<Object_08C3CD4C>(&g_element_pool));
            tail = true;
        } else {
            LightMutex_delete_mutex(game, &g_request_payload_lock);
            Class_08CD6870_destroy(game, pointer_cast<Object_08C3CD4C>(&g_element_pool));
            Class_08CD6090_destroy(game, &g_element_pool_blob);
            u32 entry = &g_08D00108 - 0x20u;
            for (;;) {
                Class_08CD5F38_destroy(game, entry);
                if (entry == data_eight_entry_table) break;
                entry -= 0x20u;
            }
        }
    }
    if (tail) LightMutex_create(game, &g_request_payload_lock);
}

// Lets the object fill the request, then queues its payload under the lock.
GT_FUNCTION(0x08AC8F74u, Class_08CD67F0_release_request_payload, Word, (Game &game, Ptr<Object_08AC8BDC> self, Ptr<Object_08AC8F74_1> request)) {
    {
        GT_FRAME(0x10u);
        call_pointer(game, self->method_table->f44, {self});
        const Ptr<Object_08AC8F74_payload> payload = request->payload;
        gt_libc_page_heap_heap_lock(game, &g_request_payload_lock);
        Class_08CD6EA0_destroy(game, address_of(payload->f8));
        push_node_onto_pool_free_list(game, &g_element_pool, pointer_cast<Object_08B2B800_1>(payload));
    }
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, &g_request_payload_lock));
}

// Virtual call (slot +0x10) on the member at +8 of the object holder refers to.
GT_FUNCTION(0x08AC90BCu, func_08AC90BC, Word, (Game &game, Ptr<Object_08AC8BDC>, Ptr<Object_08AC90BC_1> holder)) {
    const Ptr<Object_08AC90BC_object> object = holder->f4;
    const Ptr<Object_08AC90BC_table> table = object->table;
    const u32 method = table->f10;
    low_word_before(game, table);
    return call_address(game, method, {object + 0x8u}).v0;
}

// Virtual call on the member at +8 of the object at holder+4.
GT_FUNCTION(0x08AC90D0u, Class_08CD67F0_call_member_virtual, Word, (Game &game, Ptr<Object_08AC8BDC>, Ptr<Object_08AC90D0_1> holder, u32 argument_value)) {
    const Ptr<Object_08AC90D0_object> object = holder->f4;
    const Ptr<Object_08AC90D0_table> table = object->table;
    const u32 target = table->target;
    low_word_before(game, table);
    return call_address(game, target, {object + 0x8u, argument_value, 0u, 0u}).v0;
}

// func_08AC90BC with other constants:
GT_FUNCTION(0x08AC90F0u, func_08AC90F0, Word, (Game &game, Ptr<Object_08AC8BDC>, Ptr<Object_08AC90F0_1> holder)) {
    const Ptr<Object_08AC90F0_object> object = holder->f4;
    const Ptr<Object_08AC90F0_table> table = object->table;
    const u32 method = table->method;
    low_word_before(game, table);
    return call_address(game, method, {object + 0x8u}).v0;
}

// Stores a word at +0x48 of the object the second argument holds.
GT_FUNCTION(0x08AC9104u, func_08AC9104, Word, (Game &game, Ptr<Object_08AC8BDC>, Ptr<Object_08AC9104_1> holder, u32 value)) {
    const Ptr<Object_08AC9104_result> object = holder->f4;
    object->f48 = value;
    return object;
}

// func_08AC9104 with other constants:
GT_FUNCTION(0x08AC9110u, func_08AC9110, Word, (Game &game, Ptr<Object_08AC8BDC>, Ptr<Object_08AC9110_1> holder, u32 value)) {
    const Ptr<Object_08AC9110_result> object = holder->f4;
    object->f34 = value;
    return object;
}

// Stores the two floats in the block that follows the header of the object's member.
GT_FUNCTION(0x08AC911Cu, func_08AC911C, Word, (Game &game, Ptr<Object_08AC8BDC>, Ptr<Object_08AC911C_1> object, float first, float second)) {
    const Ptr<Object_08AC911C_result> block = address_of(object->f4->f8);
    block->f34 = second;
    block->f30 = first;
    return block;
}

// Stores a float at +0x40 of the object the second argument holds.
GT_FUNCTION(0x08AC9130u, func_08AC9130, Word, (Game &game, Ptr<Object_08AC8BDC>, Ptr<Object_08AC9130_1> holder, float value)) {
    const Ptr<Object_08AC9130_result> object = holder->f4;
    object->f40 = value;
    return object;
}

// func_08AC9130 with other constants:
GT_FUNCTION(0x08AC913Cu, func_08AC913C, Word, (Game &game, Ptr<Object_08AC8BDC>, Ptr<Object_08AC913C_1> holder, float value)) {
    const Ptr<Object_08AC913C_result> object = holder->f4;
    object->f44 = value;
    return object;
}

// Forwards to the handler with the member of the object.
GT_FUNCTION(0x08AC9148u, func_08AC9148, Word, (Game &game, Ptr<Object_08AC8BDC>, Ptr<Object_08AC9148_1> object, u32 index, float value)) {
    const Ptr<Object_08AC9148_member> member = object->f4;
    return set_float_at_index(game, address_of(member->float_array), index, value);
}

GT_FUNCTION(0x08AC9158u, Class_08CD67F0_allocate_pooled_block, Word, (Game &game, Ptr<Object_08AC8BDC> owner)) {
    // Takes a block from the pool under its lock and records the owner in it.
    GT_FRAME(0x10);
    gt_libc_page_heap_heap_lock(game, &g_request_payload_lock);
    const Ptr<Object_08AC8BAC> found = pop_free_node(game, &g_element_pool);
    Ptr<Object_08AC8BAC> block = 0;
    if (found != 0) {
        block = found;
        reinitialize_pooled_block(game, found);
    }
    gt_libc_page_heap_heap_unlock(game, &g_request_payload_lock);
    Ptr<Object_08AC8BAC> result = 0;
    if (block != 0) {
        block->owner = owner;
        result = block;
    }
    return result;
}

// 0x08AC91D0: callee(a0) first; then the object's links and flags are cleared. v0 stays the callee's result.
GT_FUNCTION(0x08AC91D0u, reset_linked_node_defaults, Word, (Game &game, Ptr<Object_08AC91D0> self)) {
    GT_FRAME(0x10u);
    const u32 result = set_defaults_2(game, self);
    self->self_pointer = self;
    self->key = 0u;
    self->f34 = 0u;
    self->f35 = 0u;
    self->owner = 0u;
    return result;
}

// Calls 08AD55EC on self, then sets: self at +0x2C, words zero at +0x28 and +0x30, bytes zero at +0x34 and +0x35.
GT_FUNCTION(0x08AC9208u, prepare_free_voice_node, Void, (Game &game, Ptr<Object_08AC91D0> self)) {
    GT_FRAME(0x10u);
    {
        set_defaults_2(game, self);
    }
    self->self_pointer = self;
    self->key = 0u;
    self->f34 = 0u;
    self->f35 = 0u;
    self->owner = 0u;
}

GT_FUNCTION(0x08AC9240u, remove_and_delete, Void, (Game &game, Ptr<Object_08AC9240> self)) {
    bool tail = false;
    {
        GT_FRAME(0x10u);
        remove_node(game, pointer_cast<Object_08B1FC48>(&g_record_list), pointer_cast<Object_08B1FC48_1>(self));
        if (self != 0u) {
            release_owned_pointers_and_free_member(game, self);
            tail = true;
        }
    }
    if (tail) operator_delete(game, self);
}

// 0x08AC9294: base 0x08ABC5E0, vtable 0x08CD6890.
GT_FUNCTION(0x08AC9294u, Class_08CD6890_construct, Word, (Game &game, Ptr<Object_08AC9294> self)) {
    GT_FRAME(0x10u);
    Class_08CD61C0_construct_2(game, pointer_cast<u32>(self));
    self->method_table = pointer_cast<Object_08AC960C_table>(methods_08CD6890);
    return methods_08CD6890;
}

GT_FUNCTION(0x08AC92C4u, Class_08CD6890_construct_2, Void, (Game &game, Ptr<Object_08AC9294> self)) {
    GT_FRAME(0x10u);
    Class_08CD61C0_construct_2(game, pointer_cast<u32>(self));
    self->method_table = pointer_cast<Object_08AC960C_table>(methods_08CD6890);
}

GT_FUNCTION(0x08AC92F4u, func_08AC92F4, Word, (Game &game, Ptr<Object_08AC9294> self)) {
    self->method_table = pointer_cast<Object_08AC960C_table>(methods_08CD6890);
    return func_08ABBCD8(game, pointer_cast<u32>(self));
}

GT_FUNCTION(0x08AC9304u, Class_08CD6890_destroy, Word, (Game &game, Ptr<Object_08AC9294> self)) {
    self->method_table = pointer_cast<Object_08AC960C_table>(methods_08CD6890);
    return func_08ABBCD8(game, pointer_cast<u32>(self));
}

GT_FUNCTION(0x08AC9314u, Class_08CD6890_destroy_and_free, Void, (Game &game, Ptr<Object_08AC9294> self)) {
    self->method_table = pointer_cast<Object_08AC960C_table>(methods_08CD6890);
    {
        GT_FRAME(0x10u);
        func_08ABBCD8(game, pointer_cast<u32>(self));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08AC9348u, func_08AC9348, Word, (Game &)) {
    return text_08CB4914;
}

// Class_08CD6890_initialize_voice_pool() / Class_08CD67F0_initialize_element_pool(): sizes from get_dynres_blob_second_value(0x08D00194 / 0x08CFFFE4) (n << 6 / (n << 5) + (n << 8)),
// allocate_with_retry(size), then initialize_pool_2(0x08D00178 / 0x08CFFFC8, buffer, size, 64 / 288) (tail call).
GT_FUNCTION(0x08AC9354u, Class_08CD6890_initialize_voice_pool, Void, (Game &game)) {
    u32 size;
    u32 buffer;
    {
        GT_FRAME(0x10u);
        size = get_dynres_blob_second_value(game, pointer_cast<Object_08C1A1B8>(&g_voice_pool_blob)) << 6;
        buffer = allocate_with_retry(game, size);
    }
    initialize_pool_2(game, pointer_cast<Object_08AD68C8>(&g_voice_pool), buffer, size, 64u);
}

GT_FUNCTION(0x08AC93C0u, func_08AC93C0, Word, (Game &game, Ptr<Object_08AC9294>, Ptr<Object_08AC9294>, Ptr<Object_08AC9294>, Ptr<Object_08AC9294>, Ptr<Object_08AC9294>, Ptr<Object_08AC9294>, Ptr<Object_08AC9294>, Ptr<Object_08AC9294>)) {
    return apply_changes_between_queue_drains(game);
}

GT_FUNCTION(0x08AC93C8u, func_08AC93C8, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

// Class_08CD6890_find_owner_by_key(_, key, out_owner, out_index) -> whether some registered object (list at 0x08D00118, next
// +0x8) has key (find_value_by_string_key); then out = (object + 0x28, index), else (0, -1).
GT_FUNCTION(0x08AC93D0u, Class_08CD6890_find_owner_by_key, Word, (Game &game, Ptr<Object_08AC9294>, u32 key, Ptr<Object_08AC93D0_2> out_owner, Ptr<Object_08AC93D0_3> out_index)) {
    GT_FRAME(0x20u);
    for (Ptr<Object_08AC93D0_node> node = g_node_list; node != 0u; node = node->next) {
        const Ptr<Object_08AD3798> object = node->f0;
        const u32 index = find_value_by_string_key(game, object, key);
        if (static_cast<s32>(index) >= 0) {
            out_owner->owner = object + 0x28u;
            out_index->f0 = index;
            return 1u;
        }
    }
    out_owner->owner = 0u;
    out_index->f0 = 0xFFFFFFFFu;
    return 0u;
}

GT_FUNCTION(0x08AC9470u, Class_08CD6890_is_object_handle_flag_set, Word, (Game &game, Ptr<Object_08AC9294>, Ptr<Object_08AC9470_1> first, Ptr<Object_08AC9470_1> second, Ptr<Object_08AC9470_1> third, Ptr<Object_08AC9470_1> fourth, Ptr<Object_08AC9470_1> fifth, Ptr<Object_08AC9470_1> sixth, Ptr<Object_08AC9470_1> seventh)) {
    const Ptr<Object_08AD5624> object = first->f4;
    GT_FRAME(0x10u);
    return is_handle_flag_set(game, object, first, second, third, fourth, fifth, sixth, seventh) & 0xFFu;
}

GT_FUNCTION(0x08AC9490u, func_08AC9490, Word, (Game &game, Ptr<Object_08AC9294> object, Ptr<u8> name)) {
    return bind_named_slot(game, object, name);
}

GT_FUNCTION(0x08AC94C4u, func_08AC94C4, Void, (Game &)) {
}

GT_FUNCTION(0x08AC94CCu, func_08AC94CC, Void, (Game &)) {
}

GT_FUNCTION(0x08AC94D4u, func_08AC94D4, Void, (Game &)) {
}

GT_FUNCTION(0x08AC94DCu, func_08AC94DC, Word, (Game &game, Ptr<Object_08AC9294>, Ptr<Object_08AC94DC_1> holder, float value)) {
    const Ptr<Object_08AC94DC_result> object = holder->f4;
    object->f14 = value;
    return object;
}

GT_FUNCTION(0x08AC94E8u, func_08AC94E8, Word, (Game &game, Ptr<Object_08AC9294>, Ptr<Object_08AC94E8_1> holder, float value)) {
    const Ptr<Object_08AC94E8_result> object = holder->f4;
    object->f18 = value;
    return object;
}

GT_FUNCTION(0x08AC94F4u, func_08AC94F4, Word, (Game &game, Ptr<Object_08AC9294>, Ptr<Object_08AC94F4_1> holder, float value)) {
    const Ptr<Object_08AC94F4_result> object = holder->f4;
    object->f1C = value;
    return object;
}

// Stores f12 into slot `a2` (below 2) of the float pair at +0x20 of the object held by object.
GT_FUNCTION(0x08AC9500u, Class_08CD6890_set_float_slot, Word, (Game &game, Ptr<Object_08AC9294>, Ptr<Object_08AC9500_1> object, u32 index, float value)) {
    u32 entry = object->entry;
    if (static_cast<s32>(index) < 2) {
        entry += index * 4u;
        put_float(game, entry + 0x20u, value);
    }
    return entry;
}

GT_FUNCTION(0x08AC9520u, func_08AC9520, Void, (Game &)) {
}

// Sets the flag byte of the object holder refers to.
GT_FUNCTION(0x08AC9528u, func_08AC9528, Word, (Game &game, Ptr<Object_08AC9294>, Ptr<Object_08AC9528_1> holder)) {
    const Ptr<Object_08AC9528_object> object = holder->f4;
    object->f34 = 1u;
    return 1u;
}

GT_FUNCTION(0x08AC9538u, func_08AC9538, Void, (Game &)) {
}

// Class_08CD6890_process_sound_request(this, request): between broadcast_listeners_before_voice_action / broadcast_listeners_after_voice_action, the request's item (+0x4) takes its kind
// and ids from the packed +0x30 and is resolved (play_requested_sound, keeping it when it was marked +0x34), marked
// done (+0x35); a marked item then goes to this's virtual +0x40(request).
GT_FUNCTION(0x08AC9540u, Class_08CD6890_process_sound_request, Void, (Game &game, Ptr<Object_08AC9294> self, Ptr<Object_08AC9540_1> request)) {
    const Ptr<Object_08AD56AC> item = request->item;
    const bool marked = item->is_marked != 0u;
    {
        GT_FRAME(0x20u);
        (void)broadcast_listeners_before_voice_action(game);
        const u32 packed = item->packed_value;
        const u32 group = (packed >> 16) & 0xFFu;
        item->request_type = group == 1u ? 2u : group == 2u ? 0u : 1u;
        item->data_index = (packed >> 8) & 0xFFu;
        item->descriptor_index = packed & 0xFFu;
        (void)play_requested_sound(game, item, marked ? 0u : 1u);
        item->f35 = 1u;
        broadcast_listeners_after_voice_action(game);
    }
    if (marked) call_slot(game, self, 0x40u, {self, request});
}

// Class_08CD6890_release_request_item(this, request): unless the request's item (+0x4) is marked (+0x34), this's virtual
// +0x78(request, 1); then, under the lock at 0x08D00150, func_08AD569C(item) and its removal from the
// set at 0x08D00178 (push_node_onto_pool_free_list).
GT_FUNCTION(0x08AC9854u, Class_08CD6890_release_request_item, Void, (Game &game, Ptr<Object_08AC9294> self, Ptr<Object_08AC9854_1> request)) {
    const Ptr<Object_08AD5658> item = request->item;
    {
        GT_FRAME(0x10u);
        if (item->f34 == 0u) (void)call_slot(game, self, 0x78u, {self, request, 1u});
        (void)gt_libc_page_heap_heap_lock(game, &g_heap_mutex);
        (void)func_08AD569C(game, item);
        push_node_onto_pool_free_list(game, &g_voice_pool, pointer_cast<Object_08B2B800_1>(item));
    }
    gt_libc_page_heap_heap_unlock(game, &g_heap_mutex);
}

// 0x08AC99A4: the node of the list headed at 0x08D00118 whose word at +0x10 is a0 and whose word at +0x14 is a1; 0 if none.
GT_FUNCTION(0x08AC99A4u, find_node_by_key_pair, Word, (Game &game, u32 first, u32 second)) {
    Ptr<Object_08AC99A4_result> found = 0u;
    for (Ptr<Object_08AC99A4_entry> entry = g_node_list; entry != 0u; entry = entry->next) {
        const Ptr<Object_08AC99A4_result> node = entry->node;
        if (node->first_key == first && node->second_key == second) {
            found = node;
            break;
        }
    }
    return found;
}

// Class_08CD6890_allocate_voice_for_sample(this, request, n) -> the +0x28 of a free voice (pop_free_node on the set at 0x08D00178,
// prepared by prepare_free_voice_node under the lock at 0x08D00150) bound to this and to sample n of the request's
// item (func_08AD37F8's key, its bank entry's +0x10); 0 when n is out of range.
GT_FUNCTION(0x08AC9A8Cu, Class_08CD6890_allocate_voice_for_sample, Word, (Game &game, Ptr<Object_08AC9294> self, Ptr<Object_08AC9A8C_1> object, u32 n)) {
    const Ptr<Object_08AD37F8> item = object->item;
    if (!(static_cast<s32>(n) < static_cast<s32>(item->count))) {
        return 0u;
    }
    GT_FRAME(0x20u);
    (void)gt_libc_page_heap_heap_lock(game, &g_heap_mutex);
    Ptr<Object_08AC91D0> voice = 0u;
    if (const Ptr<Object_08AC91D0> found = pop_free_node(game, &g_voice_pool); found != 0u) {
        voice = found;
        (void)prepare_free_voice_node(game, found);
    }
    (void)gt_libc_page_heap_heap_unlock(game, &g_heap_mutex);
    voice->owner = self;
    const u32 key = func_08AD37F8(game, item, n);
    voice->key = key;
    voice->f4 = word(game, item->table[key >> 24] + 16u);
    return voice + 40u;
}

// Sets up or tears down the game's shared state according to the selector: 1 initializes, 0 resets; other selectors do nothing.
// selector is a0 and tag (must be 0xFFFF to act) is a1.
GT_FUNCTION(0x08ACA02Cu, manage_shared_game_state, Word, (Game &game, u32 selector, u32 tag)) {
    GT_FRAME(0x10u);
    if (selector == 1u) {
        if (tag != 0xFFFFu) return 0xFFFFu;
        Class_08CD6090_construct(game, &g_voice_pool_blob, text_08CB4958, 0x40u);
        Class_08CD6870_construct(game, pointer_cast<Object_08C3CD4C>(&g_voice_pool));
        LightMutex_create(game, &g_heap_mutex);
        Class_08CD1D88_construct(game, &g_bank_label, text_08CB4978);
        Class_08CD6918_construct(game, &g_bank_list, text_08CB4990);
        frame.close();
        return Class_08CD6930_construct(game, pointer_cast<u32>(&g_record_list));
    }
    if (selector != 0u) return 1u;
    if (tag != 0xFFFFu) return 0xFFFFu;
    g_record_list->method_table = methods_08CD6930;
    func_08B1FD74(game, &g_record_list);
    Class_08CD6918_destroy(game, &g_bank_list);
    Class_08CD1D88_destroy(game, &g_bank_label);
    LightMutex_delete_mutex(game, &g_heap_mutex);
    Class_08CD6870_destroy(game, pointer_cast<Object_08C3CD4C>(&g_voice_pool));
    frame.close();
    return Class_08CD6090_destroy(game, &g_voice_pool_blob);
}

GT_FUNCTION(0x08ACA300u, func_08ACA300, Void, (Game &game, Ptr<Object_08ACA300> self)) {
    self->f220.f0 = 0u;
}

// Table lookup: a1 is an index, a0 the table, +0x220 the count. Inside the count, the entry address is a0 + 68 * a1 (stored to a2 when a2 is non-null, result 0); otherwise (or a2 null) the result is 0x80001000. v1 = 1 when inside, else 0 (the scaled index when inside).
GT_FUNCTION(0x08ACA378u, get_entry_by_index, Word, (Game &game, Ptr<Object_08ACA378> self, u32 index, Ptr<Object_08ACA378_2> out)) {
    const u32 inside = index < self->f220 ? 1u : 0u;
    u32 result = 0x80001000u;
    u32 scaled = inside;
    if (inside != 0u) {
        scaled = index << 6;
        const u32 entry = self + ((index << 2) + scaled);
        if (out != 0u) {
            out->entry = entry;
            result = 0u;
        }
    }
    return result;
}

GT_FUNCTION(0x08ACA3B0u, func_08ACA3B0, Word, (Game &game, Ptr<Object_08ACA3B0> self)) {
    return self->f220;
}

GT_FUNCTION(0x08ACA3B8u, func_08ACA3B8, Word, (Game &game, Ptr<Object_08ACA3B8> self)) {
    self->f4 = 0u;
    self->f0 = 0u;
    return 0u;
}

GT_FUNCTION(0x08ACA3C8u, func_08ACA3C8, Void, (Game &game, Ptr<Object_08ACA3B8> self, Ptr<Object_08ACA300> value)) {
    self->f0 = value;
}

GT_FUNCTION(0x08ACA3D4u, func_08ACA3D4, Word, (Game &game, Ptr<Object_08ACA3D4> self)) {
    self->f4 = 0u;
    return 0u;
}

GT_FUNCTION(0x08ACA3E0u, func_08ACA3E0, Word, (Game &game, Ptr<Object_08ACA3E0> self)) {
    const u32 value = self->f4 + 1u;
    self->f4 = value;
    return 0u;
}

// Answers 1 when the object at +0 is there and its count at +4 is below what 0x08ACA3B0 returns for it; the null path
// answers 0x80001002.
GT_FUNCTION(0x08ACA3F4u, is_count_below_limit, Word, (Game &game, Ptr<Object_08ACA3F4> self)) {
    u32 below = 0x80001002u;
    {
        GT_FRAME(0x10u);
        const Ptr<Object_08ACA3B0> object = self->f0;
        if (object != 0u) {
            const u32 limit = func_08ACA3B0(game, object);
            below = self->count < limit ? 1u : 0u;
        }
    }
    return below;
}

GT_FUNCTION(0x08ACA49Cu, func_08ACA49C, Word, (Game &game, Ptr<Object_08ACA460> self)) {
    return construct_tagged_object_with_subsystems(game, self);
}

GT_FUNCTION(0x08ACA4A4u, func_08ACA4A4, Word, (Game &game, Ptr<Object_08ACA460> self)) {
    return construct_tagged_object_with_subsystems(game, self);
}

GT_FUNCTION(0x08ACA4ACu, func_08ACA4AC, Void, (Game &)) {
}

GT_FUNCTION(0x08ACA4B4u, func_08ACA4B4, Void, (Game &)) {
}

GT_FUNCTION(0x08ACA4BCu, func_08ACA4BC, Word, (Game &game, Ptr<u32> object)) {
    return (*object + 0xBCAAB0AAu) == 0u ? 1u : 0u;
}

GT_FUNCTION(0x08ACA4D4u, func_08ACA4D4, Void, (Game &)) {
}

GT_FUNCTION(0x08ACA4DCu, func_08ACA4DC, Void, (Game &)) {
}

GT_FUNCTION(0x08ACA4E4u, func_08ACA4E4, Void, (Game &)) {
}

GT_FUNCTION(0x08ACA4ECu, func_08ACA4EC, Void, (Game &)) {
}

GT_FUNCTION(0x08ACA584u, func_08ACA584, Word, (Game &game, u32, Ptr<Object_08ACA584_1> object)) {
    bool accepted = false;
    {
        GT_FRAME(0x10u);
        if (object != 0u) accepted = func_08ACA4BC(game, address_of(object->f0)) != 0u;
    }
    if (accepted) {
        return func_08ACA3D4(game, address_of(object->f22C));
    }
    return 0x80001000u;
}

GT_FUNCTION(0x08ACA5D4u, func_08ACA5D4, Word, (Game &game, u32, Ptr<Object_08ACA5D4_1> object)) {
    bool accepted = false;
    {
        GT_FRAME(0x10u);
        if (object != 0u) accepted = func_08ACA4BC(game, address_of(object->f0)) != 0u;
    }
    if (accepted) {
        return func_08ACA3E0(game, address_of(object->f22C));
    }
    return 0x80001000u;
}

GT_FUNCTION(0x08ACA624u, is_count_below_limit_checked, Word, (Game &game, u32, Ptr<Object_08ACA624_1> object)) {
    bool accepted = false;
    {
        GT_FRAME(0x10u);
        if (object != 0u) accepted = func_08ACA4BC(game, address_of(object->f0)) != 0u;
    }
    if (accepted) {
        return is_count_below_limit(game, address_of(object->f22C));
    }
    return 0x80001000u;
}

// set_slot_if_empty(this) -> 0x80001000 when +0x0 is set; else +0x0 = 0x08D001B4 and 0.
GT_FUNCTION(0x08ACA948u, set_slot_if_empty, Word, (Game &game, Ptr<u32> slot)) {
    if (*slot != 0u) {
        return 0x80001000u;
    }
    *slot = pointer_cast<u32>(&g_08D001B4);
    return 0u;
}

// release_handle_and_clear(this): as release_handle_2.
GT_FUNCTION(0x08ACA970u, release_handle_and_clear, Void, (Game &game, Ptr<Object_08ACA970> self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08ACA970_object> object = self->f4;
    if (object == 0u) return;
    call_pointer(game, *object->method_table, {object, self->handle});
    self->handle = 0u;
    self->f4 = 0u;
}

// 0x08ACAC0C (a0 = object): 0x08ACA30C(object, frame, 0x40) fills a 0x40-byte block; when that did not fail it goes on to
// 0x08ACAA20(object, frame, object, 8, object + 0x220). v0 is the failed read's result on the early exit.
GT_FUNCTION(0x08ACAC0Cu, list_object_matching_files, Word, (Game &game, Ptr<Object_08ACA300> self)) {
    GT_FRAME(0x50u);
    const u32 result = format_value_string(game, self, frame.at(0u), 0x40u);
    if (static_cast<s32>(result) < 0) return result;
    return list_matching_files(game, self, frame.at(0u), self, 8u, address_of(self->f220));
}

GT_FUNCTION(0x08ACADA0u, func_08ACADA0, Word, (Game &game, Ptr<Object_08A1B3C4> self, Ptr<Object_08ACAD3C_1> handle)) {
    return check_handle_is_current(game, self->module_id, handle);
}

GT_FUNCTION(0x08ACAFCCu, func_08ACAFCC, Word, (Game &game, Ptr<Object_08A1B388> self, Ptr<u32> object)) {
    return load_module_if_object_valid(game, self->module_id, object);
}

GT_FUNCTION(0x08ACAFD4u, func_08ACAFD4, Word, (Game &game, Ptr<Object_08A1B390> self, Ptr<u32> object)) {
    return unload_module_if_valid(game, self->module_id, object);
}

GT_FUNCTION(0x08ACAFDCu, func_08ACAFDC, Word, (Game &game, Ptr<Object_08A1B398> self, Ptr<Object_08ACA460> object)) {
    return open_object_2(game, self->module_id, object);
}

GT_FUNCTION(0x08ACAFE4u, func_08ACAFE4, Word, (Game &game, Ptr<Object_08A1B3A0> self, Ptr<Object_08ACA584_1> object)) {
    return func_08ACA584(game, self->module_id, object);
}

GT_FUNCTION(0x08ACAFECu, func_08ACAFEC, Word, (Game &game, Ptr<Object_08A1B3A8> self, Ptr<Object_08ACA5D4_1> object)) {
    return func_08ACA5D4(game, self->module_id, object);
}

GT_FUNCTION(0x08ACAFF4u, func_08ACAFF4, Word, (Game &game, Ptr<Object_08A1B3B0> self, Ptr<Object_08ACA624_1> object)) {
    return is_count_below_limit_checked(game, self->module_id, object);
}

GT_FUNCTION(0x08ACAFFCu, func_08ACAFFC, Word, (Game &game, Ptr<Object_08A1B3B8> self, Ptr<Object_08ACA674_1> a1, Ptr<Object_08A1B3B8_1> list)) {
    return load_file_into_buffer(game, self->module_id, a1, list);
}

// 08ACB048: a three-word output (call result, then a 0x08D771B0 pointer); a name byte decides whether 08B64494 runs.
GT_FUNCTION(0x08ACB048u, make_object_static_pair, Word, (Game &game, Ptr<Object_08ACB048> out)) {
    constexpr u32 kName = &g_object_static_pair_is_ready;
    constexpr u32 kSlot = &g_object_static_pair_object;
    constexpr u32 kHigh = 0x08D70000u;
    u32 result = 0u;
    {
        GT_FRAME(0x10u);
        out->f0 = static_cast<u32>(operator_new(game, 1u));
        if (s8_at(game, kName) != 0) {
            result = kHigh;
        } else {
            const u32 found = static_cast<u32>(cxa_guard_acquire(game, kName));
            if (found == 0u) {
                result = 0u;
            } else {
                put(game, kSlot, methods_08CD6940);
                result = static_cast<u32>(cxa_guard_release(game, kName));
            }
        }
        out->slot = kSlot;
    }
    return result;
}

GT_FUNCTION(0x08ACB168u, Class_08CD6970_construct, Void, (Game &game, Ptr<Object_08ACB168> self)) {
    GT_FRAME(0x10u);
    Class_08CD6450_construct_2(game, pointer_cast<Object_08A1AA24>(self), table_screen_frame_callbacks, &g_screen_frame_entries);
    self->method_table = methods_08CD6970;
    RecursiveLock_reset(game, address_of(self->recursive_lock));
    self->recursive_lock.node.f4 = 0u;
    put8(game, self + 0x8Cu, 0u);
    put8(game, self + 0x8Du, 0u);
}

GT_FUNCTION(0x08ACB1BCu, func_08ACB1BC, Word, (Game &game, Ptr<Object_08A1CB1C> self)) {
    const Ptr<Object_08ACB484> inner = self->inner;
    return u8_at(game, inner + 140u);
}

GT_FUNCTION(0x08ACB358u, func_08ACB358, Word, (Game &game, Ptr<Object_08ACB358> self)) {
    return get_word_locked(game, self->f0);
}

// Class_08CD6970_construct with other constants:
GT_FUNCTION(0x08ACB360u, Class_08CD6970_construct_2, Word, (Game &game, Ptr<Object_08ACB168> self)) {
    GT_FRAME(0x10u);
    Class_08CD6450_construct_2(game, pointer_cast<Object_08A1AA24>(self), table_screen_frame_callbacks, &g_screen_frame_entries);
    self->method_table = methods_08CD6970;
    const u32 result = RecursiveLock_reset(game, address_of(self->recursive_lock));
    self->recursive_lock.node.f4 = 0u;
    put8(game, self + 0x8Cu, 0u);
    put8(game, self + 0x8Du, 0u);
    return result;
}

// 0x208 (0x08ACB3B4, a0 = object): takes the 0x08B34888 lock on this+0x60, asks platform::utility_savedata_get_status for a state and, when the byte
// at +0x8C is set and the state is not 1..4, asks platform::utility_savedata_init_start(word at +0x94) for a value (+0x90 = it, byte +0x8D = 1 when
// it is null) and clears +0x8C. Otherwise state 2 runs platform::utility_savedata_update(1), state 3 platform::utility_savedata_shutdown_start, and state 0 clears +0x8D
// with 0x08B34CA0 when it was set. The lock is released by 0x08B34B24, which the function jumps to with this+0x60.
GT_FUNCTION(0x08ACB3B4u, Class_08CD6970_update_savedata_utility, Word, (Game &game, Ptr<Object_08ACB168> self)) {
    const Ptr<Object_08ACD404_1> lock = address_of(self->recursive_lock);
    {
        GT_FRAME(0x10u);
        RecursiveLock_acquire(game, lock);
        const u32 state = platform::utility_savedata_get_status(game);
        if (u8_at(game, self + 0x8Cu) != 0u && state - 1u >= 4u) {
            const u32 value = platform::utility_savedata_init_start(game, self->recursive_lock.node.f8.count);
            self->recursive_lock.node.f4 = value;
            if (value == 0u) put8(game, self + 0x8Du, 1u);
            put8(game, self + 0x8Cu, 0u);
        } else if (state == 2u) {
            platform::utility_savedata_update(game, 1);
        } else if (state == 3u) {
            platform::utility_savedata_shutdown_start(game);
        } else if (state == 0u && u8_at(game, self + 0x8Du) != 0u) {
            put8(game, self + 0x8Du, 0u);
            move_pending_nodes_to_list(game, lock);
        }
    }
    return static_cast<u32>(RecursiveLock_release(game, lock));
}

GT_FUNCTION(0x08ACB4F8u, func_08ACB4F8, Word, (Game &game, Ptr<Object_08A1CB1C> self)) {
    return run_while_flag_then_take(game, self->inner);
}

// ---- 0x08ACB500: 0x08ACB4F8(this); when this->+4 exists, call its vtable word 0 with (object, *this) and clear both
// words. v0 is the last call's. ----
GT_FUNCTION(0x08ACB500u, shut_down_and_release_handle, Void, (Game &game, Ptr<Object_08A1CB1C> self)) {
    GT_FRAME(0x10u);
    func_08ACB4F8(game, self);
    const Ptr<Object_08ACB500_object> object = self->f4;
    if (object != 0u) {
        const Ptr<u32> vtable = object->f0;
        call_pointer(game, *vtable, {object, self->inner});
        self->inner = 0u;
        self->f4 = 0u;
    }
}

GT_FUNCTION(0x08ACB5B4u, func_08ACB5B4, Void, (Game &game, Ptr<Object_08A1CB1C> self, Ptr<Object_08A1CDBC> value)) {
    restart_with_value(game, self->inner, value);
}

// Written out (not via guarded_singleton): the asm loads the HI half of the guard/slot address (0x08D70000) into
// v0 and v1 at 0x08ACB634/638, and the guard calls' own v0/v1 are the exit values; the helper's 0x08D70000 is wrong here.
GT_FUNCTION(0x08ACB604u, Class_08CD69E8_construct, Word, (Game &game, Ptr<Object_08ACB604> self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08ACB168> obj = static_cast<u32>(operator_new(game, 0x0098u));
    Class_08CD6970_construct(game, obj);
    self->f0 = obj;
    const Ptr<s8> guard = table_static_object_is_ready;
    const Ptr<u32> slot = table_object_with_static_instance;
    u32 result = pointer_cast<Object_08AC8BAC>(&g_empty_listener_list);
    if (*guard == 0) {
        const u32 init = static_cast<u32>(cxa_guard_acquire(game, guard));
        result = init;
        if (init != 0u) {
            *slot = methods_08CD69E8;
            const u32 release = static_cast<u32>(cxa_guard_release(game, pointer_cast<Object_08B64494>(guard)));
            result = release;
        }
    }
    self->f4 = slot;
    return result;
}

// Copies the 0x44 bytes at source_record to self + 0x60 (four words per turn, then the last one); answers that last word.
GT_FUNCTION(0x08ACB788u, copy_record_3, Void, (Game &game, Ptr<Object_08ACB788> self, Ptr<Object_08ACB788_1> source_record)) {
    const u32 end = source_record + 0x40u;
    u32 source = source_record;
    Ptr<Object_08ACB788_destination> destination = address_of(self->destination);
    do {
        const u32 first = word(game, source);
        const u32 second = word(game, source + 4u);
        const u32 third = word(game, source + 8u);
        const u32 fourth = word(game, source + 0xCu);
        destination->f0 = first;
        source += 0x10u;
        ++destination;
        put(game, destination - 0xCu, second);
        put(game, destination - 8u, third);
        put(game, destination - 4u, fourth);
    } while (source != end);
    const u32 last = word(game, source);
    destination->f0 = last;
}

// 0x08ACB910 (a1 = the record): memset(0x44), then word(+4) is a 13-entry table lookup of the global 0x08D69524 (0
// above 12). 0x08B2ED74(9, record + 8) failing leaves v1 = 0; otherwise word(record) = 0x44 and 0x08B2E314(1, 1), (1,
// 3), (1, 2) and (1, 0) fill +0xC, +0x10, +0x14 and +0x18, the words at +0x20, +0x24, +0x28, +0x2C, +0x38 and +0x40
// are cleared and v1 = 1. v0 = v1.
GT_FUNCTION(0x08ACB910u, initialize_record_from_global_table, Word, (Game &game, Ptr<Object_08ACB910>, Ptr<Object_08ACB910_1> record)) {
    GT_FRAME(0x10u);
    static const u32 kIds[13] = {0u, 1u, 1u, 2u, 3u, 4u, 5u, 6u, 7u, 8u, 9u, 10u, 11u};
    gt_libc_memset(game, pointer_cast<u8>(record), 0u, 0x44u);
    const u32 state = g_language_setting->language_index;
    record->id = state < 13u ? kIds[state] : 0u;
    if (func_08B2ED74(game, 9u, record + 8u) != 0u) {
        return 0u;
    }
    record->f0 = 0x44u;
    record->priority_1_1 = get_ranged_priority(game, 1u, 1u);
    record->priority_1_3 = get_ranged_priority(game, 1u, 3u);
    record->priority_1_2 = get_ranged_priority(game, 1u, 2u);
    record->priority_1_0 = get_ranged_priority(game, 1u, 0u);
    record->f40 = 0u;
    record->f20 = 0u;
    record->f24 = 0u;
    record->f28 = 0u;
    record->f2C = 0u;
    record->f38 = 0u;
    return 1u;
}

GT_FUNCTION(0x08ACBA4Cu, func_08ACBA4C, Word, (Game &game, Ptr<Object_08ACBA4C> self)) {
    const Ptr<Object_08ACBA4C_inner> inner = self->f0;
    return inner->fA4;
}

// 0x08ACBACC (a0 = object): under the lock at a0+0xA8, platform::utility_netconf_get_status's state with the byte at +0xA5 set and a state of
// 1..4 goes to platform::utility_netconf_init_start on +0x60 (a non-negative answer sets the byte at +0xA4); otherwise state 2 asks platform::utility_netconf_update
// and states 3 or a negative answer ask platform::utility_netconf_shutdown_start, after whose success a zero state clears +0xA4 through 0x08B34CA0.
// The lock is always released by the tail call 0x08B34B24.
GT_FUNCTION(0x08ACBACCu, Class_08CD6A18_update_netconf_dialog, Word, (Game &game, Ptr<Object_08ACB73C> self)) {
    const Ptr<Object_08ACD404_1> lock = address_of(self->recursive_lock);
    {
        GT_FRAME(0x10u);
        RecursiveLock_acquire(game, lock);
        const u32 state = platform::utility_netconf_get_status(game);
        if (self->fA5 != 0u && !(state - 1u < 4u)) {
            const s32 answer = platform::utility_netconf_init_start(game, self + 0x60u);
            if (answer >= 0) self->answer_received = 1u;
            self->fA5 = 0u;
        } else {
            u32 compared = 0u;
            if (state == 2u) compared = platform::utility_netconf_update(game, 1);
            const bool proceed = state == 3u || static_cast<s32>(compared) < 0
                                     ? platform::utility_netconf_shutdown_start(game) >= 0
                                     : true;
            if (proceed && state == 0u && self->answer_received != 0u) {
                self->answer_received = 0u;
                move_pending_nodes_to_list(game, lock);
            }
        }
    }
    return static_cast<u32>(RecursiveLock_release(game, lock));
}

// 0x08ACBBA8 (self = object): lock object + 0xA8, platform::utility_netconf_shutdown_start asks for a value, unlock; v0 = the negation of its sign bit.
GT_FUNCTION(0x08ACBBA8u, start_netconf_shutdown, Word, (Game &game, Ptr<Object_08ACBBA8> self)) {
    const Ptr<Object_08ACD404_1> handle = address_of(self->shutdown_lock);
    GT_FRAME(0x10u);
    RecursiveLock_acquire(game, handle);
    const u32 value = platform::utility_netconf_shutdown_start(game);
    const u32 sign = value >> 31u;
    RecursiveLock_release(game, handle);
    return sign ^ 1u;
}

// 0x088750E4 (self = pointer to the argument): 0x08875CD0(*self); v0 = its result.
// 0x08892084 (self = pointer to the object): 0x08891F04(*self); v0 = its result.
// 0x08ACBBF4 (self = pointer to the object): 0x08ACBBA8(*self); v0 = its result.
GT_FUNCTION(0x08ACBBF4u, shutdown_netconf, Word, (Game &game, Ptr<Object_08A2AA84> self)) {
    GT_FRAME(0x10u);
    return start_netconf_shutdown(game, self->netconf);
}

// 0x08ACBC78 (a0 = object, a1 = an argument passed on): the object's state block (*object + 0xA8) is locked, *object
// prepared (0x08ACBC10); when bytes +0xA5 and +0xA4 are both clear, 0x08ACB788(*object, a1) runs, the vtable slot 0x1C is called and
// byte +0xA5 set. The block is unlocked. v0 = 1 when that arm ran, else 0.
GT_FUNCTION(0x08ACBC78u, start_with_record_if_idle, Word, (Game &game, Ptr<Object_08ACB910> self, Ptr<Object_08ACB788_1> arg)) {
    GT_FRAME(0x20u);
    u32 result = 0u;
    const Ptr<Object_08ACD404_1> state = address_of(self->f0->lock);
    RecursiveLock_acquire(game, state);
    run_when_not_busy(game, self->f0);
    const Ptr<Object_08ACB788> object = self->f0;
    if (object->fA5 == 0u && object->is_busy == 0u) {
        copy_record_3(game, object, arg);   // a1 = the entry a1 (s1), set in the bnez delay slot
        result = 1u;
        const Ptr<Object_08ACB788> handle = self->f0;
        const Ptr<Object_08ACBC78_vtable> vtable = handle->vtable;
        const u32 slot = vtable->f1C;
        call_pointer(game, slot, {handle});
        self->f0->fA5 = 1u;
    }
    RecursiveLock_release(game, state);
    return result;
}

GT_FUNCTION(0x08ACBF70u, request_reconnect_infrastructure, Word, (Game &game, Ptr<Object_08ACB910> self)) {
    GT_FRAME(0x60u);
    GT_LOCAL(Object_08ACB788_1, local_0, 0u);
    u32 result = 0u;
    if (func_08B319A4(game) != 0u || Class_08CDA730_switch_network_mode(game, &g_network_manager, 1u) != 0u) {
        if (initialize_record_from_global_table(game, self, pointer_cast<Object_08ACB910_1>(&local_0)) != 0u) {
            local_0.requests[3].f0 = 3u;
            result = start_with_record_if_idle(game, self, &local_0);
        }
    }
    return result;
}

} // namespace gt::game
