// Structured rewrites of functions from 08ABA9D8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08A5.hpp"
#include "gt/types/08AB.hpp"
#include "gt/types/08AC.hpp"
#include "gt/types/08B8.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08ABA9D8 {

using namespace gt::game::structured;

namespace {

// The saved registers a callee may spill into its own frame: filled as the original holds them, put back on leaving.
struct KeptRegisters_r2260 {
    AllegrexContext &ctx;
    const u32 first;
    const u32 second;
    const u32 third;
    const float kept_float;
    explicit KeptRegisters_r2260(AllegrexContext &c)
        : ctx(c), first(c.gpr[16]), second(c.gpr[17]), third(c.gpr[18]), kept_float(c.fpr[20]) {}
    ~KeptRegisters_r2260() {
        ctx.gpr[16] = first;
        ctx.gpr[17] = second;
        ctx.gpr[18] = third;
        ctx.fpr[20] = kept_float;
    }
    void hold_first(u32 value) { ctx.gpr[16] = value; }
    void hold_second(u32 value) { ctx.gpr[17] = value; }
    void hold_third(u32 value) { ctx.gpr[18] = value; }
    void hold_float(float value) { ctx.fpr[20] = value; }
    float callers_float() const { return kept_float; }
};

// A NaN operand wins in the order of the asm: the first one, else the second one.
static bool nan_operand_r2260(float a, float b, float &result) {
    if (std::isnan(a)) { result = float_of(bits_of(a) | 0x00400000u); return true; }
    if (std::isnan(b)) { result = float_of(bits_of(b) | 0x00400000u); return true; }
    return false;
}
static float add_r2260(float a, float b) { float r; return nan_operand_r2260(a, b, r) ? r : a + b; }
static float subtract_r2260(float a, float b) { float r; return nan_operand_r2260(a, b, r) ? r : a - b; }
static float multiply_r2260(float a, float b) { float r; return nan_operand_r2260(a, b, r) ? r : psp_mul(a, b); }

} // namespace

} // namespace st_08ABA9D8
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08ABA9D8;

// entry points to a node whose +8 holds an object; if non-null, tail-calls the object's virtual slot +0x3C(object, node).
GT_FUNCTION(0x08ABA9D8u, Class_08CD6018_forward_entry_to_owner, Word, (Game &game, Ptr<Object_08ABA43C>, Ptr<Object_08ABA9D8_1> entry)) {
    const Ptr<Object_08ABA9D8_node> node = entry->f8;
    if (node == 0u) {
        return 0u;
    }
    const Ptr<Object_08ABA9D8_object> object = node->f0;
    const u32 method = object->f0->f3C;
    low_word_before(game, object);
    return call_address(game, method, {object, node}).v0;
}

// Advances the float level at object+0x25A0 by delta f12 against the up rate (+0x25A8) or down rate (+0x25AC), clamped to
// [0, 1]; returns the product of the floats at +0x2598, +0x259C, the level and +0x25A4.
GT_FUNCTION(0x08AC4B78u, update_fade_level, Void, (Game &game, Ptr<Object_08AC4B78> object, float delta)) {
    float level;
    const float up_rate = object->up_rate;
    if (0.0f < up_rate) {
        const float step = multiply_r2260(up_rate, delta);
        const float raised = add_r2260(object->fade_level, step);
        if (!(1.0f <= raised)) {
            object->fade_level = raised;
            level = raised;
        } else {
            object->fade_level = raised;
            object->up_rate = 0.0f;
            object->fade_level = 1.0f;
            level = 1.0f;
        }
    } else {
        const float down_rate = object->down_rate;
        if (0.0f < down_rate) {
            const float step = multiply_r2260(down_rate, delta);
            const float lowered = subtract_r2260(object->fade_level, step);
            object->fade_level = lowered;
            if (!(lowered <= 0.0f)) {
                level = lowered;
            } else {
                object->down_rate = 0.0f;
                object->fade_level = 0.0f;
                object->f25B2 = 0u;
                level = 0.0f;
            }
        } else {
            level = object->fade_level;
        }
    }
    const float first = object->f2598;
    const float second = object->f259C;
    const float last = object->last_value;
    (void)(multiply_r2260(multiply_r2260(multiply_r2260(first, second), level), last));
}

// Forwards to the object held at a0+0x38: tail call of its virtual method at +0x124 (a null holder is reported to
// 0x08A5BB7C first). When that method is this function again, it repeats on the holder.
GT_FUNCTION(0x08B86CA8u, stArray_forward_to_held_object, Word, (Game &game, Ptr<stArray> self)) {
    for (;;) {
        u32 holder;
        u32 method;
        {
            GT_FRAME(0x10u);
            const Saved saved(game.rt, game.ctx, frame, {{31u, 0x4u}, {16u, 0x0u}});
            holder = self->holder;
            if (holder == 0u) gt_core_null_object_check(game);
            method = Ptr<stArray>(holder)->method_table->f124;
        }
        if (method != 0x08B86CA8u) {
            return call_pointer(game, method, {holder}).v0;
        }
        self = holder;
    }
}

} // namespace gt::game

