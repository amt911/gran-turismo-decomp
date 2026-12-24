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
GT_DECOMP(0x08BC17C8u, gt::game::st_08BA8C48::func_08BC17C8, gt::ReturnKind::Word);
