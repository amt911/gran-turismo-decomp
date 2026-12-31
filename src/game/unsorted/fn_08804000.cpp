// Functions from 08804000 on, in address order.
#include "gt/globals/08C87.hpp"
#include "gt/globals/08C96.hpp"
#include "gt/globals/08C97.hpp"
#include "gt/globals/08CB6.hpp"
#include "gt/globals/08CDC.hpp"
#include "gt/globals/08CE1.hpp"
#include "gt/globals/08CE2.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D68.hpp"
#include "gt/globals/08D69.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/08A6.hpp"
#include "gt/functions/0880.hpp"
#include "gt/functions/08C7.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/modules.hpp"
#include "gt/platform/threads.hpp"

namespace gt::game {

using namespace structured;

// The main thread: splits the argument block (`size` bytes of strings at `block`) into argv, sets up the C library's per-thread data
// and the constructors, runs main and exits with its result. Returns 1 only when the per-thread data cannot be registered.
GT_FUNCTION(0x08804220u, run_main_thread, Word, (Game &game, u32 size, u32 block)) {
    GT_FRAME(0x3F0u);
    const u32 argv = frame.at(0u);
    const u32 reent = frame.at(0x50u);
    const u32 exit_hook = 0u;  // weak symbol, absent in this file
    if (exit_hook == 0u || word(game, 0u) == 0u) bump_allocate(game, 0u);

    u32 argc = 0u;
    if (static_cast<s32>(size) > 0) {
        u32 text = block;
        do {
            put(game, argv + argc * 4u, text);
            const u32 length = gt_libc_strlen(game, text);
            ++argc;
            text = text + length + 1u;
        } while (static_cast<s32>(argc) < 20 && static_cast<s32>(text - block) < static_cast<s32>(size));
    }
    put(game, argv + argc * 4u, 0u);

    const u32 init_reent = 0x08B7A13Cu;
    if (init_reent != 0u) {
        construct_reent_context(game, reent);
        const u32 thread = platform::get_module_id_by_address(game, 0x0880410Cu);
        if (static_cast<s32>(insert_thread_record(game, thread, reent)) < 0) {
            platform::exit_thread(game, 1);
            return 1u;
        }
    } else {
        put(game, reent + 8u, reent + 0x2C4u);
        put(game, reent + 0xCu, reent + 0x320u);
        put(game, reent, 0u);
        put(game, reent + 4u, reent + 0x268u);
        put(game, reent + 0x10u, 0u);
        for (u32 i = 0u; i < 25u; ++i) put8(game, reent + 0x14u + i, 0u);
        put(game, reent + 0x34u, data_08C87C84);
        put(game, reent + 0x30u, 0u);
        for (u32 offset = 0x38u; offset <= 0x5Cu; offset += 4u) put(game, reent + offset, 0u);
        put8(game, reent + 0x60u, 0u);
        for (u32 i = 0u; i < 36u; ++i) put8(game, reent + 0x7Cu + i, 0u);
        put(game, reent + 0xA8u, 1u);
        put(game, reent + 0xACu, 0u);
        put16(game, reent + 0xB0u, 0x330Eu);
        put16(game, reent + 0xB2u, 0xABCDu);
        put16(game, reent + 0xB4u, 0x1234u);
        put16(game, reent + 0xB6u, 0xE66Du);
        put16(game, reent + 0xB8u, 0xDEECu);
        put16(game, reent + 0xBAu, 5u);
        put16(game, reent + 0xBCu, 0xBu);
        put(game, reent + 0xA0u, 0u);
        for (u32 offset = 0xC0u; offset <= 0xD4u; offset += 4u) put(game, reent + offset, 0u);
        for (u32 offset = 0xFCu; offset <= 0x120u; offset += 4u) put(game, reent + offset, 0u);
        put8(game, reent + 0xD8u, 0u);
        put8(game, reent + 0xE0u, 0u);
        put(game, reent + 0xF8u, 0u);
        for (u32 offset = 0x148u; offset <= 0x154u; offset += 4u) put(game, reent + offset, 0u);
        put(game, reent + 0x254u, 0u);
        put(game, reent + 0x1D4u, 0u);
        for (u32 offset = 0x258u; offset <= 0x264u; offset += 4u) put(game, reent + offset, 0u);
        gt_libc_memset(game, reent + 0x268u, 0u, 0x114u);
        put(game, reent + 0x37Cu, 0u);
    }

    put(game, thread_block(game) + 4u, reent);  // the running thread's control block
    libc_atexit(game, program_fini_address);           // atexit(destructors)
    program_init(game);

    const u32 init_hook = 0u;  // weak symbols, absent in this file
    const u32 fini_hook = 0u;
    if (init_hook != 0u && fini_hook != 0u) {
        libc_atexit(game, fini_hook);
        program_init(game);
    }
    for (;;) {
        const u32 status = run_game_main(game, argc, argv);
        exit_with_handlers(game, status);  // exit: does not return
        libc_atexit(game, later_argument(game, 0u));  // passes on what exit left in the first argument register
        program_init(game);
    }
}

// Runs the callback stored at 08C96BC8, passing it its own address; returns 0.
GT_FUNCTION(0x088044E4u, run_stored_callback, Word, (Game &game)) {
    GT_FRAME(0x10u);
    if (methods_08C96BC8 != 0u) {
        const u32 callback = methods_08C96BC8[0u];
        call_address(game, callback, {callback});
    }
    return 0u;
}

// Nothing at all: whoever calls it gets back what v0 held.
GT_FUNCTION(0x08804514u, func_08804514, Word, (Game &game)) { return low_word_left(game); }

GT_FUNCTION(0x08804578u, func_08804578, Word, (Game &game, u32 construct, u32 priority)) {
    // Static constructor/destructor pair for two globals (a0: 1 construct, 0 destroy; a1: 0xFFFF priority).
    GT_FRAME(0x10u);
    if (construct == 1u) {
        if (priority != 0xFFFFu) return 0xFFFFu;
        Class_08CB6AC8_construct(game, &g_08CE143C, text_08C97718, data_first_constructor_data);
        frame.close();
        return Class_08CB6AF8_construct(game, &g_08CE1428, text_08C9772C, 0x80u);
    }
    if (construct != 0u) return 1u;
    if (priority != 0xFFFFu) return 0xFFFFu;
    Class_08CB6AF8_destroy(game, &g_08CE1428);
    frame.close();
    return Class_08CB6AC8_destroy(game, &g_08CE143C);
}

GT_FUNCTION(0x08804628u, run_game_main, Word, (Game &game, u32 first, u32 second)) {
    // Runs the exit sequence: final routines, then every registered callback.
    GT_FRAME(0x30);
    GT_LOCAL(Object_088056F8, local_10, 0x10u);
    local_10.f0 = first;
    func_08B1C8D4(game);
    run_teardown_chain(game, &local_10, second);
    require_script_unless_busy(game, text_08C97744);
    run_exit_sequence_initialisers(game);
    func_08B1C8FC(game);
    for (Ptr<Object_08804628_entry> entry = g_game_entry_list_head; entry != 0; entry = entry->next) {
        const Ptr<Object_08804628_handler> handler = entry->handler;
        call_pointer(game, handler->callback, {});
    }
    return 0;
}

// The static constructors (1, 0xFFFF) and destructors (0, 0xFFFF) of six global objects.
GT_FUNCTION(0x08804C0Cu, init_or_destroy_global_bindings, Void, (Game &game, u32 initialize, u32 priority)) {
    if (initialize == 1u) {
        if (priority != 0xFFFFu) {
            return;
        }
        {
            GT_FRAME(0x30u);
            func_08B1D5B0(game, &g_global_binding_value_6, text_08C97964);
            push_static_node_onto_global_list(game, &g_global_binding_node_6, &g_global_tree, text_08C97970, &g_global_binding_value_6);
            func_08B1D5B0(game, &g_global_binding_value_5, data_08C87C88);
            push_static_node_onto_global_list(game, &g_global_binding_node_5, &g_global_tree, text_08C97980, &g_global_binding_value_5);
            func_08B1D5B0(game, &g_global_binding_value_4, data_08C87C88);
            push_static_node_onto_global_list(game, &g_global_binding_node_4, &g_global_tree, text_08C97994, &g_global_binding_value_4);
            func_08B1D5B0(game, &g_global_binding_value_3, data_08C87C88);
            push_static_node_onto_global_list(game, &g_global_binding_node_3, &g_global_tree, text_08C979A8, &g_global_binding_value_3);
            func_08B1D5B0(game, &g_global_binding_value_2, data_08C87C88);
            push_static_node_onto_global_list(game, &g_global_binding_node_2, &g_global_tree, text_08C979C4, &g_global_binding_value_2);
            func_08B1D5B0(game, &g_global_binding_value_1, data_08C87C88);
        }
        push_static_node_onto_global_list(game, &g_global_binding_node_1, &g_global_tree, text_08C979E0, &g_global_binding_value_1);
        return;
    }
    if (initialize != 0u) {
        return;
    }
    if (priority != 0xFFFFu) {
        return;
    }
    {
        GT_FRAME(0x30u);
        func_08B1DE1C(game);
        func_08B1DE1C(game);
        func_08B1DE1C(game);
        func_08B1DE1C(game);
        func_08B1DE1C(game);
    }
    func_08B1DE1C(game);
}

// Static constructor / destructor of the module's globals (priority 0xFFFF).
GT_FUNCTION(0x08804E4Cu, initialize_or_destroy_globals, Void, (Game &game, u32 initialize, u32 priority)) {
    if (initialize == 1u) {
        if (priority != 0xFFFFu) return;
        {
            GT_FRAME(0x10u);
            func_08B1D5B0(game, &g_global_binding_value_7, text_08C979FC);
            push_static_node_onto_global_list(game, &g_global_binding_node_7, &g_global_tree, text_08C97A08, &g_global_binding_value_7);
            Class_08CDA860_construct_2(game, table_08CE1EE0);
            func_08B12180(game, &g_08CE19E8, text_08C97A28, table_08C97A48, 0x7FFFFFFFu);
            func_08B14C80(game, table_08CE1938, text_08C97A4C, text_08C97A6C, 0u);
        }
        func_08B14FA8(game, table_08CE1888, text_08C97A74, text_08C97A7C, 0u);
        return;
    }
    if (initialize != 0u) return;
    if (priority != 0xFFFFu) return;
    {
        GT_FRAME(0x10u);
        Class_08CD8FA0_destroy(game, table_08CE1888);
        Class_08CD8ED0_destroy(game, table_08CE1938);
        Class_08CD7D60_destroy(game, &g_08CE19E8);
        Class_08CDA860_destroy(game, table_08CE1EE0);
    }
    func_08B1DE1C(game);
}

// Static init: links the static node into the global list for (1, 0xFFFF).
GT_FUNCTION(0x08804FA0u, link_static_list_node, Word, (Game &game, u32 initialize, u32 priority)) {
    if (initialize != 1u) return 1u;
    if (priority != 0xFFFFu) return 0xFFFFu;
    const u32 head = g_08D74F44;
    g_08D74F44 = &g_static_list_next_node;
    g_static_list_next_node = head;
    g_static_list_object_node = &g_static_object_list_node;
    return &g_static_object_list_node;
}

// Static init: links the static node into the global list for (1, 0xFFFF).
GT_FUNCTION(0x08804FE8u, link_static_list_node_2, Word, (Game &game, u32 initialize, u32 priority)) {
    if (initialize != 1u) return 1u;
    if (priority != 0xFFFFu) return 0xFFFFu;
    const u32 head = g_08D74F48;
    g_08CE1F28 = 0x08929AD0u;
    g_static_list2_next_node = head;
    g_08D74F48 = &g_static_list2_next_node;
    g_static_list2_node_pointer = &g_static_list2_next_node;
    return 0x08929AD0u;
}

// Static constructor/destructor of six globals.
GT_FUNCTION(0x08805090u, construct_or_destroy_globals, Word, (Game &game, u32 construct, u32 priority)) {
    GT_FRAME(0x10u);
    if (construct == 1u) {
        if (priority != 0xFFFFu) return 0xFFFFu;
        Class_08CD6890_construct_2(game, &g_08CE26B0);
        Class_08CD67F0_construct_2(game, &g_08CE26A4);
        Class_08CD6018_construct_2(game, &g_08CE2654);
        Class_08CD6740_construct_2(game, &g_08CE2638);
        Class_08CD66B8_construct_2(game, table_08CE261C);
        frame.close();
        return Class_08CD67A0_construct_4(game, &g_08CE2600, 0u);
    }
    if (construct != 0u) {
        return 1u;
    }
    if (priority != 0xFFFFu) return 0xFFFFu;
    Class_08CD67A0_destroy(game, &g_08CE2600);
    Class_08CD66B8_destroy(game, table_08CE261C);
    Class_08CD6740_destroy(game, &g_08CE2638);
    Class_08CD6018_destroy(game, &g_08CE2654);
    Class_08CD67F0_destroy(game, &g_08CE26A4);
    frame.close();
    return Class_08CD6890_destroy(game, &g_08CE26B0);
}

GT_FUNCTION(0x08805184u, construct_or_destroy_two_globals, Word, (Game &game, u32 construct, u32 priority)) {
    // Static constructor/destructor pair for two globals (a0: 1 construct, 0 destroy; a1: 0xFFFF priority).
    GT_FRAME(0x10u);
    if (construct == 1u) {
        if (priority != 0xFFFFu) return 0xFFFFu;
        Class_08CB6B28_construct(game, &g_08CE26D0, text_08C97AA4, text_08C97ABC);
        frame.close();
        return Class_08CB6B58_construct(game, &g_08CE26BC, text_08C97AC0, data_second_constructor_data);
    }
    if (construct != 0u) return 1u;
    if (priority != 0xFFFFu) return 0xFFFFu;
    Class_08CB6B58_destroy(game, &g_08CE26BC);
    frame.close();
    return Class_08CB6B28_destroy(game, &g_08CE26D0);
}

// Entry that only forwards to the function at 0x08805184 with (0, 0xFFFF).
GT_FUNCTION(0x0880522Cu, func_0880522C, Word, (Game &game)) {
    return construct_or_destroy_two_globals(game, 0u, 0xFFFFu);
}

// Walks a linked list of entries, copying a 0x40-byte table row into each; when an entry's count
// is >= 0x16 and its bytes 0x13/0x14 match 0x58, refreshes those two bytes from the language string.
GT_FUNCTION(0x08805238u, localize_table_strings, Void, (Game &game)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08805238_code> code = get_language_code(game, g_language_setting->language_index);
    const u32 length = gt_libc_strlen(game, code);
    if (static_cast<s32>(length) < 2) return;
    Ptr<u32> source = table_localization_strings;
    Ptr<u32> next = pointer_cast<u32>(text_08CDC5B8);
    for (Ptr<Object_08805238_text> text = g_localized_text_list; text != 0u; text = *next, ++next) {
        libc_strncpy(game, address_of(text->string_buffer), *source, 0x40u);
        ++source;
        if (static_cast<s32>(gt_libc_strlen(game, text)) < 0x16) continue;
        if (text->f13 != 0x58u || text->f14 != 0x58u) continue;
        text->f13 = code->f0;
        text->f14 = code->f1;
    }
}

// Static constructor / destructor entry (a0 = 1 builds, 0 destroys) for priority 0xFFFF.
GT_FUNCTION(0x088053D4u, construct_or_destroy_global, Word, (Game &game, u32 initialize, u32 priority)) {
    if (initialize == 1u) {
        if (priority == 0xFFFFu) return Class_08CB6B28_construct(game, &g_08CE2888, text_08C97B54, text_08C97B68);
        return 0xFFFFu;
    }
    if (initialize != 0u) return 1u;
    if (priority == 0xFFFFu) return Class_08CB6B28_destroy(game, &g_08CE2888);
    return 0xFFFFu;
}

// Unless busy, converts the argument to a string and passes it to the global object.
GT_FUNCTION(0x08805444u, require_script_unless_busy, Void, (Game &game, u32 self)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_4, 4u);
    const u32 busy = query_exit_game_flag(game);
    if (busy != 0u) return;
    const u32 manager = g_global_holder->core;
    if (manager == 0u) gt_core_null_object_check(game);
    const Ptr<Object_08805444_holder> holder = get_third_member_after_lock_2(game, manager);
    const u32 object = holder->f0;
    if (object == 0u) gt_core_null_object_check(game);
    String_from_text(game, pointer_cast<Object_08B85EB8>(&local_4), self, frame.at(0x1u));
    require_script_in_object(game, object, address_of(local_4));
    const u32 text = local_4;
    const u32 header = text - 0xCu;
    if (header != &g_empty_string_sentinel) {
        const u32 references = exchange_and_add(game, text - 0x4u, 0xFFFFFFFFu);
        if (static_cast<s32>(references) <= 0) String_free_block(game, header);
    }
}

