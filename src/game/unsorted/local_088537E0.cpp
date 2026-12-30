// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// attribute_accessor for mCarParameter_Gear9th only. The original's read path loads source with the word at sp+0 in the delay slot of
// its `beq` at 0x088538B4 (slot 0x088538B8), which runs on both branches, so source at the final 0x08A5B9EC call (0x088538C4)
// is that word whether or not 0x08A5BAD8 was called. attribute_accessor does not reload source, so this copy does.
u32 attribute_accessor_reload_a1(Game &game, u32 text, u32 source, u32 count, u32 holder, u32 field) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    if (static_cast<s32>(count) > 0) {
        GT_LOCAL(u32, handle, 8u);
        mCarParameter_holder_from(game, &handle, source);
        const u32 owner = handle;
        if (owner == 0u) gt_core_null_object_check(game);
        const u32 middle = func_08854678(game, owner);
        gt_core_holder_destroy(game, &handle);
        const u32 storage = CarParameter_selected_block_address(game, middle);
        const u32 subject = word(game, holder);
        if (subject == 0u) gt_core_null_object_check(game);
        const u32 vtable = word(game, subject);
        const u32 value = call_pointer(game, word(game, vtable + 0x3Cu), {subject}).v0;
        put16(game, storage + field, static_cast<u16>(value));
        return value;
    }
    GT_LOCAL(u32, handle, 4u);
    mCarParameter_holder_from(game, &handle, source);
    const u32 owner = handle;
    if (owner == 0u) gt_core_null_object_check(game);
    const u32 middle = func_08854678(game, owner);
    gt_core_holder_destroy(game, &handle);
    const u32 storage = get_selected_parameter_block(game, middle);
    const u32 value = u16_at(game, storage + field);
    adhoc_new_integer_object(game, address_of(local_0), value);
    if (text != address_of(local_0)) gt_core_holder_reset(game, text, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

} // namespace

GT_FUNCTION(0x088537E0u, mCarParameter_Gear9th, Word, (Game &game, u32 text, Ptr<Object_0881BF5C_2> source, u32 count, Ptr<Object_088537E0_3> holder)) {
    return attribute_accessor_reload_a1(game, text, source, count, holder, 0x11Au);
}

} // namespace gt::game
