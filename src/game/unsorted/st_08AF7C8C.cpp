// Structured rewrites of functions from 08AF7C8C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AF7C8C {

using namespace gt::game::structured;

// Counts v1 up past the halfword at arg0+0x1E: returns v1 = count + 1 and v0 = 0. When the count is 0, v1 = 0 and v0 is
// left alone.
void func_08AF9298(Runtime &rt, AllegrexContext &ctx) {
    const u32 count = u16_at(rt, argument(ctx, 0) + 0x1Eu);
    if (count == 0u) {
        give_pair(ctx, given(ctx), 0u);
        return;
    }
    u32 next = 1u;
    bool more = true;
    while (more) {
        more = next < count;
        next += 1u;
    }
    give_pair(ctx, 0u, next);
}

} // namespace st_08AF7C8C
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08AF7C8C;

// Stores the record (a1, a2, a3, t0) at 0x08D471C4 + index * 16 (index = a0) and clears the word at 0x08D471C0.
// v0 = 0x08D40000 (the upper half of that address).
GT_FUNCTION(0x08AF7C8Cu, func_08AF7C8C, Word, (Game &game, u32 index, u32 field_0, u32 field_4, u32 field_8, u32 field_c)) {
    const u32 entry = 0x08D471C4u + index * 16u;
    put(game, entry + 0xCu, field_c);
    put(game, entry, field_0);
    put(game, entry + 4u, field_4);
    put(game, entry + 8u, field_8);
    put(game, 0x08D471C0u, 0u);
    return 0x08D40000u;
}

// Tail call to 0x08B52B08 with a pointer to arg0+0x2C, arg1, arg2 and a3 = 0.
GT_FUNCTION(0x08AFA57Cu, func_08AFA57C, Word, (Game &game, u32 a0, u32 a1, u32 a2)) {
    return func_08B52B08(game, a0 + 0x2Cu, a1, a2);
}

// Loads the pointer at arg0+0x4C and tail-calls 0x08AFC7C8 with it (v0 holds it too); returns v0 = 0 when it is null.
GT_FUNCTION(0x08AFC88Cu, func_08AFC88C, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    const u32 pointer = word(game, a0 + 0x4Cu);
    if (pointer == 0u) return;
    func_08AFC7C8(game, pointer, a1, a2);
}

