// Structured rewrites of functions from 08BBE8D0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0896.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/functions/08BC.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BBE8D0 {

using namespace gt::game::structured;

namespace {

// Copy-constructs the 0x10-byte records of [source, end) at dest (0x08B9432C, then the words at +0xC, +4, +8); a null
// destination is skipped. Returns the end of the copies.
static u32 copy_records_143(Runtime &rt, AllegrexContext &ctx, u32 source, u32 end, u32 dest) {
    for (; source != end; source += 0x10u, dest += 0x10u) {
        if (dest == 0u) continue;
        call(rt, ctx, 0x08B9432Cu, {dest, source});
        const u32 field_C = word(rt, source + 0xCu);
        const u32 field_4 = word(rt, source + 4u);
        const u32 field_8 = word(rt, source + 8u);
        put(rt, dest + 0xCu, field_C);
        put(rt, dest + 4u, field_4);
        put(rt, dest + 8u, field_8);
    }
    return dest;
}

// Releases the counted string whose characters start at `data`, unless it is the static empty one.
static void release_text_143(Runtime &rt, AllegrexContext &ctx, u32 data, u32 scratch) {
    const u32 text = data - 0xCu;
    if (text == 0x08D75298u) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B93554u, {text, scratch});
}

// Removes every node from `node` on (next at +4) from `list` with 0x08BBD1B8 and runs its virtual +4. `entry` and `copy` are
// stack slots for the iterator passed in and the one returned. Leaves the last node (or 0) in v0.
static void destroy_nodes_143(Runtime &rt, AllegrexContext &ctx, u32 list, u32 node, u32 entry, u32 copy) {
    u32 previous = 0u;
    while (node != 0u) {
        const u32 next = word(rt, node + 4u);
        put(rt, entry, node);
        put(rt, entry + 4u, previous);
        give(ctx, previous);
        const u64 result = call_wide(rt, ctx, 0x08BBD1B8u, {list, entry});
        const u32 low = static_cast<u32>(result), high = static_cast<u32>(result >> 32);
        put(rt, entry + 8u, low);
        put(rt, entry + 0xCu, high);
        put(rt, copy, low);
        put(rt, copy + 4u, high);
        call_virtual(rt, ctx, node, 4u, {node});
        previous = node;
        node = next;
    }
    give(ctx, previous);
}

// The function a member pointer names: `function` itself, or with bit 0 of `adjust` set the vtable entry at that offset.
static u32 member_target_143(Runtime &rt, u32 self, u32 adjust, u32 object) {
    if ((adjust & 1u) == 0u) return word(rt, object + 0x30u);
    const u32 table = word(rt, self);
    const u32 slot = word(rt, object + 0x30u);
    return word(rt, table + slot);
}

} // namespace

} // namespace st_08BBE8D0
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08BBE8D0;

// Copy-constructs the records of [a0, a1) into the storage at a2 and returns the end of the copies.
GT_FUNCTION(0x08BBE8D0u, func_08BBE8D0, Word, (Game &game, u32 first, u32 end, u32 dest)) {
    Frame frame(game, 0x20u);
    return copy_records_143(game.rt, game.ctx, first, end, dest);
}

// Fills the 0x14-byte records of [a0, a1) with copies of the one record at a2.
GT_FUNCTION(0x08BBEED0u, func_08BBEED0, Void, (Game &game, u32 first, u32 end, u32 source)) {
    Frame frame(game, 0x20u);
    for (u32 dest = first; dest != end; dest += 0x14u) {
        func_08B957D8(game, dest, source);
        func_08BBECF0(game, dest + 4u, source + 4u);
        put(game, dest + 0x10u, word(game, source + 0x10u));
    }
}

// Copy-constructs the 0x10-byte records of [a0, a1) at a2 (0x08B9432C, then the words at +4, +8, +0xC); returns the end.
GT_FUNCTION(0x08BBEF50u, func_08BBEF50, Void, (Game &game, u32 source, u32 end, u32 dest)) {
    Frame frame(game, 0x10u);
    for (; source != end; source += 0x10u, dest += 0x10u) {
        if (dest == 0u) continue;
        func_08B9432C(game, dest, source);
        const u32 field_4 = word(game, source + 4u);
        const u32 field_8 = word(game, source + 8u);
        const u32 field_C = word(game, source + 0xCu);
        put(game, dest + 4u, field_4);
        put(game, dest + 8u, field_8);
        put(game, dest + 0xCu, field_C);
    }
}

