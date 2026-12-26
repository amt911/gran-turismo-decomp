// Structured rewrites of functions from 08BA9338 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0889.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Copy-constructs the shared pointers (8 bytes each) of [first, last) at `destination`; a null cursor only skips its source.
// Returns the destination cursor past the last one.
GT_FUNCTION(0x08BA9338u, func_08BA9338, Void, (Game &game, u32 a0, u32 last, u32 cursor)) {
    for (u32 source = a0; source != last; source += 8u, cursor += 8u) {
        if (cursor == 0u) continue;
        put(game, cursor, word(game, source));
        const u32 block = word(game, source + 4u);
        put(game, cursor + 4u, block);
        retain_block(game, block);
    }
}

// Fills the 0xAC-byte rows of [first, end) from one value (a2): its first 0xA4 bytes and the word at +0xA8.
// Returns the value's word at +0xA0 when any row was written.
GT_FUNCTION(0x08BAA70Cu, func_08BAA70C, Void, (Game &game, u32 first, u32 end, u32 value)) {
    for (u32 row = first; row != end; row += 0xACu) {
        for (u32 offset = 0u; offset < 0xA0u; offset += 0x10u) {
            const u32 word0 = word(game, value + offset);
            const u32 word1 = word(game, value + offset + 4u);
            const u32 word2 = word(game, value + offset + 8u);
            const u32 word3 = word(game, value + offset + 0xCu);
            put(game, row + offset, word0);
            put(game, row + offset + 4u, word1);
            put(game, row + offset + 8u, word2);
            put(game, row + offset + 0xCu, word3);
        }
        const u32 field_A0 = word(game, value + 0xA0u);
        put(game, row + 0xA0u, field_A0);
        put(game, row + 0xA8u, word(game, value + 0xA8u));
    }
}

// Copy-constructs the 0xAC-byte objects of [first, last) at `destination` (vtable 0x08CC3528 at +0xA4); a null slot only
// skips its source. Either side may be unaligned. Returns the destination cursor past the last one.
GT_FUNCTION(0x08BAABC8u, func_08BAABC8, Void, (Game &game, u32 a0, u32 last, u32 slot)) {
    for (u32 source = a0; source != last; source += 0xACu, slot += 0xACu) {
        if (slot == 0u) continue;
        for (u32 offset = 0u; offset < 0xA0u; offset += 0x10u) {
            const u32 word0 = word(game, source + offset);
            const u32 word1 = word(game, source + offset + 4u);
            const u32 word2 = word(game, source + offset + 8u);
            const u32 word3 = word(game, source + offset + 0xCu);
            put_unaligned(game, slot + offset, word0);
            put_unaligned(game, slot + offset + 4u, word1);
            put_unaligned(game, slot + offset + 8u, word2);
            put_unaligned(game, slot + offset + 0xCu, word3);
        }
        put_unaligned(game, slot + 0xA0u, word(game, source + 0xA0u));
        const u32 field_A8 = word(game, source + 0xA8u);
        put(game, slot + 0xA4u, 0x08CC3528u);
        put(game, slot + 0xA8u, field_A8);
    }
}

// Adds the result of 0x08894D88 to the signed byte at a1.
GT_FUNCTION(0x08BABCBCu, func_08BABCBC, Void, (Game &game, u32 a0, u32 target)) {
    Frame frame(game, 0x10u);
    const s32 value = s8_at(game, target);
    const u32 amount = func_08894D88(game, a0);
    put8(game, target, static_cast<u32>(value) + amount);
}

// Adds the result of 0x08894D88 to the signed byte at a1 (same code as 0x08BABCBC).
GT_FUNCTION(0x08BABCF4u, func_08BABCF4, Void, (Game &game, u32 a0, u32 target)) {
    Frame frame(game, 0x10u);
    const s32 value = s8_at(game, target);
    const u32 amount = func_08894D88(game, a0);
    put8(game, target, static_cast<u32>(value) + amount);
}

