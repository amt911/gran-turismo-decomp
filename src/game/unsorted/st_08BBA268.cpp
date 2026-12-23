// Structured rewrites of functions from 08BBA268 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BBA268 {

using namespace gt::game::structured;

namespace {

// Drops one reference to the string whose characters start at `text` (the rep is 0xC bytes before, its count 4 before).
// The shared empty rep is left alone; a count answered as <= 0 frees the rep with `free_rep`(rep, scratch).
static void release_string_434(Runtime &rt, AllegrexContext &ctx, u32 text, u32 empty_rep, u32 free_rep, u32 scratch) {
    const u32 rep = text - 0xCu;
    if (rep == empty_rep) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, free_rep, {rep, scratch});
}

// Destroys the next node of the link member at self+8 (virtual slot 0, given the member's first word) and clears the
// link, then leaves the base vtable 0x08CBF518 in the object.
static void unlink_next_434(Runtime &rt, AllegrexContext &ctx, u32 self, u32 vtable) {
    put(rt, self, vtable);
    const u32 next = word(rt, self + 0xCu);
    if (next != 0u) {
        call_virtual(rt, ctx, next, 0u, {next, word(rt, self + 8u)});
        put(rt, self + 0xCu, 0u);
        put(rt, self + 8u, 0u);
    }
    put(rt, self, 0x08CBF518u);
    give(ctx, 0x08CBF518u);
}

// Tears down the members at +0x10 and +4 (each emptied by its own routine, then its buffer freed) and sets the base
// vtable 0x08CC4040. `scratch` is two bytes of the caller's frame.
static void destroy_members_434(Runtime &rt, AllegrexContext &ctx, u32 self, u32 scratch) {
    const u32 list_begin = word(rt, self + 0x10u);
    const u32 list_end = word(rt, self + 0x14u);
    put(rt, self, 0x08CC40C0u);
    give(ctx, 0x08CC40C0u);
    call(rt, ctx, 0x08BBB838u, {list_begin, list_end, scratch + 1u});
    const u32 buffer_10 = word(rt, self + 0x10u);
    give(ctx, buffer_10);
    if (buffer_10 != 0u) call(rt, ctx, guest::free, {buffer_10});
    call(rt, ctx, 0x08BBBA34u, {word(rt, self + 4u), word(rt, self + 8u), scratch});
    const u32 buffer_4 = word(rt, self + 4u);
    give(ctx, buffer_4);
    if (buffer_4 != 0u) call(rt, ctx, guest::free, {buffer_4});
    put(rt, self, 0x08CC4040u);
    give(ctx, 0x08CC4040u);
}

} // namespace

// Constructs `object`: allocates an 8-byte item, initialises it, attaches it through 0x08BB992C and sets the flag at
// +8. Returns the object.
void func_08BBA268(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 item = call(rt, ctx, 0x08B62344u, {8u});
    call(rt, ctx, 0x08BBA1DCu, {item});
    put(rt, item + 4u, 0u);
    put(rt, object, 0u);
    put(rt, object + 4u, 0u);
    put8(rt, object + 8u, 0u);
    call(rt, ctx, 0x08BB992Cu, {object, item, 0u});
    put8(rt, object + 8u, 1u);
    give(ctx, object);
}

// Destructor of a node with vtable 0x08CC3F38: destroys the next node of its link, then continues in 0x08B64654(self).
void func_08BBA5F0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        unlink_next_434(rt, ctx, self, 0x08CC3F38u);
    }
    tail_call(ctx, 0x08B64654u, {self});
}

// Destructor of a node with vtable 0x08CC3F08: destroys the next node of its link, then continues in 0x08B64654(self).
void func_08BBB070(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        unlink_next_434(rt, ctx, self, 0x08CC3F08u);
    }
    tail_call(ctx, 0x08B64654u, {self});
}

