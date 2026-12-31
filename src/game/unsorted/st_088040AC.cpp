// Structured rewrites of functions from 088040AC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C97.hpp"
#include "gt/globals/08C98.hpp"
#include "gt/globals/08CE1.hpp"
#include "gt/globals/08CE2.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/0880.hpp"
#include "gt/functions/0880.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Registers the pair (0x08C7C430, 0x08CE1404) with 0x08B7684C and returns 0; when the word at 0x08C7C42C is set, the
// jump target a0 becomes that address (its upper half otherwise). The jump through t9 itself is the original `lui 0x0`.
GT_FUNCTION(0x088040ACu, register_exception_frames, Word, (Game &game)) {
    {
        GT_FRAME(0x10u);
        func_08B7684C(game, 0x08C7C430u, &g_exception_frames);
    }
    const u32 flag = word(game, 0x08C7C42Cu);
    if (flag != 0u) return call_address(game, 0x08C7C42Cu, {0x08C7C42Cu}).v0;
    // else: the target is 0 (lui 0x0), so no call is made.
    return 0u;
}

// Teardown chain: runs the cleanup functions in order with the object and the extra argument, then tail-calls 0x08AC4398.
GT_FUNCTION(0x088056F8u, run_teardown_chain, Void, (Game &game, Ptr<Object_088056F8> self, u32 value)) {
    {
        GT_FRAME(0x10u);
        apply_items_and_start_thread(game);
        create_teardown_thread_record(game, self, value);
        apply_language_settings(game);
        func_08805B88(game);
        wait_until_ready_or_passing(game);
        run_static_teardown(game);
        func_088057A8(game);
        append_strings_to_global_instance(game);
        register_six_named_handlers(game);
        initialize_handlers_and_notify_objects(game);
    }
    ensure_singleton_thread_started(game);
}

// Sends the object and an argument to 0x08B2E434 and the object's word to 0x08B36264, then runs 0x08805C70 and passes a
// state with two cleared words to 0x08B19F10. Returns that last call's result.
GT_FUNCTION(0x08805B1Cu, create_teardown_thread_record, Void, (Game &game, Ptr<Object_088056F8> self, u32 value)) {
    GT_FRAME(0x20u);
    register_thread_stack_range(game);
    func_08B36264(game, self->f0, value);
    func_08805C70(game);
    const Ptr<Object_08B19F10> state = func_08B19FA4(game);
    put(game, frame.at(0u), 0u);
    put(game, frame.at(4u), 0u);
    create_thread_record_once(game, state, frame.at(0u), 0u);
}

// One-time setup of the entry at 0x08CE28D8 gated by the byte at 0x08CE28D0: while the byte is 0, 0x08B6441C(flag)
// decides and, when it answers nonzero, 0x08AA3034(entry), 0x08B64494(flag) and 0x08B77B1C(0x08805CEC) run. Returns entry.
GT_FUNCTION(0x08805CF4u, get_static_entry, Word, (Game &game)) {
    const Ptr<s8> flag = table_static_entry_is_ready;
    const u32 entry = &g_08CE28D8;
    {
        GT_FRAME(0x10u);
        if (*flag == 0) {
            if (static_cast<u32>(cxa_guard_acquire(game, flag)) != 0u) {
                func_08AA3034(game, entry);
                cxa_guard_release(game, pointer_cast<Object_08B64494>(flag));
                libc_atexit(game, 0x08805CECu);
            }
        }
    }
    return entry;
}

