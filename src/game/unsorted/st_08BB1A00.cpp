// Structured rewrites of functions from 08BB1A00 on, in address order (each was a register-style body before; same address, same behaviour).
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

// Sift-down of a binary heap of words at `base`: the larger child moves up into the hole until the bottom, then 0x08BB191C
// sifts `value` up from there. `compare(a, b)` non-zero picks b, the left child.
void func_08BB1A00(Runtime &rt, AllegrexContext &ctx) {
    const u32 base = argument(ctx, 0), top = argument(ctx, 1), length = argument(ctx, 2), value = argument(ctx, 3);
    const u32 compare = argument(ctx, 4);
    u32 hole = top;
    {
        GuestFrame frame(ctx, 0x30u);
        u32 child = top * 2u + 2u;
        give(ctx, top * 2u);
        while (signed_of(child) < signed_of(length)) {
            if (call_pointer(rt, ctx, compare, {word(rt, base + child * 4u), word(rt, base + child * 4u - 4u)}) != 0u) {
                --child;
            }
            const u32 moved = word(rt, base + child * 4u);
            give(ctx, moved);
            put(rt, base + hole * 4u, moved);
            hole = child;
            child = child * 2u + 2u;
        }
        if (child == length) {
            // Only a left child at the end.
            give(ctx, base + child * 4u);
            put(rt, base + hole * 4u, word(rt, base + child * 4u - 4u));
            hole = child - 1u;
        }
    }
    tail_call(ctx, 0x08BB191Cu, {base, hole, top, value, compare});
}

// for_each over an array [first, last) of intrusive pointers: `function` gets a counted copy of each, which is dropped
// afterwards. Returns `function`.
void func_08BB27BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0), last = argument(ctx, 1), function = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    for (u32 cursor = first; cursor != last; cursor += 4u) {
        const u32 element = word(rt, cursor);
        put(rt, frame.at(0x0u), element);
        if (element != 0u) put(rt, element + 0x10u, word(rt, element + 0x10u) + 1u);
        call_pointer(rt, ctx, function, {frame.at(0x0u)});
        drop_reference_142(rt, ctx, word(rt, frame.at(0x0u)), frame.at(0x4u));
    }
    give(ctx, function);
}

// for_each over the nodes [first, last) of a container stepped by 0x08B5F16C: `function` gets a counted copy of the
// intrusive pointer at node +0x10, which is dropped afterwards. Returns `function`.
void func_08BB295C(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0), last = argument(ctx, 1), function = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    for (u32 node = first; node != last; node = call(rt, ctx, 0x08B5F16Cu, {node})) {
        const u32 element = word(rt, node + 0x10u);
        put(rt, frame.at(0x0u), element);
        if (element != 0u) put(rt, element + 0x10u, word(rt, element + 0x10u) + 1u);
        call_pointer(rt, ctx, function, {frame.at(0x0u)});
        drop_reference_142(rt, ctx, word(rt, frame.at(0x0u)), frame.at(0x4u));
    }
    give(ctx, function);
}

// Erases a range of 0x20-byte slots from the vector at `self` (end at +4): the slots from `from` on move down to `to`,
// the leftover tail goes to 0x08BBA69C and the end drops. Returns `to`.
void func_08BBA6AC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0), to = argument(ctx, 1), from = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    const s32 count = signed_of(word(rt, self + 4u) - from) >> 5;
    u32 source = from, destination = to;
    for (s32 i = 0; i < count; ++i) {
        u32 slot[8];
        for (u32 n = 0u; n < 8u; ++n) slot[n] = word(rt, source + n * 4u);
        for (u32 n = 0u; n < 8u; ++n) put(rt, destination + n * 4u, slot[n]);
        source += 0x20u;
        destination += 0x20u;
    }
    call(rt, ctx, 0x08BBA69Cu, {destination, word(rt, self + 4u), frame.at(0x0u)});
    const u32 end = word(rt, self + 4u);
    put(rt, self + 4u, end - ((from - to) & ~0x1Fu));
    give(ctx, to);
}

