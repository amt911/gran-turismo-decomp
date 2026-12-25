// Structured rewrites of functions from 08A91AEC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A91AEC_zr458 {

using namespace gt::game::structured;

// `self` (a0) and `holder` (a1, points to an object): calls virtual +0x58 of *holder (assert 0x08CB2B50 when null), passes
// its 64-bit result with the method address to 0x08A8B098 to build a temporary holder in a stack slot, assigns that slot
// to self (0x08A76ABC), destroys the temporary; returns self.
void func_08AA2244(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 holder = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const Saved saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {31u, 0x18u}});
    const u32 object = word(rt, holder);
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB2B50u});
    const u32 table = word(rt, object);
    const u32 method = word(rt, table + 0x58u);
    give(ctx, table);  // an empty method hands this back as its result
    call_full(rt, ctx, method, {object, method});
    const u32 slot = frame.at(0u);
    const u32 low = given(ctx), high = given_high(ctx);
    call(rt, ctx, 0x08A8B098u, {slot, argument(ctx, 1), low, high});
    call(rt, ctx, 0x08A76ABCu, {self, slot});
    call(rt, ctx, 0x08A5B9ECu, {slot});
    give(ctx, self);
}

// Inserts `value` (a0) into the list header at `list` (a1): when a temporary of the value is not null, a second
// temporary (null fails through 0x08A5BB7C) is inserted recursively and released; then the value is pushed at the finish
// pointer (0x08C3548C reallocates when it is at the end) and its temporary is released.
void func_08AAE4E4(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = argument(ctx, 0);
    const u32 list = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const Saved saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {19u, 0x1Cu}, {20u, 0x20u}, {21u, 0x24u}, {31u, 0x28u}});
    const u32 first_slot = frame.at(0xCu);
    const u32 second_slot = frame.at(0x8u);
    const u32 third_slot = frame.at(0x4u);
    const u32 value_slot = frame.at(0x0u);

    call(rt, ctx, 0x08AAE358u, {first_slot, value});
    const u32 first = word(rt, first_slot);  // read before the release (its delay slot)
    call(rt, ctx, 0x08A5B9ECu, {first_slot});
    if (first != 0u) {
        call(rt, ctx, 0x08AAE358u, {second_slot, value});
        const u32 second = word(rt, second_slot);
        if (second == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB39A4u});
        call(rt, ctx, 0x08AAE4E4u, {second, list});
        call(rt, ctx, 0x08A5B9ECu, {second_slot});
    }

    put(rt, value_slot, value);
    call(rt, ctx, 0x08AAE20Cu, {third_slot, value_slot});

    const u32 finish = word(rt, list + 4u);
    const u32 end = word(rt, list + 8u);
    give(ctx, end);
    if (finish == end) {
        call(rt, ctx, 0x08C3548Cu, {list, finish, third_slot});
    } else {
        u32 next = finish;
        if (finish != 0u) {
            call(rt, ctx, 0x08AAE214u, {finish, third_slot, third_slot});
            next = word(rt, list + 4u);
        }
        put(rt, list + 4u, next + 4u);
    }
    call(rt, ctx, 0x08A5B9ECu, {third_slot});
}

// Takes self (a0) and three floats x, y, z: 0x08B847A8(self) gets (y / z, y, z), then 0x08AD77F0(self) runs with
// (x, sqrt(y * z), the first result), as the last thing the function does.
void func_08AD78C8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const float x = float_argument(ctx, 0);
    const float y = float_argument(ctx, 1);
    const float z = float_argument(ctx, 2);
    const float root = std::sqrt(psp_mul(y, z));
    float result = 0.0f;
    {
        GuestFrame frame(ctx, 0x20u);
        const Saved saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
        put_float(rt, frame.at(0x10u), float_argument(ctx, 8));  // the caller's f20 and f21
        put_float(rt, frame.at(0x14u), float_argument(ctx, 9));
        result = call_float(rt, ctx, 0x08B847A8u, {self}, {y / z, y, z});
    }
    call(rt, ctx, 0x08AD77F0u, {self}, {x, root, result});
}

} // namespace st_08A91AEC_zr458
} // namespace gt::game

GT_DECOMP(0x08AA2244u, gt::game::st_08A91AEC_zr458::func_08AA2244, gt::ReturnKind::Word);
GT_DECOMP(0x08AAE4E4u, gt::game::st_08A91AEC_zr458::func_08AAE4E4, gt::ReturnKind::Word);
GT_DECOMP(0x08AD78C8u, gt::game::st_08A91AEC_zr458::func_08AD78C8, gt::ReturnKind::Word);
