// Structured rewrites of functions from 08ABA9D8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08ABA9D8 {

using namespace gt::game::structured;

namespace {

// The saved registers a callee may spill into its own frame: filled as the original holds them, put back on leaving.
struct KeptRegisters_r2260 {
    AllegrexContext &ctx;
    const u32 first, second, third;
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

// The float argument of a tail call.
static void set_float_argument_r2260(AllegrexContext &ctx, float value) { ctx.fpr[12] = value; }

// A NaN operand wins in the order of the asm: the first one, else the second one.
static bool nan_operand_r2260(float a, float b, float &result) {
    if (std::isnan(a)) { result = float_of(bits_of(a) | 0x00400000u); return true; }
    if (std::isnan(b)) { result = float_of(bits_of(b) | 0x00400000u); return true; }
    return false;
}
static float add_r2260(float a, float b) { float r; return nan_operand_r2260(a, b, r) ? r : a + b; }
static float subtract_r2260(float a, float b) { float r; return nan_operand_r2260(a, b, r) ? r : a - b; }
static float multiply_r2260(float a, float b) { float r; return nan_operand_r2260(a, b, r) ? r : psp_mul(a, b); }

// object->vtable[slot / 4](object, second); returns the second argument register as the callee leaves it.
static u32 virtual_keeping_second_r2260(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, u32 second) {
    const u32 table = word(rt, object);
    const u32 method = word(rt, table + slot);
    give_pair(ctx, method, table);
    return call_full(rt, ctx, method, {object, second}).a1;
}

} // namespace

// a1 points to a node whose +8 holds an object; if non-null, tail-calls the object's virtual slot +0x3C(object, node).
void func_08ABA9D8(Runtime &rt, AllegrexContext &ctx) {
    const u32 node = word(rt, argument(ctx, 1) + 8u);
    if (node == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 object = word(rt, node);
    const u32 method = word(rt, word(rt, object) + 0x3Cu);
    give(ctx, object);
    tail_call(ctx, method, {object, node});
}

// Advances the float level at object+0x25A0 by delta f12 against the up rate (+0x25A8) or down rate (+0x25AC), clamped to
// [0, 1]; returns the product of the floats at +0x2598, +0x259C, the level and +0x25A4.
void func_08AC4B78(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const float delta = float_argument(ctx, 0);
    float level;
    const float up_rate = float_at(rt, object + 0x25A8u);
    if (0.0f < up_rate) {
        const float step = multiply_r2260(up_rate, delta);
        const float raised = add_r2260(float_at(rt, object + 0x25A0u), step);
        if (!(1.0f <= raised)) {
            put_float(rt, object + 0x25A0u, raised);
            level = raised;
        } else {
            put_float(rt, object + 0x25A0u, raised);
            put_float(rt, object + 0x25A8u, 0.0f);
            put_float(rt, object + 0x25A0u, 1.0f);
            level = 1.0f;
        }
    } else {
        const float down_rate = float_at(rt, object + 0x25ACu);
        if (0.0f < down_rate) {
            const float step = multiply_r2260(down_rate, delta);
            const float lowered = subtract_r2260(float_at(rt, object + 0x25A0u), step);
            put_float(rt, object + 0x25A0u, lowered);
            if (!(lowered <= 0.0f)) {
                level = lowered;
            } else {
                put_float(rt, object + 0x25ACu, 0.0f);
                put_float(rt, object + 0x25A0u, 0.0f);
                put8(rt, object + 0x25B2u, 0u);
                level = 0.0f;
            }
        } else {
            level = float_at(rt, object + 0x25A0u);
        }
    }
    const float first = float_at(rt, object + 0x2598u);
    const float second = float_at(rt, object + 0x259Cu);
    const float last = float_at(rt, object + 0x25A4u);
    give_float(ctx, multiply_r2260(multiply_r2260(multiply_r2260(first, second), level), last));
}

// Feeds the motion of the object (a0): its target at +0x10 receives +0x1C * +0x20 and +0x1C * +0x24 (0x08AE0520,
// 0x08AE0620), the hook at 0x08CDFA84 gets 0.25 * +0x14, then tail-jumps to 0x08AE06B8(target, f12 = +0x18).
void func_08AD56AC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    u32 target;
    float last_value;
    {
        GuestFrame frame(ctx, 0x20u);
        const Saved saved(rt, ctx, frame, {{31u, 0x8u}, {16u, 0x0u}, {17u, 0x4u}});
        KeptRegisters_r2260 kept(ctx);
        put_float(rt, frame.at(0x10u), kept.callers_float());
        const float scale = float_at(rt, self + 0x1Cu);
        const float first = float_at(rt, self + 0x20u);
        target = word(rt, self + 0x10u);
        kept.hold_first(self);
        kept.hold_second(target);
        kept.hold_float(scale);
        call(rt, ctx, 0x08AE0520u, {target}, {psp_mul(scale, first)});
        call(rt, ctx, 0x08AE0620u, {target}, {psp_mul(scale, float_at(rt, self + 0x24u))});
        const u32 hook = word(rt, 0x08CDFA84u);
        const float amount = float_at(rt, self + 0x14u);
        give(ctx, 0x08CE0000u);
        call(rt, ctx, hook, {target}, {psp_mul(amount, 0.25f)});
        last_value = float_at(rt, self + 0x18u);
    }
    set_float_argument_r2260(ctx, last_value);
    tail_call(ctx, 0x08AE06B8u, {target});
}

// Hands the 16-bit value (argument 1) to 0x08B41E58 as signed, then tail-calls 0x08B3F4D0 on the sub-object at +0x8DC with it unsigned.
void func_08B41F70(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1) & 0xFFFFu;
    {
        GuestFrame frame(ctx, 0x10u);
        const Saved saved(rt, ctx, frame, {{17u, 0x4u}, {16u, 0x0u}, {31u, 0x8u}});
        KeptRegisters_r2260 kept(ctx);
        kept.hold_second(value);
        kept.hold_first(self);
        call(rt, ctx, 0x08B41E58u, {self, static_cast<u32>(static_cast<s16>(value))});
    }
    tail_call(ctx, 0x08B3F4D0u, {self + 0x8DCu, value});
}

