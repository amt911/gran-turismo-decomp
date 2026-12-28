// Functions that share the helpers of this file.
#include "gt/types/0884.hpp"
#include "gt/functions/0884.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

static u32 assign_integer_016(Game &game, u32 output, u32 holder, u32 number) {
    adhoc_new_integer_object(game, holder, number);
    if (output != holder) gt_core_holder_reset(game, output, word(game, holder));
    return gt_core_holder_destroy(game, holder);
}

} // namespace

// Attribute rolling_player_grid: with mode > 0 sets it from the value object in *source, else stores it in *output as an integer.
GT_FUNCTION(0x0884AC2Cu, MRaceParameter_rolling_player_grid, Word, (Game &game, u32 output, u32 handle, u32 modeArg, Ptr<Object_0884AC2C_3> source)) {
    const s32 mode = signed_of(modeArg);
    Frame frame(game, 0x30u);
    const u32 holder = frame.at(mode > 0 ? 8u : 4u);
    func_08847008(game, holder, handle);
    const u32 object = word(game, holder);
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_088D4FB4> converted = func_08846E50(game, object);
    gt_core_holder_destroy(game, holder);
    if (mode > 0) {
        const u32 subject = source->f0;
        if (subject == 0u) gt_core_null_object_check(game);
        const u32 value = call_virtual(game, subject, 0x3Cu, {subject}).v0;
        return RaceParameter_set_rolling_player_grid(game, converted, value);
    }
    const u32 number = RaceParameter_rolling_player_grid(game, converted);
    return assign_integer_016(game, output, frame.at(0u), number);
}

// Attribute packet_timeout_interval, third of its three halfwords: with mode > 0 sets it from the value object in *source,
// else stores it in *output as an integer.
GT_FUNCTION(0x0884AF5Cu, MRaceParameter_packet_timeout_lag, Word, (Game &game, u32 output, u32 handle, u32 modeArg, Ptr<Object_0884AF5C_3> source)) {
    const s32 mode = signed_of(modeArg);
    Frame frame(game, 0x30u);
    const u32 holder = frame.at(4u);
    func_08847008(game, holder, handle);
    const u32 object = word(game, holder);
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_08861CB0_1> converted = func_08846E50(game, object);
    gt_core_holder_destroy(game, holder);
    RaceParameter_packet_timeouts(game, converted, frame.at(8u), frame.at(0xAu), frame.at(0xCu));
    if (mode > 0) {
        const u32 subject = source->f0;
        if (subject == 0u) gt_core_null_object_check(game);
        const u32 value = call_virtual(game, subject, 0x3Cu, {subject}).v0 & 0xFFFFu;
        const u32 first = u16_at(game, frame.at(8u));
        const u32 second = u16_at(game, frame.at(0xAu));
        put16(game, frame.at(0xCu), value);
        return RaceParameter_set_packet_timeouts(game, converted, first, second, value);
    }
    return assign_integer_016(game, output, frame.at(0u), u16_at(game, frame.at(0xCu)));
}

} // namespace gt::game
