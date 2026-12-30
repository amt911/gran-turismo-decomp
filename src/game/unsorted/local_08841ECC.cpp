// Functions that share the helpers of this file.
#include "gt/globals/08CAD.hpp"
#include "gt/functions/0884.hpp"
#include "gt/functions/0888.hpp"
#include "gt/functions/08A3.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// --- two stack-built pieces handed to a setter (2 addresses) -------------------------------------------------
// a0 = the output holder. `first(a0 = sp)` and mGameInputButton_new_object_2(a0 = sp+4) build two handles (each checked against an
// "empty" string), then copy_sized_data_2 copies what the second holds (+0x14) from the first's name (+0x18), the
// output is released when it is not sp+4, and both temporaries are destroyed. v0 = the last destruction's answer.
u32 frame_pair_assign(Game &game, u32 out, u32 source, u32 first_maker, u32 first_text) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, first_cell, 0u);
    GT_LOCAL(u32, second_cell, 4u);
    call_address(game, first_maker, {address_of(first_cell), source});
    mGameInputButton_new_object_2(game, &second_cell);
    const u32 first = first_cell;
    if (first == 0u) gt_core_null_object_check(game);
    const u32 second = second_cell;
    if (second == 0u) gt_core_null_object_check(game);
    const u32 name = func_08B21C64(game, first + 0x18u);
    copy_sized_data_2(game, second + 0x14u, name);
    if (out != address_of(second_cell)) gt_core_holder_reset(game, out, second_cell);
    gt_core_holder_destroy(game, &second_cell);
    return gt_core_holder_destroy(game, &first_cell);
}

u32 swap_bytes(u32 value) {
    return (value >> 24) | ((value >> 8) & 0xFF00u) | ((value << 8) & 0xFF0000u) | (value << 24);
}

// A 64-bit value printed through a value object: 0x088418B4(sp + 4) fills a holder (reported through
// gt_core_null_object_check(0x08C9C584) when null), func_0884177C(object) is released at once, and func_0888EB9C(object)'s
// object holds a big-endian 64-bit value at `offset` (two wsbw byte swaps); new_long_holder_from_words(sp, a1, low, high)
// builds the value object that gt_core_holder_reset assigns to a0 unless it is the frame address; gt_core_holder_destroy ends it.
u32 print_int64(Game &game, u32 out, u32 width, u32 offset) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    mReplayInfo_holder_from(game, &local_4, width);
    const u32 holder = local_4;
    if (holder == 0u) gt_core_null_object_check(game);
    const u32 object = func_0884177C(game, holder);
    gt_core_holder_destroy(game, &local_4);
    const u32 value = func_0888EB9C(game, object);
    const u32 high = swap_bytes(word(game, value + offset));
    const u32 low = swap_bytes(word(game, value + offset + 4u));
    new_long_holder_from_words(game, &local_0, width, low, high);
    if (out != address_of(local_0)) gt_core_holder_reset(game, out, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

} // namespace

GT_FUNCTION(0x08841ECCu, mReplayInfo_recorded_datetime, Word, (Game &game, u32 out, u32 width)) {
    return print_int64(game, out, width, 0x18u);
}

GT_FUNCTION(0x08842148u, mReplayInfo_filesystem_version, Word, (Game &game, u32 out, u32 width)) {
    return print_int64(game, out, width, 0xF8u);
}

GT_FUNCTION(0x08A3FD58u, mGamePort_button, Word, (Game &game, u32 out, u32 source)) {
    return frame_pair_assign(game, out, source, 0x08A3F76Cu, text_08CADA50);
}

} // namespace gt::game
