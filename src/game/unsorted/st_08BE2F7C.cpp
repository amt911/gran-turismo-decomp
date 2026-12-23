// Structured rewrites of functions from 08BE2F7C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BE2F7C {

using namespace gt::game::structured;

namespace {

// Copy-assigns a shared pointer pair (value, control block); true when the control block changed.
static bool assign_pair_884(Runtime &rt, AllegrexContext &ctx, u32 pair, u32 value, u32 block) {
    const u32 old_block = word(rt, pair + 4u);
    put(rt, pair, value);
    if (block == old_block) return false;
    retain_block(rt, ctx, block);
    release_block(rt, ctx, word(rt, pair + 4u));
    put(rt, pair + 4u, block);
    return true;
}
// Assigns the temporary pair to `pair`, then releases the temporary.
static void take_pair_884(Runtime &rt, AllegrexContext &ctx, u32 pair, u32 temporary) {
    const u32 value = word(rt, temporary);
    u32 block = word(rt, temporary + 4u);
    if (assign_pair_884(rt, ctx, pair, value, block)) block = word(rt, temporary + 4u);
    release_block(rt, ctx, block);
}
// Drops one use of a string (header 0xC bytes before its characters); the shared empty one is left alone.
static void release_string_884(Runtime &rt, AllegrexContext &ctx, u32 characters, u32 allocator) {
    const u32 header = characters - 0xCu;
    if (header == 0x08D75298u) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {characters - 4u, 0xFFFFFFFFu})) > 0) return;
    call(rt, ctx, 0x08B93554u, {header, allocator});
}

} // namespace

// Update step of an object (a0): after the virtual at +0xC, the state at +4 (0, 0xA1, 0xB3 or 0xCD) selects the work.
// A shared copy of the object is held on the stack meanwhile and released at the end.
void func_08BE2F7C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x70u);
    const u32 copy = frame.at(0x30u);
    call(rt, ctx, 0x08BE1528u, {copy, self});
    call_virtual(rt, ctx, self, 0xCu, {self, 0u});
    const u32 state = word(rt, self + 4u);
    if (state == 0xA1u) {
        const u32 owner = word(rt, self + 8u);
        if (word(rt, owner + 0xA8u) != 0u) {
            give(ctx, owner + 0xA8u);
        } else {
            put(rt, self + 0x68u, word(rt, owner + 0xB8u));
            const u32 found = call(rt, ctx, 0x089624ECu, {self + 0x40u});
            call(rt, ctx, 0x08B93CD8u, {frame.at(0x10u), word(rt, self + 0x54u), frame.at(6u)});
            call(rt, ctx, 0x08BC728Cu,
                 {frame.at(0x20u), found, frame.at(0x10u), word(rt, self + 0x68u), word(rt, self + 0x64u)});
            take_pair_884(rt, ctx, self + 0x78u, frame.at(0x20u));
            release_string_884(rt, ctx, word(rt, frame.at(0x10u)), frame.at(2u));
            put(rt, self + 4u, 0xB3u);
            give(ctx, 0xB3u);
            call(rt, ctx, 0x08AC0448u, {self, word(rt, self + 0x78u), word(rt, self + 0x68u), copy});
        }
    } else if (signed_of(state) < 0xA2) {
        if (state != 0u) {
            give(ctx, 1u);
        } else {
            const u32 made = call(rt, ctx, 0x089624ECu, {self + 0x40u});
            call(rt, ctx, 0x08B93CD8u, {frame.at(0x14u), word(rt, self + 0x54u), frame.at(7u)});
            call(rt, ctx, 0x08BC17C8u, {frame.at(0x44u), made, frame.at(0x14u)});
            put8(rt, self + 0x6Cu, u8_at(rt, frame.at(0x44u)));
            take_pair_884(rt, ctx, self + 0x70u, frame.at(0x48u));
            release_string_884(rt, ctx, word(rt, frame.at(0x14u)), frame.at(3u));
            if (u8_at(rt, self + 0x6Cu) != 0u) {
                const u32 found = call(rt, ctx, 0x089624ECu, {self + 0x40u});
                call(rt, ctx, 0x08BC7744u, {frame.at(0x28u), found, self + 0x54u});
                take_pair_884(rt, ctx, self + 0x80u, frame.at(0x28u));
                call(rt, ctx, 0x08AC04B4u, {self, 0u, word(rt, self + 0x50u), 1u, 0u});
                put(rt, self + 4u, 0xA1u);
                call_virtual(rt, ctx, self, 0xCu, {self, copy});
                const u32 owner = word(rt, self + 8u);
                call_virtual(rt, ctx, owner, 8u, {owner});
            } else {
                const u32 value = word(rt, self + 0x70u);
                if (value != 0u) {
                    assign_pair_884(rt, ctx, self + 0x78u, value, word(rt, self + 0x74u));
                    call_pointer(rt, ctx, word(rt, self + 0x58u), {self + 0x78u, word(rt, self + 0x5Cu)});
                } else {
                    call_virtual(rt, ctx, self, 0xCu, {self, copy});
                    put(rt, self + 4u, 0xCDu);
                    const u32 found = call(rt, ctx, 0x089624ECu, {self + 0x40u});
                    call(rt, ctx, 0x08B93CD8u, {frame.at(0xCu), word(rt, self + 0x54u), frame.at(5u)});
                    put(rt, frame.at(0x18u), 0x08BE2F7Cu);
                    put(rt, frame.at(0x1Cu), 0u);
                    give(ctx, 0x08BE2F7Cu);
                    call(rt, ctx, 0x08BE191Cu, {found, frame.at(0xCu), frame.at(0x18u), self});
                    release_string_884(rt, ctx, word(rt, frame.at(0xCu)), frame.at(1u));
                }
            }
        }
    } else if (state == 0xB3u) {
        const u32 owner = word(rt, self + 8u);
        if (word(rt, owner + 0xA8u) != 0u) {
            give(ctx, owner);
        } else {
            const u32 notify = word(rt, self + 0x60u);
            if (notify != 0u) {
                call_pointer(rt, ctx, notify, {word(rt, self + 0x78u)});
            } else {
                give(ctx, 0u);
            }
            const u32 block = word(rt, self + 0x84u);
            put(rt, self + 0x80u, 0u);
            put(rt, self + 0x84u, 0u);
            release_block(rt, ctx, block);
            call_pointer(rt, ctx, word(rt, self + 0x58u), {self + 0x78u, word(rt, self + 0x5Cu)});
        }
    } else if (state == 0xCDu) {
        const u32 made = call(rt, ctx, 0x089624ECu, {self + 0x40u});
        call(rt, ctx, 0x08B93CD8u, {frame.at(8u), word(rt, self + 0x54u), frame.at(4u)});
        call(rt, ctx, 0x08BC17C8u, {frame.at(0x38u), made, frame.at(8u)});
        put8(rt, self + 0x6Cu, u8_at(rt, frame.at(0x38u)));
        take_pair_884(rt, ctx, self + 0x70u, frame.at(0x3Cu));
        release_string_884(rt, ctx, word(rt, frame.at(8u)), frame.at(0u));
        const u32 mode = u8_at(rt, self + 0x6Cu);
        give(ctx, mode);
        if (mode == 0u) {
            const u32 value = word(rt, self + 0x70u);
            if (value != 0u) {
                assign_pair_884(rt, ctx, self + 0x78u, value, word(rt, self + 0x74u));
                call_pointer(rt, ctx, word(rt, self + 0x58u), {self + 0x78u, word(rt, self + 0x5Cu)});
            }
        }
    } else {
        give(ctx, 0xCDu);
    }
    release_block(rt, ctx, word(rt, copy + 4u));
}

