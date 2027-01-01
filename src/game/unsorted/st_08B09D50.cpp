// Structured rewrites of functions from 08B09D50 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CD7.hpp"
#include "gt/globals/08CE0.hpp"
#include "gt/globals/08D47.hpp"
#include "gt/types/08B2.hpp"
#include "gt/types/089F.hpp"
#include "gt/types/08B0.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// (self, value): under the mutex 0x08D473C0, if the record at word(self)+0xD4 has byte +0x29 set and 0x08B096DC(record, value)
// passes, 0x08B09264(record) runs and bytes +0x28 / +0x29 are cleared; returns 1 then, 0 otherwise.
GT_FUNCTION(0x08B09D50u, clear_record_if_matching, Word, (Game &game, Ptr<Object_08B09D50> self, Ptr<Object_08838DA8_1> value)) {
    constexpr u32 kMutex = &g_record_mutex;
    u32 result = 0u;
    {
        GT_FRAME(0x10u);
        gt_libc_page_heap_heap_lock(game, kMutex);
        const Ptr<Object_08B09D50_record> record = address_of(self->f0->fD4);
        if (record->f29 != 0u && is_equal_to_3(game, pointer_cast<Object_08838DA8_1>(record), value) != 0u) {
            clear_ten_words(game, pointer_cast<Object_088D4768_1>(record));
            record->f28 = 0u;
            record->f29 = 0u;
            result = 1u;
        }
        gt_libc_page_heap_heap_unlock(game, kMutex);
    }
    return result;
}

// (self, value): with value != 0, under the mutex 0x08D473C0, if the record at word(self)+0xD4 has byte +0x29 set and
// 0x08B09530(record) returns value, clears byte +0x28 and answers 1; otherwise answers 0.
GT_FUNCTION(0x08B09DE4u, clear_flag_if_value_matches, Void, (Game &game, Ptr<Object_08B09DE4> self, u32 value)) {
    constexpr u32 kMutex = &g_record_mutex;
    if (value != 0u) {
        GT_FRAME(0x10u);
        gt_libc_page_heap_heap_lock(game, kMutex);
        const Ptr<Object_08B09DE4_record> record = address_of(self->owner->fD4);
        if (record->f29 != 0u && func_08B09530(game, address_of(record->f0)) == value) {
            record->f28 = 0u;
        }
        gt_libc_page_heap_heap_unlock(game, kMutex);
    }
}

// (self): under the mutex at self+0x48, packs the bytes of the 16-slot ring at self+8 from the index at +4 up to the index
// at +0 into a word (first byte lowest) and returns it.
GT_FUNCTION(0x08B0A13Cu, pack_ring_bytes, Word, (Game &game, Ptr<Object_08B0A13C> self)) {
    const u32 mutex = self + 0x48u;
    u32 packed = 0u;
    {
        GT_FRAME(0x10u);
        gt_libc_page_heap_heap_lock(game, mutex);
        const u32 end = self->f0;
        for (u32 index = self->f4; index != end; index = (index + 1u) & 0xFu)
            packed = packed << 8 | u32(self->f8[index].f0);
        gt_libc_page_heap_heap_unlock(game, mutex);
    }
    return packed;
}

// (self, a1, key): resolves the key (word at 0x08CE0A24 when key is 0) through 0x08B0A458(self, key); 1 for key 1, and
// for key 5 a record from self's fields is handed to the resolved object's virtual +0x10, whose non-zero answer gives 1.
GT_FUNCTION(0x08B0A52Cu, check_keyed_object_record, Word, (Game &game, Ptr<Object_08B0980C> resolver, Ptr<Object_08B0A52C_1> self, u32 key_argument)) {
    const u32 key = key_argument != 0u ? key_argument : g_default_parameter;
    u32 answer = 0u;
    {
        GT_FRAME(0x30u);
        const Ptr<Object_08B08450> object = get_object_for_kind(game, resolver, key);
        if (object != 0u) {
            if (key == 1u) {
                answer = 1u;
            } else if (key == 5u) {
                const u32 flag = (self->f7C ^ 1u) < 1u ? 1u : 0u;
                const u32 half = self->f70;
                const u32 field = self->f78;
                const u32 byte = self->f56;
                put(game, frame.at(0x00u), 0u);
                put(game, frame.at(0x10u), 0u);
                put16(game, frame.at(0x02u), half);
                put(game, frame.at(0x0Cu), field);
                put8(game, frame.at(0x10u), flag);
                put8(game, frame.at(0x11u), byte);
                put(game, frame.at(0x04u), 0u);
                put(game, frame.at(0x08u), 0u);
                put(game, frame.at(0x14u), 0u);
                put16(game, frame.at(0x00u), 0u);
                const u32 result = call_virtual(game, object, 0x10u, {object, frame.at(0u), field, byte}).v0;
                answer = result != 0u ? 1u : 0u;
            }
        }
    }
    return answer;
}

