// Functions that share the helpers of this file.
#include "gt/types/0893.hpp"
#include "gt/types/08C2.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0884.hpp"
#include "gt/functions/0888.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// Puts into the holder `target` a new integer object with the value 0x0888FC14 gives for the object that
// 0x088418B4 reads from `source`.
GT_FUNCTION(0x08841BD4u, MReplayInfo_checkVersion, Word, (Game &game, u32 target, u32 source)) {
    Frame frame(game, 0x20u);
    func_088418B4(game, frame.at(4u), source);
    const Ptr<Object_0881B068> held = word(game, frame.at(4u));
    if (held == 0u) gt_core_null_object_check(game);
    const u32 object = func_0884177C(game, held);
    gt_core_holder_destroy(game, frame.at(4u));
    const u32 record = func_0888EB9C(game, object);
    const u32 value = func_0888FC14(game, record);
    adhoc_new_integer_object(game, frame.at(0u), value);
    if (target != frame.at(0u)) gt_core_holder_reset(game, target, word(game, frame.at(0u)));
    return gt_core_holder_destroy(game, frame.at(0u));
}

// Looks up the pair (first, second) in `owner` between 0x08939F4C and 0x08939F54. An entry found is copied to `out`
// (size: the word at owner+4) and passed to 0x0893A13C. Returns 1 when found, else 0.
GT_FUNCTION(0x0893A61Cu, func_0893A61C, Word, (Game &game, Ptr<Object_08939F4C> owner, u32 first, u32 second, Ptr<Object_0880D054_2> out)) {
    Frame frame(game, 0x20u);
    func_08939F4C(game, owner);
    const u32 entry = func_0893A55C(game, owner, first, second);
    u32 found = 0u;
    if (entry != 0xFFFFFFFFu) {
        found = 1u;
        const Ptr<u8> data = func_0893A3DC(game, owner, entry);
        gt_libc_memcpy(game, out, data, owner->f4);
        func_0893A13C(game, owner, entry);
    }
    func_08939F54(game, owner);
    return found;
}

// Destroys every node between the list head and itself: its range at +0xC..+0x10, the block at +0xC, the member at +8, the node.
GT_FUNCTION(0x08C2B458u, func_08C2B458, Void, (Game &game, Ptr<Object_08C2B458> head)) {
    Frame frame(game, 0x30u);
    Ptr<Object_08C2B458_next> node = head->f0;
    while (node != head) {
        // The next node is read before this one is touched.
        const Ptr<Object_08C2B458_next> next = node->f0;
        func_08C2AA40(game, node->f8.f0[1u], node->f8.f8);
        const u32 begin = node->f8.f0[1u];
        if (begin != 0u) func_08A5BC54(game, begin);
        func_08A69D68(game, address_of(node->f8));
        func_08A5BC54(game, node);
        node = next;
    }
}

} // namespace gt::game
