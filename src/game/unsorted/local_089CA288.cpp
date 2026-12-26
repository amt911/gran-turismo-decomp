// Functions that share the helpers of this file.
#include "gt/functions/089C.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

void release_counted(Game &game, u32 text, u32 slot) {
    constexpr u32 kEmptyString = 0x08D74FD0u;
    const u32 header = text - 0xCu;
    if (header == kEmptyString) return;
    const s32 count = static_cast<s32>(func_08B60804(game, text - 4u, 0xFFFFFFFFu));
    if (count <= 0) func_08B8542C(game, header);
}

} // namespace

// 0x089CA288 (a0 = this, a1 = pointer to an object, a2, a3): makes a frame string from (a2, a3) (0x089C8818), a handle block from it
// (0x08A69654, 0x08A5BC20(0x38, 4), 0x08A7E914, 0x08A76AB4 into frame + 0x10, 0x08A69D68) and, between 0x089C843C(this) and 0x089C83A4(this), lets
// 0x089C9CE4(string, object) accept it: then both the object's and the member +0x3C's handles get 0x08A7CE50, the object's virtual slots 0x12C and
// 0x130 run and 0x08A7DE18(member, 0x08A7BCC0(handle)) ends. v0 = 1 when accepted, else 0.
GT_FUNCTION(0x089CA288u, func_089CA288, Void, (Game &game, u32 self, u32 holder, u32 a2, u32 a3)) {
    Frame frame(game, 0x40u);
    const u32 text = frame.at(0xCu);
    const u32 handle_slot = frame.at(0x10u);
    func_089C8818(game, text, a2, a3);
    func_08A69654(game, frame.at(4u), text);
    const u32 block = func_08A5BC20(game, 0x38u, 4u);
    func_08A7E914(game, block, frame.at(4u));
    put(game, frame.at(8u), block);
    func_08A76AB4(game, handle_slot, frame.at(8u));
    func_08A69D68(game, frame.at(4u));
    func_089C843C(game, self);
    if (func_089C9CE4(game, text, holder) != 0u) {
        u32 handle = word(game, handle_slot);
        if (handle == 0u) gt_core_null_object_check(game);
        func_08A7CE50(game, handle, holder);
        u32 member = word(game, self + 0x3Cu);
        if (member == 0u) gt_core_null_object_check(game);
        func_08A7CE50(game, member, handle_slot);
        u32 object = word(game, holder);
        if (object == 0u) gt_core_null_object_check(game);
        call_virtual(game, object, 0x12Cu, {object});
        object = word(game, holder);
        if (object == 0u) gt_core_null_object_check(game);
        call_virtual(game, object, 0x130u, {object});
        member = word(game, self + 0x3Cu);
        if (member == 0u) gt_core_null_object_check(game);
        handle = word(game, handle_slot);
        if (handle == 0u) gt_core_null_object_check(game);
        func_08A7DE18(game, member, func_08A7BCC0(game, handle));
    }
    func_089C83A4(game, self);
    gt_core_holder_destroy(game, handle_slot);
    release_counted(game, word(game, text), frame.at(0u));
}

} // namespace gt::game
