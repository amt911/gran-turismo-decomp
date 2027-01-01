// Structured rewrites of functions from 0883627C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C9B.hpp"
#include "gt/globals/08CF1.hpp"
#include "gt/functions/0883.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0883627C {

using namespace gt::game::structured;

} // namespace st_0883627C
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_0883627C;

// Tail call to 0x08836124 with t0 = 0x08CF1B30 (other arguments pass through).
GT_FUNCTION(0x0883627Cu, mRaceSound_muffler_hpf_freq, Word, (Game &game, u32 out, u32 context, u32 argc, u32 args)) {
    return access_filter_freq_pair(game, out, context, argc, args, pointer_cast<Object_08836124_4>(&g_muffler_hpf_settings));
}

// Tail call to 0x08836124 with t0 = 0x08CF1B4C.
GT_FUNCTION(0x08836288u, mRaceSound_muffler_lpf_freq, Word, (Game &game, u32 out, u32 context, u32 argc, u32 args)) {
    return access_filter_freq_pair(game, out, context, argc, args, pointer_cast<Object_08836124_4>(&g_muffler_lpf_settings));
}

// Calls 0x08836124 with the same four arguments and the address 0x08CF1B68 as the last one.
GT_FUNCTION(0x08836294u, mRaceSound_engine_hpf_freq, Word, (Game &game, u32 first, u32 second, u32 count, u32 source)) {
    return access_filter_freq_pair(game, first, second, count, source, pointer_cast<Object_08836124_4>(&g_engine_hpf_settings));
}

// Calls 0x08836124 with the same four arguments and the address 0x08CF1B84 as the last one.
GT_FUNCTION(0x088362A0u, mRaceSound_engine_lpf_freq, Word, (Game &game, u32 first, u32 second, u32 count, u32 source)) {
    return access_filter_freq_pair(game, first, second, count, source, pointer_cast<Object_08836124_4>(&g_engine_lpf_settings));
}

// Calls 0x088362AC with the same four arguments and the address 0x08CF1B30 as the last one.
GT_FUNCTION(0x08836514u, mRaceSound_muffler_hpf_gain, Word, (Game &game, u32 result, u32 second, u32 count, u32 source)) {
    return access_filter_gains(game, result, second, count, source, &g_muffler_hpf_settings);
}

// Calls 0x088362AC with the same four arguments and the address 0x08CF1B4C as the last one.
GT_FUNCTION(0x08836520u, mRaceSound_muffler_lpf_gain, Word, (Game &game, u32 result, u32 second, u32 count, u32 source)) {
    return access_filter_gains(game, result, second, count, source, &g_muffler_lpf_settings);
}

// Calls 0x088362AC with the same four arguments and the address 0x08CF1B68 as the last one.
GT_FUNCTION(0x0883652Cu, mRaceSound_engine_hpf_gain, Word, (Game &game, u32 result, u32 second, u32 count, u32 source)) {
    return access_filter_gains(game, result, second, count, source, &g_engine_hpf_settings);
}

// Calls 0x088362AC with the same four arguments and the address 0x08CF1B84 as the last one.
GT_FUNCTION(0x08836538u, mRaceSound_engine_lpf_gain, Word, (Game &game, u32 result, u32 second, u32 count, u32 source)) {
    return access_filter_gains(game, result, second, count, source, &g_engine_lpf_settings);
}

// Calls 0x08836FD4 with the same four arguments and the address 0x08CF1B30 as the last one.
GT_FUNCTION(0x08837114u, mRaceSound_muffler_hpf_type, Void, (Game &game, u32 first, u32 second, u32 count, u32 source)) {
    access_value_by_name(game, first, second, count, source, pointer_cast<Object_08836FD4_4>(&g_muffler_hpf_settings));
}

// Calls 0x08836FD4 with the same four arguments and the address 0x08CF1B68 as the last one.
GT_FUNCTION(0x08837120u, mRaceSound_engine_hpf_type, Void, (Game &game, u32 first, u32 second, u32 count, u32 source)) {
    access_value_by_name(game, first, second, count, source, pointer_cast<Object_08836FD4_4>(&g_engine_hpf_settings));
}

} // namespace gt::game
