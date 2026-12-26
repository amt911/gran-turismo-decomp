// Functions that share the helpers of this file.
#include "gt/functions/0886.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

void release_object(Game &game, u32 object) {
    if (object == 0u) return;
    const u32 strong = word(game, object + 4u) - 1u;
    put(game, object + 4u, strong);
    if (strong != 0u) return;
    call_pointer(game, word(game, word(game, object) + 8u), {object});
    const u32 weak = word(game, object + 8u) - 1u;
    put(game, object + 8u, weak);
    if (weak != 0u) return;
    call_pointer(game, word(game, word(game, object) + 0xCu), {object});
}

void assign_object(Game &game, u32 slot, u32 object) {
    if (object == word(game, slot)) return;
    if (object != 0u) put(game, object + 4u, word(game, object + 4u) + 1u);
    release_object(game, word(game, slot));
    put(game, slot, object);
}

} // namespace

// 0x088638B0 (a0 = self): resets a set of members — the shared_ptr at +0x44E0 is released, the one at +0x44DC is cleared,
// six more at +0x44E4..+0x44F8 are assigned the null temporaries the compiler zeroes on the stack, the vector at +0x44FC
// is cleared through 0x08B90024 with an empty {0, 0} range, and 0x0896275C finishes on self + 0x44CC.
GT_FUNCTION(0x088638B0u, func_088638B0, Void, (Game &game, u32 self)) {
    const u32 base = self + 0x44DCu;
    Frame frame(game, 0x50u);
    // The stack temporaries the original zeroes in its prologue; the values the body reads are those zeroes.
    put(game, frame.at(4u), 0u);
    put(game, frame.at(0xCu), 0u);
    put(game, frame.at(0x10u), 0u);
    put(game, frame.at(0x14u), 0u);
    put(game, frame.at(0x1Cu), 0u);
    put(game, frame.at(0x20u), 0u);
    put(game, frame.at(0x24u), 0u);
    put(game, frame.at(0x28u), 0u);
    put(game, frame.at(0x2Cu), 0u);
    put(game, frame.at(8u), 0u);
    put(game, frame.at(0x18u), 0u);
    put(game, base, 0u);
    release_object(game, word(game, self + 0x44E0u));
    put(game, self + 0x44E0u, 0u);
    put(game, base + 8u, word(game, frame.at(0xCu)));
    assign_object(game, base + 0xCu, word(game, frame.at(0x10u)));
    put(game, base + 0x10u, word(game, frame.at(0x14u)));
    assign_object(game, base + 0x14u, word(game, frame.at(0x18u)));
    put(game, base + 0x18u, word(game, frame.at(0x1Cu)));
    assign_object(game, base + 0x1Cu, word(game, frame.at(0x20u)));
    func_08B90024(game, base + 0x20u, frame.at(0x24u));
    func_08B8FE44(game, word(game, frame.at(0x24u)), word(game, frame.at(0x28u)), frame.at(0u));
    const u32 buffer = word(game, frame.at(0x24u));
    if (buffer != 0u) gt_libc_free(game, buffer);
    release_object(game, word(game, frame.at(0x20u)));
    release_object(game, word(game, frame.at(0x18u)));
    release_object(game, word(game, frame.at(0x10u)));
    release_object(game, word(game, frame.at(8u)));
    func_0896275C(game, self + 0x44CCu);
}

} // namespace gt::game
