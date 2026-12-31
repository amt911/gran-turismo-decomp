// Functions that share the helpers of this file.
#include "gt/types/088F.hpp"
#include "gt/types/0899.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/0899.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// Asks object->vtable[0x1C]() for a handle, has the handle's virtual slot 8 fill a 0x44-tagged descriptor (self, extra, scale)
// in the frame, then returns compute_arctangent2(-descriptor[0x34], descriptor[0x38]).
GT_FUNCTION(0x088F1000u, compute_heading_angle, Float, (Game &game, u32 self, u32 object, u32 extra, float scale)) {
    GT_FRAME(0x80u);
    const u32 handle = call_virtual(game, object, 0x1Cu, {object}).v0;
    put(game, frame.at(0x8u), extra);
    put(game, frame.at(0xCu), self);
    put_float(game, frame.at(0x10u), scale);
    put(game, frame.at(0x0u), 0x44u);
    put(game, frame.at(0x4u), 0u);
    put(game, frame.at(0x14u), 0u);
    call_virtual(game, handle, 0x8u, {handle, object, frame.at(0x0u)});
    const float first = -float_at(game, frame.at(0x34u));
    return compute_arctangent2(game, first, float_at(game, frame.at(0x38u)));
}

// Empties the shared pointer at the address held in self+0x28 and releases its block; the final destroy is a tail call.
GT_FUNCTION(0x088FC6FCu, Class_08CC4280_reset_linked_shared_pointer, Word, (Game &game, Ptr<Object_088FBC04> self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_088FC6FC_result> holder = pointer_cast<Object_088FC6FC_result>(self->slots.source_slot);
    const Ptr<Object_088FC6FC_block> block = holder->block;
    holder->previous_object = 0u;
    holder->block = 0u;
    if (block == 0u) return holder;
    if (!count_down(game, block + 4u)) return 1u;
    call_virtual(game, block, 8u, {block});
    if (!count_down(game, block + 8u)) return 1u;
    const Ptr<Object_088FC6FC_table> table = block->f0;
    low_word_before(game, table);
    const u32 destroy = table->destroy;
    frame.close();
    low_word_before(game, table);
    return call_address(game, destroy, {block}).v0;
}

// Sets the four halfwords at record+0x120..+0x126; a negative or unchanged value is skipped, a change sets bit 3 of the flags
// at record+0xE4.
GT_FUNCTION(0x0899AC9Cu, set_four_halfwords, Void, (Game &game, Ptr<Object_0899AC9C> record, u32 first, u32 second, u32 third, u32 fourth)) {
    const u32 values[4] = {first, second, third, fourth};
    for (u32 index = 0u; index < 4u; ++index) {
        const s32 value = signed_of(values[index]);
        if (value < 0) continue;
        const Ptr<s16> field = address_of(record->halfwords[index]);
        if (value == *field) continue;
        const u32 flags = record->flags | 8u;
        *field = values[index];
        record->flags = flags;
    }
}

// Builds a float object in the frame, parses first..third into it, and if that succeeds and an object exists, stores its float
// at `out`; the slot is released either way.
GT_FUNCTION(0x08AA08B8u, read_keyed_global_float, Void, (Game &game, Ptr<float> out, u32 first, u32 second, u32 third)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    adhoc_new_float_object(game, address_of(local_0), 0.0f);
    const bool found = query_named_global_with_keys(game, address_of(local_0), first, second, third) != 0u;
    const Ptr<Object_08A87824> object = local_0;
    if (found && object != 0u) {
        const float value = func_08A87824(game, object);
        *out = value;
    }
    gt_core_holder_destroy(game, &local_0);
}

} // namespace gt::game
