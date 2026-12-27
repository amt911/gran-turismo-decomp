// Structured rewrites of functions from 08BADF14 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08BA.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BADF14 {

using namespace gt::game::structured;

} // namespace st_08BADF14
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08BADF14;

// Tail-calls the virtual method at slot 0x80 of the object at *self with (self, 0).
GT_FUNCTION(0x08BADF14u, func_08BADF14, Word, (Game &game, u32 self)) {
    const u32 table = word(game, self);
    low_word_before(game, table);
    return call_address(game, word(game, table + 0x80u), {self, 0u}).v0;
}

// Assigns the pooled handle *other (count at +0x10 raised when non-null) to *self, releasing the old one through
// 0x08BB1F48's pool (0x08BB1D0C allocator, node at +0x1C, 0x08BB1FF0) when its count drops to zero. Returns self.
GT_FUNCTION(0x08BB2660u, func_08BB2660, Void, (Game &game, u32 self, u32 other)) {
    Frame frame(game, 0x30u);
    const u32 incoming = word(game, other);
    if (incoming != 0u) put(game, incoming + 0x10u, word(game, incoming + 0x10u) + 1u);
    const u32 old = word(game, self);
    put(game, self, incoming);
    if (old != 0u) {
        const u32 uses = word(game, old + 0x10u) - 1u;
        put(game, old + 0x10u, uses);
        if (uses == 0u) {
            const u32 link = word(game, old + 0xCu);
            const u32 pool = func_08BB1F48(game);
            put(game, frame.at(0u), 4u);
            u32 node = word(game, pool + 0x34u);
            if (node == 0u || word(game, node + 0x10u) != 4u) {
                node = word(game, func_08BB1D0C(game, word(game, pool + 0x24u), word(game, pool + 0x28u), frame.at(0u), 0x08BB1B40u));
                put(game, pool + 0x34u, node);
            }
            if (link != 0u) {
                const u32 count = word(game, node + 0x1Cu) - 1u;
                const u32 head = word(game, node + 0xCu);
                put(game, node + 0x1Cu, count);
                put(game, link, head);
                put(game, node + 0xCu, link);
            }
            put(game, old + 0xCu, 0u);
            func_08BB1FF0(game, old);
            const u32 handles = func_08BB1F48(game);
            put(game, frame.at(0u), 0x14u);
            u32 entry = word(game, handles + 0x34u);
            if (entry == 0u || word(game, entry + 0x10u) != 0x14u) {
                entry = word(game, func_08BB1D0C(game, word(game, handles + 0x24u), word(game, handles + 0x28u), frame.at(0u), 0x08BB1B40u));
                put(game, handles + 0x34u, entry);
            }
            const u32 count = word(game, entry + 0x1Cu) - 1u;
            const u32 head = word(game, entry + 0xCu);
            put(game, entry + 0x1Cu, count);
            put(game, old, head);
            put(game, entry + 0xCu, old);
        }
    }
}

// Tail-calls the virtual method at slot +8 of the object in a1 on itself, or returns immediately when it is null.
GT_FUNCTION(0x08BDAEBCu, func_08BDAEBC, Void, (Game &game, u32, u32 object)) {
    if (object == 0u) return;
    const u32 table = word(game, object);
    call_address(game, word(game, table + 8u), {object, object});
}

} // namespace gt::game

