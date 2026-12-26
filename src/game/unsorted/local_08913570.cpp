// Functions that share the helpers of this file.
#include "gt/functions/0891.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

bool drop_count(Runtime &rt, u32 address) {
    const u32 previous = word(rt, address);
    put(rt, address, previous - 1u);
    return previous == 1u;
}

void release(Game &game, u32 object) {
    if (object == 0u) return;
    if (!drop_count(game, object + 4u)) return;
    call_pointer(game, word(game, word(game, object) + 8u), {object});
    if (!drop_count(game, object + 8u)) return;
    call_pointer(game, word(game, word(game, object) + 0xCu), {object});
}

} // namespace

GT_FUNCTION(0x08913570u, func_08913570, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    func_0891352C(game, self);
    // Four 0x40-byte elements, each with the four members at +0x34, +0x2C, +0x1C, +0xC.
    const u32 last = self + 0x800u;
    for (u32 element = self + 0x900u;;) {
        if (element == last) break;
        element -= 0x40u;
        release(game, word(game, element + 0x34u));
        release(game, word(game, element + 0x2Cu));
        release(game, word(game, element + 0x1Cu));
        release(game, word(game, element + 0x0Cu));
    }
    release(game, word(game, self + 0x110u));
    release(game, word(game, self + 0x108u));
    release(game, word(game, self + 0x100u));
    release(game, word(game, self + 0xF8u));
    release(game, word(game, self + 0xF0u));
    // The two 8-byte records at self + 0xE4 and self + 0xDC: their pointer at +4.
    release(game, word(game, self + 0xE4u + 4u));
    release(game, word(game, self + 0xDCu + 4u));
    release(game, word(game, self + 0xD8u));
    func_08AB9194(game, self + 0xB0u);
    func_08AB9194(game, self + 0x8Cu);
    func_08AB9194(game, self + 0x68u);
    func_08AB9194(game, self + 0x44u);
    release(game, word(game, self + 0x40u));
    release(game, word(game, self + 0x38u));
    frame.close();
    func_08B28DC4(game, self);
}

} // namespace gt::game