// Destructor of the object `self` without freeing it: releases its two members and leaves the base vtable.
void func_08BBBD1C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    destroy_members_434(rt, ctx, self, frame.at(0u));
}

// Deleting destructor of the object `self`: releases its two members, then passes it to 0x08B64654.
void func_08BBBD9C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    destroy_members_434(rt, ctx, self, frame.at(0u));
    call(rt, ctx, 0x08B64654u, {self});
}

// Pops the front node of `list` (head +0, tail +4, count +8). `pair` holds {that node, the node before it or 0}.
// Returns the node after the popped one and the node before it.
void func_08BBD1B8(Runtime &rt, AllegrexContext &ctx) {
    const u32 list = argument(ctx, 0);
    const u32 pair = argument(ctx, 1);
    const u32 node = word(rt, pair);
    const u32 count = word(rt, list + 8u);
    const u32 previous = word(rt, pair + 4u);
    const u32 next = word(rt, node != 0u ? node + 4u : 0u);
    GuestFrame frame(ctx, 0x10u);
    put(rt, list + 8u, count - 1u);
    if (previous != 0u) {
        put(rt, previous + 4u, next);
        if (next == 0u) put(rt, list + 4u, previous);
    } else {
        put(rt, list, next);
        if (next == 0u) put(rt, list + 4u, 0u);
    }
    give_pair(ctx, next, previous);
}

// Drops one reference of `object` (second argument; count at +4, string at +0). When the count reaches -1 the string
// is released (empty rep 0x08D77498) and the object goes to 0x08B64654.
void func_08BBD8CC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const u32 references = word(rt, object + 4u) - 1u;
    put(rt, object + 4u, references);
    if (references != 0xFFFFFFFFu) {
        give(ctx, references);
        return;
    }
    const u32 text = word(rt, object);
    give(ctx, 0x08D77498u);
    release_string_434(rt, ctx, text, 0x08D77498u, 0x08C74884u, frame.at(0u));
    call(rt, ctx, 0x08B64654u, {object});
}

// Drops one reference of `object` (second argument; count at +4, string at +0). When the count reaches -1 the string
// is released (empty rep 0x08D75298) and the object goes to 0x08B64654.
void func_08BBEB68(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const u32 references = word(rt, object + 4u) - 1u;
    put(rt, object + 4u, references);
    if (references != 0xFFFFFFFFu) {
        give(ctx, references);
        return;
    }
    const u32 text = word(rt, object);
    give(ctx, 0x08D75298u);
    release_string_434(rt, ctx, text, 0x08D75298u, 0x08B93554u, frame.at(0u));
    call(rt, ctx, 0x08B64654u, {object});
}

// Copies the 16-byte records [begin, end) to `out` (0x08B9432C, then the words +0xC, +4, +8); a null destination is
// skipped but still counted. Returns the end of the destination.
void func_08BBEC68(Runtime &rt, AllegrexContext &ctx) {
    const u32 begin = argument(ctx, 0);
    const u32 end = argument(ctx, 1);
    u32 out = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    for (u32 source = begin; source != end; source += 0x10u, out += 0x10u) {
        if (out == 0u) continue;
        call(rt, ctx, 0x08B9432Cu, {out, source});
        const u32 field_c = word(rt, source + 0xCu);
        const u32 field_4 = word(rt, source + 4u);
        const u32 field_8 = word(rt, source + 8u);
        put(rt, out + 0xCu, field_c);
        put(rt, out + 4u, field_4);
        put(rt, out + 8u, field_8);
    }
    give(ctx, out);
}

// Destroys the 20-byte elements [first, last): the list at +4/+8 is emptied, its buffer freed, and the string at +0
// released.
void func_08BBF734(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0);
    const u32 last = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    for (u32 element = first; element != last; element += 0x14u) {
        call(rt, ctx, 0x08BBEBE4u, {word(rt, element + 4u), word(rt, element + 8u), frame.at(1u)});
        const u32 buffer = word(rt, element + 4u);
        give(ctx, buffer);
        if (buffer != 0u) call(rt, ctx, guest::free, {buffer});
        const u32 text = word(rt, element);
        give(ctx, text);
        release_string_434(rt, ctx, text, 0x08D75298u, 0x08B93554u, frame.at(0u));
    }
}

