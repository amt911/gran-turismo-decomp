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

// Looks up the record of the 64-bit id at self+0xE0/+0xE4, passes its bytes +7 and +8 to 0x089324EC and stores the answer
// at self+0x14E. Answers 1 when the lookup of the id succeeds, else 0.
void func_08934090(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const Saved saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {31u, 0x1Cu}});
    const u32 key_low = word(rt, self + 0xE0u);
    const u32 key_high = word(rt, self + 0xE4u);
    const u32 holder = call(rt, ctx, 0x089363FCu, {self});
    u32 answer = 0u;
    if (call(rt, ctx, 0x089368DCu, {holder, 0u, key_low, key_high}) != 0u) {
        const u32 again = call(rt, ctx, 0x089363FCu);
        call(rt, ctx, 0x08936584u, {again, 0u, key_low, key_high, frame.at(0u)});
        const u32 first = u8_at(rt, frame.at(7u));
        const u32 second = u8_at(rt, frame.at(8u));
        put8(rt, self + 0x14Eu, call(rt, ctx, 0x089324ECu, {self, 1u, first, second}));
        answer = 1u;
    }
    reload_saved_slots_r223(rt, ctx, frame.at(0x10u));
    give(ctx, answer);
}

// Looks up the record of the 64-bit id at self+0x68/+0x6C and copies its byte +0x25 to self+0x155. Answers 1 when the
// lookup of the id succeeds, else 0.
void func_08934120(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x40u);
    const Saved saved(rt, ctx, frame, {{16u, 0x30u}, {17u, 0x34u}, {18u, 0x38u}, {31u, 0x3Cu}});
    const u32 key_low = word(rt, self + 0x68u);
    const u32 key_high = word(rt, self + 0x6Cu);
    const u32 holder = call(rt, ctx, 0x089363FCu, {self});
    u32 answer = 0u;
    if (call(rt, ctx, 0x089368DCu, {holder, 0u, key_low, key_high}) != 0u) {
        const u32 again = call(rt, ctx, 0x089363FCu);
        call(rt, ctx, 0x08936584u, {again, 0u, key_low, key_high, frame.at(0u)});
        put8(rt, self + 0x155u, u8_at(rt, frame.at(0x25u)));
        answer = 1u;
    }
    reload_saved_slots_r223(rt, ctx, frame.at(0x30u));
    give(ctx, answer);
}

} // namespace st_089223B8
} // namespace gt::game

GT_DECOMP(0x08927A0Cu, gt::game::st_089223B8::func_08927A0C, gt::ReturnKind::Word);
GT_DECOMP(0x08934090u, gt::game::st_089223B8::func_08934090, gt::ReturnKind::Word);
GT_DECOMP(0x08934120u, gt::game::st_089223B8::func_08934120, gt::ReturnKind::Word);
