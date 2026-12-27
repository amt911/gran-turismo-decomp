// Functions that share the helpers of this file.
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
    constexpr u32 kEmptyHeader = 0x08D74FD0u;
    const u32 data = word(game, slot);
    const u32 header = data - 0x0Cu;
    if (header == kEmptyHeader) return;
    const u32 count = func_08B60804(game, data - 4u, 0xFFFFFFFFu);
    if (static_cast<s32>(count) <= 0) func_08B8542C(game, header);
}

} // namespace

// Builds a string from the one func_08A7C3A4 answers and assigns it to `destination`.
GT_FUNCTION(0x08A7FBE8u, Module_getModulePath, Word, (Game &game, u32 destination, u32 a1)) {
    Frame frame(game, 0x30u);
    const u32 holder = frame.at(4u);
    const u32 built = frame.at(8u);
    const u32 copy = frame.at(0x0Cu);

    func_08A7C3A4(game, holder, a1);
    const Ptr<Object_08808D54> object = word(game, holder);
    if (object == 0u) gt_core_null_object_check(game);
    func_08A7F8E8(game, built, object, 0u, 0x08CB14B4u);
    func_08A6D2D4(game, copy, built);
    if (destination != copy) gt_core_holder_reset(game, destination, word(game, copy));
    gt_core_holder_destroy(game, copy);
    release_string(game, built, frame.at(0u));
    return gt_core_holder_destroy(game, holder);
}

} // namespace gt::game
