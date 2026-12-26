// Functions that share the helpers of this file.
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
u32 string_of_getter(Game &game, u32 target, u32 a1, u32 producer, u32 getter, u32 message) {
    u32 kept_s0 = 0u;
    Frame frame(game, 0x20u);
    const u32 object_slot = frame.at(0u);
    const u32 string_slot = frame.at(4u);
    call_address(game, producer, {object_slot, a1});
      // the `bnez` delay slot
    kept_s0 = word(game, object_slot);
    if (kept_s0 == 0u) gt_core_null_object_check(game);
    const u32 value = call_address(game, getter, {kept_s0}).v0;
    adhoc_new_integer_object(game, string_slot, value);
    if (target != string_slot) gt_core_holder_reset(game, target, word(game, string_slot));
    gt_core_holder_destroy(game, string_slot);
    return gt_core_holder_destroy(game, object_slot);
}

// Shape 2 (34 instructions, frame 0x20): the object at frame+4, the string at frame+0; `getter(object)`'s word goes
// through 0x08A6D2D4(string, word), then the usual assignment and release.
u32 string_of_object_getter(Game &game, u32 target, u32 a1, u32 producer, u32 getter, u32 message) {
    u32 kept_s0 = 0u;
    Frame frame(game, 0x20u);
    const u32 string_slot = frame.at(0u);
    const u32 object_slot = frame.at(4u);
    call_address(game, producer, {object_slot, a1});
    kept_s0 = word(game, object_slot);
    if (kept_s0 == 0u) gt_core_null_object_check(game);
    const u32 value = call_address(game, getter, {kept_s0}).v0;
    func_08A6D2D4(game, string_slot, value);
    if (target != string_slot) gt_core_holder_reset(game, target, word(game, string_slot));
    gt_core_holder_destroy(game, string_slot);
    return gt_core_holder_destroy(game, object_slot);
}

// Shape 4 (34 instructions, frame 0x20): the object at frame+0, its word at `field` copied to frame+4 (the jal's delay
// slot) and formatted by 0x08A76AAC(string at frame+8, &value), then the usual assignment and release.
u32 string_of_field(Game &game, u32 target, u32 a1, u32 producer, u32 field, u32 message) {
    u32 kept_s0 = 0u;
    Frame frame(game, 0x20u);
    const u32 object_slot = frame.at(0u);
    const u32 value_slot = frame.at(4u);
    const u32 string_slot = frame.at(8u);
    call_address(game, producer, {object_slot, a1});
    kept_s0 = word(game, object_slot);
    if (kept_s0 == 0u) gt_core_null_object_check(game);
    const u32 value = word(game, kept_s0 + field);
    put(game, value_slot, value);
    func_08A76AAC(game, string_slot, value_slot);
    if (target != string_slot) gt_core_holder_reset(game, target, word(game, string_slot));
    gt_core_holder_destroy(game, string_slot);
    return gt_core_holder_destroy(game, object_slot);
}

} // namespace

GT_FUNCTION(0x08979738u, MUpdateContext_getCountOfTickCallback, Word, (Game &game, u32 target, u32 a1)) {
    return string_of_getter(game, target, a1, 0x08978000u, 0x08977760u, 0x08CA2F94u);
}

GT_FUNCTION(0x0898AEA8u, func_0898AEA8, Word, (Game &game, u32 target, u32 a1)) {
    return string_of_object_getter(game, target, a1, 0x089896CCu, 0x08989414u, 0x08CA39F0u);
}

GT_FUNCTION(0x089BBD28u, func_089BBD28, Word, (Game &game, u32 target, u32 a1)) {
    return string_of_field(game, target, a1, 0x089BB3A8u, 0x54u, 0x08CA5CB0u);
}

GT_FUNCTION(0x089C0160u, MMovieFace_isPause, Word, (Game &game, u32 target, u32 a1)) {
    return string_of_getter(game, target, a1, 0x089BEE4Cu, 0x089BF490u, 0x08CA5EB4u);
}

GT_FUNCTION(0x089F2BA8u, MFrameImageFace_getRImagePath, Word, (Game &game, u32 target, u32 a1)) {
    return string_of_object_getter(game, target, a1, 0x089F2518u, 0x089F1744u, 0x08CA8158u);
}

} // namespace gt::game
