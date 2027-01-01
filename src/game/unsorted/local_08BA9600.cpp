// Functions that share the helpers of this file.
#include "gt/types/08BA.hpp"
#include "gt/types/08C5.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/stream_failure.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Drops one reference to a control block: decrements its count and, when that was the last one,
// calls the virtual method at slot_at with the block as its argument. Returns true when it called it.
bool drop_reference(Game &game, u32 entry, u32 count_at, u32 slot_at) {
    if (!count_down(game, entry + count_at)) return false;
    call_virtual(game, entry, slot_at, {entry});
    return true;
}

} // namespace

// List copy (0x20 frame): the source pairs replace the destination pairs; new pointers gain a reference,
// old ones lose one. Arguments are the destination list start, its end, and the source list.
GT_FUNCTION(0x08BA9600u, copy_shared_pair_list, Void, (Game &game, Ptr<Object_08BA8D90_1> dst, Ptr<Object_08BA8D90_1> end, Ptr<Object_08BA9600_2> source)) {
    GT_FRAME(0x20u);
    if (dst == end) return;
    Ptr<Object_08BA8D90_1> current = dst;
    do {
        const u32 first = source->f0;
        const u32 old_before = current->f4.old_value;
        current->f0 = first;
        const u32 incoming = source->incoming;
        const Ptr<Object_08BA9600_slot> slot = address_of(current->f4);
        if (incoming != old_before) {
            if (incoming != 0u) count_up(game, incoming + 4u);
            const u32 old = slot->old_value;
            if (old != 0u && drop_reference(game, old, 4u, 8u)) drop_reference(game, old, 8u, 0xCu);
            slot->old_value = incoming;
        }
        ++current;
    } while (current != end);
}

} // namespace gt::game
