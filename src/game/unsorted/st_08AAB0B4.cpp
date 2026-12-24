// Structured rewrites of functions from 08AAB0B4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AAB0B4 {

using namespace gt::game::structured;

namespace {

// Drops one reference to the string whose characters are at `data` (header 12 bytes before; the empty one is never freed).
static void release_string_822(Runtime &rt, AllegrexContext &ctx, u32 data, u32 allocator) {
    const u32 header = data - 0xCu;
    if (header == 0x08D74FD0u) return;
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
    if (stream == 0u) call(rt, ctx, guest::null_object_check, {0x08CB30B0u});
    return stream;
}

} // namespace

// Forwards to 0x08AABB18 with (1, 0xFFFF).
void func_08AABB68(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08AABB18u, {1u, 0xFFFFu});
}

// Calls 0x08AABE14 on the object held in the global at 0x08CFF834.
void func_08AABEF4(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08D00000u);
    tail_call(ctx, 0x08AABE14u, {word(rt, 0x08CFF834u)});
}

// Forwards to 0x08AABFE0 with (1, 0xFFFF).
void func_08AAC030(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08AABFE0u, {1u, 0xFFFFu});
}

// Calls 0x08AAC2DC on the object held in the global at 0x08CFF850.
void func_08AAC3BC(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08D00000u);
    tail_call(ctx, 0x08AAC2DCu, {word(rt, 0x08CFF850u)});
}

// Forwards to 0x08AAC4A8 with (1, 0xFFFF).
void func_08AAC4F8(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08AAC4A8u, {1u, 0xFFFFu});
}

// Calls 0x08AAC7A8 on the object held in the global at 0x08CFF86C.
void func_08AAC888(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08D00000u);
    tail_call(ctx, 0x08AAC7A8u, {word(rt, 0x08CFF86Cu)});
}

// Address of word slot `index` of the 26 at `slots`, or of the spare slot when out of range.
void func_08AAC938(Runtime &rt, AllegrexContext &ctx) {
    const u32 slots = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    give(ctx, index < 0x1Au ? slots + index * 4u : 0x08CF6FDCu);
}

// Evicts `key` from the 2048-entry cache at `table` (16 bytes: key, check = key+0x14, owner, holder) when the entry still
// matches key, check and *owner: clears it, resets the owner field and assigns a fresh holder.
void func_08AAD700(Runtime &rt, AllegrexContext &ctx) {
    const u32 table = argument(ctx, 0);
    const u32 key = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    if (key == 0u) return;
    const u32 owner = word(rt, argument(ctx, 2));
    const u32 offset = ((static_cast<u32>(signed_of(key) >> 3) ^ (owner >> 4)) & 0x7FFu) * 16u;
    const u32 entry = table + offset;
    give(ctx, offset);
    if (key != word(rt, entry)) return;
    const u32 check = word(rt, key + 0x14u);
    const u32 stored_check = word(rt, entry + 4u);
    give(ctx, stored_check);
    if (stored_check != check) return;
    const u32 stored_owner = word(rt, entry + 8u);
    give(ctx, stored_owner);
    if (owner != stored_owner) return;
    const u32 holder = entry + 0xCu;
    const u32 fresh = frame.at(0u);
    put(rt, entry, 0u);
    put(rt, entry + 4u, 0u);
    call(rt, ctx, 0x08A6A23Cu, {entry + 8u, 0x08CF6FDCu});
    call(rt, ctx, 0x08A5D414u, {fresh, 0x08CF6ED8u});
    if (holder != fresh) call(rt, ctx, guest::holder_reset, {holder, word(rt, fresh)});
    call(rt, ctx, guest::holder_destroy, {fresh});
}

} // namespace st_08AAB0B4
} // namespace gt::game

GT_DECOMP(0x08AABB68u, gt::game::st_08AAB0B4::func_08AABB68, gt::ReturnKind::Word);
GT_DECOMP(0x08AABEF4u, gt::game::st_08AAB0B4::func_08AABEF4, gt::ReturnKind::Word);
GT_DECOMP(0x08AAC030u, gt::game::st_08AAB0B4::func_08AAC030, gt::ReturnKind::Word);
GT_DECOMP(0x08AAC3BCu, gt::game::st_08AAB0B4::func_08AAC3BC, gt::ReturnKind::Word);
GT_DECOMP(0x08AAC4F8u, gt::game::st_08AAB0B4::func_08AAC4F8, gt::ReturnKind::Word);
GT_DECOMP(0x08AAC888u, gt::game::st_08AAB0B4::func_08AAC888, gt::ReturnKind::Word);
GT_DECOMP(0x08AAC938u, gt::game::st_08AAB0B4::func_08AAC938, gt::ReturnKind::Word);
GT_DECOMP(0x08AAD700u, gt::game::st_08AAB0B4::func_08AAD700, gt::ReturnKind::Word);
