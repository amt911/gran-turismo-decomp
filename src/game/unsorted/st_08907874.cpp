// Structured rewrites of functions from 08907874 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08907874 {

using namespace gt::game::structured;

// Adds the delta (a1) to the pointer and count fields of the object (a0) at +0x34..+0x58, +0x64, +0x68 and +0x70, and
// adds the delta to the word at +0x6C (which becomes the new delta). v0 / v1 end at the new +0x70 / +0x34 values.
void func_08908098(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 delta = argument(ctx, 1);
    const u32 fields[] = {0x34u, 0x38u, 0x3Cu, 0x40u, 0x44u, 0x48u, 0x4Cu, 0x50u, 0x54u, 0x58u, 0x64u, 0x68u, 0x70u};
    u32 updated[13];
    for (u32 i = 0; i < 13u; ++i) updated[i] = word(rt, self + fields[i]) + delta;
    const u32 next = delta + word(rt, self + 0x6Cu);
    for (u32 i = 0; i < 13u; ++i) put(rt, self + fields[i], updated[i]);
    put(rt, self + 0x6Cu, next);
    give_pair(ctx, updated[12], updated[0]);
}

// Smallest squared distance from the point a1 (three floats) to the `count` points of 12 bytes each (count = halfword +2
// of a0, points pointer at a0+0xC). f0 and f6 = that distance, the largest float when there are none; v0 = the pointer
// past the last point.
void func_08908DD0(Runtime &rt, AllegrexContext &ctx) {
    const u32 count = u16_at(rt, argument(ctx, 0) + 2u);
    const u32 point = argument(ctx, 1);
    const u32 points = word(rt, argument(ctx, 0) + 0xCu);
    float best = float_of(0x7F7FFFFFu);
    u32 cursor = points;
    if (static_cast<s32>(count) > 0) {
        const float x = float_at(rt, point);
        const float y = float_at(rt, point + 4u);
        const float z = float_at(rt, point + 8u);
        u32 index = 0u;
        do {
            const float dx = x - float_at(rt, cursor);
            const float dy = y - float_at(rt, cursor + 4u);
            const float dz = z - float_at(rt, cursor + 8u);
            const float distance = dx * dx + dy * dy + dz * dz;
            ++index;
            if (distance < best) best = distance;
            cursor += 0xCu;
        } while (index != count);
    }
    give(ctx, cursor);
    give_float(ctx, best);
}

// Resets the record at a0: unless its key (word at a0) already equals a1, stores key = a1, zeroes +0x10 and puts the
// largest float (0x7F7FFFFF) at +4, +8 and +0xC. f0 = that float on every path; v0 = the old key.
void func_089099B8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 key = word(rt, self);
    const float largest = float_of(0x7F7FFFFFu);
    give(ctx, key);
    give_float(ctx, largest);
    if (key == argument(ctx, 1)) return;
    put_float(rt, self + 4u, largest);
    put(rt, self, argument(ctx, 1));
    put(rt, self + 0x10u, 0u);
    put_float(rt, self + 0xCu, largest);
    put_float(rt, self + 8u, largest);
}

// Looks up index a1 in the table at word(a0+0x10) (halfword count at +0, halfword entries from +2); returns the entry
// (0 when the table is null or the index is not below the count).
void func_089099FC(Runtime &rt, AllegrexContext &ctx) {
    const u32 table = word(rt, argument(ctx, 0) + 0x10u);
    const u32 index = argument(ctx, 1);
    u32 entry = 0u;
    if (table != 0u && index < u16_at(rt, table)) entry = u16_at(rt, table + index * 2u + 2u);
    give(ctx, entry);
}

// Whether bit `bit` (a1) of the word at *a0 is set.
void func_0890B014(Runtime &rt, AllegrexContext &ctx) {
    const u32 mask = 1u << (argument(ctx, 1) & 31u);
    const u32 word_address = word(rt, argument(ctx, 0));
    give(ctx, (word(rt, word_address) & mask) != 0u ? 1u : 0u);
}

// Sets (a2 low byte nonzero) or clears bit `bit` (a1) of the word at *a0; returns the new word in v0.
void func_0890B030(Runtime &rt, AllegrexContext &ctx) {
    const u32 mask = 1u << (argument(ctx, 1) & 31u);
    const bool on = (argument(ctx, 2) & 0xFFu) != 0u;
    const u32 target = word(rt, argument(ctx, 0));
    const u32 current = word(rt, target);
    const u32 value = on ? current | mask : current & ~mask;
    put(rt, target, value);
    give(ctx, value);
}

// Calls 0x0890B19C with 1 and 0xFFFF; takes no arguments of its own.
void func_0890B20C(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x0890B19Cu, {1u, 0xFFFFu});
}

} // namespace st_08907874
} // namespace gt::game

GT_DECOMP(0x08908098u, gt::game::st_08907874::func_08908098, gt::ReturnKind::Word);
GT_DECOMP(0x08908DD0u, gt::game::st_08907874::func_08908DD0, gt::ReturnKind::Float);
GT_DECOMP(0x089099B8u, gt::game::st_08907874::func_089099B8, gt::ReturnKind::Word);
GT_DECOMP(0x089099FCu, gt::game::st_08907874::func_089099FC, gt::ReturnKind::Word);
GT_DECOMP(0x0890B014u, gt::game::st_08907874::func_0890B014, gt::ReturnKind::Word);
GT_DECOMP(0x0890B030u, gt::game::st_08907874::func_0890B030, gt::ReturnKind::Word);
GT_DECOMP(0x0890B20Cu, gt::game::st_08907874::func_0890B20C, gt::ReturnKind::Word);
