// Structured rewrites of functions from 08BA9338 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BA9338 {

using namespace gt::game::structured;

// Copy-constructs the shared pointers (8 bytes each) of [first, last) at `destination`; a null cursor only skips its source.
// Returns the destination cursor past the last one.
void func_08BA9338(Runtime &rt, AllegrexContext &ctx) {
    const u32 last = argument(ctx, 1);
    u32 cursor = argument(ctx, 2);
    for (u32 source = argument(ctx, 0); source != last; source += 8u, cursor += 8u) {
        if (cursor == 0u) continue;
        put(rt, cursor, word(rt, source));
        const u32 block = word(rt, source + 4u);
        put(rt, cursor + 4u, block);
        retain_block(rt, ctx, block);
    }
    give(ctx, cursor);
}

// Erases the shared pointers [first, last) from the vector (a0 = vector, a1 = first, a2 = last): the tail is assigned down,
// the leftovers destroyed and the end moved back. Returns first.
void func_08BA9710(Runtime &rt, AllegrexContext &ctx) {
    const u32 vector = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 last = argument(ctx, 2);
    GuestFrame frame(ctx, 0x50u);
    u32 destination = first;
    u32 end = word(rt, vector + 4u);
    const s32 count = signed_of(end - last) >> 3;
    if (count > 0) {
        u32 source = last;
        for (s32 index = 0; index != count; ++index, source += 8u, destination += 8u) {
            const u32 pointer = word(rt, source);
            const u32 previous = word(rt, destination + 4u);
            put(rt, destination, pointer);
            const u32 block = word(rt, source + 4u);
            if (block == previous) continue;
            retain_block(rt, ctx, block);
            release_block(rt, ctx, word(rt, destination + 4u));
            put(rt, destination + 4u, block);
        }
        end = word(rt, vector + 4u);
    }
    call(rt, ctx, 0x08BA8FB0u, {destination, end, frame.at(0u)});
    put(rt, vector + 4u, word(rt, vector + 4u) - ((last - first) & ~7u));
    give(ctx, first);
}

// Fills the 0xAC-byte rows of [first, end) from one value (a2): its first 0xA4 bytes and the word at +0xA8.
// Returns the value's word at +0xA0 when any row was written.
void func_08BAA70C(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0);
    const u32 end = argument(ctx, 1);
    const u32 value = argument(ctx, 2);
    for (u32 row = first; row != end; row += 0xACu) {
        for (u32 offset = 0u; offset < 0xA0u; offset += 0x10u) {
            const u32 word0 = word(rt, value + offset);
            const u32 word1 = word(rt, value + offset + 4u);
            const u32 word2 = word(rt, value + offset + 8u);
            const u32 word3 = word(rt, value + offset + 0xCu);
            put(rt, row + offset, word0);
            put(rt, row + offset + 4u, word1);
            put(rt, row + offset + 8u, word2);
            put(rt, row + offset + 0xCu, word3);
        }
        const u32 field_A0 = word(rt, value + 0xA0u);
        put(rt, row + 0xA0u, field_A0);
        put(rt, row + 0xA8u, word(rt, value + 0xA8u));
        give(ctx, field_A0);
    }
}

// Copy-constructs the 0xAC-byte objects of [first, last) at `destination` (vtable 0x08CC3528 at +0xA4); a null slot only
// skips its source. Either side may be unaligned. Returns the destination cursor past the last one.
void func_08BAABC8(Runtime &rt, AllegrexContext &ctx) {
    const u32 last = argument(ctx, 1);
    u32 slot = argument(ctx, 2);
    for (u32 source = argument(ctx, 0); source != last; source += 0xACu, slot += 0xACu) {
        if (slot == 0u) continue;
        for (u32 offset = 0u; offset < 0xA0u; offset += 0x10u) {
            const u32 word0 = word(rt, source + offset);
            const u32 word1 = word(rt, source + offset + 4u);
            const u32 word2 = word(rt, source + offset + 8u);
            const u32 word3 = word(rt, source + offset + 0xCu);
            put_unaligned(rt, slot + offset, word0);
            put_unaligned(rt, slot + offset + 4u, word1);
            put_unaligned(rt, slot + offset + 8u, word2);
            put_unaligned(rt, slot + offset + 0xCu, word3);
        }
        put_unaligned(rt, slot + 0xA0u, word(rt, source + 0xA0u));
        const u32 field_A8 = word(rt, source + 0xA8u);
        put(rt, slot + 0xA4u, 0x08CC3528u);
        put(rt, slot + 0xA8u, field_A8);
    }
    give(ctx, slot);
}

// Adds the result of 0x08894D88 to the signed byte at a1.
void func_08BABCBC(Runtime &rt, AllegrexContext &ctx) {
    const u32 target = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const s32 value = s8_at(rt, target);
    const u32 amount = call(rt, ctx, 0x08894D88u, {argument(ctx, 0), target});
    put8(rt, target, static_cast<u32>(value) + amount);
}

