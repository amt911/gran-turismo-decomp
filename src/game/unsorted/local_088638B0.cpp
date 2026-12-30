// Functions that share the helpers of this file.
#include "gt/types/0885.hpp"
#include "gt/types/shared.hpp"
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
GT_FUNCTION(0x088638B0u, reset_held_members, Void, (Game &game, Ptr<Object_0885F3C0> self)) {
    const Ptr<Object_088D8CA8_1> base = address_of(self->shared_members);
    GT_FRAME(0x50u);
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
    base->f0 = 0u;
    release_object(game, self->shared_members.f4);
    self->shared_members.f4 = 0u;
    base->f8 = word(game, frame.at(0xCu));
    assign_object(game, base + 0xCu, word(game, frame.at(0x10u)));
    base->f10 = word(game, frame.at(0x14u));
    assign_object(game, base + 0x14u, word(game, frame.at(0x18u)));
    base->f18 = word(game, frame.at(0x1Cu));
    assign_object(game, base + 0x1Cu, word(game, frame.at(0x20u)));
    assign_shared_entry_vector(game, address_of(base->entry_vector), frame.at(0x24u));
    destroy_shared_entry_range_2(game, word(game, frame.at(0x24u)), word(game, frame.at(0x28u)), frame.at(0u));
    const u32 buffer = word(game, frame.at(0x24u));
    if (buffer != 0u) gt_libc_free(game, buffer);
    release_object(game, word(game, frame.at(0x20u)));
    release_object(game, word(game, frame.at(0x18u)));
    release_object(game, word(game, frame.at(0x10u)));
    release_object(game, word(game, frame.at(8u)));
    destroy_two_shared_pointer_members(game, address_of(self->held_members));
}

} // namespace gt::game
