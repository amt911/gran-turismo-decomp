// Functions that share the helpers of this file.
#include "gt/globals/08CC1.hpp"
#include "gt/globals/08CC4.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/0888.hpp"
#include "gt/types/088F.hpp"
#include "gt/types/08BA.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/0887.hpp"
#include "gt/functions/0888.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

bool own_count_down(Game &game, u32 address) {
    const u32 old = word(game, address);
    put(game, address, old - 1u);
    return old == 1u;
}

void release_shared(Game &game, u32 object) {
    if (object == 0u) return;
    if (!own_count_down(game, object + 4u)) return;
    call_virtual(game, object, 8u, {object});
    if (own_count_down(game, object + 8u)) (void)call_virtual(game, object, 0xCu, {object});
}

void assign_block(Game &game, u32 slot, u32 block) {
    const u32 previous = word(game, slot + 4u);
    if (block == previous) return;
    if (block != 0u) {
                         u32 address = block + 4u;
                         put(game, address, word(game, address) + 1u);
                     }
    release_shared(game, previous);
    put(game, slot + 4u, block);
}

} // namespace

// 0x08880D70 (self = a0, arg = a1): the refcounted reset of the holder at self. self[0] is its state: 2 runs the whole
// pass (state becomes 1), 1 runs the shorter one, anything else answers 0. The short one releases and rebuilds the
// object at self[0x30] through is_record_accepted / get_accepted_record_member, drops the slot at self[0x38]'s bit 0 and answers 1.
// The long one builds two {pointer, control block} pairs in the frame with construct_shared_object_pair (from {0x00800000, 0x000F0000}),
// assigns them into self+0xC..+0x18 with the shared-pointer semantics (use count up, old block released), releases the
// two temporaries, allocates a 0x18-byte object (vtable 0x08CC4200, its two members 0x08CC4250 / 0x08CC4264) and a
// 0x10-byte control block (vtable 0x08CC13A8, counts 1/1, the object at +0xC) linked by ignore_variadic_arguments, moves the pair into
// self+0x30/+0x34 (releasing the previous block) and calls try_start_task(self[0x30], self+0xC, self+0x20); a non-zero
// answer leaves v0 = 0 and clears self[0], otherwise decrement_count_atomically(arg) runs. v0 = 0 on every path but the short one's 1.
GT_FUNCTION(0x08880D70u, advance_task_start_state, Word, (Game &game, Ptr<Object_08880D70> self, Ptr<Object_0886AF24> arg, float)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(Object_08963418_1, local_8, 8u);
    const s32 state = static_cast<s32>(self->state);
    if (state <= 0) {
        return 0u;
    }
    if (state < 2) {
        const Ptr<Object_088FD508> owner = self->owner;
        if (owner == 0u) {
            return 0u;
        }
        if (is_record_accepted(game, pointer_cast<Object_088FC080>(owner)) == 0u) {
            return 0u;
        }
        const Ptr<Object_0887CC34> found = func_0886AFA8(game, pointer_cast<Object_0886AFA8>(arg));
        const Ptr<Object_0887CC34_1> level = get_accepted_record_member(game, pointer_cast<Object_088FC1B4>(self->owner));
        pass_block_if_present(game, found, level);
        const u32 flags = self->flags | 1u;
        self->state = 0u;
        self->flags = flags;
        decrement_count_atomically(game, arg);
        return 1u;
    }
    // 0x08880DB4: `sw v1, 0(a0)` sits in the delay slot of the `bne`, so self[0] = state - 1 is stored on both paths.
    self->state = static_cast<u32>(state - 1);
    if (state != 2) {
        return 0u;
    }
    local_8.first_id = 0x00800000u;
    local_8.second_id = 0x000F0000u;
    construct_shared_object_pair(game, frame.at(0x10u), &local_8);
    const Ptr<Object_088D8B20_1> pair_value = address_of(self->pair_value);
    const u32 first_block = word(game, frame.at(0x14u));
    pair_value->f0 = word(game, frame.at(0x10u));
    assign_block(game, pair_value, first_block);
    const u32 second_block = word(game, frame.at(0x1Cu));
    pair_value->middle = word(game, frame.at(0x18u));
    assign_block(game, pair_value + 8u, second_block);
    // The two temporaries' own references go away.
    release_shared(game, word(game, frame.at(0x1Cu)));
    release_shared(game, word(game, frame.at(0x14u)));
    const Ptr<Object_088FBC1C> object = static_cast<u32>(operator_new(game, 0x18u));
    object->method_table = pointer_cast<Object_08BA4DC8_table>(methods_08CC4200);
    object->fC = methods_08CC4264;
    object->f8 = methods_08CC4250;
    object->control = 0u;
    object->f10 = 0u;
    object->counted_block = 0u;
    local_0 = object;
    const Ptr<Object_08BA4DC8> control = static_cast<u32>(operator_new(game, 0x10u));
    control->method_table = methods_08CC13A8;
    control->f4 = 1u;
    control->child = object;
    control->f8 = 1u;
    local_4 = control;
    ignore_variadic_arguments(game, address_of(local_4), object, object, 1u);
    // Through the frame slots the callee of 0x08B8E380 filled in (0x08881064..0x08881088).
    const Ptr<Object_088FD508> previous_object = self->owner;
    const u32 previous_other = self->previous_other;
    const Ptr<Object_088FD508> built_object = local_0;
    const u32 built_control = local_4;
    local_0 = previous_object;
    self->previous_other = built_control;
    self->owner = built_object;
    local_4 = previous_other;
    release_shared(game, previous_other);
    if (try_start_task(game, self->owner, pair_value, self + 0x20u) != 0u) {
        return 0u;
    }
    self->state = 0u;
    decrement_count_atomically(game, arg);
    return 0u;
}

} // namespace gt::game
