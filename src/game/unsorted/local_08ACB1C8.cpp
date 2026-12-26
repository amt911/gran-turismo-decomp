// Functions that share the helpers of this file.
#include "gt/functions/08AC.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Counter step shared by five functions: request 1 takes a reference, request 0 drops one, and only with value 0xFFFF.
// Two 64-bit counters (0x08D771C0 and 0x08D771B8); the first and last use of each run an init or a teardown function.
u32 counter_step(Game &game, u32 request, u32 value) {
    Frame frame(game, 0x10);
    if (request == 1u && value == 0xFFFFu) {
        const u32 first_low = word(game, 0x08D771C0u);
        const u32 first_high = word(game, 0x08D771C4u);
        const u32 first_low_new = first_low + 1u;
        const u32 first_high_new = first_high + (first_low_new < first_low ? 1u : 0u);
        put(game, 0x08D771C0u, first_low_new);
        put(game, 0x08D771C4u, first_high_new);
        if (first_low_new == 1u && first_high_new == 0u) func_08C3D5A8(game, 0x08D77204u);
        const u32 second_low = word(game, 0x08D771B8u);
        const u32 second_high = word(game, 0x08D771BCu);
        const u32 second_low_new = second_low + 1u;
        const u32 second_high_new = second_high + (second_low_new < second_low ? 1u : 0u);
        put(game, 0x08D771B8u, second_low_new);
        put(game, 0x08D771BCu, second_high_new);
        if (second_low_new == 1u && second_high_new == 0u) {
            frame.close();
            return func_08C3D5D8(game, 0x08D771D0u);
        }
        return 1u;
    }
    if (request == 0u && value == 0xFFFFu) {
        const u32 second_low = word(game, 0x08D771B8u);
        const u32 second_high = word(game, 0x08D771BCu);
        const u32 second_low_new = second_low - 1u;
        const u32 second_high_new = second_high - 1u + (second_low_new < second_low ? 1u : 0u);
        put(game, 0x08D771B8u, second_low_new);
        put(game, 0x08D771BCu, second_high_new);
        if ((second_low_new | second_high_new) == 0u) func_08C3D628(game, 0x08D771D0u);
        const u32 first_low = word(game, 0x08D771C0u);
        const u32 first_high = word(game, 0x08D771C4u);
        const u32 first_low_new = first_low - 1u;
        const u32 first_high_new = first_high - 1u + (first_low_new < first_low ? 1u : 0u);
        put(game, 0x08D771C0u, first_low_new);
        put(game, 0x08D771C4u, first_high_new);
        if ((first_low_new | first_high_new) == 0u) {
            frame.close();
            return func_08C3D638(game, 0x08D77204u);
        }
        return first_low_new;
    }
    return 0xFFFFu;
}

} // namespace

// Counter step (request 1: take, 0: drop; value must be 0xFFFF): see counter_step.
GT_FUNCTION(0x08ACB1C8u, func_08ACB1C8, Word, (Game &game, u32 request, u32 value)) {
    return counter_step(game, request, value);
}

// Counter step (request 1: take, 0: drop; value must be 0xFFFF): see counter_step.
GT_FUNCTION(0x08ACB7CCu, func_08ACB7CC, Word, (Game &game, u32 request, u32 value)) {
    return counter_step(game, request, value);
}

// Counter step (request 1: take, 0: drop; value must be 0xFFFF): see counter_step.
GT_FUNCTION(0x08ACC314u, func_08ACC314, Word, (Game &game, u32 request, u32 value)) {
    return counter_step(game, request, value);
}

// Counter step (request 1: take, 0: drop; value must be 0xFFFF): see counter_step.
GT_FUNCTION(0x08ACF190u, func_08ACF190, Word, (Game &game, u32 request, u32 value)) {
    return counter_step(game, request, value);
}

// Counter step (request 1: take, 0: drop; value must be 0xFFFF): see counter_step.
GT_FUNCTION(0x08AD00F8u, func_08AD00F8, Word, (Game &game, u32 request, u32 value)) {
    return counter_step(game, request, value);
}

} // namespace gt::game
