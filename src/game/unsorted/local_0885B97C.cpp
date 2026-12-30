// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// Shared body of release_chain_and_array_2 and release_chain_and_array_3: same asm, addresses shifted only. Four optional
// release steps on the object's fields 0x7C, 0x80, 0x84, 0x88, then an array destroy (392-byte elements, count
// before the array), then a tail call.
u32 release_chain_and_array(Game &game, u32 self) {
    GT_FRAME(0x10u);

    u32 a0 = word(game, self);
    u32 s0 = word(game, a0 + 0x7Cu);
    if (s0 != 0u) {
        release_owned_object(game, s0);
        operator_delete(game, s0);
        a0 = word(game, self);
    }
    s0 = word(game, a0 + 0x80u);
    if (s0 != 0u) {
        release_handle_2(game, s0);
        operator_delete(game, s0);
        a0 = word(game, self);
    }
    s0 = word(game, a0 + 0x84u);
    if (s0 != 0u) {
        release_object_and_payload(game, s0);
        operator_delete(game, s0);
        a0 = word(game, self);
    }
    s0 = word(game, a0 + 0x88u);
    if (s0 != 0u) {
        destroy_element_array(game, s0);
        operator_delete(game, s0);
        a0 = word(game, self);
    }

    const u32 array = word(game, a0);
    if (array != 0u) {
        const u32 count = word(game, array - 4u);
        u32 end = array + count * 392u;
        if (array != end) {
            do {
                end -= 0x188u;
                func_0885D3A0(game, end);
            } while (word(game, word(game, self)) != end);
        }
        operator_delete_array(game, end - 8u);
        a0 = word(game, self);
    }
    operator_delete(game, a0);
    frame.close();
    return LightMutex_delete_mutex(game, self + 8u);
}

} // namespace

GT_FUNCTION(0x0885B97Cu, release_chain_and_array_2, Word, (Game &game, Ptr<Object_0885B97C> self)) {
    return release_chain_and_array(game, self);
}

GT_FUNCTION(0x0885BA8Cu, release_chain_and_array_3, Word, (Game &game, Ptr<Object_0885B97C> self)) {
    return release_chain_and_array(game, self);
}

} // namespace gt::game
