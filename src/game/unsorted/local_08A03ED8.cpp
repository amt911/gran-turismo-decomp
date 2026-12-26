// Functions that share the helpers of this file.
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 virtual_slot(Game &game, u32 object, u32 slot) {
    if (object == 0u) (void)gt_core_null_object_check(game);
    return word(game, word(game, object) + slot);
}

} // namespace

GT_FUNCTION(0x08A03ED8u, func_08A03ED8, Void, (Game &game, u32 out, u32 holder)) {
    constexpr u32 kCountSlot = 0x7Cu;
    constexpr u32 kElementSlot = 0x84u;
    constexpr u32 kToFloatSlot = 0x54u;
    Frame frame(game, 0x40u);
    const u32 slot = frame.at(0u);

    put_float(game, out, 1.0f);
    put(game, out + 0x10u, 0xFFFFFFFFu);
    put_float(game, out + 0xCu, 1.0f);
    put_float(game, out + 8u, 1.0f);
    put_float(game, out + 4u, 1.0f);

    u32 array = word(game, holder);
    const u32 count = call_pointer(game, virtual_slot(game, array, kCountSlot), {array}).v0;
    for (u32 index = 0u; index != count; ++index) {
        array = word(game, holder);
        call_pointer(game, virtual_slot(game, array, kElementSlot), {slot, array, index});
        const u32 element = word(game, slot);
        const float value = call_pointer(game, virtual_slot(game, element, kToFloatSlot), {element}).f0;
        put_float(game, out + 4u * index, value);
        (void)gt_core_holder_destroy(game, slot);
    }
}

} // namespace gt::game
