// Functions that share the helpers of this file.
#include "gt/types/0891.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0891.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 release_count(Game &game, u32 object, u32 count_offset) {
    const u32 counter = object + count_offset;
    const u32 old = word(game, counter);
    put(game, counter, old - 1u);
    return old;
}

void release_member(Game &game, u32 object) {
    if (object == 0u) {
        return;
    }
    if (release_count(game, object, 4u) != 1u) {
        return;
    }
    {
        const u32 target = word(game, word(game, object) + 8u);
        call_pointer(game, target, {object});
    }
    if (release_count(game, object, 8u) == 1u) {
        {
            const u32 target = word(game, word(game, object) + 0xCu);
            call_pointer(game, target, {object});
        }
    }
}

} // namespace

GT_FUNCTION(0x08913BECu, func_08913BEC, Word, (Game &game, Ptr<Object_08911594_1> self)) {
    {
        GT_FRAME(0x20u);
        release_buffers_under_lock(game, self);

        // Four blocks of the array at self + 0x800 .. 0x8FF, walked downwards in 0x40 steps from 0x900.
        const Ptr<Object_08911FAC_low> sentinel = self + 0x800u;
        if (sentinel != 0u) {
            u32 block = self + 0x900u;
            while (block != sentinel) {
                block -= 0x40u;
                release_member(game, Ptr<Object_08913570_element>(block)->f34);
                release_member(game, Ptr<Object_08913570_element>(block)->f2C);
                release_member(game, Ptr<Object_08913570_element>(block)->f1C);
                release_member(game, Ptr<Object_08913570_element>(block)->fC);
            }
        }

        release_member(game, word(game, self + 0x110u));
        release_member(game, word(game, self + 0x108u));
        release_member(game, word(game, self + 0x100u));
        release_member(game, word(game, self + 0xF8u));
        release_member(game, word(game, self + 0xF0u));

        // Array at self + 0xE4 .. 0xEC: walked downwards in 8-byte steps, the member at slot + 4.
        const Ptr<Object_08913BEC_array_end> array_end = self + 0xE4u;
        if (array_end != 0u) {
            u32 slot = self + 0xECu;
            while (slot != array_end) {
                slot -= 8u;
                release_member(game, Ptr<Object_08913BEC_slot>(slot)->f4);
            }
        }

        // Array at self + 0xDC .. 0xE4, walked from its end the same way.
        const u32 second_end = self + 0xDCu;
        if (second_end != 0u) {
            u32 slot = array_end;
            while (slot != second_end) {
                slot -= 8u;
                release_member(game, Ptr<Object_08913BEC_array_end>(slot)->f4);
            }
        }

        release_member(game, word(game, self + 0xD8u));

        Class_08CD5F28_destroy(game, self + 0xB0u);
        Class_08CD5F28_destroy(game, self + 0x8Cu);
        Class_08CD5F28_destroy(game, self + 0x68u);
        Class_08CD5F28_destroy(game, self + 0x44u);

        release_member(game, self->mutex.channel.owner_thread);
        release_member(game, self->mutex.channel.first_node);
    }
    return LightMutex_delete_mutex(game, self);
}

} // namespace gt::game
