// Functions that share the helpers of this file.
#include "gt/globals/08D77.hpp"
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
    GT_FRAME(0x10);
    if (request == 1u && value == 0xFFFFu) {
        const u32 first_low = g_08D771C0;
        const u32 first_high = g_08D771C4;
        const u32 first_low_new = first_low + 1u;
        const u32 first_high_new = first_high + (first_low_new < first_low ? 1u : 0u);
        g_08D771C0 = first_low_new;
        g_08D771C4 = first_high_new;
        if (first_low_new == 1u && first_high_new == 0u) Class_08CD69C8_construct(game, table_screen_frame_callbacks);
        const u32 second_low = g_08D771B8;
        const u32 second_high = g_08D771BC;
        const u32 second_low_new = second_low + 1u;
        const u32 second_high_new = second_high + (second_low_new < second_low ? 1u : 0u);
        g_08D771B8 = second_low_new;
        g_08D771BC = second_high_new;
        if (second_low_new == 1u && second_high_new == 0u) {
            frame.close();
            return Class_08CD69D8_construct(game, pointer_cast<u32>(&g_screen_frame_entries));
        }
        return 1u;
    }
    if (request == 0u && value == 0xFFFFu) {
        const u32 second_low = g_08D771B8;
        const u32 second_high = g_08D771BC;
        const u32 second_low_new = second_low - 1u;
        const u32 second_high_new = second_high - 1u + (second_low_new < second_low ? 1u : 0u);
        g_08D771B8 = second_low_new;
        g_08D771BC = second_high_new;
        if ((second_low_new | second_high_new) == 0u) Class_08CD69D8_destroy(game, pointer_cast<u32>(&g_screen_frame_entries));
        const u32 first_low = g_08D771C0;
        const u32 first_high = g_08D771C4;
        const u32 first_low_new = first_low - 1u;
        const u32 first_high_new = first_high - 1u + (first_low_new < first_low ? 1u : 0u);
        g_08D771C0 = first_low_new;
        g_08D771C4 = first_high_new;
        if ((first_low_new | first_high_new) == 0u) {
            frame.close();
            return Class_08CD69C8_destroy(game, table_screen_frame_callbacks);
        }
        return first_low_new;
    }
    return 0xFFFFu;
}

} // namespace

// Counter step (request 1: take, 0: drop; value must be 0xFFFF): see counter_step.
GT_FUNCTION(0x08ACB1C8u, step_counter, Word, (Game &game, u32 request, u32 value)) {
    return counter_step(game, request, value);
}

// Counter step (request 1: take, 0: drop; value must be 0xFFFF): see counter_step.
GT_FUNCTION(0x08ACB7CCu, step_counter_2, Word, (Game &game, u32 request, u32 value)) {
    return counter_step(game, request, value);
}

// Counter step (request 1: take, 0: drop; value must be 0xFFFF): see counter_step.
GT_FUNCTION(0x08ACC314u, step_reference_counter, Word, (Game &game, u32 request, u32 value)) {
    return counter_step(game, request, value);
}

// Counter step (request 1: take, 0: drop; value must be 0xFFFF): see counter_step.
GT_FUNCTION(0x08ACF190u, step_reference_counter_2, Word, (Game &game, u32 request, u32 value)) {
    return counter_step(game, request, value);
}

// Counter step (request 1: take, 0: drop; value must be 0xFFFF): see counter_step.
GT_FUNCTION(0x08AD00F8u, step_reference_counter_3, Word, (Game &game, u32 request, u32 value)) {
    return counter_step(game, request, value);
}

} // namespace gt::game
