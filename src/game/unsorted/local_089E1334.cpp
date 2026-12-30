// Functions that share the helpers of this file.
#include "gt/types/089E.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Reads a holder's object, calls its virtual method at slot 0x54, writes the returned float into two
// frames and applies two modes to the object.
void write_float_pair(Game &game, u32 source, u32 count, u32 holder, u32 first_mode, u32 second_mode) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(Object_089E0550_2, local_4, 4u);
    GT_LOCAL(Object_089E0550_2, local_C, 0xCu);
    if (static_cast<s32>(count) <= 0) return;
    mImageFace_holder_from(game, address_of(local_0), source);
    const u32 object = word(game, holder);
    if (object == 0u) gt_core_null_object_check(game);
    const GuestResult result = call_virtual(game, object, 0x54u, {object});
    const u32 first_object = local_0;
    local_C.first_coordinate = result.f0;
    local_C.second_coordinate = 1.0f;
    local_4.first_coordinate = result.f0;
    bits(local_4.second_coordinate) = 0u;
    if (first_object == 0u) gt_core_null_object_check(game);
    set_corner_coords(game, first_object, first_mode, &local_4);
    const u32 second_object = local_0;
    if (second_object == 0u) gt_core_null_object_check(game);
    set_corner_coords(game, second_object, second_mode, &local_C);
    gt_core_holder_destroy(game, &local_0);
}

} // namespace

// Writes a float pair with first mode 0 and second mode 3 using the source, count and holder arguments.
GT_FUNCTION(0x089E1334u, write_float_pair_modes_zero_three, Void, (Game &game, u32, u32 source, u32 count, u32 holder)) {
    write_float_pair(game, source, count, holder, 0u, 3u);
}

// Writes a float pair with first mode 1 and second mode 2 using the source, count and holder arguments.
GT_FUNCTION(0x089E13FCu, write_float_pair_modes_one_two, Void, (Game &game, u32, u32 source, u32 count, u32 holder)) {
    write_float_pair(game, source, count, holder, 1u, 2u);
}

} // namespace gt::game
