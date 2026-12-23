// Structured rewrites of functions from 08900E14 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08900E14 {

using namespace gt::game::structured;

// Float at index a2 of the table at word(a0 + 0x48) (entries 8 bytes, the second word points at floats indexed by a1 * 4).
// f0 = 0.0 unless a2 < the count at +0x44 (signed). v0 = 1 when in range, else 0 (and 0 is returned).
void func_08900E14(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 column = argument(ctx, 1);
    const u32 index = argument(ctx, 2);
    const u32 count = word(rt, self + 0x44u);
    const bool in_range = signed_of(index) < signed_of(count);
    give(ctx, in_range ? 1u : 0u);
    give_float(ctx, 0.0f);
    if (!in_range) return;
    const u32 entry = word(rt, self + 0x48u) + index * 8u;
    give_float(ctx, float_at(rt, word(rt, entry + 4u) + column * 4u));
}

// Float at index a2 of the table at word(a0 + 0x14) (entries 8 bytes, the second word points at floats indexed by a1 * 4).
// f0 = 0.0 unless a2 < the count at +0x10 (signed). v0 = 1 when in range, else 0 (and 0 is returned).
void func_08900F20(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 column = argument(ctx, 1);
    const u32 index = argument(ctx, 2);
    const u32 count = word(rt, self + 0x10u);
    const bool in_range = signed_of(index) < signed_of(count);
    give(ctx, in_range ? 1u : 0u);
    give_float(ctx, 0.0f);
    if (!in_range) return;
    const u32 entry = word(rt, self + 0x14u) + index * 8u;
    give_float(ctx, float_at(rt, word(rt, entry + 4u) + column * 4u));
}

// Reduces the angle f12 modulo the period at self + 0x14 into (-period, period]; returns the remainder in f0.
void func_0890103C(Runtime &rt, AllegrexContext &ctx) {
    const float period = float_at(rt, argument(ctx, 0) + 0x14u);
    float angle = float_argument(ctx, 0);
    if (period < angle) {
        const float steps = static_cast<float>(trunc_word(angle / period));
        angle -= period * steps;
    } else if (angle < 0.0f) {
        const float steps = static_cast<float>(trunc_word(angle / period - 1.0f));
        angle -= period * steps;
    }
    give_float(ctx, angle);
}

// Fills out[0..2] from entry *index of the 12-byte table at obj + 0x78: out[0] = obj->+0x84,
// out[1] = obj->+0x8C + (packed & 0xFFFFFF) * 2, out[2] = out[1] + (packed >> 24) * 2. Returns out.
void func_089032FC(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 obj = argument(ctx, 1);
    const u32 index = word(rt, argument(ctx, 2));
    const u32 entry = word(rt, obj + 0x78u) + index * 12u;
    const u32 first_value = word(rt, obj + 0x84u);
    const u32 packed = word(rt, entry + 8u);
    const u32 first = word(rt, obj + 0x8Cu) + (packed & 0x00FFFFFFu) * 2u;
    const u32 second = first + (packed >> 24) * 2u;
    put(rt, out, first_value);
    put(rt, out + 4u, first);
    put(rt, out + 8u, second);
    give(ctx, out);
}

// Float i of row j (rows of 8 bytes at +0x58, the float array at +4 of each); 0.0 unless j < the u16 count at +0x38.
void func_0890337C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 column = argument(ctx, 1);
    const u32 row_index = argument(ctx, 2);
    const u32 count = u16_at(rt, self + 0x38u);
    give(ctx, 0u);
    give_float(ctx, 0.0f);
    if (!(signed_of(row_index) < signed_of(count))) return;
    const u32 row = word(rt, self + 0x58u) + row_index * 8u;
    const u32 element = word(rt, row + 4u) + column * 4u;
    give(ctx, row);
    give_float(ctx, float_at(rt, element));
}

// Calls 08905FB4(word(block + 4..0x10), argument) for each of the four words, then tail-calls it with word(block + 0x14).
void func_08905FD8(Runtime &rt, AllegrexContext &ctx) {
    const u32 block = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    for (u32 offset = 4u; offset <= 0x10u; offset += 4u) {
        call(rt, ctx, 0x08905FB4u, {word(rt, block + offset), value});
    }
    tail_call(ctx, 0x08905FB4u, {word(rt, block + 0x14u), value});
}

// Tail-calls 089062A8(1, 0xFFFF).
void func_089062F8(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x089062A8u, {1u, 0xFFFFu});
}

// Tail-calls 08906670(1, 0xFFFF).
void func_08906730(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08906670u, {1u, 0xFFFFu});
}

