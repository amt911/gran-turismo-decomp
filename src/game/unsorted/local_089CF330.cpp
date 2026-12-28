// Functions that share the helpers of this file.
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

GT_FUNCTION(0x089CF330u, func_089CF330, Void, (Game &game, Ptr<Object_0896E9F4_1> self, u32 key, Ptr<Object_08809BB0_1> value, Ptr<Object_08808608> holder)) {
    constexpr u32 kMutex = 0x08CF5134u;
    Frame frame(game, 0x30u);
    const u32 result = frame.at(0u);
    const u32 temporary = frame.at(4u);

    if (func_089CE09C(game, self, key) == 0u) {
        return;
    }
    gt_libc_page_heap_heap_lock(game, kMutex);
    const Ptr<Object_089CF330_found> found = func_089CE1F4(game, self, key);
    if (holder->f0[0u] == found->fC) {
        gt_libc_page_heap_heap_unlock(game, kMutex);
        return;
    }
    gt_libc_page_heap_heap_unlock(game, kMutex);
    if (holder->f0[0u] != 0u) {
        func_08969178(game, temporary, holder);
        Ptr<Object_08808D54> node = node_of(game, temporary);
        func_089BA6CC(game, node, self + 0xE8u);
        node = node_of(game, temporary);
        const u32 first = func_089CF134(game, self, key);
        func_089687D8(game, node, first);
        node = node_of(game, temporary);
        const u32 second = func_089CF084(game, self, key);
        func_08968850(game, node, second);
        node = node_of(game, temporary);
        node->f58.f8 |= 8u;
        if (value != 0u) {
            node = node_of(game, temporary);
            func_089BAA60(game, node, value);
        }
        gt_core_holder_destroy(game, temporary);
    }

    func_08969188(game, result, 0x08CF6ED8u);
    gt_libc_page_heap_heap_lock(game, kMutex);
    const Ptr<Object_089CF330_element> element = address_of(Ptr<Object_089CF330_given>(func_089CE1F4(game, self, key))->fC);
    if (result != element) gt_core_holder_reset(game, result, element->f0);
    if (holder != element) gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(element), holder->f0[0u]);
    if (key == self->fF0.fA8) self->fF0.fCC.f4 = 1u;
    gt_libc_page_heap_heap_unlock(game, kMutex);
    Ptr<Object_08808D54> node = word(game, result);
    if (node != 0u) {
        if (value != 0u) {
            func_089BA4D8(game, node, value);
            node = word(game, result);
        }
        if (node == 0u) gt_core_null_object_check(game);
        func_089BA6CC(game, node, 0u);
    }
    gt_core_holder_destroy(game, result);
}

} // namespace gt::game