// Static constructor/destructor entry of the object at 0x08CE28A0.
GT_FUNCTION(0x08805510u, init_or_destroy_global_holder, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase == 1u) {
        if (priority == 0xFFFFu) return func_08A9BA9C(game, &g_global_holder, &g_empty_holder);
        return 0xFFFFu;
    }
    if (phase != 0u) return 1u;
    if (priority == 0xFFFFu) return gt_core_holder_destroy(game, pointer_cast<u32>(&g_global_holder));
    return 0xFFFFu;
}

// 0x088056A4: eight initialisers in order, then the tail call 0x088057B0. None of them reads the argument registers
// and the original leaves a0 alone between the calls.
GT_FUNCTION(0x088056A4u, run_exit_sequence_initialisers, Void, (Game &game)) {
    GT_FRAME(0x10u);
    call_global_virtual_query(game);
    recreate_global_holder(game);
    func_088057A0(game);
    call_all_registered_objects(game);
    release_global_member_object(game);
    run_hooks_and_handlers(game);
    func_08805B80(game);
    release_and_run_teardown(game);
    frame.close();
    func_088057B0(game);
}

// 0x08805774: initialize_language_setting(a0..a3) runs under a 0x10 frame, then the table word 0x08D6950C and the pointer word 0x08D69524
// go to UnitSystem_set_unit_system_by_language as a0 / a1 (tail call).
GT_FUNCTION(0x08805774u, apply_language_settings, Void, (Game &game)) {
    {
        GT_FRAME(0x10u);
        initialize_language_setting(game);
    }
      // lui v0, 0x9 (the base the two words are loaded from; the tail call answers v0)
    const u32 second = g_language_setting->language_index;
    UnitSystem_set_unit_system_by_language(game, &g_unit_system, second);
}

