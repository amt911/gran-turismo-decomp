// Functions that share the helpers of this file.
#include "gt/types/0897.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 current_object(Game &game, u32 list) {
    const u32 object = word(game, list + 0x14u);
    if (object == 0u) gt_core_null_object_check(game);
    return object;
}

} // namespace

GT_FUNCTION(0x08A61018u, func_08A61018, Void, (Game &game, u32 result, Ptr<Object_08A61018_1> list)) {
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08A61E3C_1, local_0, 0u);
    const Ptr<Object_089613A8> sentinel = address_of(list->sentinel_node);
    const u32 slot = list + 0x14u;
    Holder_make_empty(game, result);
    Ptr<Object_08A61018_node> node = pointer_cast<Object_08A61018_node>(sentinel->next);
    while (node != sentinel) {
        if (slot != node + 8u) {
            gt_core_holder_reset(game, slot, node->f8);
            node = pointer_cast<Object_08A61018_node>(sentinel->next);
        }
        func_08B5C094(game, pointer_cast<Object_08B5C094>(node));
        gt_core_holder_destroy(game, address_of(node->f8));
        free_memory(game, node);
        const Ptr<Object_08A61584> state = run_as_current_until_depth(game, current_object(game, list), 0u);
        if (state == 1u) {
            const Ptr<Object_08A61018_text> text = func_08A6158C(game, current_object(game, list));
            if (result != text) gt_core_holder_reset(game, result, text->f0);
        } else if (state == 0u) {
            const Ptr<Object_08A615C4_result> text = func_08A615C4(game, current_object(game, list));
            if (result != text) gt_core_holder_reset(game, result, text->f0);
        } else if (state == 2u) {
            const u32 fresh = allocate_memory(game, 0xCu, 4u);
            if (fresh + 8u != 0u) func_08A61BD0(game, fresh + 8u, slot);
            ListNode_hook(game, pointer_cast<Object_089613A8>(Ptr<Object_08A61018_fresh>(fresh)), sentinel);
            const Ptr<Object_08A61584> object = current_object(game, list);
            Holder_make_empty(game, address_of(local_0));
            assign_member_holder_from_argument(game, object, &local_0);
            gt_core_holder_destroy(game, &local_0.f0);
        }
        node = pointer_cast<Object_08A61018_node>(sentinel->next);
    }
}

} // namespace gt::game
