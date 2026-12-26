// Functions that share the helpers of this file.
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

GT_FUNCTION(0x089CF330u, func_089CF330, Void, (Game &game, u32 self, u32 key, u32 value, u32 holder)) {
    constexpr u32 kMutex = 0x08CF5134u;
    Frame frame(game, 0x30u);
    const u32 result = frame.at(0u);
    const u32 temporary = frame.at(4u);

    if (func_089CE09C(game, self, key) == 0u) {
        return;
    }
    gt_libc_page_heap_heap_lock(game, kMutex);
    const u32 found = func_089CE1F4(game, self, key);
    if (word(game, holder) == word(game, found + 0xCu)) {
        gt_libc_page_heap_heap_unlock(game, kMutex);
        return;
    }
    gt_libc_page_heap_heap_unlock(game, kMutex);
    if (word(game, holder) != 0u) {
        func_08969178(game, temporary, holder);
        u32 node = node_of(game, temporary);
        func_089BA6CC(game, node, self + 0xE8u);
        node = node_of(game, temporary);
        const u32 first = func_089CF134(game, self, key);
        func_089687D8(game, node, first);
        node = node_of(game, temporary);
        const u32 second = func_089CF084(game, self, key);
        func_08968850(game, node, second);
        node = node_of(game, temporary);
        put(game, node + 0x60u, word(game, node + 0x60u) | 8u);
        if (value != 0u) {
            node = node_of(game, temporary);
            func_089BAA60(game, node, value);
        }
        gt_core_holder_destroy(game, temporary);
    }

    func_08969188(game, result, 0x08CF6ED8u);
    gt_libc_page_heap_heap_lock(game, kMutex);
    const u32 element = func_089CE1F4(game, self, key) + 0xCu;
    if (result != element) gt_core_holder_reset(game, result, word(game, element));
    if (holder != element) gt_core_holder_reset(game, element, word(game, holder));
    if (key == word(game, self + 0x198u)) put(game, self + 0x1C0u, 1u);
    gt_libc_page_heap_heap_unlock(game, kMutex);
    u32 node = word(game, result);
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
