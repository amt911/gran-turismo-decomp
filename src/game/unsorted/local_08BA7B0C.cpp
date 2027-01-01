// Functions that share the helpers of this file.
#include "gt/types/0888.hpp"
#include "gt/types/08BA.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

GuestResult own_call_virtual(Game &game, u32 object, u32 slot) {
    const u32 table = word(game, object);
    const u32 target = word(game, table + slot);
    return call_pointer(game, target, {object});
}

u32 fetch_add(Game &game, u32 address, u32 delta) {
    const u32 old = word(game, address);
    put(game, address, old + delta);
    return old;
}

} // namespace

GT_FUNCTION(0x08BA7B0Cu, erase_ref_counted_range, Void, (Game &game, Ptr<Object_08B8EA8C> vector, Ptr<Object_08BA7AC8> destination, Ptr<Object_08BA7B0C_2> source)) {
    GT_FRAME(0x50u);
    put(game, frame.at(0x10u), source);
    const s32 count = static_cast<s32>(vector->end - source) >> 3;
    Ptr<Object_08BA7AC8> to = destination;
    Ptr<Object_08BA7B0C_2> from = source;
    for (s32 index = 0; index < count; ++index, ++to, ++from) {
        const u32 old_pointer = to->slot.f0;
        to->f0 = from->f0;
        const u32 new_pointer = from->new_pointer;
        if (new_pointer == old_pointer) continue;
        if (new_pointer != 0u) fetch_add(game, new_pointer + 4u, 1u);
        const Ptr<Object_08BA7B0C_released> released = pointer_cast<Object_08BA7B0C_released>(to->slot.f0);
        if (released != 0u) {
            if (fetch_add(game, released + 4u, 0xFFFFFFFFu) != 1u) {
                to->slot.f0 = new_pointer;
                continue;
            }
            own_call_virtual(game, released, 8u);
            if (fetch_add(game, released + 8u, 0xFFFFFFFFu) != 1u) {
                to->slot.f0 = new_pointer;
                continue;
            }
            own_call_virtual(game, released, 0xCu);
        }
        to->slot.f0 = new_pointer;
    }
    destroy_ref_counted_element_range(game, to, vector->end, frame.at(0u));
    const u32 erased = (word(game, frame.at(0x10u)) - destination) & ~7u;
    vector->end = vector->end - erased;
}

} // namespace gt::game