// Adds the result of 0x08894D88 to the signed byte at a1 (same code as 0x08BABCBC).
void func_08BABCF4(Runtime &rt, AllegrexContext &ctx) {
    const u32 target = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const s32 value = s8_at(rt, target);
    const u32 amount = call(rt, ctx, 0x08894D88u, {argument(ctx, 0), target});
    put8(rt, target, static_cast<u32>(value) + amount);
}

// Calls 0x08961EF0 with the arguments rotated, the callback 0x0889B6B0 and, on the stack, a copy of the shared pointer at
// t3; the copy is released afterwards.
void func_08BAC9EC(Runtime &rt, AllegrexContext &ctx) {
    const u32 pair = argument(ctx, 7);
    GuestFrame frame(ctx, 0x30u);
    const u32 block = word(rt, pair + 4u);
    put(rt, frame.at(0x10u), word(rt, pair));
    put(rt, frame.at(0x14u), block);
    retain_block(rt, ctx, block);
    put(rt, frame.at(0u), frame.at(0x10u));
    give(ctx, frame.at(0x10u));
    call(rt, ctx, 0x08961EF0u,
         {argument(ctx, 1), argument(ctx, 2), argument(ctx, 3), argument(ctx, 4), 0x0889B6B0u, argument(ctx, 0), argument(ctx, 5),
          argument(ctx, 6)});
    release_block(rt, ctx, word(rt, frame.at(0x14u)));
}

// Destructor: destroys the four 0xC-byte members ending at +0x144 and the four 0x1C-byte members ending at +0x114, last
// first, and leaves the base vtables.
void func_08BAE598(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    put(rt, self, 0x08CC2CB8u);
    put(rt, self + 4u, 0x08CC2DDCu);
    const u32 small_members = self + 0x114u;
    if (small_members != 0u) {
        u32 member = self + 0x144u;
        for (u32 left = 4u; left != 0u; --left) {
            member -= 0xCu;
            call_virtual(rt, ctx, member, 0u, {member});
        }
    }
    const u32 large_members = self + 0xA4u;
    if (large_members != 0u) {
        u32 member = small_members;
        for (u32 left = 4u; left != 0u; --left) {
            member -= 0x1Cu;
            call_virtual(rt, ctx, member, 0u, {member});
        }
    }
    put(rt, self, 0x08CBF428u);
    put(rt, self + 4u, 0x08CC16A0u);
}

// Runs the member function stored at +0x28..+0x34 of a0 while holding the shared block at +0x2C; then, unless the flags (and
// a1's word at +0xA8) say otherwise, shuts down the object at +8.
void func_08BAF270(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 state = argument(ctx, 1);
    u32 keeper = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        keeper = word(rt, self + 0x2Cu);
        retain_block(rt, ctx, keeper);
        const u32 selector = word(rt, self + 0x34u);
        put8(rt, self + 0xCu, 1u);
        put8(rt, self + 0xEu, 0u);
        const u32 base = word(rt, self + 0x28u);
        const u32 adjusted = base + static_cast<u32>(signed_of(selector) >> 1);
        u32 method = 0u;
        if ((selector & 1u) != 0u)
            method = word(rt, word(rt, adjusted) + word(rt, self + 0x30u));
        else
            method = word(rt, self + 0x30u);
        call_pointer(rt, ctx, method, {adjusted, selector, base});

        if ((word(rt, state + 0xA8u) != 0u || u8_at(rt, self + 0xDu) == 0u) && u8_at(rt, self + 0xEu) == 0u) {
            const u32 object = word(rt, self + 8u);
            call_virtual(rt, ctx, object, 0xCu, {object, 0u});
            call(rt, ctx, 0x08AC05F4u, {self});
            put(rt, self + 8u, 0u);
        }

        if (keeper == 0u || !count_down(rt, ctx, keeper + 4u)) return;
        call_virtual(rt, ctx, keeper, 8u, {keeper});
        if (!count_down(rt, ctx, keeper + 8u)) return;
    }
    tail_call(ctx, word(rt, word(rt, keeper) + 0xCu), {keeper});
}

// Runs the member function stored at +0x28..+0x34 of a0 while holding the shared block at +0x2C. Returns the word the call
// left at +0x1C (cleared before it).
void func_08BAF588(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 keeper = word(rt, self + 0x2Cu);
    retain_block(rt, ctx, keeper);
    const u32 selector = word(rt, self + 0x34u);
    put8(rt, self + 0xEu, 0u);
    put(rt, self + 0x1Cu, 0u);
    const u32 base = word(rt, self + 0x28u);
    const u32 adjusted = base + static_cast<u32>(signed_of(selector) >> 1);
    u32 method = 0u;
    if ((selector & 1u) != 0u)
        method = word(rt, word(rt, adjusted) + word(rt, self + 0x30u));
    else
        method = word(rt, self + 0x30u);
    call_pointer(rt, ctx, method, {adjusted, selector, base});
    const u32 result = word(rt, self + 0x1Cu);
    release_block(rt, ctx, keeper);
    give(ctx, result);
}

