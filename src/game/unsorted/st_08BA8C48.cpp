// Structured rewrites of functions from 08BA8C48 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BA8C48 {

using namespace gt::game::structured;

namespace {

// Drops one reference to the string whose characters start at `text` (the rep is 0xC bytes before, its count 4 before).
// The shared empty rep is left alone; a count answered as <= 0 frees the rep with `free_rep`(rep, scratch).
static void release_string_r419(Runtime &rt, AllegrexContext &ctx, u32 text, u32 empty_rep, u32 free_rep, u32 scratch) {
    const u32 rep = text - 0xCu;
    if (rep == empty_rep) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, free_rep, {rep, scratch});
}

// Moves a run of bytes with one inline byte store or a memcpy call (0x08B79A88).
static void move_bytes_r419(Runtime &rt, AllegrexContext &ctx, u32 to, u32 from, u32 bytes) {
    if (bytes == 1u) put8(rt, to, u8_at(rt, from));
    else call(rt, ctx, 0x08B79A88u, {to, from, bytes});
}

} // namespace

// Destroys the object at a0: 0x08CC1918 vtable, clears the records before +0x4C down to +0x28 through 08BA76B8 and frees
// each held pointer with guest::free, releases the node at +0x1C, calls 08B8E5D8(+8, +0xC, sp), frees +8, then sets the
// 0x08CBF518 vtable and returns it in v0.
void func_08BA8C48(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    put(rt, self, 0x08CC1918u);
    u32 node = self + 0x4Cu;
    const u32 begin = self + 0x28u;
    while (node != begin) {
        node -= 0xCu;
        call(rt, ctx, 0x08BA76B8u, {word(rt, node), word(rt, node + 4u), frame.at(1u)});
        const u32 held = word(rt, node);
        give(ctx, held);
        if (held != 0u) call(rt, ctx, guest::free, {held});
    }
    const u32 element = word(rt, self + 0x1Cu);
    put(rt, self, 0x08CC18E0u);
    if (element != 0u) release_block(rt, ctx, element);
    call(rt, ctx, 0x08B8E5D8u, {word(rt, self + 8u), word(rt, self + 0xCu), frame.at(0u)});
    const u32 member = word(rt, self + 8u);
    give(ctx, member);
    if (member != 0u) call(rt, ctx, guest::free, {member});
    put(rt, self, 0x08CBF518u);
    give(ctx, 0x08CBF518u);
}

// Copies records of 0xAC bytes from source up to the end at self+4 into destination, calls 08BAAD78 with the end cursor and
// self+4, lowers self+4 by the aligned moved byte count, and returns the original destination (a1).
void func_08BAAD9C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 destination = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    const s32 records = static_cast<s32>((static_cast<s32>(word(rt, self + 4u)) - static_cast<s32>(source)) >> 2) * 0x2FA0BE83;
    u32 to = destination;
    u32 from = source;
    for (s32 i = 0; i < records; ++i) {
        for (u32 k = 0u; k < 0xA0u; k += 4u) put(rt, to + k, word(rt, from + k));
        put(rt, to + 0xA0u, word(rt, from + 0xA0u));
        put(rt, to + 0xA8u, word(rt, from + 0xA8u));
        from += 0xACu;
        to += 0xACu;
    }
    call(rt, ctx, 0x08BAAD78u, {to, word(rt, self + 4u), frame.at(0u)});
    put(rt, self + 4u, word(rt, self + 4u) - ((source - destination) & ~3u));
    give(ctx, destination);
}

// Replaces count bytes at position in the buffer *self with the bytes at source. Reports out-of-range cases through
// 0x08B5AEDC / 0x08B5ADDC(0x08CA09E0); tail-calls 0x08B94540(self, position, 0, source, count) when the source is outside
// the buffer or it is shared, else reallocates with 0x08B943A0(self, position, 0, count) and moves the bytes
// (memcpy, or a single byte inline). Returns self.
void func_08BAFD74(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 position = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    const u32 count = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    const u32 data = word(rt, self);
    const u32 length = word(rt, data - 0xCu);
    if (length < position) call(rt, ctx, 0x08B5AEDCu, {0x08CA09E0u});
    if (0x3FFFFFFCu - length < count) call(rt, ctx, 0x08B5ADDCu, {0x08CA09E0u});
    if (source < data || data + length < source || signed_of(word(rt, data - 4u)) > 0) {
        tail_call(ctx, 0x08B94540u, {self, position, 0u, source, count});
        return;
    }
    const u32 distance = source - data;
    call(rt, ctx, 0x08B943A0u, {self, position, 0u, count});
    const u32 new_data = word(rt, self);
    const u32 new_source = new_data + distance;
    const u32 end = new_source + count;
    const u32 destination = new_data + position;
    if (destination >= end) {
        move_bytes_r419(rt, ctx, destination, new_source, count);
    } else if (new_source >= destination) {
        move_bytes_r419(rt, ctx, destination, end, count);
    } else {
        const u32 offset = destination - new_source;
        move_bytes_r419(rt, ctx, destination, new_source, offset);
        move_bytes_r419(rt, ctx, destination + offset, destination + count, count - offset);
    }
    give(ctx, self);
}

