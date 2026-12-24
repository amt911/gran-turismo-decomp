// Structured rewrites of functions from 08860080 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08860080 {

using namespace gt::game::structured;

namespace {

// Stack bytes for one pointer per entry slot (the count at 0x08D4069C), rounded up to 16.
static u32 entry_list_bytes_r198(Runtime &rt) {
    return (word(rt, 0x08D4069Cu) * 4u + 0xFu) & ~0xFu;
}
// Float arguments f12..f14 of the tail call in 08AD78C8.
static void set_float_arguments_r198(AllegrexContext &ctx, float first, float second, float third) {
    ctx.fpr[12] = first;
    ctx.fpr[13] = second;
    ctx.fpr[14] = third;
}

} // namespace

// a0 = self. If word +0 is set: reads the entries of the object at +0x94 into a stack array, hands each with its two companions
// to 0x08896040, notifies the object (virtual +0x1C), sets byte +0xA0 and returns 1; else returns 0.
void func_08891F04(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x40u);
    if (word(rt, self) == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 count = call(rt, ctx, 0x088F8BACu, {word(rt, self + 0x94u), 0u, 0u});
    const u32 stream = self + 8u;
    call(rt, ctx, 0x0888F53Cu, {stream, word(rt, self), word(rt, self + 4u)});
    const u32 last = u8_at(rt, self + 0x10u) != 0u ? 0u : 0xFFFFFFFFu;
    call(rt, ctx, 0x0888FBF8u,
         {stream, word(rt, self + 0x8Cu), word(rt, self + 0x90u), word(rt, self + 0x94u), word(rt, self + 0x98u),
          word(rt, self + 0x9Cu), count, last});
    GuestFrame array(ctx, (count * 4u + 0x1Eu) & ~0xFu);  // variable-size stack array, released on return
    const u32 entries = array.at(0u);
    call(rt, ctx, 0x088F8BACu, {word(rt, self + 0x94u), entries, count});
    if (signed_of(count) > 0) {
        u32 index = 0u;
        do {
            const u32 entry = word(rt, entries + index * 4u);
            const u32 first = call(rt, ctx, 0x08890C5Cu, {stream, index});
            const u32 second = call(rt, ctx, 0x08890B20u, {stream, index});
            call(rt, ctx, 0x08896040u, {entry, first, second});
            ++index;
        } while (index != count);
    }
    const u32 object = word(rt, self + 0x94u);
    call_virtual(rt, ctx, object, 0x1Cu, {object});
    put8(rt, self + 0xA0u, 1u);
    call(rt, ctx, 0x088910B8u, {self + 0x14u});
    give(ctx, 1u);
}

// Normalises the vector (f12, f13, f14) of the object (a0): 0x08B847A8(self, x, sqrt(y * z), y / z) gives the result, then
// tail-calls 0x08AD77F0(self, x, sqrt(y * z), result).
void func_08AD78C8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const float x = float_argument(ctx, 0);
    const float y = float_argument(ctx, 1);
    const float z = float_argument(ctx, 2);
    const float product = psp_mul(y, z);
    const float length = std::sqrt(product);
    const float ratio = y / z;
    float result = 0.0f;
    {
        GuestFrame frame(ctx, 0x20u);
        result = call_float(rt, ctx, 0x08B847A8u, {self}, {ratio, product, x});
    }
    set_float_arguments_r198(ctx, x, length, result);
    tail_call(ctx, 0x08AD77F0u, {self});
}

} // namespace st_08860080
} // namespace gt::game

GT_DECOMP(0x08891F04u, gt::game::st_08860080::func_08891F04, gt::ReturnKind::Word);
GT_DECOMP(0x08AD78C8u, gt::game::st_08860080::func_08AD78C8, gt::ReturnKind::Word);
