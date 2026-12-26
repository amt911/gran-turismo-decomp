// Structured rewrites of functions from 08B8D750 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0889.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Searches the string held at `holder` from `position` for the set [set, set + count) through 0x08B8D5D8; returns the offset found,
// or -1 when the range starts past the end or nothing matched a non-empty set.
GT_FUNCTION(0x08B8D750u, func_08B8D750, Word, (Game &game, u32 holder, u32 set, u32 position, u32 count)) {
    Frame frame(game, 0x10u);
    const u32 data = word(game, holder);
    const u32 length = word(game, data - 0xCu);
    const u32 end = data + length;
    if (length < position + count) {
        return 0xFFFFFFFFu;
    }
    const u32 found = func_08B8D5D8(game, data + position, end, set, count + set, 0x08B8D5C4u);
    u32 offset = found - data;
    if (found == end && count != 0u) offset = 0xFFFFFFFFu;
    return offset;
}

// Releases a {value, object} slot: the object's first virtual takes the value and both words are cleared, then 0x08B64654 gets the
// slot. A null slot does nothing.
GT_FUNCTION(0x08B8DA64u, func_08B8DA64, Void, (Game &game, u32, u32 slot)) {
    {
        Frame frame(game, 0x10u);
        if (slot == 0u) return;
        const u32 object = word(game, slot + 4u);
        if (object != 0u) {
            call_virtual(game, object, 0u, {object, word(game, slot)});
            put(game, slot + 4u, 0u);
            put(game, slot, 0u);
        }
    }
    func_08B64654(game, slot);
}

// Forwards to the virtual function at +0x30 of the object.
GT_FUNCTION(0x08B8E500u, func_08B8E500, Word, (Game &game, u32 object)) {
    const u32 vtable = word(game, object);
    low_word_before(game, vtable);
    return call_address(game, word(game, vtable + 0x30u), {object}).v0;
}

// Calls the virtual function at +0x18 of the object in the second argument, if any, with the object first.
GT_FUNCTION(0x08B8E65Cu, func_08B8E65C, Void, (Game &game, u32, u32 object)) {
    if (object == 0u) return;
    const u32 vtable = word(game, object);
    call_address(game, word(game, vtable + 0x18u), {object, object});
}

// Releases the two shared-pointer control blocks of the object, the one at +0xC and then the one at +4.
GT_FUNCTION(0x08B8ED98u, func_08B8ED98, Void, (Game &game, u32 self)) {
    u32 block;
    {
        Frame frame(game, 0x10u);
        release_block(game, word(game, self + 0xCu));
        block = word(game, self + 4u);
        if (block == 0u || !count_down(game, block + 4u)) return;
        call_virtual(game, block, 8u, {block});
        if (!count_down(game, block + 8u)) return;
    }
    const u32 vtable = word(game, block);
    call_address(game, word(game, vtable + 0xCu), {block});
}

// Fills *out with a shared pointer {object, control block} to a new 0x48-byte object built from a2, a3 and t0; {0, 0} when
// 0x08B8F080 rejects a2. Returns out.
GT_FUNCTION(0x08B8F2B4u, func_08B8F2B4, Word, (Game &game, u32 out, u32, u32 source, u32 second, u32 third)) {
    Frame frame(game, 0x30u);
    if (func_08B8F080(game, source) == 0u) {
        put(game, out, 0u);
        put(game, out + 4u, 0u);
        return out;
    }
    const u32 object = static_cast<u32>(func_08B62344(game, 0x48u));
    func_0889F1DC(game, object, source, second, third, 0u, 0u);
    put(game, frame.at(8u), object);
    const u32 block = static_cast<u32>(func_08B62344(game, 0x10u));
    put(game, block + 4u, 1u);
    put(game, block, 0x08CBF458u);
    put(game, block + 8u, 1u);
    put(game, block + 0xCu, object);
    put(game, frame.at(0xCu), block);
    func_08B8E380(game, frame.at(0xCu), object, object, 1u);

    // A copy of the pointer, with its own reference, for 0x0889E258.
    const u32 held = word(game, frame.at(8u));
    const u32 held_block = word(game, frame.at(0xCu));
    put(game, frame.at(0u), held);
    put(game, frame.at(4u), held_block);
    retain_block(game, held_block);
    func_0889E258(game, held, frame.at(0u));
    release_block(game, word(game, frame.at(4u)));

    const u32 result_block = word(game, frame.at(0xCu));
    const u32 result_object = word(game, frame.at(8u));
    put(game, out + 4u, result_block);
    put(game, out, result_object);
    if (result_block != 0u) {
        count_up(game, result_block + 4u);
        release_block(game, word(game, frame.at(0xCu)));
    }
    return out;
}

