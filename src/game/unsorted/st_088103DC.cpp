// Structured rewrites of functions from 088103DC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088103DC {

using namespace gt::game::structured;

namespace {

// The four floats of a digit record go in f12-f15, also for the draw that is a tail call.
static void set_rect_r368(Runtime &rt, AllegrexContext &ctx, u32 record) {
    ctx.fpr[12] = float_at(rt, record);
    ctx.fpr[13] = float_at(rt, record + 4u);
    ctx.fpr[14] = float_at(rt, record + 8u);
    ctx.fpr[15] = float_at(rt, record + 0xCu);
}
// Hands a record to 0x089DB078 for one slot of the object. v0 is what the original holds there when the call starts.
static void draw_r368(Runtime &rt, AllegrexContext &ctx, u32 target, u32 slot, u32 record, u32 v0) {
    give(ctx, v0);
    call(rt, ctx, 0x089DB078u, {target, slot},
         {float_at(rt, record), float_at(rt, record + 4u), float_at(rt, record + 8u), float_at(rt, record + 0xCu)});
}
// The 16-byte record of `digit` in the table behind `table`: its offset from record 0x300 of the block, and the block.
struct DigitRecord_r368 {
    u32 base;
    u32 first;
    u32 offset;
};
static DigitRecord_r368 digit_record_r368(Runtime &rt, u32 table, s32 digit) {
    const u32 base = word(rt, table);
    const u32 first = static_cast<u32>(gt::trunc_word(float_at(rt, base + 8u)));
    return {base, first, (static_cast<u32>(digit) - (first - 1u)) * 16u};
}

} // namespace

} // namespace st_088103DC
} // namespace gt::game

