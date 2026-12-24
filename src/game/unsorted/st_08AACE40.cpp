// Structured rewrites of functions from 08AACE40 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AACE40 {

using namespace gt::game::structured;

// Container filler (self = object, mode = a1 & 0xFF): mode 0 empties the record slots self[record.index] and the node at +0x80;
// any other mode creates a node per record of the table at 0x08CDF80C plus the constant 0x08CB3374 node, stores each in its
// slot / at +0x80 and inserts it into the map at +0x68 under its names. Returns nothing.
void func_08AACE40(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 kEmptyRep = 0x08D74FD0u;
    constexpr u32 kRecordTable = 0x08CDF80Cu;
    const u32 self = argument(ctx, 0);
    const u32 mode = argument(ctx, 1) & 0xFFu;
    GuestFrame frame(ctx, 0xB0u);

    // The libstdc++ string release: data points into a rep whose header sits at data-0xC; the shared empty rep is skipped,
    // otherwise 0x08B60804(data-4, -1) drops the count and 0x08B8542C(data-0xC, scratch) frees it at zero.
    auto release_string = [&](u32 data, u32 scratch) {
        if (data - 0xCu == kEmptyRep) return;
        if (s32(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) > 0) return;
        call(rt, ctx, 0x08B8542Cu, {data - 0xCu, scratch});
    };
    // The hash of the string at data (its length is the rep word at data-0xC).
    auto string_hash = [&](u32 data) {
        return call(rt, ctx, 0x08B29E88u, {0u, data, word(rt, data - 0xCu)});
    };
    // The inlined std::map insertion: look the key up (0x08C34770); when it is absent (end marker, or an ordering by hash and
    // string compare), copy the key into `copy` with its hash and a zero, let 0x08C34C58 make room, release the copy, then
    // store `value` at node+0x18.
    auto map_set = [&](u32 map, u32 end_marker, u32 key_slot, u32 copy_slot, u32 hash_slot, u32 release_scratch, u32 value) {
        const u32 found = call(rt, ctx, 0x08C34770u, {map, key_slot});
        bool insert = found == end_marker;
        if (!insert) {
            const u32 hash = word(rt, hash_slot);
            const u32 node_hash = word(rt, found + 0x14u);
            if (hash < node_hash) {
                insert = true;
            } else if (!(node_hash < hash)) {
                const u32 key_data = word(rt, key_slot);
                const u32 key_length = word(rt, key_data - 0xCu);
                const u32 node_key = word(rt, found + 0x10u);
                const u32 node_length = word(rt, node_key - 0xCu);
                put(rt, frame.at(0x2Cu), key_length);
                put(rt, frame.at(0x30u), node_length);
                const u32 shortest = key_length <= node_length ? key_length : node_length;
                const s32 compared = static_cast<s32>(call(rt, ctx, 0x08B36170u, {key_data, node_key, shortest}));
                const u32 order = compared != 0 ? static_cast<u32>(compared) : key_length - node_length;
                insert = static_cast<s32>(order) < 0;
            }
        }
        u32 node = found;
        if (insert) {
            call(rt, ctx, 0x08B88F44u, {copy_slot, key_slot});
            put(rt, copy_slot + 4u, word(rt, hash_slot));
            put(rt, copy_slot + 8u, 0u);
            node = call(rt, ctx, 0x08C34C58u, {map, found, copy_slot});
            release_string(word(rt, copy_slot), release_scratch);
        }
        put(rt, node + 0x18u, value);
    };

    if (mode == 0u) {
        const u32 holder = frame.at(0x10u);
        if (word(rt, kRecordTable + 4u) != 0u) {
            u32 record = kRecordTable;
            do {
                const u32 slot = self + word(rt, record) * 4u;
                call(rt, ctx, 0x08A69798u, {holder, 0u});
                call(rt, ctx, 0x08A6A23Cu, {slot, holder});
                call(rt, ctx, 0x08A69D68u, {holder});
                const u32 next = word(rt, record + 0x10u);
                record += 0xCu;
                if (next == 0u) break;
            } while (true);
        }
        call(rt, ctx, 0x08A69D3Cu, {word(rt, self + 0x80u)});
        return;
    }

    const u32 map = self + 0x68u;
    const u32 map_end = self + 0x6Cu;
    const u32 key = frame.at(0x3Cu);
    u32 name = word(rt, kRecordTable + 4u);
    if (name != 0u) {
        u32 record = kRecordTable;
        do {
            // The node under self[record.index]: {0, string name, index}.
            call(rt, ctx, 0x08B85EB8u, {frame.at(0x28u), name, frame.at(0xFu)});
            const u32 created = call(rt, ctx, 0x08A69520u, {0xCu});
            put(rt, created, 0u);
            call(rt, ctx, 0x08B88F44u, {created + 4u, frame.at(0x28u)});
            put(rt, created + 8u, word(rt, record));
            release_string(word(rt, frame.at(0x28u)), frame.at(0xAu));
            const u32 holder = frame.at(0x24u);
            call(rt, ctx, 0x08A69798u, {holder, created});
            call(rt, ctx, 0x08A6A23Cu, {self + word(rt, record) * 4u, holder});
            call(rt, ctx, 0x08A69D68u, {holder});

            // Map insertion keyed by the record's first text.
            call(rt, ctx, 0x08B85EB8u, {frame.at(0x20u), word(rt, record + 4u), frame.at(0xEu)});
            call(rt, ctx, 0x08B88F44u, {key, frame.at(0x20u)});
            put(rt, frame.at(0x40u), string_hash(word(rt, frame.at(0x20u))));
            release_string(word(rt, frame.at(0x20u)), frame.at(9u));
            map_set(map, map_end, key, frame.at(0x5Cu), frame.at(0x40u), frame.at(8u), created);
            release_string(word(rt, key), frame.at(7u));

            // Map insertion keyed by the record's second text.
            call(rt, ctx, 0x08B85EB8u, {frame.at(0x1Cu), word(rt, record + 8u), frame.at(0xDu)});
            call(rt, ctx, 0x08B88F44u, {key, frame.at(0x1Cu)});
            put(rt, frame.at(0x40u), string_hash(word(rt, frame.at(0x1Cu))));
            release_string(word(rt, frame.at(0x1Cu)), frame.at(6u));
            map_set(map, map_end, key, frame.at(0x50u), frame.at(0x40u), frame.at(5u), created);
            release_string(word(rt, key), frame.at(4u));

            name = word(rt, record + 0x10u);
            record += 0xCu;
        } while (name != 0u);
    }

    // The constant node at self+0x80 {0, 0x08CB3374, 0x1A}, inserted under the same text.
    call(rt, ctx, 0x08B85EB8u, {frame.at(0x18u), 0x08CB3374u, frame.at(0xCu)});
    const u32 extra = call(rt, ctx, 0x08A69520u, {0xCu});
    put(rt, extra, 0u);
    call(rt, ctx, 0x08B88F44u, {extra + 4u, frame.at(0x18u)});
    put(rt, extra + 8u, 0x1Au);
    put(rt, self + 0x80u, extra);
    release_string(word(rt, frame.at(0x18u)), frame.at(3u));
    call(rt, ctx, 0x08A69638u, {word(rt, self + 0x80u)});

    const u32 extra_key = frame.at(0x34u);
    call(rt, ctx, 0x08B85EB8u, {frame.at(0x14u), 0x08CB3374u, frame.at(0xBu)});
    call(rt, ctx, 0x08B88F44u, {extra_key, frame.at(0x14u)});
    put(rt, frame.at(0x38u), string_hash(word(rt, frame.at(0x14u))));
    release_string(word(rt, frame.at(0x14u)), frame.at(2u));
    map_set(map, map_end, extra_key, frame.at(0x44u), frame.at(0x38u), frame.at(1u), word(rt, self + 0x80u));
    release_string(word(rt, extra_key), frame.at(0u));
}