// Clears the object (0x08B36018(object, 0, 0x10488)), then fills 90 blocks of 10 records each at +0x5550 and +0x10050
// with -1 and the flag 0x481907FF, 90 counter entries at +0x5550's block list and 102 (-1, flag) pairs at +0xFD20.
GT_FUNCTION(0x08805D9Cu, clear_game_record, Void, (Game &game, Ptr<Object_08805D9C> object)) {
    GT_FRAME(0x20u);
    gt_libc_memset(game, address_of(object->f0), 0u, 0x00010488u);
    const u32 flag = 0x481907FFu;
    Ptr<Object_08805D9C_cursor> cursor = address_of(object->cursor);
    u32 list_base = 0u;
    u32 record_base = 0u;
    for (u32 block = 0; block < 0x5Au; ++block) {
        Ptr<Object_08805D9C_cell> cell = object + list_base;
        Ptr<Object_08805D9C_row> row = object + record_base + 0x5550u;
        for (u32 k = 0; k < 10u; ++k) {
            cell->f0 = 0xFFFFFFFFu;
            cell->f4 = 0xFFFFFFFFu;
            cell->f8 = flag;
            cell->fC = 0xFFu;
            cell->fD = 0xFFu;
            cell->fE = 0xFFu;
            cell->fF = 0xFFu;
            cell->f10 = 0u;
            cell->f14 = 0u;
            ++cell;
            put(game, row - 0xF0u, 0xFFFFFFFFu);
            put(game, row - 0xECu, 0xFFFFFFFFu);
            put(game, row - 0xE8u, 0xFFFFFFFFu);
            put8(game, row - 0xE4u, 0xFFu);
            put8(game, row - 0xE3u, 0xFFu);
            put8(game, row - 0xE2u, 0xFFu);
            put8(game, row - 0xE1u, 0xFFu);
            put(game, row - 0xE0u, 0u);
            put(game, row - 0xDCu, 0u);
            row->f0 = 0xFFFFFFFFu;
            row->f4 = 0xFFFFFFFFu;
            row->f8 = 0xFFFFFFFFu;
            row->fC = 0xFFu;
            row->fD = 0xFFu;
            row->fE = 0xFFu;
            row->fF = 0xFFu;
            row->f10 = 0u;
            row->f14 = 0u;
            ++row;
        }
        cursor->f0 = 4u;
        cursor->f4 = 0u;
        cursor->f8 = 0u;
        ++cursor;
        list_base += 0xF0u;
        record_base += 0x1E0u;
    }
    Ptr<Object_08805D9C_entry> entry = address_of(object->entry);
    for (u32 k = 0; k < 0x66u; ++k) {
        entry->f0 = 0xFFFFFFFFu;
        entry->f4 = flag;
        ++entry;
    }
}

// Initialises the object held at word(holder): formats a 0x64-length text with 0x08B86E98, releases it, then registers the
// three handlers 0x08806408, 0x08806558 and 0x08806628 under names 0x08C97DFC, 0x08C97E08 and 0x08C97E10.
GT_FUNCTION(0x088061D8u, register_object_handlers, Void, (Game &game, Ptr<Object_088061D8> holder)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const Ptr<Object_08808D54> object = holder->f0;
    if (object == 0u) gt_core_null_object_check(game);
    adhoc_new_integer_object(game, address_of(local_0), 0x64u);
    call_named_method_with_argument(game, object, text_08C97DF0, &local_0);
    gt_core_holder_destroy(game, &local_0);
    struct Registration {
        u32 name;
        u32 handler;
    };
    const Registration registrations[3] = {{text_08C97DFC, 0x08806408u}, {text_08C97E08, 0x08806558u}, {text_08C97E10, 0x08806628u}};
    for (const Registration &entry : registrations) {
        const Ptr<Object_08808D54> current = holder->f0;
        if (current == 0u) gt_core_null_object_check(game);
        register_native_method(game, current, entry.name, entry.handler);
    }
}

// Builds a counted string and a 0x38-byte block on the frame, makes a handle for the block (frame +8), registers six
// (name, function) pairs on the handle, attaches it to the object's word with 0x08A7CE50(0x08C9803C) and releases the handle.
GT_FUNCTION(0x088089D4u, define_module_with_methods, Void, (Game &game, Ptr<Object_08805D60> object)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, handle_slot, 8u);
    GT_LOCAL(Object_08A69B3C, text, 0u);
    Symbol_from_text(game, &text, text_08C9802C);
    const Ptr<hModule> block = allocate_memory(game, 0x38u, 0x4u);
    hModule_construct(game, block, &text.symbol);
    local_4 = block;
    Holder_copy(game, &handle_slot, address_of(local_4));
    Symbol_release(game, &text.symbol);
    Ptr<Object_08808D54> handle = handle_slot;
    if (handle == 0u) gt_core_null_object_check(game);
    const u32 created = hMapArray_the_class(game);
    define_word_value_by_name(game, handle, text_08C9803C, created);
    constexpr u32 kMethods[6][2] = {{text_08C98048, 0x08808E60u}, {text_08C98050, 0x08809608u},
                                    {text_08C98064, 0x088095C0u}, {text_08C98070, 0x08809574u},
                                    {text_08C9807C, 0x08809528u}, {text_08C9808C, 0x088094DCu}};
    for (const auto &method : kMethods) {
        const Ptr<Object_08808D54> current = handle_slot;
        if (current == 0u) gt_core_null_object_check(game);
        register_named_method(game, current, method[0], method[1]);
    }
    const Ptr<Object_08808D54> target = object->target;
    if (target == 0u) gt_core_null_object_check(game);
    define_holder_by_name(game, target, pointer_cast<Object_08A7CE50_1>(&handle_slot));
    gt_core_holder_destroy(game, &handle_slot);
}

} // namespace gt::game
