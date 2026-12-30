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

// --- the attribute accessors (one per field) ---
// a0 = the text a read goes into, count = 0 to read and > 0 to write, a3 = a pointer to the holder of the object the
// attribute belongs to, source unused. Write: 0x088547C4 builds a handle at frame + 8 (0x08C9D3BC reports a missing one),
// 0x08854678 hands out the container, 0x088A6608 the object, and the virtual +0x3C of the holder's object supplies the
// value stored in the field; v0 = that value. Read: the same through 0x088A65E8, the field is appended to a temporary
// text at frame + 0 by 0x08A85B1C, assigned over a0 by 0x08A5BAD8 when a0 is not that temporary, and released by
// 0x08A5B9EC; v0 = the release's result.
u32 attribute_accessor(Game &game, u32 text, u32 source, u32 count, u32 holder, u32 field, bool half, bool a1_is_temporary = false) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    if (static_cast<s32>(count) > 0) {
        GT_LOCAL(u32, handle, 8u);
        mCarParameter_holder_from(game, &handle, source);
        const u32 owner = handle;
        if (owner == 0u) gt_core_null_object_check(game);
        const u32 container = func_08854678(game, owner);
        gt_core_holder_destroy(game, &handle);
        const u32 object = CarParameter_selected_block_address(game, container);
        const u32 subject = word(game, holder);
        if (subject == 0u) gt_core_null_object_check(game);
        const u32 value = call_pointer(game, word(game, word(game, subject) + 0x3Cu), {subject}).v0;
        if (half) put16(game, object + field, static_cast<u16>(value));
        else put8(game, object + field, static_cast<u8>(value));
        return value;
    }
    GT_LOCAL(u32, handle, 4u);
    mCarParameter_holder_from(game, &handle, source);
    const u32 owner = handle;
    if (owner == 0u) gt_core_null_object_check(game);
    const u32 container = func_08854678(game, owner);
    gt_core_holder_destroy(game, &handle);
    const u32 object = get_selected_parameter_block(game, container);
    const u32 value = half ? u16_at(game, object + field) : u8_at(game, object + field);
    adhoc_new_integer_object(game, address_of(local_0), value);
    const u32 temporary = local_0;
    // The asm loads the temporary into source in the delay slot of the branch below, so the final call sees it in source on
    // both paths. Only mCarParameter_FrontDamperF1B needs this (its final call is the one that reads source).
    if (text != address_of(local_0)) gt_core_holder_reset(game, text, temporary);
    return gt_core_holder_destroy(game, &local_0);
}

} // namespace

GT_FUNCTION(0x08851D78u, mCarParameter_FrontDamperF1B, Word, (Game &game, u32 text, Ptr<Object_0881BF5C_2> source, u32 count, Ptr<Object_08851D78_3> holder)) {
    return attribute_accessor(game, text, source, count, holder, 0x13Eu, false, true);
}

} // namespace gt::game
