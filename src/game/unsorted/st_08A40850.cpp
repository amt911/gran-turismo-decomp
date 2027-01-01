// Structured rewrites of functions from 08A40850 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08A4.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A40850 {

using namespace gt::game::structured;

namespace {

// Drops one reference to the string whose characters start at `data` (header 0xC bytes before) and frees it on the last one; the shared empty string is left alone.
static void release_string_802(Runtime &rt, AllegrexContext &ctx, u32 data, u32 scratch) {
    const u32 header = data - 0xCu;
    if (header == &g_empty_string_sentinel) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {header, scratch});
}

} // namespace

} // namespace st_08A40850
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08A40850;

// Forwards the object held in the global at 0x08CF6828 to 0x08A4076C.
GT_FUNCTION(0x08A40850u, mGameInputButton_fill_class, Word, (Game &game)) {
    return mGameInputButton_register_members(game, g_mgameinputbutton_class);
}

// Forwards the object held in the global at 0x08CF6840 to 0x08A4085C.
GT_FUNCTION(0x08A40940u, mGameInputAnalog_fill_class, Word, (Game &game)) {
    return mGameInputAnalog_register_members(game, g_mgameinputanalog_class);
}

// Calls 0x08A40B58 with the fixed arguments (1, 0xFFFF).
GT_FUNCTION(0x08A40BECu, func_08A40BEC, Word, (Game &game)) {
    return enlist_two_class_records(game, 1u, 0xFFFFu);
}

// Forwards the object held in the global at 0x08CF6878 to 0x08A42028.
GT_FUNCTION(0x08A42210u, mDomNode_fill_class, Word, (Game &game)) {
    return mDomNode_register_members(game, g_mdomnode_class);
}

// Forwards the object held in the global at 0x08CF6860 to 0x08A4221C.
GT_FUNCTION(0x08A42364u, mDomNodeList_fill_class, Word, (Game &game)) {
    return mDomNodeList_register_members(game, g_mdomnodelist_class);
}

// For a positive count (argument 2): builds a text from the object in *object_slot (argument 3) through its virtual +0xC,
// and stores the holder that 0x08A6D2D4 makes from it in the owner (argument 0). The temporaries are released.
GT_FUNCTION(0x08A424A0u, store_items_as_xml_string, Void, (Game &game, u32 owner, u32 source, s32 count, Ptr<Object_08A424A0_3> object_slot)) {
    GT_FRAME(0x40u);
    if (count <= 0) return;
    GT_LOCAL(u32, holder, 8u);
    mDomNodeList_holder_from(game, &holder, source);
    const Ptr<Object_08A40BF8> entry = holder;
    if (entry == 0u) gt_core_null_object_check(game);
    const u32 object = object_slot->f0;
    if (object == 0u) gt_core_null_object_check(game);
    GT_LOCAL(u32, text, 4u);
    call_virtual(game, object, 0xCu, {address_of(text), object});
    GT_LOCAL(Object_08A42370, built, 0xCu);
    serialize_items_to_xml(game, &built, entry, &text, 0u);
    GT_LOCAL(u32, target, 0x10u);
    StringObject_make(game, &target, &built.string);
    const u32 value = target;
    if (owner != address_of(target)) gt_core_holder_reset(game, owner, value);
    gt_core_holder_destroy(game, &target);
      // the upper half of the empty string's address
    release_string_802(game.rt, game.ctx, built.string, frame.at(0x1u));
    release_string_802(game.rt, game.ctx, text, frame.at(0x0u));
    gt_core_holder_destroy(game, &holder);
}

// Calls 0x08A43D34 with the fixed arguments (1, 0xFFFF).
GT_FUNCTION(0x08A43D84u, mCipher_enlist_at_start, Word, (Game &game)) {
    return mCipher_enlist_class(game, 1u, 0xFFFFu);
}

// Forwards the object held in the global at 0x08CF6894 to 0x08A442DC.
GT_FUNCTION(0x08A443D4u, mCipher_fill_class, Word, (Game &game)) {
    return mCipher_register_members(game, g_mcipher_class);
}

// Writes `length` bytes from `source` at `offset` of the growable buffer (data +0x14, capacity +0x18). When they do not
// fit, a block of the needed size takes the old bytes and 0x08A44598 adopts it.
GT_FUNCTION(0x08A44614u, mBlob_copy_bytes, Word, (Game &game, Ptr<mBlob> buffer, u32 offset, Ptr<u8> source, u32 length)) {
    {
        GT_FRAME(0x20u);
        const u32 needed = offset + length;
        const bool grow = buffer->size < needed;
        if (grow) {
            const Ptr<Object_0880D054_2> new_data = allocate_with_retry(game, needed);
            gt_libc_memcpy(game, new_data, address_of(buffer->buffer->buffer[0u]), buffer->size);
            replace_buffer(game, buffer, new_data, length, 1u);
        }
    }
    return gt_libc_memcpy(game, buffer->buffer + offset, source, length);
}

// Calls 0x08A446B4 with the fixed arguments (1, 0xFFFF).
GT_FUNCTION(0x08A44704u, mBlob_enlist_at_start, Word, (Game &game)) {
    return mBlob_enlist_class(game, 1u, 0xFFFFu);
}

// For a buffer (argument 0) with data at +0x14, hands the data, argument 1 and the size at +0x18 less one to 0x08B7C830.
// Without data it returns 0.
GT_FUNCTION(0x08A44710u, copy_string_into_buffer, Void, (Game &game, Ptr<Object_08A44710> buffer, Ptr<u8> src)) {
    const Ptr<u8> data = buffer->f14;
    if (data == 0u) return;
    libc_strncpy(game, data, src, buffer->capacity - 1u);
}

} // namespace gt::game