// Allocates a 0x1C-byte node holding x (a1) and y (a2) and, under the lock at list+0xC, puts it at the head of the
// list (a0). Returns 1, or 0 when the allocation fails.
void func_08BE3F0C(Runtime &rt, AllegrexContext &ctx) {
    const u32 list = argument(ctx, 0);
    const u32 x = argument(ctx, 1);
    const u32 y = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    const u32 lock = list + 0xCu;
    const u32 node = call(rt, ctx, 0x08B62344u, {0x1Cu});
    give(ctx, 0u);
    if (node == 0u) return;
    put(rt, node + 0x14u, x);
    put(rt, node + 0x18u, y);
    put(rt, node + 0xCu, 0u);
    put(rt, node + 0x10u, 0u);
    call(rt, ctx, guest::heap_lock, {lock});
    put(rt, node, list + 4u);
    put(rt, node + 4u, 0u);
    put(rt, node + 8u, word(rt, list + 4u));
    const u32 head = word(rt, list + 4u);
    if (head != 0u) put(rt, head + 4u, node);
    put(rt, list + 4u, node);
    give(ctx, head);
    call(rt, ctx, guest::heap_unlock, {lock});
    give(ctx, 1u);
}

// Empties the list at a0 (head and +8), sets up its lock at +0xC and pushes the first node (a1, a2) with 0x08BE3F0C.
void func_08BE3FB4(Runtime &rt, AllegrexContext &ctx) {
    const u32 list = argument(ctx, 0);
    const u32 x = argument(ctx, 1);
    const u32 y = argument(ctx, 2);
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, list + 4u, 0u);
        put(rt, list + 8u, 0u);
        call(rt, ctx, 0x08B28DCCu, {list + 0xCu});
    }
    tail_call(ctx, 0x08BE3F0Cu, {list, x, y});
}