// 0x088057A0: j 0x08A4D37C; nop
GT_FUNCTION(0x088057A0u, func_088057A0, Void, (Game &game)) {
    destroy_singleton(game);
}

GT_FUNCTION(0x088057A8u, func_088057A8, Void, (Game &game)) {
    create_font_singleton(game);
}

GT_FUNCTION(0x088057B0u, func_088057B0, Void, (Game &game)) {
    {
      GT_FRAME(0x10u);
      {
          call_listed_second_hook(game);
      }
  }
    func_08B1E2A8(game);
}

// 0x088057CC: three no-argument calls in order (0x08B1E278, 0x08B1DF7C, 0x08B2E250), then 0x08B2B2E4 as a
// tail call (no arguments). Their results are discarded; v0 is the tail target's.
GT_FUNCTION(0x088057CCu, apply_items_and_start_thread, Void, (Game &game)) {
    GT_FRAME(0x10u);
    apply_all_items(game);
    insert_pending_nodes_sorted(game);
    start_global_thread(game);
    frame.close();
    call_listed_first_hook(game);
}

// 0x08805AF8: v0 = 0x08B19FA4(); then 0x08B19F60(v0); tail call 0x08805C0C.
GT_FUNCTION(0x08805AF8u, release_and_run_teardown, Void, (Game &game)) {
    {
        GT_FRAME(0x10u);
        const u32 first = func_08B19FA4(game);
        deactivate_and_release(game, first);
    }
    run_teardown_sequence(game);
}

