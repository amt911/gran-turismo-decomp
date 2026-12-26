// Structured rewrites of functions from 08BA8C48 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/functions/08BC.hpp"
#include "gt/game/typed.hpp"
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

} // namespace st_08BA8C48
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08BA8C48;

// Locked lookup of the string `key` in the circular list at +0x98 of *holder: result = {flag byte, object, control
// block} with a new reference; a missing key gets a node inserted and flagged. Returns `result`.
GT_FUNCTION(0x08BC17C8u, func_08BC17C8, Void, (Game &game, u32 result, u32 holder, u32 key)) {
    Frame frame(game, 0x80u);
    const u32 owner = word(game, holder);
    if (owner == 0u) {
        put8(game, result, 1u);
        put(game, result + 4u, 0u);
        put(game, result + 8u, 0u);
        return;
    }
    func_08B34888(game, owner + 0x6Cu);
    const u32 table = word(game, holder);
    const u32 sentinel = table + 0x98u;
    u32 node = word(game, table + 0x98u);
    if (node != sentinel) {
        const u32 key_text = word(game, key);
        do {
            const u32 node_length = word(game, word(game, node + 8u) - 0xCu);
            const u32 key_length = word(game, key_text - 0xCu);
            put(game, frame.at(4u), node_length);
            put(game, frame.at(8u), key_length);
            const u32 shorter = key_length < node_length ? key_length : node_length;
            const u32 order = gt_libc_memcmp(game, word(game, node + 8u), key_text, shorter);
            if (order == 0u && node_length == key_length) break;
            node = word(game, node);
        } while (node != sentinel);
    }

    if (node == sentinel) {
        constexpr u32 empty_rep = 0x08D75298u;
        // The value to insert: {string, shared object, control block, flag, list head, tail, count}.
        const u32 value = frame.at(0x1Cu);
        put(game, value, empty_rep + 0xCu);
        put(game, value + 4u, 0u);
        put(game, value + 8u, 0u);
        put8(game, value + 0xCu, 0u);
        put(game, value + 0x10u, 0u);
        put(game, value + 0x14u, 0u);
        put(game, value + 0x18u, 0u);
        const u32 inserted = func_08BBE958(game, sentinel, sentinel, value);

        // The temporary's list is popped node by node, each destroyed through its virtual slot 4.
        const u32 list = frame.at(0x2Cu);
        const u32 pair = frame.at(0xCu);
        u32 entry = word(game, list);
        u32 previous = 0u;
        while (entry != 0u) {
            const u32 next = word(game, entry + 4u);
            put(game, pair, entry);
            put(game, pair + 4u, previous);
            func_08BBD1B8(game, list, pair);
            call_virtual(game, entry, 4u, {entry});
            previous = entry;
            entry = next;
        }
        const u32 control = word(game, value + 8u);
        if (control != 0u && count_down(game, control + 8u)) call_virtual(game, control, 0xCu, {control});
        release_string_r419(game.rt, game.ctx, word(game, value), empty_rep, 0x08B93554u, frame.at(0u));

        const u32 name = inserted + 8u;
        func_08B957D8(game, name, key);
        put8(game, name + 0xCu, 1u);
        put8(game, result, 1u);
        put(game, result + 4u, 0u);
        put(game, result + 8u, 0u);
    } else if (u8_at(game, node + 0x14u) != 0u) {
        put8(game, result, 0u);
        put(game, result + 4u, 0u);
        put(game, result + 8u, 0u);
    } else {
        const u32 control = word(game, node + 0x10u);
        u32 shared = 0u;
        u32 object = 0u;
        if (control != 0u && word(game, control + 4u) != 0u) {
            shared = control;
            retain_block(game, shared);
            object = word(game, node + 0xCu);
        }
        put(game, result + 4u, object);
        put8(game, result, 0u);
        put(game, result + 8u, shared);
        // A second copy of the pointer is made and dies at once.
        retain_block(game, shared);
        release_block(game, shared);
    }
    func_08BBCFA0(game, holder);
}

} // namespace gt::game
