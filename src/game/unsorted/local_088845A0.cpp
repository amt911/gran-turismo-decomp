// Functions that share the helpers of this file.
#include "gt/globals/08CBF.hpp"
#include "gt/globals/08CC1.hpp"
#include "gt/globals/08CC2.hpp"
#include "gt/types/08B4.hpp"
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
GT_FUNCTION(0x088845A0u, destroy_part_arrays_and_shared_block, Word, (Game &game, Ptr<Object_088845A0> self)) {
    Ptr<Object_088845A0_block> block = 0u;
    Ptr<Object_088845A0_table> table = 0u;
    u32 destroy = 0u;
    {
        GT_FRAME(0x20u);
        for (u32 index = 0u; index != 3u; ++index) {
            const Ptr<Object_088845A0_slot> slot = address_of(self->slots[index]);
            const Ptr<Object_088845A0_owned> owned = slot->owned_object;
            if (owned != 0u) {
                const Ptr<Object_088845A0_methods> methods = owned->methods;
                const u32 release = methods->release;
                low_word_before(game, methods);
                high_word_before(game, release);
                call_address(game, release, {owned});
                slot->owned_object = 0u;
            }
        }
        const Ptr<Object_0886FA90> member = address_of(self->member);
        const u32 first_array = self + 0xDCu;
        self->member.method_table = methods_08CC2590;
        member->secondary_method_table = methods_08CC26B4;
        if (first_array != 0u) {
            for (u32 element = self + 0x12Cu; element != first_array;) {
                element -= 0x14u;
                call_virtual(game, element, 0u, {element});
            }
        }
        const Ptr<Object_088845A0_second_array> second_array = address_of(member->second_array[0u]);
        if (second_array != 0u) {
            for (u32 element = member + 0x88u; element != second_array;) {
                element -= 0x1Cu;
                call_virtual(game, element, 0u, {element});
            }
        }
        member->method_table = methods_08CBF428;
        member->secondary_method_table = methods_08CC16A0;
        block = self->shared_block;
        if (block == 0u) return methods_08CBF428;
        if (!count_down(game, block + 4u)) return 1u;
        call_virtual(game, block, 8u, {block});
        if (!count_down(game, block + 8u)) return 1u;
        table = block->table;
        destroy = table->destroy;
    }
    low_word_before(game, table);
    return call_address(game, destroy, {block}).v0;
}

// Advances the object's point at +0x3E0 along the direction of the entry at self + 0x70 + word(self + 0x3E8) * 68: builds vectors A
// and B, scales B by the ratio of its lengths against +0x3E0, adds the moved result to self + 8 and calls place_wheel_points_at_pose(self, self + 4, 1)
// when the direction has positive length.
GT_FUNCTION(0x088AD340u, advance_point_along_direction, Void, (Game &game, Ptr<Object_088AB42C> self)) {
    GT_FRAME(0x60u);
    GT_LOCAL(float[2], local_20, 0x20u);
    GT_LOCAL(float[2], vector_a, 0x18u);
    GT_LOCAL(Object_08B4ABCC, vector_b, 0x28u);
    const Ptr<Object_088AB868_2> position = address_of(self->contact_result);
    const Ptr<Object_088AD340_point> point = bits(self->contact_result.fC);
    const u32 index = bits(self->contact_result.f8);
    const Ptr<Object_088ABCA8_entry> entry = self + index * 68u + 0x70u;
    vector_a[0] = point->x;
    vector_a[1] = -point->y;
    local_20[0] = entry->forward.x;
    vector_b.x = entry->forward.x;
    vector_b.y = entry->forward.y;
    local_20[1] = entry->forward.y;
    low_word_before(game, entry);  // still in v0 if the callees leave it alone
    subtract_vector2(game, &vector_b.x, &vector_b.x, &vector_a[0]);
    const float length = cross_vector2(game, pointer_cast<Object_088AB868_2>(&vector_b), position);
    if (!(0.0f < length)) return;
    const float own = func_08B4A708(game, position);
    float scale = 1.0f;
    if (!(own == 0.0f)) scale = dot_vector2(game, &vector_b, pointer_cast<Object_08B4ABCC_1>(position)) / own;
    GT_LOCAL(float[2], copy, 8u);
    GT_LOCAL(float[2], direction, 0u);
    GT_LOCAL(float[2], moved, 0x10u);
    GT_LOCAL(float[2], target, 0x30u);
    copy[0] = vector_a[0];
    copy[1] = vector_a[1];
    subtract_vector2(game, &copy[0], &copy[0], &local_20[0]);
    direction[1] = position->y;
    direction[0] = position->x;
    scale_vector2(game, &direction[0], scale);
    moved[0] = copy[0];
    moved[1] = copy[1];
    add_vector2(game, &moved[0], &moved[0], &direction[0]);
    target[0] = moved[0];
    target[1] = moved[1];
    add_vector2(game, address_of(self->pose.x), address_of(self->pose.x), &target[0]);
    place_wheel_points_at_pose(game, self, address_of(self->pose), 1u);
}

} // namespace gt::game
