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
// a0 = the text a read goes into, a2 = 0 to read and > 0 to write, a3 = a pointer to the holder of the object the
// attribute belongs to. Write: build a handle at sp+8 (0x088547C4, the string 0x08C9D3BC reports a missing one), take the
// object 0x08854678 hands out, ask 0x088A6608 for the attribute's storage, and store the holder's virtual +0x3C result
// (a halfword) in it with 0x08C9D394 reporting a missing holder. Read: the same through 0x088A65E8, the halfword goes to
// 0x08A85B1C (a0 = sp) and 0x08A5BAD8 assigns the text over a0. v0 = the virtual's result on the write path, else the
// last call's.
u32 attribute_accessor(Game &game, u32 text, u32 a1, u32 a2, u32 holder, u32 field) {
    Frame frame(game, 0x20u);
    if (static_cast<s32>(a2) > 0) {
        const u32 handle = frame.at(8u);
        func_088547C4(game, handle, a1);
        const u32 owner = word(game, handle);
        if (owner == 0u) gt_core_null_object_check(game);
        const u32 middle = func_08854678(game, owner);
        gt_core_holder_destroy(game, handle);
        const u32 storage = CarParameter_selected_block_address(game, middle);
        const u32 subject = word(game, holder);
        if (subject == 0u) gt_core_null_object_check(game);
        const u32 vtable = word(game, subject);
        const u32 value = call_pointer(game, word(game, vtable + 0x3Cu), {subject}).v0;
        put16(game, storage + field, static_cast<u16>(value));
        return value;
    }
    const u32 handle = frame.at(4u);
    func_088547C4(game, handle, a1);
    const u32 owner = word(game, handle);
    if (owner == 0u) gt_core_null_object_check(game);
    const u32 middle = func_08854678(game, owner);
    gt_core_holder_destroy(game, handle);
    const u32 storage = func_088A65E8(game, middle);
    const u32 value = u16_at(game, storage + field);
    adhoc_new_integer_object(game, frame.at(0u), value);
    // `lw a1, 0(sp)` sits in the delay slot of the `beq` below, so a1 is loaded after the text is built and before the
    // test, and it stays in a1 for the final release (0x08A5B9EC) when the `beq` is taken. The release is called with
    // the caller's a1 as it is here (ctx.gpr[5] = spilled), as the original's a1 is on that path.
    const u32 spilled = word(game, frame.at(0u));
    if (text != frame.at(0u)) gt_core_holder_reset(game, text, spilled);
    return gt_core_holder_destroy(game, frame.at(0u));
}

} // namespace

GT_FUNCTION(0x08853AECu, func_08853AEC, Word, (Game &game, u32 text, Ptr<Object_0881BF5C_2> a1, u32 a2, Ptr<Object_08853AEC_3> holder)) {
    return attribute_accessor(game, text, a1, a2, holder, 0x120u);
}

} // namespace gt::game
