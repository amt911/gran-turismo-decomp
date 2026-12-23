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

// Loads a versioned record (self, out): below 13 name/number pairs into the map at +8, 13 one number, 14 and up a string
// vector at +0x38 read from a position elsewhere in the stream. Then 0x08AA9B68(self, out) and 0x08AA97D4(self).
void func_08AAB0B4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 out = argument(ctx, 1);
    GuestFrame frame(ctx, 0x60u);
    u32 stream = reader_stream_822(rt, ctx, self);
    const u32 version = call(rt, ctx, 0x08A71C1Cu, {stream});
    put(rt, self + 0x44u, version);
    if (version < 0xDu) {
        u32 count;
        if (version < 0xCu) {
            give(ctx, 1u);
            call(rt, ctx, 0x08AA9D84u, {self});
            count = word(rt, self + 0x44u);
        } else {
            give(ctx, 0u);
            call(rt, ctx, 0x08AAA2C0u, {self});
            stream = reader_stream_822(rt, ctx, self);
            count = call(rt, ctx, 0x08A71C1Cu, {stream});
        }
        if (count != 0u) {
            const u32 map = self + 8u;
            const u32 end = self + 0xCu;
            const u32 key = frame.at(0xCu);
            const u32 pair = frame.at(0x18u);
            give(ctx, end);
            for (u32 i = 0u; i != count; ++i) {
                stream = word(rt, self + 4u);
                if (stream == 0u) call(rt, ctx, guest::null_object_check, {0x08CB30B0u, 0u});
                call(rt, ctx, 0x08C33360u, {key, stream});
                stream = reader_stream_822(rt, ctx, self);
                const u32 number = call(rt, ctx, 0x08A71C1Cu, {stream});
                const u32 found = call(rt, ctx, 0x08C316C8u, {map, key});
                if (found == end) {
                    const u32 value = call(rt, ctx, 0x08B62344u, {0xCu});
                    put(rt, value + 8u, number);
                    put(rt, value + 4u, 0u);
                    put(rt, value, 0x08CD5368u);
                    const u32 position = call(rt, ctx, 0x08C31D6Cu, {map, key});
                    u32 entry = position;
                    if (position == found || key_before_node_822(rt, ctx, key, position)) {
                        call(rt, ctx, 0x08B88F44u, {pair, key});
                        put(rt, pair + 4u, 0u);
                        entry = call(rt, ctx, 0x08C335FCu, {map, position, pair});
                        const u32 data = word(rt, pair);
                        give(ctx, 0x08D74FD0u);
                        release_string_822(rt, ctx, data, frame.at(3u));
                    }
                    put(rt, entry + 0x14u, value);
                }
                const u32 data = word(rt, key);
                give(ctx, 0x08D74FD0u);
                release_string_822(rt, ctx, data, frame.at(2u));
            }
        }
    } else if (version < 0xEu) {
        give(ctx, 1u);
        call(rt, ctx, 0x08AAA2C0u, {self});
        stream = reader_stream_822(rt, ctx, self);
        call(rt, ctx, 0x08A71C1Cu, {stream});
    } else {
        give(ctx, 0u);
        call(rt, ctx, 0x08AAA2C0u, {self});
        stream = reader_stream_822(rt, ctx, self);
        const u32 target = call(rt, ctx, 0x08C31354u, {stream});
        stream = reader_stream_822(rt, ctx, self);
        const u32 saved = call_virtual(rt, ctx, stream, 0x118u, {stream});
        stream = reader_stream_822(rt, ctx, self);
        call_virtual(rt, ctx, stream, 0x114u, {stream, target});
        stream = reader_stream_822(rt, ctx, self);
        const u32 count = call(rt, ctx, 0x08A71C1Cu, {stream});
        const u32 vector = self + 0x38u;
        const u32 finish = word(rt, vector + 4u);
        const u32 begin = word(rt, self + 0x38u);
        const u32 size = static_cast<u32>(signed_of(finish - begin) >> 2);
        const u32 fill = frame.at(4u);
        put(rt, fill, 0x08D74FDCu);
        give(ctx, 0x08D74FDCu);
        if (count < size) {
            call(rt, ctx, 0x08C311E0u, {vector, begin + count * 4u, word(rt, self + 0x3Cu), begin});
        } else {
            call(rt, ctx, 0x08C30F28u, {vector, word(rt, self + 0x3Cu), count - size, fill});
        }
        release_string_822(rt, ctx, word(rt, fill), frame.at(1u));
        const u32 text = frame.at(8u);
        for (u32 i = 0u; i != count; ++i) {
            const u32 first = word(rt, self + 0x38u);
            stream = word(rt, self + 4u);
            const u32 slot = first + i * 4u;
            give(ctx, i * 4u);
            if (stream == 0u) call(rt, ctx, guest::null_object_check, {0x08CB30B0u});
            call(rt, ctx, 0x08C33360u, {text, stream});
            call(rt, ctx, 0x08B855E0u, {slot, text});
            release_string_822(rt, ctx, word(rt, text), frame.at(0u));
        }
        stream = reader_stream_822(rt, ctx, self);
        call_virtual(rt, ctx, stream, 0x114u, {stream, saved});
    }
    call(rt, ctx, 0x08AA9B68u, {self, out});
    call(rt, ctx, 0x08AA97D4u, {self});
}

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

