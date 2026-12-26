// Structured rewrites of functions from 08900E14 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0890.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Float at index a2 of the table at word(a0 + 0x48) (entries 8 bytes, the second word points at floats indexed by a1 * 4).
// f0 = 0.0 unless a2 < the count at +0x44 (signed). v0 = 1 when in range, else 0 (and 0 is returned).
GT_FUNCTION(0x08900E14u, func_08900E14, Float, (Game &game, u32 self, u32 column, u32 index)) {
    const u32 count = word(game, self + 0x44u);
    const bool in_range = signed_of(index) < signed_of(count);
    if (!in_range) return 0.0f;
    const u32 entry = word(game, self + 0x48u) + index * 8u;
    return float_at(game, word(game, entry + 4u) + column * 4u);
}

// Float at index a2 of the table at word(a0 + 0x14) (entries 8 bytes, the second word points at floats indexed by a1 * 4).
// f0 = 0.0 unless a2 < the count at +0x10 (signed). v0 = 1 when in range, else 0 (and 0 is returned).
GT_FUNCTION(0x08900F20u, func_08900F20, Float, (Game &game, u32 self, u32 column, u32 index)) {
    const u32 count = word(game, self + 0x10u);
    const bool in_range = signed_of(index) < signed_of(count);
    if (!in_range) return 0.0f;
    const u32 entry = word(game, self + 0x14u) + index * 8u;
    return float_at(game, word(game, entry + 4u) + column * 4u);
}

// Reduces the angle f12 modulo the period at self + 0x14 into (-period, period]; returns the remainder in f0.
GT_FUNCTION(0x0890103Cu, func_0890103C, Float, (Game &game, u32 a0, float angle)) {
    const float period = float_at(game, a0 + 0x14u);
    if (period < angle) {
        const float steps = static_cast<float>(trunc_word(angle / period));
        angle -= period * steps;
    } else if (angle < 0.0f) {
        const float steps = static_cast<float>(trunc_word(angle / period - 1.0f));
        angle -= period * steps;
    }
    return angle;
}

// Fills out[0..2] from entry *index of the 12-byte table at obj + 0x78: out[0] = obj->+0x84,
// out[1] = obj->+0x8C + (packed & 0xFFFFFF) * 2, out[2] = out[1] + (packed >> 24) * 2. Returns out.
GT_FUNCTION(0x089032FCu, func_089032FC, Void, (Game &game, u32 out, u32 obj, u32 a2)) {
    const u32 index = word(game, a2);
    const u32 entry = word(game, obj + 0x78u) + index * 12u;
    const u32 first_value = word(game, obj + 0x84u);
    const u32 packed = word(game, entry + 8u);
    const u32 first = word(game, obj + 0x8Cu) + (packed & 0x00FFFFFFu) * 2u;
    const u32 second = first + (packed >> 24) * 2u;
    put(game, out, first_value);
    put(game, out + 4u, first);
    put(game, out + 8u, second);
}

// Float i of row j (rows of 8 bytes at +0x58, the float array at +4 of each); 0.0 unless j < the u16 count at +0x38.
GT_FUNCTION(0x0890337Cu, func_0890337C, Float, (Game &game, u32 self, u32 column, u32 row_index)) {
    const u32 count = u16_at(game, self + 0x38u);
    if (!(signed_of(row_index) < signed_of(count))) return 0.0f;
    const u32 row = word(game, self + 0x58u) + row_index * 8u;
    const u32 element = word(game, row + 4u) + column * 4u;
    return float_at(game, element);
}

// Calls 08905FB4(word(block + 4..0x10), argument) for each of the four words, then tail-calls it with word(block + 0x14).
GT_FUNCTION(0x08905FD8u, func_08905FD8, Void, (Game &game, u32 block, u32 value)) {
    Frame frame(game, 0x10u);
    for (u32 offset = 4u; offset <= 0x10u; offset += 4u) {
        func_08905FB4(game, word(game, block + offset), value);
    }
    frame.close();
    func_08905FB4(game, word(game, block + 0x14u), value);
}

// Tail-calls 089062A8(1, 0xFFFF).
GT_FUNCTION(0x089062F8u, func_089062F8, Word, (Game &game)) {
    return func_089062A8(game, 1u, 0xFFFFu);
}

// Tail-calls 08906670(1, 0xFFFF).
GT_FUNCTION(0x08906730u, func_08906730, Word, (Game &game)) {
    return func_08906670(game, 1u, 0xFFFFu);
}

// Builds the block *holder from the table at word(source) + 0x48: sets up its sub-objects with 08BD3400 / 089099B8 / 08BD31D4,
// stores 3 and 0x7F7FFFFF at +0x3C/+0x44, sets flag 0x20000 on two sub-objects, then copies source[0] to +0x14 and its counted pointer to +0x18.
GT_FUNCTION(0x0890673Cu, func_0890673C, Void, (Game &game, u32 holder, u32 source)) {
    constexpr u32 kFlag = 0x20000u;
    Frame frame(game, 0x20u);
    auto table = [&]() { return word(game, word(game, source) + 0x48u); };
    auto block = [&]() { return word(game, holder); };
    func_08BD3400(game, block() + 0x1Cu, word(game, table() + 4u));
    func_089099B8(game, block() + 0x28u, word(game, table() + 0x28u));
    put(game, block() + 0x3Cu, 3u);
    put_float(game, block() + 0x44u, float_of(0x7F7FFFFFu));
    {
        const u32 base = block() + 0x1Cu;
        put(game, base + 0x24u, word(game, base + 0x24u) | kFlag);
    }
    func_08BD31D4(game, block() + 0x48u, word(game, table() + 4u));
    {
        const u32 base = block() + 0x48u;
        put(game, base + 0x14u, word(game, base + 0x14u) | kFlag);
    }
    func_08BD31D4(game, block() + 0x64u, word(game, table() + 0xCu));
    func_08BD31D4(game, block() + 0x80u, word(game, table() + 8u));
    func_08BD3400(game, block() + 0x9Cu, word(game, table() + 0x10u));
    func_089099B8(game, block() + 0xA8u, word(game, table() + 0x2Cu));
    func_08BD31D4(game, block() + 0xC8u, word(game, table() + 0x14u));
    func_08BD3400(game, block() + 0xE4u, word(game, table() + 4u));
    {
        const u32 t = table();
        const u32 target = block() + 0xF0u;
        const u32 value = func_08BD2D68(game, word(game, t + 0x34u), word(game, t + 0x28u));
        func_089099B8(game, target, value);
    }
    func_08BD3400(game, block() + 0x110u, word(game, table() + 0x10u));
    {
        const u32 t = table();
        const u32 target = block() + 0x11Cu;
        const u32 value = func_08BD2D68(game, word(game, t + 0x3Cu), word(game, t + 0x2Cu));
        func_089099B8(game, target, value);
    }
    const u32 base = block();
    const u32 previous = word(game, base + 0x18u);
    const u32 object = word(game, source);
    const u32 counted = word(game, source + 4u);
    put(game, base + 0x14u, object);
    if (counted != previous) {
        retain_block(game, counted);
        release_block(game, previous);
        put(game, base + 0x18u, counted);
    }
}

} // namespace gt::game