// Builds the block *holder from the table at word(source) + 0x48: sets up its sub-objects with 08BD3400 / 089099B8 / 08BD31D4,
// stores 3 and 0x7F7FFFFF at +0x3C/+0x44, sets flag 0x20000 on two sub-objects, then copies source[0] to +0x14 and its counted pointer to +0x18.
void func_0890673C(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    constexpr u32 kFlag = 0x20000u;
    GuestFrame frame(ctx, 0x20u);
    auto table = [&]() { return word(rt, word(rt, source) + 0x48u); };
    auto block = [&]() { return word(rt, holder); };
    call(rt, ctx, 0x08BD3400u, {block() + 0x1Cu, word(rt, table() + 4u)});
    call(rt, ctx, 0x089099B8u, {block() + 0x28u, word(rt, table() + 0x28u)});
    put(rt, block() + 0x3Cu, 3u);
    put_float(rt, block() + 0x44u, float_of(0x7F7FFFFFu));
    {
        const u32 base = block() + 0x1Cu;
        put(rt, base + 0x24u, word(rt, base + 0x24u) | kFlag);
    }
    call(rt, ctx, 0x08BD31D4u, {block() + 0x48u, word(rt, table() + 4u)});
    {
        const u32 base = block() + 0x48u;
        put(rt, base + 0x14u, word(rt, base + 0x14u) | kFlag);
    }
    call(rt, ctx, 0x08BD31D4u, {block() + 0x64u, word(rt, table() + 0xCu)});
    call(rt, ctx, 0x08BD31D4u, {block() + 0x80u, word(rt, table() + 8u)});
    call(rt, ctx, 0x08BD3400u, {block() + 0x9Cu, word(rt, table() + 0x10u)});
    call(rt, ctx, 0x089099B8u, {block() + 0xA8u, word(rt, table() + 0x2Cu)});
    call(rt, ctx, 0x08BD31D4u, {block() + 0xC8u, word(rt, table() + 0x14u)});
    call(rt, ctx, 0x08BD3400u, {block() + 0xE4u, word(rt, table() + 4u)});
    {
        const u32 t = table();
        const u32 target = block() + 0xF0u;
        const u32 value = call(rt, ctx, 0x08BD2D68u, {word(rt, t + 0x34u), word(rt, t + 0x28u)});
        call(rt, ctx, 0x089099B8u, {target, value});
    }
    call(rt, ctx, 0x08BD3400u, {block() + 0x110u, word(rt, table() + 0x10u)});
    {
        const u32 t = table();
        const u32 target = block() + 0x11Cu;
        const u32 value = call(rt, ctx, 0x08BD2D68u, {word(rt, t + 0x3Cu), word(rt, t + 0x2Cu)});
        call(rt, ctx, 0x089099B8u, {target, value});
    }
    const u32 base = block();
    const u32 previous = word(rt, base + 0x18u);
    const u32 object = word(rt, source);
    const u32 counted = word(rt, source + 4u);
    give(ctx, base);
    give_pair(ctx, base, object);
    put(rt, base + 0x14u, object);
    if (counted != previous) {
        retain_block(rt, ctx, counted);
        release_block(rt, ctx, previous);
        put(rt, base + 0x18u, counted);
    }
}

// Adds a1 to the byte-swapped word at object + 4 and stores the byte-swapped sum back; tail-calls 0890815C(object, sum).
void func_08907634(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 value = __builtin_bswap32(__builtin_bswap32(word(rt, object + 4u)) + argument(ctx, 1));
    put(rt, object + 4u, value);
    tail_call(ctx, 0x0890815Cu, {object, __builtin_bswap32(value)});
}

} // namespace st_08900E14
} // namespace gt::game

GT_DECOMP(0x08900E14u, gt::game::st_08900E14::func_08900E14, gt::ReturnKind::Float);
GT_DECOMP(0x08900F20u, gt::game::st_08900E14::func_08900F20, gt::ReturnKind::Float);
GT_DECOMP(0x0890103Cu, gt::game::st_08900E14::func_0890103C, gt::ReturnKind::Float);
GT_DECOMP(0x089032FCu, gt::game::st_08900E14::func_089032FC, gt::ReturnKind::Word);
GT_DECOMP(0x0890337Cu, gt::game::st_08900E14::func_0890337C, gt::ReturnKind::Float);
GT_DECOMP(0x08905FD8u, gt::game::st_08900E14::func_08905FD8, gt::ReturnKind::Word);
GT_DECOMP(0x089062F8u, gt::game::st_08900E14::func_089062F8, gt::ReturnKind::Word);
GT_DECOMP(0x08906730u, gt::game::st_08900E14::func_08906730, gt::ReturnKind::Word);
GT_DECOMP(0x0890673Cu, gt::game::st_08900E14::func_0890673C, gt::ReturnKind::Word);
GT_DECOMP(0x08907634u, gt::game::st_08900E14::func_08907634, gt::ReturnKind::Word);