// Fills the 0x20-byte slots [first, last) with copies of the one at `source`.
void func_08BBA77C(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0), last = argument(ctx, 1), source = argument(ctx, 2);
    for (u32 destination = first; destination != last; destination += 0x20u) {
        u32 slot[8];
        for (u32 n = 0u; n < 8u; ++n) slot[n] = word(rt, source + n * 4u);
        put(rt, destination, slot[0]);
        put(rt, destination + 0x1Cu, slot[7]);
        for (u32 n = 1u; n < 7u; ++n) put(rt, destination + n * 4u, slot[n]);
        give(ctx, slot[7]);
    }
}

// For each entry of the list at self +0xC (virtual +8 counts, virtual +0xC describes one into a stack record), looks up
// the object of the entry and calls 0x08AFCC14 on `target` with the object's float at +0x20.
void func_08BBA8C0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0), target = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    const u32 counted_list = word(rt, self + 0xCu);
    const s32 count = signed_of(call_virtual(rt, ctx, counted_list, 8u, {counted_list}));
    for (s32 i = 0; i < count; ++i) {
        const u32 list = word(rt, self + 0xCu);
        call_virtual(rt, ctx, list, 0xCu, {list, static_cast<u32>(i), frame.at(0x0u)});
        const u32 owner = word(rt, self + 8u);
        const s32 index = s16_at(rt, frame.at(0x0u));
        const u32 entry_value = word(rt, frame.at(0x8u));
        const u32 element = word(rt, owner + 0x30u) + static_cast<u32>(index) * 48u;
        const s32 object_index = s16_at(rt, element + 0x2Cu);
        const u32 objects = word(rt, owner + 0xA4u);
        const u32 object = word(rt, objects + static_cast<u32>(object_index) * 4u);
        call(rt, ctx, 0x08AFCC14u, {target, entry_value, 0u, 1u}, {float_at(rt, object + 0x20u)});
    }
}

// Copies the 0x20-byte slots [first, last) to `destination` (a null slot is skipped). Returns the end of the copy.
void func_08BBAF0C(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0), last = argument(ctx, 1);
    u32 destination = argument(ctx, 2);
    for (u32 source = first; source != last; source += 0x20u) {
        if (destination != 0u) {
            u32 slot[8];
            slot[7] = word(rt, source + 0x1Cu);
            for (u32 n = 0u; n < 7u; ++n) slot[n] = word(rt, source + n * 4u);
            for (u32 n = 0u; n < 8u; ++n) put(rt, destination + n * 4u, slot[n]);
        }
        destination += 0x20u;
    }
    give(ctx, destination);
}

// Builds a string of `length` copies of the byte `fill` in a new node from 0x08B93B20 (+0 length, +8 zeroed, +0xC the
// characters). Returns the characters; a zero length gives the shared empty string.
void func_08BBD2DC(Runtime &rt, AllegrexContext &ctx) {
    const u32 length = argument(ctx, 0);
    const u32 fill = static_cast<u32>(static_cast<s32>(static_cast<s8>(argument(ctx, 1))));
    GuestFrame frame(ctx, 0x20u);
    u32 characters = 0x08D75298u + 0xCu;
    if (length != 0u) {
        const u32 node = call(rt, ctx, 0x08B93B20u, {length, 0u});
        characters = node + 0xCu;
        if (length == 1u) {
            put8(rt, characters, fill);
        } else {
            call(rt, ctx, guest::memset, {characters, fill, length});
        }
        const u32 terminator = u8_at(rt, 0x08CBF760u);
        put(rt, node, length);
        put(rt, node + 8u, 0u);
        put8(rt, characters + length, terminator);
    }
    give(ctx, characters);
}

