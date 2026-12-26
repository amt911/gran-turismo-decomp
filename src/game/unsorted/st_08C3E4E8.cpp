// Structured rewrites of functions from 08C3E4E8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C3E4E8 {

using namespace gt::game::structured;

// Partial sort of the 8-byte pairs: heaps [first a0, middle a1), swaps into it every later pair up to last (a2) that orders
// before the top, then sorts the heap with 0x08C3E450. 0x08C3E380 sifts one pair down.
void func_08C3E4E8(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0);
    const u32 middle = argument(ctx, 1);
    const u32 last = argument(ctx, 2);
    const u32 spare = argument(ctx, 3);  // handed on to the first sift
    u32 cursor = 0u;
    {
        GuestFrame frame(ctx, 0x30u);
        // When both loops are skipped, the tail call gets the caller's s0 as its third argument.
        const Saved saved(rt, ctx, frame, {{16u, 0u}});
        cursor = word(rt, frame.at(0u));
        const s32 bytes = signed_of(middle - first);
        const u32 count = static_cast<u32>(bytes >> 3);
        if (bytes >= 16) {
            const s32 last_parent = static_cast<s32>(count - 2u) / 2;
            cursor = first + static_cast<u32>(last_parent) * 8u;
            for (s32 index = last_parent; index >= 0; --index) {
                const u32 low = word(rt, cursor), high = word(rt, cursor + 4u);
                call(rt, ctx, 0x08C3E380u, {first, static_cast<u32>(index), count, spare, low, high, cursor});
                cursor -= 8u;
            }
        }
        if (middle < last) {
            cursor = middle;
            while (cursor < last) {
                const s32 high = s32_at(rt, cursor + 4u);
                const s32 top_high = s32_at(rt, first + 4u);
                if (top_high < high || (high == top_high && word(rt, first) < word(rt, cursor))) {
                    const u32 top_low = word(rt, first);
                    const u32 top_word = word(rt, first + 4u);
                    const u32 low = word(rt, cursor);
                    const u32 value_high = word(rt, cursor + 4u);
                    put(rt, cursor, top_low);
                    put(rt, cursor + 4u, top_word);
                    call(rt, ctx, 0x08C3E380u, {first, 0u, count, static_cast<u32>(high), low, value_high, cursor});
                }
                cursor += 8u;
            }
        }
    }
    tail_call(ctx, 0x08C3E450u, {first, middle, cursor});
}

} // namespace st_08C3E4E8
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08C3E4E8;

// out (a0) = in (a2) * matrix (a1), 3x3 floats. When out is in, all three components are computed before storing and v0 is
// left with the bits of out.x; otherwise each component is stored before the next one reads in and matrix again.
GT_FUNCTION(0x08C468E4u, func_08C468E4, Void, (Game &game, u32 out, u32 matrix, u32 in)) {
    Frame frame(game, 0x30u);
    if (out == in) {
        const float x = float_at(game, out);
        const float y = float_at(game, out + 4u);
        const float z = float_at(game, out + 8u);
        const float new_x = psp_mul(x, float_at(game, matrix)) + 0.0f
            + psp_mul(y, float_at(game, matrix + 0xCu)) + psp_mul(z, float_at(game, matrix + 0x18u));
        const float new_y = psp_mul(x, float_at(game, matrix + 4u)) + 0.0f
            + psp_mul(y, float_at(game, matrix + 0x10u)) + psp_mul(z, float_at(game, matrix + 0x1Cu));
        const float new_z = psp_mul(x, float_at(game, matrix + 8u)) + 0.0f
            + psp_mul(y, float_at(game, matrix + 0x14u)) + psp_mul(z, float_at(game, matrix + 0x20u));
        put(game, frame.at(0x18u), bits_of(new_x));
        put(game, frame.at(0x1Cu), bits_of(new_y));
        put(game, frame.at(0x20u), bits_of(new_z));
        put_float(game, out, new_x);
        put_float(game, out + 8u, new_z);
        put_float(game, out + 4u, new_y);
        return;
    }
    for (u32 column = 0u; column < 3u; ++column) {
        const u32 offset = column * 4u;
        const float value = psp_mul(float_at(game, in), float_at(game, matrix + offset)) + 0.0f
            + psp_mul(float_at(game, in + 4u), float_at(game, matrix + 0xCu + offset))
            + psp_mul(float_at(game, in + 8u), float_at(game, matrix + 0x18u + offset));
        put_float(game, out + offset, value);
    }
}

} // namespace gt::game

GT_DECOMP(0x08C3E4E8u, gt::game::st_08C3E4E8::func_08C3E4E8, gt::ReturnKind::Word);