// Allocates a 0x14-byte holder (0x08B62344) with vtable 0x08CC3D88 and the four words of source, swaps it into *slot and
// destroys the old holder through its virtual at +4 (tail call). Returns the new holder when the old one was null.
void func_08BB9B04(Runtime &rt, AllegrexContext &ctx) {
    const u32 slot = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 object = call(rt, ctx, 0x08B62344u, {0x14u});
        put(rt, object, 0x08CC3D88u);
        put(rt, object + 4u, word(rt, source));
        put(rt, object + 8u, word(rt, source + 4u));
        put(rt, object + 0xCu, word(rt, source + 8u));
        put(rt, object + 0x10u, word(rt, source + 0xCu));
        const u32 old = word(rt, slot);
        put(rt, slot, object);
        if (old == 0u) {
            give(ctx, object);
            return;
        }
        tail_call(ctx, word(rt, word(rt, old) + 4u), {old});
    }
}

// Locked lookup of the string `key` in the circular list at +0x98 of *holder: result = {flag byte, object, control
// block} with a new reference; a missing key gets a node inserted and flagged. Returns `result`.
void func_08BC17C8(Runtime &rt, AllegrexContext &ctx) {
    const u32 result = argument(ctx, 0);
    const u32 holder = argument(ctx, 1);
    const u32 key = argument(ctx, 2);
    GuestFrame frame(ctx, 0x80u);
    const u32 owner = word(rt, holder);
    if (owner == 0u) {
        put8(rt, result, 1u);
        put(rt, result + 4u, 0u);
        put(rt, result + 8u, 0u);
        give(ctx, result);
        return;
    }
    call(rt, ctx, 0x08B34888u, {owner + 0x6Cu});
    const u32 table = word(rt, holder);
    const u32 sentinel = table + 0x98u;
    u32 node = word(rt, table + 0x98u);
    if (node != sentinel) {
        const u32 key_text = word(rt, key);
        do {
            const u32 node_length = word(rt, word(rt, node + 8u) - 0xCu);
            const u32 key_length = word(rt, key_text - 0xCu);
            put(rt, frame.at(4u), node_length);
            put(rt, frame.at(8u), key_length);
            const u32 shorter = key_length < node_length ? key_length : node_length;
            const u32 order = call(rt, ctx, guest::memcmp, {word(rt, node + 8u), key_text, shorter});
            if (order == 0u && node_length == key_length) break;
            node = word(rt, node);
        } while (node != sentinel);
    }

    if (node == sentinel) {
        constexpr u32 empty_rep = 0x08D75298u;
        // The value to insert: {string, shared object, control block, flag, list head, tail, count}.
        const u32 value = frame.at(0x1Cu);
        put(rt, value, empty_rep + 0xCu);
        put(rt, value + 4u, 0u);
        put(rt, value + 8u, 0u);
        put8(rt, value + 0xCu, 0u);
        put(rt, value + 0x10u, 0u);
        put(rt, value + 0x14u, 0u);
        put(rt, value + 0x18u, 0u);
        const u32 inserted = call(rt, ctx, 0x08BBE958u, {sentinel, sentinel, value});

        // The temporary's list is popped node by node, each destroyed through its virtual slot 4.
        const u32 list = frame.at(0x2Cu);
        const u32 pair = frame.at(0xCu);
        u32 entry = word(rt, list);
        u32 previous = 0u;
        while (entry != 0u) {
            const u32 next = word(rt, entry + 4u);
            put(rt, pair, entry);
            put(rt, pair + 4u, previous);
            call(rt, ctx, 0x08BBD1B8u, {list, pair});
            call_virtual(rt, ctx, entry, 4u, {entry});
            previous = entry;
            entry = next;
        }
        const u32 control = word(rt, value + 8u);
        if (control != 0u && count_down(rt, ctx, control + 8u)) call_virtual(rt, ctx, control, 0xCu, {control});
        release_string_r419(rt, ctx, word(rt, value), empty_rep, 0x08B93554u, frame.at(0u));

        const u32 name = inserted + 8u;
        call(rt, ctx, 0x08B957D8u, {name, key});
        put8(rt, name + 0xCu, 1u);
        put8(rt, result, 1u);
        put(rt, result + 4u, 0u);
        put(rt, result + 8u, 0u);
    } else if (u8_at(rt, node + 0x14u) != 0u) {
        put8(rt, result, 0u);
        put(rt, result + 4u, 0u);
        put(rt, result + 8u, 0u);
    } else {
        const u32 control = word(rt, node + 0x10u);
        u32 shared = 0u;
        u32 object = 0u;
        if (control != 0u && word(rt, control + 4u) != 0u) {
            shared = control;
            retain_block(rt, ctx, shared);
            object = word(rt, node + 0xCu);
        }
        put(rt, result + 4u, object);
        put8(rt, result, 0u);
        put(rt, result + 8u, shared);
        // A second copy of the pointer is made and dies at once.
        retain_block(rt, ctx, shared);
        release_block(rt, ctx, shared);
    }
    call(rt, ctx, 0x08BBCFA0u, {holder});
    give(ctx, result);
}

} // namespace st_08BA8C48
} // namespace gt::game

GT_DECOMP(0x08BA8C48u, gt::game::st_08BA8C48::func_08BA8C48, gt::ReturnKind::Word);
GT_DECOMP(0x08BAAD9Cu, gt::game::st_08BA8C48::func_08BAAD9C, gt::ReturnKind::Word);
GT_DECOMP(0x08BAFD74u, gt::game::st_08BA8C48::func_08BAFD74, gt::ReturnKind::Word);
GT_DECOMP(0x08BB9B04u, gt::game::st_08BA8C48::func_08BB9B04, gt::ReturnKind::Word);
GT_DECOMP(0x08BC17C8u, gt::game::st_08BA8C48::func_08BC17C8, gt::ReturnKind::Word);
