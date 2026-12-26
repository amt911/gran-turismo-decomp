// Structured rewrites of functions from 08BB1A00 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0890.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BB1A00 {

using namespace gt::game::structured;

namespace {

// Returns a block of `size` bytes to the free list of its bucket in the pool of 0x08BB1F48 (a null block only refreshes the
// cached bucket). `size_slot` is the stack word the bucket search reads the size from.
static void free_to_pool_142(Runtime &rt, AllegrexContext &ctx, u32 size_slot, u32 size, u32 block) {
    const u32 pool = call(rt, ctx, 0x08BB1F48u);
    put(rt, size_slot, size);
    u32 bucket = word(rt, pool + 0x34u);
    if (bucket == 0u || word(rt, bucket + 0x10u) != size) {
        const u32 found =
            call(rt, ctx, 0x08BB1D0Cu, {word(rt, pool + 0x24u), word(rt, pool + 0x28u), size_slot, 0x08BB1B40u});
        bucket = word(rt, found);
        put(rt, pool + 0x34u, bucket);
    }
    if (block == 0u) return;
    const u32 used = word(rt, bucket + 0x1Cu) - 1u;
    const u32 free_head = word(rt, bucket + 0xCu);
    put(rt, bucket + 0x1Cu, used);
    put(rt, block, free_head);
    put(rt, bucket + 0xCu, block);
}

// Drops one reference (+0x10) of an intrusively counted object; the last one frees its child (+0xC) and the object.
static void drop_reference_142(Runtime &rt, AllegrexContext &ctx, u32 object, u32 size_slot) {
    if (object == 0u) return;
    const u32 uses = word(rt, object + 0x10u) - 1u;
    put(rt, object + 0x10u, uses);
    if (uses != 0u) return;
    const u32 child = word(rt, object + 0xCu);
    free_to_pool_142(rt, ctx, size_slot, 4u, child);
    put(rt, object + 0xCu, 0u);
    call(rt, ctx, 0x08BB1FF0u, {object});
    free_to_pool_142(rt, ctx, size_slot, 0x14u, object);
}

} // namespace

} // namespace st_08BB1A00
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08BB1A00;

// Sift-down of a binary heap of words at `base`: the larger child moves up into the hole until the bottom, then 0x08BB191C
// sifts `value` up from there. `compare(a, b)` non-zero picks b, the left child.
GT_FUNCTION(0x08BB1A00u, func_08BB1A00, Void, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3, u32 compare)) {
    const u32 base = a0, top = a1, length = a2, value = a3;
    u32 hole = top;
    {
        Frame frame(game, 0x30u);
        u32 child = top * 2u + 2u;
        while (signed_of(child) < signed_of(length)) {
            if (call_pointer(game, compare, {word(game, base + child * 4u), word(game, base + child * 4u - 4u)}).v0 != 0u) {
                --child;
            }
            const u32 moved = word(game, base + child * 4u);
            put(game, base + hole * 4u, moved);
            hole = child;
            child = child * 2u + 2u;
        }
        if (child == length) {
            // Only a left child at the end.
            put(game, base + hole * 4u, word(game, base + child * 4u - 4u));
            hole = child - 1u;
        }
    }
    func_08BB191C(game, base, hole, top, value, compare);
}

// for_each over an array [first, last) of intrusive pointers: `function` gets a counted copy of each, which is dropped
// afterwards. Returns `function`.
GT_FUNCTION(0x08BB27BCu, func_08BB27BC, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    const u32 first = a0, last = a1, function = a2;
    Frame frame(game, 0x30u);
    for (u32 cursor = first; cursor != last; cursor += 4u) {
        const u32 element = word(game, cursor);
        put(game, frame.at(0x0u), element);
        if (element != 0u) put(game, element + 0x10u, word(game, element + 0x10u) + 1u);
        call_pointer(game, function, {frame.at(0x0u)});
        drop_reference_142(game.rt, game.ctx, word(game, frame.at(0x0u)), frame.at(0x4u));
    }
}

// for_each over the nodes [first, last) of a container stepped by 0x08B5F16C: `function` gets a counted copy of the
// intrusive pointer at node +0x10, which is dropped afterwards. Returns `function`.
GT_FUNCTION(0x08BB295Cu, func_08BB295C, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    const u32 first = a0, last = a1, function = a2;
    Frame frame(game, 0x30u);
    for (u32 node = first; node != last; node = func_08B5F16C(game, node)) {
        const u32 element = word(game, node + 0x10u);
        put(game, frame.at(0x0u), element);
        if (element != 0u) put(game, element + 0x10u, word(game, element + 0x10u) + 1u);
        call_pointer(game, function, {frame.at(0x0u)});
        drop_reference_142(game.rt, game.ctx, word(game, frame.at(0x0u)), frame.at(0x4u));
    }
}

// Erases a range of 0x20-byte slots from the vector at `self` (end at +4): the slots from `from` on move down to `to`,
// the leftover tail goes to 0x08BBA69C and the end drops. Returns `to`.
GT_FUNCTION(0x08BBA6ACu, func_08BBA6AC, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    const u32 self = a0, to = a1, from = a2;
    Frame frame(game, 0x20u);
    const s32 count = signed_of(word(game, self + 4u) - from) >> 5;
    u32 source = from, destination = to;
    for (s32 i = 0; i < count; ++i) {
        u32 slot[8];
        for (u32 n = 0u; n < 8u; ++n) slot[n] = word(game, source + n * 4u);
        for (u32 n = 0u; n < 8u; ++n) put(game, destination + n * 4u, slot[n]);
        source += 0x20u;
        destination += 0x20u;
    }
    func_08BBA69C(game, destination, word(game, self + 4u));
    const u32 end = word(game, self + 4u);
    put(game, self + 4u, end - ((from - to) & ~0x1Fu));
}

