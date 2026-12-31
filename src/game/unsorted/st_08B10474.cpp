// Structured rewrites of functions from 08B10474 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C92.hpp"
#include "gt/globals/08CB4.hpp"
#include "gt/globals/08CD7.hpp"
#include "gt/globals/08D47.hpp"
#include "gt/types/08AC.hpp"
#include "gt/types/08B0.hpp"
#include "gt/types/08B1.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/files.hpp"
#include "gt/platform/modules.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Object (a0) finishing: sets the flag byte at +0x9C, then runs 0x08B28C74 on +0x64, 0x08B2E224 on the pointer at +0x90 and 0x08B103EC on itself.
GT_FUNCTION(0x08B10474u, stop_and_destroy_thread, Word, (Game &game, Ptr<Object_08B103EC> object)) {
    {
        GT_FRAME(0x10u);
        put8(game, object + 0x9Cu, 1u);
        signal_waiter_locked(game, address_of(object->f64));
        func_08B2E224(game, object->f64.node.f0);
    }
    return destroy_held_thread(game, object);
}

// Forwards to the virtual function at slot 0x88 of the object (a0), keeping a1 and a3, with a2 = 1 and t0 = t1 = 0.
GT_FUNCTION(0x08B104C4u, call_virtual_with_defaults, Word, (Game &game, Ptr<Object_08B104C4> object, u32 a1, u32, u32 a3)) {
    const u32 method = object->method_table->f88;
    return call_pointer(game, method, {object, a1, 1u, a3, 0u, 0u}).v0;
}

// If 0x08B0DD88 accepts the inner object (first word of the holder at +0x5C of a0), hands it to the virtual +0x6C and three
// helpers, then ends with the inner object's virtual +0x24.
GT_FUNCTION(0x08B10D34u, process_object_if_claimed, Word, (Game &game, Ptr<Object_08B10A7C> object)) {
    u32 result = 0u;
    Ptr<Object_08AC0248_1> inner = 0u;
    u32 last_method = 0u;
    {
        GT_FRAME(0x10u);
        const Ptr<Object_08B10D34_holder> holder = word(game, object + 0x5Cu);
        inner = holder->f0;
        if ((result = test_and_set_flag(game, inner)) == 0u) return result;
        const Ptr<Object_08B10D34_methods> methods = object->method_table;
        const u32 method = methods->f6C;
        low_word_before(game, methods);
        call_address(game, method, {object, inner});
        relink_members_at_58(game, object, inner);
        process_pending_and_call_virtual(game, inner);
        clear_flag_locked(game, inner);
        const Ptr<Object_08B0E358_table> inner_methods = inner->method_table;
        low_word_before(game, inner_methods);
        last_method = inner_methods->method;
    }
    return call_address(game, last_method, {inner}).v0;
}

// When the byte at 0x08D47494 is set: finds in the list at 0x08D4745C the first node whose item has a key (+0x10) above that of
// the object (a0), passes it with object + 4 to 0x08B1FC10, and ends with 0x08B34B24 on the table at 0x08D47468.
GT_FUNCTION(0x08B10E58u, insert_into_global_sorted_list, Void, (Game &game, Ptr<Object_08B10E58> object)) {
    constexpr Ptr<Object_08ACD404_1> table = &g_list_lock;
    constexpr Ptr<Object_08B10E58_compared> list = pointer_cast<Object_08B10E58_compared>(&g_sorted_list);
    {
        GT_FRAME(0x10u);
        if (g_global_lists_is_ready == 0u) return;
        RecursiveLock_acquire(game, table);
        Ptr<Object_08B10E58_node> node = list->head;
        const s32 key = signed_of(object->f4.key[0u]);
        Ptr<Object_08B10E58_compared> compared = list;
        while (node != 0u) {
            compared = key < node->f0->f10 ? 1u : 0u;
            if (compared != 0u) break;
            node = node->next;
        }
        insert_node_before_2(game, pointer_cast<Object_08B1FC10>(list), pointer_cast<Object_0886B5A4>(node), address_of(object->f4));
    }
    RecursiveLock_release(game, table);
}

