// Functions that share the helpers of this file.
#include "gt/globals/08C8D.hpp"
#include "gt/globals/08CA8.hpp"
#include "gt/globals/08CF5.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08A1.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Shared helper: copy a constant pair into the frame slot and register it through the selected class.
static u32 register_constant_080(Game &game, u32 function, u32 object, u32 name, u32 copy, u32 parent, u32 constant) {
    const u32 low = word(game, constant);
    const u32 high = word(game, constant + 4u);
    put(game, copy, low);
    put(game, copy + 4u, high);
    low_word_before(game, constant);
    if (function == 0x08C0ECD0u) return func_08C0ECD0(game, object, name, copy);
    if (function == 0x08C0EE7Cu) return func_08C0EE7C(game, object, name, copy);
    return func_08C0EF64(game, object, name, copy);
}

} // namespace

// (initialize, priority): static initialiser, run for (1, 0xFFFF). Registers one class and one entry under it.
GT_FUNCTION(0x089FC944u, mExternalNode_enlist_class, Word, (Game &game, u32 initialize, u32 priority)) {
    GT_FRAME(0x20u);
    if (initialize != 1u) return 1u;
    if (priority != 0xFFFFu) return 0xFFFFu;
    ClassRecord_enlist(game, &g_external_node_class_record, text_08CA8720, 0x6Cu, 0x089FC8D0u, 0x089FD2B4u, 0x089FC8F4u);
    func_0897D534(game, &g_08CF5B64, text_08CA8720, 0x089FD478u, 0x089FD434u);
    return register_constant_080(game, 0x08C0ECD0u, data_08CF5B90, text_08CA8730, frame.at(0u), &g_08CF5B64, method_08C8DAFC);
}

// (initialize, priority): static initialiser, run for (1, 0xFFFF). Registers one class and two entries under it.
GT_FUNCTION(0x089FE61Cu, mDBox_enlist_class, Word, (Game &game, u32 initialize, u32 priority)) {
    GT_FRAME(0x20u);
    if (initialize != 1u) return 1u;
    if (priority != 0xFFFFu) return 0xFFFFu;
    ClassRecord_enlist(game, &g_d_box_class_record, text_08CA88BC, 0x140u, 0x089FE428u, 0x089FEAD8u, 0x089FE44Cu);
    func_0897D534(game, &g_08CF5BE4, text_08CA88BC, 0x089FEC9Cu, 0x089FEC58u);
    register_constant_080(game, 0x08C0EE7Cu, data_08CF5C20, text_08CA88C4, frame.at(8u), &g_08CF5BE4, method_08C8DB44);
    return register_constant_080(game, 0x08C0EE7Cu, data_08CF5C10, text_08CA88D0, frame.at(0u), &g_08CF5BE4, method_08C8DB3C);
}

// (initialize, priority): static initialiser, run for (1, 0xFFFF). Registers one class and three entries under it.
GT_FUNCTION(0x089FF260u, mCompositeActor_enlist_class, Word, (Game &game, u32 initialize, u32 priority)) {
    GT_FRAME(0x30u);
    if (initialize != 1u) return 1u;
    if (priority != 0xFFFFu) return 0xFFFFu;
    ClassRecord_enlist(game, &g_composite_actor_class_record, text_08CA89B0, 0x9Cu, 0x089FF13Cu, 0x08A001C8u, 0x089FF160u);
    func_0897D534(game, &g_08CF5C4C, text_08CA89B0, 0x089FFFF0u, 0x089FFFACu);
    register_constant_080(game, 0x08C0EF64u, data_08CF5C98, text_08CA89C0, frame.at(0x10u), &g_08CF5C4C, method_08C8DB6C);
    register_constant_080(game, 0x08C0EF64u, data_08CF5C88, text_08CA89CC, frame.at(8u), &g_08CF5C4C, method_08C8DB64);
    return register_constant_080(game, 0x08C0EF64u, data_08CF5C78, text_08CA89D8, frame.at(0u), &g_08CF5C4C, method_08C8DB5C);
}

// out = holder to assign, which = selector 1 or 2, source = array of object pointers. Selector 1 builds one value from
// source[0], selector 2 from source[0] and source[1] (virtual slot 0xC into temporaries, 0x08A4D2D4, 0x08A97A6C,
// assigned to out), then releases the temporaries; v0 = last release answer (2 for other selectors).
GT_FUNCTION(0x08A1F5D4u, MAX_LAPTIME1000_LoadLatinFont, Void, (Game &game, u32 out, u32 which, Ptr<Object_08A1F5D4_2> source)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    const auto fetch = [&](u32 pointer, u32 slot) {
        if (pointer == 0u) {
            gt_core_null_object_check(game);
            return false;
        }
        call_virtual(game, pointer, 0xCu, {slot, pointer});
        return true;
    };
    if (which == 1u) {
        if (!fetch(source->f0, address_of(local_C))) return;
        const u32 built = replace_own_font_entry(game, g_game_global, local_C, 0u);
        adhoc_new_bool_object(game, address_of(local_8), built);
        const u32 held = local_8;
        if (out != address_of(local_8)) gt_core_holder_reset(game, out, held);
        gt_core_holder_destroy(game, &local_8);
        const u32 pointer = local_C;
        const u32 block = pointer - 0xCu;
        if (block == &g_empty_string_sentinel) return;
        const u32 freed = exchange_and_add(game, pointer - 4u, 0xFFFFFFFFu);
        if (static_cast<s32>(freed) > 0) return;
        String_free_block(game, block);
        return;
    }
    if (which != 2u) return;
    if (!fetch(source->f0, address_of(local_C))) return;
    if (!fetch(source->f4, frame.at(0x10u))) return;
    const u32 built = replace_own_font_entry(game, g_game_global, local_C, word(game, frame.at(0x10u)));
    adhoc_new_bool_object(game, address_of(local_4), built);
    const u32 held = local_4;
    if (out != address_of(local_4)) gt_core_holder_reset(game, out, held);
    gt_core_holder_destroy(game, &local_4);
    u32 pointer = word(game, frame.at(0x10u));
    u32 last = &g_empty_string_sentinel;
    if (pointer - 0xCu != &g_empty_string_sentinel) {
        last = exchange_and_add(game, pointer - 4u, 0xFFFFFFFFu);
        if (static_cast<s32>(last) <= 0) String_free_block(game, pointer - 0xCu);
    }
    pointer = local_C;
    const u32 block = pointer - 0xCu;
    if (block == &g_empty_string_sentinel) return;
    const u32 freed = exchange_and_add(game, pointer - 4u, 0xFFFFFFFFu);
    if (static_cast<s32>(freed) > 0) return;
    String_free_block(game, block);
}

} // namespace gt::game
