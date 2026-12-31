// Structured rewrites of functions from 08AC12AC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CD6.hpp"
#include "gt/globals/08CFF.hpp"
#include "gt/types/08AC.hpp"
#include "gt/types/08C3.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/files.hpp"
#include "gt/platform/sound.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Calls 08AC1060 with a 16-byte block on the stack: the two words at source, then two zeroes.
GT_FUNCTION(0x08AC12ACu, forward_with_pair_in_low_half, Word, (Game &game, Ptr<Object_08AC0248_1> self, u32 first, u32 second, Ptr<Object_08AC12AC_3> source, u32 flag_argument)) {
    const u32 flags = flag_argument & 0xFFu;
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08AC0880_2, block, 0u);
    const u32 low = source->low;
    const u32 high = source->high;
    block.lower_second = high;
    block.lower_first = low;
    block.upper_first = 0u;
    block.upper_second = 0u;
    return func_08AC1060(game, self, first, second, &block, flags);
}

// Calls 08AC0F08 with a zeroed pair and a 16-byte block on the stack: a copy of the two words at source, then two zeroes.
GT_FUNCTION(0x08AC12E4u, submit_unpaired_with_leading_pair, Word, (Game &game, Ptr<Object_08AC0248_1> self, u32 first, Ptr<Object_08AC04B4_4> value, Ptr<Object_08AC12E4_3> source, u32 flag_argument)) {
    const u32 flags = flag_argument & 0xFFu;
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08AC0F08_3, zero_pair, 0u);
    GT_LOCAL(Object_08AC0880_2, block, 8u);
    const u32 low = source->low;
    const u32 high = source->f4;
    block.lower_first = low;
    block.lower_second = high;
    zero_pair.low = 0u;
    zero_pair.high = 0u;
    block.upper_first = 0u;
    block.upper_second = 0u;
    return submit_request(game, self, first, value, &zero_pair, &block, flags);
}

// Makes a 0x44-byte object from a1 and a control block for it (counts 1, vtable 0x08CD65D8), stores both as the pair at a0
// and returns a0.
GT_FUNCTION(0x08AC2168u, create_shared_object, Word, (Game &game, Ptr<Object_08AC2168> out, Ptr<Object_08AC1E18_1> source)) {
    GT_FRAME(0x10u);
    const Ptr<Object_0887D38C> object = static_cast<u32>(operator_new(game, 0x44u));
    Class_08CD6530_construct_2(game, object, source);
    out->f0 = object;
    const Ptr<Object_08C3C874> block = static_cast<u32>(operator_new(game, 0x10u));
    block->f4 = 1u;
    block->child = object;
    block->method_table = methods_08CD65D8;
    block->f8 = 1u;
    out->block = block;
    ignore_variadic_arguments(game, out + 4u, object, object, 1u);
    return out;
}

// Static teardown: runs the callback record at 0x08CFFCA8, then either finishes with 0x08AC2BAC on the object at 0x08CFFCA4
// or with virtual +0x58 of the object at 0x08CFFCA0.
GT_FUNCTION(0x08AC2BD8u, run_static_teardown, Void, (Game &game)) {
    {
        GT_FRAME(0x10u);
        const Ptr<Object_08AC2BD8_record> record = g_08CFFCA8;
        if (record != 0u) {
            const u32 callback = record->callback;
            if (callback != 0u) call_address(game, callback, {record->f4});
        }
    }
      // the upper half of the globals' address
    const u32 second = g_global_object_companion;
    if (second != 0u) {
        call_global_virtual_with_value(game, second);
        return;
    }
    const Ptr<Object_08AC2BD8_third> third = g_08CFFCA0;
    if (third == 0u) return;
    const Ptr<Object_08AC2BD8_table> table = third->method_table;
    call_address(game, table->callback, {third});
}

// When the holder (a0) has a second word, marks it (byte +8) and tail calls virtual +0x30 of its object with that word and 1.
GT_FUNCTION(0x08AC2F5Cu, mark_holder_and_call_object, Void, (Game &game, Ptr<Object_08AC2F5C> holder)) {
    const u32 field_4 = holder->f4;
    if (field_4 == 0u) return;
    const Ptr<Object_08AC2F5C_object> object = holder->f0;
    holder->is_marked = 1u;
    const Ptr<Object_08AC2F5C_table> table = object->method_table;
    call_address(game, table->callback, {object, field_4, 1u});
}

