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

// Draws the list item `index` of this with a state chosen from `forced` (low byte of a2) and the object `object`, calls
// 0x0894D9D0 with `first` and `second` (t0/t1) passed as the extra pair, then calls 0x088A24D0 and tail-calls 0x088A258C.
void func_088A25A8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    const u32 forced = argument(ctx, 2) & 0xFFu;
    const u32 object = argument(ctx, 3);
    const u32 first = argument(ctx, 4);
    const u32 second = argument(ctx, 5);
    {
        GuestFrame frame(ctx, 0x20u);
        u32 state = 0u;
        u32 extra = 0u;
        if (forced != 0u) {
            state = 4u;
            if (object != 0u) extra = call(rt, ctx, 0x088970D4u, {object + 0x20u});
        } else if (object != 0u) {
            if (call_virtual(rt, ctx, object, 0x60u, {object}) != 0u) state = 2u;
            extra = call(rt, ctx, 0x088970D4u, {object + 0x20u});
        }
        const u32 kind = static_cast<u32>(s16_at(rt, word(rt, self + 0x10u) + index * 2u));
        const u32 record = word(rt, self + 0x4Cu) + kind * 0x7B0u;
        call(rt, ctx, 0x0894D9D0u, {word(rt, self + 0x54u), index, state, extra, record});
        if (u8_at(rt, self + 0x18u) == 0u) return;
        call(rt, ctx, 0x088A24D0u, {word(rt, self + 0x3Cu), index, first});
        if (second == 0u) return;
    }
    tail_call(ctx, 0x088A258Cu, {word(rt, self + 0x3Cu), first, second});
}

} // namespace st_08892C28_r2095
} // namespace gt::game

GT_DECOMP(0x08892C28u, gt::game::st_08892C28_r2095::func_08892C28, gt::ReturnKind::Word);
GT_DECOMP(0x088A25A8u, gt::game::st_08892C28_r2095::func_088A25A8, gt::ReturnKind::Word);
