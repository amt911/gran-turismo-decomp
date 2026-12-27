// Functions that share the helpers of this file.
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
    if (header == 0x08D74FD0u) return;
    if (static_cast<s32>(func_08B60804(game, block - 4u, 0xFFFFFFFFu)) > 0) return;
    func_08B8542C(game, header);
}

} // namespace

// Sets the display name in `destination`. The message object is looked up from `source`. With a positive `count`, 0x80 bytes
// are copied from its buffer to the block that the virtual +0xC of *object_pointer gives; otherwise the string is rebuilt.
GT_FUNCTION(0x0884F138u, MCarDriverParameter_display_name, Void, (Game &game, u32 destination, u32 source, u32 count, Ptr<Object_0884F138_3> object_pointer)) {
    Frame frame(game, 0x40u);
    const u32 temporary = frame.at(0xCu);
    func_0884D660(game, temporary, source);
    const u32 name = word(game, temporary);
    if (name == 0u) gt_core_null_object_check(game);
    const u32 message = func_0884D3D8(game, name);
    gt_core_holder_destroy(game, temporary);
    if (static_cast<s32>(count) > 0) {
        const u32 object = object_pointer->f0;
        if (object == 0u) gt_core_null_object_check(game);
        call_virtual(game, object, 0xCu, {frame.at(0x10u), object});
        const Ptr<u8> buffer = func_08896FB0(game, message);
        func_08B7C830(game, buffer, word(game, frame.at(0x10u)), 0x80u);
        release_message_text(game, word(game, frame.at(0x10u)));
        return;
    }
    const Ptr<u8> buffer = func_08896FB0(game, message);
    func_08B85EB8(game, frame.at(4u), buffer, frame.at(2u));
    func_08A6D2D4(game, frame.at(8u), frame.at(4u));
    if (destination != frame.at(8u)) gt_core_holder_reset(game, destination, word(game, frame.at(8u)));
    gt_core_holder_destroy(game, frame.at(8u));
    release_message_text(game, word(game, frame.at(4u)));
}

} // namespace gt::game
