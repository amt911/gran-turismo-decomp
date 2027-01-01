// Structured rewrites of functions from 0896B750 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B8.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/globals/08C8B.hpp"
#include "gt/globals/08CA2.hpp"
#include "gt/globals/08CBA.hpp"
#include "gt/globals/08CCC.hpp"
#include "gt/globals/08CCD.hpp"
#include "gt/globals/08CF4.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/0897.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0896B750 {

using namespace gt::game::structured;

namespace {

// Has the stream object fill a temporary string (and the byte value beside it) through its virtual +8, then drops the
// string's body again. Returns that byte; the frame is the caller's 0x30 bytes.
static u32 read_stream_byte_563(Game &game, const GuestFrame &frame, u32 stream) {
    const u32 emptyBody = &g_empty_string_sentinel;
    put(game, frame.at(8u), emptyBody + 0xCu);
    put(game, frame.at(0xCu), 0xFFFFFFFFu);
    put(game, frame.at(0x10u), frame.at(1u));
    put(game, frame.at(4u), methods_08CCD9C0);
    call_virtual(game, stream, 8u, {stream, frame.at(4u), word(game, stream)});
    const u32 data = word(game, frame.at(8u));
    const u32 body = data - 0xCu;
    put(game, frame.at(4u), methods_08CCD990);
    low_word_before(game, methods_08CCD990);
    if (body != emptyBody) {
        const s32 references = signed_of(exchange_and_add(game, data - 4u, 0xFFFFFFFFu));
        if (references <= 0) String_free_block(game, body);
    }
    return u8_at(game, frame.at(1u));
}

} // namespace

} // namespace st_0896B750
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_0896B750;

// Calls 0x0896A35C(object, 0, 0, 0, &out) and stores out times the float argument at object+0xC0; sets flag bit 20 at +0xE0.
GT_FUNCTION(0x0896B750u, mWidget_set_offset_y, Word, (Game &game, Ptr<Object_0896B750> object, float factor)) {
    GT_FRAME(0x30u);
    GT_LOCAL(float, local_0, 0u);
    get_rectangle_by_mode(game, pointer_cast<Object_08965BE0>(object), 0u, 0u, 0u, &local_0);
    const float scaled = psp_mul(local_0, factor);
    object->flags |= 0x00100000u;
    object->offset_y = scaled;
    return 0x00100000u;
}

// Gets a total from 0x0896A35C(object, 0, 0, &total, 0) and returns object+0xBC divided by it, or 0 unless it is positive.
GT_FUNCTION(0x0896B97Cu, mWidget_get_offset_x, Float, (Game &game, Ptr<Object_0896B97C> object)) {
    GT_FRAME(0x20u);
    GT_LOCAL(float, local_0, 0u);
    get_rectangle_by_mode(game, pointer_cast<Object_08965BE0>(object), 0u, 0u, &local_0, 0u);
    const float total = local_0;
    float ratio = 0.0f;
    if (0.0f < total) ratio = object->translate_x / total;
    return ratio;
}

// Reads a byte from the stream (argument 1) and hands it to 0x0896A824 for the object (argument 0).
GT_FUNCTION(0x08972420u, mWidget_load_packing, Void, (Game &game, u32 object, u32 stream)) {
    Frame frame(game, 0x30u);
    const u32 value = read_stream_byte_563(game, frame, stream);
    mWidget_set_packing(game, object, value);
}

// Reads a byte from the stream (argument 1) and hands it to 0x08965DDC for the object (argument 0).
GT_FUNCTION(0x08972AB0u, mWidget_load_active, Word, (Game &game, Ptr<Object_08808D54> object, u32 stream)) {
    Frame frame(game, 0x30u);
    const u32 value = read_stream_byte_563(game, frame, stream);
    return set_low_flag_bits_2(game, object, value);
}

// Constructor: runs the base 0x08A76ACC on the object, sets its vtable, clears +0x18/+0x20/+0x24 and sets the byte +0x14.
GT_FUNCTION(0x08973BE0u, mWatcher_construct_2, Word, (Game &game, Ptr<mWatcher> object)) {
    GT_FRAME(0x10u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(object));
    object->method_table = methods_of_mWatcher;
    object->f20 = 0u;
    object->f24 = 0u;
    object->f14 = 1u;
    object->f18 = 0u;
    return 1u;
}

// Address of +0x28 in a 48-byte entry of the table at object+0xA8: entry +0xA4, counted from the end (virtual +0x1C8
// gives the count) when the byte +0x8C is set.
GT_FUNCTION(0x08974718u, get_interpolator_end_value_address, Word, (Game &game, Ptr<mVectorInterpolator> object)) {
    GT_FRAME(0x10u);
    u32 index;
    if (object->f8C != 0u) {
        const u32 count = call_virtual(game, object, 0x1C8u, {object}).v0;
        index = count - object->index_offset - 1u;
    } else {
        index = object->index_offset;
    }
    return object->elements.begin + index * 48u + 0x28u;
}

// Address of +0x20 in a 48-byte entry of the table at object+0xA8: entry +0xA4, counted from the end (virtual +0x1C8
// gives the count) when the byte +0x8C is set.
GT_FUNCTION(0x089749A4u, get_current_start_value, Word, (Game &game, Ptr<mVectorInterpolator> object)) {
    GT_FRAME(0x10u);
    u32 index;
    if (object->f8C != 0u) {
        const u32 count = call_virtual(game, object, 0x1C8u, {object}).v0;
        index = count - object->index_offset - 1u;
    } else {
        index = object->index_offset;
    }
    return object->elements.begin + index * 48u + 0x20u;
}

// Destructor: restores the two vtables (+0, +0x38), runs 0x08BE5BC0 on the words +0xA8/+0xAC, frees the block +0xA8
// and finishes with the base 0x089D8D30.
GT_FUNCTION(0x08974E9Cu, mVectorInterpolator_destroy, Word, (Game &game, Ptr<mVectorInterpolator> object)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08BE5A78_1> first = pointer_cast<Object_08BE5A78_1>(object->elements.begin);
    const u32 second = object->elements.end;
    object->method_table = methods_of_mVectorInterpolator;
    object->second_method_table = methods_08CCD174;
    destroy_vector_interpolator_elements(game, pointer_cast<Object_08BE5BC0>(first), second, frame.at(0u));
    const Ptr<Object_08BE5A78_1> block = pointer_cast<Object_08BE5A78_1>(object->elements.begin);
    if (block != 0u) gt_libc_free(game, block);
    return mInterpolator_destroy_2(game, pointer_cast<mInterpolator>(object));
}

// Passes the second argument on to the callback at object+0x1AC, when one is set.
GT_FUNCTION(0x08977658u, invoke_stored_callback_with_value, Void, (Game &game, Ptr<Object_089771F4> object, u32 value)) {
    const u32 callback = object->callback;
    if (callback != 0u) call_address(game, callback, {value});
}

// Static set-up for (1, 0xFFFF) only: runs 0x08A92114 on a table of 0x210, then tail calls 0x08B2095C.
GT_FUNCTION(0x089776D8u, mUpdateContext_enlist_class, Void, (Game &game, u32 initialize, u32 priority)) {
    {
        GT_FRAME(0x10u);
        if (initialize != 1u) {
            return;
        }
        if (priority != 0xFFFFu) return;
        ClassRecord_enlist(game, &g_update_context_class_record, text_08CA2F48, 0x210u, 0x08977228u, 0x0897A238u, 0x0897724Cu);
    }
    func_08B2095C(game, &g_narrowing_mode_registry, data_narrowing_mode_names, 2u);
}

} // namespace gt::game

