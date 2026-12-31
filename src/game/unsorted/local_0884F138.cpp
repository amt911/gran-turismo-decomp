// Functions that share the helpers of this file.
#include "gt/globals/08D74.hpp"
#include "gt/types/0884.hpp"
#include "gt/functions/0884.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Releases a reference to a string's character block (the static empty one is never released):
// drops the count at block - 4 and frees the header at block - 0xC when that was the last use.
void release_message_text(Game &game, u32 block) {
    const u32 header = block - 0xCu;
    if (header == &g_empty_string_sentinel) return;
    if (static_cast<s32>(exchange_and_add(game, block - 4u, 0xFFFFFFFFu)) > 0) return;
    String_free_block(game, header);
}

} // namespace

// Sets the display name in `destination`. The message object is looked up from `source`. With a positive `count`, 0x80 bytes
// are copied from its buffer to the block that the virtual +0xC of *object_pointer gives; otherwise the string is rebuilt.
GT_FUNCTION(0x0884F138u, MCarDriverParameter_display_name, Void, (Game &game, u32 destination, u32 source, u32 count, Ptr<Object_0884F138_3> object_pointer)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, temporary, 0xCu);
    mCarDriverParameter_holder_from(game, &temporary, source);
    const u32 name = temporary;
    if (name == 0u) gt_core_null_object_check(game);
    const u32 message = func_0884D3D8(game, name);
    gt_core_holder_destroy(game, &temporary);
    if (static_cast<s32>(count) > 0) {
        const u32 object = object_pointer->f0;
        if (object == 0u) gt_core_null_object_check(game);
        call_virtual(game, object, 0xCu, {frame.at(0x10u), object});
        const Ptr<u8> buffer = func_08896FB0(game, message);
        libc_strncpy(game, buffer, word(game, frame.at(0x10u)), 0x80u);
        release_message_text(game, word(game, frame.at(0x10u)));
        return;
    }
    const u32 buffer = func_08896FB0(game, message);
    String_from_text(game, pointer_cast<Object_08B85EB8>(&local_4), buffer, frame.at(2u));
    StringObject_make(game, &local_8, &local_4);
    if (destination != address_of(local_8)) gt_core_holder_reset(game, destination, local_8);
    gt_core_holder_destroy(game, &local_8);
    release_message_text(game, local_4);
}

} // namespace gt::game
