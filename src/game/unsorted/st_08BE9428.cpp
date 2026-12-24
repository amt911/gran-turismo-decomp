// Structured rewrites of functions from 08BE9428 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BE9428 {

using namespace gt::game::structured;

// Calls 0x0896A35C with the second argument (a1) as its first argument and self (a0), self+4 and two zeros after it, then returns self.
void func_08BE9428(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x0896A35Cu, {value, self, self + 4u, 0u, 0u});
    give(ctx, self);
}

// Merges the sorted 8-byte elements [first, middle) and [middle, last) (lengths len1, len2) using buffer: a half that fits is
// parked and merged (0x08BF9DBC / 0x08BF9C34), else both are cut, the middle rotated and each side merged by recursion.
void func_08BFA3E0(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0);
    const u32 middle = argument(ctx, 1);
    const u32 last = argument(ctx, 2);
    const s32 len1 = signed_of(argument(ctx, 3));
    const s32 len2 = signed_of(argument(ctx, 4));
    const u32 buffer = argument(ctx, 5);
    const u32 size = argument(ctx, 6);
    const u32 extra = argument(ctx, 7);
    GuestFrame frame(ctx, 0x40u);
    put(rt, frame.at(4u), last);
    if (len2 < len1) {
        if (signed_of(size) < len2) {
            u32 first_cut, second_cut, new_middle;
            s32 left1, left2;
            if (len1 != 0) {
                left1 = len1 / 2;
                first_cut = first + left1 * 8u;
                second_cut = call(rt, ctx, 0x08BFA370u, {middle, last, first_cut});
                left2 = signed_of(second_cut - middle) >> 3;
            } else {
                left2 = len2 / 2;
                second_cut = middle + left2 * 8u;
                first_cut = call(rt, ctx, 0x08BFA300u, {first, middle, second_cut});
                left1 = signed_of(first_cut - first) >> 3;
            }
            put(rt, frame.at(0u), second_cut);
            new_middle = call(rt, ctx, 0x08BFA134u,
                              {first_cut, middle, second_cut, static_cast<u32>(len1 - left1), static_cast<u32>(left2), buffer, size});
            const u32 moved = call(rt, ctx, 0x08BFA3E0u,
                                   {first, first_cut, new_middle, static_cast<u32>(left1), static_cast<u32>(left2), buffer, size, new_middle});
            put(rt, frame.at(0u), second_cut);
            tail_call(ctx, 0x08BFA3E0u,
                      {moved, second_cut, last, static_cast<u32>(len1 - left1), static_cast<u32>(len2 - left2), buffer, size, moved});
            return;
        }
        u32 parked_end = buffer;
        const s32 count = signed_of(last - middle) >> 3;
        for (s32 i = 0; i < count; ++i, parked_end += 8u) {
            const u32 low = word(rt, middle + i * 8u), high = word(rt, middle + i * 8u + 4u);
            put(rt, parked_end, low);
            put(rt, parked_end + 4u, high);
        }
        tail_call(ctx, 0x08BF9C34u, {first, middle, buffer, parked_end, last, buffer, size, extra});
        return;
    }
    if (signed_of(size) >= len1) {
        u32 parked_end = buffer;
        const s32 count = signed_of(middle - first) >> 3;
        for (s32 i = 0; i < count; ++i, parked_end += 8u) {
            const u32 low = word(rt, first + i * 8u), high = word(rt, first + i * 8u + 4u);
            put(rt, parked_end, low);
            put(rt, parked_end + 4u, high);
        }
        tail_call(ctx, 0x08BF9DBCu, {buffer, parked_end, middle, last, first, buffer, size, extra});
        return;
    }
    u32 first_cut, second_cut, new_middle;
    s32 left1, left2;
    if (len1 != 0) {
        left1 = len1 / 2;
        first_cut = first + left1 * 8u;
        second_cut = call(rt, ctx, 0x08BFA370u, {middle, last, first_cut});
        left2 = signed_of(second_cut - middle) >> 3;
    } else {
        left2 = len2 / 2;
        second_cut = middle + left2 * 8u;
        first_cut = call(rt, ctx, 0x08BFA300u, {first, middle, second_cut});
        left1 = signed_of(first_cut - first) >> 3;
    }
    put(rt, frame.at(0u), second_cut);
    new_middle = call(rt, ctx, 0x08BFA134u,
                      {first_cut, middle, second_cut, static_cast<u32>(len1 - left1), static_cast<u32>(left2), buffer, size});
    const u32 moved = call(rt, ctx, 0x08BFA3E0u,
                           {first, first_cut, new_middle, static_cast<u32>(left1), static_cast<u32>(left2), buffer, size, new_middle});
    put(rt, frame.at(0u), second_cut);
    tail_call(ctx, 0x08BFA3E0u,
              {moved, second_cut, last, static_cast<u32>(len1 - left1), static_cast<u32>(len2 - left2), buffer, size, moved});
}

// Evaluates two floats (0x08AA2898 on t0 and t0+4), calls the member at self+0x14/+0x18 on holder[0] + (adjust >> 1), then
// tail-calls the member at self+0x1C/+0x20 on its answer + (adjust >> 1) with (that pointer, object, float1, float2).
// a0 = self, a1 = ? (unused), a2 = holder, t0 = source.
void func_08BFC0C4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 holder = argument(ctx, 2);
    const u32 source = argument(ctx, 4);
    float first_value;
    float second_value;
    u32 target;
    u32 second;
    u32 object;
    {
        GuestFrame frame(ctx, 0x20u);
        first_value = call_float(rt, ctx, 0x08AA2898u, {source});
        second_value = call_float(rt, ctx, 0x08AA2898u, {source + 4u});
        const u32 adjust = word(rt, self + 0x18u);
        const u32 base = word(rt, holder);
        const u32 function = word(rt, self + 0x14u);
        const u32 receiver = base + static_cast<u32>(signed_of(adjust) >> 1);
        u32 callee = function;
        if ((adjust & 1u) != 0u) callee = word(rt, word(rt, receiver) + function);
        object = call_pointer(rt, ctx, callee, {receiver, adjust, function});
        const u32 second_adjust = word(rt, self + 0x20u);
        const u32 second_function = word(rt, self + 0x1Cu);
        second = object + static_cast<u32>(signed_of(second_adjust) >> 1);
        target = second_function;
        if ((second_adjust & 1u) != 0u) target = word(rt, word(rt, second) + second_function);
        give(ctx, target);
    }
    tail_call(ctx, target, {second, object, bits_of(first_value), bits_of(second_value)});
}

} // namespace st_08BE9428
} // namespace gt::game

GT_DECOMP(0x08BE9428u, gt::game::st_08BE9428::func_08BE9428, gt::ReturnKind::Word);
GT_DECOMP(0x08BFA3E0u, gt::game::st_08BE9428::func_08BFA3E0, gt::ReturnKind::Word);
GT_DECOMP(0x08BFC0C4u, gt::game::st_08BE9428::func_08BFC0C4, gt::ReturnKind::Word);
