// Functions that share the helpers of this file.
#include "gt/functions/0896.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// A pending refresh (+0x224 == 1, cleared) re-reads the three textures (func_089AB194 with `loader`) under the lock 0x08CF55FC; then,
// with a ready texture (+0x210, virtual +0x28) and the resize flag +0x228, func_0896A9C4 gets its size as floats and the flag is cleared.
GT_FUNCTION(0x089E0620u, func_089E0620, Word, (Game &game, u32 self, u32 loader)) {
    Frame frame(game, 0x30u);
    u32 result = 1u;
    if (word(game, self + 0x224u) == 1u) {
        put(game, self + 0x224u, 0u);
        gt_libc_page_heap_heap_lock(game, 0x08CF55FCu);
        for (const u32 at : {0x210u, 0x218u, 0x220u}) func_089AB194(game, loader, self + at, self + at - 4u);
        result = static_cast<u32>(gt_libc_page_heap_heap_unlock(game, 0x08CF55FCu));
    }
    const u32 texture = word(game, self + 0x210u);
    if (texture == 0u) return result;
    if (call_virtual(game, texture, 0x28u, {texture}).v0 == 0u) return 0u;
    if (word(game, self + 0x228u) == 0u) return 0u;
    u32 current = word(game, self + 0x210u);
    const u32 sized = current;
    if (current == 0u) {
        gt_core_null_object_check(game);
        current = word(game, self + 0x210u);
    }
    const float height = static_cast<float>(s16_at(game, sized + 0x12u));
    if (current == 0u) gt_core_null_object_check(game);
    const float width = static_cast<float>(s16_at(game, current + 0x14u));
    put_float(game, frame.at(4u), height);
    put_float(game, frame.at(0u), width);
    func_0896A9C4(game, self, 0u, 0u, frame.at(4u), frame.at(0u));
    put(game, self + 0x228u, 0u);
    return 0u;
}

// Under the lock of the table at 0x08D41AD0, erases every entry of its ring that holds `key` (both words to -1), flags +0x530 when `key`
// is the one at +0x514, then calls func_08AEEFD4(key, 1).
GT_FUNCTION(0x08AEEEF4u, func_08AEEEF4, Void, (Game &game, u32 key)) {
    constexpr u32 kTable = 0x08D41AD0u;
    Frame frame(game, 0x10u);
    call_address(game, 0x08C7AA20u, {word(game, kTable + 0x4F8u), 1u, 0u});
    if (s32_at(game, kTable + 0x510u) > 0) {
        s32 index = 0;
        do {
            const u32 position = word(game, kTable + 0x50Cu) + static_cast<u32>(index);
            const u32 size = word(game, kTable + 0x504u);
            const s32 wrapped = remainder(static_cast<s32>(position), static_cast<s32>(size));
            const u32 slot = word(game, kTable + 0x500u) + (static_cast<u32>(wrapped) << 5);
            const bool found = word(game, slot) == key;
            ++index;
            if (found) {
                put(game, slot + 4u, 0xFFFFFFFFu);
                put(game, slot, 0xFFFFFFFFu);
            }
        } while (index < s32_at(game, kTable + 0x510u));
    }
    if (word(game, kTable + 0x514u) == key) put(game, kTable + 0x530u, 1u);
    call_address(game, 0x08C7AA08u, {word(game, kTable + 0x4F8u), 1u});
    func_08AEEFD4(game, key, 1u);
}

} // namespace gt::game
