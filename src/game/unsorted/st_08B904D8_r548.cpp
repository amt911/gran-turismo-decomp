// Structured rewrites of functions from 08B904D8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B904D8_r548 {

using namespace gt::game::structured;

namespace {

// A move of `bytes` bytes: a single byte inline, else through 0x08B79A88.
static void move_bytes_r548(Runtime &rt, AllegrexContext &ctx, u32 to, u32 from, u32 bytes) {
    if (bytes == 1u) put8(rt, to, u8_at(rt, from));
    else call(rt, ctx, 0x08B79A88u, {to, from, bytes});
}

} // namespace

// Clones the 0x20-byte object at `source` into a new block from 0x08B62344(0x20) with vtable 0x08CC0308; fields +4..+0x1C
// are copied and the new block is returned in v0.
void func_08B9ED9C(Runtime &rt, AllegrexContext &ctx) {
    const u32 source = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 copy = call(rt, ctx, 0x08B62344u, {0x20u});
    put(rt, copy, 0x08CC0308u);
    // All fields are read before the first is written: the two objects may overlap.
    const u32 field_1C = word(rt, source + 0x1Cu);
    const u32 field_4 = word(rt, source + 4u);
    const u32 field_8 = word(rt, source + 8u);
    const u32 field_C = word(rt, source + 0xCu);
    const u32 field_10 = word(rt, source + 0x10u);
    const u32 field_14 = word(rt, source + 0x14u);
    const u32 field_18 = word(rt, source + 0x18u);
    put(rt, copy + 0x1Cu, field_1C);
    put(rt, copy + 4u, field_4);
    put(rt, copy + 8u, field_8);
    put(rt, copy + 0xCu, field_C);
    put(rt, copy + 0x10u, field_10);
    put(rt, copy + 0x14u, field_14);
    put(rt, copy + 0x18u, field_18);
}

// Destroys the object at a0: 0x08CC1918 vtable, clears the three records from +0x40 down to +0x28 through 08BA76B8 and
// frees each held pointer with guest::free, releases the node at +0x1C, calls 08B8E5D8(+8, +0xC, sp), frees +8, then sets
// the 0x08CBF518 vtable and calls 08B64654.
void func_08BA7990(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    put(rt, self, 0x08CC1918u);
    const u32 first = self + 0x28u;
    if (first != 0u) {
        for (u32 node = self + 0x40u;; node -= 0xCu) {
            call(rt, ctx, 0x08BA76B8u, {word(rt, node), word(rt, node + 4u), frame.at(1u)});
            const u32 held = word(rt, node);
            if (held != 0u) call(rt, ctx, guest::free, {held});
            if (node == first) break;
        }
    }
    const u32 element = word(rt, self + 0x1Cu);
    put(rt, self, 0x08CC18E0u);
    if (element != 0u) release_block(rt, ctx, element);
    call(rt, ctx, 0x08B8E5D8u, {word(rt, self + 8u), word(rt, self + 0xCu), frame.at(0u)});
    const u32 member = word(rt, self + 8u);
    if (member != 0u) call(rt, ctx, guest::free, {member});
    put(rt, self, 0x08CBF518u);
    give(ctx, 0x08CBF518u);
    call(rt, ctx, 0x08B64654u, {self});
}

// Moves the 0xAC-byte records from source up to the end at self+4 down to destination (word at +0xA4 not copied), calls
// 08BAAD78 with the new end and the old one, lowers self+4 by the aligned distance and returns destination (a1).
void func_08BAAD9C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 destination = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    const s32 words = signed_of(word(rt, self + 4u) - source) >> 2;
    const s32 records = signed_of(static_cast<u32>(words) * 0x2FA0BE83u);
    u32 to = destination;
    u32 from = source;
    for (s32 i = 0; i < records; ++i) {
        const bool misaligned = ((from | to) & 3u) != 0u;
        for (u32 chunk = 0u; chunk < 0xA0u; chunk += 0x10u) {
            u32 block[4];
            for (u32 k = 0u; k < 4u; ++k) {
                const u32 at = from + chunk + k * 4u;
                block[k] = misaligned ? unaligned_word(rt, at) : word(rt, at);
            }
            for (u32 k = 0u; k < 4u; ++k) {
                const u32 at = to + chunk + k * 4u;
                if (misaligned) put_unaligned(rt, at, block[k]);
                else put(rt, at, block[k]);
            }
        }
        if (misaligned) put_unaligned(rt, to + 0xA0u, unaligned_word(rt, from + 0xA0u));
        else put(rt, to + 0xA0u, word(rt, from + 0xA0u));
        put(rt, to + 0xA8u, word(rt, from + 0xA8u));
        from += 0xACu;
        to += 0xACu;
    }
    call(rt, ctx, 0x08BAAD78u, {to, word(rt, self + 4u), frame.at(0u)});
    put(rt, self + 4u, word(rt, self + 4u) - ((source - destination) & ~3u));
    give(ctx, destination);
}

// Allocates a 0x14-byte holder (0x08B62344) with vtable 0x08CC3D88 and the four words of source, swaps it into *slot and
// destroys the old holder through its virtual at +4 (tail call). Returns the new holder when the old one was null.
void func_08BB9B04(Runtime &rt, AllegrexContext &ctx) {
    const u32 slot = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    u32 old;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 object = call(rt, ctx, 0x08B62344u, {0x14u});
        put(rt, object, 0x08CC3D88u);
        // All words are read before the first is written: the two may overlap.
        const u32 first = word(rt, source);
        const u32 second = word(rt, source + 4u);
        const u32 fourth = word(rt, source + 0xCu);
        const u32 third = word(rt, source + 8u);
        put(rt, object + 8u, second);
        put(rt, object + 4u, first);
        put(rt, object + 0xCu, third);
        put(rt, object + 0x10u, fourth);
        old = word(rt, slot);
        put(rt, slot, object);
        if (old == 0u) return;
    }
    const u32 table = word(rt, old);
    give(ctx, table);
    tail_call(ctx, word(rt, table + 4u), {old});
}

} // namespace st_08B904D8_r548
} // namespace gt::game

GT_DECOMP(0x08B9ED9Cu, gt::game::st_08B904D8_r548::func_08B9ED9C, gt::ReturnKind::Word);
GT_DECOMP(0x08BA7990u, gt::game::st_08B904D8_r548::func_08BA7990, gt::ReturnKind::Word);
GT_DECOMP(0x08BAAD9Cu, gt::game::st_08B904D8_r548::func_08BAAD9C, gt::ReturnKind::Word);
GT_DECOMP(0x08BB9B04u, gt::game::st_08B904D8_r548::func_08BB9B04, gt::ReturnKind::Word);
