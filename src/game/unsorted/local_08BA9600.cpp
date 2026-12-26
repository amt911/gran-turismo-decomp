// Functions that share the helpers of this file.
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
GT_FUNCTION(0x08BA9600u, func_08BA9600, Void, (Game &game, u32 dst, u32 end, u32 source)) {
    Frame frame(game, 0x20u);
    if (dst == end) return;
    u32 current = dst;
    do {
        const u32 first = word(game, source);
        const u32 old_before = word(game, current + 4u);
        put(game, current, first);
        const u32 incoming = word(game, source + 4u);
        const u32 slot = current + 4u;
        if (incoming != old_before) {
            if (incoming != 0u) count_up(game, incoming + 4u);
            const u32 old = word(game, slot);
            if (old != 0u && drop_reference(game, old, 4u, 8u)) drop_reference(game, old, 8u, 0xCu);
            put(game, slot, incoming);
        }
        current += 8u;
    } while (current != end);
}

// Inserts into the stream table at slot 0x24: builds a small key at frame[0], finds the object's stream state,
// calls the virtual insert method, and on success updates the state flags. Arguments are the object and a value.
GT_FUNCTION(0x08C57A68u, func_08C57A68, Word, (Game &game, u32 self, u32 argument)) {
    Frame frame(game, 0x40u);
    func_08C55FDC(game, frame.at(0u), self, 0u);
    if (u8_at(game, frame.at(0u)) == 0u) return self;
    const u32 vtable = word(game, self);
    put(game, frame.at(4u), 0u);
    const u32 base = self + word(game, vtable - 0xCu);
    const u32 object = word(game, base + 0x84u);
    if (object == 0u) {
        func_08B5A9FC(game);
        func_08B62198(game, 0u);
        const u32 state = self + word(game, word(game, self) - 0xCu);
        const u32 flags = word(game, state + 0x14u) | 1u;
        const u32 low = word(game, state + 0x10u) & 1u;
        put(game, state + 0x14u, flags);
        if (low == 0u) {
            func_08B62260(game);
            const u32 flag = word(game, frame.at(4u));
            if (flag == 0u) return self;
            const u32 adjusted = self + word(game, word(game, self) - 0xCu);
            func_08C54CFC(game, adjusted, word(game, adjusted + 0x14u) | flag);
            return self;
        }
        func_08B6250C(game);
        func_08B62260(game);
        return static_cast<u32>(func_08B75710(game, state));
    }
    put(game, frame.at(0x18u), word(game, base + 0x78u));
    put(game, frame.at(0x14u), 0xFFFFFFFFu);
    put(game, frame.at(0x1Cu), 0xFFFFFFFFu);
    put(game, frame.at(0x10u), 0u);
    high_word_before(game, 0xFFFFFFFFu);
    const GuestResult answer = call_pointer(game, word(game, word(game, object) + 0x24u),
        {object, frame.at(0x18u), frame.at(0x10u), base, frame.at(4u), argument});
    put(game, frame.at(8u), answer.v0);
    put(game, frame.at(0xCu), answer.v1);
    put(game, frame.at(0x20u), answer.v0);
    put(game, frame.at(0x24u), answer.v1);
    const u32 flag = word(game, frame.at(4u));
    if (flag == 0u) return self;
    const u32 adjusted = self + word(game, word(game, self) - 0xCu);
    func_08C54CFC(game, adjusted, word(game, adjusted + 0x14u) | flag);
    return self;
}

} // namespace gt::game