// Copy-constructs the records of [a0, a1) into the storage at a2 and returns the end of the copies.
GT_FUNCTION(0x08BBF048u, func_08BBF048, Void, (Game &game, u32 first, u32 end, u32 dest)) {
    Frame frame(game, 0x20u);
    (void)(copy_records_143(game.rt, game.ctx, first, end, dest));
}

// Destroys the 0x14-byte records of [a0, a1): 0x08BBEBE4 on the range at +4 / +8, frees the buffer at +4 and releases the
// string at +0.
GT_FUNCTION(0x08BBF3A8u, func_08BBF3A8, Void, (Game &game, u32 first, u32 end)) {
    Frame frame(game, 0x30u);
    for (u32 record = first; record != end; record += 0x14u) {
        func_08BBEBE4(game, word(game, record + 4u), word(game, record + 8u));
        const u32 buffer = word(game, record + 4u);
        if (buffer != 0u) gt_libc_free(game, buffer);
        const u32 data = word(game, record);
        release_text_143(game.rt, game.ctx, data, frame.at(0u));
    }
}

// Copy-constructs the 0x14-byte records of [a0, a1) at a2: the name (0x08B9432C), a new buffer holding the 16-byte elements of
// the range at +4 / +8, and the word at +0x10. Returns the end of the copies.
GT_FUNCTION(0x08BBF640u, func_08BBF640, Word, (Game &game, u32 source, u32 end, u32 dest)) {
    Frame frame(game, 0x30u);
    for (; source != end; source += 0x14u, dest += 0x14u) {
        if (dest == 0u) continue;
        func_08B9432C(game, dest, source);
        const u32 begin = word(game, source + 4u);
        const u32 limit = word(game, source + 8u);
        put(game, dest + 4u, 0u);
        const s32 count = signed_of(limit - begin) >> 4;
        put(game, dest + 8u, 0u);
        put(game, dest + 0xCu, 0u);
        u32 bytes = 0u;
        u32 buffer = 0u;
        if (count != 0) {
            bytes = static_cast<u32>(count) * 16u;
            buffer = static_cast<u32>(gt_libc_malloc(game, bytes));
        }
        put(game, dest + 8u, buffer);
        put(game, dest + 4u, buffer);
        const u32 range_end = word(game, source + 8u);
        const u32 range_begin = word(game, source + 4u);
        put(game, dest + 0xCu, buffer + bytes);
        put(game, dest + 8u, func_08BBEC68(game, range_begin, range_end, buffer));
        put(game, dest + 0x10u, word(game, source + 0x10u));
    }
    return dest;
}

// Destroys the object at a1: its list of nodes at +0x18, the weak reference at +0x10, the string at +8 and the object itself.
// Returns the word it held at +0.
GT_FUNCTION(0x08BBFE68u, func_08BBFE68, Word, (Game &game, u32, u32 object)) {
    Frame frame(game, 0x50u);
    const u32 field_0 = word(game, object);
    func_08B5C094(game, object);
    const u32 first_node = word(game, object + 0x18u);
    destroy_nodes_143(game.rt, game.ctx, object + 0x18u, first_node, frame.at(4u), frame.at(0x20u));
    const u32 block = word(game, object + 0x10u);
    if (block != 0u && count_down(game, block + 8u)) call_virtual(game, block, 0xCu, {block});
    const u32 data = word(game, object + 8u);
    release_text_143(game.rt, game.ctx, data, frame.at(0u));
    gt_libc_free(game, object);
    return field_0;
}

// Calls the member pointer (+0x30 / +0x34) on the object at +0x28 with a1 published at +0x18, keeping the shared block at +0x2C
// alive meanwhile. Returns the word the call left at +0x1C.
GT_FUNCTION(0x08BC0090u, func_08BC0090, Word, (Game &game, u32 object, u32 value)) {
    Frame frame(game, 0x10u);
    const u32 block = word(game, object + 0x2Cu);
    retain_block(game, block);
    const u32 adjust = word(game, object + 0x34u);
    put(game, object + 0x18u, value);
    put8(game, object + 0xEu, 0u);
    put(game, object + 0x1Cu, 0u);
    const u32 base = word(game, object + 0x28u);
    const u32 self = base + static_cast<u32>(signed_of(adjust) >> 1);
    const u32 target = member_target_143(game, self, adjust, object);
    call_address(game, target, {self, base, adjust});
    put(game, object + 0x18u, 0u);
    const u32 result = word(game, object + 0x1Cu);
    release_block(game, block);
    return result;
}