// Runs 0x08B8FE44 on the two words of the object with a stack buffer, then frees what the first word points to, if anything.
GT_FUNCTION(0x08B8FF64u, func_08B8FF64, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    func_08B8FE44(game, word(game, self), word(game, self + 4u), frame.at(0u));
    const u32 block = word(game, self);
    if (block != 0u) gt_libc_free(game, block);
}

// Builds the two static type descriptors on first use and passes the object, its type id (virtual +8) and the descriptor to
// 0x08B93430. Returns 0 for a null object.
GT_FUNCTION(0x08B93734u, func_08B93734, Word, (Game &game, u32 self)) {
    u32 type;
    {
        Frame frame(game, 0x20u);
        if (self == 0u) {
            return 0u;
        }
        type = call_virtual(game, self, 8u, {self}).v0;
        if (s8_at(game, 0x08D75068u) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D75068u)) != 0u) {
            if (s8_at(game, 0x08D750F0u) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D750F0u)) != 0u) {
                put(game, 0x08D752B0u, 0x08CBF670u);
                put(game, 0x08D752ACu, 0x08D752B4u);
                put(game, 0x08D752A8u, 0u);
                func_08B64494(game, 0x08D750F0u);
            }
            put(game, 0x08D752C4u, 0x08D752A8u);
            func_08B64494(game, 0x08D75068u);
        }
        if (s8_at(game, 0x08D75060u) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D75060u)) != 0u) {
            put(game, 0x08D752C0u, 0x08CBF670u);
            put(game, 0x08D752BCu, 0x08D752C4u);
            put(game, 0x08D752B8u, 0u);
            func_08B64494(game, 0x08D75060u);
        }
    }
    return func_08B93430(game, self, type, 0x08D752B8u, 0u);
}

// Finds the byte `value` in the string held at `holder` from `position` on (0x08B79998); returns its offset, or -1.
GT_FUNCTION(0x08B93BCCu, func_08B93BCC, Word, (Game &game, u32 holder, u32 value, u32 position)) {
    Frame frame(game, 0x10u);
    const u32 data = word(game, holder);
    const u32 length = word(game, data - 0xCu);
    u32 offset = 0xFFFFFFFFu;
    if (position < length) {
        const u32 byte = static_cast<u32>(static_cast<s32>(static_cast<s8>(value)));
        const u32 found = func_08B79998(game, data + position, byte, length - position);
        if (found != 0u) offset = found - data;
    }
    return offset;
}

// Inserts a new 0x18-byte tree node with the key {word, byte} under `parent`, rebalances (0x08B5F2B8) and counts it; returns the
// node. It goes to the left when forced, when the parent is the header, or when its key is smaller (signed).
GT_FUNCTION(0x08B93F38u, func_08B93F38, Word, (Game &game, u32 self, u32 force_left, u32 parent, u32 key)) {
    Frame frame(game, 0x20u);
    const u32 header = self + 4u;
    const bool left = force_left != 0u || parent == header || s32_at(game, key) < s32_at(game, parent + 0x10u);
    const u32 node = static_cast<u32>(gt_libc_malloc(game, 0x18u));
    const u32 entry = node + 0x10u;
    if (entry != 0u) {
        const u32 tag = u8_at(game, key + 4u);
        const u32 value = word(game, key);
        put(game, node + 0x10u, value);
        put8(game, entry + 4u, tag);
    }
    func_08B5F2B8(game, left ? 1u : 0u, node, parent, header);
    put(game, self + 0x14u, word(game, self + 0x14u) + 1u);
    return node;
}

} // namespace gt::game
