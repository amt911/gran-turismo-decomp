// Structured rewrites of functions from 08B2EA88 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08D69.hpp"
#include "gt/types/08B2.hpp"
#include "gt/types/08B3.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/network.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B2EA88 {

using namespace gt::game::structured;

} // namespace st_08B2EA88
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08B2EA88;

// Tail call of 0x08B2EA38 with (0, 0xFFFF).
GT_FUNCTION(0x08B2EA88u, func_08B2EA88, Void, (Game &game)) {
    run_static_init_destroy(game, 0u, 0xFFFFu);
}

// Tail call of 0x08B2ECF0 with (1, 0xFFFF).
GT_FUNCTION(0x08B2ED60u, func_08B2ED60, Word, (Game &game)) {
    return init_static_module_entries(game, 1u, 0xFFFFu);
}

// Tail call of 0x08B2F120 with (1, 0xFFFF).
GT_FUNCTION(0x08B2F164u, func_08B2F164, Void, (Game &game)) {
    func_08B2F120(game, 1u, 0xFFFFu);
}

// Tail call of 0x08B2F120 with (0, 0xFFFF).
GT_FUNCTION(0x08B2F170u, func_08B2F170, Void, (Game &game)) {
    func_08B2F120(game, 0u, 0xFFFFu);
}

// Sets the two words at object + 0x9638 and + 0x963C to -1.
GT_FUNCTION(0x08B2F44Cu, reset_matching_key, Word, (Game &game, Ptr<Object_08B2F44C> self)) {
    const Ptr<Object_08B2F44C_base> base = address_of(self->f10000);
    put(game, base - 0x69C8u, 0xFFFFFFFFu);
    put(game, base - 0x69C4u, 0xFFFFFFFFu);
    return 0x10000u;
}

// Clears every one of the 15 entries (0x98 bytes each, from object + 0x9C0) whose first two words match the 6-byte key
// at the second argument, under the lock at object + 0x8FC.
GT_FUNCTION(0x08B2F5D0u, remove_member_by_address, Void, (Game &game, Ptr<Object_08B2F44C> object, Ptr<Object_08B2F5D0_1> source)) {
    const u32 lock = object + 0x8FCu;
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 key = unaligned_word(game, source);
    const u32 key_byte5 = source->last_key_byte;
    const u32 key_byte4 = source->key_byte;
    put(game, frame.at(4u), 0u);
    local_0 = key;
    put8(game, frame.at(4u), key_byte4);
    put8(game, frame.at(5u), key_byte5);
    gt_libc_page_heap_heap_lock(game, lock);
    u32 entry = object + 0x9C0u;
    for (u32 index = 0u; index < 15u; ++index, entry += 0x98u) {
        if (word(game, entry) == local_0 && word(game, entry + 4u) == word(game, frame.at(4u))) {
            gt_libc_memset(game, entry, 0u, 0x98u);
        }
    }
    gt_libc_page_heap_heap_unlock(game, lock);
}

// When the arguments are (1, 0xFFFF), calls 0x08B2F17C(0x1800, 1) and keeps the result at 0x08D69164.
GT_FUNCTION(0x08B2F808u, allocate_static_block, Word, (Game &game, u32 kind, u32 priority)) {
    u32 result = 0u;
    GT_FRAME(0x10u);
    if (kind != 1u) return 1u;
    if (priority != 0xFFFFu) return 0xFFFFu;
    g_adhoc_matching_block->block = (result = allocate_memory_block(game, 0x1800u, 1u));
    return result;
}

// Tail call of 0x08B2F808 with (1, 0xFFFF).
GT_FUNCTION(0x08B2F848u, func_08B2F848, Word, (Game &game)) {
    return allocate_static_block(game, 1u, 0xFFFFu);
}

// Address of entry `index` (0x1A8 bytes each, from table + 0xB0) when 0x08B2F5AC(table, index) accepts it, else 0.
GT_FUNCTION(0x08B2F854u, get_entry_by_index_2, Word, (Game &game, Ptr<Object_08B2F44C> table, u32 index)) {
    GT_FRAME(0x10u);
    u32 entry = 0u;
    if (is_index_in_range(game, table, index) != 0u) entry = table + index * 0x1A8u + 0xB0u;
    return entry;
}

// 1 when the id at object + 0xC is not negative and sceNetAdhocMatchingSelectTarget (platform::net_adhoc_matching_select_target) with it and the three arguments is not
// negative either, else 0.
GT_FUNCTION(0x08B2FE44u, select_matching_target, Word, (Game &game, Ptr<Object_08B2F44C> self, u32 target, u32 option_bytes, u32 option)) {
    GT_FRAME(0x10u);
    const u32 id = self->matching_id;
    bool valid = false;
    if (signed_of(id) >= 0) valid = platform::net_adhoc_matching_select_target(game, id, target, option_bytes, option) >= 0;
    return valid ? 1u : 0u;
}

// When 0x08B319FC(object) is 3, makes sure the word at +0x18 is filled (0x08B318E4(0x2C00)) and answers whether it is
// above zero; in any other state answers 1.
GT_FUNCTION(0x08B31A64u, Class_08CDA730_ensure_adhoc_stack_allocated, Word, (Game &game, Ptr<Object_08B31950> object)) {
    GT_FRAME(0x10u);
    u32 answer = 1u;
    if (get_adhoc_state(game) == 3u) {
        u32 value = object->adhoc_stack.block;
        if (value == 0u) {
            value = allocate_memory_block_2(game, 0x2C00u);
            object->adhoc_stack.block = value;
        }
        answer = signed_of(value) > 0 ? 1u : 0u;
    }
    return answer;
}

} // namespace gt::game

