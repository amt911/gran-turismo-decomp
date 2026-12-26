// Functions that share the helpers of this file.
#include "gt/functions/0891.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 release_count(Runtime &rt, u32 object, u32 count_offset) {
    const u32 counter = object + count_offset;
    const u32 old = word(rt, counter);
    put(rt, counter, old - 1u);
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

GT_FUNCTION(0x08913BECu, func_08913BEC, Word, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x20u);
        func_0891352C(game, self);

        // Four blocks of the array at self + 0x800 .. 0x8FF, walked downwards in 0x40 steps from 0x900.
        const u32 sentinel = self + 0x800u;
        if (sentinel != 0u) {
            u32 block = self + 0x900u;
            while (block != sentinel) {
                block -= 0x40u;
                release_member(game, word(game, block + 0x34u));
                release_member(game, word(game, block + 0x2Cu));
                release_member(game, word(game, block + 0x1Cu));
                release_member(game, word(game, block + 0xCu));
            }
        }

        release_member(game, word(game, self + 0x110u));
        release_member(game, word(game, self + 0x108u));
        release_member(game, word(game, self + 0x100u));
        release_member(game, word(game, self + 0xF8u));
        release_member(game, word(game, self + 0xF0u));

        // Array at self + 0xE4 .. 0xEC: walked downwards in 8-byte steps, the member at slot + 4.
        const u32 array_end = self + 0xE4u;
        if (array_end != 0u) {
            u32 slot = self + 0xECu;
            while (slot != array_end) {
                slot -= 8u;
                release_member(game, word(game, slot + 4u));
            }
        }

        // Array at self + 0xDC .. 0xE4, walked from its end the same way.
        const u32 second_end = self + 0xDCu;
        if (second_end != 0u) {
            u32 slot = array_end;
            while (slot != second_end) {
                slot -= 8u;
                release_member(game, word(game, slot + 4u));
            }
        }

        release_member(game, word(game, self + 0xD8u));

        func_08AB9194(game, self + 0xB0u);
        func_08AB9194(game, self + 0x8Cu);
        func_08AB9194(game, self + 0x68u);
        func_08AB9194(game, self + 0x44u);

        release_member(game, word(game, self + 0x40u));
        release_member(game, word(game, self + 0x38u));
    }
    return func_08B28DC4(game, self);
}

} // namespace gt::game
