// Structured rewrites of functions from 08BC3CE8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0890.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/functions/08BC.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BC3CE8_r549 {

using namespace gt::game::structured;

namespace {

// Copy-constructs the vector of 2-byte elements {begin, end, capacity end} at `vector` from the one at `source`; `copy`
// (0x08BDD8D8 or 0x08BDD910) moves the elements and returns the new end, `scratch` is the callee's 1-byte scratch.
static void copy_vector_r549(Runtime &rt, AllegrexContext &ctx, u32 vector, u32 source, u32 copy, u32 scratch) {
    const u32 source_end = word(rt, source + 4u);
    const u32 source_begin = word(rt, source);
    put(rt, vector + 4u, 0u);
    const s32 count = signed_of(source_end - source_begin) >> 1;
    put(rt, vector, 0u);
    put(rt, vector + 8u, 0u);
    u32 bytes = 0u;
    u32 buffer = 0u;
    if (count != 0) {
        bytes = static_cast<u32>(count) * 2u;
        buffer = call(rt, ctx, guest::malloc, {bytes});
    }
    put(rt, vector + 4u, buffer);
    put(rt, vector, buffer);
    const u32 from = word(rt, source);
    const u32 to = word(rt, source + 4u);
    put(rt, vector + 8u, buffer + bytes);
    const u32 end = call(rt, ctx, copy, {from, to, buffer, scratch});
    put(rt, vector + 4u, end);
}

} // namespace

} // namespace st_08BC3CE8_r549
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08BC3CE8_r549;

// Allocates a 0x14-byte holder (vtable 0x08CC4D00) copying the three words and byte at source (a2), swaps it into *slot (a1),
// and destroys the old holder through vtable slot 4 (tail call); returns the new holder when there was none.
GT_FUNCTION(0x08BC3CE8u, func_08BC3CE8, Word, (Game &game, u32, u32 slot, u32 source)) {
    Frame frame(game, 0x10u);
    const u32 object = static_cast<u32>(func_08B62344(game, 0x14u));
    put(game, object, 0x08CC4D00u);
    const u32 first = word(game, source);
    const u32 second = word(game, source + 4u);
    const u32 third = word(game, source + 8u);
    put(game, object + 4u, first);
    put(game, object + 8u, second);
    put(game, object + 0xCu, third);
    put8(game, object + 0x10u, u8_at(game, source + 0xCu));
    const u32 old = word(game, slot);
    put(game, slot, object);
    if (old == 0u) {
        return object;
    }
    const u32 vtable = word(game, old);
    const u32 destroy = word(game, vtable + 4u);
    frame.close();
    low_word_before(game, vtable);
    return call_address(game, destroy, {old, third}).v0;
}

// Allocates a 0x14-byte holder (vtable 0x08CC4458) copying the four words at source (a2), swaps it into *slot (a1),
// and destroys the old holder through vtable slot 4 (tail call); returns the new holder when there was none.
GT_FUNCTION(0x08BC3F18u, func_08BC3F18, Word, (Game &game, u32, u32 slot, u32 source)) {
    Frame frame(game, 0x10u);
    const u32 object = static_cast<u32>(func_08B62344(game, 0x14u));
    put(game, object, 0x08CC4458u);
    const u32 first = word(game, source);
    const u32 second = word(game, source + 4u);
    const u32 third = word(game, source + 8u);
    const u32 fourth = word(game, source + 0xCu);
    put(game, object + 4u, first);
    put(game, object + 8u, second);
    put(game, object + 0xCu, third);
    put(game, object + 0x10u, fourth);
    const u32 old = word(game, slot);
    put(game, slot, object);
    if (old == 0u) {
        return object;
    }
    const u32 vtable = word(game, old);
    const u32 destroy = word(game, vtable + 4u);
    frame.close();
    low_word_before(game, vtable);
    return call_address(game, destroy, {old, third, fourth}).v0;
}