// Destructor of a bound member call: runs the member function held at +0xC / +0x10 (bit 0: virtual; the rest: the `this`
// adjustment) on the object at +8, between the two vtables of `self`.
void func_08BBD5F8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 flags = word(rt, self + 0x10u);
    put(rt, self, 0x08CC52D0u);
    const s32 adjustment = signed_of(flags) >> 1;
    const u32 object = word(rt, self + 8u) + static_cast<u32>(adjustment);
    u32 function = 0u;
    if ((flags & 1u) != 0u) {
        const u32 table = word(rt, object);
        function = word(rt, table + word(rt, self + 0xCu));
    } else {
        function = word(rt, self + 0xCu);
    }
    call_pointer(rt, ctx, function, {object, static_cast<u32>(adjustment)});
    put(rt, self, 0x08CC52E0u);
    give(ctx, 0x08CC52E0u);
}

// Unless self is busy (+4 object's +0x2C zero and 0x08906398 true) or `name` differs from the string at 0x08CA0DBC, runs
// `object`'s virtual +0xC. Returns 1 when it ran, 0 otherwise.
void func_08BBD828(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0), name = argument(ctx, 1), object = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    if (word(rt, word(rt, self + 4u) + 0x2Cu) == 0u && call(rt, ctx, 0x08906398u, {self + 0x34u}) != 0u) {
        give(ctx, 0u);
        return;
    }
    if (call(rt, ctx, guest::strcmp, {name, 0x08CA0DBCu}) != 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 source = word(rt, self + 0x18u);
    const u32 value = word(rt, word(rt, source + 0x48u) + 0x18u);
    call_virtual(rt, ctx, object, 0xCu, {object, value, 0u});
    give(ctx, 1u);
}

// Fills the 0x10-byte slots [first, last) from `source`: 0x08B957D8 takes each slot and the source, then the words at
// +4, +8 and +0xC are copied.
void func_08BBD954(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0), last = argument(ctx, 1), source = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    for (u32 slot = first; slot != last; slot += 0x10u) {
        call(rt, ctx, 0x08B957D8u, {slot, source});
        const u32 field_4 = word(rt, source + 4u);
        const u32 field_8 = word(rt, source + 8u);
        const u32 field_c = word(rt, source + 0xCu);
        put(rt, slot + 4u, field_4);
        put(rt, slot + 0xCu, field_c);
        put(rt, slot + 8u, field_8);
        give(ctx, field_c);
    }
}

} // namespace st_08BB1A00
} // namespace gt::game

GT_DECOMP(0x08BB1A00u, gt::game::st_08BB1A00::func_08BB1A00, gt::ReturnKind::Word);
GT_DECOMP(0x08BB27BCu, gt::game::st_08BB1A00::func_08BB27BC, gt::ReturnKind::Word);
GT_DECOMP(0x08BB295Cu, gt::game::st_08BB1A00::func_08BB295C, gt::ReturnKind::Word);
GT_DECOMP(0x08BBA6ACu, gt::game::st_08BB1A00::func_08BBA6AC, gt::ReturnKind::Word);
GT_DECOMP(0x08BBA77Cu, gt::game::st_08BB1A00::func_08BBA77C, gt::ReturnKind::Word);
GT_DECOMP(0x08BBA8C0u, gt::game::st_08BB1A00::func_08BBA8C0, gt::ReturnKind::Word);
GT_DECOMP(0x08BBAF0Cu, gt::game::st_08BB1A00::func_08BBAF0C, gt::ReturnKind::Word);
GT_DECOMP(0x08BBD2DCu, gt::game::st_08BB1A00::func_08BBD2DC, gt::ReturnKind::Word);
GT_DECOMP(0x08BBD5F8u, gt::game::st_08BB1A00::func_08BBD5F8, gt::ReturnKind::Word);
GT_DECOMP(0x08BBD828u, gt::game::st_08BB1A00::func_08BBD828, gt::ReturnKind::Word);
GT_DECOMP(0x08BBD954u, gt::game::st_08BB1A00::func_08BBD954, gt::ReturnKind::Word);
