// Structured rewrites of functions from 08B93B20 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B93B20 {

using namespace gt::game::structured;

namespace {

// The slot swap shared by several of these: the inactive one of the two {value, block} slots at object+0x14 (byte +0x25 is
// the active index) takes the request's value and block. Returns the block whose destroy is still due (last weak use), or 0.
static u32 slot_release_431(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0), request = argument(ctx, 1);
    const u32 slot = object + 0x14u + (1u - u8_at(rt, object + 0x25u)) * 8u;
    const u32 block = word(rt, request + 4u);
    const u32 value = word(rt, request);
    retain_block(rt, ctx, block);
    const u32 current = word(rt, slot + 4u);
    put(rt, slot, value);
    give(ctx, current);
    if (block != current) {
        retain_block(rt, ctx, block);
        release_block(rt, ctx, word(rt, slot + 4u));
        put(rt, slot + 4u, block);
    }
    if (block == 0u || !count_down(rt, ctx, block + 4u)) return 0u;
    call_virtual(rt, ctx, block, 8u, {block});
    return count_down(rt, ctx, block + 8u) ? block : 0u;
}

} // namespace

// Allocates a string representation for `length` characters (argument 0), given the old capacity (argument 1): the capacity
// at least doubles when it grows, and large blocks are rounded up to whole pages. Returns the block.
void func_08B93B20(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 max_length = 0x3FFFFFFCu;
    u32 length = argument(ctx, 0);
    const u32 old_capacity = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    if (max_length < length) call(rt, ctx, 0x08B5ADDCu, {0x08C9F670u});
    if (old_capacity < length && length < old_capacity * 2u) length = old_capacity * 2u;
    const u32 size = length + 0x1Du;
    u32 request = length + 0xDu;
    if (size >= 0x1001u && old_capacity < length) {
        length += 0x1000u - (size & 0xFFFu);
        request = length + 0xDu;
        if (max_length < length) {
            length = max_length;
            request = 0x40000009u;
        }
    }
    u32 block = 0u;
    give(ctx, 0u);
    if (request != 0u) block = call(rt, ctx, guest::malloc, {request});
    put(rt, block + 4u, length);
}

// Looks up the string at [argument 1] in the binary tree of the container (argument 0: header node at +4, root at +8; node
// text at +0x10, its length at text-0xC). Returns the matching node, or the header when the key is not there.
void func_08B93D94(Runtime &rt, AllegrexContext &ctx) {
    const u32 container = argument(ctx, 0), key_reference = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 header = container + 4u;
    u32 found = header;
    u32 node = word(rt, container + 8u);
    if (node != 0u) {
        const u32 key = word(rt, key_reference);
        do {
            const u32 node_length = word(rt, word(rt, node + 0x10u) - 0xCu);
            const u32 key_length = word(rt, key - 0xCu);
            const u32 shorter = key_length < node_length ? key_length : node_length;
            u32 order = call(rt, ctx, guest::memcmp, {word(rt, node + 0x10u), key, shorter});
            if (order == 0u) order = node_length - key_length;
            if (signed_of(order) < 0) {
                node = word(rt, node + 0xCu);
            } else {
                found = node;
                node = word(rt, node + 8u);
            }
        } while (node != 0u);
    }
    u32 result = header;
    if (found != header) {
        const u32 key = word(rt, key_reference);
        const u32 key_length = word(rt, key - 0xCu);
        const u32 text = word(rt, found + 0x10u);
        const u32 node_length = word(rt, text - 0xCu);
        const u32 shorter = node_length < key_length ? node_length : key_length;
        u32 order = call(rt, ctx, guest::memcmp, {key, word(rt, found + 0x10u), shorter});
        if (order == 0u) order = key_length - node_length;
        if (signed_of(order) >= 0) result = found;
    }
    give(ctx, result);
}

// Calls 0x08B943A0 on the object (offset, argument 2, count), then writes `count` bytes from `source` (argument 3) at
// [object] + offset. Returns the object.
void func_08B94540(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0), offset = argument(ctx, 1), third = argument(ctx, 2);
    const u32 source = argument(ctx, 3), count = argument(ctx, 4);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x08B943A0u, {object, offset, third, count});
    if (count != 0u) {
        const u32 destination = word(rt, object) + offset;
        if (count == 1u) {
            put8(rt, destination, u8_at(rt, source));
        } else {
            call(rt, ctx, guest::memcpy, {destination, source, count});
        }
    }
    give(ctx, object);
}

