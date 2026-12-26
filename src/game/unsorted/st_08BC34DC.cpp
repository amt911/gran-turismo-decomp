// Structured rewrites of functions from 08BC34DC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0890.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/functions/08BC.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Allocates 8 bytes (0x08B62344), stores the vtable 0x08CC4FE0 at +0 and a copy of the byte at self+4 at +4;
// returns the new object.
GT_FUNCTION(0x08BC34DCu, func_08BC34DC, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 object = static_cast<u32>(func_08B62344(game, 8u));
    put(game, object, 0x08CC4FE0u);
    put8(game, object + 4u, u8_at(game, self + 4u));
    return object;
}

// Allocates an 8-byte block (0x08B62344), zeroes the block and the object's words and byte +8, calls
// 0x08BC4F64(self, block, 0), sets the byte at +8 to 1 and returns self.
GT_FUNCTION(0x08BC4FB8u, func_08BC4FB8, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 block = static_cast<u32>(func_08B62344(game, 8u));
    put(game, block, 0u);
    put(game, block + 4u, 0u);
    put(game, self, 0u);
    put(game, self + 4u, 0u);
    put8(game, self + 8u, 0u);
    func_08BC4F64(game, self, block, 0u);
    put8(game, self + 8u, 1u);
    return self;
}

// Looks up the entry named by the string at *name (a2) in the list at owner+0x98 (owner = *pair, a1; a0 = out; t0 = alignment)
// under the lock owner+0x6C. When found, 0x08B2CB18(owner+8, 0x124, alignment) allocates a 0x124-byte object, its fields are
// zeroed, a 0x18-byte counted block (vtable 0x08CC5258) wraps it, 0x08B8E380 links it, the entry's handle and block are replaced
// and *out = {object, block}. Missing or failed allocation: *out = {0, 0}. 0x08BBCFA0(pair) closes every path; returns out.
GT_FUNCTION(0x08BC7948u, func_08BC7948, Void, (Game &game, u32 out, u32 pair, u32 name_pointer, u32, u32 alignment)) {
    Frame frame(game, 0x50u);
    if (word(game, pair) == 0u) {
        put(game, out, 0u);
        put(game, out + 4u, 0u);
        return;
    }
    func_08B34888(game, word(game, pair) + 0x6Cu);
    const u32 owner = word(game, pair);
    const u32 head = owner + 0x98u;
    u32 node = head;
    const u32 first = word(game, head);
    if (first != head) {
        const u32 name = word(game, name_pointer);
        node = first;
        for (;;) {
            const u32 node_length = word(game, word(game, node + 8u) - 0xCu);
            const u32 name_length = word(game, name - 0xCu);
            put(game, frame.at(4u), node_length);
            put(game, frame.at(8u), name_length);
            const u32 shorter = name_length < node_length ? frame.at(8u) : frame.at(4u);
            const u32 compared = gt_libc_memcmp(game, word(game, node + 8u), name, word(game, shorter));
            if (compared == 0u && node_length == name_length) break;
            node = word(game, node);
            if (node == head) break;
        }
    }
    if (node == head) {
        put(game, out, 0u);
        put(game, out + 4u, 0u);
        func_08BBCFA0(game, pair);
        return;
    }
    const u32 lock = owner + 0x6Cu;
    func_08B34888(game, lock);
    const u32 object = func_08B2CB18(game, owner + 8u, 0x124u, alignment);
    func_08B34B24(game, lock);
    if (object == 0u) {
        put(game, out, 0u);
        put(game, out + 4u, 0u);
        func_08BBFF7C(game, owner, node);
        func_08BBCFA0(game, pair);
        return;
    }
    put(game, object + 0x48u, 0u);
    for (u32 offset : {0x58u, 0x68u, 0x78u, 0x88u, 0x98u, 0xA8u, 0xB8u}) put(game, object + offset, 0u);
    for (u32 index = 0u; index < 5u; ++index) put(game, object + 0xC8u + index * 0x10u, 0u);
    put(game, object + 0x110u, 0u);
    put(game, object + 0x114u, 0u);
    put(game, object + 0x118u, 0u);
    put(game, object + 0x11Cu, 0u);
    put(game, object + 0x120u, 0u);
    const u32 counted = word(game, pair + 4u);
    const u32 target = word(game, pair);
    retain_block(game, counted);
    put(game, frame.at(0xCu), object);
    retain_block(game, counted);
    retain_block(game, counted);
    const u32 block = static_cast<u32>(func_08B62344(game, 0x18u));
    put(game, block + 4u, 1u);
    put(game, block, 0x08CC5258u);
    put(game, block + 8u, 1u);
    put(game, block + 0xCu, object);
    put(game, block + 0x10u, target);
    put(game, block + 0x14u, counted);
    retain_block(game, counted);
    put(game, frame.at(0x10u), block);
    release_block(game, counted);
    const u32 made = word(game, frame.at(0x10u));
    if (made == 0u) {
        if (word(game, object + 0x110u) != 0u) func_08905A94(game, object, 0u);
        func_08BC0750(game, word(game, object + 0x118u), word(game, object + 0x11Cu), frame.at(0u));
        const u32 table = word(game, object + 0x118u);
        if (table != 0u) gt_libc_free(game, table);
        release_block(game, word(game, object + 0x114u));
        const u32 target_lock = target + 0x6Cu;
        const u32 target_list = target + 8u;
        func_08B34888(game, target_lock);
        func_08B2CE7C(game, target_list, object);
        const u32 answer = func_08B2D1A8(game, target_list);
        if (answer == word(game, target + 0x68u)) func_08B34CA0(game, target_lock);
        func_08B34B24(game, target_lock);
        func_08BBEA18(game, target + 0x98u);
    }
    release_block(game, counted);
    func_08B8E380(game, frame.at(0x10u), object, object);
    release_block(game, counted);
    put(game, node + 0xCu, word(game, frame.at(0xCu)));
    const u32 made_block = word(game, frame.at(0x10u));
    const u32 slot = node + 0x10u;
    if (made_block != 0u) count_up(game, made_block + 8u);
    const u32 old = word(game, slot);
    if (old != 0u && count_down(game, old + 8u)) call_virtual(game, old, 0xCu, {old});
    put(game, slot, made_block);
    put(game, out, word(game, frame.at(0xCu)));
    const u32 result_block = word(game, frame.at(0x10u));
    put(game, out + 4u, result_block);
    if (result_block != 0u) {
        count_up(game, result_block + 4u);
        release_block(game, word(game, frame.at(0x10u)));
    }
    func_08BBCFA0(game, pair);
}

} // namespace gt::game
