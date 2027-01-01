// Functions that share the helpers of this file.
#include "gt/globals/08CF5.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/types/08A5.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/089C.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 node_of(Game &game, u32 slot) {
    const u32 node = word(game, slot);
    if (node == 0u) gt_core_null_object_check(game);
    return node;
}

} // namespace

GT_FUNCTION(0x089CF330u, set_item_widget_2, Void, (Game &game, Ptr<Object_0896E9F4_1> self, u32 key, Ptr<Object_08809BB0_1> value, Ptr<u32> holder)) {
    constexpr u32 kMutex = &g_m_list_box_selection_mutex;
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08A5BAD8, result, 0u);
    GT_LOCAL(u32, temporary, 4u);

    if (is_item_index_valid_locked(game, self, key) == 0u) {
        return;
    }
    gt_libc_page_heap_heap_lock(game, kMutex);
    const Ptr<Object_089CF330_found> found = get_active_array_element(game, self, key);
    if (*holder == found->fC) {
        gt_libc_page_heap_heap_unlock(game, kMutex);
        return;
    }
    gt_libc_page_heap_heap_unlock(game, kMutex);
    if (*holder != 0u) {
        func_08969178(game, address_of(temporary), holder);
        Ptr<Object_08808D54> node = node_of(game, address_of(temporary));
        set_reference_and_cached_word(game, node, self + 0xE8u);
        node = node_of(game, address_of(temporary));
        const u32 first = get_record_flag_bit19_locked(game, self, key);
        mWidget_set_active(game, node, first);
        node = node_of(game, address_of(temporary));
        const u32 second = get_record_flag_bit20_locked(game, self, key);
        mWidget_set_insensitive(game, node, second);
        node = node_of(game, address_of(temporary));
        node->flags |= 8u;
        if (value != 0u) {
            node = node_of(game, address_of(temporary));
            notify_attached_listener(game, node, value);
        }
        gt_core_holder_destroy(game, &temporary);
    }

    func_08969188(game, &result.core, &g_empty_holder);
    gt_libc_page_heap_heap_lock(game, kMutex);
    const Ptr<Object_089CF330_element> element = address_of(Ptr<Object_089CF330_given>(get_active_array_element(game, self, key))->fC);
    if (address_of(result) != element) gt_core_holder_reset(game, &result, element->f0);
    if (holder != element) gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(element), *holder);
    if (key == self->style.fA8) self->style.fCC.end = 1u;
    gt_libc_page_heap_heap_unlock(game, kMutex);
    Ptr<Object_08808D54> node = result.core;
    if (node != 0u) {
        if (value != 0u) {
            handle_object_and_grandparent(game, node, value);
            node = result.core;
        }
        if (node == 0u) gt_core_null_object_check(game);
        set_reference_and_cached_word(game, node, 0u);
    }
    gt_core_holder_destroy(game, &result.core);
}

} // namespace gt::game