// Builds the chain `dest` (a0) from the source (a1): writes dest's header (0x08D74FD0 + 0xC), then when a temporary of the
// source is not null, takes the next element, recurses on it, adds it to dest (0x08B89054), releases it (0x08B60804 /
// 0x08B8542C unless its block is 0x08D74FD0), releases the temporary and adds the tail (0x08BEED1C); finally takes the last
// element (0x08AAE224), adds and releases it the same way. Returns dest.
void func_08AAECB0(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 kEmpty = 0x08D74FD0u;
    const u32 dest = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x40u);
    const u32 first_slot = frame.at(0x10u);
    const u32 tail_slot = frame.at(0x8u);
    const u32 element_slot = frame.at(0xCu);
    const u32 last_slot = frame.at(0x4u);

    // The shared-pointer release: the block sits at data-0xC; 0x08B60804(data-4, -1) drops the count and
    // 0x08B8542C(block, scratch) frees it at zero.
    auto release_element = [&](u32 data, u32 scratch) {
        const u32 block = data - 0xCu;
        if (block == kEmpty) return;
        if (s32(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) > 0) return;
        call(rt, ctx, 0x08B8542Cu, {block, scratch});
    };

    put(rt, dest, kEmpty + 0xCu);
    call(rt, ctx, 0x08AAE358u, {first_slot, source});
    const u32 first = word(rt, first_slot);
    call(rt, ctx, 0x08A5B9ECu, {first_slot});
    if (first != 0u) {
        call(rt, ctx, 0x08AAE358u, {tail_slot, source});
        const u32 tail = word(rt, tail_slot);
        if (tail == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB39A4u});
        call(rt, ctx, 0x08AAECB0u, {element_slot, tail});
        call(rt, ctx, 0x08B89054u, {dest, element_slot});
        release_element(word(rt, element_slot), frame.at(1u));
        call(rt, ctx, 0x08A5B9ECu, {tail_slot});
        call(rt, ctx, 0x08BEED1Cu, {dest, 0x08CB39C8u, 2u});
    }
    call(rt, ctx, 0x08AAE224u, {last_slot, source});
    call(rt, ctx, 0x08B89054u, {dest, last_slot});
    release_element(word(rt, last_slot), frame.at(0u));
    give(ctx, dest);
}

