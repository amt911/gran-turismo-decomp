// Structured rewrites of functions from 08AE6920 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08D40.hpp"
#include "gt/globals/08D41.hpp"
#include "gt/types/08AE.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/threads.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AE6920 {

using namespace gt::game::structured;

} // namespace st_08AE6920
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08AE6920;

// a0 = object: walks the chain from object+0x1C while the link's word +8 is not negative; each node is ORed with the
// object's flags (+0xC, mask 0x160) and its halfword +0x5C takes the object's +0x10 halfword +0x70.
GT_FUNCTION(0x08AE91CCu, merge_voice_group_flags, Void, (Game &game, Ptr<Object_08AE8FAC> object)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08AE8EAC> link = object->head;
    u32 flag = signed_of(link->f8) < 0 ? 1u : 0u;
    Ptr<Object_08AE8EAC> node = flag == 0u ? link : nullptr;
    Ptr<Object_08AE8EAC> cursor = node;
    while (node != 0u) {
        const u32 bits = update_voices_and_collect_flags(game, node);
        object->flags |= (bits & 0x160u);
        const Ptr<Object_08AE91CC_source> source = object->source;
        const s32 merged = s16_at(game, source + 0x70u) | s16_at(game, node + 0x5Cu);
        cursor = node->next;
        put16(game, node + 0x5Cu, static_cast<u32>(merged));
        flag = signed_of(cursor->f8) < 0 ? 1u : 0u;
        if (flag != 0u) cursor = 0u;
        node = cursor;
    }
}

// index = record index: returns the signed byte at record+4 (record = table[index], 56 bytes each).
GT_FUNCTION(0x08AE9EB8u, get_record_signed_byte, Word, (Game &game, u32 index)) {
    const Ptr<Object_08AE9EB8_record> record = g_level_record_table + index * 56u;
    return static_cast<u32>(record->signed_byte);
}

// index = record index: returns the 64-bit field at record+0x28 (record = table[index], 56 bytes each).
GT_FUNCTION(0x08AE9ED8u, get_record_long_value, DoubleWord, (Game &game, u32 index)) {
    const Ptr<Object_08AE9ED8_record> record = g_level_record_table + index * 56u;
    return pair(record->f28, record->f2C);
}

// When the global at 0x08D41AC4 is set: 0x08AD85C8 on the word at its +4, then clear the global and its +4 and +8 words.
GT_FUNCTION(0x08AEA0A4u, release_global_buffer, Void, (Game &game)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08AEA0A4_slot> slot = &g_global_buffer_slot;
    const u32 value = slot->f0;
    if (value != 0u) {
        call_hook_if_non_null(game, slot->hook);
        slot->f0 = 0u;
        slot->f8 = 0u;
        slot->hook = 0u;
    }
}

// Calls platform::signal_semaphore(word at 0x08D41ADC, 1).
GT_FUNCTION(0x08AEB798u, signal_global_semaphore, Word, (Game &game)) {
    GT_FRAME(0x10u);
    return platform::signal_semaphore(game, g_global_semaphore, 1);
}

// Calls platform::unlock_lw_mutex(0x08D41AE0, 1).
GT_FUNCTION(0x08AEB7E4u, unlock_global_mutex, Word, (Game &game)) {
    GT_FRAME(0x10u);
    return platform::unlock_lw_mutex(game, data_global_mutex, 1);
}

// For a non-null self whose first word is non-negative, platform::delete_semaphore runs on that word; then 0x08AD85C8 runs on self.
GT_FUNCTION(0x08AEB8C8u, release_semaphore_block, Void, (Game &game, Ptr<Object_08AEB8C8> self)) {
    GT_FRAME(0x10u);
    if (self != 0u) {
        const u32 value = self->f0;
        if (signed_of(self->f0) >= 0) platform::delete_semaphore(game, value);
        call_hook_if_non_null(game, self);
    }
}

} // namespace gt::game