GT_FUNCTION(0x08805B80u, func_08805B80, Void, (Game &)) {
}

GT_FUNCTION(0x08805B88u, func_08805B88, Void, (Game &)) {
}

GT_FUNCTION(0x08805B90u, wait_until_ready_or_passing, Void, (Game &game)) {
    GT_FRAME(0x10u);
    for (;;) {
        const u32 answer = query_exit_game_flag(game);
        if (answer != 0u) return;
        const u32 answer_2 = are_all_objects_passing(game);
        if (answer_2 != 0u) return; }
}

GT_FUNCTION(0x08805BC0u, recreate_global_holder, Void, (Game &game)) {
    GT_FRAME(0x20u);
    constexpr u32 kHolder = &g_global_holder;
    GT_LOCAL(u32, slot, 0u);
    func_08A5BCFC(game);
    func_08A9BA9C(game, address_of(slot), &g_empty_holder);
    if (address_of(slot) != kHolder) gt_core_holder_reset(game, kHolder, slot);
    gt_core_holder_destroy(game, &slot);
}

// 0x08805C0C: the teardown sequence 0x08B1F12C, 0x08AD0878, 0x08B0EC2C, 0x08AD0830, 0x08B340D0, 0x08B336F0, 0x08B2DD88,
// 0x08B33294, 0x08AD0828, 0x08AD08D0, then 0x08AD096C as a tail call - all of them without arguments.
GT_FUNCTION(0x08805C0Cu, run_teardown_sequence, Void, (Game &game)) {
    constexpr u32 kSteps[] = {0x08B1F12Cu, 0x08AD0878u, 0x08B0EC2Cu, 0x08AD0830u, 0x08B340D0u,
                              0x08B336F0u, 0x08B2DD88u, 0x08B33294u, 0x08AD0828u, 0x08AD08D0u};
    {
        GT_FRAME(0x10u);
        for (const u32 step : kSteps) call_address(game, step, {});
    }
    func_08AD096C(game);
}