// (self, mode): mode 0 empties the slots self[record.index] and the node at +0x80; otherwise creates a node per record of
// the table at 0x08CDF80C, stores it in its slot and in the map at +0x68 under both of the record's names.
void func_08AACE40(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 mode = argument(ctx, 1) & 0xFFu;
    GuestFrame frame(ctx, 0xB0u);
    u32 record = 0x08CDF80Cu;  // {index, name, other name}, 12 bytes each, ended by a null name

    if (mode == 0u) {
        if (word(rt, record + 4u) != 0u) {
            const u32 holder = frame.at(0x10u);
            u32 next;
            do {
                const u32 index = word(rt, record);
                call(rt, ctx, 0x08A69798u, {holder, 0u});
                call(rt, ctx, 0x08A6A23Cu, {self + index * 4u, holder});
                call(rt, ctx, 0x08A69D68u, {holder});
                next = word(rt, record + 0x10u);
                record += 0xCu;
            } while (next != 0u);
        }
        call(rt, ctx, 0x08A69D3Cu, {word(rt, self + 0x80u)});
        return;
    }

    const u32 map = self + 0x68u;
    const u32 map_end = self + 0x6Cu;
    const u32 key = frame.at(0x3Cu);
    u32 name = word(rt, record + 4u);
    while (name != 0u) {
        call(rt, ctx, 0x08B85EB8u, {frame.at(0x28u), name, frame.at(0xFu)});
        const u32 created = call(rt, ctx, 0x08A69520u, {0xCu});
        const u32 index = word(rt, record);
        put(rt, created, 0u);
        call(rt, ctx, 0x08B88F44u, {created + 4u, frame.at(0x28u)});
        put(rt, created + 8u, index);
        release_string_822(rt, ctx, word(rt, frame.at(0x28u)), frame.at(0xAu));
        const u32 holder = frame.at(0x24u);
        const u32 slot_index = word(rt, record);
        call(rt, ctx, 0x08A69798u, {holder, created});
        call(rt, ctx, 0x08A6A23Cu, {self + slot_index * 4u, holder});
        call(rt, ctx, 0x08A69D68u, {holder});

        make_key_822(rt, ctx, key, frame.at(0x20u), word(rt, record + 4u), frame.at(0xEu), frame.at(9u));
        const u32 first_node = map_node_822(rt, ctx, map, map_end, key, frame.at(0x5Cu), frame.at(8u));
        put(rt, first_node + 0x18u, created);
        release_string_822(rt, ctx, word(rt, key), frame.at(7u));

        make_key_822(rt, ctx, key, frame.at(0x1Cu), word(rt, record + 8u), frame.at(0xDu), frame.at(6u));
        const u32 second_node = map_node_822(rt, ctx, map, map_end, key, frame.at(0x50u), frame.at(5u));
        put(rt, second_node + 0x18u, created);
        release_string_822(rt, ctx, word(rt, key), frame.at(4u));

        name = word(rt, record + 0x10u);
        record += 0xCu;
    }

    // The fixed extra node, index 0x1A.
    call(rt, ctx, 0x08B85EB8u, {frame.at(0x18u), 0x08CB3374u, frame.at(0xCu)});
    const u32 extra = call(rt, ctx, 0x08A69520u, {0xCu});
    put(rt, extra, 0u);
    call(rt, ctx, 0x08B88F44u, {extra + 4u, frame.at(0x18u)});
    put(rt, extra + 8u, 0x1Au);
    const u32 extra_name = word(rt, frame.at(0x18u));
    put(rt, self + 0x80u, extra);
    release_string_822(rt, ctx, extra_name, frame.at(3u));
    call(rt, ctx, 0x08A69638u, {word(rt, self + 0x80u)});

    const u32 extra_key = frame.at(0x34u);
    make_key_822(rt, ctx, extra_key, frame.at(0x14u), 0x08CB3374u, frame.at(0xBu), frame.at(2u));
    const u32 extra_node = map_node_822(rt, ctx, map, map_end, extra_key, frame.at(0x44u), frame.at(1u));
    put(rt, extra_node + 0x18u, word(rt, self + 0x80u));
    release_string_822(rt, ctx, word(rt, extra_key), frame.at(0u));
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

GT_DECOMP(0x08AAB0B4u, gt::game::st_08AAB0B4::func_08AAB0B4, gt::ReturnKind::Word);
GT_DECOMP(0x08AABB68u, gt::game::st_08AAB0B4::func_08AABB68, gt::ReturnKind::Word);
GT_DECOMP(0x08AABEF4u, gt::game::st_08AAB0B4::func_08AABEF4, gt::ReturnKind::Word);
GT_DECOMP(0x08AAC030u, gt::game::st_08AAB0B4::func_08AAC030, gt::ReturnKind::Word);
GT_DECOMP(0x08AAC3BCu, gt::game::st_08AAB0B4::func_08AAC3BC, gt::ReturnKind::Word);
GT_DECOMP(0x08AAC4F8u, gt::game::st_08AAB0B4::func_08AAC4F8, gt::ReturnKind::Word);
GT_DECOMP(0x08AAC888u, gt::game::st_08AAB0B4::func_08AAC888, gt::ReturnKind::Word);
GT_DECOMP(0x08AAC938u, gt::game::st_08AAB0B4::func_08AAC938, gt::ReturnKind::Word);
GT_DECOMP(0x08AACE40u, gt::game::st_08AAB0B4::func_08AACE40, gt::ReturnKind::Void);
GT_DECOMP(0x08AAD700u, gt::game::st_08AAB0B4::func_08AAD700, gt::ReturnKind::Word);
