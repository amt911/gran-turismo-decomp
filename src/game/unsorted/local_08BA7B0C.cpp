// Functions that share the helpers of this file.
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

u32 fetch_add(Runtime &rt, u32 address, u32 delta) {
    const u32 old = word(rt, address);
    put(rt, address, old + delta);
    return old;
}

} // namespace

GT_FUNCTION(0x08BA7B0Cu, func_08BA7B0C, Void, (Game &game, u32 vector, u32 destination, u32 source)) {
    Frame frame(game, 0x50u);
    put(game, frame.at(0x10u), source);
    const s32 count = static_cast<s32>(word(game, vector + 4u) - source) >> 3;
    u32 to = destination;
    u32 from = source;
    for (s32 index = 0; index < count; ++index, to += 8u, from += 8u) {
        const u32 old_pointer = word(game, to + 4u);
        put(game, to, word(game, from));
        const u32 new_pointer = word(game, from + 4u);
        if (new_pointer == old_pointer) continue;
        if (new_pointer != 0u) fetch_add(game, new_pointer + 4u, 1u);
        const u32 released = word(game, to + 4u);
        if (released != 0u) {
            if (fetch_add(game, released + 4u, 0xFFFFFFFFu) != 1u) {
                put(game, to + 4u, new_pointer);
                continue;
            }
            own_call_virtual(game, released, 8u);
            if (fetch_add(game, released + 8u, 0xFFFFFFFFu) != 1u) {
                put(game, to + 4u, new_pointer);
                continue;
            }
            own_call_virtual(game, released, 0xCu);
        }
        put(game, to + 4u, new_pointer);
    }
    func_08BA7AC8(game, to, word(game, vector + 4u), frame.at(0u));
    const u32 erased = (word(game, frame.at(0x10u)) - destination) & ~7u;
    put(game, vector + 4u, word(game, vector + 4u) - erased);
}

} // namespace gt::game
