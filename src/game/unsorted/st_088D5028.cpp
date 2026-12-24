// Structured rewrites of functions from 088D5028 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088D5028 {

using namespace gt::game::structured;

namespace {

// Copies `size` bytes from `source` to `destination`; each 0x10-byte chunk is moved as four words, unaligned.
static void copy_words_r380(Runtime &rt, u32 destination, u32 source, u32 size) {
    u32 out = destination;
    for (u32 in = source; in != source + size; in += 0x10u) {
        const u32 first = word(rt, in);
        const u32 second = word(rt, in + 4u);
        const u32 third = word(rt, in + 8u);
        const u32 fourth = word(rt, in + 0xCu);
        if (((in | out) & 3u) != 0u) {
            put_unaligned(rt, out, first);
            put_unaligned(rt, out + 4u, second);
            put_unaligned(rt, out + 8u, third);
            put_unaligned(rt, out + 0xCu, fourth);
        } else {
            put(rt, out, first);
            put(rt, out + 4u, second);
            put(rt, out + 8u, third);
            put(rt, out + 0xCu, fourth);
        }
        out += 0x10u;
    }
}

} // namespace

// (self) -> float: 0 unless self->+0x14 is set and the byte at self+0x1E is non-zero; then 0x088FE518(inner), and when
// that is non-zero its result is tail-called into 0x088FB028 (otherwise 0 in f0 and v0).
void func_088DA460(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 inner = word(rt, self + 0x14u);
    give(ctx, self);
    give_float(ctx, 0.0f);
    if (inner == 0u) return;
    if (u8_at(rt, self + 0x1Eu) == 0u) {
        give(ctx, 0u);
        return;
    }
    u32 object;
    {
        GuestFrame frame(ctx, 0x10u);
        object = call(rt, ctx, 0x088FE518u, {inner});
    }
    if (object == 0u) {
        give_float(ctx, 0.0f);
        return;
    }
    give(ctx, object);
    tail_call(ctx, 0x088FB028u, {object});
}

} // namespace st_088D5028
} // namespace gt::game

GT_DECOMP(0x088DA460u, gt::game::st_088D5028::func_088DA460, gt::ReturnKind::Float);
