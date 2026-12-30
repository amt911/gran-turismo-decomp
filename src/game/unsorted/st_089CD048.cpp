// Structured rewrites of functions from 089CD048 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CF5.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/089C.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Forwards to 0x089CCAA4 with the constant arguments 1 and 0xFFFF.
GT_FUNCTION(0x089CD048u, mListBox_enlist_at_start, Word, (Game &game)) {
    return mListBox_enlist_class(game, 1u, 0xFFFFu);
}

// Forwards to 0x089CCAA4 with the constant arguments 0 and 0xFFFF.
GT_FUNCTION(0x089CD054u, mListBox_enlist_at_end, Word, (Game &game)) {
    return mListBox_enlist_class(game, 0u, 0xFFFFu);
}

// True when the list of object (from 0x089CDFC4) is non-empty and either object+0x14C has bit 2 or index is in range.
GT_FUNCTION(0x089CE03Cu, is_item_index_valid, Word, (Game &game, Ptr<Object_0896E9F4_1> object, s32 index)) {
    GT_FRAME(0x10u);
    const s32 count = signed_of(count_current_vector_elements(game, object));
    u32 result = 0u;
    if (count > 0) {
        if ((object->style.f5C & 4u) != 0u) result = 1u;
        else if (index >= 0 && index < count) result = 1u;
    }
    return result;
}

// Runs 0x089CE508(object, source, flag & 0xFF) under the heap lock 0x08CF5134, then unlocks it.
GT_FUNCTION(0x089CE564u, set_item_flag_bit20_locked, Void, (Game &game, Ptr<Object_0896E9F4_1> object, u32 source, u32 flag_word)) {
    const u32 flag = flag_word & 0xFFu;
    {
        GT_FRAME(0x20u);
        gt_libc_page_heap_heap_lock(game, &g_m_list_box_selection_mutex);
        set_item_flag_bit20_2(game, object, source, flag);
    }
    gt_libc_page_heap_heap_unlock(game, &g_m_list_box_selection_mutex);
}

// Runs 0x089CE694(object, source, flag & 0xFF) under the heap lock 0x08CF5134, then unlocks it.
GT_FUNCTION(0x089CE6F0u, set_item_flag_bit19_locked, Void, (Game &game, Ptr<Object_0896E9F4_1> object, u32 source, u32 flag_word)) {
    const u32 flag = flag_word & 0xFFu;
    {
        GT_FRAME(0x20u);
        gt_libc_page_heap_heap_lock(game, &g_m_list_box_selection_mutex);
        set_item_flag_bit19_2(game, object, source, flag);
    }
    gt_libc_page_heap_heap_unlock(game, &g_m_list_box_selection_mutex);
}

// Runs 0x089CE964(object, source, third) under the heap lock 0x08CF5134, then unlocks it.
GT_FUNCTION(0x089CE9B8u, set_item_flags_locked, Void, (Game &game, Ptr<Object_0896E9F4_1> object, u32 source, u32 third)) {
    {
        GT_FRAME(0x20u);
        gt_libc_page_heap_heap_lock(game, &g_m_list_box_selection_mutex);
        set_item_flags(game, object, source, third);
    }
    gt_libc_page_heap_heap_unlock(game, &g_m_list_box_selection_mutex);
}

// Runs 0x089CEAE8(object, source, flag & 0xFF) under the heap lock 0x08CF5134, then unlocks it.
GT_FUNCTION(0x089CEB44u, set_item_flag_bit18_locked, Void, (Game &game, Ptr<Object_0896E9F4_1> object, u32 source, u32 flag_word)) {
    const u32 flag = flag_word & 0xFFu;
    {
        GT_FRAME(0x20u);
        gt_libc_page_heap_heap_lock(game, &g_m_list_box_selection_mutex);
        set_item_flag_bit18_2(game, object, source, flag);
    }
    gt_libc_page_heap_heap_unlock(game, &g_m_list_box_selection_mutex);
}

// Runs 0x089CEC74(object, source, flag & 0xFF) under the heap lock 0x08CF5134, then unlocks it.
GT_FUNCTION(0x089CECD0u, set_item_flag_bit17_locked, Void, (Game &game, Ptr<Object_0896E9F4_1> object, u32 source, u32 flag_word)) {
    const u32 flag = flag_word & 0xFFu;
    {
        GT_FRAME(0x20u);
        gt_libc_page_heap_heap_lock(game, &g_m_list_box_selection_mutex);
        set_item_flag_bit17_2(game, object, source, flag);
    }
    gt_libc_page_heap_heap_unlock(game, &g_m_list_box_selection_mutex);
}

// Runs 0x089CEE00(object, source, flag & 0xFF) under the heap lock 0x08CF5134, then unlocks it.
GT_FUNCTION(0x089CEE5Cu, set_item_flag_bit16_locked, Void, (Game &game, Ptr<Object_0896E9F4_1> object, u32 source, u32 flag_word)) {
    const u32 flag = flag_word & 0xFFu;
    {
        GT_FRAME(0x20u);
        gt_libc_page_heap_heap_lock(game, &g_m_list_box_selection_mutex);
        set_item_flag_bit16(game, object, source, flag);
    }
    gt_libc_page_heap_heap_unlock(game, &g_m_list_box_selection_mutex);
}

// When mode (a2) is 2, fills three smart pointers on the stack (0x089CD62C, 0x089AB244, 0x08969188), checks the first
// is non-null with 0x08CA69B8, calls 0x089CFD28 on the three targets, and destroys the pointers. Returns 2.
GT_FUNCTION(0x089CFDA0u, MListBox_enterDragMode, Word, (Game &game, u32, u32 arg1, u32 mode, Ptr<Object_089CFDA0_3> source)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, text_a, 8u);
    GT_LOCAL(u32, text_b, 0xCu);
    GT_LOCAL(u32, text_c, 0x10u);
    if (mode == 2u) {
        mListBox_holder_from(game, address_of(text_a), arg1);
        local_4 = source->f0;
        func_089AB244(game, &text_b, address_of(local_4));
        local_0 = source->f4;
        func_08969188(game, &text_c, address_of(local_0));
        const Ptr<Object_0896E9F4_1> object = text_a;
        if (object == 0u) gt_core_null_object_check(game);
        enter_drag_mode_2(game, object, text_b, text_c);
        gt_core_holder_destroy(game, &text_c);
        gt_core_holder_destroy(game, &text_b);
        return gt_core_holder_destroy(game, &text_a);
    }
    return 2u;
}

} // namespace gt::game
