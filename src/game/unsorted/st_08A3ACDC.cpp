// Structured rewrites of functions from 08A3ACDC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C8E.hpp"
#include "gt/globals/08CAD.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08A3.hpp"
#include "gt/functions/08A3.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// If mode (a2) is 1: takes the low byte of holder (a3)->+0's virtual slot 0x30, fills a value object from a1 with
// 0x08A3A9D0, stores that byte in it through 0x08A3A4A0 and destroys it. Returns 1.
GT_FUNCTION(0x08A3ACDCu, MMusic_pause, Word, (Game &game, u32, u32 second, u32 mode, Ptr<Object_08A3ACDC_3> holder)) {
    if (mode != 1u) return 1u;
    GT_FRAME(0x20u);
    GT_LOCAL(u32, temporary, 0u);
    u32 object = holder->f0;
    if (object == 0u) gt_core_null_object_check(game);
    u32 flag = call_virtual(game, object, 0x30u, {object}).v0;
    mMusic_holder_from(game, &temporary, second);
    flag &= 0xFFu;
    object = temporary;
    if (object == 0u) gt_core_null_object_check(game);
    set_paused_2(game, object, flag);
    return gt_core_holder_destroy(game, &temporary);
}

// Tail call to 0x08A3B5CC with the global word at 0x08CF67A0.
GT_FUNCTION(0x08A3B8B8u, mMusic_fill_class, Word, (Game &game)) {
    return mMusic_register_members(game, g_mmusic_class);
}

// Tail call to 0x08A3CBE4(1, 0xFFFF).
GT_FUNCTION(0x08A3CC34u, mMonitor_enlist_at_start, Word, (Game &game)) {
    return mMonitor_enlist_class(game, 1u, 0xFFFFu);
}

// Tail call to 0x08A3D1D0 with the global word at 0x08CF67BC.
GT_FUNCTION(0x08A3D388u, mMonitor_fill_class, Word, (Game &game)) {
    return mMonitor_register_members(game, g_mmonitor_class);
}

// Tail call to 0x08A3D788(1, 0xFFFF).
GT_FUNCTION(0x08A3D7D8u, mGpb_enlist_at_start, Word, (Game &game)) {
    return mGpb_enlist_class(game, 1u, 0xFFFFu);
}

// Tail call to 0x08A3DC54 with the global word at 0x08CF67DC.
GT_FUNCTION(0x08A3DE10u, mGpb_fill_class, Word, (Game &game)) {
    return mGpb_register_members(game, g_mgpb_class);
}

// Script native (mode a0, value a1): returns 0xFFFF unless value is 0xFFFF; mode 1 registers four classes with
// 0x08A92114 and calls 0x08B85EB8(0x08CF6848, 0x08C8E804, frame+1); mode 0 releases the object at 0x08CF6848-0xC
// (unless it is the empty string) when 0x08B60804(word-4, -1) is not positive.
GT_FUNCTION(0x08A3ED98u, init_or_release_statics, Void, (Game &game, u32 mode, u32 value)) {
    GT_FRAME(0x20u);
    if (mode != 1u) {
        if (mode != 0u || value != 0xFFFFu) return;
        const u32 word_value = g_gameport_string;
        const u32 object = word_value - 0xCu;
        if (object == &g_empty_string_sentinel) return;
        if (signed_of(exchange_and_add(game, word_value - 4u, 0xFFFFFFFFu)) > 0) return;
        String_free_block(game, object);
        return;
    }
    if (value != 0xFFFFu) return;
    ClassRecord_enlist(game, &g_08CF682C, text_08CADA04, 0x98u, 0x08A3E9B0u, 0x08A40940u, 0x08A3E9D4u);
    ClassRecord_enlist(game, &g_08CF6814, text_08CADA18, 0x38u, 0x08A3EA68u, 0x08A40850u, 0x08A3EA8Cu);
    ClassRecord_enlist(game, &g_08CF67FC, text_08CADA2C, 0x108u, 0x08A3EB20u, 0x08A40640u, 0x08A3EB44u);
    ClassRecord_enlist(game, &g_08CF67E4, text_08CADA3C, 0x10Cu, 0x08A3EBE0u, 0x08A40518u, 0x08A3EC04u);
    String_from_text(game, pointer_cast<Object_08B85EB8>(&g_gameport_string), table_gameport_string_text, frame.at(0x1u));
}

// Tail call to 0x08A3ED98(0, 0xFFFF).
GT_FUNCTION(0x08A3EEF8u, func_08A3EEF8, Void, (Game &game)) {
    init_or_release_statics(game, 0u, 0xFFFFu);
}

// Tail call to 0x08A3ED98(1, 0xFFFF).
GT_FUNCTION(0x08A3EF04u, func_08A3EF04, Void, (Game &game)) {
    init_or_release_statics(game, 1u, 0xFFFFu);
}

// Tail call to 0x08A4037C with the global word at 0x08CF67F8.
GT_FUNCTION(0x08A40518u, mGamePort_fill_class, Word, (Game &game)) {
    return mGamePort_register_members(game, g_mgameport_class);
}

// Tail call to 0x08A40524 with the global word at 0x08CF6810.
GT_FUNCTION(0x08A40640u, mGameInputData_fill_class, Word, (Game &game)) {
    return mGameInputData_register_members(game, g_mgameinputdata_class);
}

} // namespace gt::game
