// Functions that share the helpers of this file.
#include "gt/globals/08CAD.hpp"
#include "gt/types/088D.hpp"
#include "gt/types/088E.hpp"
#include "gt/functions/088E.hpp"
#include "gt/functions/08A3.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 call_vtable_in_v0(Game &game, u32 object, u32 slot, std::initializer_list<u32> arguments) {
    u32 answer = 0u;
    u32 method_address = 0u;
    low_word_before(game, word(game, object)); answer = word(game, object);
    method_address = word(game, answer + slot);
    return call_address(game, method_address, arguments, {}).v0;
}

u32 produce(Game &game, u32 producer, u32 object_address, u32 message) {
    call_address(game, producer, {object_address});
    const u32 object = word(game, object_address);
    if (object == 0u) gt_core_null_object_check(game);
    return object;
}

} // namespace

// 0x088E59A0(self): each of the members at +4 (only when it exists) and +0 has its virtual slot 0x10 called and its
// +0x530 word cleared; then clear_state_if_two / set_byte_under_lock run on the first member's +0xA8, and v0 = (its virtual slot
// 0x38 answered non-zero).
GT_FUNCTION(0x088E59A0u, stop_both_members, Void, (Game &game, Ptr<Object_088DE24C_2> self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_088E43D0_helper> second = self->partner;
    if (second != 0u) {
        call_vtable_in_v0(game, second, 0x10u, {second});
        self->partner->f530 = 0u;
    }
    call_virtual(game, self->f0, 0x10u, {self->f0});
    self->f0->f530 = 0u;
    clear_state_if_two(game, self->f0->children[3u].f8);
    set_byte_under_lock(game, self->f0->children[3u].f8, 0u);
    (void)(0u < call_virtual(game, self->f0, 0x38u, {self->f0}).v0 ? 1u : 0u);
}

GT_FUNCTION(0x08A3B2A8u, MMusic_isPausing, Word, (Game &game, u32 result_holder, u32)) {
    GT_FRAME(0x20u);
    {
        const u32 out = result_holder;
        const Ptr<Object_08A3A328> object = produce(game, 0x08A3A9D0u, frame.at(0u), text_08CAD544);
        const u32 value = func_08A3A328(game, object);
        adhoc_new_integer_object(game, frame.at(4u), value);
        {
            u32 temporary = frame.at(4u);
            u32 object_address = frame.at(0u);
            {
                if (out != temporary) gt_core_holder_reset(game, out, word(game, temporary));
                gt_core_holder_destroy(game, temporary);
            }
            return gt_core_holder_destroy(game, object_address);
        }
    }
}

} // namespace gt::game
