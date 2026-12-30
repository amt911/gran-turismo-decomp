// Structured rewrites of functions from 08805078 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0880.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08805078 {

using namespace gt::game::structured;

// Start-up sequence: 0x08B2DBF0(0x14D), FPU control register 31 cleared, eleven init calls, then a tail call to 0x08B1F178.
// The later calls set no argument, so a0 is passed on as it stands.
void func_08805C70(Runtime &rt, AllegrexContext &ctx) {
    u32 inherited = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08B2DBF0u, {0x14Du});
        ctx.fcr31 = 0u;
        inherited = argument(ctx, 0);
        call(rt, ctx, 0x08AD0974u, {inherited});
        call(rt, ctx, 0x08AD0900u, {inherited});
        call(rt, ctx, 0x08B33218u, {inherited});
        call(rt, ctx, 0x08AD08A4u, {inherited});
        call(rt, ctx, 0x08AD0820u, {inherited});
        call(rt, ctx, 0x08B2DD2Cu, {inherited});
        call(rt, ctx, 0x08B33688u, {inherited});
        call(rt, ctx, 0x08B34060u, {inherited});
        call(rt, ctx, 0x08AD083Cu, {inherited});
        call(rt, ctx, 0x08B0EBF0u, {inherited});
        call(rt, ctx, 0x08AB9B04u, {inherited});
    }
    tail_call(ctx, 0x08B1F178u, {inherited});
}

} // namespace st_08805078
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08805078;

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

GT_DECOMP(0x08805C70u, gt::game::st_08805078::func_08805C70, gt::ReturnKind::Word);
