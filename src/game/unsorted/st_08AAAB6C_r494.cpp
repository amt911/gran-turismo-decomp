// Structured rewrites of functions from 08AAAB6C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AAAB6C_r494 {

using namespace gt::game::structured;

namespace {

// Restores the callee-saved float register f20 (which 08AD56AC saves in its frame and uses for the scale).
struct SavedFloat_r494 {
    SavedFloat_r494(Runtime &rt, AllegrexContext &ctx, const GuestFrame &frame) : ctx_(ctx), saved_(ctx.fpr[20]) {
        put_float(rt, frame.at(0x10u), saved_);
    }
    ~SavedFloat_r494() { ctx_.fpr[20] = saved_; }
    SavedFloat_r494(const SavedFloat_r494 &) = delete;
    SavedFloat_r494 &operator=(const SavedFloat_r494 &) = delete;

private:
    AllegrexContext &ctx_;
    float saved_;
};

} // namespace

// Searches the entries of the array at word(table + 4) + 0x30 for the one whose range [running, running + count) holds index;
// copies the index-th element to destination with 0x08B7C830 and returns 1, or clears destination and returns 0.
void func_08AC972C(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = argument(ctx, 1);
    const u32 size = argument(ctx, 2);
    const u32 table = argument(ctx, 3);
    const s32 index = signed_of(argument(ctx, 4));
    GuestVarFrame frame(ctx, 0x40u);
    const u32 array = word(rt, table + 4u);
    const u32 begin = array + 0x30u;
    const u32 end = word(rt, begin + 4u);
    const u32 end_byte = destination + size;
    s32 running = 0;
    for (u32 cursor = word(rt, begin); cursor != end; cursor += 4u) {
        const u32 element = word(rt, cursor);
        if (element == 0u) continue;
        const u32 inner = word(rt, element + 0x10u);
        const u32 count = call(rt, ctx, 0x08ADC988u, {inner, 0u});
        const s32 stop = static_cast<s32>(count) + running;
        if (index < running || index >= stop) {
            running = stop;
            continue;
        }
        const u32 buffer = frame.alloca_bytes(count * 4u, 0x1Eu, 4u);
        call(rt, ctx, 0x08ADC988u, {inner, buffer});
        const u32 chosen = word(rt, buffer + static_cast<u32>(index - running) * 4u);
        call(rt, ctx, 0x08B7C830u, {destination, chosen, size});
        put8(rt, end_byte - 1u, 0u);
        give(ctx, 1u);
        return;
    }
    put8(rt, destination, 0u);
    give(ctx, 0u);
}

// Passes the float triple at self+0x40 (f12-f14), its sum with the one at self+0x4C (f15-f17) and the triple at
// self+0x58 (f18, f19, the last one on the stack; also its address in a1) and calls 0x08B509EC (look-at matrix into self+0x40).
void func_08AD1040(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 first = self + 0x40u;
    const u32 second = self + 0x4Cu;
    const u32 tail = self + 0x58u;
    GuestFrame frame(ctx, 0x20u);
    const float first_x = float_at(rt, first);
    const float first_y = float_at(rt, first + 4u);
    const float first_z = float_at(rt, first + 8u);
    const float second_x = float_at(rt, second);
    const float second_y = float_at(rt, second + 4u);
    const float second_z = float_at(rt, second + 8u);
    const float sum_z = first_z + second_z;
    const float sum_x = first_x + second_x;
    const float sum_y = first_y + second_y;
    const float tail_x = float_at(rt, tail);
    const float tail_y = float_at(rt, tail + 4u);
    const float tail_z = float_at(rt, tail + 8u);
    put_float(rt, frame.at(0u), tail_z);
    call(rt, ctx, 0x08B509ECu, {self, tail}, {first_x, first_y, first_z, sum_x, sum_y, sum_z, tail_x, tail_y, tail_z});
}

// Scales (f12, f13): x clamped at 0 (an unordered c.lt.s leaves x as it is) times 1 / sqrt(x*x + 4*y*y), times
// self[0x258] * self[0x25C]; returned in f0.
void func_08AD23E4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const float x = float_argument(ctx, 0);
    const float y = float_argument(ctx, 1);
    const float squared_length = psp_mul(x, x) + psp_mul(psp_mul(y, y), 4.0f);
    const float length = std::sqrt(squared_length);
    float scale = psp_mul(x, 1.0f / length);
    if (scale < 0.0f) scale = 0.0f;
    const float factor = float_at(rt, self + 0x258u);
    const float weight = float_at(rt, self + 0x25Cu);
    give_float(ctx, psp_mul(scale, psp_mul(factor, weight)));
}

} // namespace st_08AAAB6C_r494
} // namespace gt::game

GT_DECOMP(0x08AC972Cu, gt::game::st_08AAAB6C_r494::func_08AC972C, gt::ReturnKind::Word);
GT_DECOMP(0x08AD1040u, gt::game::st_08AAAB6C_r494::func_08AD1040, gt::ReturnKind::Word);
GT_DECOMP(0x08AD23E4u, gt::game::st_08AAAB6C_r494::func_08AD23E4, gt::ReturnKind::Float);
