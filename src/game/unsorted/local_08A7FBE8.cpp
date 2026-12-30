// Functions that share the helpers of this file.
#include "gt/globals/08CB1.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

void release_string(Game &game, u32 slot, u32 scratch) {
    constexpr u32 kEmptyHeader = &g_empty_string_sentinel;
    const u32 data = word(game, slot);
    const u32 header = data - 0x0Cu;
    if (header == kEmptyHeader) return;
    const u32 count = exchange_and_add(game, data - 4u, 0xFFFFFFFFu);
    if (static_cast<s32>(count) <= 0) String_free_block(game, header);
}

} // namespace

// Builds a string from the one hModule_holder_from answers and assigns it to `destination`.
GT_FUNCTION(0x08A7FBE8u, Module_getModulePath, Word, (Game &game, u32 destination, u32 source)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, holder, 4u);
    GT_LOCAL(u32, built, 8u);
    GT_LOCAL(u32, copy, 0xCu);

    hModule_holder_from(game, &holder, source);
    const Ptr<Object_08808D54> object = holder;
    if (object == 0u) gt_core_null_object_check(game);
    build_qualified_path(game, &built, object, 0u, text_08CB14B4);
    StringObject_make(game, &copy, &built);
    if (destination != address_of(copy)) gt_core_holder_reset(game, destination, copy);
    gt_core_holder_destroy(game, &copy);
    release_string(game, address_of(built), frame.at(0u));
    return gt_core_holder_destroy(game, &holder);
}

} // namespace gt::game