// Calls 0x08961EF0 with the arguments rotated, the callback 0x0889B6B0 and, on the stack, a copy of the shared pointer at
// t3; the copy is released afterwards.
GT_FUNCTION(0x08BAC9ECu, func_08BAC9EC, Void, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 pair)) {
    Frame frame(game, 0x30u);
    const u32 block = word(game, pair + 4u);
    put(game, frame.at(0x10u), word(game, pair));
    put(game, frame.at(0x14u), block);
    retain_block(game, block);
    put(game, frame.at(0u), frame.at(0x10u));
    func_08961EF0(game, a1, a2, a3, a4, 0x0889B6B0u, a0, a5, a6);
    release_block(game, word(game, frame.at(0x14u)));
}

// Destructor: destroys the four 0xC-byte members ending at +0x144 and the four 0x1C-byte members ending at +0x114, last
// first, and leaves the base vtables.
GT_FUNCTION(0x08BAE598u, func_08BAE598, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    put(game, self, 0x08CC2CB8u);
    put(game, self + 4u, 0x08CC2DDCu);
    const u32 small_members = self + 0x114u;
    if (small_members != 0u) {
        u32 member = self + 0x144u;
        for (u32 left = 4u; left != 0u; --left) {
            member -= 0xCu;
            call_virtual(game, member, 0u, {member});
        }
    }
    const u32 large_members = self + 0xA4u;
    if (large_members != 0u) {
        u32 member = small_members;
        for (u32 left = 4u; left != 0u; --left) {
            member -= 0x1Cu;
            call_virtual(game, member, 0u, {member});
        }
    }
    put(game, self, 0x08CBF428u);
    put(game, self + 4u, 0x08CC16A0u);
}

// Runs the member function stored at +0x28..+0x34 of a0 while holding the shared block at +0x2C; then, unless the flags (and
// a1's word at +0xA8) say otherwise, shuts down the object at +8.
GT_FUNCTION(0x08BAF270u, func_08BAF270, Void, (Game &game, u32 self, u32 state)) {
    u32 keeper = 0u;
    {
        Frame frame(game, 0x10u);
        keeper = word(game, self + 0x2Cu);
        retain_block(game, keeper);
        const u32 selector = word(game, self + 0x34u);
        put8(game, self + 0xCu, 1u);
        put8(game, self + 0xEu, 0u);
        const u32 base = word(game, self + 0x28u);
        const u32 adjusted = base + static_cast<u32>(signed_of(selector) >> 1);
        u32 method = 0u;
        if ((selector & 1u) != 0u)
            method = word(game, word(game, adjusted) + word(game, self + 0x30u));
        else
            method = word(game, self + 0x30u);
        call_pointer(game, method, {adjusted, selector, base});

        if ((word(game, state + 0xA8u) != 0u || u8_at(game, self + 0xDu) == 0u) && u8_at(game, self + 0xEu) == 0u) {
            const u32 object = word(game, self + 8u);
            call_virtual(game, object, 0xCu, {object, 0u});
            func_08AC05F4(game, self);
            put(game, self + 8u, 0u);
        }

        if (keeper == 0u || !count_down(game, keeper + 4u)) return;
        call_virtual(game, keeper, 8u, {keeper});
        if (!count_down(game, keeper + 8u)) return;
    }
    call_address(game, word(game, word(game, keeper) + 0xCu), {keeper});
}

// Runs the member function stored at +0x28..+0x34 of a0 while holding the shared block at +0x2C. Returns the word the call
// left at +0x1C (cleared before it).
GT_FUNCTION(0x08BAF588u, func_08BAF588, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 keeper = word(game, self + 0x2Cu);
    retain_block(game, keeper);
    const u32 selector = word(game, self + 0x34u);
    put8(game, self + 0xEu, 0u);
    put(game, self + 0x1Cu, 0u);
    const u32 base = word(game, self + 0x28u);
    const u32 adjusted = base + static_cast<u32>(signed_of(selector) >> 1);
    u32 method = 0u;
    if ((selector & 1u) != 0u)
        method = word(game, word(game, adjusted) + word(game, self + 0x30u));
    else
        method = word(game, self + 0x30u);
    call_pointer(game, method, {adjusted, selector, base});
    const u32 result = word(game, self + 0x1Cu);
    release_block(game, keeper);
    return result;
}

