// Structured rewrites of functions from 08891F04 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08891F04_r2155 {

using namespace gt::game::structured;

namespace {

// Loads the callee-saved registers back from their frame slots, as the epilogue of 08891F04 does.
static void restore_saved_r2155(Runtime &rt, AllegrexContext &ctx, const GuestFrame &frame) {
    for (unsigned i = 0u; i < 7u; ++i) ctx.gpr[16u + i] = word(rt, frame.at(0x10u + i * 4u));
    ctx.gpr[30] = word(rt, frame.at(0x2Cu));
    ctx.gpr[31] = word(rt, frame.at(0x30u));
}

} // namespace

// a0 = self. If word +0 is set: reads the entries of the object at +0x94 into a stack array, hands each with its two companions
// to 0x08896040, notifies the object (virtual +0x1C), sets byte +0xA0 and returns 1; else returns 0.
void func_08891F04(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x40u);
    // The saved registers stay visible to the calls made once the stack array has moved sp below them.
    const Saved saved(rt, ctx, frame,
                      {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {19u, 0x1Cu}, {20u, 0x20u}, {21u, 0x24u}, {22u, 0x28u}, {30u, 0x2Cu},
                       {31u, 0x30u}});
    if (word(rt, self) == 0u) {
        restore_saved_r2155(rt, ctx, frame);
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
    {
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
    }
    const u32 object = word(rt, self + 0x94u);
    call_virtual(rt, ctx, object, 0x1Cu, {object});
    put8(rt, self + 0xA0u, 1u);
    call(rt, ctx, 0x088910B8u, {self + 0x14u});
    restore_saved_r2155(rt, ctx, frame);
    give(ctx, 1u);
}

// Draws the list item `index` of this with a state chosen from `forced` (low byte of a2) and the object `object`, calls
// 0x0894D9D0 with `first` and `second` (t0/t1) passed as the extra pair, then calls 0x088A24D0 and tail-calls 0x088A258C.
void func_088A25A8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    const u32 forced = argument(ctx, 2) & 0xFFu;
    const u32 object = argument(ctx, 3);
    const u32 first = argument(ctx, 4);
    const u32 second = argument(ctx, 5);
    {
        GuestFrame frame(ctx, 0x20u);
        u32 state = 0u;
        u32 extra = 0u;
        if (forced != 0u) {
            state = 4u;
            if (object != 0u) extra = call(rt, ctx, 0x088970D4u, {object + 0x20u});
        } else if (object != 0u) {
            if (call_virtual(rt, ctx, object, 0x60u, {object}) != 0u) state = 2u;
            extra = call(rt, ctx, 0x088970D4u, {object + 0x20u});
        }
        const u32 kind = static_cast<u32>(s16_at(rt, word(rt, self + 0x10u) + index * 2u));
        const u32 record = word(rt, self + 0x4Cu) + kind * 0x7B0u;
        call(rt, ctx, 0x0894D9D0u, {word(rt, self + 0x54u), index, state, extra, record});
        if (u8_at(rt, self + 0x18u) == 0u) return;
        call(rt, ctx, 0x088A24D0u, {word(rt, self + 0x3Cu), index, first});
        if (second == 0u) return;
    }
    tail_call(ctx, 0x088A258Cu, {word(rt, self + 0x3Cu), first, second});
}

} // namespace st_08891F04_r2155
} // namespace gt::game

GT_DECOMP(0x08891F04u, gt::game::st_08891F04_r2155::func_08891F04, gt::ReturnKind::Word);
GT_DECOMP(0x088A25A8u, gt::game::st_08891F04_r2155::func_088A25A8, gt::ReturnKind::Word);