// Appends `count` characters at `chars` to the string (argument 0; length at text-0xC, capacity -8, shares -4), making room
// first when it is too small or shared. `chars` may point into the string itself. Returns the string.
void func_08B952A8(Runtime &rt, AllegrexContext &ctx) {
    const u32 string = argument(ctx, 0);
    u32 chars = argument(ctx, 1);
    const u32 count = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    if (count != 0u) {
        u32 text = word(rt, string);
        const u32 length = word(rt, text - 0xCu);
        u32 capacity;
        if (0x3FFFFFFCu - length < count) {
            capacity = call(rt, ctx, 0x08B5ADDCu, {0x08C9F710u});
        } else {
            capacity = word(rt, text - 8u);
        }
        const u32 total = count + length;
        if (capacity < total || s32_at(rt, text - 4u) > 0) {
            if (chars < text || text + length < chars) {
                call(rt, ctx, 0x08B951FCu, {string, total});
                text = word(rt, string);
            } else {
                const u32 offset = chars - text;
                call(rt, ctx, 0x08B951FCu, {string, total});
                text = word(rt, string);
                chars = text + offset;
            }
        }
        const u32 end = text + word(rt, text - 0xCu);
        if (count == 1u) {
            put8(rt, end, u8_at(rt, chars));
        } else {
            call(rt, ctx, guest::memcpy, {end, chars, count});
        }
        text = word(rt, string);
        put(rt, text - 4u, 0u);
        put(rt, text - 0xCu, total);
        put8(rt, text + total, u8_at(rt, 0x08CBF760u));
    }
    give(ctx, string);
}

// Once-only setup of the static object at 0x08D752A8, behind the guard byte at 0x08D750F0. Returns the object.
void func_08B95E40(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 guard = 0x08D750F0u, object = 0x08D752A8u, name = 0x08D752B4u;
    GuestFrame frame(ctx, 0x10u);
    if (s8_at(rt, guard) == 0 && call(rt, ctx, 0x08B6441Cu, {guard}) != 0u) {
        put(rt, object + 8u, 0x08CBF670u);
        put(rt, object + 4u, name);
        put(rt, object, 0u);
        call(rt, ctx, 0x08B64494u, {guard, name});
    }
    give(ctx, object);
}

// Passes the pointer at +8 (with the word at +0x10) to 0x08AF771C and 0x08AF6D14; when the latter returns 0, ends in
// 0x08AF7B0C(pointer, -1).
void func_08B975B8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    u32 target;
    bool finish = false;
    {
        GuestFrame frame(ctx, 0x10u);
        give(ctx, self);
        target = word(rt, self + 8u);
        if (target != 0u) {
            call(rt, ctx, 0x08AF771Cu, {target, word(rt, self + 0x10u)});
            finish = call(rt, ctx, 0x08AF6D14u, {target}) == 0u;
        }
    }
    if (finish) tail_call(ctx, 0x08AF7B0Cu, {target, 0xFFFFFFFFu});
}

// Puts the request (argument 1: value, block) in the object's inactive slot and releases the request's block.
void func_08B97DE0(Runtime &rt, AllegrexContext &ctx) {
    u32 dead;
    {
        GuestFrame frame(ctx, 0x10u);
        dead = slot_release_431(rt, ctx);
    }
    if (dead != 0u) {
        const u32 table = word(rt, dead);
        give(ctx, table);
        tail_call(ctx, word(rt, table + 0xCu), {dead});
    }
}

// Puts the request (argument 1: value, block) in the object's inactive slot and releases the request's block.
void func_08B97F58(Runtime &rt, AllegrexContext &ctx) {
    u32 dead;
    {
        GuestFrame frame(ctx, 0x10u);
        dead = slot_release_431(rt, ctx);
    }
    if (dead != 0u) {
        const u32 table = word(rt, dead);
        give(ctx, table);
        tail_call(ctx, word(rt, table + 0xCu), {dead});
    }
}

