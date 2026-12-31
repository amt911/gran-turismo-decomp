// Functions that share the helpers of this file.
#include "gt/globals/08CCD.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/089D.hpp"
#include "gt/types/089E.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Drops one use of a string given by its character data; the shared empty string is never freed.
void release_path_string(Game &game, u32 data) {
    const u32 header = data - 12u;
    if (header == &g_empty_string_sentinel) return;
    if (static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu)) <= 0) String_free_block(game, header);
}

// Has the visitor fill a string through a property descriptor, builds a path from it, gives the path to `apply` and releases both.
template <typename Apply>
void path_property(Game &game, u32 visitor, Apply apply) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, path, 4u);
    GT_LOCAL(u32, text, 8u);
    const u32 descriptor = frame.at(12u);
    const u32 empty = &g_empty_string_table;
    put(game, descriptor + 8u, 0xFFFFFFFFu);
    put(game, descriptor + 4u, empty);
    text = empty;
    put(game, descriptor, methods_08CCD9D8);
    put(game, descriptor + 12u, address_of(text));
    const u32 table = word(game, visitor);
    high_word_before(game, empty);
    call_pointer(game, word(game, table + 8u), {visitor, descriptor, table});
    const u32 name = word(game, descriptor + 4u);
    put(game, descriptor, methods_08CCD990);
    release_path_string(game, name);
    copy_string_2(game, address_of(path), visitor, &text);
    apply(address_of(path));
    release_path_string(game, path);
    release_path_string(game, text);
}

} // namespace

// Path property of `self`: reads it through `visitor` and stores the path into the string at +0x134.
GT_FUNCTION(0x089DF688u, mImageShape_load_image_path, Void, (Game &game, Ptr<mImageShape> self, u32 visitor)) {
    path_property(game, visitor, [&](u32 path) { String_assign(game, address_of(self->image_path), path); });
}

// Path property of `self`: reads it through `visitor` and stores the path into the string at +0x1A4.
GT_FUNCTION(0x089E3D58u, mImageFace_load_image_path, Void, (Game &game, Ptr<mImageFace> self, u32 visitor)) {
    path_property(game, visitor, [&](u32 path) { String_assign(game, address_of(self->image_path), path); });
}

// Path property of `self`: reads it through `visitor` and hands the path to func_089F2F00.
GT_FUNCTION(0x089F4CB4u, mFrameImageFace_load_r_image_path, Void, (Game &game, Ptr<mFrameImageFace> self, u32 visitor)) {
    path_property(game, visitor, [&](u32 path) { func_089F2F00(game, self, path); });
}

} // namespace gt::game