GT_FUNCTION(0x08805CECu, func_08805CEC, Void, (Game &)) {
}

// register_module_definitions(this): call_chained_callbacks(get_static_entry(this), this), define_module_with_methods(this), then register_script_structures(this) (tail call).
GT_FUNCTION(0x08805D60u, register_module_definitions, Void, (Game &game, Ptr<Object_08805D60> self)) {
    {
        GT_FRAME(0x10u);
        const u32 list = get_static_entry(game);
        (void)call_chained_callbacks(game, list, self);
        (void)define_module_with_methods(game, self);
    }
    register_script_structures(game, self);
}

GT_FUNCTION(0x08805EF4u, func_08805EF4, Void, (Game &game, u32 ptr)) {
    operator_delete(game, ptr);
}

// Fills a temporary 66 KiB block and turns it into a string assigned to the destination.
GT_FUNCTION(0x08805EFCu, adhoc_init_0032F8_CreateGameRecordObject, Void, (Game &game, u32 destination)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    const Ptr<Object_08805D9C> block = static_cast<u32>(operator_new(game, 0x10488u));
    gt_libc_memset(game, address_of(block->f0), 0u, 0x10488u);
    clear_game_record(game, block);
    local_4 = g_game_record_value;
    func_08A53224(game, address_of(local_8), address_of(local_4));
    const u32 object = local_8;
    if (object == 0u) gt_core_null_object_check(game);
    make_record_object(game, &local_0, object, address_of(block->f0), 0xFFFFFFFFu, 0x08805EF4u, 0u);
    if (destination != address_of(local_0)) gt_core_holder_reset(game, destination, local_0);
    gt_core_holder_destroy(game, &local_0);
    gt_core_holder_destroy(game, &local_8);
}

