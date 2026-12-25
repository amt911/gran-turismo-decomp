// Structured rewrites of functions from 08847B38 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08847B38 {

using namespace gt::game::structured;

namespace {

// Ordered FPU add/sub that keeps the first NaN operand quieted, as the guest add.s/sub.s does.
static float add_ordered_r3209(float a, float b) {
    if (std::isnan(a)) return std::bit_cast<float>(std::bit_cast<u32>(a) | 0x00400000u);
    if (std::isnan(b)) return std::bit_cast<float>(std::bit_cast<u32>(b) | 0x00400000u);
    return a + b;
}
static float sub_ordered_r3209(float a, float b) {
    if (std::isnan(a)) return std::bit_cast<float>(std::bit_cast<u32>(a) | 0x00400000u);
    if (std::isnan(b)) return std::bit_cast<float>(std::bit_cast<u32>(b) | 0x00400000u);
    return a - b;
}

// A virtual call: v1 = the vtable (object[0]), v0 = vtable[slot], then the callee leaves v0/v1/f0.
static GuestResult call_method_r3209(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot,
                                     std::initializer_list<u32> arguments,
                                     std::initializer_list<float> floats = {}) {
    const u32 table = word(rt, object);
    const u32 function = word(rt, table + slot);
    ctx.gpr[3] = table;
    ctx.gpr[2] = function;
    return call_full(rt, ctx, function, arguments, floats);
}

// The callee-saved registers as the original holds them across its calls (some callees store or read them),
// restored on exit; f20/f21 are included because the original saves and reuses them.
struct KeptRegisters_r3209 {
    AllegrexContext &ctx;
    u32 before[10];
    float before_f20;
    float before_f21;
    explicit KeptRegisters_r3209(AllegrexContext &context) : ctx(context) {
        for (unsigned i = 0u; i < 8u; ++i) before[i] = ctx.gpr[16u + i];
        before[8] = ctx.gpr[30];
        before[9] = ctx.gpr[31];
        before_f20 = ctx.fpr[20];
        before_f21 = ctx.fpr[21];
    }
    ~KeptRegisters_r3209() {
        for (unsigned i = 0u; i < 8u; ++i) ctx.gpr[16u + i] = before[i];
        ctx.gpr[30] = before[8];
        ctx.gpr[31] = before[9];
        ctx.fpr[20] = before_f20;
        ctx.fpr[21] = before_f21;
    }
    KeptRegisters_r3209(const KeptRegisters_r3209 &) = delete;
    KeptRegisters_r3209 &operator=(const KeptRegisters_r3209 &) = delete;
    void saved(unsigned n, u32 value) { ctx.gpr[16u + n] = value; }  // $s0 + n
    void frame_pointer(u32 value) { ctx.gpr[30] = value; }
    void link(u32 return_address) { ctx.gpr[31] = return_address; }
    void spill_floats(Runtime &rt, const GuestFrame &frame) {
        put_float(rt, frame.at(0x20u), before_f20);
        put_float(rt, frame.at(0x24u), before_f21);
    }
    void set_f20(float value) { ctx.fpr[20] = value; }
    void set_f21(float value) { ctx.fpr[21] = value; }
};

} // namespace

