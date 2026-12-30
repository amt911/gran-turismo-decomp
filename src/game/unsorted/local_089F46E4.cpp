// Functions that share the helpers of this file.
#include "gt/globals/08CCD.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

constexpr u32 kEmptyStringRep = &g_empty_string_sentinel;
constexpr u32 kEmptyString = &g_empty_string_table;
constexpr u32 kPropertyBase = methods_08CCD990;

// Releases the shared string data at `data`, returning its allocation when the last reference is gone.
void release_string(Game &game, u32 data) {
    const u32 rep = data - 12u;
    if (rep == kEmptyStringRep) return;
    if (static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu)) <= 0)
        String_free_block(game, rep);
}

// Builds a path property in `descriptor` whose text is stored at `text`, querying the visitor's vtable.
void visit_string(Game &game, u32 text, u32 descriptor, u32 visitor, bool vtable_in_a3 = false) {
    put(game, descriptor + 0x8u, 0xFFFFFFFFu);
    put(game, descriptor + 0x4u, kEmptyString);
    put(game, text, kEmptyString);
    put(game, descriptor, methods_08CCD9D8);
    put(game, descriptor + 0xCu, text);
    const u32 vtable = word(game, visitor);
    if (vtable_in_a3) {
        call_pointer(game, word(game, vtable + 0x8u), {visitor, descriptor, kEmptyString, vtable});
    } else {
        high_word_before(game, kEmptyString);
        call_pointer(game, word(game, vtable + 0x8u), {visitor, descriptor, vtable});
    }
    put(game, descriptor, kPropertyBase);
    release_string(game, word(game, descriptor + 0x4u));
}

// Builds a path property for `self` through `visitor`, hands it to `setter`, then releases both strings.
void path_property(Game &game, u32 self, u32 visitor, u32 setter) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    visit_string(game, address_of(local_8), frame.at(0xCu), visitor);
    copy_string_2(game, address_of(local_4), visitor, &local_8);
    call_address(game, setter, {self, address_of(local_4)});
    release_string(game, local_4);
    release_string(game, local_8);
}

// Passes the path property built for `self` by `visitor` to the named setter.
void path_to_setter(Game &game, u32 self, u32 visitor, u32 setter) {
    path_property(game, self, visitor, setter);
}

} // namespace

// Builds a path property for `self` via `visitor` and passes it to func_089F30A0.
GT_FUNCTION(0x089F46E4u, mFrameImageFace_load_br_image_path, Void, (Game &game, u32 self, u32 visitor)) {
    path_to_setter(game, self, visitor, 0x089F30A0u);
}

// Builds a path property for `self` via `visitor` and passes it to func_089F2DC8.
GT_FUNCTION(0x089F48D0u, mFrameImageFace_load_t_image_path, Void, (Game &game, u32 self, u32 visitor)) {
    path_to_setter(game, self, visitor, 0x089F2DC8u);
}

// Builds a path property for `self` via `visitor` and passes it to func_089F2E30.
GT_FUNCTION(0x089F4A1Cu, mFrameImageFace_load_b_image_path, Void, (Game &game, u32 self, u32 visitor)) {
    path_to_setter(game, self, visitor, 0x089F2E30u);
}

// Builds a path property for `self` via `visitor` and passes it to func_089F2E98.
GT_FUNCTION(0x089F4B68u, mFrameImageFace_load_l_image_path, Void, (Game &game, u32 self, u32 visitor)) {
    path_to_setter(game, self, visitor, 0x089F2E98u);
}

// Builds a path property for `self` via `visitor` and passes it to func_089F2FD0.
GT_FUNCTION(0x089F4F4Cu, mFrameImageFace_load_tr_image_path, Void, (Game &game, u32 self, u32 visitor)) {
    path_to_setter(game, self, visitor, 0x089F2FD0u);
}

// Builds a path property for `self` via `visitor` and passes it to func_089F3038.
GT_FUNCTION(0x089F5098u, mFrameImageFace_load_bl_image_path, Void, (Game &game, u32 self, u32 visitor)) {
    path_to_setter(game, self, visitor, 0x089F3038u);
}

} // namespace gt::game