// As 0x08B063FC for the two-sided blocks: a0 the object, a2 / a3 / t0 the sources, a1 the table for 0x08B06978, t1 / t2 the
// two fields of the packed words; f12 / f13 go to 0x08B061D8. Each of the three blocks is blended by 0x08B06978. Returns 3.
GT_FUNCTION(0x08B06C10u, func_08B06C10, Word,
            (Game &game, u32 object, u32 table, u32 source, u32 left, u32 right, u32 middle, u32 top, float scale, float cap)) {
    Frame frame(game, 0xF0u);
    put(game, frame.at(0xA4u), table);
    put(game, frame.at(0xA8u), middle);
    put(game, frame.at(0xACu), top);

    put(game, frame.at(0xA0u), source + 0x18u);
    const u64 difference = func_08BDCCB8(game, right + 0x20u, source + 0x18u);
    put(game, frame.at(0x48u), static_cast<u32>(difference));
    put(game, frame.at(0x4Cu), static_cast<u32>(difference >> 32));
    put(game, frame.at(0x90u), static_cast<u32>(difference));
    put(game, frame.at(0x94u), static_cast<u32>(difference >> 32));
    const u64 sum = func_08C4AC70(game, frame.at(0x48u), left + 0x20u);
    put(game, frame.at(0x50u), static_cast<u32>(sum));
    put(game, frame.at(0x54u), static_cast<u32>(sum >> 32));
    put(game, frame.at(0x90u), static_cast<u32>(sum));
    put(game, frame.at(0x94u), static_cast<u32>(sum >> 32));
    const u64 projected = func_08C4ACAC(game, frame.at(0x50u), source + 0xCu);
    const u32 holder = static_cast<u32>(projected);
    const u32 third = static_cast<u32>(projected >> 32);
    put(game, frame.at(0x5Cu), third);
    put(game, frame.at(0x94u), third);
    put(game, frame.at(0x90u), holder);
    put(game, frame.at(0x58u), holder);
    const u32 pair = word(game, holder);
    func_08BAE2FC(game, frame.at(0x78u), word(game, pair), word(game, pair + 4u));
    func_08BAC428(game, frame.at(0x6Cu), frame.at(0x78u), word(game, holder + 4u));
    func_08BAC428(game, frame.at(0x60u), frame.at(0x6Cu), word(game, frame.at(0x5Cu)));

    for (u32 axis = 0u; axis < 3u; ++axis) {
        const u32 block = object + axis * 0x70u;
        // Row `axis` of an identity: 1 in its own column, the other two cleared from the last one down.
        put_float(game, block + axis * 4u, 1.0f);
        for (u32 column = 3u; column-- > 0u;) {
            if (column != axis) put(game, block + column * 4u, 0u);
        }
        const u64 along = func_08BAE264(game, source + 0xCu, block);
        const u32 along_slot = frame.at(0x40u - axis * 0x10u);
        put(game, frame.at(0x94u), static_cast<u32>(along >> 32));
        put(game, along_slot + 4u, static_cast<u32>(along >> 32));
        put(game, frame.at(0x90u), static_cast<u32>(along));
        put(game, along_slot, static_cast<u32>(along));
        func_08BAE2B0(game, block + 0xCu, static_cast<u32>(along), static_cast<u32>(along >> 32));
        const u32 value = func_08C46D64(game, block);
        put(game, frame.at(0x14u - axis * 8u), value);
        func_08BAE364(game, block + 0x18u, value);

        const u64 across = func_08BAE264(game, word(game, frame.at(0xA0u)), block);
        const u32 across_slot = frame.at(0x38u - axis * 0x10u);
        put(game, across_slot + 4u, static_cast<u32>(across >> 32));
        put(game, frame.at(0x94u), static_cast<u32>(across >> 32));
        put(game, across_slot, static_cast<u32>(across));
        put(game, frame.at(0x90u), static_cast<u32>(across));
        const u32 scaled = func_08C4ACC8(game, across_slot);
        put(game, frame.at(0x10u - axis * 8u), scaled);
        func_08BAE2B0(game, frame.at(0x78u), word(game, scaled), word(game, scaled + 4u));
        func_08BAE364(game, block + 0x24u, frame.at(0x78u));

        const float sample = float_at(game, source + 0x34u + axis * 4u);
        const float weight = float_at(game, frame.at(0x60u + axis * 4u));
        put_float(game, block + 0x68u, float_of(0xFF7FFFFFu));
        put_float(game, block + 0x60u, sample);
        const float result = func_08B061D8(game, block, left, right, scale, cap, weight);
        const u32 packed = word(game, block + 0x6Cu);
        put_float(game, block + 0x64u, result);
        const u32 low_field = with_bit_field(packed, 0xFFFu, 0u, 12u);
        const u32 middle_field = with_bit_field(low_field, word(game, frame.at(0xA8u)), 12u, 10u);
        put(game, block + 0x6Cu, with_bit_field(middle_field, word(game, frame.at(0xACu)), 22u, 10u));
        func_08B06978(game, block, left, right, word(game, frame.at(0xA4u)));
    }
    return 3u;
}

// Atomically clears the flag at (*arg0)+0x1A8 when it is 2; any other value is left alone. Returns v0 = 1 either way.
GT_FUNCTION(0x08B08D54u, func_08B08D54, Void, (Game &game, u32 a0)) {
    const u32 flag = word(game, a0) + 0x1A8u;
    if (word(game, flag) == 2u) put(game, flag, 0u);
}

} // namespace gt::game

GT_DECOMP(0x08AF9298u, gt::game::st_08AF7C8C::func_08AF9298, gt::ReturnKind::DoubleWord);