// Forwards to the object held at a0+0x38: tail call of its virtual method at +0x124 (a null holder is reported to
// 0x08A5BB7C first). When that method is this function again, it repeats on the holder.
void func_08B86CA8(Runtime &rt, AllegrexContext &ctx) {
    u32 self = argument(ctx, 0);
    for (;;) {
        u32 holder, method;
        {
            GuestFrame frame(ctx, 0x10u);
            const Saved saved(rt, ctx, frame, {{31u, 0x4u}, {16u, 0x0u}});
            holder = word(rt, self + 0x38u);
            if (holder == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C97DC4u});
            method = word(rt, word(rt, holder) + 0x124u);
        }
        give(ctx, method);
        if (method != 0x08B86CA8u) {
            tail_call(ctx, method, {holder});
            return;
        }
        self = holder;
    }
}

// Slot update: the slot of the object a0 not picked by the byte at +0x25 takes the {value, block} pair at a1; the previous
// block loses a use, and then the use held by the given pair is dropped.
void func_08BA3EEC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    u32 block = 0u, table = 0u, second = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        const Saved saved(rt, ctx, frame, {{31u, 0xCu}, {18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}});
        KeptRegisters_r2260 kept(ctx);
        const u32 pick = u8_at(rt, object + 0x25u);
        block = word(rt, source + 4u);
        const u32 value = word(rt, source);
        second = value;
        const u32 slot = object + (1u - pick) * 8u + 0x14u;
        kept.hold_first(block);
        retain_block(rt, ctx, block);
        const u32 previous = word(rt, slot + 4u);
        put(rt, slot, value);
        kept.hold_third(slot + 4u);
        give(ctx, previous);
        if (block != previous) {
            retain_block(rt, ctx, block);
            const u32 old = word(rt, slot + 4u);
            kept.hold_second(old);
            if (old != 0u && count_down(rt, ctx, old + 4u)) {
                second = virtual_keeping_second_r2260(rt, ctx, old, 8u, second);
                if (count_down(rt, ctx, old + 8u)) second = virtual_keeping_second_r2260(rt, ctx, old, 0xCu, second);
            }
            put(rt, slot + 4u, block);
        }
        if (block == 0u || !count_down(rt, ctx, block + 4u)) return;
        second = virtual_keeping_second_r2260(rt, ctx, block, 8u, second);
        if (!count_down(rt, ctx, block + 8u)) return;
        table = word(rt, block);
        give(ctx, table);
    }
    tail_call(ctx, word(rt, table + 0xCu), {block, second});
}

} // namespace st_08ABA9D8
} // namespace gt::game

GT_DECOMP(0x08ABA9D8u, gt::game::st_08ABA9D8::func_08ABA9D8, gt::ReturnKind::Word);
GT_DECOMP(0x08AC4B78u, gt::game::st_08ABA9D8::func_08AC4B78, gt::ReturnKind::Float);
GT_DECOMP(0x08AD56ACu, gt::game::st_08ABA9D8::func_08AD56AC, gt::ReturnKind::Word);
GT_DECOMP(0x08B41F70u, gt::game::st_08ABA9D8::func_08B41F70, gt::ReturnKind::Word);
GT_DECOMP(0x08B86CA8u, gt::game::st_08ABA9D8::func_08B86CA8, gt::ReturnKind::Word);
GT_DECOMP(0x08BA3EECu, gt::game::st_08ABA9D8::func_08BA3EEC, gt::ReturnKind::Word);
