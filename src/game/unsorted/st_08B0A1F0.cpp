// Structured rewrites of functions from 08B0A1F0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B0A1F0 {

using namespace gt::game::structured;

namespace {

// Copies a 0x24-byte record (four 16-byte blocks plus the trailing 8 bytes, as the unrolled loops do).
static void copy_record_r2180(Runtime &rt, u32 to, u32 from) {
    for (u32 offset = 0u; offset < 0x30u; offset += 16u) {
        for (u32 word_index = 0u; word_index < 4u; ++word_index)
            put(rt, to + offset + word_index * 4u, word(rt, from + offset + word_index * 4u));
    }
    put(rt, to + 0x30u, word(rt, from + 0x30u));
    put(rt, to + 0x34u, word(rt, from + 0x34u));
    put(rt, to + 0x38u, word(rt, from + 0x38u));
}

} // namespace

// For each index below the count at object+0x10 (re-read after every call), tests the bit `index` in the
// bitmap at *bits and calls 0x08B37C24(object, bits, index) when it is set. Leaves (index < count) in v0 at the end.
void func_08B37D8C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 bits = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    s32 count = static_cast<s32>(word(rt, object + 0x10u));
    if (count <= 0) return;
    s32 index = 0;
    while (true) {
        const s32 adjust = index < 0 ? 7 : 0;
        const s32 byte_offset = (index + adjust) >> 3;
        const u32 byte = u8_at(rt, word(rt, bits) + static_cast<u32>(byte_offset));
        const s32 shift = ((index + adjust) & 7) - adjust;
        const bool set = ((static_cast<s32>(byte) >> (shift & 31)) & 1) != 0;
        ++index;
        if (set) {
            call(rt, ctx, 0x08B37C24u, {object, bits, static_cast<u32>(index - 1)});
            count = static_cast<s32>(word(rt, object + 0x10u));
        }
        if (!(index < count)) {
            give(ctx, 0u);
            return;
        }
    }
}

} // namespace st_08B0A1F0
} // namespace gt::game

GT_DECOMP(0x08B37D8Cu, gt::game::st_08B0A1F0::func_08B37D8C, gt::ReturnKind::Word);