// Puts the request (argument 1: value, block) in the object's inactive slot and releases the request's block.
void func_08B997FC(Runtime &rt, AllegrexContext &ctx) {
    u32 dead;
    {
        GuestFrame frame(ctx, 0x10u);
        dead = slot_release_431(rt, ctx);
    }
    if (dead != 0u) {
        const u32 table = word(rt, dead);
        give(ctx, table);
        tail_call(ctx, word(rt, table + 0xCu), {dead});
    }
}

// Destroys the 12-byte entries of the object at argument 1 (48 from +0x124, then 24 from +4), last to first, through
// 0x08AC26B4(entry + 8), and ends in 0x08B64654(object). Nothing for a null object.
void func_08B9AC68(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 1);
    if (object == 0u) return;
    {
        GuestFrame frame(ctx, 0x20u);
        const u32 second = object + 0x124u;
        const u32 first = object + 4u;
        give(ctx, first);
        if (second != 0u) {
            u32 entry = object + 0x364u;
            if (second != entry) {
                for (u32 left = 0x30u; left != 0u; --left) {
                    entry -= 0xCu;
                    call(rt, ctx, 0x08AC26B4u, {entry + 8u});
                }
            }
            give(ctx, first);
        }
        if (first != 0u && first != second) {
            u32 entry = second;
            for (u32 left = 0x18u; left != 0u; --left) {
                entry -= 0xCu;
                call(rt, ctx, 0x08AC26B4u, {entry + 8u});
            }
        }
    }
    tail_call(ctx, 0x08B64654u, {object});
}

// Clone: allocates an 8-byte object with vtable 0x08CC02C0 and copies the float at +4. Returns the new object.
void func_08B9EE80(Runtime &rt, AllegrexContext &ctx) {
    const u32 source = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 copy = call(rt, ctx, 0x08B62344u, {8u});
    put(rt, copy, 0x08CC02C0u);
    put(rt, copy + 4u, word(rt, source + 4u));
}

// Constructor of the object at argument 0: allocates a 0x10-byte block, clears it and attaches it through 0x08B9D388, then
// sets the byte at +8. Returns the object.
void func_08B9FCD0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 block = call(rt, ctx, 0x08B62344u, {0x10u});
    call(rt, ctx, 0x08B9FC30u, {block});
    put(rt, block + 8u, 0u);
    put(rt, block + 4u, 0u);
    put(rt, block, 0u);
    put(rt, block + 0xCu, 0u);
    put(rt, self, 0u);
    put(rt, self + 4u, 0u);
    put8(rt, self + 8u, 0u);
    call(rt, ctx, 0x08B9D388u, {self, block, 0u});
    put8(rt, self + 8u, 1u);
    give(ctx, self);
}

} // namespace st_08B93B20
} // namespace gt::game

GT_DECOMP(0x08B93B20u, gt::game::st_08B93B20::func_08B93B20, gt::ReturnKind::Word);
GT_DECOMP(0x08B93D94u, gt::game::st_08B93B20::func_08B93D94, gt::ReturnKind::Word);
GT_DECOMP(0x08B94540u, gt::game::st_08B93B20::func_08B94540, gt::ReturnKind::Word);
GT_DECOMP(0x08B952A8u, gt::game::st_08B93B20::func_08B952A8, gt::ReturnKind::Word);
GT_DECOMP(0x08B95E40u, gt::game::st_08B93B20::func_08B95E40, gt::ReturnKind::Word);
GT_DECOMP(0x08B975B8u, gt::game::st_08B93B20::func_08B975B8, gt::ReturnKind::Word);
GT_DECOMP(0x08B97DE0u, gt::game::st_08B93B20::func_08B97DE0, gt::ReturnKind::Word);
GT_DECOMP(0x08B97F58u, gt::game::st_08B93B20::func_08B97F58, gt::ReturnKind::Word);
GT_DECOMP(0x08B997FCu, gt::game::st_08B93B20::func_08B997FC, gt::ReturnKind::Word);
GT_DECOMP(0x08B9AC68u, gt::game::st_08B93B20::func_08B9AC68, gt::ReturnKind::Word);
GT_DECOMP(0x08B9EE80u, gt::game::st_08B93B20::func_08B9EE80, gt::ReturnKind::Word);
GT_DECOMP(0x08B9FCD0u, gt::game::st_08B93B20::func_08B9FCD0, gt::ReturnKind::Word);
