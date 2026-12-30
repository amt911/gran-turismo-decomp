// Functions that share the helpers of this file.
#include "gt/globals/08CCD.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0898.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

constexpr u32 kEmptyStringRep = &g_empty_string_sentinel;
constexpr u32 kEmptyString = &g_empty_string_table;
constexpr u32 kPropertyBase = methods_08CCD990;

// Releases a string data pointer unless it is the shared empty string.
void release_string(Game &game, u32 data) {
    const u32 rep = data - 12u;
    if (rep == kEmptyStringRep) return;
    if (static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu)) <= 0)
        String_free_block(game, rep);
}

// Fills the string property at text/descriptor through the visitor's slot 8, then releases its old value.
void visit_string(Game &game, u32 visitor, u32 text, u32 descriptor) {
    put(game, descriptor + 0x8u, 0xFFFFFFFFu);
    put(game, descriptor + 0x4u, kEmptyString);
    put(game, text, kEmptyString);
    put(game, descriptor, methods_08CCD9D8);
    put(game, descriptor + 0xCu, text);
    call_virtual(game, visitor, 8u, {visitor, descriptor});
    put(game, descriptor, kPropertyBase);
    release_string(game, word(game, descriptor + 0x4u));
}

// Visits a string into the stack property and hands it to the member's apply callback.
void read_string_into_member(Game &game, u32 self, u32 visitor, u32 apply) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_4, 4u);
    visit_string(game, visitor, address_of(local_4), frame.at(8u));
    const u32 member = word(game, self + 480u);
    if (member == 0u) gt_core_null_object_check(game);
    call_address(game, apply, {member, address_of(local_4)});
    release_string(game, local_4);
}

} // namespace

// mTextFace_load_key(this, visitor): a string property handed to func_089CBFDC (read_string_into_member).
GT_FUNCTION(0x0898CF64u, mTextFace_load_key, Void, (Game &game, Ptr<mTextFace> self, u32 visitor)) {
    read_string_into_member(game, self, visitor, 0x089CBFDCu);
}

// mTextFace_load_localized_text_page(this, visitor): a string property handed to func_089CBFD4.
GT_FUNCTION(0x0898D070u, mTextFace_load_localized_text_page, Void, (Game &game, Ptr<mTextFace> self, u32 visitor)) {
    read_string_into_member(game, self, visitor, 0x089CBFD4u);
}

// mTextFace_load_text(this, visitor): a string property handed to set_string_locked_2.
GT_FUNCTION(0x0898D21Cu, mTextFace_load_text, Void, (Game &game, Ptr<mTextFace> self, u32 visitor)) {
    read_string_into_member(game, self, visitor, 0x089CC2C4u);
}

} // namespace gt::game