// (out, source, count, args): asks args[0] (virtual +0x50) for a kind below 0x5A, builds an object for it through the
// virtual +0x9C / +0x84 methods and stores it in the holder `out`. Nothing happens when count <= 0.
GT_FUNCTION(0x0880602Cu, adhoc_init_0022D0_getBoardSR, Void, (Game &game, u32 out, u32 source, u32 count, Ptr<Object_0880602C_3> args)) {
    GT_FRAME(0x50u);
    if (signed_of(count) <= 0) return;
    const u32 provider = args->provider;
    if (provider == 0u) gt_core_null_object_check(game);
    const GuestResult key = call_virtual(game, provider, 0x50u, {provider});
    const s32 kind = signed_of(find_name_index_in_table_34(game, key.v0, key.v1));
    if (kind < 0 || kind >= 0x5A) return;
    GT_LOCAL(Object_08A69B3C, name, 0u);
    GT_LOCAL(u32, pointer, 4u);
    GT_LOCAL(u32, wrapper, 8u);
    GT_LOCAL(u32, unit_holder, 0xCu);
    GT_LOCAL(u32, made_holder, 0x10u);
    GT_LOCAL(u32, result_holder, 0x14u);
    low_word_before(game, 1u);
    stRecord_holder_from_2(game, &unit_holder, source);
    const Ptr<Object_0880602C_unit> unit = unit_holder;
    if (unit == 0u) gt_core_null_object_check(game);
    const Ptr<Object_0880602C_unit_table> unit_table = unit->unit_table;
    const u32 make = unit_table->make;
    low_word_before(game, unit_table);
    Symbol_from_text(game, &name, text_08C97DE4);
    const Ptr<hSymbol> block = allocate_memory(game, 0x18u, 4u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(block));
    block->method_table = pointer_cast<u8>(methods_of_hSymbol);
    low_word_before(game, methods_of_hSymbol);
    Symbol_copy(game, address_of(block->symbol_value), &name.symbol);
    pointer = block;
    Holder_copy(game, &wrapper, address_of(pointer));
    Symbol_release(game, &name.symbol);
    call_address(game, make, {address_of(made_holder), unit, address_of(wrapper)});
    const Ptr<Object_0880602C_made> made = made_holder;
    if (made == 0u) gt_core_null_object_check(game);
    const Ptr<Object_0880602C_made_table> made_table = made->made_table;
    const u32 build = made_table->build;
    low_word_before(game, made_table);
    high_word_before(game, build);
    call_address(game, build, {address_of(result_holder), made, static_cast<u32>(kind)});
    if (out != address_of(result_holder)) gt_core_holder_reset(game, out, result_holder);
    gt_core_holder_destroy(game, &result_holder);
    gt_core_holder_destroy(game, &made_holder);
    gt_core_holder_destroy(game, &wrapper);
    gt_core_holder_destroy(game, &unit_holder);
}

// --- 180-byte group ---------------------------------------------------------------------------------------
// 0x088062D0 (a0 = a pointer to the object pointer): three method registrations register_native_method(holder, name,
// handler) with the holder re-read (and reported through gt_core_null_object_check(0x08C97DCC) when null) before each; the
// third is a tail call.
GT_FUNCTION(0x088062D0u, register_three_methods, Void, (Game &game, Ptr<Object_088062D0> self)) {
    Ptr<Object_08808D54> object = 0u;
    {
        GT_FRAME(0x10u);
        object = self->f0;
        if (object == 0u) gt_core_null_object_check(game);
        register_native_method(game, object, text_08C97E24, 0x08806FA0u);
        object = self->f0;
        if (object == 0u) gt_core_null_object_check(game);
        register_native_method(game, object, text_08C97E30, 0x0880714Cu);
        object = self->f0;
        if (object == 0u) gt_core_null_object_check(game);
    }
    register_native_method(game, object, text_08C97E3C, 0x0880602Cu);
}