// (self, mode): under the mutex 0x08D473E8, calls the virtuals of the object at word(word(self)+0x110): +0x14 for mode 2,
// and for mode 5 +0x18 then +0x14 when the first answered 5; unlocks.
GT_FUNCTION(0x08B0A79Cu, finalize_communicator, Word, (Game &game, Ptr<Object_08B0A79C> self, u32 mode_argument)) {
    constexpr u32 kMutex = &g_session_mutex;
    {
        GT_FRAME(0x10u);
        gt_libc_page_heap_heap_lock(game, kMutex);
        const u32 mode = mode_argument == 0u ? g_default_parameter : mode_argument;
        const u32 object = self->f0->f110;
        if (object != 0u) {
            if (mode == 2u) {
                call_virtual(game, object, 0x14u, {object});
            } else if (mode == 5u) {
                if (call_virtual(game, object, 0x18u, {object}).v0 == mode)
                    call_virtual(game, object, 0x14u, {object});
            }
        }
    }
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, kMutex));
}

// (which, 0xFFFF): which 1 initialises the structures 0x08D473E8 / 0x08D473C0 / 0x08D4734C and tail-calls 0x08C4C598;
// which 0 sets up 0x08D47414, runs 0x08B28DC4 on 0x08D47394 / 0x08D473C0 and tail-calls it on 0x08D473E8; else v0 = 1 or 0xFFFF.
GT_FUNCTION(0x08B0AC14u, init_or_destroy_light_mutex_group, Word, (Game &game, u32 which, u32 tag)) {
    if (which == 1u) {
        if (tag != 0xFFFFu) return 0xFFFFu;
        {
            GT_FRAME(0x10u);
            LightMutex_create(game, &g_session_mutex);
            LightMutex_create(game, &g_record_mutex);
            func_08B09738(game, &g_ring_buffer);
        }
        return Class_08CD7B10_construct(game, pointer_cast<u32>(&g_global_list));
    } else if (which == 0u) {
        if (tag != 0xFFFFu) return 0xFFFFu;
        {
            GT_FRAME(0x10u);
            g_global_list->method_table = methods_08CD7B10;
            destroy_class_base_with_light_mutex(game, &g_global_list);
            LightMutex_delete_mutex(game, data_light_mutex);
            LightMutex_delete_mutex(game, &g_record_mutex);
        }
        return LightMutex_delete_mutex(game, &g_session_mutex);
    }
    return 1u;
}

// (object, key): searches the table at word(object+4) (big-endian count at +0xC, 16-byte entries from +0x20 with a big-endian
// id at +4 and value at +8) and returns the value of the first entry whose id is key, else 0.
GT_FUNCTION(0x08B0B294u, find_value_by_id, Word, (Game &game, Ptr<Object_08B0B294> self, u32 key)) {
    const Ptr<Object_08B0B1F8> table = self->table;
    if (table == 0u) {
        return 0u;
    }
    const s32 count = static_cast<s32>(__builtin_bswap32(table->header[3u]));
    Ptr<Object_08B0B1D8> entry = address_of(table->entry);
    for (s32 index = 0; index < count; ++index, ++entry) {
        if (__builtin_bswap32(entry->key) == key) {
            return __builtin_bswap32(entry->size);
        }
    }
    return 0u;
}

// (self, key, out): binary-searches the table at self (big-endian count at +0xC, 16-byte entries from +0x20) with the
// comparator 0x08B0B870; for a found entry stores its big-endian value at +8 into *out when out is non-null and returns
// its big-endian id at +4, else 0.
GT_FUNCTION(0x08B0B2E0u, search_entry_by_key, Word, (Game &game, Ptr<Object_08B0B2E0> self, u32 key, Ptr<u32> out)) {
    Ptr<Object_0880D054_2> result = 0u;
    {
        GT_FRAME(0x10u);
        const u32 count = __builtin_bswap32(self->count);
        const Ptr<Object_08B0B2E0_record> record = gt_libc_bsearch(game, key, self + 0x20u, count, 0x10u, 0x08B0B870u);
        if (record != 0u) {
            if (out != 0u) *out = __builtin_bswap32(record->f8);
            result = __builtin_bswap32(record->f4);
        }
    }
    return result;
}

// (self, key, ok, size): record = 0x08B0B34C(self, key, size); if found and 0x08B0B104(record) is non-zero, allocates the
// negated unaligned word at record+4 bytes, builds the result in a frame object through 0x08B26B74 / 0x08B24DB4, sets
// *ok = 1 and *size, returns the block; if found and rejected sets *ok = 0 and returns the record; returns 0 when no record.
GT_FUNCTION(0x08B0B36Cu, load_entry_data_by_key, Word, (Game &game, u32 self, u32 key, Ptr<u8> okay, Ptr<Object_089F0B04_3> size)) {
    Ptr<Object_0880D054_2> result = 0u;
    {
        GT_FRAME(0x1850u);
        GT_LOCAL(Object_08B24DA4, local_0, 0u);
        const Ptr<Object_0880D054_2> record = lookup_member_entry_by_key(game, self, key, address_of(size->size));
        result = record;
        if (record != 0u) {
            if (has_magic_number(game, record) == 0u) {
                *okay = 0u;
            } else {
                const u32 length = 0u - unaligned_word(game, record + 4u);
                const Ptr<Object_0880D054_2> block = static_cast<u32>(gt_libc_memalign(game, 0x10u, length));
                Class_08CD9648_construct_3(game, &local_0, block, record, 1u);
                Class_08CD9648_destroy(game, &local_0);
                *okay = 1u;
                if (size != 0u) size->size = length;
                result = block;
            }
        }
    }
    return result;
}

} // namespace gt::game
