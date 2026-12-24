// Structured rewrites of functions from 08AF3870 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AF3870_zr461 {

using namespace gt::game::structured;

namespace {

static void copy_vector_zr461(Runtime &rt, u32 to, u32 from) {
    for (u32 offset = 0u; offset < 12u; offset += 4u) put(rt, to + offset, word(rt, from + offset));
}

// A column of a 4x4 matrix (three floats, 0x10 apart) into a vector.
static void copy_column_zr461(Runtime &rt, u32 to, u32 column) {
    for (u32 row = 0u; row < 3u; ++row) put(rt, to + row * 4u, word(rt, column + row * 0x10u));
}

// 0x08B509EC (look-at matrix into view): eye, centre and up.x / up.y in f12-f19, up.z on the stack.
static void look_at_zr461(Runtime &rt, AllegrexContext &ctx, u32 view, u32 eye, u32 centre, u32 up, u32 stack) {
    const float up_z = float_at(rt, up + 8u);
    const float eye_x = float_at(rt, eye), eye_y = float_at(rt, eye + 4u), eye_z = float_at(rt, eye + 8u);
    const float centre_x = float_at(rt, centre), centre_y = float_at(rt, centre + 4u), centre_z = float_at(rt, centre + 8u);
    const float up_x = float_at(rt, up), up_y = float_at(rt, up + 4u);
    put_float(rt, stack, up_z);
    call(rt, ctx, 0x08B509ECu, {view}, {eye_x, eye_y, eye_z, centre_x, centre_y, centre_z, up_x, up_y});
}

// Copies the 0x3C-byte record a callee built to result: three blocks of four words, then the last three.
static void copy_record_zr461(Runtime &rt, u32 result, u32 record) {
    for (u32 offset = 0u; offset < 0x30u; offset += 0x10u) {
        const u32 first = word(rt, record + offset), second = word(rt, record + offset + 4u);
        const u32 third = word(rt, record + offset + 8u), fourth = word(rt, record + offset + 12u);
        put(rt, result + offset, first);
        put(rt, result + offset + 4u, second);
        put(rt, result + offset + 8u, third);
        put(rt, result + offset + 12u, fourth);
    }
    const u32 last = word(rt, record + 0x38u), head = word(rt, record + 0x30u), middle = word(rt, record + 0x34u);
    put(rt, result + 0x38u, last);
    put(rt, result + 0x30u, head);
    put(rt, result + 0x34u, middle);
}

} // namespace

// Calls 0x08B0F570(record, value1, &block, flag) with block {0, 0, pair.lo, pair.hi} from the pair at a2, then copies the
// 0x3C-byte record (built at frame+0x10) to result and returns result.
void func_08B0FC00(Runtime &rt, AllegrexContext &ctx) {
    const u32 result = argument(ctx, 0);
    const u32 value1 = argument(ctx, 1);
    const u32 pair = argument(ctx, 2);
    const u32 flag = argument(ctx, 3) & 0xFFu;
    GuestFrame frame(ctx, 0x60u);
    const Saved saved(rt, ctx, frame, {{16u, 0x50u}, {17u, 0x54u}, {31u, 0x58u}});
    put(rt, frame.at(0u), 0u);
    put(rt, frame.at(4u), 0u);
    put(rt, frame.at(8u), word(rt, pair));
    put(rt, frame.at(0xCu), word(rt, pair + 4u));
    call(rt, ctx, 0x08B0F570u, {frame.at(0x10u), value1, frame.at(0u), flag});
    copy_record_zr461(rt, result, frame.at(0x10u));
    give(ctx, result);
}

// Calls 0x08B0F4E0(record, value1, value2, &block, flag) with block {0, 0, pair.lo, pair.hi} from the pair at a3, then
// copies the 0x3C-byte record (built at frame+0x10) to result and returns result.
void func_08B0FCA4(Runtime &rt, AllegrexContext &ctx) {
    const u32 result = argument(ctx, 0);
    const u32 value1 = argument(ctx, 1);
    const u32 value2 = argument(ctx, 2);
    const u32 pair = argument(ctx, 3);
    const u32 flag = argument(ctx, 4) & 0xFFu;
    GuestFrame frame(ctx, 0x60u);
    const Saved saved(rt, ctx, frame, {{16u, 0x50u}, {17u, 0x54u}, {31u, 0x58u}});
    put(rt, frame.at(0u), 0u);
    put(rt, frame.at(4u), 0u);
    put(rt, frame.at(8u), word(rt, pair));
    put(rt, frame.at(0xCu), word(rt, pair + 4u));
    call(rt, ctx, 0x08B0F4E0u, {frame.at(0x10u), value1, value2, frame.at(0u), flag});
    copy_record_zr461(rt, result, frame.at(0x10u));
    give(ctx, result);
}

} // namespace st_08AF3870_zr461
} // namespace gt::game

GT_DECOMP(0x08B0FC00u, gt::game::st_08AF3870_zr461::func_08B0FC00, gt::ReturnKind::Word);
GT_DECOMP(0x08B0FCA4u, gt::game::st_08AF3870_zr461::func_08B0FCA4, gt::ReturnKind::Word);
