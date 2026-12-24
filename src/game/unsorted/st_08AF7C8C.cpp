// Structured rewrites of functions from 08AF7C8C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AF7C8C {

using namespace gt::game::structured;

// Stores the record (a1, a2, a3, t0) at 0x08D471C4 + index * 16 (index = a0) and clears the word at 0x08D471C0.
// v0 = 0x08D40000 (the upper half of that address).
void func_08AF7C8C(Runtime &rt, AllegrexContext &ctx) {
    const u32 index = argument(ctx, 0);
    const u32 field_0 = argument(ctx, 1);
    const u32 field_4 = argument(ctx, 2);
    const u32 field_8 = argument(ctx, 3);
    const u32 field_c = argument(ctx, 4);
    const u32 entry = 0x08D471C4u + index * 16u;
    put(rt, entry + 0xCu, field_c);
    put(rt, entry, field_0);
    put(rt, entry + 4u, field_4);
    put(rt, entry + 8u, field_8);
    put(rt, 0x08D471C0u, 0u);
    give(ctx, 0x08D40000u);
}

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

// Tail call to 0x08B52B08 with a pointer to arg0+0x2C, arg1, arg2 and a3 = 0.
void func_08AFA57C(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    tail_call(ctx, 0x08B52B08u, {argument(ctx, 0) + 0x2Cu, argument(ctx, 1), argument(ctx, 2), 0u});
}

// Loads the pointer at arg0+0x4C and tail-calls 0x08AFC7C8 with it (v0 holds it too); returns v0 = 0 when it is null.
void func_08AFC88C(Runtime &rt, AllegrexContext &ctx) {
    const u32 pointer = word(rt, argument(ctx, 0) + 0x4Cu);
    give(ctx, pointer);
    if (pointer == 0u) return;
    tail_call(ctx, 0x08AFC7C8u, {pointer, argument(ctx, 1), argument(ctx, 2), argument(ctx, 3)});
}

