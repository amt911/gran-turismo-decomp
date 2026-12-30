// Functions that share the helpers of this file.
#include "gt/types/08BA.hpp"
#include "gt/types/08C5.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/game/typed.hpp"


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
        const u32 old_before = current->f4.f0;
        current->f0 = first;
        const u32 incoming = source->f4;
        const Ptr<Object_08BA9600_slot> slot = address_of(current->f4);
        if (incoming != old_before) {
            if (incoming != 0u) count_up(game, incoming + 4u);
            const u32 old = slot->f0;
            if (old != 0u && drop_reference(game, old, 4u, 8u)) drop_reference(game, old, 8u, 0xCu);
            slot->f0 = incoming;
        }
        ++current;
    } while (current != end);
}

// Inserts into the stream table at slot 0x24: builds a small key at frame[0], finds the object's stream state,
// calls the virtual insert method, and on success updates the state flags. Arguments are the object and a value.
GT_FUNCTION(0x08C57A68u, extract_number_from_stream, Word, (Game &game, Ptr<Object_08C57A68> self, u32 argument)) {
    Frame frame(game, 0x40u);
    forward_locale_digit_step(game, frame.at(0u), pointer_cast<Object_08C55FDC_1>(self), 0u);
    if (u8_at(game, frame.at(0u)) == 0u) return self;
    const u32 vtable = self->f0;
    put(game, frame.at(4u), 0u);
    const Ptr<Object_08C57A68_base> base = self + word(game, vtable - 0xCu);
    const Ptr<Object_08C57A68_object> object = base->f84;
    if (object == 0u) {
        func_08B5A9FC(game);
        begin_catch(game, 0u);
        const Ptr<Object_08C57A68_state> state = self + word(game, self->f0 - 0xCu);
        const u32 flags = state->f14 | 1u;
        const u32 low = state->f10 & 1u;
        state->f14 = flags;
        if (low == 0u) {
            end_catch(game);
            const u32 flag = word(game, frame.at(4u));
            if (flag == 0u) return self;
            const Ptr<Object_08C57A68_adjusted> adjusted = self + word(game, self->f0 - 0xCu);
            Ios_clear(game, pointer_cast<Object_08C54CFC>(adjusted), adjusted->f14 | flag);
            return self;
        }
        func_08B6250C(game);
        end_catch(game);
        return static_cast<u32>(func_08B75710(game, state));
    }
    put(game, frame.at(0x18u), base->f78);
    put(game, frame.at(0x14u), 0xFFFFFFFFu);
    put(game, frame.at(0x1Cu), 0xFFFFFFFFu);
    put(game, frame.at(0x10u), 0u);
    high_word_before(game, 0xFFFFFFFFu);
    const GuestResult answer = call_pointer(game, object->f0->f24, {object, frame.at(0x18u), frame.at(0x10u), base, frame.at(4u), argument});
    put(game, frame.at(8u), answer.v0);
    put(game, frame.at(0xCu), answer.v1);
    put(game, frame.at(0x20u), answer.v0);
    put(game, frame.at(0x24u), answer.v1);
    const u32 flag = word(game, frame.at(4u));
    if (flag == 0u) return self;
    const Ptr<Object_08C57A68_adjusted_v2> adjusted = self + word(game, self->f0 - 0xCu);
    Ios_clear(game, pointer_cast<Object_08C54CFC>(adjusted), adjusted->f14 | flag);
    return self;
}

} // namespace gt::game