// Rebuilds the ten-entry 0x18-byte table from a holder's seven members and inserts the record (id pair, score, flags, two
// words) into the copy of the key's table, then replaces the string in *output with the index of the inserted entry.
// Does nothing when kind is below 7.
GT_FUNCTION(0x08806C44u, adhoc_init_0032F8_insert_08806C44, Void, (Game &game, u32 output, u32 key, u32 kind, u32 holder)) {
    GT_FRAME(0x60u);
    GT_LOCAL(u32, local_0, 0u);
    put(game, frame.at(0x20u), output);
    if (static_cast<s32>(kind) < 7) return;

    // A member of the holder: a null one is reported, then used anyway, as the original does.
    auto member = [&](u32 offset) {
        const u32 object = word(game, holder + offset);
        if (object == 0u) gt_core_null_object_check(game);
        return object;
    };
    auto ask = [&](u32 object, u32 slot) { return call_virtual(game, object, slot, {object}); };
    const u32 score = ask(member(0u), 0x3Cu).v0;
    const auto id = ask(member(4u), 0x50u);
    const u32 id_low = id.v0;
    const u32 id_high = id.v1;
    put(game, frame.at(0x1Cu), ask(member(8u), 0x3Cu).v0);
    put(game, frame.at(0x18u), ask(member(0xCu), 0x3Cu).v0);
    put(game, frame.at(0x14u), ask(member(0x10u), 0x3Cu).v0);
    put(game, frame.at(0x10u), ask(member(0x14u), 0x3Cu).v0);
    const auto extra = ask(member(0x18u), 0x40u);
    const u32 extra_low = extra.v0;
    const u32 extra_high = extra.v1;
    stRecord_holder_from_2(game, frame.at(4u), key);

    Ptr<Object_08806C44_object> object = word(game, frame.at(4u));
    if (object == 0u) gt_core_null_object_check(game);
    Ptr<Object_08806C44_entry> table = object->f1C;
    if (table == 0u) {
        object = object->f18;
        if (object == 0u) gt_core_null_object_check(game);
        table = object->fC;
    }
    gt_core_holder_destroy(game, frame.at(4u));

    // The last entry equal to (id_low, id_high) and the first one whose word +8 is above score.
    s32 match = 9;
    s32 position = 10;
    for (s32 i = 0; i != 10; ++i) {
        const Ptr<Object_08806C44_entry> entry = table + 0x18u * static_cast<u32>(i);
        const bool earlier = i < position;
        if (entry->id_low == id_low && entry->id_high == id_high) match = i;
        if (earlier && static_cast<s32>(score) < static_cast<s32>(entry->score)) position = i;
    }
    // Nothing is inserted when the last equal entry is ahead of the place for the new one.
    s32 shown = -1;
    if (match >= position) {
        for (s32 at = match; position < at; --at) {
            const Ptr<Object_08806C44_entry> from = table + 0x18u * static_cast<u32>(at - 1);
            const Ptr<Object_08806C44_entry> to = table + 0x18u * static_cast<u32>(at);
            const u32 first_id = from->id_low;
            const u32 second_id = from->id_high;
            const u32 points = from->score;
            const u32 flag_c = from->flag_c;
            const u32 flag_d = from->flag_d;
            const u32 flag_e = from->flag_e;
            const u32 flag_f = from->flag_f;
            const u32 first_extra = from->first_extra;
            const u32 second_extra = from->second_extra;
            to->score = points;
            to->id_low = first_id;
            to->id_high = second_id;
            to->flag_c = flag_c;
            to->flag_d = flag_d;
            to->flag_e = flag_e;
            to->flag_f = flag_f;
            to->first_extra = first_extra;
            to->second_extra = second_extra;
        }
        const Ptr<Object_08806C44_entry> entry = table + 0x18u * static_cast<u32>(position);
        entry->first_extra = extra_low;
        entry->second_extra = extra_high;
        entry->score = score;
        entry->id_low = id_low;
        entry->id_high = id_high;
        entry->flag_c = word(game, frame.at(0x1Cu));
        entry->flag_d = word(game, frame.at(0x18u));
        entry->flag_e = word(game, frame.at(0x14u));
        entry->flag_f = word(game, frame.at(0x10u));
        shown = position;
    }
    adhoc_new_integer_object(game, address_of(local_0), static_cast<u32>(shown));
    const u32 target = word(game, frame.at(0x20u));
    const u32 text = local_0;
    if (target != address_of(local_0)) gt_core_holder_reset(game, target, text);
    gt_core_holder_destroy(game, &local_0);
}

