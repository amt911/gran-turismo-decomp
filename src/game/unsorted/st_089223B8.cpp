// Structured rewrites of functions from 089223B8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089223B8 {

using namespace gt::game::structured;

namespace {

// A virtual call whose answer is the float in f0.
static float virtual_float_r223(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments,
                                std::initializer_list<float> floats = {}) {
    return call_float(rt, ctx, word(rt, word(rt, object) + slot), arguments, floats);
}

// The record lookup writes past its buffer in a 0x20-byte frame, over the slots holding the saved registers s0-s2: the
// original then gives its caller whatever those slots hold.
static void reload_saved_slots_r223(Runtime &rt, AllegrexContext &ctx, u32 slots) {
    for (u32 i = 0u; i < 3u; ++i) ctx.gpr[16u + i] = word(rt, slots + 4u * i);
}

// s0, which the callees inherit and may hand back changed.
static void set_s0_r223(AllegrexContext &ctx, u32 value) { ctx.gpr[16] = value; }
static u32 get_s0_r223(const AllegrexContext &ctx) { return ctx.gpr[16]; }

// The float argument of a tail call.
static void set_f12_r223(AllegrexContext &ctx, float value) { ctx.fpr[12] = value; }

} // namespace

// (a0 = this, a1 = value): 0x08927120(this) answers an object whose slot 0x24 is called on it; the result goes with value to
// 0x08B4E734. When the byte at this + 0x2107 is set, 0x08B4F47C(value, f12 = pi / 2) is a tail call; otherwise returns the byte.
void func_08927A0C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    u32 flag = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        const Saved saved(rt, ctx, frame, {{31u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}});
        const u32 object = call(rt, ctx, 0x08927120u, {self});
        const u32 result = call_virtual(rt, ctx, object, 0x24u, {object});
        call(rt, ctx, 0x08B4E734u, {value, result});
        flag = u8_at(rt, self + 0x2107u);
        give(ctx, flag);
    }
    if (flag != 0u) {
        set_f12_r223(ctx, float_of(0x3FC90FDBu));
        tail_call(ctx, 0x08B4F47Cu, {value});
    }
}

} // namespace st_089223B8
} // namespace gt::game

GT_DECOMP(0x08927A0Cu, gt::game::st_089223B8::func_08927A0C, gt::ReturnKind::Word);
