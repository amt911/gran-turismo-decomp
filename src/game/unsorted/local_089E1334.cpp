// Functions that share the helpers of this file.
#include "gt/functions/089E.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Reads a holder's object, calls its virtual method at slot 0x54, writes the returned float into two
// frames and applies two modes to the object.
void write_float_pair(Game &game, u32 source, u32 count, u32 holder, u32 first_mode, u32 second_mode) {
    Frame frame(game, 0x30u);
    if (static_cast<s32>(count) <= 0) return;
    func_089E1104(game, frame.at(0u), source);
    const u32 object = word(game, holder);
    if (object == 0u) gt_core_null_object_check(game);
    const GuestResult result = call_virtual(game, object, 0x54u, {object});
    const u32 first_object = word(game, frame.at(0u));
    put_float(game, frame.at(0xCu), result.f0);
    put_float(game, frame.at(0x10u), 1.0f);
    put_float(game, frame.at(4u), result.f0);
    put(game, frame.at(8u), 0u);
    if (first_object == 0u) gt_core_null_object_check(game);
    func_089E0550(game, first_object, first_mode, frame.at(4u));
    const u32 second_object = word(game, frame.at(0u));
    if (second_object == 0u) gt_core_null_object_check(game);
    func_089E0550(game, second_object, second_mode, frame.at(0xCu));
    gt_core_holder_destroy(game, frame.at(0u));
}

} // namespace

// Writes a float pair with first mode 0 and second mode 3 using the source, count and holder arguments.
GT_FUNCTION(0x089E1334u, func_089E1334, Void, (Game &game, u32, u32 source, u32 count, u32 holder)) {
    write_float_pair(game, source, count, holder, 0u, 3u);
}

// Writes a float pair with first mode 1 and second mode 2 using the source, count and holder arguments.
GT_FUNCTION(0x089E13FCu, func_089E13FC, Void, (Game &game, u32, u32 source, u32 count, u32 holder)) {
    write_float_pair(game, source, count, holder, 1u, 2u);
}

} // namespace gt::game
