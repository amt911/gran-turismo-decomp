// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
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
// then stores the holder that make_car_parameter_holder makes from the result into `out`.
static void update_container(Game &game, u32 out, u32 source, u32 count, u32 entries, void (*apply)(Game &, u32, u32, u32)) {
    GT_FRAME(0x30u);
    if (static_cast<s32>(count) <= 0) return;
    GT_LOCAL(u32, holder, 0u);
    GT_LOCAL(u32, scratch, 4u);
    GT_LOCAL(Object_0881AFA0_1, built, 8u);
    mOrganizer_holder_from(game, &scratch, source);
    const u32 first = scratch;
    if (first == 0u) gt_core_null_object_check(game);
    const u32 container = func_088294D0(game, first);
    gt_core_holder_destroy(game, &scratch);
    create_car_parameter(game, &built, 0u);
    const u32 entry = word(game, entries);
    if (entry == 0u) gt_core_null_object_check(game);
    const u32 index = call_virtual(game, entry, 0x3Cu, {entry}).v0;
    apply(game, container, index, address_of(built));
    u32 other_index = 0u;
    if (static_cast<s32>(count) >= 2) {
        const u32 other = word(game, entries + 4u);
        if (other == 0u) gt_core_null_object_check(game);
        other_index = call_virtual(game, other, 0x30u, {other}).v0;
    }
    make_car_parameter_holder(game, address_of(holder), pointer_cast<Object_08857B24_1>(&built), other_index);
    const u32 made = holder;
    if (out != address_of(holder)) gt_core_holder_reset(game, out, made);
    gt_core_holder_destroy(game, &holder);
    release_info_and_object(game, &built);
}

} // namespace

// Leaves an entry: the shared container update ending in withdraw_entry_and_copy_car.
GT_FUNCTION(0x0882D9F8u, MOrganizer_leaveEntry, Void, (Game &game, u32 out, u32 source, u32 count, u32 entries)) {
    update_container(game, out, source, count, entries, with_words<withdraw_entry_and_copy_car>);
}

// Leaves a race: the shared container update ending in rebuild_entry_from_record.
GT_FUNCTION(0x0882E25Cu, MOrganizer_leaveRace, Void, (Game &game, u32 out, u32 source, u32 count, u32 entries)) {
    update_container(game, out, source, count, entries, with_words<rebuild_entry_from_record>);
}

} // namespace gt::game
