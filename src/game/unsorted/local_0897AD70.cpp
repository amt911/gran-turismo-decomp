// Functions that share the helpers of this file.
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
    constexpr u32 empty = 0x08D74FD0u;
    const u32 representation = data - 0xCu;
    if (representation == empty) return;
    if (static_cast<s32>(func_08B60804(game, data - 4u, 0xFFFFFFFFu)) <= 0) func_08B8542C(game, representation);
}

} // namespace

// Loads the text named by the handle at `handle_address` through the object of 089C9C34, copies it into a new buffer
// and leaves that buffer in the holder `destination`. Nothing happens when `count` is not positive.
GT_FUNCTION(0x0897AD70u, MUpdateContext_loadHostFile, Void, (Game &game, u32 destination, u32, u32 count, Ptr<Object_0897AD70_3> handle_address)) {
    Frame frame(game, 0x40u);
    if (static_cast<s32>(count) <= 0) return;
    const u32 object_slot = frame.at(0xCu);
    func_089C9C34(game, object_slot);
    const u32 object = word(game, object_slot);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 handle = handle_address->f0;
    if (handle == 0u) gt_core_null_object_check(game);
    const u32 name = frame.at(8u);
    call_virtual(game, handle, 0xCu, {name, handle});
    const u32 text_slot = frame.at(0x10u);
    func_089C5700(game, text_slot);
    drop_text(game, word(game, name));
    gt_core_holder_destroy(game, object_slot);
    u32 data = word(game, text_slot);
    const u32 length = word(game, data - 0xCu);
    if (length != 0u) {
        const Ptr<Object_0880D054_2> copy = func_08B2B5E0(game, length);
        const Ptr<u8> source = word(game, text_slot);
        gt_libc_memcpy(game, copy, source, word(game, source - 0xCu));
        const u32 holder = frame.at(4u);
        func_08A44D9C(game, holder, copy, word(game, word(game, text_slot) - 0xCu), 1u);
        if (destination != holder) gt_core_holder_reset(game, destination, word(game, holder));
        gt_core_holder_destroy(game, holder);
        data = word(game, text_slot);
    }
    drop_text(game, data);
}

} // namespace gt::game