// Fills `count` 20-byte elements from `source`: 0x08B9432C on the element, a fresh copy of the source's 16-byte
// records at +4 (begin), +8 (end), +0xC (capacity end), and the word at +0x10.
void func_08BBF8CC(Runtime &rt, AllegrexContext &ctx) {
    u32 element = argument(ctx, 0);
    const u32 count = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    for (u32 index = 0u; index != count; ++index, element += 0x14u) {
        if (element == 0u) continue;
        call(rt, ctx, 0x08B9432Cu, {element, source});
        const u32 source_end = word(rt, source + 8u);
        const u32 source_begin = word(rt, source + 4u);
        put(rt, element + 8u, 0u);
        const s32 records = signed_of(source_end - source_begin) >> 4;
        put(rt, element + 4u, 0u);
        put(rt, element + 0xCu, 0u);
        u32 bytes = 0u;
        u32 buffer = 0u;
        if (records != 0) {
            bytes = static_cast<u32>(records) << 4;
            buffer = call(rt, ctx, guest::malloc, {bytes});
        }
        put(rt, element + 8u, buffer);
        put(rt, element + 4u, buffer);
        put(rt, element + 0xCu, buffer + bytes);
        const u32 copied_end =
            call(rt, ctx, 0x08BBEC68u, {word(rt, source + 4u), word(rt, source + 8u), buffer, frame.at(0u)});
        put(rt, element + 8u, copied_end);
        const u32 field_10 = word(rt, source + 0x10u);
        put(rt, element + 0x10u, field_10);
        give(ctx, field_10);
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
        release_string_434(rt, ctx, word(rt, value), empty_rep, 0x08B93554u, frame.at(0u));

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
            const u32 uses = word(rt, control + 4u);
            if (uses != 0u) put(rt, control + 4u, uses + 1u);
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

} // namespace st_08BBA268
} // namespace gt::game

GT_DECOMP(0x08BBA268u, gt::game::st_08BBA268::func_08BBA268, gt::ReturnKind::Word);
GT_DECOMP(0x08BBA5F0u, gt::game::st_08BBA268::func_08BBA5F0, gt::ReturnKind::Word);
GT_DECOMP(0x08BBB070u, gt::game::st_08BBA268::func_08BBB070, gt::ReturnKind::Word);
GT_DECOMP(0x08BBBD1Cu, gt::game::st_08BBA268::func_08BBBD1C, gt::ReturnKind::Word);
GT_DECOMP(0x08BBBD9Cu, gt::game::st_08BBA268::func_08BBBD9C, gt::ReturnKind::Word);
GT_DECOMP(0x08BBD1B8u, gt::game::st_08BBA268::func_08BBD1B8, gt::ReturnKind::DoubleWord);
GT_DECOMP(0x08BBD8CCu, gt::game::st_08BBA268::func_08BBD8CC, gt::ReturnKind::Word);
GT_DECOMP(0x08BBEB68u, gt::game::st_08BBA268::func_08BBEB68, gt::ReturnKind::Word);
GT_DECOMP(0x08BBEC68u, gt::game::st_08BBA268::func_08BBEC68, gt::ReturnKind::Word);
GT_DECOMP(0x08BBF734u, gt::game::st_08BBA268::func_08BBF734, gt::ReturnKind::Word);
GT_DECOMP(0x08BBF8CCu, gt::game::st_08BBA268::func_08BBF8CC, gt::ReturnKind::Word);
GT_DECOMP(0x08BC17C8u, gt::game::st_08BBA268::func_08BC17C8, gt::ReturnKind::Word);
