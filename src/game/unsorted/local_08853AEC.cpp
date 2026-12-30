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

// --- the attribute accessor family (0x088530C4 .. 0x08853AEC) --------------------------------------------------
// a0 = the text a read goes into, count = 0 to read and > 0 to write, a3 = a pointer to the holder of the object the
// attribute belongs to. Write: build a handle at sp+8 (0x088547C4, the string 0x08C9D3BC reports a missing one), take the
// object 0x08854678 hands out, ask 0x088A6608 for the attribute's storage, and store the holder's virtual +0x3C result
// (a halfword) in it with 0x08C9D394 reporting a missing holder. Read: the same through 0x088A65E8, the halfword goes to
// 0x08A85B1C (a0 = sp) and 0x08A5BAD8 assigns the text over a0. v0 = the virtual's result on the write path, else the
// last call's.
u32 attribute_accessor(Game &game, u32 text, u32 source, u32 count, u32 holder, u32 field) {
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
    // `lw source, 0(sp)` sits in the delay slot of the `beq` below, so source is loaded after the text is built and before the
    // test, and it stays in source for the final release (0x08A5B9EC) when the `beq` is taken. The release is called with
    // the caller's source as it is here (ctx.gpr[5] = spilled), as the original's source is on that path.
    const u32 spilled = local_0;
    if (text != address_of(local_0)) gt_core_holder_reset(game, text, spilled);
    return gt_core_holder_destroy(game, &local_0);
}

} // namespace

GT_FUNCTION(0x08853AECu, mCarParameter_FinalGearRatio, Word, (Game &game, u32 text, Ptr<Object_0881BF5C_2> source, u32 count, Ptr<Object_08853AEC_3> holder)) {
    return attribute_accessor(game, text, source, count, holder, 0x120u);
}

} // namespace gt::game