// As 0x08B063FC for the two-sided blocks: a0 the object, a2 / a3 / t0 the sources, a1 the table for 0x08B06978, t1 / t2 the
// two fields of the packed words; f12 / f13 go to 0x08B061D8. Each of the three blocks is blended by 0x08B06978. Returns 3.
void func_08B06C10(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 table = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    const u32 left = argument(ctx, 3);
    const u32 right = argument(ctx, 4);
    const u32 middle = argument(ctx, 5);
    const u32 top = argument(ctx, 6);
    const float scale = float_argument(ctx, 0);
    const float cap = float_argument(ctx, 1);
    GuestFrame frame(ctx, 0xF0u);
    put(rt, frame.at(0xA4u), table);
    put(rt, frame.at(0xA8u), middle);
    put(rt, frame.at(0xACu), top);

    put(rt, frame.at(0xA0u), source + 0x18u);
    const u64 difference = call_wide(rt, ctx, 0x08BDCCB8u, {right + 0x20u, source + 0x18u});
    put(rt, frame.at(0x48u), static_cast<u32>(difference));
    put(rt, frame.at(0x4Cu), static_cast<u32>(difference >> 32));
    put(rt, frame.at(0x90u), static_cast<u32>(difference));
    put(rt, frame.at(0x94u), static_cast<u32>(difference >> 32));
    const u64 sum = call_wide(rt, ctx, 0x08C4AC70u, {frame.at(0x48u), left + 0x20u});
    put(rt, frame.at(0x50u), static_cast<u32>(sum));
    put(rt, frame.at(0x54u), static_cast<u32>(sum >> 32));
    put(rt, frame.at(0x90u), static_cast<u32>(sum));
    put(rt, frame.at(0x94u), static_cast<u32>(sum >> 32));
    const u64 projected = call_wide(rt, ctx, 0x08C4ACACu, {frame.at(0x50u), source + 0xCu});
    const u32 holder = static_cast<u32>(projected);
    const u32 third = static_cast<u32>(projected >> 32);
    put(rt, frame.at(0x5Cu), third);
    put(rt, frame.at(0x94u), third);
    put(rt, frame.at(0x90u), holder);
    put(rt, frame.at(0x58u), holder);
    const u32 pair = word(rt, holder);
    call(rt, ctx, 0x08BAE2FCu, {frame.at(0x78u), word(rt, pair), word(rt, pair + 4u)});
    call(rt, ctx, 0x08BAC428u, {frame.at(0x6Cu), frame.at(0x78u), word(rt, holder + 4u)});
    call(rt, ctx, 0x08BAC428u, {frame.at(0x60u), frame.at(0x6Cu), word(rt, frame.at(0x5Cu))});

    for (u32 axis = 0u; axis < 3u; ++axis) {
        const u32 block = object + axis * 0x70u;
        // Row `axis` of an identity: 1 in its own column, the other two cleared from the last one down.
        put_float(rt, block + axis * 4u, 1.0f);
        for (u32 column = 3u; column-- > 0u;) {
            if (column != axis) put(rt, block + column * 4u, 0u);
        }
        const u64 along = call_wide(rt, ctx, 0x08BAE264u, {source + 0xCu, block});
        const u32 along_slot = frame.at(0x40u - axis * 0x10u);
        put(rt, frame.at(0x94u), static_cast<u32>(along >> 32));
        put(rt, along_slot + 4u, static_cast<u32>(along >> 32));
        put(rt, frame.at(0x90u), static_cast<u32>(along));
        put(rt, along_slot, static_cast<u32>(along));
        call(rt, ctx, 0x08BAE2B0u, {block + 0xCu, static_cast<u32>(along), static_cast<u32>(along >> 32)});
        const u32 value = call(rt, ctx, 0x08C46D64u, {block});
        put(rt, frame.at(0x14u - axis * 8u), value);
        call(rt, ctx, 0x08BAE364u, {block + 0x18u, value});

        const u64 across = call_wide(rt, ctx, 0x08BAE264u, {word(rt, frame.at(0xA0u)), block});
        const u32 across_slot = frame.at(0x38u - axis * 0x10u);
        put(rt, across_slot + 4u, static_cast<u32>(across >> 32));
        put(rt, frame.at(0x94u), static_cast<u32>(across >> 32));
        put(rt, across_slot, static_cast<u32>(across));
        put(rt, frame.at(0x90u), static_cast<u32>(across));
        const u32 scaled = call(rt, ctx, 0x08C4ACC8u, {across_slot});
        put(rt, frame.at(0x10u - axis * 8u), scaled);
        call(rt, ctx, 0x08BAE2B0u, {frame.at(0x78u), word(rt, scaled), word(rt, scaled + 4u)});
        call(rt, ctx, 0x08BAE364u, {block + 0x24u, frame.at(0x78u)});

        const float sample = float_at(rt, source + 0x34u + axis * 4u);
        const float weight = float_at(rt, frame.at(0x60u + axis * 4u));
        put_float(rt, block + 0x68u, float_of(0xFF7FFFFFu));
        put_float(rt, block + 0x60u, sample);
        const float result = call_float(rt, ctx, 0x08B061D8u, {block, left, right}, {scale, cap, weight});
        const u32 packed = word(rt, block + 0x6Cu);
        put_float(rt, block + 0x64u, result);
        const u32 low_field = with_bit_field(packed, 0xFFFu, 0u, 12u);
        const u32 middle_field = with_bit_field(low_field, word(rt, frame.at(0xA8u)), 12u, 10u);
        put(rt, block + 0x6Cu, with_bit_field(middle_field, word(rt, frame.at(0xACu)), 22u, 10u));
        call(rt, ctx, 0x08B06978u, {block, left, right, word(rt, frame.at(0xA4u))});
    }
    give(ctx, 3u);
}

// Atomically clears the flag at (*arg0)+0x1A8 when it is 2; any other value is left alone. Returns v0 = 1 either way.
void func_08B08D54(Runtime &rt, AllegrexContext &ctx) {
    const u32 flag = word(rt, argument(ctx, 0)) + 0x1A8u;
    if (word(rt, flag) == 2u) put(rt, flag, 0u);
    give(ctx, 1u);
}

} // namespace st_08AF7C8C
} // namespace gt::game

GT_DECOMP(0x08AF7C8Cu, gt::game::st_08AF7C8C::func_08AF7C8C, gt::ReturnKind::Word);
GT_DECOMP(0x08AF9298u, gt::game::st_08AF7C8C::func_08AF9298, gt::ReturnKind::DoubleWord);
GT_DECOMP(0x08AFA57Cu, gt::game::st_08AF7C8C::func_08AFA57C, gt::ReturnKind::Word);
GT_DECOMP(0x08AFC88Cu, gt::game::st_08AF7C8C::func_08AFC88C, gt::ReturnKind::Word);
GT_DECOMP(0x08B06C10u, gt::game::st_08AF7C8C::func_08B06C10, gt::ReturnKind::Word);
GT_DECOMP(0x08B08D54u, gt::game::st_08AF7C8C::func_08B08D54, gt::ReturnKind::Word);