// Constructor of the object at a0: vtable 0x08CD7CA8, the members at +4, +0x14, +0x40, +0x4C, +0x58 and +0x64 initialised,
// the words at +0x10 and +0x90..+0x98 and the byte at +0x9C cleared.
GT_FUNCTION(0x08B118A4u, Class_08CD7CA8_construct_2, Word, (Game &game, Ptr<Object_08B11830> object)) {
    GT_FRAME(0x10u);
    object->method_table = methods_08CD7CA8;
    func_08C4C88C(game, address_of(object->f4), object);
    object->f4.key[0u] = 0u;
    RecursiveLock_reset(game, object + 0x14u);
    Class_08CD7C98_construct(game, object + 0x40u);
    Class_08CD7C98_construct(game, object + 0x4Cu);
    Class_08CD7C98_construct(game, object + 0x58u);
    const u32 result = RecursiveLock_reset(game, address_of(object->recursive_lock));
    put8(game, object + 0x9Cu, 0u);
    object->recursive_lock.node.f0 = 0u;
    object->recursive_lock.node.f4 = 0u;
    object->recursive_lock.node.f8.count = 0u;
    return result;
}

// Destructor step of the object at a0: restores its two vtables (+0 and +0xA0), tears down the members at +0x280, +0x1E0,
// +0x1B8 and +0xA0 and ends with 0x08B11918 on the object.
GT_FUNCTION(0x08B11D7Cu, Class_08CD7D60_destroy, Void, (Game &game, Ptr<Object_08B0CE24> object)) {
    {
        GT_FRAME(0x10u);
        object->method_table = methods_08CD7D60;
        put(game, object + 0xA0u, methods_08CD7E40);
        func_08B2B910(game, object + 0x280u);
        LightMutex_delete_mutex(game, object + 0x1E0u);
        LightMutex_delete_mutex(game, object + 0x1B8u);
        func_08B0CEB4(game, object + 0xA0u);
    }
    destroy_base_object_and_members(game, pointer_cast<Object_08B11830>(object));
}

// Deleting destructor of the object at a0: the same teardown as 0x08B11D7C followed by 0x08B64654 on the object.
GT_FUNCTION(0x08B11DD8u, Class_08CD7D60_destroy_and_free, Void, (Game &game, Ptr<Object_08B0CE24> object)) {
    {
        GT_FRAME(0x10u);
        object->method_table = methods_08CD7D60;
        put(game, object + 0xA0u, methods_08CD7E40);
        func_08B2B910(game, object + 0x280u);
        LightMutex_delete_mutex(game, object + 0x1E0u);
        LightMutex_delete_mutex(game, object + 0x1B8u);
        func_08B0CEB4(game, object + 0xA0u);
        destroy_base_object_and_members(game, pointer_cast<Object_08B11830>(object));
    }
    operator_delete(game, object);
}

// Copies the string of the object's (a0) virtual +0x9C result to the destination (a2) if it is shorter than the limit (a3);
// returns 1 if copied, else 0.
GT_FUNCTION(0x08B11EA0u, Class_08CD7D60_copy_string_if_fits, Word, (Game &game, Ptr<Object_08B0CE24> object, u32 a1, u32 destination, u32 limit)) {
    GT_FRAME(0x20u);
    u32 copied = 0u;
    const u32 holder = call_virtual(game, object, 0x9Cu, {object, a1}).v0;
    const u32 text = func_08B17A98(game, holder);
    if (gt_libc_strlen(game, text) < limit) {
        copied = 1u;
        libc_strcpy(game, destination, text);
    }
    func_08B17AA8(game, holder);
    return copied;
}

