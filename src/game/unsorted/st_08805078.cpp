// Structured rewrites of functions from 08805078 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0880.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Start-up sequence: 0x08B2DBF0(0x14D), FPU control register 31 cleared, eleven init calls, then a tail call to 0x08B1F178.
// The later calls take no arguments.
GT_FUNCTION(0x08805C70u, func_08805C70, Void, (Game &game)) {
    {
        Frame frame(game, 0x10u);
        set_clock_frequency(game, 0x14Du);
        game.ctx.fcr31 = 0u;
        func_08AD0974(game);
        install_exit_callback(game);
        start_controller_sampling_thread(game);
        create_thread_and_notify_instance(game);
        func_08AD0820(game);
        register_power_callback_once(game);
        register_umd_callback_once(game);
        register_memory_stick_callback_once(game);
        pass_product_number_to_network(game);
        initialize_threads_and_poll_entries(game);
        initialize_modules_in_order(game);
    }
    gt::count_call(game.rt, game.ctx);  // TRY: the step that the dispatcher counted twice
    return call_listed_objects_slot_8(game);
}

// Takes no arguments: forwards to 0x08805034 with (1, 0xFFFF) and returns its result.
GT_FUNCTION(0x08805078u, func_08805078, Word, (Game &game)) {
    return initialize_or_destroy_static_object(game, 1u, 0xFFFFu);
}

// Takes no arguments: forwards to 0x08805034 with (0, 0xFFFF) and returns its result.
GT_FUNCTION(0x08805084u, func_08805084, Word, (Game &game)) {
    return initialize_or_destroy_static_object(game, 0u, 0xFFFFu);
}

// Takes no arguments: forwards to 0x08805090 with (1, 0xFFFF) and returns its result.
GT_FUNCTION(0x0880516Cu, func_0880516C, Word, (Game &game)) {
    return construct_or_destroy_globals(game, 1u, 0xFFFFu);
}

// Takes no arguments: forwards to 0x08805090 with (0, 0xFFFF) and returns its result.
GT_FUNCTION(0x08805178u, func_08805178, Word, (Game &game)) {
    return construct_or_destroy_globals(game, 0u, 0xFFFFu);
}

// Takes no arguments: forwards to 0x08805184 with (1, 0xFFFF) and returns its result.
GT_FUNCTION(0x08805220u, func_08805220, Word, (Game &game)) {
    return construct_or_destroy_two_globals(game, 1u, 0xFFFFu);
}

// Takes no arguments: forwards to 0x08805320 with (1, 0xFFFF) and returns its result.
GT_FUNCTION(0x088053BCu, func_088053BC, Void, (Game &game)) {
    initialize_or_destroy_static_objects(game, 1u, 0xFFFFu);
}

// Takes no arguments: forwards to 0x08805320 with (0, 0xFFFF) and returns its result.
GT_FUNCTION(0x088053C8u, func_088053C8, Void, (Game &game)) {
    initialize_or_destroy_static_objects(game, 0u, 0xFFFFu);
}

// Takes no arguments: forwards to 0x088053D4 with (1, 0xFFFF) and returns its result.
GT_FUNCTION(0x0880542Cu, func_0880542C, Word, (Game &game)) {
    return construct_or_destroy_global(game, 1u, 0xFFFFu);
}

// Takes no arguments: forwards to 0x088053D4 with (0, 0xFFFF) and returns its result.
GT_FUNCTION(0x08805438u, func_08805438, Word, (Game &game)) {
    return construct_or_destroy_global(game, 0u, 0xFFFFu);
}

// Takes no arguments: forwards to 0x08805510 with (1, 0xFFFF) and returns its result.
GT_FUNCTION(0x08805560u, func_08805560, Word, (Game &game)) {
    return init_or_destroy_global_holder(game, 1u, 0xFFFFu);
}

// Takes no arguments: forwards to 0x08805510 with (0, 0xFFFF) and returns its result.
GT_FUNCTION(0x0880556Cu, func_0880556C, Word, (Game &game)) {
    return init_or_destroy_global_holder(game, 0u, 0xFFFFu);
}

} // namespace gt::game
