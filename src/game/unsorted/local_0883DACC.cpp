// Functions that share the helpers of this file.
#include "gt/globals/08C9B.hpp"
#include "gt/globals/08CAE.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/functions/0883.hpp"
#include "gt/functions/0884.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Converts the slot value held by an object when the count is positive and stores it into the target holder.
void convert_slot_value(Game &game, u32 target, u32 count, u32 holder, u32 error_text, u32 convert) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_4, 4u);
    if (static_cast<s32>(count) <= 0) return;
    const u32 object = word(game, holder);
    if (object == 0u) call_address(game, 0x08A5BB7Cu, {error_text});
    const u32 table = word(game, object);
    high_word_before(game, table);
    call_pointer(game, word(game, table + 0xCu), {frame.at(8u), object});
    const u32 converted = call_address(game, convert, {word(game, frame.at(8u))}).v0;
    call_address(game, 0x08A85B1Cu, {address_of(local_4), converted});
    if (target != address_of(local_4)) call_address(game, 0x08A5BAD8u, {target, local_4});
    call_address(game, 0x08A5B9ECu, {address_of(local_4)});
    const u32 data = word(game, frame.at(8u));
    const u32 representation = data - 0xCu;
    if (representation == &g_empty_string_sentinel) return;
    const s32 remaining = static_cast<s32>(call_address(game, 0x08B60804u, {data - 4u, 0xFFFFFFFFu}).v0);
    if (remaining <= 0) call_address(game, 0x08B8542Cu, {representation, frame.at(0u)});
}

} // namespace

// Converts the car label slot value and stores it in the target holder; target, count and holder are the three arguments.
GT_FUNCTION(0x0883DACCu, MSpecDB_getIndexByCarLabel, Void, (Game &game, u32 target, u32 count, u32 holder)) {
    convert_slot_value(game, target, count, holder, text_08C9BD48, 0x089301B8u);
}

// Converts the tuner ID slot value and stores it in the target holder; target, count and holder are the three arguments.
GT_FUNCTION(0x088402C8u, MSpecDB_getTunerID, Void, (Game &game, u32 target, u32 count, u32 holder)) {
    convert_slot_value(game, target, count, holder, text_08C9BD48, 0x0892C8A4u);
}

// Converts the tuner index slot value and stores it in the target holder; target, count and holder are the three arguments.
GT_FUNCTION(0x088406B8u, MSpecDB_getTunerIndex, Void, (Game &game, u32 target, u32 count, u32 holder)) {
    convert_slot_value(game, target, count, holder, text_08C9BD48, 0x0892C8DCu);
}

// Converts the file-removal slot value and stores it in the target holder; target, count and holder are the three arguments.
GT_FUNCTION(0x08A4B638u, pdistd_RemoveFile, Void, (Game &game, u32 target, u32 count, u32 holder)) {
    convert_slot_value(game, target, count, holder, text_08CAED38, 0x08B0F1F4u);
}

} // namespace gt::game
