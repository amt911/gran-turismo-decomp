// Structured rewrites of functions from 088705D4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0886.hpp"
#include "gt/functions/0887.hpp"
#include "gt/functions/0888.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Drops the manager's last table entry (manager at a0): clears a flag, releases a slot's reference and either rebuilds the table
// (0x0886BB1C) or re-adds the entry through 0x088758C0; then tail-calls 0x08875DB0 for the remaining last entry.
GT_FUNCTION(0x08875F1Cu, func_08875F1C, Void, (Game &game, u32 self, float)) {
    const u32 entries = self + 0x82Cu;
    u32 remaining;
    {
        Frame frame(game, 0x20u);
        const u32 count = word(game, entries);
        remaining = count;
        if (count != 5u) {
            const u32 slot = entries + count * 8u + 4u;
            const u32 object = word(game, slot);
              // each failed test below leaves 0
            if ((u16_at(game, object + 0x26u) & 1u) != 0u) {
                const u32 other_index = 1u - u8_at(game, object + 0x25u);
                const u32 other = word(game, object + 0x14u + other_index * 8u);
                if (other != 0u && (word(game, other + 0x18u) & 1u) != 0u) {
                    const u32 first = word(game, slot);
                    put(game, first + 0x24u, with_bit_field(word(game, first + 0x24u), 0u, 16u, 1u));
                    const u32 current_object = word(game, slot);
                    const u32 current = u8_at(game, current_object + 0x25u);
                    const u32 link = word(game, current_object + 0x14u + (1u - current) * 8u);
                    if (link != 0u && (bit_field(word(game, link + 0x18u), 1u, 1u) != 0u)) {
                        const u32 base = current_object + 0x10u + (1u - current) * 8u;
                        const u32 acquired = word(game, base + 8u);
                        put(game, base + 4u, 0u);
                        put(game, base + 8u, 0u);
                        release_block(game, acquired);
                        func_0886BB1C(game, word(game, self));
                    } else {
                        const u32 base = current_object + 0x10u + current * 8u;
                        const u32 acquired = word(game, base + 8u);
                        put(game, base + 4u, 0u);
                        put(game, base + 8u, 0u);
                        release_block(game, acquired);
                        const u32 live = word(game, slot);
                        const u32 flipped = 1u - u8_at(game, live + 0x25u);
                        put8(game, live + 0x25u, flipped);
                        func_088758C0(game, word(game, slot));
                        const u32 used = word(game, entries);
                        if (signed_of(used) < 5) put(game, entries, used + 1u);
                    }
                    func_0886BAF8(game, word(game, self));
                    remaining = word(game, entries);
                }
            }
        }
    }
    if (remaining == 0u) return;
    func_08875DB0(game, self, entries + (remaining - 1u) * 8u + 4u);
}

// Destructor of the object at a0: destroys the three sub-objects at +0x40..+0x48 (virtual slot 0x2C, then cleared), sets the
// vtable pair at +0x54/+0x58 to 0x08CC2590/0x08CC26B4, destroys the four sub-objects at +0x118..+0xDC and four at +0xC0..+0x6C
// (virtual slot 0), resets the vtable pair, then drops the shared block at +0x50 (virtual slot 8, then slot 0xC tail-called).
GT_FUNCTION(0x088829A0u, func_088829A0, Void, (Game &game, u32 self)) {
    u32 block;
    {
        Frame frame(game, 0x20u);
        for (u32 offset = 0x40u; offset != 0x4Cu; offset += 4u) {
            const u32 object = word(game, self + offset);
            if (object == 0u) continue;
            call_virtual(game, object, 0x2Cu, {object});
            put(game, self + offset, 0u);
        }
        put(game, self + 0x54u, 0x08CC2590u);
        put(game, self + 0x58u, 0x08CC26B4u);
        if (self + 0xDCu != 0u) {
            for (u32 offset = 0x12Cu; offset != 0xDCu;) {
                offset -= 0x14u;
                call_virtual(game, self + offset, 0u, {self + offset});
            }
        }
        if (self + 0x6Cu != 0u) {
            for (u32 offset = 0xDCu; offset != 0x6Cu;) {
                offset -= 0x1Cu;
                call_virtual(game, self + offset, 0u, {self + offset});
            }
        }
        put(game, self + 0x54u, 0x08CBF428u);
        put(game, self + 0x58u, 0x08CC16A0u);
        block = word(game, self + 0x50u);
        if (block == 0u) {
            return;
        }
        if (!count_down(game, block + 4u)) return;
        call_virtual(game, block, 8u, {block});
        if (!count_down(game, block + 8u)) return;
    }
    const u32 table = word(game, block);
    call_address(game, word(game, table + 0xCu), {block});
}

} // namespace gt::game
