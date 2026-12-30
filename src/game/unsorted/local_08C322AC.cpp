// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// 0x08C3216C / 0x08C322AC (a0 = unused, a1 = tree, a2 = holder of the node): find the node (0x08C317CC / 0x08C318D0) into
// the frame, then either release the helper's temporary with 0x08C3141C / 0x08C3144C or destroy the found node's value
// through vtable slot 0xF4 and release the temporary. v0 = 0x08A5B9EC's answer.
u32 map_erase(Game &game, u32 tree, u32 holder, u32 find, u32 release) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 position = frame.at(8u);
    GT_LOCAL(u32, temporary, 4u);
    call_address(game, find, {tree, position});
    const u32 node = word(game, holder);
    u32 result;
    if (node == 0u) {
        call_address(game, release, {address_of(temporary), position, word(game, position), word(game, position + 4u)});
        if (holder != address_of(temporary)) gt_core_holder_reset(game, holder, temporary);
        result = gt_core_holder_destroy(game, &temporary);
    } else {
        const u32 vtable = word(game, node);
        const u32 destructor = word(game, vtable + 0xF4u);
        call_address(game, release, {address_of(local_0), position, word(game, position), word(game, position + 4u)});
        call_pointer(game, destructor, {node, address_of(local_0)});
        result = gt_core_holder_destroy(game, &local_0);
    }
    return result;
}

} // namespace

GT_FUNCTION(0x08C322ACu, Class_08CD54C8_erase_tree_entry, Word, (Game &game, Ptr<Object_08C313C4>, u32 tree, Ptr<Object_08C322AC_2> holder)) {
    return map_erase(game, tree, holder, 0x08C318D0u, 0x08C3144Cu);
}

} // namespace gt::game
