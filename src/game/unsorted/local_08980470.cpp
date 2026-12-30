// Functions that share the helpers of this file.
#include "gt/globals/08CA3.hpp"
#include "gt/globals/08CA4.hpp"
#include "gt/globals/08CA5.hpp"
#include "gt/functions/0898.hpp"
#include "gt/functions/0899.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// Shape 1 (34 instructions, frame 0x20): `producer(frame+0)` leaves the object at frame+0; `getter(object)`'s word goes
// through 0x08A85B1C into the string at frame+4; the string is assigned to a0 unless a0 is that string; both released.
u32 string_of_getter(Game &game, u32 target, u32 source, u32 producer, u32 getter, u32 message) {
    u32 object = 0u;
    GT_FRAME(0x20u);
    GT_LOCAL(u32, object_slot, 0u);
    GT_LOCAL(u32, string_slot, 4u);
    call_address(game, producer, {address_of(object_slot), source});
      // the `bnez` delay slot
    object = object_slot;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 value = call_address(game, getter, {object}).v0;
    adhoc_new_integer_object(game, address_of(string_slot), value);
    if (target != address_of(string_slot)) gt_core_holder_reset(game, target, string_slot);
    gt_core_holder_destroy(game, &string_slot);
    return gt_core_holder_destroy(game, &object_slot);
}

// Shape 3 (34 instructions, frame 0x20): shape 1 with a getter that answers a float in $f0, formatted by
// 0x08A87EEC(string, $f12).
u32 string_of_float_getter(Game &game, u32 target, u32 object_holder, u32 producer, u32 getter, u32 message) {
    u32 object = 0u;
    GT_FRAME(0x20u);
    GT_LOCAL(u32, object_slot, 0u);
    GT_LOCAL(u32, string_slot, 4u);
    call_address(game, producer, {address_of(object_slot), object_holder});
    object = object_slot;
    if (object == 0u) gt_core_null_object_check(game);
    const float answer = call_address(game, getter, {object}).f0;
    adhoc_new_float_object(game, address_of(string_slot), answer);
    if (target != address_of(string_slot)) gt_core_holder_reset(game, target, string_slot);
    gt_core_holder_destroy(game, &string_slot);
    return gt_core_holder_destroy(game, &object_slot);
}

// Shape 4 (34 instructions, frame 0x20): the object at frame+0, its word at `field` copied to frame+4 (the jal's delay
// slot) and formatted by 0x08A76AAC(string at frame+8, &value), then the usual assignment and release.
u32 string_of_field(Game &game, u32 target, u32 source, u32 producer, u32 field, u32 message) {
    u32 object = 0u;
    GT_FRAME(0x20u);
    GT_LOCAL(u32, object_slot, 0u);
    GT_LOCAL(u32, value_slot, 4u);
    GT_LOCAL(u32, string_slot, 8u);
    call_address(game, producer, {address_of(object_slot), source});
    object = object_slot;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 value = word(game, object + field);
    value_slot = value;
    Holder_copy_2(game, address_of(string_slot), address_of(value_slot));
    if (target != address_of(string_slot)) gt_core_holder_reset(game, target, string_slot);
    gt_core_holder_destroy(game, &string_slot);
    return gt_core_holder_destroy(game, &object_slot);
}

} // namespace

GT_FUNCTION(0x08980470u, MToolTipFace_isScrolling, Word, (Game &game, u32 target, u32 source)) {
    return string_of_getter(game, target, source, 0x0897E844u, 0x0897E39Cu, text_08CA3400);
}

GT_FUNCTION(0x08999FC0u, MScrollBox_getVolumeRatio, Word, (Game &game, u32 target, u32 object_holder)) {
    return string_of_float_getter(game, target, object_holder, 0x08999AD4u, 0x089996B8u, text_08CA4598);
}

GT_FUNCTION(0x089BA2F8u, mNodeEvent_context, Word, (Game &game, u32 target, u32 source)) {
    return string_of_field(game, target, source, 0x089BA1E4u, 0x1Cu, text_08CA5C04);
}

GT_FUNCTION(0x089BBDB0u, mNode_prev, Word, (Game &game, u32 target, u32 source)) {
    return string_of_field(game, target, source, 0x089BB3A8u, 0x50u, text_08CA5CB0);
}

} // namespace gt::game