// Advances the float window of a control state one 40-byte entry up or down and queues the new entry through 0x088CC988.
// Arguments: state, object with a +0x18 method, id, mode, extra argument for the queue calls, stepper.
void func_088CCE44(Runtime &rt, AllegrexContext &ctx) {
    const u32 state = argument(ctx, 0);
    const u32 object = argument(ctx, 1);
    const u32 id = argument(ctx, 2);
    u32 mode = argument(ctx, 3);
    const u32 extra = argument(ctx, 4);
    const u32 stepper = argument(ctx, 5);
    {
        GuestFrame frame(ctx, 0x30u);
        const SavedAndReloaded callers(rt, ctx, frame,
            {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu},
             {20u, 0x10u}, {21u, 0x14u}, {22u, 0x18u}, {31u, 0x1Cu}});
        KeptRegisters_r3209 kept(ctx);
        kept.spill_floats(rt, frame);
        kept.saved(0, state);
        kept.saved(2, stepper);
        kept.saved(3, id);
        kept.saved(4, mode);
        kept.saved(5, object);
        kept.saved(6, extra);

        u32 controller = word(rt, state + 0x63Cu);
        if (controller == 0u) return;

        kept.link(0x088CCEA0u);
        const float current = call_method_r3209(rt, ctx, controller, 0x14u,
            {controller, object, id, mode, extra, stepper, argument(ctx, 6), argument(ctx, 7)}).f0;
        kept.set_f20(current);
        const float half = psp_mul(current, 0.5f);
        kept.set_f21(half);
        give_float(ctx, 0.5f);

        controller = word(rt, state + 0x63Cu);
        kept.link(0x088CCEC4u);
        const u32 probe = call_method_r3209(rt, ctx, controller, 0x18u, {controller, mode}).v0;
        if (probe == 0u) {
            controller = word(rt, state + 0x63Cu);
            kept.link(0x088CCEE0u);
            const u32 retry = call_method_r3209(rt, ctx, controller, 0x18u, {controller, 6u}).v0;
            kept.saved(4, 6u);
            mode = 6u;
            if (retry == 0u) return;
        }

        u32 changed = 0u;
        if (word(rt, state + 0x30u) != mode) {
            put(rt, state + 0x30u, mode);
            changed = 1u;
        }
        if (word(rt, state + 0x2Cu) != id) {
            put(rt, state + 0x2Cu, id);
            changed = 1u;
        }
        kept.saved(1, changed);
        kept.link(0x088CCF24u);
        const u32 stepped = call_method_r3209(rt, ctx, stepper, 0x20u, {stepper, id}).v0;
        if (stepped == 0u) return;
        const u32 next_stepper = stepped;
        kept.saved(2, next_stepper);

        if (changed != 0u || u8_at(rt, state + 0x634u) != 0u) {
            kept.link(0x088CCF48u);
            call(rt, ctx, guest::heap_lock, {state});
            kept.link(0x088CCF58u);
            call(rt, ctx, 0x088CCBCCu, {state, object, extra});
            put8(rt, state + 0x634u, 0u);
            kept.link(0x088CCF64u);
            call(rt, ctx, guest::heap_unlock, {state});
        }

        kept.link(0x088CCF78u);
        const u32 found = call_method_r3209(rt, ctx, object, 0x18u,
                                            {object, word(rt, state + 0x2Cu)}).v0;
        if (found == 0u) return;
        kept.link(0x088CCF90u);
        const float window = call_method_r3209(rt, ctx, found, 0x50u, {found}).f0;

        const float high = float_at(rt, state + 0x5E8u);
        const float width = float_at(rt, state + 0x608u);
        const float upper = add_ordered_r3209(high, width);
        const float lower = sub_ordered_r3209(high, width);
        float value = window;
        if (add_ordered_r3209(half, window) < upper) {
            value = add_ordered_r3209(value, current);
            give_float(ctx, width);
        } else {
            const float reach_low = add_ordered_r3209(half, lower);
            if (reach_low < value) value = sub_ordered_r3209(value, current);
            give_float(ctx, reach_low);
        }

        if (upper <= value) {
            kept.link(0x088CCFE8u);
            call(rt, ctx, guest::heap_lock, {state});
            const float delta = float_at(rt, state + 0x608u);
            const u32 index = word(rt, state + 0x5D8u);
            const float sample = float_at(rt, state + index * 40u + 0x3Cu);
            const float e0 = add_ordered_r3209(float_at(rt, state + 0x5E0u), delta);
            const float e1 = add_ordered_r3209(delta, float_at(rt, state + 0x5E4u));
            const float e2 = add_ordered_r3209(float_at(rt, state + 0x5E8u), delta);
            put_float(rt, state + 0x5E0u, e0);
            put_float(rt, state + 0x5E4u, e1);
            put_float(rt, state + 0x5E8u, e2);
            put(rt, state + 0x5D8u, index + 1u);
            const u32 next_count = word(rt, state + 0x5DCu) + 1u;
            put(rt, state + 0x5DCu, next_count);
            kept.set_f20(sample);
            give_float(ctx, delta);
            give(ctx, next_count);
            kept.link(0x088CD044u);
            call(rt, ctx, 0x088CBEB0u, {state, index + 1u});
            kept.link(0x088CD06Cu);
            const GuestResult queued = call_full(rt, ctx, 0x088CC988u,
                {state, mode, 0u, word(rt, state + 0x5D8u), word(rt, state + 0x5F0u),
                 word(rt, state + 0x5F4u), extra},
                {float_at(rt, state + 0x5E0u), sample});
            const u32 next = state + word(rt, state + 0x5DCu) * 40u;
            put(rt, state + 0x5F0u, queued.v0);
            put(rt, state + 0x5F4u, queued.v1);
            put(rt, state + 0x5F8u, word(rt, next + 0x50u));
            put(rt, state + 0x5FCu, word(rt, next + 0x54u));
            put8(rt, state + 0x635u, 1u);
            kept.link(0x088CD0A8u);
            call(rt, ctx, guest::heap_unlock, {state});
        } else if (value < lower) {
            kept.link(0x088CD0C8u);
            call(rt, ctx, guest::heap_lock, {state});
            const float delta = float_at(rt, state + 0x608u);
            const u32 index = word(rt, state + 0x5DCu);
            const float sample = float_at(rt, state + index * 40u + 0x3Cu);
            const float e0 = sub_ordered_r3209(float_at(rt, state + 0x5E0u), delta);
            const float e1 = sub_ordered_r3209(float_at(rt, state + 0x5E4u), delta);
            const float e2 = sub_ordered_r3209(float_at(rt, state + 0x5E8u), delta);
            const u32 position = word(rt, state + 0x5D8u) - 1u;
            put_float(rt, state + 0x5E0u, e0);
            put_float(rt, state + 0x5E4u, e1);
            put_float(rt, state + 0x5E8u, e2);
            put(rt, state + 0x5D8u, position);
            put(rt, state + 0x5DCu, index - 1u);
            kept.set_f20(sample);
            give_float(ctx, delta);
            give(ctx, state + index * 40u);
            kept.link(0x088CD124u);
            call(rt, ctx, 0x088CBEB0u, {state, index - 1u, position});
            const u32 entry = state + word(rt, state + 0x5D8u) * 40u;
            const u32 low_prev = word(rt, state + 0x5F8u);
            const u32 high_prev = word(rt, state + 0x5FCu);
            const u32 entry_high = word(rt, entry + 0x54u);
            put(rt, state + 0x5F0u, word(rt, entry + 0x50u));
            put(rt, state + 0x5F4u, entry_high);
            kept.link(0x088CD170u);
            const GuestResult queued = call_full(rt, ctx, 0x088CC988u,
                {state, mode, 0u, word(rt, state + 0x5DCu), low_prev, high_prev, extra, entry_high},
                {float_at(rt, state + 0x5E4u), sample});
            put(rt, state + 0x5F8u, queued.v0);
            put(rt, state + 0x5FCu, queued.v1);
            put8(rt, state + 0x635u, 1u);
            kept.link(0x088CD188u);
            call(rt, ctx, guest::heap_unlock, {state});
        }

        kept.link(0x088CD190u);
        call(rt, ctx, guest::heap_lock, {state});
        kept.link(0x088CD1A4u);
        call(rt, ctx, 0x088CB7F0u, {state, object, next_stepper, extra});
    }
    tail_call(ctx, guest::heap_unlock, {state});
}

} // namespace st_08847B38
} // namespace gt::game

GT_DECOMP(0x088CCE44u, gt::game::st_08847B38::func_088CCE44, gt::ReturnKind::Word);
