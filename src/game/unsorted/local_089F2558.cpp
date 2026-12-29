// Functions that share the helpers of this file.
#include "gt/globals/08CA8.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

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

} // namespace

GT_FUNCTION(0x089F2558u, MFrameImageFace_getBRImagePath, Word, (Game &game, u32 target, u32 source)) {
    return string_of_object_getter(game, target, source, 0x089F2518u, 0x089F1764u, text_08CA8158);
}

GT_FUNCTION(0x089F2A98u, MFrameImageFace_getBImagePath, Word, (Game &game, u32 target, u32 source)) {
    return string_of_object_getter(game, target, source, 0x089F2518u, 0x089F1734u, text_08CA8158);
}

} // namespace gt::game
