// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Calls the member function held in `self` (+0x28 object, +0x30 / +0x34 pointer to member) while keeping the control block at
// +0x2C alive, then, unless a flag forbids it, notifies and drops the object at +8. Gives what v0 holds at the end.
u32 call_member_and_release(Game &game, u32 self, u32 other) {
    GT_FRAME(0x10u);
    const u32 counted = word(game, self + 0x2Cu);
    if (counted != 0u) count_up(game, counted + 4u);
    const u32 member = word(game, self + 0x34u);
    put8(game, self + 0xCu, 1u);
    put8(game, self + 0xEu, 0u);
    const u32 base = word(game, self + 0x28u);
    const u32 adjusted = base + static_cast<u32>(signed_of(member) >> 1);
    u32 function = 0u;
    if ((member & 1u) != 0u) {
        const u32 table = word(game, adjusted);
        function = word(game, table + word(game, self + 0x30u));
        low_word_before(game, adjusted);
    } else {
        function = word(game, self + 0x30u);
        low_word_before(game, 1u);
    }
    high_word_before(game, function);
    call_address(game, function, {adjusted, member});
    u32 result = word(game, other + 0xA8u);
    bool skip = false;
    if (result != 0u) {
        result = u8_at(game, self + 0xEu);
        skip = result != 0u;
    } else {
        result = u8_at(game, self + 0xDu);
        skip = result != 0u;
        if (!skip) {
            result = u8_at(game, self + 0xEu);
            skip = result != 0u;
        }
    }
    if (!skip) {
        const u32 object = word(game, self + 8u);
        call_virtual(game, object, 0xCu, {object, 0u});
        result = clear_child_four_words(game, self);
        put(game, self + 8u, 0u);
    }
    if (counted == 0u) return result;
    if (!count_down(game, counted + 4u)) return 1u;
    call_virtual(game, counted, 8u, {counted});
    if (!count_down(game, counted + 8u)) return 1u;
    const u32 table = word(game, counted);
    const u32 destroy = word(game, table + 0xCu);
    frame.close();
    low_word_before(game, table);
    return call_address(game, destroy, {counted}).v0;
}

} // namespace

// Runs the pending member call of `self` for `other` and releases what it held.
GT_FUNCTION(0x08BD3924u, run_pending_member_call, Word, (Game &game, Ptr<Object_088AFBA4> self, Ptr<Object_08BD3924_1> other)) {
    return call_member_and_release(game, self, other);
}

// Runs the pending member call of `self` for `other` and releases what it held.
GT_FUNCTION(0x08BE0AC0u, run_pending_member_call_2, Word, (Game &game, Ptr<Object_088AFBA4> self, Ptr<Object_08BD3924_1> other)) {
    return call_member_and_release(game, self, other);
}

// Runs the pending member call of `self` for `other` and releases what it held.
GT_FUNCTION(0x08BE10C4u, run_pending_member_call_3, Word, (Game &game, Ptr<Object_088AFBA4> self, Ptr<Object_08BD3924_1> other)) {
    return call_member_and_release(game, self, other);
}

} // namespace gt::game
