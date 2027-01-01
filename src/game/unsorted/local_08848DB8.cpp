// Functions that share the helpers of this file.
#include "gt/globals/08CF6.hpp"
#include "gt/types/08A1.hpp"
#include "gt/functions/0884.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// A new holder in `out`: allocates `size` bytes (aligned to 4), runs `construct` on them and hands the object,
// through a stack slot, to Holder_copy.
template <class Construct>
void holder_new(Game &game, u32 out, u32 size, u32 frame_size, Construct construct) {
    Frame frame(game, frame_size);
    const u32 object = allocate_memory(game, size, 4u);
    construct(object);
    put(game, frame.at(0u), object);
    Holder_copy(game, out, frame.at(0u));
}

} // namespace

// out = holder of a new 28-byte mRaceParameter_construct_2(value).
GT_FUNCTION(0x08848DB8u, mRaceParameter_new_object_for, Void, (Game &game, u32 out, u32 value)) {
    holder_new(game, out, 28u, 0x20u, [&](u32 object) { mRaceParameter_construct_2(game, object, value); });
}

// out = holder of a new 28-byte mCarParameter_construct_3(count, low byte of flag).
GT_FUNCTION(0x08857EE4u, make_car_parameter_holder, Void, (Game &game, u32 out, Ptr<Object_08857B24_1> count, u32 flag)) {
    holder_new(game, out, 28u, 0x30u, [&](u32 object) { mCarParameter_construct_3(game, object, count, flag & 0xFFu); });
}

// Clears bits 18-19 of +0x60, releases +0x74 (gt_core_object_release_weak) and resets the smart pointers +0x64..+0x70.
GT_FUNCTION(0x08A105B8u, mActor_release_references, Word, (Game &game, Ptr<Object_08A105B8> self)) {
    GT_FRAME(0x30u);
    const u32 flags = self->flags;
    const u32 object = self->child;
    self->flags = flags & ~0x000C0000u;
    if (object != 0u) gt_core_object_release_weak(game, object);
    self->child = 0u;
    u32 result = 0u;
    for (u32 index = 0u; index < 4u; ++index) {
        const u32 member = self + 0x64u + index * 4u;
        const u32 temporary = frame.at(0xCu - index * 4u);
        Holder_copy_2(game, temporary, &g_empty_holder);
        const u32 value = word(game, temporary);
        if (member != temporary) gt_core_holder_reset(game, member, value);
        result = gt_core_holder_destroy(game, temporary);
    }
    return result;
}

// out = holder of a new 32-byte stRecord_construct(first, second, third).
GT_FUNCTION(0x08A57B54u, construct_st_record, Void, (Game &game, u32 out, Ptr<u32> first, Ptr<u32> second, u32 third)) {
    holder_new(game, out, 32u, 0x30u, [&](u32 object) { stRecord_construct(game, object, first, second, third); });
}

// out = holder of a new 24-byte hUInt_construct(value).
GT_FUNCTION(0x08A5FA8Cu, hUInt_new_object_for_2, Void, (Game &game, Ptr<u32> out, u32 value)) {
    holder_new(game, out, 24u, 0x20u, [&](u32 object) { hUInt_construct(game, object, value); });
}

// out = holder of a new 32-byte hLong_construct(first, second).
GT_FUNCTION(0x08A83160u, new_long_holder_from_words, Void, (Game &game, Ptr<u32> out, u32, u32 first, u32 second)) {
    holder_new(game, out, 32u, 0x30u, [&](u32 object) { hLong_construct(game, object, 0u, first, second); });
}

// out = holder of a new 36-byte hByteData_construct(source, size, extra).
GT_FUNCTION(0x08A950D0u, make_holder_from_source, Void, (Game &game, u32 out, Ptr<u8> source, u32 size, u32 extra)) {
    holder_new(game, out, 36u, 0x30u, [&](u32 object) { hByteData_construct(game, object, source, size, extra); });
}

} // namespace gt::game
