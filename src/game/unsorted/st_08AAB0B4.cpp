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

namespace {

// Drops one reference to the string whose characters are at `data` (header 12 bytes before; the empty one is never freed).
static void release_string_822(Runtime &rt, AllegrexContext &ctx, u32 data, u32 allocator) {
    const u32 header = data - 0xCu;
    if (header == &g_empty_string_sentinel) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {header, allocator});
}

// True when the string at `key` sorts before the string at +0x10 of the map node (shorter length first, then the lengths).
static bool key_before_node_822(Runtime &rt, AllegrexContext &ctx, u32 key, u32 node) {
    const u32 mine = word(rt, key);
    const u32 length = word(rt, mine - 0xCu);
    const u32 theirs = word(rt, node + 0x10u);
    const u32 their_length = word(rt, theirs - 0xCu);
    const u32 shorter = their_length < length ? their_length : length;
    const u32 compared = call(rt, ctx, guest::memcmp, {mine, theirs, shorter});
    return signed_of(compared != 0u ? compared : length - their_length) < 0;
}

// Builds the map key {string, crc32 of it} at `key` from the C text, through the temporary string at `temporary`.
static void make_key_822(Runtime &rt, AllegrexContext &ctx, u32 key, u32 temporary, u32 text, u32 build_allocator,
                         u32 free_allocator) {
    call(rt, ctx, 0x08B85EB8u, {temporary, text, build_allocator});
    call(rt, ctx, 0x08B88F44u, {key, temporary});
    const u32 data = word(rt, temporary);
    put(rt, key + 4u, call(rt, ctx, guest::crc32, {0u, data, word(rt, data - 0xCu)}));
    release_string_822(rt, ctx, word(rt, temporary), free_allocator);
}

// The node of the hashed-string map for `key`, inserted with a zero value when missing (map::operator[]).
static u32 map_node_822(Runtime &rt, AllegrexContext &ctx, u32 map, u32 end, u32 key, u32 entry, u32 free_allocator) {
    const u32 found = call(rt, ctx, 0x08C34770u, {map, key});
    if (found != end) {
        const u32 hash = word(rt, key + 4u);
        const u32 found_hash = word(rt, found + 0x14u);
        if (hash >= found_hash && (found_hash < hash || !key_before_node_822(rt, ctx, key, found))) return found;
    }
    call(rt, ctx, 0x08B88F44u, {entry, key});
    put(rt, entry + 4u, word(rt, key + 4u));
    put(rt, entry + 8u, 0u);
    const u32 node = call(rt, ctx, 0x08C34C58u, {map, found, entry});
    release_string_822(rt, ctx, word(rt, entry), free_allocator);
    return node;
}

// The stream held at +4 of the record reader, passed through the release-build null check.
static u32 reader_stream_822(Runtime &rt, AllegrexContext &ctx, u32 self) {
    const u32 stream = word(rt, self + 4u);
    if (stream == 0u) call(rt, ctx, guest::null_object_check, {text_08CB30B0});
    return stream;
}

} // namespace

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
