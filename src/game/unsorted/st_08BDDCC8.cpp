// Structured rewrites of functions from 08BDDCC8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B3.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Destroys the 0x1C-byte records in [first, end): 0x08BDD7C8 on the words at +0x10/+0x14 and free of the +0x10 pointer,
// then 0x08BDD7B8 on the words at +0/+4 and free of the +0 pointer. Leaves the last free's result in v0.
GT_FUNCTION(0x08BDDCC8u, func_08BDDCC8, Void, (Game &game, u32 first, u32 end)) {
    Frame frame(game, 0x30u);
    if (first == end) return;
    u32 current = first;
    u32 slot = first + 4u;
    for (;;) {
        const u32 upper = word(game, slot + 0xCu);
        func_08BDD7C8(game, upper, word(game, slot + 0x10u));
        const u32 first_pointer = word(game, slot + 0xCu);
        if (first_pointer != 0u) gt_libc_free(game, first_pointer);
        const u32 lower = word(game, slot);
        func_08BDD7B8(game, lower, word(game, slot + 4u));
        const u32 second_pointer = word(game, slot);
        slot += 0x1Cu;
        if (second_pointer != 0u) gt_libc_free(game, second_pointer);
        current += 0x1Cu;
        if (current == end) return;
    }
}

// Stores vtable 0x08CC68C0 into the object, calls the method at the table entry indexed by flags>>1 (direct at +0xC when
// flags bit 0 is clear, else the entry's pointer offset by +0xC), then stores vtable 0x08CC52E0; leaves 0x08CC52E0 in v0.
GT_FUNCTION(0x08BE06B0u, func_08BE06B0, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 flags = word(game, self + 0x10u);
    put(game, self, 0x08CC68C0u);
    const u32 index = static_cast<u32>(signed_of(flags) >> 1);
    const u32 base = word(game, self + 8u);
    const u32 entry = base + index;
    if ((flags & 1u) == 0u) {
        call_pointer(game, word(game, self + 0xCu), {entry});
    } else {
        const u32 record = word(game, entry);
        const u32 offset = word(game, self + 0xCu);
        const u32 target = word(game, record + offset);
        call_pointer(game, target, {entry});
    }
    put(game, self, 0x08CC52E0u);
    return 0x08CC52E0u;
}

} // namespace gt::game