// Resets the object at self: writes vtable 0x08CD4A58 to *self; unless the sub-object at word(self+0x24) - 0xC is the
// 0x08D74FD0 singleton, drops the count at inner-4 (0x08B60804) and, if that returned <= 0, frees it (0x08B8542C(inner-0xC, sp)).
// Then calls 0x08B1E9F0(self+0x14) and 0x08A780B0(self); returns what 0x08A780B0 returns.
void func_08AB47A0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 inner = word(rt, self + 0x24u);
    const u32 sub = inner - 0xCu;
    put(rt, self, 0x08CD4A58u);
    if (sub != 0x08D74FD0u) {
        const s32 result = static_cast<s32>(call(rt, ctx, 0x08B60804u, {inner - 4u, 0xFFFFFFFFu}));
        if (result <= 0) call(rt, ctx, 0x08B8542Cu, {sub, frame.at(0u)});
    }
    call(rt, ctx, 0x08B1E9F0u, {self + 0x14u});
    call(rt, ctx, 0x08A780B0u, {self});
}

// Initialiser for the object at self: formats 0x08CB3E70 into a text, passes it to the object's virtual +0x108, releases the
// text, stores a fresh handle at +0x38 (retaining it, releasing the old one), then registers two callbacks (0x08B87108).
// Returns what the last 0x08B87108 call returns.
void func_08AB4EE8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 text = frame.at(4u);
    call(rt, ctx, 0x08B85EB8u, {text, 0x08CB3E70u, frame.at(1u)});
    const u32 vtable = word(rt, self);
    const u32 method = word(rt, vtable + 0x108u);
    call_pointer(rt, ctx, method, {self, text});
    const u32 data = word(rt, text);
    if (data - 0xCu != 0x08D74FD0u && static_cast<s32>(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0) {
        call(rt, ctx, 0x08B8542Cu, {data - 0xCu, frame.at(0u)});
    }
    const u32 handle = call(rt, ctx, 0x08A76A94u);
    if (handle != 0u) call(rt, ctx, 0x08A5BA08u, {handle});
    const u32 old = word(rt, self + 0x38u);
    if (old != 0u) call(rt, ctx, 0x08A5B930u, {old});
    put(rt, self + 0x38u, handle);
    call(rt, ctx, 0x08B87108u, {self, 0x08CB3E78u, 0x08AB4E18u});
    call(rt, ctx, 0x08B87108u, {self, 0x08CB3E80u, 0x08AB4CECu});
}

// object: if object and *object are set, calls the virtual slot +0x18 of *object with it and returns that call's result;
// returns 0 when either is null.
void func_08ABBAE0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    if (object == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 inner = word(rt, object);
    if (inner == 0u) {
        give(ctx, 0u);
        return;
    }
    call_virtual(rt, ctx, inner, 0x18u, {inner});
}

} // namespace st_08AACE40
} // namespace gt::game

GT_DECOMP(0x08AACE40u, gt::game::st_08AACE40::func_08AACE40, gt::ReturnKind::Void);
GT_DECOMP(0x08AAECB0u, gt::game::st_08AACE40::func_08AAECB0, gt::ReturnKind::Word);
GT_DECOMP(0x08AB47A0u, gt::game::st_08AACE40::func_08AB47A0, gt::ReturnKind::Word);
GT_DECOMP(0x08AB4EE8u, gt::game::st_08AACE40::func_08AB4EE8, gt::ReturnKind::Word);
GT_DECOMP(0x08ABBAE0u, gt::game::st_08AACE40::func_08ABBAE0, gt::ReturnKind::Word);
