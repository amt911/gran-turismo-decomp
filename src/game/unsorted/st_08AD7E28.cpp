// Structured rewrites of functions from 08AD7E28 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AD7E28 {

using namespace gt::game::structured;

// Writes a float at +8 of entry a1 (self a0 + 4 + 16 * a1): the unsigned +8 word of its record (picked by the entry's s8
// at +5) times 1/4096, and, when the byte at self+0x44 is zero, also times a2 (integer) divided by the record's s16 at +0.
void func_08AD7E28(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 entry = self + 0x4u + argument(ctx, 1) * 16u;
    const u32 record = word(rt, self + 0x24u) + static_cast<u32>(s8_at(rt, entry + 5u)) * 16u;
    const u32 raw = word(rt, record + 8u);
    const float numerator = static_cast<float>(signed_of(argument(ctx, 2)));
    float value;
    if (signed_of(raw) < 0) {
        const float halved = static_cast<float>(signed_of((raw >> 1) | (raw & 1u)));
        value = halved + halved;
    } else {
        value = static_cast<float>(signed_of(raw));
    }
    const s32 skip_ratio = s8_at(rt, self + 0x44u);
    give(ctx, static_cast<u32>(skip_ratio));
    const float unit = float_of(0x39800000u);
    const float scaled = value * unit;
    if (skip_ratio != 0) {
        give_float(ctx, scaled);
        put_float(rt, entry + 8u, scaled);
        return;
    }
    const float divisor = static_cast<float>(s16_at(rt, record));
    const float result = scaled * (numerator / divisor);
    give_float(ctx, result);
    put_float(rt, entry + 8u, result);
}

} // namespace st_08AD7E28
} // namespace gt::game

GT_DECOMP(0x08AD7E28u, gt::game::st_08AD7E28::func_08AD7E28, gt::ReturnKind::Word);
