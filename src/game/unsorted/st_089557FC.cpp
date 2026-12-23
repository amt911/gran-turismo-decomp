// Structured rewrites of functions from 089557FC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089557FC {

using namespace gt::game::structured;

// If 0x089557AC(object) succeeds, returns the signed half at word(object + 8) + 0x74C; 0 otherwise.
void func_089557FC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 inner = word(rt, object + 8u);  // loaded in the call's delay slot, before 0x089557AC
    const u32 found = call(rt, ctx, 0x089557ACu, {object});
    u32 value = 0u;
    if (found != 0u) value = static_cast<u32>(s16_at(rt, inner + 0x74Cu));
    give(ctx, value);
}

// For i = 0..3 calls 0x08955300(object, i) and stores the float argument at result + 0x84.
void func_08956758(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const float value = float_argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    for (u32 i = 0u; i < 4u; ++i) {
        const u32 result = call(rt, ctx, 0x08955300u, {object, i});
        put_float(rt, result + 0x84u, value);
    }
}

// Calls 0x08959180(a0, a1, a2, a3, t0) for a record; when the record's +0xA4 flag is set, stores (record[0x38] - record[0]) / 3
// (signed) at a2, the flag at a3, record[0xA8] at t0 and returns 1; otherwise returns 0.
void func_089592BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 outQuotient = argument(ctx, 2);
    const u32 outFlag = argument(ctx, 3);
    const u32 outExtra = argument(ctx, 4);
    GuestFrame frame(ctx, 0x10u);
    const u32 record = call(rt, ctx, 0x08959180u, {argument(ctx, 0), argument(ctx, 1), outQuotient, outFlag, outExtra});
    const u32 flag = word(rt, record + 0xA4u);
    u32 found = 0u;
    if (flag != 0u) {
        const s32 span = s32_at(rt, record + 0x38u) - s32_at(rt, record);
        put(rt, outQuotient, static_cast<u32>(span / 3));
        put(rt, outFlag, flag);
        put(rt, outExtra, word(rt, record + 0xA8u));
        found = 1u;
    }
    give(ctx, found);
}

// Updates the record 0x08959180 returns for owner a0 with packet a1 (its first word an id) and new id a2: moves the
// record's 0x34 bytes at +4 to +0x3C, sets the new id at +0x38, copies the packet's 0x34 bytes to +4, then advances the
// state at +0xA0 and its counters; returns 1 for an id of 0 or -1, the packet's id when unchanged, -1/1/2 by state,
// else the new +0xA4 count.
void func_08959C9C(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    const u32 packet = argument(ctx, 1);
    const u32 id = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    if (word(rt, packet) + 1u < 2u) {
        give(ctx, 1u);
        return;
    }
    const u32 record = call(rt, ctx, 0x08959180u, {word(rt, owner), u8_at(rt, word(rt, owner + 8u))});
    if (word(rt, record + 4u) == word(rt, packet)) {
        give(ctx, word(rt, packet));
        return;
    }
    put(rt, record + 0x70u, word(rt, record + 0x38u));
    for (u32 i = 0u; i < 0x34u; i += 4u) put(rt, record + 0x3Cu + i, word(rt, record + 4u + i));
    put(rt, record + 0x38u, id);
    for (u32 i = 0u; i < 0x34u; i += 4u) put(rt, record + 4u + i, word(rt, packet + i));
    if (word(rt, record) == 0xFFFFFFFFu) put(rt, record, id);
    const u32 state = word(rt, record + 0xA0u);
    if (state == 0u) {
        give(ctx, 0xFFFFFFFFu);
        return;
    }
    if (state == 3u) {
        give(ctx, 1u);
        return;
    }
    if (state == 1u) {
        put(rt, record + 0xA0u, 2u);
        give(ctx, 2u);
        return;
    }
    const s32 first = s32_at(rt, record + 4u);
    const s32 limit = s32_at(rt, record + 0x3Cu);
    const s32 available = s32_at(rt, record + 0x38u);
    const s32 previous = s32_at(rt, record + 0x70u);
    if (first < limit && available > 0 && previous > 0 && first > 0 && limit > 0)
        put(rt, record + 0xA8u, word(rt, record + 0xA8u) + 1u);
    s32 left = available - previous;
    if (left < 0) left = 0;
    put(rt, record + 0xACu, word(rt, record + 0xACu) + static_cast<u32>(left));
    if (s32_at(rt, record + 0xB0u) < left) put(rt, record + 0xB0u, static_cast<u32>(left));
    if (left >= 0x258) put(rt, record + 0xB4u, word(rt, record + 0xB4u) + 1u);
    s32 moved = static_cast<s32>(id - static_cast<u32>(first));
    if (moved < 0) moved = 0;
    put(rt, record + 0xB8u, word(rt, record + 0xB8u) + static_cast<u32>(moved));
    if (s32_at(rt, record + 0xBCu) < moved) put(rt, record + 0xBCu, static_cast<u32>(moved));
    if (moved >= 0x5DC) put(rt, record + 0xC0u, word(rt, record + 0xC0u) + 1u);
    const u32 count = word(rt, record + 0xA4u);
    const u32 next = count + 1u;
    if (count != 0u) {
        const s32 earlier = s32_at(rt, record + 0xCCu);
        put(rt, record + 0xC4u, word(rt, record + 0xC4u) + static_cast<u32>(earlier));
        if (s32_at(rt, record + 0xC8u) < earlier) put(rt, record + 0xC8u, static_cast<u32>(earlier));
        if (earlier >= 0x708) put(rt, record + 0xD0u, word(rt, record + 0xD0u) + 1u);
    }
    put(rt, record + 0xA4u, next);
    put(rt, record + 0xCCu, static_cast<u32>(moved));
    give(ctx, next);
}

