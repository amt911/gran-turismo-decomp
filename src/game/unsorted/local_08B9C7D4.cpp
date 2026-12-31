// Functions that share the helpers of this file.
#include "gt/globals/08D75.hpp"
#include "gt/globals/08D76.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/functions/08BC.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// The static object, cleared the first time its guard is taken (08B6441C takes it, 08B64494 releases it).
void clear_static_once(Game &game, u32 guard, u32 object, u32 first_field, u32 second_field) {
    if (s8_at(game, guard) != 0 || static_cast<u32>(cxa_guard_acquire(game, guard)) == 0u) return;
    put(game, object + first_field, 0u);
    put(game, object + second_field, 0u);
    put(game, object, 0u);
    cxa_guard_release(game, guard);
}

// Gate on the pointer in *holder: its first object is the method at +8 of that pointer, or the static 0x08D75878 when it is null.
// The static `object` is then initialised once; gives *holder + add when the first object is that static, else 0.
u32 gate_result(Game &game, u32 holder, u32 guard, u32 object, u32 add) {
    GT_FRAME(0x20u);
    if (holder == 0u) return 0u;
    const u32 pointer = word(game, holder);
    u32 first = &g_08D75878;
    if (pointer != 0u) {
        const u32 table = word(game, pointer);
        high_word_before(game, table);
        first = call_pointer(game, word(game, table + 8u), {pointer}).v0;
    } else {
        clear_static_once(game, &g_08D75290, &g_08D75878, 4u, 8u);
    }
    clear_static_once(game, guard, object, 8u, 4u);
    if (first != object) return 0u;
    return word(game, holder) + add;
}

} // namespace

// The gate of the static 0x08D757DC (guard 0x08D75798): *holder + 4 when the object *holder gives is that static, else 0.
GT_FUNCTION(0x08B9C7D4u, get_data_if_static_matches, Word, (Game &game, u32 holder)) {
    return gate_result(game, holder, &g_08D75798, &g_08D757DC, 4u);
}

// The gate of the static 0x08D757E8 (guard 0x08D757C8): *holder + 4 when the object *holder gives is that static, else 0.
GT_FUNCTION(0x08BA0394u, func_08BA0394, Word, (Game &game, u32 holder)) {
    return gate_result(game, holder, &g_08D757C8, &g_08D757E8, 4u);
}

// The gate of the static 0x08D757F4 (guard 0x08D75790): *holder + 4 when the object *holder gives is that static, else 0.
GT_FUNCTION(0x08BA04F4u, func_08BA04F4, Word, (Game &game, u32 holder)) {
    return gate_result(game, holder, &g_08D75790, &g_08D757F4, 4u);
}

// The gate of the static 0x08D75800 (guard 0x08D75708): *holder + 4 when the object *holder gives is that static, else 0.
GT_FUNCTION(0x08BA0654u, func_08BA0654, Word, (Game &game, u32 holder)) {
    return gate_result(game, holder, &g_08D75708, &g_08D75800, 4u);
}

// The gate of the static 0x08D7580C (guard 0x08D75780): *holder + 4 when the object *holder gives is that static, else 0.
GT_FUNCTION(0x08BA07B4u, func_08BA07B4, Word, (Game &game, u32 holder)) {
    return gate_result(game, holder, &g_08D75780, &g_08D7580C, 4u);
}

// The gate of the static 0x08D75818 (guard 0x08D75778): *holder + 4 when the object *holder gives is that static, else 0.
GT_FUNCTION(0x08BA0914u, func_08BA0914, Word, (Game &game, u32 holder)) {
    return gate_result(game, holder, &g_08D75778, &g_08D75818, 4u);
}

// The gate of the static 0x08D75824 (guard 0x08D75770): *holder + 4 when the object *holder gives is that static, else 0.
GT_FUNCTION(0x08BA0A74u, func_08BA0A74, Word, (Game &game, u32 holder)) {
    return gate_result(game, holder, &g_08D75770, &g_08D75824, 4u);
}