// When the holder (a0) has a second word, tail calls virtual +0x3C of its object with that word.
GT_FUNCTION(0x08AC2FB8u, set_handle_speed, Void, (Game &game, Ptr<Object_08AC2FB8> holder, float speed)) {
    const u32 field_4 = holder->f4;
    if (field_4 == 0u) return;
    const Ptr<Object_08AC2FB8_object> object = holder->f0;
    const Ptr<Object_08AC2FB8_table> table = object->f0;
    call_address(game, table->callback, {object, field_4}, {speed});
}

// Clears the record (a1), brings the source (a0) to position a2 and reads into the record with platform::dread. Returns 1 and
// advances the position at source+8 when something was read, else 0.
GT_FUNCTION(0x08AC35F0u, read_directory_entry_at, Word, (Game &game, Ptr<Object_08AC2D10> source, Ptr<Object_08AC35F0_1> record, s32 wanted)) {
    GT_FRAME(0x10u);
    record->f0 = 0u;
    record->f8 = 0u;
    record->fC = 0u;
    record->f58 = 0u;
    if (signed_of(source->stream) < 0 && open_directory(game, source) == 0u) {
        return 0u;
    }
    s32 position = signed_of(source->cursor);
    if (wanted < position) {
        if (open_directory(game, source) == 0u) {
            return 0u;
        }
        position = signed_of(source->cursor);
    }
    if (position < wanted &&
        skip_directory_entries(game, source, static_cast<u32>(wanted) - static_cast<u32>(position)) == 0u) {
        close_directory_handle(game, pointer_cast<Object_08AC2CDC>(source));
        return 0u;
    }
    const s32 status = platform::dread(game, source->stream, record);
    if (status < 0) {
        close_directory_handle(game, pointer_cast<Object_08AC2CDC>(source));
        return 0u;
    }
    if (status == 0) {
        return 0u;
    }
    source->cursor += 1u;
    return 1u;
}

// Under the object's mutex (+0x18C): when the flag at +0x1B4 is set, runs 0x08AC381C and returns what 0x08AC2DEC answers;
// otherwise returns -1.
GT_FUNCTION(0x08AC38ACu, get_open_directory_entry_count, Word, (Game &game, Ptr<Object_08AC2D10> object)) {
    const u32 mutex = object + 0x18Cu;
    GT_FRAME(0x10u);
    u32 result = 0xFFFFFFFFu;
    gt_libc_page_heap_heap_lock(game, mutex);
    if (object->is_open != 0u) {
        refresh_open_directory(game, object);
        result = get_directory_entry_count(game, object);
    }
    gt_libc_page_heap_heap_unlock(game, mutex);
    return result;
}

// For an id string (a1) shorter than 0x80: builds a name from it at object+0xCAC and returns 1 when 0x08AC3DDC accepts it.
GT_FUNCTION(0x08AC3FD4u, set_directory_from_id, Word, (Game &game, Ptr<Object_08AC3FD4> object, u32 id)) {
    const u32 name = object + 0xCACu;
    GT_FRAME(0x10u);
    u32 accepted = 0u;
    if (gt_libc_strlen(game, id) < 0x80u) {
        initialize_record_3(game, address_of(object->record));
        libc_strcpy(game, name, id);
        accepted = set_path_and_check_directory(game, address_of(object->directory), name) != 0u ? 1u : 0u;
    }
    return accepted;
}

// Creates the 8-byte singleton at 0x08CFFCB0 the first time and tail calls 0x08AC3308 on it; returns it when it is there.
GT_FUNCTION(0x08AC4398u, ensure_singleton_thread_started, Void, (Game &game)) {
    u32 singleton;
    {
        GT_FRAME(0x10u);
        const u32 existing = g_singleton_holder->f0;
        if (existing != 0u) return;
        singleton = static_cast<u32>(operator_new(game, 8u));
        create_static_instance(game, singleton);
        g_singleton_holder->f0 = singleton;
    }
    ensure_member_thread_started(game, singleton);
}

// Gets a buffer of count * 0x9A00 bytes (count from 0x08C1A1B8), hands it to 0x08B2B760 and finishes with platform::mp3_init_resource.
GT_FUNCTION(0x08AC45F4u, Class_08CD66B8_initialize_mp3_resources, Word, (Game &game)) {
    {
        GT_FRAME(0x10u);
        const u32 count = get_dynres_blob_second_value(game, pointer_cast<Object_08C1A1B8>(&g_mp3_config));
        const u32 size = count * 0x9A00u;
        const u32 buffer = allocate_aligned_with_retry(game, 0x80u, size);
        initialize_pool_2(game, pointer_cast<Object_08AD68C8>(&g_mp3_pool), buffer, size, 0x9A00u);
        step_module_load(game, &g_mp3_module_entry);
    }
    return platform::mp3_init_resource(game);
}

} // namespace gt::game
