// Functions that share the helpers of this file.
#include "gt/globals/08CAC.hpp"
#include "gt/globals/08CAD.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/functions/08A3.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

constexpr u32 kEmptyStreamText = &g_empty_string_sentinel;

// Drops the reference held by a stream text object, releasing its representation when the last reference goes.
void drop_string_reference(Game &game, u32 data) {
    const u32 representation = data - 0xCu;
    if (representation == kEmptyStreamText) return;
    const s32 remaining = static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu));
    if (remaining <= 0) String_free_block(game, representation);
}

// Applies a text member through the holder object, builds a string from source into a frame slot, applies it to the built object, then releases both.
void apply_string_member(Game &game, u32 text_member, u32 build, u32 text_object, u32 apply, bool use_field,
                         u32 target, u32 count, u32 holder) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, slot, 4u);
    const u32 text_slot = frame.at(8u);
    if (static_cast<s32>(count) <= 0) return;
    const u32 member = word(game, holder);
    if (member == 0u) gt_core_null_object_check(game);
    call_virtual(game, member, 0xCu, {text_slot, member});
    call_address(game, build, {address_of(slot), target});
    const u32 object = slot;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 subject = use_field ? word(game, object + 0x14u) : object;
    call_address(game, apply, {subject, word(game, text_slot)});
    gt_core_holder_destroy(game, &slot);
    drop_string_reference(game, word(game, text_slot));
}

} // namespace

// Starts the music named by the source string when count is positive, applying it through the holder's text member.
GT_FUNCTION(0x08A36364u, MSound_startMusic, Void, (Game &game, u32, u32 source, u32 count, u32 holder)) {
    apply_string_member(game, text_08CACEB8, 0x08A354ECu, text_08CACF04, 0x08A350C4u, false, source, count, holder);
}

// Keeps the music named by the source string when count is positive, applying it through the holder's text member.
GT_FUNCTION(0x08A36438u, MSound_keepMusic, Void, (Game &game, u32, u32 source, u32 count, u32 holder)) {
    apply_string_member(game, text_08CACEB8, 0x08A354ECu, text_08CACF04, 0x08A34F44u, false, source, count, holder);
}

// Puts a pipe string named by the source when count is positive, applying it through the holder's text member.
GT_FUNCTION(0x08A3A1F8u, MPipe_put, Void, (Game &game, u32, u32 source, u32 count, u32 holder)) {
    apply_string_member(game, text_08CAD478, 0x08A39AF0u, text_08CAD480, 0x08A39E64u, false, source, count, holder);
}

// Keeps the direct music string named by the source when count is positive, applying it through the holder's text member.
GT_FUNCTION(0x08A3BB0Cu, MMusic_keepDirect, Void, (Game &game, u32, u32 source, u32 count, u32 holder)) {
    apply_string_member(game, text_08CAD518, 0x08A3A9D0u, text_08CAD544, 0x08A3A398u, false, source, count, holder);
}

// Keeps the music string named by the source when count is positive, applying it through the holder's text member.
GT_FUNCTION(0x08A3BBE0u, MMusic_keep, Void, (Game &game, u32, u32 source, u32 count, u32 holder)) {
    apply_string_member(game, text_08CAD518, 0x08A3A9D0u, text_08CAD544, 0x08A3A348u, false, source, count, holder);
}

// Plays the music string named by the source when count is positive, applying it through the holder's text member.
GT_FUNCTION(0x08A3BCB4u, MMusic_play, Void, (Game &game, u32, u32 source, u32 count, u32 holder)) {
    apply_string_member(game, text_08CAD518, 0x08A3A9D0u, text_08CAD544, 0x08A3A66Cu, false, source, count, holder);
}

// Loads only the header of the GPB string named by the source when count is positive, using the field at +0x14 of the built object.
GT_FUNCTION(0x08A3E350u, MGpb_loadHeaderOnly, Void, (Game &game, u32, u32 source, u32 count, u32 holder)) {
    apply_string_member(game, text_08CAD898, 0x08A3D8B0u, text_08CAD8CC, 0x08B0C174u, true, source, count, holder);
}

// Loads the GPB string named by the source when count is positive, using the field at +0x14 of the built object.
GT_FUNCTION(0x08A3E424u, MGpb_load, Void, (Game &game, u32, u32 source, u32 count, u32 holder)) {
    apply_string_member(game, text_08CAD898, 0x08A3D8B0u, text_08CAD8CC, 0x08A3D710u, true, source, count, holder);
}

// Copies the blob string named by the source when count is positive, applying it through the holder's text member.
GT_FUNCTION(0x08A45330u, MBlob_copyFromString, Void, (Game &game, u32, u32 source, u32 count, u32 holder)) {
    apply_string_member(game, text_08CADDF4, 0x08A449B8u, text_08CADE28, 0x08A44710u, false, source, count, holder);
}

} // namespace gt::game