// If 0x0895B59C(object) succeeds and the flag word at 0x08CF35DC is set, stores the float at word(object + 8) + 0x780
// at *out and returns 1; otherwise 0.
void func_0895B5B0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 out = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 called_ok = call(rt, ctx, 0x0895B59Cu, {object, out});
    u32 result = 0u;
    if (called_ok != 0u && word(rt, 0x08CF35DCu) != 0u) {
        const float value = float_at(rt, word(rt, object + 8u) + 0x780u);
        give_float(ctx, value);
        put_float(rt, out, value);
        result = 1u;
    }
    give(ctx, result);
}

// If 0x0895B59C(object) succeeds and the flag word at 0x08CF35CC is set, stores the float at word(object + 8) + 0x77C
// at *out and returns 1; otherwise 0.
void func_0895B60C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 out = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 called_ok = call(rt, ctx, 0x0895B59Cu, {object, out});
    u32 result = 0u;
    if (called_ok != 0u && word(rt, 0x08CF35CCu) != 0u) {
        const float value = float_at(rt, word(rt, object + 8u) + 0x77Cu);
        give_float(ctx, value);
        put_float(rt, out, value);
        result = 1u;
    }
    give(ctx, result);
}

// If the world is ready (0x0895B59C, flag at 0x08CF35A0), the car state at word(object + 8) is not mode 2, not flagged
// at +0xE, not at full grip (+0x564 == 1.0f) and has a slip record at +0x778: stores the record's +0xC and +0x10
// floats at a and b, the world's +0x24 and +0x28 words at c and d, and returns 1; otherwise 0.
void func_0895B668(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 outA = argument(ctx, 1);
    const u32 outB = argument(ctx, 2);
    const u32 outC = argument(ctx, 3);
    const u32 outD = argument(ctx, 4);
    GuestFrame frame(ctx, 0x20u);
    const u32 ready = call(rt, ctx, 0x0895B59Cu, {object, outA, outB, outC, outD});
    u32 result = 0u;
    if (ready != 0u && word(rt, 0x08CF35A0u) != 0u) {
        const u32 state = word(rt, object + 8u);
        if (s8_at(rt, state + 3u) != 2 && u8_at(rt, state + 0xEu) == 0u && float_at(rt, state + 0x564u) != 1.0f &&
            word(rt, state + 0x778u) != 0u) {
            const u32 slip = state + 0x778u;
            const float first = float_at(rt, slip + 0xCu);
            const float second = float_at(rt, slip + 0x10u);
            put_float(rt, outA, first);
            put_float(rt, outB, second);
            put(rt, outC, word(rt, 0x08CF35A0u + 0x24u));
            put(rt, outD, word(rt, 0x08CF35A0u + 0x28u));
            result = 1u;
        }
    }
    give(ctx, result);
}

