// Functions that share the helpers of this file.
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
    if (header == 0x08D74FD0u) return;
    if (static_cast<s32>(func_08B60804(game, data - 4u, 0xFFFFFFFFu)) <= 0) func_08B8542C(game, header);
}

// Has the visitor fill a string through a property descriptor, builds a path from it, gives the path to `apply` and releases both.
template <typename Apply>
void path_property(Game &game, u32 visitor, Apply apply) {
    Frame frame(game, 0x40u);
    const u32 path = frame.at(4u);
    const u32 text = frame.at(8u);
    const u32 descriptor = frame.at(12u);
    const u32 empty = 0x08D74FDCu;
    put(game, descriptor + 8u, 0xFFFFFFFFu);
    put(game, descriptor + 4u, empty);
    put(game, text, empty);
    put(game, descriptor, 0x08CCD9D8u);
    put(game, descriptor + 12u, text);
    const u32 table = word(game, visitor);
    high_word_before(game, empty);
    call_pointer(game, word(game, table + 8u), {visitor, descriptor, table});
    const u32 name = word(game, descriptor + 4u);
    put(game, descriptor, 0x08CCD990u);
    release_path_string(game, name);
    func_089ECF44(game, path, visitor, text);
    apply(path);
    release_path_string(game, word(game, path));
    release_path_string(game, word(game, text));
}

} // namespace

// Path property of `self`: reads it through `visitor` and stores the path into the string at +0x134.
GT_FUNCTION(0x089DF688u, func_089DF688, Void, (Game &game, Ptr<Object_089DF688> self, u32 visitor)) {
    path_property(game, visitor, [&](u32 path) { func_08B855E0(game, address_of(self->f134), path); });
}

// Path property of `self`: reads it through `visitor` and stores the path into the string at +0x1A4.
GT_FUNCTION(0x089E3D58u, func_089E3D58, Void, (Game &game, Ptr<Object_089E3D58> self, u32 visitor)) {
    path_property(game, visitor, [&](u32 path) { func_08B855E0(game, address_of(self->f1A4), path); });
}

// Path property of `self`: reads it through `visitor` and hands the path to func_089F2F00.
GT_FUNCTION(0x089F4CB4u, func_089F4CB4, Void, (Game &game, Ptr<Object_089F2F00> self, u32 visitor)) {
    path_property(game, visitor, [&](u32 path) { func_089F2F00(game, self, path); });
}

} // namespace gt::game
