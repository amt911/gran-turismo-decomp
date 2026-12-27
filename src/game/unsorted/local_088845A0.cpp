// Functions that share the helpers of this file.
#include "gt/types/0888.hpp"
#include "gt/types/088A.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0888.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// Destructor body: releases the three objects at +0x40 (virtual +0x2C), destroys the two member arrays of the part at +0x54
// (in reverse, virtual +0) and drops the shared block at +0x50 (the last destroy is a tail call).
GT_FUNCTION(0x088845A0u, func_088845A0, Word, (Game &game, Ptr<Object_088845A0> self)) {
    Ptr<Object_088845A0_block> block = 0u;
    Ptr<Object_088845A0_table> table = 0u;
    u32 destroy = 0u;
    {
        Frame frame(game, 0x20u);
        for (u32 index = 0u; index != 3u; ++index) {
            const Ptr<Object_088845A0_slot> slot = address_of(self->f40[index]);
            const Ptr<Object_088845A0_owned> owned = slot->f0;
            if (owned != 0u) {
                const Ptr<Object_088845A0_methods> methods = owned->f0;
                const u32 release = methods->f2C;
                low_word_before(game, methods);
                high_word_before(game, release);
                call_address(game, release, {owned});
                slot->f0 = 0u;
            }
        }
        const Ptr<Object_0886FA90> member = address_of(self->f54);
        const u32 first_array = self + 0xDCu;
        put(game, self + 0x54u, 0x08CC2590u);
        put(game, member + 4u, 0x08CC26B4u);
        if (first_array != 0u) {
            for (u32 element = self + 0x12Cu; element != first_array;) {
                element -= 0x14u;
                call_virtual(game, element, 0u, {element});
            }
        }
        const Ptr<Object_088845A0_second_array> second_array = member + 0x18u;
        if (second_array != 0u) {
            for (u32 element = member + 0x88u; element != second_array;) {
                element -= 0x1Cu;
                call_virtual(game, element, 0u, {element});
            }
        }
        put(game, member, 0x08CBF428u);
        put(game, member + 4u, 0x08CC16A0u);
        block = self->f50;
        if (block == 0u) return 0x08CBF428u;
        if (!count_down(game, block + 4u)) return 1u;
        call_virtual(game, block, 8u, {block});
        if (!count_down(game, block + 8u)) return 1u;
        table = block->f0;
        destroy = table->fC;
    }
    low_word_before(game, table);
    return call_address(game, destroy, {block}).v0;
}

// Advances the object's point at +0x3E0 along the direction of the entry at self + 0x70 + word(self + 0x3E8) * 68: builds vectors A
// and B, scales B by the ratio of its lengths against +0x3E0, adds the moved result to self + 8 and calls func_088AB798(self, self + 4, 1)
// when the direction has positive length.
GT_FUNCTION(0x088AD340u, func_088AD340, Void, (Game &game, Ptr<Object_088AB42C> self)) {
    Frame frame(game, 0x60u);
    const u32 vector_a = frame.at(0x18u);
    const u32 vector_b = frame.at(0x28u);
    const Ptr<Object_088AB868_2> position = address_of(self->f3E0);
    const Ptr<Object_088AD340_point> point = bits(self->f3E0.fC);
    const u32 index = bits(self->f3E0.f8);
    const Ptr<Object_088ABCA8_entry> entry = self + index * 68u + 0x70u;
    put_float(game, vector_a, point->f0);
    put_float(game, vector_a + 0x4u, -point->f8);
    put_float(game, vector_a + 0x8u, entry->f4.f0);
    put_float(game, vector_b, entry->f4.f0);
    put_float(game, vector_b + 0x4u, entry->f4.f4);
    put_float(game, frame.at(0x24u), entry->f4.f4);
    low_word_before(game, entry);  // still in v0 if the callees leave it alone
    func_08B4AC30(game, vector_b, vector_b, vector_a);
    const float length = func_08B4ABEC(game, vector_b, position);
    if (!(0.0f < length)) return;
    const float own = func_08B4A708(game, position);
    float scale = 1.0f;
    if (!(own == 0.0f)) scale = func_08B4ABCC(game, vector_b, pointer_cast<Object_08B4ABCC_1>(position)) / own;
    const u32 copy = frame.at(0x8u);
    const u32 direction = frame.at(0u);
    const u32 moved = frame.at(0x10u);
    const u32 target = frame.at(0x30u);
    put_float(game, copy, float_at(game, vector_a));
    put_float(game, copy + 0x4u, float_at(game, vector_a + 0x4u));
    func_08B4AC30(game, copy, copy, frame.at(0x20u));
    put_float(game, direction + 0x4u, position->f4);
    put_float(game, direction, position->f0);
    func_08B4A560(game, direction, scale);
    put_float(game, moved, float_at(game, copy));
    put_float(game, moved + 0x4u, float_at(game, copy + 0x4u));
    func_08B4AC0C(game, moved, moved, direction);
    put_float(game, target, float_at(game, moved));
    put_float(game, target + 0x4u, float_at(game, moved + 0x4u));
    func_08B4AC0C(game, address_of(self->f4.f4), address_of(self->f4.f4), target);
    func_088AB798(game, self, address_of(self->f4), 1u);
}

} // namespace gt::game
