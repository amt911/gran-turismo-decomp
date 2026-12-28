// Functions that share the helpers of this file.
#include "gt/functions/0882.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Takes up to two entries of `entries` (count says how many) and hands them, with a freshly built object, to `apply`;
// then stores the holder that func_08857EE4 makes from the result into `out`.
static void update_container(Game &game, u32 out, u32 source, u32 count, u32 entries, void (*apply)(Game &, u32, u32, u32)) {
    Frame frame(game, 0x30u);
    if (static_cast<s32>(count) <= 0) return;
    const u32 holder = frame.at(0x0u);
    const u32 scratch = frame.at(0x4u);
    const u32 built = frame.at(0x8u);
    func_088297A8(game, scratch, source);
    const u32 first = word(game, scratch);
    if (first == 0u) gt_core_null_object_check(game);
    const u32 container = func_088294D0(game, first);
    gt_core_holder_destroy(game, scratch);
    func_088A79AC(game, built, 0u);
    const u32 entry = word(game, entries);
    if (entry == 0u) gt_core_null_object_check(game);
    const u32 index = call_virtual(game, entry, 0x3Cu, {entry}).v0;
    apply(game, container, index, built);
    u32 other_index = 0u;
    if (static_cast<s32>(count) >= 2) {
        const u32 other = word(game, entries + 4u);
        if (other == 0u) gt_core_null_object_check(game);
        other_index = call_virtual(game, other, 0x30u, {other}).v0;
    }
    func_08857EE4(game, holder, built, other_index);
    const u32 made = word(game, holder);
    if (out != holder) gt_core_holder_reset(game, out, made);
    gt_core_holder_destroy(game, holder);
    func_088A7548(game, built);
}

} // namespace

// Leaves an entry: the shared container update ending in func_08861C2C.
GT_FUNCTION(0x0882D9F8u, MOrganizer_leaveEntry, Void, (Game &game, u32 out, u32 source, u32 count, u32 entries)) {
    update_container(game, out, source, count, entries, with_words<func_08861C2C>);
}

// Leaves a race: the shared container update ending in func_0885FF1C.
GT_FUNCTION(0x0882E25Cu, MOrganizer_leaveRace, Void, (Game &game, u32 out, u32 source, u32 count, u32 entries)) {
    update_container(game, out, source, count, entries, with_words<func_0885FF1C>);
}

} // namespace gt::game
