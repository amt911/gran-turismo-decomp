// Structured rewrites of functions from 08934120 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08934120 {

using namespace gt::game::structured;

// Reads the record selected by the key at object+0x40 / +0x44 into a frame via 0x08936584 and checks its byte +0x23:
// 0 or 2 answers 1, any other value 0.
void func_08934480(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x40u);
    const u32 reader = call(rt, ctx, 0x089363FCu, {self});
    call(rt, ctx, 0x08936584u, {reader, 0u, word(rt, self + 0x40u), word(rt, self + 0x44u), frame.at(0u)});
    const u32 flag = u8_at(rt, frame.at(0x23u));
    give(ctx, (flag == 0u || flag == 2u) ? 1u : 0u);
}

// Loads the record selected by (a2, a3) through 0x08936584 into self (a0), copies the frame record into self, runs
// 0x08934238(self), clears self+0x10 and answers 1 when 0x0892ED70(self) answers nonzero, else 0.
void func_08935098(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 context = argument(ctx, 1);
    const u32 first = argument(ctx, 2);
    const u32 second = argument(ctx, 3);
    GuestFrame frame(ctx, 0x150u);
    put(rt, frame.at(0xF0u), first);
    put(rt, frame.at(0xF4u), second);
    const u32 reader = call(rt, ctx, 0x089363FCu, {});
    if (call(rt, ctx, 0x089368DCu, {reader, context, word(rt, frame.at(0xF0u)), word(rt, frame.at(0xF4u))}) == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 header_reader = call(rt, ctx, 0x089363FCu, {});
    call(rt, ctx, 0x08936584u, {header_reader, context, word(rt, frame.at(0xF0u)), word(rt, frame.at(0xF4u)), frame.at(0u)});
    if (word(rt, frame.at(0u)) == 0xFFFFFFFFu && word(rt, frame.at(4u)) == 0xFFFFFFFFu) {
        give(ctx, 0u);
        return;
    }
    const u32 record_reader = call(rt, ctx, 0x089363FCu, {});
    if (call(rt, ctx, 0x089368DCu, {record_reader, 0u, word(rt, frame.at(0u)), word(rt, frame.at(4u))}) == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 loader = call(rt, ctx, 0x089363FCu, {});
    call(rt, ctx, 0x08936584u, {loader, 0u, word(rt, frame.at(0u)), word(rt, frame.at(4u)), frame.at(0x20u)});
    call(rt, ctx, 0x089322CCu, {self});

    const u32 w20 = word(rt, frame.at(0x20u)), w24 = word(rt, frame.at(0x24u)), w28 = word(rt, frame.at(0x28u));
    put(rt, frame.at(0x110u), w20);
    put(rt, frame.at(0x114u), w24);
    const u32 w50 = word(rt, frame.at(0x50u)), w54 = word(rt, frame.at(0x54u)), w2c = word(rt, frame.at(0x2Cu));
    put(rt, frame.at(0xF8u), w50);
    put(rt, frame.at(0xFCu), w54);
    const u32 w90 = word(rt, frame.at(0x90u)), w94 = word(rt, frame.at(0x94u));
    const u32 w48 = word(rt, frame.at(0x48u)), w4c = word(rt, frame.at(0x4Cu));
    const u32 w78 = word(rt, frame.at(0x78u)), w7c = word(rt, frame.at(0x7Cu));
    const u32 w68 = word(rt, frame.at(0x68u)), w6c = word(rt, frame.at(0x6Cu));
    const u32 w70 = word(rt, frame.at(0x70u)), w74 = word(rt, frame.at(0x74u));
    const u32 w30 = word(rt, frame.at(0x30u)), w34 = word(rt, frame.at(0x34u));
    const u32 wd8 = word(rt, frame.at(0xD8u)), wdc = word(rt, frame.at(0xDCu));
    const u32 we0 = word(rt, frame.at(0xE0u)), we4 = word(rt, frame.at(0xE4u));
    const u32 we8 = word(rt, frame.at(0xE8u)), wec = word(rt, frame.at(0xECu));
    const u32 w60 = word(rt, frame.at(0x60u)), w64 = word(rt, frame.at(0x64u));
    const u32 w58 = word(rt, frame.at(0x58u)), w5c = word(rt, frame.at(0x5Cu));
    put(rt, frame.at(0x100u), w90);
    put(rt, frame.at(0x104u), w94);
    const u32 w98 = word(rt, frame.at(0x98u)), w9c = word(rt, frame.at(0x9Cu));
    put(rt, frame.at(0x108u), w98);
    put(rt, frame.at(0x10Cu), w9c);
    const u32 wa0 = word(rt, frame.at(0xA0u)), wa4 = word(rt, frame.at(0xA4u));
    put(rt, self + 0x90u, wa0);
    put(rt, self + 0x94u, wa4);
    put(rt, self, word(rt, frame.at(0xF0u)));
    put(rt, self + 4u, word(rt, frame.at(0xF4u)));
    put(rt, self + 0x20u, w28);
    put(rt, self + 0x18u, word(rt, frame.at(0x110u)));
    put(rt, self + 0x1Cu, word(rt, frame.at(0x114u)));
    put(rt, self + 0x24u, w2c);
    put(rt, self + 0x28u, w48);
    put(rt, self + 0x2Cu, w4c);
    put(rt, self + 0x30u, w78);
    put(rt, self + 0x34u, w7c);
    put(rt, self + 0x38u, w68);
    put(rt, self + 0x3Cu, w6c);
    put(rt, self + 0x40u, w70);
    put(rt, self + 0x44u, w74);
    put(rt, self + 0x48u, w30);
    put(rt, self + 0x4Cu, w34);
    put(rt, self + 0x50u, wd8);
    put(rt, self + 0x54u, wdc);
    put(rt, self + 0x58u, we0);
    put(rt, self + 0x5Cu, we4);
    put(rt, self + 0x60u, we8);
    put(rt, self + 0x64u, wec);
    put(rt, self + 0x68u, w60);
    put(rt, self + 0x6Cu, w64);
    put(rt, self + 0x70u, w58);
    put(rt, self + 0x74u, w5c);
    put(rt, self + 0x78u, word(rt, frame.at(0xF8u)));
    put(rt, self + 0x7Cu, word(rt, frame.at(0xFCu)));
    put(rt, self + 0x80u, word(rt, frame.at(0x100u)));
    put(rt, self + 0x84u, word(rt, frame.at(0x104u)));
    put(rt, self + 0x88u, word(rt, frame.at(0x108u)));
    put(rt, self + 0x8Cu, word(rt, frame.at(0x10Cu)));
    put(rt, self + 8u, 0xFFFFFFFFu);
    put(rt, self + 0xCu, 0xFFFFFFFFu);
    put(rt, self + 0x98u, word(rt, frame.at(0xA8u)));
    put(rt, self + 0x9Cu, word(rt, frame.at(0xACu)));
    put(rt, self + 0xE8u, 0xFFFFFFFFu);
    put(rt, self + 0xA0u, word(rt, frame.at(0x80u)));
    put(rt, self + 0xA4u, word(rt, frame.at(0x84u)));
    put(rt, self + 0xA8u, word(rt, frame.at(0x88u)));
    put(rt, self + 0xACu, word(rt, frame.at(0x8Cu)));
    put(rt, self + 0xB0u, word(rt, frame.at(0xC8u)));
    put(rt, self + 0xB4u, word(rt, frame.at(0xCCu)));
    put(rt, self + 0xB8u, word(rt, frame.at(0xC0u)));
    put(rt, self + 0xBCu, word(rt, frame.at(0xC4u)));
    put(rt, self + 0xC0u, word(rt, frame.at(0xD0u)));
    put(rt, self + 0xC4u, word(rt, frame.at(0xD4u)));
    put(rt, self + 0xC8u, word(rt, frame.at(0xB8u)));
    put(rt, self + 0xCCu, word(rt, frame.at(0xBCu)));
    put(rt, self + 0xD0u, word(rt, frame.at(0xB0u)));
    put(rt, self + 0xD4u, word(rt, frame.at(0xB4u)));
    put(rt, self + 0xD8u, word(rt, frame.at(0x38u)));
    put(rt, self + 0xDCu, word(rt, frame.at(0x3Cu)));
    put(rt, self + 0xE0u, word(rt, frame.at(0x40u)));
    put(rt, self + 0xE4u, word(rt, frame.at(0x44u)));
    put(rt, self + 0xECu, 0xFFFFFFFFu);
    for (u32 offset = 0x18u; offset <= 0x60u; offset += 8u) {
        if (word(rt, self + offset) == 0xFFFFFFFFu && word(rt, self + offset + 4u) == 0xFFFFFFFFu) {
            give(ctx, 0u);
            return;
        }
    }
    call(rt, ctx, 0x08934238u, {self});
    put8(rt, self + 0x10u, 0u);
    const u32 answer = call(rt, ctx, 0x0892ED70u, {self}) != 0u ? 1u : 0u;
    give_pair(ctx, answer, answer);
}

// Loads a 0x28-byte record for (a0, a1, a2, a3) via 0x089363FC / 0x08936584 and copies its fields into the object at
// a0; then 0x089324B4(object) and, when it answers nonzero, stores the frame's first 16-bit word at object+0x156.
void func_089354CC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    const u32 third = argument(ctx, 3);
    GuestFrame frame(ctx, 0x50u);
    const u32 reader = call(rt, ctx, 0x089363FCu, {object, first});
    u32 answer = 0u;
    if (call(rt, ctx, 0x08936584u, {reader, first, second, third, frame.at(0u)}) != 0u) {
        put16(rt, object + 0x120u, u16_at(rt, frame.at(0x2u)));
        put8(rt, object + 0x122u, u8_at(rt, frame.at(0x14u)));
        put8(rt, object + 0x148u, u8_at(rt, frame.at(0xEu)));
        put8(rt, object + 0x14Au, u8_at(rt, frame.at(0xFu)));
        put8(rt, object + 0x14Cu, u8_at(rt, frame.at(0x10u)));
        put8(rt, object + 0x149u, u8_at(rt, frame.at(0x11u)));
        put8(rt, object + 0x14Bu, u8_at(rt, frame.at(0x12u)));
        put8(rt, object + 0x14Du, u8_at(rt, frame.at(0x13u)));
        put8(rt, object + 0x129u, u8_at(rt, frame.at(0xCu)));
        put8(rt, object + 0x12Au, u8_at(rt, frame.at(0xDu)));
        put8(rt, object + 0x13Eu, u8_at(rt, frame.at(0x19u)));
        put8(rt, object + 0x13Fu, u8_at(rt, frame.at(0x1Au)));
        put8(rt, object + 0x140u, u8_at(rt, frame.at(0x1Bu)));
        put8(rt, object + 0x141u, u8_at(rt, frame.at(0x1Cu)));
        put8(rt, object + 0x142u, u8_at(rt, frame.at(0x1Du)));
        put8(rt, object + 0x143u, u8_at(rt, frame.at(0x1Eu)));
        put8(rt, object + 0x144u, u8_at(rt, frame.at(0x1Fu)));
        put8(rt, object + 0x131u, u8_at(rt, frame.at(0x15u)));
        put8(rt, object + 0x145u, u8_at(rt, frame.at(0x20u)));
        put8(rt, object + 0x132u, u8_at(rt, frame.at(0x16u)));
        put8(rt, object + 0x138u, u8_at(rt, frame.at(0x17u)));
        put8(rt, object + 0x139u, u8_at(rt, frame.at(0x18u)));
        put8(rt, object + 0x146u, u8_at(rt, frame.at(0x21u)));
        put8(rt, object + 0x147u, u8_at(rt, frame.at(0x22u)));
        put16(rt, object + 0x134u, u16_at(rt, frame.at(0x4u)));
        put16(rt, object + 0x136u, u16_at(rt, frame.at(0x6u)));
        put8(rt, object + 0x13Au, u16_at(rt, frame.at(0x8u)));
        put8(rt, object + 0x13Bu, u16_at(rt, frame.at(0xAu)));
        put8(rt, object + 0x14Eu, u8_at(rt, frame.at(0x24u)));
        put8(rt, object + 0x14Fu, u8_at(rt, frame.at(0x23u)));
        answer = 1u;
        if (call(rt, ctx, 0x089324B4u, {object}) != 0u) put16(rt, object + 0x156u, u16_at(rt, frame.at(0u)));
    }
    give(ctx, answer);
}

// Reads the record selected by the key at object+0x30 / +0x34 into a frame and passes its word +0xC to 0x08937D90
// along with [reader + 0x1EC].
void func_08936370(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x90u);
    const u32 reader = call(rt, ctx, 0x089363FCu, {});
    call(rt, ctx, 0x08936584u, {reader, 0u, word(rt, self + 0x30u), word(rt, self + 0x34u), frame.at(0u)});
    const u32 again = call(rt, ctx, 0x089363FCu, {});
    const u32 target = word(rt, again + 0x1ECu);
    call(rt, ctx, 0x08937D90u, {target, word(rt, frame.at(0xCu))});
}

// Computes 0x0893656C(this, a, b) and 0x08936578(this, a, b) and tail-calls 0x08936544(this, second, first, c).
void func_08936584(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 a = argument(ctx, 2);
    const u32 b = argument(ctx, 3);
    const u32 c = argument(ctx, 4);
    u32 first;
    u32 second;
    {
        GuestFrame frame(ctx, 0x20u);
        first = call(rt, ctx, 0x0893656Cu, {self, 0u, a, b});
        second = call(rt, ctx, 0x08936578u, {self, 0u, a, b});
    }
    tail_call(ctx, 0x08936544u, {self, second, first, c});
}

} // namespace st_08934120
} // namespace gt::game

GT_DECOMP(0x08934480u, gt::game::st_08934120::func_08934480, gt::ReturnKind::Word);
GT_DECOMP(0x08935098u, gt::game::st_08934120::func_08935098, gt::ReturnKind::Word);
GT_DECOMP(0x089354CCu, gt::game::st_08934120::func_089354CC, gt::ReturnKind::Word);
GT_DECOMP(0x08936370u, gt::game::st_08934120::func_08936370, gt::ReturnKind::Word);
GT_DECOMP(0x08936584u, gt::game::st_08934120::func_08936584, gt::ReturnKind::Word);
