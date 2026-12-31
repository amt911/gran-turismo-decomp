// Structured rewrites of functions from 0881F5CC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0884.hpp"
#include "gt/types/0885.hpp"
#include "gt/functions/0884.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0881F5CC_r319 {

using namespace gt::game::structured;

namespace {

// Puts the frame pointer ($fp = $sp) where callees save or read it, and gives the caller's back on the way out.
class FramePointer_r319 {
public:
    FramePointer_r319(AllegrexContext &ctx, u32 value) : ctx_(ctx), entry_(ctx.gpr[30]) { ctx.gpr[30] = value; }
    ~FramePointer_r319() { ctx_.gpr[30] = entry_; }

private:
    AllegrexContext &ctx_;
    u32 entry_;
};

// s0-s3 as the original holds them across its calls (callees spill them, and the spills can be copied out of the stack).
class CalleeSaved_r319 {
public:
    explicit CalleeSaved_r319(AllegrexContext &ctx) : ctx_(ctx) {
        for (u32 i = 0u; i < 4u; ++i) entry_[i] = ctx.gpr[16u + i];
    }
    ~CalleeSaved_r319() {
        for (u32 i = 0u; i < 4u; ++i) ctx_.gpr[16u + i] = entry_[i];
    }
    void set(u32 index, u32 value) { ctx_.gpr[16u + index] = value; }

private:
    AllegrexContext &ctx_;
    u32 entry_[4];
};

} // namespace

} // namespace st_0881F5CC_r319
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_0881F5CC_r319;

// a0 = unused, a2 = count, a3 = pointer to a pair of object pointers. Does nothing when count < 2; otherwise queries
// virtual slot 0x3C on both objects and passes the two values, with a skill id fetched through a temporary holder,
// to guest::set_ai_skill.
GT_FUNCTION(0x0884D6A0u, MCarDriverParameter_setAISkill, Void, (Game &game, u32, u32 source, u32 count, Ptr<Object_0884D6A0_3> pair)) {
    GT_FRAME(0x30u);
    if (signed_of(count) < 2) return;
    GT_LOCAL(u32, slot, 0u);
    mCarDriverParameter_holder_from(game, &slot, source);
    const u32 handle = slot;
    if (handle == 0u) gt_core_null_object_check(game);
    const Ptr<Object_0889722C> skill = func_0884D3D8(game, handle);
    gt_core_holder_destroy(game, &slot);
    const u32 first = pair->f0;
    if (first == 0u) gt_core_null_object_check(game);
    const u32 first_value = call_virtual(game, first, 0x3Cu, {first}).v0;
    const u32 second = pair->f4;
    if (second == 0u) gt_core_null_object_check(game);
    const u32 second_value = call_virtual(game, second, 0x3Cu, {second}).v0;
    CarDriverParameter_set_ai_skill(game, skill, first_value, second_value);
}

// a0 = text holder, count = direction (> 0 writes), a3 = object holder. Reads or writes the u16 at +0x136 of the
// object returned by 0x088A6608 (write) or 0x088A65E8 (read) through a virtual slot-0x3C value or an integer object.
GT_FUNCTION(0x08851A6Cu, mCarParameter_RearRideheight, Word, (Game &game, u32 text, Ptr<Object_0881BF5C_2> source, u32 count, Ptr<Object_08851A6C_3> holder)) {
    GT_FRAME(0x20u);
    if (signed_of(count) > 0) {
        GT_LOCAL(u32, handle, 8u);
        mCarParameter_holder_from(game, &handle, source);
        const Ptr<Object_0881B068> owner = handle;
        if (owner == 0u) gt_core_null_object_check(game);
        const u32 container = func_08854678(game, owner);
        gt_core_holder_destroy(game, &handle);
        const Ptr<Object_08851A6C_object> object = CarParameter_selected_block_address(game, container);
        const u32 subject = holder->rear_ride_height;
        if (subject == 0u) gt_core_null_object_check(game);
        const u32 value = call_virtual(game, subject, 0x3Cu, {subject}).v0;
        const u32 result = value;
        object->f136 = value;
        return result;
    }
    GT_LOCAL(u32, handle, 4u);
    mCarParameter_holder_from(game, &handle, source);
    const Ptr<Object_0881B068> owner = handle;
    if (owner == 0u) gt_core_null_object_check(game);
    const u32 container = func_08854678(game, owner);
    gt_core_holder_destroy(game, &handle);
    const Ptr<Object_08851A6C_object_v2> object = get_selected_parameter_block(game, container);
    const u32 value = object->f136;
    GT_LOCAL(u32, buffer, 0u);
    adhoc_new_integer_object(game, address_of(buffer), value);
    const u32 temporary = buffer;
    if (text != address_of(buffer)) gt_core_holder_reset(game, text, temporary);
    return gt_core_holder_destroy(game, &buffer);
}

} // namespace gt::game
