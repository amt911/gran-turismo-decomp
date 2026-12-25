// Structured rewrites of functions from 08C4FD6C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C4FD6C_r2168 {

using namespace gt::game::structured;

namespace {

// `scale * count` (count unsigned) truncated to an unsigned word, the way the compiler converts values from 2^31 up.
static u32 scaled_count_r2168(float scale, u32 count) {
    const float product = psp_mul(scale, static_cast<float>(count));
    if (2147483648.0f <= product) return static_cast<u32>(gt::trunc_word(product - 2147483648.0f)) | 0x80000000u;
    return static_cast<u32>(gt::trunc_word(product));
}

// The epilogue of 08C4FD6C: s0-s7, fp and ra come back from their frame slots, whatever the callees left in them.
static void restore_saved_r2168(Runtime &rt, AllegrexContext &ctx, const GuestFrame &frame) {
    for (u32 i = 0u; i < 8u; ++i) ctx.gpr[16u + i] = word(rt, frame.at(0x10u + i * 4u));
    ctx.gpr[30] = word(rt, frame.at(0x30u));
    ctx.gpr[31] = word(rt, frame.at(0x34u));
}

} // namespace

// Walks the ring (object, count, source, visitor, bounds {limit, span}): positions at or past `limit` are moved up
// by `span` for both the index and the value passed to visitor(object, position, target).
void func_08C4FD6C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 count = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    const u32 visitor = argument(ctx, 3);
    const u32 bounds = argument(ctx, 4);
    GuestFrame frame(ctx, 0x40u);
    const Saved saved(rt, ctx, frame,
                      {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {19u, 0x1Cu}, {20u, 0x20u},
                       {21u, 0x24u}, {22u, 0x28u}, {23u, 0x2Cu}, {30u, 0x30u}, {31u, 0x34u}});
    const u32 span = word(rt, bounds + 4u);
    const u32 limit = word(rt, bounds);
    const u32 linear_count = count < limit ? count : count - span;
    const u32 rounds = linear_count - 1u;
    put(rt, frame.at(0u), object);
    if (rounds == 0u) {
        give(ctx, count - span);  // v0 is the difference whichever count was chosen
        restore_saved_r2168(rt, ctx, frame);
        return;
    }
    u32 index = rounds;
    u32 wrapped_index = rounds + span;
    for (u32 round = 0u; round != rounds; ++round) {
        const u32 position = index < limit ? index : wrapped_index;
        const float scale = call_float(rt, ctx, 0x08B1EF70u, {source});
        const u32 chosen = scaled_count_r2168(scale, index + 1u);
        wrapped_index -= 1u;
        index -= 1u;
        // a chosen value at or past `limit` moves up by `span` too
        const u32 target = chosen < limit ? chosen : chosen + span;
        call(rt, ctx, visitor, {word(rt, frame.at(0u)), position, target});
    }
    give(ctx, index < limit ? 1u : 0u);  // the `sltu` in the delay slot of the last loop branch
    restore_saved_r2168(rt, ctx, frame);
}

} // namespace st_08C4FD6C_r2168
} // namespace gt::game

GT_DECOMP(0x08C4FD6Cu, gt::game::st_08C4FD6C_r2168::func_08C4FD6C, gt::ReturnKind::Word);
