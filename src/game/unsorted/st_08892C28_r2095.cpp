// Structured rewrites of functions from 08892C28 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08892C28_r2095 {

using namespace gt::game::structured;

// Initializes the table object (a0) with a1 rows and a2 columns: fills the per-index cells (+0x988 / +0xA08, 0x20 bytes each) through
// 0x08ABE178 and copies the indexed rows (+0x18 / +0x28 words, relative to the first) and the text blocks through 0x08ABE090.
void func_08892C28(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 rows = argument(ctx, 1);
    const u32 columns = argument(ctx, 2);
    constexpr u32 kFill = 0x481907FFu;
    GuestFrame frame(ctx, 0x50u);
    const Saved saved(rt, ctx, frame,
                      {{31u, 0x44u}, {30u, 0x40u}, {23u, 0x3Cu}, {22u, 0x38u}, {21u, 0x34u}, {20u, 0x30u}, {19u, 0x2Cu},
                       {18u, 0x28u}, {17u, 0x24u}, {16u, 0x20u}});
    put(rt, frame.at(4u), rows);
    put(rt, frame.at(8u), columns);

    if (s16_at(rt, self + 4u) > 0) {
        s32 index = 0;
        u32 low = self + 0x988u;
        u32 high = self + 0xA08u;
        do {
            call(rt, ctx, 0x08ABE178u, {kFill, low, 0x20u});
            call(rt, ctx, 0x08ABE178u, {kFill, high, 0x20u});
            ++index;
            low += 0x20u;
            high += 0x20u;
        } while (index < s16_at(rt, self + 4u));
    }
    if (s16_at(rt, self + 6u) > 0) {
        const u32 first_slot = static_cast<u32>(s16_at(rt, self + 0x560u));
        const u32 base = word(rt, self + first_slot * 4u + 0x28u);
        call(rt, ctx, 0x08ABE178u, {kFill, first_slot * 0x20u + self + 0xA08u, 0x20u});
        if (s16_at(rt, self + 6u) >= 2) {
            s32 index = 1;
            u32 cursor = self;
            do {
                const u32 slot = static_cast<u32>(s16_at(rt, cursor + 0x562u));
                u32 value = word(rt, self + slot * 4u + 0x28u);
                if (value != kFill) value -= base;
                call(rt, ctx, 0x08ABE178u, {value, slot * 0x20u + self + 0xA08u, 0x20u});
                ++index;
                cursor += 2u;
            } while (index < s16_at(rt, self + 6u));
        }
    }
    if (s16_at(rt, self + 4u) > 0) {
        const u32 first_slot = static_cast<u32>(s16_at(rt, self + 0x558u));
        const u32 base = word(rt, self + first_slot * 4u + 0x18u);
        call(rt, ctx, 0x08ABE178u, {kFill, first_slot * 0x20u + self + 0x988u, 0x20u});
        if (s16_at(rt, self + 4u) >= 2) {
            s32 index = 1;
            u32 cursor = self;
            do {
                const u32 slot = static_cast<u32>(s16_at(rt, cursor + 0x55Au));
                u32 value = word(rt, self + slot * 4u + 0x18u);
                if (value != kFill) value -= base;
                call(rt, ctx, 0x08ABE178u, {value, slot * 0x20u + self + 0x988u, 0x20u});
                ++index;
                cursor += 2u;
            } while (index < s16_at(rt, self + 4u));
        }
    }
    const u32 stored_rows = word(rt, frame.at(4u));
    if (signed_of(stored_rows) <= 0) {
        give(ctx, stored_rows);
        return;
    }
    u32 row = 0u;
    u32 names = self + 0x50u;
    u32 first_block = self;
    u32 second_block = self;
    put(rt, frame.at(0u), row);
    put(rt, frame.at(0xCu), names);
    put(rt, frame.at(0x10u), first_block);
    put(rt, frame.at(0x14u), second_block);
    do {
        const u32 row_word = self + row * 4u;
        const u32 cell = row * 0x20u;
        const u32 head = word(rt, row_word + 0x18u);
        if (head == kFill) {
            put8(rt, self + cell + 0x788u, 0u);
        } else {
            call(rt, ctx, 0x08ABE090u, {head, cell + self + 0x788u, 0x20u});
        }
        call(rt, ctx, 0x08ABE090u, {word(rt, row_word + 0x28u), cell + self + 0x808u, 0x20u});
        call(rt, ctx, 0x08ABE090u, {word(rt, row_word + 0x38u), cell + self + 0x888u, 0x20u});
        call(rt, ctx, 0x08ABE090u, {word(rt, row_word + 0x48u), cell + self + 0x908u, 0x20u});
        if (s32_at(rt, frame.at(8u)) > 0) {
            u32 source = names + 8u;
            u32 first = first_block + 0x1288u;
            u32 second = second_block + 0x1A88u;
            u32 third = self + row * 0x200u + 0xA88u;
            u32 column = 0u;
            do {
                call(rt, ctx, 0x08ABE090u, {word(rt, source), first, 0x20u});
                call(rt, ctx, 0x08ABE090u, {word(rt, source + 0x200u), second, 0x20u});
                call(rt, ctx, 0x08ABE090u, {word(rt, source + 0x100u), third, 0x20u});
                ++column;
                first += 0x20u;
                second += 0x20u;
                third += 0x20u;
                source += 4u;
            } while (column != word(rt, frame.at(8u)));
        }
        ++row;
        second_block += 0x200u;
        put(rt, frame.at(0u), row);
        put(rt, frame.at(0x14u), second_block);
        first_block += 0x200u;
        put(rt, frame.at(0x10u), first_block);
        names += 0x40u;
        put(rt, frame.at(0xCu), names);
    } while (word(rt, frame.at(4u)) != row);
    give(ctx, word(rt, frame.at(4u)));
}

} // namespace st_08892C28_r2095
} // namespace gt::game

GT_DECOMP(0x08892C28u, gt::game::st_08892C28_r2095::func_08892C28, gt::ReturnKind::Word);
