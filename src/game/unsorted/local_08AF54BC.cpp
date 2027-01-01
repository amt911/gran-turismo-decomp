// Functions that share the helpers of this file.
#include "gt/types/08AF.hpp"
#include "gt/types/08C5.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/stream_failure.hpp"


namespace gt::game {

using namespace structured;

// Copies the `count` 28-byte records at `src` into the 24-byte entry `id` of `dst` and sets bit `id` in a 256-bit mask;
// then copies the 6 floats at +0x50 of every 128-byte block of the table at self+0x9C whose index is not in the mask
// into the next entry of `dst`. Does nothing when self+0x9C is null.
GT_FUNCTION(0x08AF54BCu, fill_entries_with_overrides, Word, (Game &game, Ptr<Object_08AF54BC> self, Ptr<Object_08AF54BC_1> dst, Ptr<Object_08AF54BC_2> src, u32 count)) {
    GT_FRAME(0x40u);
    const Saved saved(game, frame, {{16u, 0x20u}, {17u, 0x24u}, {18u, 0x28u}, {19u, 0x2Cu}, {31u, 0x30u}});
    if (self->f9C == 0u) return 0u;
    const u32 mask = frame.at(0u);
    fill_eight_words(game, mask, 0u);
    if (src != 0u) {
        const Ptr<Object_08AF54BC_2> end = src + count * 28u;
        for (Ptr<Object_08AF54BC_2> record = src; record != end; ++record) {
            const u32 id = record->id;
            const u32 value_04 = unaligned_word(game.rt, record + 4u);
            const u32 value_08 = unaligned_word(game.rt, record + 8u);
            const u32 value_0c = unaligned_word(game.rt, record + 0xCu);
            const u32 value_10 = unaligned_word(game.rt, record + 0x10u);
            const u32 value_14 = unaligned_word(game.rt, record + 0x14u);
            const u32 value_18 = unaligned_word(game.rt, record + 0x18u);
            const Ptr<u32> mask_at = mask + static_cast<u32>(signed_of(id) >> 5) * 4u;
            *mask_at |= (1u << (id & 31u));
            const Ptr<Object_08AF54BC_1> out = dst + id * 24u;
            out->f14 = value_18;
            out->f0 = value_04;
            out->f4 = value_08;
            out->f8 = value_0c;
            out->fC = value_10;
            out->f10 = value_14;
        }
    }
    const u32 entries = self->f98;
    const u32 table = self->f9C;
    const u32 table_end = table + entries * 128u;
    if (table == table_end) return entries * 128u;
    u32 absent = 0u;
    Ptr<Object_08AF54BC_1> out = dst;
    for (u32 block = table, index = 0u; block != table_end; block += 0x80u, ++out, ++index) {
        const u32 mask_word = word(game, mask + static_cast<u32>(signed_of(index) >> 5) * 4u);
        absent = ((mask_word >> (index & 31u)) ^ 1u) & 1u;
        if (absent == 0u) continue;
        for (u32 offset = 0u; offset < 0x18u; offset += 4u) put(game, out + offset, word(game, block + 0x50u + offset));
    }
    return absent;
}

} // namespace gt::game