// Inserts a node for *value (a3: string, then a counted pointer) into the tree at a0, next to `position` (a2); a1 forces
// the left side, else the strings decide. Returns the new node.
GT_FUNCTION(0x08BAF828u, func_08BAF828, Word, (Game &game, u32 tree, u32 force_left, u32 position, u32 value)) {
    Frame frame(game, 0x30u);
    const u32 header = tree + 4u;
    u32 insert_left = 1u;
    if (force_left == 0u && position != header) {
        const u32 text = word(game, value);
        const u32 other = word(game, position + 0x10u);
        const u32 length = word(game, text - 0xCu);
        const u32 other_length = word(game, other - 0xCu);
        s32 order = signed_of(
            gt_libc_memcmp(game, text, other, other_length < length ? other_length : length));
        if (order == 0) order = signed_of(length - other_length);
        if (order >= 0) insert_left = 0u;
    }
    const u32 node = static_cast<u32>(gt_libc_malloc(game, 0x1Cu));
    const u32 entry = node + 0x10u;
    if (entry != 0u) {
        func_08B9432C(game, entry, value);
        const u32 block = word(game, value + 8u);
        const u32 pointer = word(game, value + 4u);
        put(game, node + 0x18u, block);
        put(game, node + 0x14u, pointer);
        if (block != 0u) count_up(game, block + 8u);
    }
    func_08B5F2B8(game, insert_left, node, position, header);
    put(game, tree + 0x14u, word(game, tree + 0x14u) + 1u);
    return node;
}

// Inserts *value (a2) before `position` (a1) in the vector of words at a0 {begin, end, capacity}, growing it when full.
GT_FUNCTION(0x08BB13D4u, func_08BB13D4, Void, (Game &game, u32 vector, u32 position, u32 value)) {
    Frame frame(game, 0x30u);
    u32 end = word(game, vector + 4u);
    if (end != word(game, vector + 8u)) {
        if (end != 0u) {
            put(game, end, word(game, end - 4u));
            end = word(game, vector + 4u);
        }
        const u32 moved = (end - 4u - position) & ~3u;
        put(game, vector + 4u, end + 4u);
        const u32 inserted = word(game, value);
        gt_libc_memmove(game, end - moved, position, moved);
        put(game, position, inserted);
        return;
    }
    const u32 size = static_cast<u32>(signed_of(end - word(game, vector)) >> 2);
    if (size == 0x3FFFFFFFu) func_08B5ADDC(game, 0x08CA0A30u);
    u32 bytes = 4u;
    bool allocate = true;
    if (size != 0u) {
        const u32 doubled = size * 2u;
        if (doubled < size) {
            bytes = 0xFFFFFFFCu;
        } else {
            bytes = doubled * 4u;
            allocate = doubled != 0u;
        }
    }
    u32 block = 0u;
    if (allocate) block = static_cast<u32>(gt_libc_malloc(game, bytes));
    const u32 slot = func_08BB13A4(game, word(game, vector), position, block);
    if (slot != 0u) put(game, slot, word(game, value));
    const u32 new_end = func_08BB13A4(game, position, word(game, vector + 4u), slot + 4u);
    func_08BB1314(game, word(game, vector), word(game, vector + 4u));
    const u32 old_begin = word(game, vector);
    if (old_begin != 0u) gt_libc_free(game, old_begin);
    put(game, vector + 8u, block + bytes);
    put(game, vector + 4u, new_end);
    put(game, vector, block);
}

} // namespace gt::game
