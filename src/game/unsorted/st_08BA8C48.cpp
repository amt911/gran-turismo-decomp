// Structured rewrites of functions from 08BA8C48 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08D75.hpp"
#include "gt/types/08BB.hpp"
#include "gt/types/08BC.hpp"
#include "gt/types/shared.hpp"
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
GT_FUNCTION(0x08BC17C8u, find_or_create_shared_entry, Void, (Game &game, Ptr<Object_08BC17C8> result, Ptr<Object_08BBCFA0> holder, Ptr<Object_088B0AA0> key)) {
    GT_FRAME(0x80u);
    const Ptr<Object_08BBD3B4> owner = holder->f0;
    if (owner == 0u) {
        result->f0 = 1u;
        result->f4 = 0u;
        result->f8 = 0u;
        return;
    }
    RecursiveLock_acquire(game, address_of(owner->lock));
    const Ptr<Object_08BBD3B4> table = holder->f0;
    const Ptr<Object_089613A8> sentinel = table + 0x98u;
    Ptr<Object_08BBEA18> node = table->lock.node.f0;
    if (node != sentinel) {
        const Ptr<Object_08838DA8_1> key_text = key->f0;
        do {
            const u32 node_length = word(game, node->name - 0xCu);
            const u32 key_length = word(game, key_text - 0xCu);
            put(game, frame.at(4u), node_length);
            put(game, frame.at(8u), key_length);
            const u32 shorter = key_length < node_length ? key_length : node_length;
            const u32 order = gt_libc_memcmp(game, node->name, key_text, shorter);
            if (order == 0u && node_length == key_length) break;
            node = node->next;
        } while (node != sentinel);
    }

    if (node == sentinel) {
        constexpr u32 empty_rep = data_shared_empty_cell;
        // The value to insert: {string, shared object, control block, flag, list head, tail, count}.
        const u32 value = frame.at(0x1Cu);
        put(game, value, empty_rep + 0xCu);
        put(game, value + 4u, 0u);
        put(game, value + 8u, 0u);
        put8(game, value + 0xCu, 0u);
        put(game, value + 0x10u, 0u);
        put(game, value + 0x14u, 0u);
        put(game, value + 0x18u, 0u);
        const Ptr<Object_08BBE958_result> inserted = create_and_insert_node(game, sentinel, sentinel, value);

        // The temporary's list is popped node by node, each destroyed through its virtual slot 4.
        const u32 list = frame.at(0x2Cu);
        const u32 pair = frame.at(0xCu);
        Ptr<Object_08BC17C8_entry> entry = word(game, list);
        Ptr<Object_08BC17C8_entry> previous = 0u;
        while (entry != 0u) {
            const Ptr<Object_08BC17C8_entry> next = entry->next;
            put(game, pair, entry);
            put(game, pair + 4u, previous);
            unlink_list_node(game, list, pair);
            call_virtual(game, entry, 4u, {entry});
            previous = entry;
            entry = next;
        }
        const u32 control = word(game, value + 8u);
        if (control != 0u && count_down(game, control + 8u)) call_virtual(game, control, 0xCu, {control});
        release_string_r419(game.rt, game.ctx, word(game, value), empty_rep, 0x08B93554u, frame.at(0u));

        const Ptr<Object_08BBE958_slot> name = address_of(inserted->slot);
        assign_shared_string(game, address_of(name->string), key);
        put8(game, name + 0xCu, 1u);
        result->f0 = 1u;
        result->f4 = 0u;
        result->f8 = 0u;
    } else if (node->enabled != 0u) {
        result->f0 = 0u;
        result->f4 = 0u;
        result->f8 = 0u;
    } else {
        const Ptr<Object_08BBEA18_owner> control = node->slot.previous_value;
        Ptr<Object_08BBEA18_owner> shared = 0u;
        u32 object = 0u;
        if (control != 0u && control->f4 != 0u) {
            shared = control;
            retain_block(game, shared);
            object = node->fC;
        }
        result->f4 = object;
        result->f0 = 0u;
        result->f8 = shared;
        // A second copy of the pointer is made and dies at once.
        retain_block(game, shared);
        release_block(game, shared);
    }
    release_held_lock(game, holder);
}

} // namespace gt::game
