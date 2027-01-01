// Structured rewrites of functions from 08989B34 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C8C.hpp"
#include "gt/globals/08CA3.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/0898.hpp"
#include "gt/functions/0898.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08989B34 {

using namespace gt::game::structured;

namespace {

// Drops one use of the counted string whose text pointer is at `slot`; the header sits 0xC bytes before the text.
static void release_string_059(Runtime &rt, AllegrexContext &ctx, u32 slot, u32 scratch) {
    const u32 text = word(rt, slot);
    const u32 header = text - 0xCu;
    give(ctx, &g_empty_string_sentinel);  // the header of the shared empty string, which is never released
    if (header == &g_empty_string_sentinel) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {header, scratch});
}

// Makes the current object in the frame and hands `setter` the string of the first argument held at `holder` (its virtual
// +0xC), or the fixed text 0x08C8C0C4 when there is no argument.
static void pass_text_059(Runtime &rt, AllegrexContext &ctx, GuestFrame &frame, u32 holder, u32 setter) {
    const u32 work = frame.at(0x10u);
    call(rt, ctx, 0x089896CCu, {work, argument(ctx, 1)});
    u32 source = word(rt, holder);
    const u32 object = word(rt, work);
    if (source != 0u) {
        if (object == 0u) {
            call(rt, ctx, guest::null_object_check, {text_08CA39F0});
            source = word(rt, holder);
        }
        if (source == 0u) call(rt, ctx, guest::null_object_check, {text_08CA39E8});
        const u32 text = frame.at(0x8u);
        call_virtual(rt, ctx, source, 0xCu, {text, source});
        call(rt, ctx, setter, {object, text});
        release_string_059(rt, ctx, text, frame.at(0x1u));
    } else {
        if (object == 0u) call(rt, ctx, guest::null_object_check, {text_08CA39F0});
        const u32 text = frame.at(0x4u);
        call(rt, ctx, 0x08B85EB8u, {text, table_text_face_default_text, frame.at(0x2u)});
        call(rt, ctx, setter, {object, text});
        release_string_059(rt, ctx, text, frame.at(0x0u));
    }
    call(rt, ctx, guest::holder_destroy, {work});
}

} // namespace

} // namespace st_08989B34
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08989B34;

// (output, holder): assigns the output a new object (0x08A98C1C, kind 2), then stores the record's floats +0x1EC and +0x1F0
// as elements 0 and 1 of it through its virtual +0x88.
GT_FUNCTION(0x0898B0E0u, MTextFace_getTextSize, Word, (Game &game, Ptr<Object_0898B0E0> output, u32 source)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, work, 0xCu);
    GT_LOCAL(u32, made, 8u);
    mTextFace_holder_from(game, address_of(work), source);
    const Ptr<Object_0898B0E0_record> record = work;
    if (record == 0u) gt_core_null_object_check(game);
    const float second = record->second_size;
    const float first = record->first_size;
    ArrayObject_make(game, &made, 2u);
    if (output != address_of(made)) gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(output), made);
    gt_core_holder_destroy(game, &made);

    const auto set_element = [&](u32 index, float value, Ptr<u32> slot) {
        const Ptr<Object_0898B0E0_object> object = output->f0;
        if (object == 0u) gt_core_null_object_check(game);
        const u32 method = object->method_table->f88;
        adhoc_new_float_object(game, slot, value);
        call_address(game, method, {object, index, slot});
        gt_core_holder_destroy(game, slot);
    };
    set_element(0u, first, &local_4);
    set_element(1u, second, &local_0);
    return gt_core_holder_destroy(game, &work);
}

// Script accessor (destination, -, mode, holder) of the flag byte at +0x1E9 of the current record: mode 0 reads it as an
// integer object, mode 1 sets it (0x089892EC) from the holder's virtual +0x3C.
GT_FUNCTION(0x0898B218u, mTextFace_adjust_scale, Word, (Game &game, u32 destination, u32 receiver, u32 mode, Ptr<Object_0898B218_3> holder)) {
    GT_FRAME(0x20u);
    if (mode == 0u) {
        GT_LOCAL(u32, work, 4u);
        mTextFace_holder_from(game, address_of(work), receiver);
        const Ptr<Object_0898B218_record> record = work;
        if (record == 0u) gt_core_null_object_check(game);
        const u32 flag = record->f1E9;
        GT_LOCAL(u32, made, 8u);
        adhoc_new_integer_object(game, address_of(made), flag != 0u ? 1u : 0u);
        if (destination != address_of(made)) gt_core_holder_reset(game, destination, made);
        gt_core_holder_destroy(game, &made);
        return gt_core_holder_destroy(game, &work);
    }
    if (mode != 1u) return 1u;
    GT_LOCAL(u32, work, 0u);
    mTextFace_holder_from(game, address_of(work), receiver);
    const Ptr<Object_089892EC> record = work;
    if (record == 0u) gt_core_null_object_check(game);
    const u32 source = holder->f0;
    if (source == 0u) gt_core_null_object_check(game);
    const u32 value = call_virtual(game, source, 0x3Cu, {source}).v0;
    set_mode_byte(game, record, value != 0u ? 1u : 0u);
    return gt_core_holder_destroy(game, &work);
}

} // namespace gt::game

