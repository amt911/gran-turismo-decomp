// Functions that share the helpers of this file.
#include "gt/render/state.hpp"
#include "gt/types/089F.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/game/typed.hpp"
#include "gt/vfpu.hpp"


namespace gt::game {

using namespace structured;

// (this, index, value): the same walk with the states swapped and the callbacks at +0x30: the previous record must be in
// state 0 when this one is in state 1, the next one in state 1 when this one is in state 0.
GT_FUNCTION(0x089F8E98u, func_089F8E98, Word, (Game &game, Ptr<Object_089F8E98> self, u32 index, Ptr<Object_089F7BD4_1> value)) {
    Ptr<Object_089F8E98_base> next_record = 0u;
    {
        GT_FRAME(0x20u);
        const u32 offset = index * 64u;
        func_089FB570(game, self->fA8 + offset + 0x30u, value);
        const Ptr<Object_089F8E98_base> table = self->fA8;
        if (word(game, table + offset + 8u) == 1u) {
            const s32 previous = signed_of(index - 1u);
            if (previous >= 0) {
                const Ptr<Object_089F8E98_base> record = table + static_cast<u32>(previous) * 64u;
                if (record->f8 == 0u) func_089FB570(game, address_of(record->f30), value);
            }
        }
        const Ptr<Object_089F8E98_base> base = self->fA8;
        if (word(game, base + offset + 8u) != 0u) return base + offset;
        const s32 next = signed_of(index + 1u);
        const s32 count = signed_of(self->fAC - base) >> 6;
        if (next >= count) return 0u;
        next_record = base + static_cast<u32>(next) * 64u;
        if (next_record->f8 != 1u) return 1u;
    }
    return func_089FB570(game, address_of(next_record->f30), value);
}

// Loads the unaligned 4x4 matrix of words at `source` into the VFPU registers S000..S033, then calls 0x08B5661C on `self`.
GT_FUNCTION(0x08B56530u, func_08B56530, Void, (Game &game, Ptr<render::Matrices> self, u32 source)) {
    for (u32 column = 0u; column < 4u; ++column) {
        for (u32 row = 0u; row < 4u; ++row) {
            const u32 value = unaligned_word(game, source + 0x10u * column + 4u * row);
            vfpu::move_to(game.ctx, value, column + row * 0x20u);
        }
    }
    func_08B5661C(game, self);
}

// Moves the four floats into VFPU S000..S003 and goes on in 0x08B57DF4.
GT_FUNCTION(0x08B57E40u, func_08B57E40, Word, (Game &game, float x, float y, float z, float w)) {
    vfpu::move_to(game.ctx, bits_of(x), 0x00u);
    vfpu::move_to(game.ctx, bits_of(y), 0x20u);
    vfpu::move_to(game.ctx, bits_of(z), 0x40u);
    vfpu::move_to(game.ctx, bits_of(w), 0x60u);
    return func_08B57DF4(game);
}

} // namespace gt::game