// Calls 0x08961928 with a1, a2, a fixed address, a0, a3, t0, a stack copy of the shared pointer at t1 and a0 again, then
// releases the copy.
GT_FUNCTION(0x08BC0808u, func_08BC0808, Void, (Game &game, u32 first, u32 second, u32 third, u32 fourth, u32 fifth, u32 pointer)) {
    Frame frame(game, 0x20u);
    const u32 block = word(game, pointer + 4u);
    const u32 value = word(game, pointer);
    put(game, frame.at(4u), block);
    put(game, frame.at(0u), value);
    retain_block(game, block);
    func_08961928(game, second, third, 0x088FC2FCu, first, fourth, fifth, frame.at(0u));
    release_block(game, word(game, frame.at(4u)));
}

// Calls the member pointer (+0x30 / +0x34) on the object at +0x28, keeping the shared block at +0x2C alive meanwhile.
// Returns the word the call left at +0x1C.
GT_FUNCTION(0x08BC0F50u, func_08BC0F50, Word, (Game &game, u32 object)) {
    Frame frame(game, 0x10u);
    const u32 block = word(game, object + 0x2Cu);
    retain_block(game, block);
    const u32 adjust = word(game, object + 0x34u);
    put8(game, object + 0xEu, 0u);
    put(game, object + 0x1Cu, 0u);
    const u32 base = word(game, object + 0x28u);
    const u32 self = base + static_cast<u32>(signed_of(adjust) >> 1);
    const u32 target = member_target_143(game, self, adjust, object);
    call_address(game, target, {self, adjust, base});
    const u32 result = word(game, object + 0x1Cu);
    release_block(game, block);
    return result;
}

// In the object *a0, finds the entry of the list at +0x98 whose string equals *a1, destroys all of that entry's nodes (+0x18),
// then calls 0x08BBCFA0(a0).
GT_FUNCTION(0x08BC1CB4u, func_08BC1CB4, Void, (Game &game, u32 holder, u32 key_holder)) {
    Frame frame(game, 0x50u);
    const u32 object = word(game, holder);
    if (object == 0u) return;
    func_08B34888(game, object + 0x6Cu);
    const u32 owner = word(game, holder);
    const u32 first = word(game, owner + 0x98u);
    const u32 head = owner + 0x98u;
    u32 entry = first;
    if (entry != head) {
        const u32 key = word(game, key_holder);
        do {
            const u32 length = word(game, word(game, entry + 8u) - 0xCu);
            put(game, frame.at(0u), length);
            const u32 key_length = word(game, key - 0xCu);
            put(game, frame.at(4u), key_length);
            const u32 shorter = key_length < length ? key_length : length;
            const u32 difference = gt_libc_memcmp(game, word(game, entry + 8u), key, shorter);
            if (difference == 0u && length == key_length) break;
            entry = word(game, entry);
        } while (entry != head);
    }
    if (entry == head) {
        func_08BBCFA0(game, holder);
        return;
    }
    const u32 first_node = word(game, entry + 0x18u);
    put8(game, entry + 0x14u, 0u);
    destroy_nodes_143(game.rt, game.ctx, entry + 0x18u, first_node, frame.at(8u), frame.at(0x20u));
    func_08BBCFA0(game, holder);
}

// Destructor of the object at a0: when the member at +4 is set, removes from it (0x08BC1CB4) the name built from +8
// (0x08B93CD8); then the base destructor 0x08B64654.
GT_FUNCTION(0x08BC1E90u, func_08BC1E90, Void, (Game &game, u32 object)) {
    Frame frame(game, 0x20u);
    const u32 member = word(game, object + 4u);
    put(game, object, 0x08CC5270u);
    if (member != 0u) {
        func_08B93CD8(game, frame.at(4u), word(game, object + 8u), frame.at(1u));
        func_08BC1CB4(game, member, frame.at(4u));
        const u32 data = word(game, frame.at(4u));
        release_text_143(game.rt, game.ctx, data, frame.at(0u));
    }
    put(game, object, 0x08CC5288u);
    func_08B64654(game, object);
}

} // namespace gt::game
