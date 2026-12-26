// Functions that share the helpers of this file.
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
// in the frame, then returns func_08B4A430(-descriptor[0x34], descriptor[0x38]).
GT_FUNCTION(0x088F1000u, func_088F1000, Float, (Game &game, u32 self, u32 object, u32 extra, float scale)) {
    Frame frame(game, 0x80u);
    const u32 handle = call_virtual(game, object, 0x1Cu, {object}).v0;
    put(game, frame.at(0x8u), extra);
    put(game, frame.at(0xCu), self);
    put_float(game, frame.at(0x10u), scale);
    put(game, frame.at(0x0u), 0x44u);
    put(game, frame.at(0x4u), 0u);
    put(game, frame.at(0x14u), 0u);
    call_virtual(game, handle, 0x8u, {handle, object, frame.at(0x0u)});
    const float first = -float_at(game, frame.at(0x34u));
    return func_08B4A430(game, first, float_at(game, frame.at(0x38u)));
}

// Empties the shared pointer at the address held in self+0x28 and releases its block; the final destroy is a tail call.
GT_FUNCTION(0x088FC6FCu, func_088FC6FC, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 holder = word(game, self + 0x28u);
    const u32 block = word(game, holder + 4u);
    put(game, holder, 0u);
    put(game, holder + 4u, 0u);
    if (block == 0u) return holder;
    if (!count_down(game, block + 4u)) return 1u;
    call_virtual(game, block, 8u, {block});
    if (!count_down(game, block + 8u)) return 1u;
    const u32 table = word(game, block);
    low_word_before(game, table);
    const u32 destroy = word(game, table + 0xCu);
    frame.close();
    low_word_before(game, table);
    return call_address(game, destroy, {block}).v0;
}

// Sets the four halfwords at record+0x120..+0x126; a negative or unchanged value is skipped, a change sets bit 3 of the flags
// at record+0xE4.
GT_FUNCTION(0x0899AC9Cu, func_0899AC9C, Void, (Game &game, u32 record, u32 first, u32 second, u32 third, u32 fourth)) {
    const u32 values[4] = {first, second, third, fourth};
    for (u32 index = 0u; index < 4u; ++index) {
        const s32 value = signed_of(values[index]);
        if (value < 0) continue;
        const u32 field = record + 0x120u + index * 2u;
        if (value == s16_at(game, field)) continue;
        const u32 flags = word(game, record + 0xE4u) | 8u;
        put16(game, field, values[index]);
        put(game, record + 0xE4u, flags);
    }
}

// Builds a float object in the frame, parses first..third into it, and if that succeeds and an object exists, stores its float
// at `out`; the slot is released either way.
GT_FUNCTION(0x08AA08B8u, func_08AA08B8, Void, (Game &game, u32 out, u32 first, u32 second, u32 third)) {
    Frame frame(game, 0x30u);
    adhoc_new_float_object(game, frame.at(0u), 0.0f);
    const bool found = func_08AA0690(game, frame.at(0u), first, second, third) != 0u;
    const u32 object = word(game, frame.at(0u));
    if (found && object != 0u) {
        const float value = func_08A87824(game, object);
        put_float(game, out, value);
    }
    gt_core_holder_destroy(game, frame.at(0u));
}

} // namespace gt::game