// Looks up the node for `key` in the manager held by `pair`, creates a 0x10-byte handle and a counted block (0x08CC55E0)
// copying the pair's block, attaches them to the node and returns {handle, block} in *out; {0, 0} when no manager or the
// node is the manager's sentinel, releasing the lock 0x08BBCFA0(pair) on every exit past the null manager.
GT_FUNCTION(0x08BD837Cu, func_08BD837C, Void, (Game &game, u32 a0, u32 a1, u32 a2, u32, u32 a4)) {
    const u32 out = a0, pair = a1, key = a2, pool_argument = a4;
    Frame frame(game, 0x30u);
    if (word(game, pair) == 0u) {
        put(game, out, 0u);
        put(game, out + 4u, 0u);
        return;
    }
    func_08B34888(game, word(game, pair) + 0x6Cu);
    const u32 node = func_08BD5D54(game, word(game, pair), key);
    const u32 manager = word(game, pair);
    const u32 lock = manager + 0x6Cu;
    if (node == manager + 0x98u) {
        put(game, out, 0u);
        put(game, out + 4u, 0u);
        func_08BBCFA0(game, pair);
        return;
    }
    func_08B34888(game, lock);
    const u32 handle = func_08B2CB18(game, manager + 8u, 0x10u, pool_argument);
    func_08B34B24(game, lock);
    if (handle == 0u) {
        put(game, out, 0u);
        put(game, out + 4u, 0u);
        func_08BBFF7C(game, manager, node);
        func_08BBCFA0(game, pair);
        return;
    }
    put(game, handle, 0u);
    put(game, handle + 4u, 0u);
    put(game, handle + 8u, 0u);
    put(game, handle + 0xCu, 0u);
    const u32 block = word(game, pair + 4u);
    const u32 owner = word(game, pair);  // the manager, read again after the allocation
    if (block != 0u) count_up(game, block + 4u);
    put(game, frame.at(0u), handle);
    if (block != 0u) {
        count_up(game, block + 4u);
        count_up(game, block + 4u);
    }
    const u32 created = static_cast<u32>(func_08B62344(game, 0x18u));
    put(game, created + 4u, 1u);
    put(game, created, 0x08CC55E0u);
    put(game, created + 8u, 1u);
    put(game, created + 0xCu, handle);
    put(game, created + 0x10u, owner);
    put(game, created + 0x14u, block);
    if (block != 0u) count_up(game, block + 4u);
    put(game, frame.at(4u), created);
    release_block(game, block);
    if (word(game, frame.at(4u)) == 0u) {
        func_08909D98(game, handle);
        func_08BBD3B4(game, owner, handle);
        func_08BBEA18(game, owner + 0x98u);
    }
    release_block(game, block);
    func_08B8E380(game, frame.at(4u), handle, handle);
    release_block(game, block);
    put(game, node + 0xCu, word(game, frame.at(0u)));
    const u32 fresh = word(game, frame.at(4u));
    const u32 slot = node + 0x10u;
    if (fresh != 0u) count_up(game, fresh + 8u);
    const u32 previous = word(game, slot);
    if (previous != 0u && count_down(game, previous + 8u)) {
        call_virtual(game, previous, 0xCu, {previous, 1u});
    }
    put(game, slot, fresh);
    const u32 result_block = word(game, frame.at(4u));
    put(game, out, word(game, frame.at(0u)));
    put(game, out + 4u, result_block);
    if (result_block != 0u) {
        count_up(game, result_block + 4u);
        release_block(game, word(game, frame.at(4u)));
    }
    func_08BBCFA0(game, pair);
}

// Constructs `count` (a1) records of 0x1C bytes at `records` (a0) as copies of the record at `source` (a2): the word at +0,
// then the two vectors of 2-byte elements at +4 (copied with 0x08BDD8D8) and +0x10 (0x08BDD910). A null record is skipped.
GT_FUNCTION(0x08BDE2F0u, func_08BDE2F0, Void, (Game &game, u32 records, u32 count, u32 source)) {
    Frame frame(game, 0x50u);
    put(game, frame.at(0x10u), count);
    if (count == 0u) return;
    u32 record = records;
    u32 index = 0u;
    do {
        ++index;
        if (record != 0u) {
            put(game, record, word(game, source));
            copy_vector_r549(game.rt, game.ctx, record + 4u, source + 4u, 0x08BDD8D8u, frame.at(1u));
            copy_vector_r549(game.rt, game.ctx, record + 0x10u, source + 0x10u, 0x08BDD910u, frame.at(0u));
        }
        record += 0x1Cu;
    } while (word(game, frame.at(0x10u)) != index);  // the count lives on the stack
}

// Builds the default element on the frame (vtable 0x08CCFF88, eight 1.0 floats, -1 at +0x30 and +0x50) and inserts it at index into
// the vector at self+0xA8 (0x60-byte records): 0x08BE6244 below the record count (bytes / 0x60), else 0x08BE7DCC past the end.
// Then 0x089D6684 destroys the temporary, and its result is returned.
GT_FUNCTION(0x08BE81A0u, func_08BE81A0, Word, (Game &game, u32 self, u32 index)) {
    const u32 container = self + 0xA8u;
    const u32 vtable = 0x08CCFF88u;
    Frame frame(game, 0x70u);
    const u32 temporary = frame.at(0u);
    func_089D76A8(game, temporary);
    const u32 begin = word(game, container);
    const u32 end = word(game, container + 4u);
    const u32 limit = static_cast<u32>(signed_of(end - begin) >> 5) * 0xAAAAAAABu;  // exact division by 3 (inverse), not / 3
    put(game, temporary, vtable);
    for (u32 offset = 0x20u; offset <= 0x2Cu; offset += 4u) put_float(game, frame.at(offset), 1.0f);
    for (u32 offset = 0x40u; offset <= 0x4Cu; offset += 4u) put_float(game, frame.at(offset), 1.0f);
    put(game, frame.at(0x30u), 0xFFFFFFFFu);
    put(game, frame.at(0x50u), 0xFFFFFFFFu);
    if (index < limit) {
        func_08BE6244(game, container, begin + index * 0x60u, end);
    } else {
        func_08BE7DCC(game, container, end, index - limit, temporary);
    }
    put(game, temporary, vtable);
    return func_089D6684(game, temporary);
}

// Calls 0x08969B98 with the second argument (a1) as its first argument and self (a0), self+4 and two zeros after it, then returns self.
GT_FUNCTION(0x08BE9218u, func_08BE9218, Word, (Game &game, u32 self, u32 value)) {
    Frame frame(game, 0x10u);
    func_08969B98(game, value, self, self + 4u, 0u, 0u);
    return self;
}

} // namespace gt::game