// Fills the 0x20-byte slots [first, last) with copies of the one at `source`.
GT_FUNCTION(0x08BBA77Cu, func_08BBA77C, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    const u32 first = a0, last = a1, source = a2;
    for (u32 destination = first; destination != last; destination += 0x20u) {
        u32 slot[8];
        for (u32 n = 0u; n < 8u; ++n) slot[n] = word(game, source + n * 4u);
        put(game, destination, slot[0]);
        put(game, destination + 0x1Cu, slot[7]);
        for (u32 n = 1u; n < 7u; ++n) put(game, destination + n * 4u, slot[n]);
    }
}

// For each entry of the list at self +0xC (virtual +8 counts, virtual +0xC describes one into a stack record), looks up
// the object of the entry and calls 0x08AFCC14 on `target` with the object's float at +0x20.
GT_FUNCTION(0x08BBA8C0u, func_08BBA8C0, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    const u32 self = a0, target = a2;
    Frame frame(game, 0x30u);
    const u32 counted_list = word(game, self + 0xCu);
    const s32 count = signed_of(call_virtual(game, counted_list, 8u, {counted_list, a1}).v0);
    for (s32 i = 0; i < count; ++i) {
        const u32 list = word(game, self + 0xCu);
        call_virtual(game, list, 0xCu, {list, static_cast<u32>(i), frame.at(0x0u)});
        func_08AFCC14(game);
    }
}

// Copies the 0x20-byte slots [first, last) to `destination` (a null slot is skipped). Returns the end of the copy.
GT_FUNCTION(0x08BBAF0Cu, func_08BBAF0C, Void, (Game &game, u32 a0, u32 a1, u32 destination)) {
    const u32 first = a0, last = a1;
    for (u32 source = first; source != last; source += 0x20u) {
        if (destination != 0u) {
            u32 slot[8];
            slot[7] = word(game, source + 0x1Cu);
            for (u32 n = 0u; n < 7u; ++n) slot[n] = word(game, source + n * 4u);
            for (u32 n = 0u; n < 8u; ++n) put(game, destination + n * 4u, slot[n]);
        }
        destination += 0x20u;
    }
}

// Builds a string of `length` copies of the byte `fill` in a new node from 0x08B93B20 (+0 length, +8 zeroed, +0xC the
// characters). Returns the characters; a zero length gives the shared empty string.
GT_FUNCTION(0x08BBD2DCu, func_08BBD2DC, Word, (Game &game, u32 length, u32 a1)) {
    const u32 fill = static_cast<u32>(static_cast<s32>(static_cast<s8>(a1)));
    Frame frame(game, 0x20u);
    u32 characters = 0x08D75298u + 0xCu;
    if (length != 0u) {
        const u32 node = func_08B93B20(game, length, 0u);
        characters = node + 0xCu;
        if (length == 1u) {
            put8(game, characters, fill);
        } else {
            gt_libc_memset(game, characters, fill, length);
        }
        const u32 terminator = u8_at(game, 0x08CBF760u);
        put(game, node, length);
        put(game, node + 8u, 0u);
        put8(game, characters + length, terminator);
    }
    return characters;
}

// Destructor of a bound member call: runs the member function held at +0xC / +0x10 (bit 0: virtual; the rest: the `this`
// adjustment) on the object at +8, between the two vtables of `self`.
GT_FUNCTION(0x08BBD5F8u, func_08BBD5F8, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 flags = word(game, self + 0x10u);
    put(game, self, 0x08CC52D0u);
    const s32 adjustment = signed_of(flags) >> 1;
    const u32 object = word(game, self + 8u) + static_cast<u32>(adjustment);
    u32 function = 0u;
    if ((flags & 1u) != 0u) {
        const u32 table = word(game, object);
        function = word(game, table + word(game, self + 0xCu));
    } else {
        function = word(game, self + 0xCu);
    }
    call_pointer(game, function, {object, static_cast<u32>(adjustment)});
    put(game, self, 0x08CC52E0u);
    return 0x08CC52E0u;
}

// Unless self is busy (+4 object's +0x2C zero and 0x08906398 true) or `name` differs from the string at 0x08CA0DBC, runs
// `object`'s virtual +0xC. Returns 1 when it ran, 0 otherwise.
GT_FUNCTION(0x08BBD828u, func_08BBD828, Word, (Game &game, u32 a0, u32 a1, u32 a2)) {
    const u32 self = a0, name = a1, object = a2;
    Frame frame(game, 0x10u);
    if (word(game, word(game, self + 4u) + 0x2Cu) == 0u && func_08906398(game, self + 0x34u) != 0u) {
        return 0u;
    }
    if (gt_libc_strcmp(game, name, 0x08CA0DBCu) != 0u) {
        return 0u;
    }
    const u32 source = word(game, self + 0x18u);
    const u32 value = word(game, word(game, source + 0x48u) + 0x18u);
    call_virtual(game, object, 0xCu, {object, value, 0u});
    return 1u;
}

// Fills the 0x10-byte slots [first, last) from `source`: 0x08B957D8 takes each slot and the source, then the words at
// +4, +8 and +0xC are copied.
GT_FUNCTION(0x08BBD954u, func_08BBD954, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    const u32 first = a0, last = a1, source = a2;
    Frame frame(game, 0x20u);
    for (u32 slot = first; slot != last; slot += 0x10u) {
        func_08B957D8(game, slot, source);
        const u32 field_4 = word(game, source + 4u);
        const u32 field_8 = word(game, source + 8u);
        const u32 field_c = word(game, source + 0xCu);
        put(game, slot + 4u, field_4);
        put(game, slot + 0xCu, field_c);
        put(game, slot + 8u, field_8);
    }
}

} // namespace gt::game
