// Functions that share the helpers of this file.
#include "gt/globals/08CBF.hpp"
#include "gt/globals/08CC1.hpp"
#include "gt/globals/08CC2.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Destroys an object: releases its handler, then each owned member in turn, tail-calling the final destroy or cleanup.
void destroy_object(Game &game, u32 self, u32 first_vtable, u32 release, bool clear_argument, bool member_tail) {
    GT_FRAME(0x10u);
    put(game, self, first_vtable);
    const u32 handler = word(game, self + 0x8u);
    if (handler != 0u) {
        if (clear_argument) call_address(game, release, {handler, 0u});
        else call_address(game, release, {handler});
    }
    put(game, self, methods_08CC2F78);
    const u32 offsets[4] = {0x28u, 0x20u, 0x14u, 0x0Cu};
    for (unsigned i = 0; i < 4u; ++i) {
        const u32 member = word(game, self + offsets[i]);
        if (member == 0u) continue;
        if (!count_down(game, member + 4u)) continue;
        call_virtual(game, member, 8u, {member});
        if (!count_down(game, member + 8u)) continue;
        const u32 table = word(game, member);
        if (member_tail && i == 3u) {
            frame.close();
            low_word_before(game, table);
            call_address(game, word(game, table + 0xCu), {member});
            return;
        }
        call_virtual(game, member, 0xCu, {member});
    }
    if (!member_tail) {
        frame.close();
        operator_delete(game, self);
    }
}

} // namespace

// Destroys the object with the first vtable and releases its handler, tail-calling the final member's destroy.
GT_FUNCTION(0x08B98B8Cu, Class_08CBFBC8_destroy, Void, (Game &game, Ptr<Object_08B975B8> self)) {
    destroy_object(game, self, methods_08CBFBC8, 0x08AF75A0u, false, true);
}

// Destroys the object with the first vtable and releases its handler, then tail-calls the base cleanup.
GT_FUNCTION(0x08B98D98u, Class_08CBFBC8_destroy_and_free, Void, (Game &game, Ptr<Object_08B975B8> self)) {
    destroy_object(game, self, methods_08CBFBC8, 0x08AF75A0u, false, false);
}

// Destroys the object with the second vtable, clearing the handler argument, and tail-calls the final member's destroy.
GT_FUNCTION(0x08BA6C60u, Class_08CC1768_destroy, Void, (Game &game, Ptr<Object_08BA616C> self)) {
    destroy_object(game, self, methods_08CC1768, 0x08AF8AB0u, true, true);
}

// Destroys the object with the second vtable, clearing the handler argument, then tail-calls the base cleanup.
GT_FUNCTION(0x08BA6E6Cu, Class_08CC1768_destroy_and_free, Void, (Game &game, Ptr<Object_08BA616C> self)) {
    destroy_object(game, self, methods_08CC1768, 0x08AF8AB0u, true, false);
}

} // namespace gt::game
