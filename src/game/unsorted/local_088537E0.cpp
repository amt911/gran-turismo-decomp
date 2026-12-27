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

// attribute_accessor for func_088537E0 only. The original's read path loads a1 with the word at sp+0 in the delay slot of
// its `beq` at 0x088538B4 (slot 0x088538B8), which runs on both branches, so a1 at the final 0x08A5B9EC call (0x088538C4)
// is that word whether or not 0x08A5BAD8 was called. attribute_accessor does not reload a1, so this copy does.
u32 attribute_accessor_reload_a1(Game &game, u32 text, u32 a1, u32 a2, u32 holder, u32 field) {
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
    if (text != frame.at(0u)) gt_core_holder_reset(game, text, word(game, frame.at(0u)));
    return gt_core_holder_destroy(game, frame.at(0u));
}

} // namespace

GT_FUNCTION(0x088537E0u, func_088537E0, Word, (Game &game, u32 text, Ptr<Object_0881BF5C_2> a1, u32 a2, Ptr<Object_088537E0_3> holder)) {
    return attribute_accessor_reload_a1(game, text, a1, a2, holder, 0x11Au);
}

} // namespace gt::game