// Inserts a node for *value (a3: string, then a counted pointer) into the tree at a0, next to `position` (a2); a1 forces
// the left side, else the strings decide. Returns the new node.
void func_08BAF828(Runtime &rt, AllegrexContext &ctx) {
    const u32 tree = argument(ctx, 0);
    const u32 force_left = argument(ctx, 1);
    const u32 position = argument(ctx, 2);
    const u32 value = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    const u32 header = tree + 4u;
    u32 insert_left = 1u;
    if (force_left == 0u && position != header) {
        const u32 text = word(rt, value);
        const u32 other = word(rt, position + 0x10u);
        const u32 length = word(rt, text - 0xCu);
        const u32 other_length = word(rt, other - 0xCu);
        s32 order = signed_of(
            call(rt, ctx, guest::memcmp, {text, other, other_length < length ? other_length : length, value}));
        if (order == 0) order = signed_of(length - other_length);
        if (order >= 0) insert_left = 0u;
    }
    const u32 node = call(rt, ctx, guest::malloc, {0x1Cu});
    const u32 entry = node + 0x10u;
    if (entry != 0u) {
        call(rt, ctx, 0x08B9432Cu, {entry, value});
        const u32 block = word(rt, value + 8u);
        const u32 pointer = word(rt, value + 4u);
        put(rt, node + 0x18u, block);
        put(rt, node + 0x14u, pointer);
        if (block != 0u) count_up(rt, ctx, block + 8u);
    }
    call(rt, ctx, 0x08B5F2B8u, {insert_left, node, position, header});
    put(rt, tree + 0x14u, word(rt, tree + 0x14u) + 1u);
    give(ctx, node);
}

// Inserts *value (a2) before `position` (a1) in the vector of words at a0 {begin, end, capacity}, growing it when full.
void func_08BB13D4(Runtime &rt, AllegrexContext &ctx) {
    const u32 vector = argument(ctx, 0);
    const u32 position = argument(ctx, 1);
    const u32 value = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    u32 end = word(rt, vector + 4u);
    if (end != word(rt, vector + 8u)) {
        if (end != 0u) {
            put(rt, end, word(rt, end - 4u));
            end = word(rt, vector + 4u);
        }
        const u32 moved = (end - 4u - position) & ~3u;
        put(rt, vector + 4u, end + 4u);
        const u32 inserted = word(rt, value);
        call(rt, ctx, guest::memmove, {end - moved, position, moved});
        put(rt, position, inserted);
        return;
    }
    const u32 size = static_cast<u32>(signed_of(end - word(rt, vector)) >> 2);
    if (size == 0x3FFFFFFFu) call(rt, ctx, 0x08B5ADDCu, {0x08CA0A30u});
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
    if (allocate) block = call(rt, ctx, guest::malloc, {bytes});
    const u32 slot = call(rt, ctx, 0x08BB13A4u, {word(rt, vector), position, block, frame.at(2u)});
    if (slot != 0u) put(rt, slot, word(rt, value));
    const u32 new_end = call(rt, ctx, 0x08BB13A4u, {position, word(rt, vector + 4u), slot + 4u, frame.at(1u)});
    call(rt, ctx, 0x08BB1314u, {word(rt, vector), word(rt, vector + 4u), frame.at(0u)});
    const u32 old_begin = word(rt, vector);
    if (old_begin != 0u) call(rt, ctx, guest::free, {old_begin});
    put(rt, vector + 8u, block + bytes);
    put(rt, vector + 4u, new_end);
    put(rt, vector, block);
    give(ctx, block + bytes);
}

} // namespace st_08BA9338
} // namespace gt::game

GT_DECOMP(0x08BA9338u, gt::game::st_08BA9338::func_08BA9338, gt::ReturnKind::Word);
GT_DECOMP(0x08BA9710u, gt::game::st_08BA9338::func_08BA9710, gt::ReturnKind::Word);
GT_DECOMP(0x08BAA70Cu, gt::game::st_08BA9338::func_08BAA70C, gt::ReturnKind::Word);
GT_DECOMP(0x08BAABC8u, gt::game::st_08BA9338::func_08BAABC8, gt::ReturnKind::Word);
GT_DECOMP(0x08BABCBCu, gt::game::st_08BA9338::func_08BABCBC, gt::ReturnKind::Word);
GT_DECOMP(0x08BABCF4u, gt::game::st_08BA9338::func_08BABCF4, gt::ReturnKind::Word);
GT_DECOMP(0x08BAC9ECu, gt::game::st_08BA9338::func_08BAC9EC, gt::ReturnKind::Word);
GT_DECOMP(0x08BAE598u, gt::game::st_08BA9338::func_08BAE598, gt::ReturnKind::Void);
GT_DECOMP(0x08BAF270u, gt::game::st_08BA9338::func_08BAF270, gt::ReturnKind::Void);
GT_DECOMP(0x08BAF588u, gt::game::st_08BA9338::func_08BAF588, gt::ReturnKind::Word);
GT_DECOMP(0x08BAF828u, gt::game::st_08BA9338::func_08BAF828, gt::ReturnKind::Word);
GT_DECOMP(0x08BB13D4u, gt::game::st_08BA9338::func_08BB13D4, gt::ReturnKind::Word);