// Sets the shared pointer at a0 to the object a1: a new 0x14-byte control block (both counts 1, a1, a2), then
// 0x08B8E380 on the pair.
void func_08BE43E4(Runtime &rt, AllegrexContext &ctx) {
    const u32 pair = argument(ctx, 0);
    const u32 object = argument(ctx, 1);
    const u32 extra = argument(ctx, 2);
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, pair, object);
        const u32 block = call(rt, ctx, 0x08B62344u, {0x14u});
        put(rt, block + 4u, 1u);
        put(rt, block, 0x08CC6958u);
        put(rt, block + 0x10u, extra);
        put(rt, block + 8u, 1u);
        put(rt, block + 0xCu, object);
        put(rt, pair + 4u, block);
    }
    tail_call(ctx, 0x08B8E380u, {pair + 4u, object, object, 1u});
}

// Assigns the source (a1) to the member at a0+0x100 (0x089641C4, then the word at +0x10), unless it is that member.
void func_08BE571C(Runtime &rt, AllegrexContext &ctx) {
    const u32 member = argument(ctx, 0) + 0x100u;
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    if (source == member) return;
    call(rt, ctx, 0x089641C4u, {member, source});
    put(rt, member + 0x10u, word(rt, source + 0x10u));
}

// Address of element a1 (96 bytes each) in the array at a0+0xA8.
void func_08BE5898(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, word(rt, argument(ctx, 0) + 0xA8u) + argument(ctx, 1) * 96u);
}

// Address of element a1 (40 bytes each) in the array at a0+0xA8.
void func_08BE58C0(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, word(rt, argument(ctx, 0) + 0xA8u) + argument(ctx, 1) * 40u);
}

// Address of element a1 (48 bytes each) in the array at a0+0xA8.
void func_08BE58D8(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, word(rt, argument(ctx, 0) + 0xA8u) + argument(ctx, 1) * 48u);
}

// Address of element a1 (48 bytes each) in the array at a0+0xA8.
void func_08BE5A20(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, word(rt, argument(ctx, 0) + 0xA8u) + argument(ctx, 1) * 48u);
}

// Address of element a1 (40 bytes each) in the array at a0+0xA8.
void func_08BE5A38(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, word(rt, argument(ctx, 0) + 0xA8u) + argument(ctx, 1) * 40u);
}

// Address of element a1 (96 bytes each) in the array at a0+0xA8.
void func_08BE5A60(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, word(rt, argument(ctx, 0) + 0xA8u) + argument(ctx, 1) * 96u);
}

// Fills the 0x28-byte records in [a0, a1) with the one at a2; the first word of each record is not written.
void func_08BE5EA0(Runtime &rt, AllegrexContext &ctx) {
    const u32 end = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    for (u32 record = argument(ctx, 0); record != end; record += 0x28u) {
        u32 fields[7];
        for (u32 i = 0; i < 7u; ++i) fields[i] = word(rt, source + 4u + i * 4u);
        for (u32 i = 0; i < 7u; ++i) put(rt, record + 4u + i * 4u, fields[i]);
        const u32 field_20 = word(rt, source + 0x20u);
        const u32 field_24 = word(rt, source + 0x24u);
        put(rt, record + 0x20u, field_20);
        put(rt, record + 0x24u, field_24);
        give(ctx, fields[0]);
    }
}

} // namespace st_08BE2F7C
} // namespace gt::game

GT_DECOMP(0x08BE2F7Cu, gt::game::st_08BE2F7C::func_08BE2F7C, gt::ReturnKind::Word);
GT_DECOMP(0x08BE3F0Cu, gt::game::st_08BE2F7C::func_08BE3F0C, gt::ReturnKind::Word);
GT_DECOMP(0x08BE3FB4u, gt::game::st_08BE2F7C::func_08BE3FB4, gt::ReturnKind::Word);
GT_DECOMP(0x08BE43E4u, gt::game::st_08BE2F7C::func_08BE43E4, gt::ReturnKind::Word);
GT_DECOMP(0x08BE571Cu, gt::game::st_08BE2F7C::func_08BE571C, gt::ReturnKind::Word);
GT_DECOMP(0x08BE5898u, gt::game::st_08BE2F7C::func_08BE5898, gt::ReturnKind::Word);
GT_DECOMP(0x08BE58C0u, gt::game::st_08BE2F7C::func_08BE58C0, gt::ReturnKind::Word);
GT_DECOMP(0x08BE58D8u, gt::game::st_08BE2F7C::func_08BE58D8, gt::ReturnKind::Word);
GT_DECOMP(0x08BE5A20u, gt::game::st_08BE2F7C::func_08BE5A20, gt::ReturnKind::Word);
GT_DECOMP(0x08BE5A38u, gt::game::st_08BE2F7C::func_08BE5A38, gt::ReturnKind::Word);
GT_DECOMP(0x08BE5A60u, gt::game::st_08BE2F7C::func_08BE5A60, gt::ReturnKind::Word);
GT_DECOMP(0x08BE5EA0u, gt::game::st_08BE2F7C::func_08BE5EA0, gt::ReturnKind::Word);
