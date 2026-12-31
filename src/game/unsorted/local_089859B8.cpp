// Functions that share the helpers of this file.
#include "gt/globals/08C8C.hpp"
#include "gt/globals/08CCD.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/08B2.hpp"
#include "gt/types/0898.hpp"
#include "gt/types/089A.hpp"
#include "gt/types/089B.hpp"
#include "gt/functions/0898.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

constexpr u32 kEmptyStringRep = &g_empty_string_sentinel;
constexpr u32 kEmptyString = &g_empty_string_table;
constexpr u32 kPropertyBase = methods_08CCD990;

// Releases the string data at `data` unless it is the shared empty one.
void release_string(Game &game, u32 data) {
    const u32 rep = data - 12u;
    if (rep == kEmptyStringRep) return;
    if (static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu)) <= 0) String_free_block(game, rep);
}

// Builds a string property at `descriptor` from `text`, calling virtual +8 of `visitor`.
void visit_string(Game &game, u32 visitor, u32 text, u32 descriptor, bool vtable_in_a3 = false) {
    put(game, descriptor + 0x8u, 0xFFFFFFFFu);
    put(game, descriptor + 0x4u, kEmptyString);
    put(game, text, kEmptyString);
    put(game, descriptor, methods_08CCD9D8);
    put(game, descriptor + 0xCu, text);
    const u32 target = word(game, word(game, visitor) + 0x8u);
    if (vtable_in_a3) {
        call_pointer(game, target, {visitor, descriptor, kEmptyString, word(game, visitor)});
    } else {
        high_word_before(game, kEmptyString);
        call_pointer(game, target, {visitor, descriptor, word(game, visitor)});
    }
    put(game, descriptor, kPropertyBase);
    release_string(game, word(game, descriptor + 0x4u));
}

} // namespace

// MTextSetting_load_font: a string property into the name +0x30, flag +0xC4 set.
GT_FUNCTION(0x089859B8u, MTextSetting_load_font, Void, (Game &game, Ptr<Object_089859B8> self, u32 visitor)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, text, 4u);
    visit_string(game, visitor, address_of(text), frame.at(8u));
    String_assign(game, address_of(self->font_name), &text);
    self->fC4 = 1u;
    release_string(game, text);
}

// mRootWindow_load_cursor_type(this, visitor): a string property looked up (get_value_or_default) in a table built from
// 0x08C8C55C (set_entries_and_count_2); the result goes to +0x120.
GT_FUNCTION(0x089A5F94u, mRootWindow_load_cursor_type, Void, (Game &game, Ptr<mRootWindow> self, u32 visitor)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(Object_08B20920, local_8, 8u);
    visit_string(game, visitor, address_of(local_4), frame.at(16u), true);
    set_entries_and_count_2(game, &local_8, data_cursor_type_names);
    const u32 found = get_value_or_default(game, pointer_cast<Object_08B209C4>(&local_8), local_4, 0u);
    self->f120 = found;
    release_string(game, local_4);
}

// read_interned_name_property(this, visitor): a string property made a value (set_interned_name) stored at +0x58
// (assign_reference_2).
GT_FUNCTION(0x089BDF98u, read_interned_name_property, Void, (Game &game, Ptr<Object_089BDF98> self, u32 visitor)) {
    GT_FRAME(0x40u);
    GT_LOCAL(Object_08A69654, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    visit_string(game, visitor, address_of(local_8), frame.at(12u));
    set_interned_name(game, &local_4, address_of(local_8));
    assign_reference_2(game, address_of(self->f58), pointer_cast<Object_08A6A23C_1>(&local_4));
    Symbol_release(game, &local_4.name);
    release_string(game, local_8);
}

// mFrameImageFace_load_tl_image_path(this, visitor): a string property (visit_string) made a path (copy_string_2) and handed to
// func_089F2F68(this, &path).
GT_FUNCTION(0x089F4E00u, mFrameImageFace_load_tl_image_path, Void, (Game &game, Ptr<Object_089F2F68> self, u32 visitor)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    visit_string(game, visitor, address_of(local_8), frame.at(12u));
    copy_string_2(game, address_of(local_4), visitor, &local_8);
    func_089F2F68(game, self, &local_4);
    release_string(game, local_4);
    release_string(game, local_8);
}

} // namespace gt::game