// 0x08806FA0 (a0 = destination string, a1 = key, count = count, object_holder = pointer to a holder;
// v0 = 0 for an index of 90 or more, the negative index, or the last release's v0):
// with a positive count the holder's object (null is reported through 0x08A5BB7C and then used anyway) answers virtual +0x50;
// 0x08930204(that, the answer's v1) gives an index (negative: nothing, 90 or more: v0 = 0). Otherwise the key is wrapped by
// 0x08A57854, the wrapped object's virtual +0x9C is called with a new 0x18-byte object (vtable 0x08CB6B88, a string at
// +0x14 from 0x08A6972C) and the object's virtual +0x84 turns the result and the index into a string that replaces the
// destination (0x08A5BAD8 unless it already is the destination); the four temporaries are released with 0x08A5B9EC.
GT_FUNCTION(0x08806FA0u, adhoc_init_0022D0_getBoardTA, Void, (Game &game, u32 destination, u32 key, u32 count, Ptr<Object_08806FA0_3> object_holder)) {
    GT_FRAME(0x50u);
    GT_LOCAL(Object_08A69B3C, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    if (static_cast<s32>(count) <= 0) return;
    const auto checked = [&](u32 object, u32 message) {
        if (object == 0u) gt_core_null_object_check(game);
    };
    const u32 holder = object_holder->holder;
    checked(holder, text_08C97DA8);
    const GuestResult both = call_virtual(game, holder, 0x50u, {holder});
    const u32 index = find_name_index_in_table_34(game, both.v0, both.v1);
    if (static_cast<s32>(index) < 0) return;
    const bool in_range = static_cast<s32>(index) < 90;
    if (!in_range) return;
    GT_LOCAL(u32, wrapped, 0xCu);
    stRecord_holder_from_2(game, &wrapped, key);
    const Ptr<Object_08806FA0_target> target = wrapped;
    checked(target, text_08C97DD8);
    const u32 method = target->f0->f9C;
    Symbol_from_text(game, &local_0, text_08C97E48);
    const Ptr<hSymbol> object = allocate_memory(game, 0x18u, 4u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(object));
    object->method_table = pointer_cast<u8>(methods_of_hSymbol);
    GT_LOCAL(u32, pair_value, 8u);
    Symbol_copy(game, address_of(object->symbol_value), &local_0.symbol);
    local_4 = object;
    Holder_copy(game, &pair_value, address_of(local_4));
    GT_LOCAL(u32, result, 0x10u);
    Symbol_release(game, &local_0.symbol);
    call_pointer(game, method, {address_of(result), target, address_of(pair_value)});
    const Ptr<Object_08806FA0_produced> produced = result;
    checked(produced, text_08C97DA8);
    GT_LOCAL(u32, text, 0x14u);
    call_pointer(game, produced->f0->f84, {address_of(text), produced, index});
    if (destination != address_of(text)) gt_core_holder_reset(game, destination, text);
    gt_core_holder_destroy(game, &text);
    gt_core_holder_destroy(game, &result);
    gt_core_holder_destroy(game, &pair_value);
    gt_core_holder_destroy(game, &wrapped);
}

// Does nothing when count <= 0 or the board index read from the object at args[0] is outside 0..89. Otherwise looks up `key`,
// calls its virtual 0x9C with a new wrapped block, then virtual 0x84 of that result with the index; the value goes to `target`.
GT_FUNCTION(0x0880714Cu, adhoc_init_0022D0_getBoardDA, Void, (Game &game, u32 target, u32 key, u32 count, Ptr<Object_0880714C_3> args)) {
    if (static_cast<s32>(count) <= 0) return;
    GT_FRAME(0x50u);
    u32 object = args->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const GuestResult id = call_virtual(game, object, 0x50u, {object});
    const u32 index = find_name_index_in_table_34(game, id.v0, id.v1);
    if (static_cast<s32>(index) < 0 || static_cast<s32>(index) >= 0x5A) return;
    GT_LOCAL(Object_08A69B3C, value, 0u);
    GT_LOCAL(u32, holder, 4u);
    GT_LOCAL(u32, wrapper, 8u);
    GT_LOCAL(u32, source, 0xCu);
    GT_LOCAL(u32, result, 0x10u);
    GT_LOCAL(u32, temporary, 0x14u);
    stRecord_holder_from_2(game, &source, key);
    const Ptr<Object_0880714C_owner> owner = source;
    if (owner == 0u) gt_core_null_object_check(game);
    const u32 method = owner->f0->f9C;
    Symbol_from_text(game, &value, text_08C97E54);
    const Ptr<hSymbol> block = allocate_memory(game, 0x18u, 4u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(block));
    block->method_table = pointer_cast<u8>(methods_of_hSymbol);
    Symbol_copy(game, address_of(block->symbol_value), &value.symbol);
    holder = block;
    Holder_copy(game, &wrapper, address_of(holder));
    Symbol_release(game, &value.symbol);
    call_pointer(game, method, {address_of(result), owner, address_of(wrapper)});
    object = result;
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_0880714C_table> table = Ptr<Object_0880714C_object_v2>(object)->f0;
    const u32 getter = table->getter;
    low_word_before(game, table);
    high_word_before(game, getter);
    call_address(game, getter, {address_of(temporary), object, index});
    if (target != address_of(temporary)) gt_core_holder_reset(game, target, temporary);
    gt_core_holder_destroy(game, &temporary);
    gt_core_holder_destroy(game, &result);
    gt_core_holder_destroy(game, &wrapper);
    gt_core_holder_destroy(game, &source);
}

// The section .init, which the start of the program calls: the frames of the exceptions, then the constructors of the globals.
GT_FUNCTION(0x08804000u, program_init, Void, (Game &game)) {
    GT_FRAME(0x20u);
    register_exception_frames(game);
    run_global_constructors(game);
}

// The section .fini, which the start of the program leaves for `atexit`: the destructors of the globals.
GT_FUNCTION(0x08C7A7DCu, program_fini, Void, (Game &game)) {
    GT_FRAME(0x20u);
    run_static_constructors_once(game);
}

} // namespace gt::game
