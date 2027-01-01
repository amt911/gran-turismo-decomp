// Functions that share the helpers of this file.
#include "gt/globals/08CF5.hpp"
#include "gt/globals/08D41.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/089E.hpp"
#include "gt/types/08AE.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/threads.hpp"


namespace gt::game {

using namespace structured;

// A pending refresh (+0x224 == 1, cleared) re-reads the three textures (replace_holder_deferring_release with `loader`) under the lock 0x08CF55FC; then,
// with a ready texture (+0x210, virtual +0x28) and the resize flag +0x228, set_bounds_2 gets its size as floats and the flag is cleared.
GT_FUNCTION(0x089E0620u, mImageFace_update_pending_textures, Word, (Game &game, Ptr<Object_08968ED8> self, Ptr<Object_08809BB0_1> loader)) {
    GT_FRAME(0x30u);
    GT_LOCAL(float, local_0, 0u);
    GT_LOCAL(float, local_4, 4u);
    u32 result = 1u;
    if (self->texture_update_pending == 1u) {
        self->texture_update_pending = 0u;
        gt_libc_page_heap_heap_lock(game, &g_m_image_face_texture_mutex);
        for (const u32 at : {0x210u, 0x218u, 0x220u}) replace_holder_deferring_release(game, loader, self + at, self + at - 4u);
        result = static_cast<u32>(gt_libc_page_heap_heap_unlock(game, &g_m_image_face_texture_mutex));
    }
    const Ptr<Object_089E0620_current> texture = self->texture;
    if (texture == 0u) return result;
    if (call_virtual(game, texture, 0x28u, {texture}).v0 == 0u) return 0u;
    if (self->f228 == 0u) return 0u;
    Ptr<Object_089E0620_current> current = self->texture;
    const Ptr<Object_089E0620_current> sized = current;
    if (current == 0u) {
        gt_core_null_object_check(game);
        current = self->texture;
    }
    const float height = static_cast<float>(sized->height);
    if (current == 0u) gt_core_null_object_check(game);
    const float width = static_cast<float>(current->width);
    local_4 = height;
    local_0 = width;
    set_bounds_2(game, pointer_cast<Object_08808D54>(self), 0u, 0u, &local_4, &local_0);
    self->f228 = 0u;
    return 0u;
}

// Under the lock of the table at 0x08D41AD0, erases every entry of its ring that holds `key` (both words to -1), flags +0x530 when `key`
// is the one at +0x514, then calls check_or_wait_request(key, 1).
GT_FUNCTION(0x08AEEEF4u, cancel_requests_by_key, Void, (Game &game, u32 key)) {
    constexpr u32 kTable = &g_08D41AD0;
    GT_FRAME(0x10u);
    platform::wait_semaphore(game, word(game, kTable + 0x4F8u), 1, 0u);
    if (s32_at(game, kTable + 0x510u) > 0) {
        s32 index = 0;
        do {
            const u32 position = word(game, kTable + 0x50Cu) + static_cast<u32>(index);
            const u32 size = word(game, kTable + 0x504u);
            const s32 wrapped = remainder(static_cast<s32>(position), static_cast<s32>(size));
            const Ptr<Object_08AEEEF4_slot> slot = word(game, kTable + 0x500u) + (static_cast<u32>(wrapped) << 5);
            const bool found = slot->key == key;
            ++index;
            if (found) {
                slot->f4 = 0xFFFFFFFFu;
                slot->key = 0xFFFFFFFFu;
            }
        } while (index < s32_at(game, kTable + 0x510u));
    }
    if (word(game, kTable + 0x514u) == key) put(game, kTable + 0x530u, 1u);
    platform::signal_semaphore(game, word(game, kTable + 0x4F8u), 1);
    check_or_wait_request(game, key, 1u);
}

} // namespace gt::game