// The gate of the static 0x08D75830 (guard 0x08D75768): *holder + 4 when the object *holder gives is that static, else 0.
GT_FUNCTION(0x08BA0BD4u, func_08BA0BD4, Word, (Game &game, u32 holder)) {
    return gate_result(game, holder, &g_08D75768, &g_08D75830, 4u);
}

// The gate of the static 0x08D75848 (guard 0x08D75788): *holder + 4 when the object *holder gives is that static, else 0.
GT_FUNCTION(0x08BA0E34u, func_08BA0E34, Word, (Game &game, u32 holder)) {
    return gate_result(game, holder, &g_08D75788, &g_08D75848, 4u);
}

// The gate of the static 0x08D75854 (guard 0x08D75760): *holder + 4 when the object *holder gives is that static, else 0.
GT_FUNCTION(0x08BA0F94u, func_08BA0F94, Word, (Game &game, u32 holder)) {
    return gate_result(game, holder, &g_08D75760, &g_08D75854, 4u);
}

// The gate of the static 0x08D75860 (guard 0x08D75758): *holder + 4 when the object *holder gives is that static, else 0.
GT_FUNCTION(0x08BA10F4u, func_08BA10F4, Word, (Game &game, u32 holder)) {
    return gate_result(game, holder, &g_08D75758, &g_08D75860, 4u);
}

// The gate of the static 0x08D7586C (guard 0x08D757B8): *holder + 4 when the object *holder gives is that static, else 0.
GT_FUNCTION(0x08BA1254u, func_08BA1254, Word, (Game &game, u32 holder)) {
    return gate_result(game, holder, &g_08D757B8, &g_08D7586C, 4u);
}

// The gate of the static 0x08D76388 (guard 0x08D762D8): *holder + 4 when the object *holder gives is that static, else 0.
GT_FUNCTION(0x08BBE2D0u, get_data_if_type_matches, Word, (Game &game, u32 holder)) {
    return gate_result(game, holder, &g_08D762D8, &g_08D76388, 4u);
}

// The gate of the static 0x08D76394 (guard 0x08D76380): *holder + 8 when the object *holder gives is that static, else 0.
GT_FUNCTION(0x08BC9F18u, func_08BC9F18, Word, (Game &game, u32 holder)) {
    return gate_result(game, holder, &g_three_words_d_is_ready, &g_08D76394, 8u);
}

// The gate of the static 0x08D763A0 (guard 0x08D76378): *holder + 8 when the object *holder gives is that static, else 0.
GT_FUNCTION(0x08BCA078u, func_08BCA078, Word, (Game &game, u32 holder)) {
    return gate_result(game, holder, &g_three_words_c_is_ready, &g_08D763A0, 8u);
}

// The gate of the static 0x08D763AC (guard 0x08D76370): *holder + 4 when the object *holder gives is that static, else 0.
GT_FUNCTION(0x08BCA1D8u, func_08BCA1D8, Word, (Game &game, u32 holder)) {
    return gate_result(game, holder, &g_three_words_b_is_ready, &g_08D763AC, 4u);
}

// The gate of the static 0x08D763B8 (guard 0x08D76368): *holder + 4 when the object *holder gives is that static, else 0.
GT_FUNCTION(0x08BCA338u, func_08BCA338, Word, (Game &game, u32 holder)) {
    return gate_result(game, holder, &g_three_words_a_is_ready, &g_08D763B8, 4u);
}

// The gate of the static 0x08D763C4 (guard 0x08D76360): *holder + 4 when the object *holder gives is that static, else 0.
GT_FUNCTION(0x08BCA498u, func_08BCA498, Word, (Game &game, u32 holder)) {
    return gate_result(game, holder, &g_08D76360, &g_08D763C4, 4u);
}

} // namespace gt::game