// Fills the float block at object from the bytes and halfwords of record: [4] = byte1 * 0.01 * deg, [8] = byte2 * 100,
// [0xC] = byte3, [0x14] = half4 * 1000, [0x18] = half6 * 1000, [0x20] = a3, [0x1C] = 0; 0x08946734(object + 0x24, 2,
// object + 0x14, object + 0x1C, 0, 0); [0x10] = 1 / a3, [0x34] = a2 + a3, [0x30] = 0, [0x38] = byte8 / 100, [0x3C] = byte9
// / 100; 0x08946734(object + 0x40, 2, object + 0x30, object + 0x38, 0, 0); [0x4C] = byteA * deg / 100, [0x50] = byteB *
// deg / 100; tail-calls 0x08946734(object + 0x54, 2, object + 0x30, object + 0x4C, 0, 0).
void func_0895EEF8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 record = argument(ctx, 1);
    const u32 arg2 = argument(ctx, 2);
    const u32 arg3 = argument(ctx, 3);
    const float thousand = float_of(0x447A0000u);
    const float degrees = float_of(0x3C8EFA35u);
    const float hundred = 100.0f;
    const auto as_float = [](u32 value) { return static_cast<float>(static_cast<s32>(value)); };
    const float f22 = as_float(arg3);
    {
        GuestFrame frame(ctx, 0x30u);
        put_float(rt, object + 4u, psp_mul(psp_mul(as_float(u8_at(rt, record + 1u)), float_of(0x3C23D70Au)), degrees));
        put_float(rt, object + 8u, psp_mul(as_float(u8_at(rt, record + 2u)), hundred));
        put_float(rt, object + 0xCu, as_float(u8_at(rt, record + 3u)));
        put(rt, object + 0x1Cu, 0u);
        put_float(rt, object + 0x14u, psp_mul(as_float(static_cast<u32>(s16_at(rt, record + 4u))), thousand));
        put_float(rt, object + 0x20u, f22);
        put_float(rt, object + 0x18u, psp_mul(as_float(static_cast<u32>(s16_at(rt, record + 6u))), thousand));
        call(rt, ctx, 0x08946734u, {object + 0x24u, 2u, object + 0x14u, object + 0x1Cu, 0u, 0u});
        put(rt, object + 0x30u, 0u);
        put_float(rt, object + 0x34u, as_float(arg3 + arg2));
        put_float(rt, object + 0x10u, 1.0f / f22);
        put_float(rt, object + 0x38u, as_float(u8_at(rt, record + 8u)) / hundred);
        put_float(rt, object + 0x3Cu, as_float(u8_at(rt, record + 9u)) / hundred);
        call(rt, ctx, 0x08946734u, {object + 0x40u, 2u, object + 0x30u, object + 0x38u, 0u, 0u});
        put_float(rt, object + 0x4Cu, psp_mul(as_float(u8_at(rt, record + 0xAu)), degrees) / hundred);
        put_float(rt, object + 0x50u, psp_mul(as_float(u8_at(rt, record + 0xBu)), degrees) / hundred);
    }
    tail_call(ctx, 0x08946734u, {object + 0x54u, 2u, object + 0x30u, object + 0x4Cu, 0u, 0u});
}

