// Functions that share the helpers of this file.
#include "gt/globals/08CA2.hpp"
#include "gt/globals/08CA3.hpp"
#include "gt/globals/08CA5.hpp"
#include "gt/globals/08CA8.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/0898.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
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

// Shape 2 (34 instructions, frame 0x20): the object at frame+4, the string at frame+0; `getter(object)`'s word goes
// through 0x08A6D2D4(string, word), then the usual assignment and release.
u32 string_of_object_getter(Game &game, u32 target, u32 source, u32 producer, u32 getter, u32 message) {
    u32 object = 0u;
    GT_FRAME(0x20u);
    GT_LOCAL(u32, string_slot, 0u);
    GT_LOCAL(u32, object_slot, 4u);
    call_address(game, producer, {address_of(object_slot), source});
    object = object_slot;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 value = call_address(game, getter, {object}).v0;
    StringObject_make(game, &string_slot, value);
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

GT_FUNCTION(0x08979738u, MUpdateContext_getCountOfTickCallback, Word, (Game &game, u32 target, u32 source)) {
    return string_of_getter(game, target, source, 0x08978000u, 0x08977760u, text_08CA2F94);
}

GT_FUNCTION(0x0898AEA8u, func_0898AEA8, Word, (Game &game, u32 target, u32 source)) {
    return string_of_object_getter(game, target, source, 0x089896CCu, 0x08989414u, text_08CA39F0);
}

GT_FUNCTION(0x089BBD28u, func_089BBD28, Word, (Game &game, u32 target, u32 source)) {
    return string_of_field(game, target, source, 0x089BB3A8u, 0x54u, text_08CA5CB0);
}

GT_FUNCTION(0x089C0160u, MMovieFace_isPause, Word, (Game &game, u32 target, u32 source)) {
    return string_of_getter(game, target, source, 0x089BEE4Cu, 0x089BF490u, text_08CA5EB4);
}

GT_FUNCTION(0x089F2BA8u, MFrameImageFace_getRImagePath, Word, (Game &game, u32 target, u32 source)) {
    return string_of_object_getter(game, target, source, 0x089F2518u, 0x089F1744u, text_08CA8158);
}

} // namespace gt::game
