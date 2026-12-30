// Structured rewrites of functions from 08871614 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0886.hpp"
#include "gt/types/0887.hpp"
#include "gt/types/0889.hpp"
#include "gt/functions/0887.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Object method (a0 = self): unless bit 30 of +0x24 is set, copies +0x18/+0x1C/+0x20 to +0xC/+0x10/+0x14 and, for a
// positive count at +0xC, fills each 0x38-byte record at +0x2C with 0x0887B980 and sets the bit. With a positive
// count and no object at +0, builds one (0x08B62344(0x64), 0x088A31B4) and calls its virtual +8 and +0x68. Without
// an object at +4, builds one (0x08B62344(0x44), 0x088982C4, 0x08898664) and tail-calls its virtual +0x14.
GT_FUNCTION(0x0887BB3Cu, build_missing_child_objects, Word, (Game &game, Ptr<Object_0887AA74> self)) {
    u32 count;
    Ptr<Object_088910E4> table = 0u;
    u32 target = 0u;
    Ptr<Object_08865F04_2> last = 0u;
    {
        GT_FRAME(0x10u);
        const Saved saved(game.rt, game.ctx, frame, {{16u, 0u}, {17u, 4u}, {18u, 8u}, {31u, 0xCu}});
        if (bit_field(word(game, self + 0x24u), 30u, 1u) == 0u) {
            const u32 low = self->f18.f4;
            const u32 high = self->f18.f8;
            count = word(game, self + 0x18u);
            self->fC.f4 = low;
            self->fC.f8 = high;
            put(game, self + 0xCu, count);
            if (signed_of(count) > 0) {
                Ptr<Object_0887B060> slot = self + 0x2Cu;
                for (u32 index = 0u; signed_of(index) < signed_of(count); ++index) {
                    set_sources_and_rebuild_entries(game, slot, self->fC.f4, self->fC.f8);
                    count = word(game, self + 0xCu);
                    ++slot;
                }
                put(game, self + 0x24u, word(game, self + 0x24u) | 0x40000000u);
            }
        } else {
            count = word(game, self + 0xCu);
        }
        if (signed_of(count) > 0 && word(game, self) == 0u) {
            const Ptr<Object_08891080_2> made = static_cast<u32>(operator_new(game, 0x64u));
            construct_slot_array_holder(game, made, word(game, self + 0xCu));
            put(game, self, made);
            call_virtual(game, made, 8u, {made});
            const Ptr<Object_08891080_2> owner = word(game, self);
            call_virtual(game, owner, 0x68u, {owner, 0u, 0u});
        }
        const Ptr<Object_08865F04_2> pending = word(game, self + 4u);
        if (pending != 0u) {
            return pending;
        }
        const Ptr<Object_08865F04_2> made = static_cast<u32>(operator_new(game, 0x44u));
        construct_screen_subobject_pair(game, made);
        const Ptr<Object_08891080_2> owner = word(game, self);
        put(game, self + 4u, made);
        func_08898664(game, made, owner->world);
        last = word(game, self + 4u);
        table = last->replay;
        target = table->replay_stream.head;
        low_word_before(game, table);
    }
    low_word_before(game, table);
    return call_address(game, target, {last, 0u, 0u, 0u}).v0;
}

} // namespace gt::game
