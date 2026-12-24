// Structured rewrites of functions from 088705D4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088705D4 {

using namespace gt::game::structured;

// Drops the manager's last table entry (manager at a0): clears a flag, releases a slot's reference and either rebuilds the table
// (0x0886BB1C) or re-adds the entry through 0x088758C0; then tail-calls 0x08875DB0 for the remaining last entry.
void func_08875F1C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 entries = self + 0x82Cu;
    u32 remaining;
    {
        GuestFrame frame(ctx, 0x20u);
        const u32 count = word(rt, entries);
        remaining = count;
        give(ctx, 5u);
        if (count != 5u) {
            const u32 slot = entries + count * 8u + 4u;
            const u32 object = word(rt, slot);
            give(ctx, 0u);  // each failed test below leaves 0
            if ((u16_at(rt, object + 0x26u) & 1u) != 0u) {
                const u32 other_index = 1u - u8_at(rt, object + 0x25u);
                const u32 other = word(rt, object + 0x14u + other_index * 8u);
                if (other != 0u && (word(rt, other + 0x18u) & 1u) != 0u) {
                    const u32 first = word(rt, slot);
                    put(rt, first + 0x24u, with_bit_field(word(rt, first + 0x24u), 0u, 16u, 1u));
                    const u32 current_object = word(rt, slot);
                    const u32 current = u8_at(rt, current_object + 0x25u);
                    const u32 link = word(rt, current_object + 0x14u + (1u - current) * 8u);
                    if (link != 0u && (bit_field(word(rt, link + 0x18u), 1u, 1u) != 0u)) {
                        const u32 base = current_object + 0x10u + (1u - current) * 8u;
                        const u32 acquired = word(rt, base + 8u);
                        put(rt, base + 4u, 0u);
                        put(rt, base + 8u, 0u);
                        give(ctx, base);
                        release_block(rt, ctx, acquired);
                        call(rt, ctx, 0x0886BB1Cu, {word(rt, self)});
                    } else {
                        const u32 base = current_object + 0x10u + current * 8u;
                        const u32 acquired = word(rt, base + 8u);
                        put(rt, base + 4u, 0u);
                        put(rt, base + 8u, 0u);
                        release_block(rt, ctx, acquired);
                        const u32 live = word(rt, slot);
                        const u32 flipped = 1u - u8_at(rt, live + 0x25u);
                        put8(rt, live + 0x25u, flipped);
                        give(ctx, flipped);
                        call(rt, ctx, 0x088758C0u, {word(rt, slot)});
                        const u32 used = word(rt, entries);
                        if (signed_of(used) < 5) put(rt, entries, used + 1u);
                        give(ctx, signed_of(used) < 5 ? 1u : 0u);
                    }
                    call(rt, ctx, 0x0886BAF8u, {word(rt, self)});
                    remaining = word(rt, entries);
                }
            }
        }
    }
    if (remaining == 0u) return;
    tail_call(ctx, 0x08875DB0u, {self, entries + (remaining - 1u) * 8u + 4u});
}

// Script command (a0 = the object, its word +0 the target; a1 = the script arguments; a2, a3 = two bytes): reads five values
// from the arguments and, when there are any, makes a 0x7C-byte object from them and attaches it to the target.
void func_08876188(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 flag = argument(ctx, 2) & 0xFFu;
    const u32 mode = argument(ctx, 3) & 0xFFu;
    GuestFrame frame(ctx, 0x60u);
    put(rt, frame.at(0x20u), mode);
    const u32 values = frame.at(4u);
    call(rt, ctx, 0x08AB85F0u, {values, argument(ctx, 1)});
    const u32 first = call(rt, ctx, 0x08AB856Cu, {values});
    const u32 second = call(rt, ctx, 0x08AB856Cu, {values});
    const u32 third = call(rt, ctx, 0x08AB856Cu, {values});
    const u32 third_item = call(rt, ctx, 0x088755B4u, {object, third});
    const u32 fourth = call(rt, ctx, 0x08AB856Cu, {values});
    const u32 fourth_item = call(rt, ctx, 0x08875584u, {object, fourth});
    const u32 fifth = call(rt, ctx, 0x08AB856Cu, {values});
    if (s32_at(rt, frame.at(0xCu)) > 0) {
        const u32 target = word(rt, object);
        const u32 made = call(rt, ctx, 0x08B62344u, {0x7Cu});
        call(rt, ctx, 0x0887F4FCu, {made, second, target});
        call(rt, ctx, 0x08875418u, {object, made, third_item, fourth_item, fifth});
        call(rt, ctx, 0x0887EE40u, {made, first, flag, mode});
        call(rt, ctx, 0x0886ADECu, {made, 1u});
        call(rt, ctx, 0x0886B2E8u, {word(rt, object), made});
    }
    const u32 holder = word(rt, values);
    give(ctx, 0x08D75298u);  // the shared empty text
    if (holder - 0xCu != 0x08D75298u) {
        if (call(rt, ctx, 0x08B60804u, {holder - 0x4u, 0xFFFFFFFFu}) <= 0) {
            call(rt, ctx, 0x08B93554u, {holder - 0xCu, frame.at(0x0u)});
        }
    }
}

// Destructor of the object at a0: destroys the three sub-objects at +0x40..+0x48 (virtual slot 0x2C, then cleared), sets the
// vtable pair at +0x54/+0x58 to 0x08CC2590/0x08CC26B4, destroys the four sub-objects at +0x118..+0xDC and four at +0xC0..+0x6C
// (virtual slot 0), resets the vtable pair, then drops the shared block at +0x50 (virtual slot 8, then slot 0xC tail-called).
void func_088829A0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    u32 block;
    {
        GuestFrame frame(ctx, 0x20u);
        for (u32 offset = 0x40u; offset != 0x4Cu; offset += 4u) {
            const u32 object = word(rt, self + offset);
            if (object == 0u) continue;
            call_virtual(rt, ctx, object, 0x2Cu, {object});
            put(rt, self + offset, 0u);
        }
        put(rt, self + 0x54u, 0x08CC2590u);
        put(rt, self + 0x58u, 0x08CC26B4u);
        if (self + 0xDCu != 0u) {
            for (u32 offset = 0x12Cu; offset != 0xDCu;) {
                offset -= 0x14u;
                call_virtual(rt, ctx, self + offset, 0u, {self + offset});
            }
        }
        if (self + 0x6Cu != 0u) {
            for (u32 offset = 0xDCu; offset != 0x6Cu;) {
                offset -= 0x1Cu;
                call_virtual(rt, ctx, self + offset, 0u, {self + offset});
            }
        }
        put(rt, self + 0x54u, 0x08CBF428u);
        put(rt, self + 0x58u, 0x08CC16A0u);
        block = word(rt, self + 0x50u);
        if (block == 0u) {
            give(ctx, 0x08CBF428u);
            return;
        }
        if (!count_down(rt, ctx, block + 4u)) return;
        call_virtual(rt, ctx, block, 8u, {block});
        if (!count_down(rt, ctx, block + 8u)) return;
    }
    const u32 table = word(rt, block);
    give(ctx, table);
    tail_call(ctx, word(rt, table + 0xCu), {block});
}

} // namespace st_088705D4
} // namespace gt::game

GT_DECOMP(0x08875F1Cu, gt::game::st_088705D4::func_08875F1C, gt::ReturnKind::Word);
GT_DECOMP(0x08876188u, gt::game::st_088705D4::func_08876188, gt::ReturnKind::Word);
GT_DECOMP(0x088829A0u, gt::game::st_088705D4::func_088829A0, gt::ReturnKind::Word);
