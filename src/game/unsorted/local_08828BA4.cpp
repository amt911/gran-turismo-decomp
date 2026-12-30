// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
#include "gt/functions/0882.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// The two-step property accessor (0x08828BA4 / 0x08828C8C): count > 0 writes a boolean from the source's virtual slot
// 0x3C through set_fn, else reads through get_fn into the output built by 0x08A97A6C.
void property_pair(Game &game, u32 out, u32 handle_source, u32 count, u32 source, u32 get_fn, u32 set_fn) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32[2], sp, 0u);
    mRaceOperator_holder_from(game, &sp[1], handle_source);
    const u32 object = sp[1];
    if (object == 0u) gt_core_null_object_check(game);
    const u32 holder = word(game, object + 0x14u);
    gt_core_holder_destroy(game, &sp[1]);
    if (static_cast<s32>(count) > 0) {
        const u32 node = word(game, source);
        if (node == 0u) gt_core_null_object_check(game);
        const u32 value = call_pointer(game, word(game, word(game, node) + 0x3Cu), {node}).v0;
        call_address(game, set_fn, {holder, value != 0u ? 1u : 0u});
    } else {
        const u32 value = call_address(game, get_fn, {holder}).v0;
        adhoc_new_bool_object(game, address_of(sp[0]), value);
        if (out != address_of(sp[0])) gt_core_holder_reset(game, out, sp[0]);
        gt_core_holder_destroy(game, &sp[0]);
    }
}

} // namespace

GT_FUNCTION(0x08828BA4u, MRaceOperator_expand_memory, Void, (Game &game, u32 out, u32 handle_source, u32 count, Ptr<Object_08828BA4_3> source)) {
    property_pair(game, out, handle_source, count, source, 0x0885C374u, 0x0885C368u);
}

} // namespace gt::game
