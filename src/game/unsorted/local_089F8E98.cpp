// Functions that share the helpers of this file.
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
GT_FUNCTION(0x089F8E98u, mFaceColorInterpolator_setEndValue, Word, (Game &game, Ptr<Object_089F8E98> self, u32 index, Ptr<Object_089F7BD4_1> value)) {
    Ptr<Object_089F8E98_base> next_record = 0u;
    {
        GT_FRAME(0x20u);
        const u32 offset = index * 64u;
        assign_element_vector_and_word(game, self->fA8 + offset + 0x30u, value);
        const Ptr<Object_089F8E98_base> table = self->fA8;
        if (word(game, table + offset + 8u) == 1u) {
            const s32 previous = signed_of(index - 1u);
            if (previous >= 0) {
                const Ptr<Object_089F8E98_base> record = table + static_cast<u32>(previous) * 64u;
                if (record->is_start == 0u) assign_element_vector_and_word(game, address_of(record->end_value), value);
            }
        }
        const Ptr<Object_089F8E98_base> base = self->fA8;
        if (word(game, base + offset + 8u) != 0u) return base + offset;
        const s32 next = signed_of(index + 1u);
        const s32 count = signed_of(self->end - base) >> 6;
        if (next >= count) return 0u;
        next_record = base + static_cast<u32>(next) * 64u;
        if (next_record->is_start != 1u) return 1u;
    }
    return assign_element_vector_and_word(game, address_of(next_record->end_value), value);
}

} // namespace gt::game