// Evaluates the curve at a0 (kind at +0: 1 quadratic, 2 a curve through 0x08B49D7C, 3 an eighth power, else the identity)
// at |x| for float argument x, mirrored for a negative x; stores the slope at *a1 when a1 is non-zero; returns f0.
void func_08960BE8(Runtime &rt, AllegrexContext &ctx) {
    const u32 curve = argument(ctx, 0);
    const u32 slope_out = argument(ctx, 1);
    const float x = float_argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const float magnitude = x < 0.0f ? -x : x;
    float value;
    switch (word(rt, curve)) {
    case 1u: {
        const float centre = float_at(rt, curve + 4u);
        const float scale = float_at(rt, curve + 0xCu);
        const float offset = float_at(rt, curve + 8u);
        const float delta = magnitude - centre;
        value = psp_mul(delta, psp_mul(delta, scale)) + offset;
        if (slope_out != 0u) put_float(rt, slope_out, psp_mul(delta, scale + scale));
        break;
    }
    case 2u: {
        const float shaped = call_float(rt, ctx, 0x08B49D7Cu, {}, {magnitude - float_at(rt, curve + 4u)});
        const float scale = float_at(rt, curve + 0xCu);
        const float offset = float_at(rt, curve + 8u);
        value = psp_mul(shaped, scale) + offset;
        if (slope_out != 0u) {
            const float divisor = shaped < float_of(0x3C23D70Au) ? float_of(0x3CA3D70Au) : shaped + shaped;
            put_float(rt, slope_out, scale / divisor);
        }
        break;
    }
    case 3u: {
        const float scale = float_at(rt, curve + 0xCu);
        const float offset = float_at(rt, curve + 8u);
        const float square = psp_mul(magnitude, magnitude);
        const float fourth = psp_mul(square, square);
        const float cube = psp_mul(magnitude, square);
        value = psp_mul(fourth, psp_mul(fourth, scale)) + psp_mul(magnitude, offset);
        if (slope_out != 0u)
            put_float(rt, slope_out, offset + psp_mul(cube, psp_mul(fourth, psp_mul(scale, float_of(0x41000000u)))));
        break;
    }
    default:
        value = magnitude;
        if (slope_out != 0u) put_float(rt, slope_out, 1.0f);
        break;
    }
    if (x < 0.0f) value = -value;
    give_float(ctx, value);
}

// For every node before the sentinel a0, calls the virtual +0x10 of the object at node + 8 with the object, then calls
// 0x08BBC0A0(sentinel) and makes the sentinel an empty list.
void func_08961310(Runtime &rt, AllegrexContext &ctx) {
    const u32 sentinel = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    u32 node = word(rt, sentinel);
    while (node != sentinel) {
        const u32 object = word(rt, node + 8u);
        call_virtual(rt, ctx, object, 0x10u, {object});
        node = word(rt, node);
    }
    give(ctx, node);  // the sentinel: an empty list's 0x08BBC0A0 leaves it
    call(rt, ctx, 0x08BBC0A0u, {sentinel});
    put(rt, sentinel + 4u, sentinel);
    put(rt, sentinel, sentinel);
}

} // namespace st_089557FC
} // namespace gt::game

GT_DECOMP(0x089557FCu, gt::game::st_089557FC::func_089557FC, gt::ReturnKind::Word);
GT_DECOMP(0x08956758u, gt::game::st_089557FC::func_08956758, gt::ReturnKind::Word);
GT_DECOMP(0x089592BCu, gt::game::st_089557FC::func_089592BC, gt::ReturnKind::Word);
GT_DECOMP(0x08959C9Cu, gt::game::st_089557FC::func_08959C9C, gt::ReturnKind::Word);
GT_DECOMP(0x0895B5B0u, gt::game::st_089557FC::func_0895B5B0, gt::ReturnKind::Word);
GT_DECOMP(0x0895B60Cu, gt::game::st_089557FC::func_0895B60C, gt::ReturnKind::Word);
GT_DECOMP(0x0895B668u, gt::game::st_089557FC::func_0895B668, gt::ReturnKind::Word);
GT_DECOMP(0x0895EEF8u, gt::game::st_089557FC::func_0895EEF8, gt::ReturnKind::Word);
GT_DECOMP(0x08960BE8u, gt::game::st_089557FC::func_08960BE8, gt::ReturnKind::Float);
GT_DECOMP(0x08961310u, gt::game::st_089557FC::func_08961310, gt::ReturnKind::Word);
