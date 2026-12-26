// Functions that share the helpers of this file.
#include "gt/functions/0888.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// Destructor body: releases the three objects at +0x40 (virtual +0x2C), destroys the two member arrays of the part at +0x54
// (in reverse, virtual +0) and drops the shared block at +0x50 (the last destroy is a tail call).
GT_FUNCTION(0x088845A0u, func_088845A0, Word, (Game &game, u32 self)) {
    u32 block = 0u;
    u32 table = 0u;
    u32 destroy = 0u;
    {
        Frame frame(game, 0x20u);
        for (u32 index = 0u; index != 3u; ++index) {
            const u32 slot = self + 0x40u + index * 4u;
            const u32 owned = word(game, slot);
            if (owned != 0u) {
                const u32 methods = word(game, owned);
                const u32 release = word(game, methods + 0x2Cu);
                low_word_before(game, methods);
                high_word_before(game, release);
                call_address(game, release, {owned});
                put(game, slot, 0u);
            }
        }
        const u32 member = self + 0x54u;
        const u32 first_array = self + 0xDCu;
        put(game, self + 0x54u, 0x08CC2590u);
        put(game, member + 4u, 0x08CC26B4u);
        if (first_array != 0u) {
            for (u32 element = self + 0x12Cu; element != first_array;) {
                element -= 0x14u;
                call_virtual(game, element, 0u, {element});
            }
        }
        const u32 second_array = member + 0x18u;
        if (second_array != 0u) {
            for (u32 element = member + 0x88u; element != second_array;) {
                element -= 0x1Cu;
                call_virtual(game, element, 0u, {element});
            }
        }
        put(game, member, 0x08CBF428u);
        put(game, member + 4u, 0x08CC16A0u);
        block = word(game, self + 0x50u);
        if (block == 0u) return 0x08CBF428u;
        if (!count_down(game, block + 4u)) return 1u;
        call_virtual(game, block, 8u, {block});
        if (!count_down(game, block + 8u)) return 1u;
        table = word(game, block);
        destroy = word(game, table + 0xCu);
    }
    low_word_before(game, table);
    return call_address(game, destroy, {block}).v0;
}

// Advances the object's point at +0x3E0 along the direction of the entry at self + 0x70 + word(self + 0x3E8) * 68: builds vectors A
// and B, scales B by the ratio of its lengths against +0x3E0, adds the moved result to self + 8 and calls func_088AB798(self, self + 4, 1)
// when the direction has positive length.
GT_FUNCTION(0x088AD340u, func_088AD340, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x60u);
    const u32 vector_a = frame.at(0x18u);
    const u32 vector_b = frame.at(0x28u);
    const u32 position = self + 0x3E0u;
    const u32 point = word(game, self + 0x3ECu);
    const u32 index = word(game, self + 0x3E8u);
    const u32 entry = self + index * 68u + 0x70u;
    put_float(game, vector_a, float_at(game, point));
    put_float(game, vector_a + 0x4u, -float_at(game, point + 0x8u));
    put_float(game, vector_a + 0x8u, float_at(game, entry + 0x4u));
    put_float(game, vector_b, float_at(game, entry + 0x4u));
    put_float(game, vector_b + 0x4u, float_at(game, entry + 0x8u));
    put_float(game, frame.at(0x24u), float_at(game, entry + 0x8u));
    low_word_before(game, entry);  // still in v0 if the callees leave it alone
    func_08B4AC30(game, vector_b, vector_b, vector_a);
    const float length = func_08B4ABEC(game, vector_b, position);
    if (!(0.0f < length)) return;
    const float own = func_08B4A708(game, position);
    float scale = 1.0f;
    if (!(own == 0.0f)) scale = func_08B4ABCC(game, vector_b, position) / own;
    const u32 copy = frame.at(0x8u);
    const u32 direction = frame.at(0u);
    const u32 moved = frame.at(0x10u);
    const u32 target = frame.at(0x30u);
    put_float(game, copy, float_at(game, vector_a));
    put_float(game, copy + 0x4u, float_at(game, vector_a + 0x4u));
    func_08B4AC30(game, copy, copy, frame.at(0x20u));
    put_float(game, direction + 0x4u, float_at(game, position + 0x4u));
    put_float(game, direction, float_at(game, position));
    func_08B4A560(game, direction, scale);
    put_float(game, moved, float_at(game, copy));
    put_float(game, moved + 0x4u, float_at(game, copy + 0x4u));
    func_08B4AC0C(game, moved, moved, direction);
    put_float(game, target, float_at(game, moved));
    put_float(game, target + 0x4u, float_at(game, moved + 0x4u));
    func_08B4AC0C(game, self + 0x8u, self + 8u, target);
    func_088AB798(game, self, self + 4u, 1u);
}

} // namespace gt::game
