// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Calls the object's bound method: target at +0x28, method or table slot at +0x30, adjustment at +0x34 (bit 0: virtual, rest: this offset).
static void call_bound_method_146(Game &game, u32 object) {
    const u32 adjust = word(game, object + 0x34u);
    const bool is_virtual = (adjust & 1u) != 0u;
    const u32 target = word(game, object + 0x28u);
    const u32 self = target + static_cast<u32>(signed_of(adjust) >> 1);
    u32 method;
    if (is_virtual) {
        const u32 table = word(game, self);
        method = word(game, table + word(game, object + 0x30u));
    } else {
        method = word(game, object + 0x30u);
    }
    call_address(game, method, {self, adjust, target});
}

// One step of `object` for `request`, holding the shared block at +0x2C. If neither the request nor the object's flags keep it,
// the child at +8 is told to go (slot 0xC) and dropped. Returns 1 when there is a block, else the flag or what 08AC05F4 gave.
static u32 step_object_146(Game &game, u32 object, u32 request) {
    GT_FRAME(0x10u);
    const u32 block = word(game, object + 0x2Cu);
    retain_block(game, block);
    put8(game, object + 0xCu, 1u);
    put8(game, object + 0xEu, 0u);
    call_bound_method_146(game, object);
    u32 keep = word(game, request + 0xA8u);
    if (keep != 0u) {
        keep = u8_at(game, object + 0xEu);
    } else {
        keep = u8_at(game, object + 0xDu);
        if (keep == 0u) keep = u8_at(game, object + 0xEu);
    }
    u32 result = keep;
    if (keep == 0u) {
        const u32 child = word(game, object + 8u);
        call_virtual(game, child, 0xCu, {child, 0u});
        result = clear_child_four_words(game, object);
        put(game, object + 8u, 0u);
    }
    if (block == 0u) return result;
    if (!count_down(game, block + 4u)) return 1u;
    call_virtual(game, block, 8u, {block});
    if (!count_down(game, block + 8u)) return 1u;
    const u32 table = word(game, block);
    const u32 destroy = word(game, table + 0xCu);
    frame.close();
    low_word_before(game, table);
    return call_address(game, destroy, {block}).v0;
}

} // namespace

// One step of the object for the request (see step_object_146).
GT_FUNCTION(0x08BD6A6Cu, step_for_request, Word, (Game &game, Ptr<Object_088AFBA4> object, Ptr<Object_08BD6A6C_1> request)) {
    return step_object_146(game, object, request);
}

// One step of the object for the request (see step_object_146).
GT_FUNCTION(0x08BD7070u, step_for_request_2, Word, (Game &game, Ptr<Object_088AFBA4> object, Ptr<Object_08BD6A6C_1> request)) {
    return step_object_146(game, object, request);
}

} // namespace gt::game
