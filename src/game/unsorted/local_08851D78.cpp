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
// a0 = the text a read goes into, a2 = 0 to read and > 0 to write, a3 = a pointer to the holder of the object the
// attribute belongs to, a1 unused. Write: 0x088547C4 builds a handle at frame + 8 (0x08C9D3BC reports a missing one),
// 0x08854678 hands out the container, 0x088A6608 the object, and the virtual +0x3C of the holder's object supplies the
// value stored in the field; v0 = that value. Read: the same through 0x088A65E8, the field is appended to a temporary
// text at frame + 0 by 0x08A85B1C, assigned over a0 by 0x08A5BAD8 when a0 is not that temporary, and released by
// 0x08A5B9EC; v0 = the release's result.
u32 attribute_accessor(Game &game, u32 text, u32 a1, u32 a2, u32 holder, u32 field, bool half, bool a1_is_temporary = false) {
    Frame frame(game, 0x20u);
    if (static_cast<s32>(a2) > 0) {
        const u32 handle = frame.at(8u);
        func_088547C4(game, handle, a1);
        const u32 owner = word(game, handle);
        if (owner == 0u) gt_core_null_object_check(game);
        const u32 container = func_08854678(game, owner);
        gt_core_holder_destroy(game, handle);
        const u32 object = CarParameter_selected_block_address(game, container);
        const u32 subject = word(game, holder);
        if (subject == 0u) gt_core_null_object_check(game);
        const u32 value = call_pointer(game, word(game, word(game, subject) + 0x3Cu), {subject}).v0;
        if (half) put16(game, object + field, static_cast<u16>(value));
        else put8(game, object + field, static_cast<u8>(value));
        return value;
    }
    const u32 handle = frame.at(4u);
    func_088547C4(game, handle, a1);
    const u32 owner = word(game, handle);
    if (owner == 0u) gt_core_null_object_check(game);
    const u32 container = func_08854678(game, owner);
    gt_core_holder_destroy(game, handle);
    const u32 object = func_088A65E8(game, container);
    const u32 value = half ? u16_at(game, object + field) : u8_at(game, object + field);
    adhoc_new_integer_object(game, frame.at(0u), value);
    const u32 temporary = word(game, frame.at(0u));
    // The asm loads the temporary into a1 in the delay slot of the branch below, so the final call sees it in a1 on
    // both paths. Only func_08851D78 needs this (its final call is the one that reads a1).
    if (text != frame.at(0u)) gt_core_holder_reset(game, text, temporary);
    return gt_core_holder_destroy(game, frame.at(0u));
}

} // namespace

GT_FUNCTION(0x08851D78u, func_08851D78, Word, (Game &game, u32 text, Ptr<Object_0881BF5C_2> a1, u32 a2, Ptr<Object_08851D78_3> holder)) {
    return attribute_accessor(game, text, a1, a2, holder, 0x13Eu, false, true);
}

} // namespace gt::game