// Runs platform::preacc_049d3ece on the object (a0), then ends with 0x08B2EE2C on its member at +0x4D8.
GT_FUNCTION(0x08B120E0u, Class_08CD7D60_shut_down_and_unload_module, Word, (Game &game, Ptr<Object_08B0CE24> object)) {
    {
        GT_FRAME(0x10u);
        platform::preacc_049d3ece(game, {object});
    }
    return unload_module_2(game, address_of(object->module));
}

// Translates count (a2) bytes from source (a1) to destination (a0) through the byte table at 0x08C92BC0.
GT_FUNCTION(0x08B1222Cu, translate_bytes_by_table, Void, (Game &game, Ptr<u8> destination, Ptr<u8> source, u32 count)) {
    constexpr u32 table = pointer_cast<Object_08ACD404_1>(table_08C92BC0);
    for (u32 i = 0u; i != count; ++i) {
        const u32 translated = u8_at(game, table + source[i]);
        destination[i] = translated;
    }
}

// Reloads the state record at +0x10 of the holder (holder) for the object (a0): releases its handle (+0), advances its offset (+4)
// by the object's +0x254 if +0x10 is positive, and stores the new handle from 0x08B11F8C, marking +0x10 as -1.
GT_FUNCTION(0x08B1297Cu, reopen_file_at_next_offset, Void, (Game &game, Ptr<Object_08B0CE24> object, Ptr<Object_08B1297C_1> holder)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08B1297C_state> state = holder->state;
    const s32 old_handle = signed_of(state->handle);
    if (old_handle >= 0) close_handle_with_retry(game, static_cast<u32>(old_handle));
    const s32 advance = signed_of(state->f10);
    u32 offset = state->offset;
    if (advance > 0) {
        const u32 step = word(game, object + 0x254u);
        offset += step;
        state->offset = offset;
    }
    const u32 handle = open_file_at_offset(game, object, object + 0xACu, offset + state->current_offset);
    state->f10 = 0xFFFFFFFFu;
    state->handle = handle;
}

// Fills the 0x40-byte record (a0) from the status that platform::getstat reads for the name (a1), keeps a2 and a3 in it and seals
// it with a byte-swapped table hash of its first 0x3C bytes. Returns 1, or 0 if the read failed.
GT_FUNCTION(0x08B136A8u, build_sealed_status_record, Word, (Game &game, Ptr<Object_08B136A8> record, u32 name, u32 first_extra, u32 second_extra)) {
    GT_FRAME(0x100u);
    const u32 status = frame.at(0u);
    const u32 request = frame.at(0x58u);
    const u32 buffer = frame.at(0x64u);
    put(game, request, buffer);
    put(game, request + 4u, 0x80u);
    put(game, request + 8u, 0u);
    put8(game, buffer, 0u);
    const Ptr<Object_08B1262C> path = build_default_path(game, request);
    append_path_components(game, path, text_08CB4BD4);
    if (platform::getstat(game, word(game, request), status) < 0) {
        return 0u;
    }
    gt_libc_memset(game, pointer_cast<u8>(record), 0u, 0x40u);
    record->f20 = word(game, status + 8u);
    record->f0 = word(game, status + 0x10u);
    record->f4 = word(game, status + 0x14u);
    record->f24 = word(game, status + 0xCu);
    record->f8 = word(game, status + 0x18u);
    record->fC = word(game, status + 0x1Cu);
    record->f10 = word(game, status + 0x30u);
    record->f14 = word(game, status + 0x34u);
    record->f18 = word(game, status + 0x38u);
    record->f1C = word(game, status + 0x3Cu);
    record->first_extra = first_extra;
    record->f2C = second_extra;
    constexpr Ptr<u32> hash_table = table_crc_lookup;
    u32 hash = 0u;
    for (u32 i = 0u; i < 0x3Cu; ++i) hash = hash_table[u8_at(game, record + i) ^ (hash >> 24)] ^ (hash << 8);
    record->hash = __builtin_bswap32(hash);
    return 1u;
}

} // namespace gt::game
