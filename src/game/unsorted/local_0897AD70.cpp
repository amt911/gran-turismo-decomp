// Functions that share the helpers of this file.
#include "gt/globals/08D74.hpp"
#include "gt/types/089C.hpp"
#include "gt/types/0897.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Drops one reference of a string's representation (12 bytes before the data) and frees it after the last one; the empty one is left alone.
void drop_text(Game &game, u32 data) {
    constexpr u32 empty = &g_empty_string_sentinel;
    const u32 representation = data - 0xCu;
    if (representation == empty) return;
    if (static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu)) <= 0) String_free_block(game, representation);
}

} // namespace

// Loads the text named by the handle at `handle_address` through the object of 089C9C34, copies it into a new buffer
// and leaves that buffer in the holder `destination`. Nothing happens when `count` is not positive.
GT_FUNCTION(0x0897AD70u, MUpdateContext_loadHostFile, Void, (Game &game, u32 destination, u32, u32 count, Ptr<Object_0897AD70_3> handle_address)) {
    GT_FRAME(0x40u);
    if (static_cast<s32>(count) <= 0) return;
    GT_LOCAL(u32, object_slot, 0xCu);
    get_shared_manager_singleton(game, address_of(object_slot));
    const u32 object = object_slot;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 handle = handle_address->handle;
    if (handle == 0u) gt_core_null_object_check(game);
    GT_LOCAL(u32, name, 8u);
    call_virtual(game, handle, 0xCu, {address_of(name), handle});
    GT_LOCAL(Object_089C5700, text_slot, 0x10u);
    func_089C5700(game, &text_slot);
    drop_text(game, name);
    gt_core_holder_destroy(game, &object_slot);
    u32 data = text_slot.f0;
    const u32 length = word(game, data - 0xCu);
    if (length != 0u) {
        const Ptr<Object_0880D054_2> copy = allocate_with_retry(game, length);
        const Ptr<u8> source = text_slot.f0;
        gt_libc_memcpy(game, copy, source, word(game, source - 0xCu));
        GT_LOCAL(u32, holder, 4u);
        create_blob_holder_2(game, &holder, copy, word(game, text_slot.f0 - 0xCu), 1u);
        if (destination != address_of(holder)) gt_core_holder_reset(game, destination, holder);
        gt_core_holder_destroy(game, &holder);
        data = text_slot.f0;
    }
    drop_text(game, data);
}

} // namespace gt::game
