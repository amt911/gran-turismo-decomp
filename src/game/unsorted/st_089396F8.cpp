// Structured rewrites of functions from 089396F8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089396F8 {

using namespace gt::game::structured;

// reader (a0), packed (a1), destination (a2): the top two bits of *packed choose the path. Kind 1 tail-calls
// memcpy(destination, packed+1, count); kinds 0 and 2 first fetch a length with 0x089396D8(reader, byte & 0x3F); kind 2
// then unpacks count bits, copying the set ones from after the bit array. Any other kind leaves v0 at 2 (the failed
// `kind == 2` test); kind 2 leaves v0 at the last byte loaded (0 if count <= 0, else the last bit byte).
void func_089396F8(Runtime &rt, AllegrexContext &ctx) {
    const u32 reader = argument(ctx, 0);
    const u32 packed = argument(ctx, 1);
    const u32 destination = argument(ctx, 2);
    u32 tail_source = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 count = word(rt, word(rt, reader + 4u) + 0x18u);
        const u32 header = u8_at(rt, packed);
        const u32 kind = header >> 6;
        const u32 masked = header & 0x3Fu;
        if (kind == 1u) {
            tail_source = packed + 1u;
        } else if (kind == 0u) {
            tail_source = call(rt, ctx, 0x089396D8u, {reader, masked});
        } else if (kind == 2u) {
            const u32 length = call(rt, ctx, 0x089396D8u, {reader, masked});
            call(rt, ctx, guest::memcpy, {destination, length, count});
            const s32 total = signed_of(count);
            // v0 is the last byte the loop loaded (slti at the loop tail, or the bit byte); when count <= 0 the
            // blez leaves v0 at sltu(0, count & 7).
            u32 last_loaded = (count & 7u) != 0u ? 1u : 0u;
            if (total > 0) {
                u32 source = packed + 1u + static_cast<u32>((total + 7) / 8);
                for (s32 i = 0; i != total; ++i) {
                    const u32 bit_byte = u8_at(rt, packed + 1u + (i >> 3));
                    last_loaded = bit_byte;
                    if (((bit_byte >> (i & 7)) & 1u) != 0u) {
                        put8(rt, destination + static_cast<u32>(i), u8_at(rt, source));
                        source += 1u;
                    }
                    last_loaded = static_cast<u32>(i + 1 < 0 ? 1 : 0);
                }
            }
            give(ctx, last_loaded);
            return;
        } else {
            // bnez jumps to the epilogue with v0 = 2 from the failed `kind == 2` test.
            give(ctx, 2u);
            return;
        }
    }
    tail_call(ctx, 0x08B79A88u, {destination, tail_source, word(rt, word(rt, reader + 4u) + 0x18u)});
}

// (object, index): float at the record (word(object+0xC)) for half-index index>>1: -f(+0x10) - (f(+0x318) - f(+0x330)) + f(+0xC).
void func_0893C91C(Runtime &rt, AllegrexContext &ctx) {
    const s32 index = static_cast<s32>(argument(ctx, 1)) >> 1;
    const u32 base = word(rt, argument(ctx, 0) + 0xCu);
    const u32 scaled = static_cast<u32>(index) * 4u;
    const u32 row = base + scaled;
    const u32 offset = static_cast<u32>(index) * 0x74u + 0x360u;
    const u32 record = base + offset;
    give(ctx, offset);
    const float first = -float_at(rt, record + 0x10u);
    const float second = float_at(rt, row + 0x318u) - float_at(rt, row + 0x330u);
    give_float(ctx, (first - second) + float_at(rt, record + 0xCu));
}

// Scales the float at +0x4A8 of the 0x268-byte slots of the object (a0): slots 0-2 for mode (a1) 0, 3-5 for mode 1, else all
// six; zero floats are left alone. Byte +0x13E2 then says whether the floats at +0x4B0 and +0xBE8 differ.
void func_08942548(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 mode = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    s32 first = 0;
    s32 end = 3;
    if (mode == 1u) {
        first = 3;
        end = 6;
    } else if (mode != 0u) {
        end = 6;
    }
    u32 slot = object + static_cast<u32>(first) * 0x268u + 0x4A0u;
    u32 index = static_cast<u32>(first);
    for (s32 count = first; count != end; ++count, ++index, slot += 0x268u) {
        const float stored = float_at(rt, slot + 8u);
        if (stored == 0.0f) continue;
        const u32 pair = index / 3u;
        const float half = float_at(rt, object + 0x13D0u + pair * 4u) * 0.5f;
        const float input = half + float_at(rt, object + 0x3A4u + pair * 116u);
        const float mixed = call_float(rt, ctx, 0x08946C58u, {object, pair * 2u}, {input});
        const float before = float_at(rt, slot + 8u);
        const float factor = call_float(rt, ctx, 0x089467ACu, {slot + 0x22Cu}, {mixed});
        put_float(rt, slot + 8u, before * factor);
    }
    const float left = float_at(rt, object + 0x4B0u);
    const float right = float_at(rt, object + 0xBE8u);
    put8(rt, object + 0x13E2u, 0u);
    if (!(left == right)) {
        give(ctx, 1u);
        put8(rt, object + 0x13E2u, 1u);
    }
}

} // namespace st_089396F8
} // namespace gt::game

GT_DECOMP(0x089396F8u, gt::game::st_089396F8::func_089396F8, gt::ReturnKind::Word);
GT_DECOMP(0x0893C91Cu, gt::game::st_089396F8::func_0893C91C, gt::ReturnKind::Float);
GT_DECOMP(0x08942548u, gt::game::st_089396F8::func_08942548, gt::ReturnKind::Word);
