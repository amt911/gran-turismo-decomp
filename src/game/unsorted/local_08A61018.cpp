// Functions that share the helpers of this file.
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

GT_FUNCTION(0x08A61018u, func_08A61018, Void, (Game &game, u32 result, u32 list)) {
    Frame frame(game, 0x30u);
    const u32 sentinel = list + 0x18u;
    const u32 slot = list + 0x14u;
    func_08A76AA0(game, result);
    u32 node = word(game, sentinel);
    while (node != sentinel) {
        if (slot != node + 8u) {
            gt_core_holder_reset(game, slot, word(game, node + 8u));
            node = word(game, sentinel);
        }
        func_08B5C094(game, node);
        gt_core_holder_destroy(game, node + 8u);
        func_08A5BC54(game, node);
        const u32 state = func_08A63F1C(game, current_object(game, list), 0u);
        if (state == 1u) {
            const u32 text = func_08A6158C(game, current_object(game, list));
            if (result != text) gt_core_holder_reset(game, result, word(game, text));
        } else if (state == 0u) {
            const u32 text = func_08A615C4(game, current_object(game, list));
            if (result != text) gt_core_holder_reset(game, result, word(game, text));
        } else if (state == 2u) {
            const u32 fresh = func_08A5BC20(game, 0xCu, 4u);
            if (fresh + 8u != 0u) func_08A61BD0(game, fresh + 8u, slot);
            func_08B5C078(game, fresh, sentinel);
            const u32 object = current_object(game, list);
            func_08A76AA0(game, frame.at(0));
            func_08A61E3C(game, object, frame.at(0));
            gt_core_holder_destroy(game, frame.at(0));
        }
        node = word(game, sentinel);
    }
}

} // namespace gt::game
