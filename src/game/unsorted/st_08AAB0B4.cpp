// Structured rewrites of functions from 08AAB0B4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CB3.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08CFF.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08AA.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AAB0B4 {

using namespace gt::game::structured;

} // namespace st_08AAB0B4
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08AAB0B4;

// Forwards to 0x08AABB18 with (1, 0xFFFF).
GT_FUNCTION(0x08AABB68u, stUShort_enlist_at_start, Word, (Game &game)) {
    return stUShort_enlist_class(game, 1u, 0xFFFFu);
}

// Calls 0x08AABE14 on the object held in the global at 0x08CFF834.
GT_FUNCTION(0x08AABEF4u, stUShort_fill_class, Word, (Game &game)) {
    return stUShort_register_members(game, g_st_ushort_class_handle);
}

// Forwards to 0x08AABFE0 with (1, 0xFFFF).
GT_FUNCTION(0x08AAC030u, stUByte_enlist_at_start, Word, (Game &game)) {
    return stUByte_enlist_class(game, 1u, 0xFFFFu);
}

// Calls 0x08AAC2DC on the object held in the global at 0x08CFF850.
GT_FUNCTION(0x08AAC3BCu, stUByte_fill_class, Word, (Game &game)) {
    return stUByte_register_members(game, g_st_ubyte_class_handle);
}

// Forwards to 0x08AAC4A8 with (1, 0xFFFF).
GT_FUNCTION(0x08AAC4F8u, stBool_enlist_at_start, Word, (Game &game)) {
    return stBool_enlist_class(game, 1u, 0xFFFFu);
}

// Calls 0x08AAC7A8 on the object held in the global at 0x08CFF86C.
GT_FUNCTION(0x08AAC888u, stBool_fill_class, Word, (Game &game)) {
    return stBool_register_members(game, g_st_bool_class_handle);
}

// Address of word slot `index` of the 26 at `slots`, or of the spare slot when out of range.
GT_FUNCTION(0x08AAC938u, get_slot_or_spare, Word, (Game &, u32 slots, u32 index)) {
    return index < 0x1Au ? slots + index * 4u : (&g_empty_symbol).address;
}

// Evicts `key` from the 2048-entry cache at `table` (16 bytes: key, check = key+0x14, owner, holder) when the entry still
// matches key, check and *owner: clears it, resets the owner field and assigns a fresh holder.
GT_FUNCTION(0x08AAD700u, evict_cache_entry, Void, (Game &game, u32 table, Ptr<Object_08AAD700_1> key, Ptr<Object_08AAD700_2> object)) {
    GT_FRAME(0x20u);
    if (key == 0u) return;
    const u32 owner = object->owner;
    const u32 offset = ((static_cast<u32>(signed_of(key) >> 3) ^ (owner >> 4)) & 0x7FFu) * 16u;
    const Ptr<Object_08AAD700_entry> entry = table + offset;
    if (key != entry->key) return;
    const u32 check = key->check;
    const u32 stored_check = entry->check;
    if (stored_check != check) return;
    const u32 stored_owner = entry->owner;
    if (owner != stored_owner) return;
    const u32 holder = entry + 0xCu;
    GT_LOCAL(u32, fresh, 0u);
    entry->key = 0u;
    entry->check = 0u;
    assign_reference_2(game, address_of(entry->owner), pointer_cast<Object_08A6A23C_1>(&g_empty_symbol));
    func_08A5D414(game, &fresh, &g_empty_holder);
    if (holder != address_of(fresh)) gt_core_holder_reset(game, holder, fresh);
    gt_core_holder_destroy(game, &fresh);
}

} // namespace gt::game
