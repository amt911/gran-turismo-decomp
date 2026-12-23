// Structured rewrites of functions from 088A5D50 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088A5D50 {

using namespace gt::game::structured;

// `object` (a0): allocates a 0x18-byte record, initialises it with 0x0892F820 and keeps it at object+0x4C0; resolves the
// level record object+0x38+384*(s8)(object+8) through 0x08932558 and tail-calls 0x0892FCE0(record, -, low, high).
void func_088A5D50(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        const Saved saved(rt, ctx, frame, {{17u, 0x4u}, {16u, 0x0u}, {31u, 0x8u}});
        const u32 made = call(rt, ctx, 0x08B62344u, {0x18u});
        call(rt, ctx, 0x0892F820u, {made});
        put(rt, object + 0x4C0u, made);
        const s32 level = s8_at(rt, object + 8u);
        const u32 record = object + static_cast<u32>(level) * 384u + 0x38u;
        call(rt, ctx, 0x08932558u, {record});
        const u32 low = given(ctx);
        const u32 high = given_high(ctx);
        tail_call(ctx, 0x0892FCE0u, {made, 0u, low, high});
    }
}

// `holder` (a0) points to the owner word; takes the level record owner+0x38+384*(s8)(owner+8) through 0x08932558 and
// tail-calls 0x08930A9C(low, owner, a1, a2) with the pair it returned.
void func_088A60E8(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = argument(ctx, 0);
    const u32 arg_a1 = argument(ctx, 1);
    const u32 arg_a2 = argument(ctx, 2);
    const u32 owner = word(rt, holder);
    const s32 level = s8_at(rt, owner + 8u);
    const u32 record = owner + static_cast<u32>(level) * 384u + 0x38u;
    {
        GuestFrame frame(ctx, 0x10u);
        const Saved saved(rt, ctx, frame, {{17u, 0x4u}, {16u, 0x0u}, {31u, 0x8u}});
        call(rt, ctx, 0x08932558u, {record});
        const u32 low = given(ctx);
        give_pair(ctx, low, given_high(ctx));
        tail_call(ctx, 0x08930A9Cu, {low, owner, arg_a1, arg_a2});
    }
}

// `record` (a0), `buffer` (a1): clears `size` bytes of buffer (0x088A5740 gives the size, 0x08B36018 the memset), copies
// 0x30 bytes of record+4 and the 0x180-byte block record+0x30+384*(s8)(record+8) after it; returns buffer+size.
void func_088A693C(Runtime &rt, AllegrexContext &ctx) {
    const u32 record = argument(ctx, 0);
    const u32 buffer = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const Saved saved(rt, ctx, frame, {{18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}, {31u, 0xCu}});
    const u32 size = call(rt, ctx, 0x088A5740u, {record});
    call(rt, ctx, guest::memset, {buffer, 0u, size});
    for (u32 offset = 0u; offset < 0x30u; offset += 4u) {
        put(rt, buffer + offset, word(rt, record + 4u + offset));
    }
    const s32 level = s8_at(rt, record + 8u);
    const u32 block = record + static_cast<u32>(level) * 384u + 0x30u;
    for (u32 offset = 0u; offset < 0x180u; offset += 4u) {
        put(rt, buffer + 0x30u + offset, word(rt, block + 8u + offset));
    }
    give(ctx, buffer + size);
}

// `object` (a0): calls 0x08AF569C(object); returns -1 when it gives 0, else (found - word(object+0x9C)) >> 7 (signed).
void func_088A7C20(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const Saved saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    const u32 found = call(rt, ctx, 0x08AF569Cu, {object});
    if (found == 0u) {
        give(ctx, 0xFFFFFFFFu);
        return;
    }
    const s32 difference = signed_of(found - word(rt, object + 0x9Cu));
    give(ctx, static_cast<u32>(difference >> 7));
}

// `self` (a0), `value` (a1): when self+0x30 is set and the halfword at +0xE0 of 0x08B03BB4(self+8) is 0x1000,
// tail-calls slot 8 of self+0x30's vtable with (self+0x30, self+0x2C, value); otherwise returns 0 or 0x1000 in v0.
void func_088A7C78(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    if (word(rt, self + 0x30u) == 0u) {
        give(ctx, 0u);
        return;
    }
    GuestFrame frame(ctx, 0x10u);
    const Saved saved(rt, ctx, frame, {{17u, 0x4u}, {16u, 0x0u}, {31u, 0x8u}});
    const u32 entry = call(rt, ctx, 0x08B03BB4u, {word(rt, self + 8u)});
    if (s16_at(rt, entry + 0xE0u) != 0x1000) {
        give(ctx, 0x1000u);
        return;
    }
    const u32 object = word(rt, self + 0x30u);
    const u32 table = word(rt, object);
    const u32 method = word(rt, table + 8u);
    give(ctx, table);
    tail_call(ctx, method, {object, word(rt, self + 0x2Cu), value});
}

// `self` (a0), `first` (a1), `second` (a2), `third` (a3), `extra` (t0), `fourth` (t1) and floats f12/f13/f14: when the
// matrix at self+0x104 is empty and its holder's vtable float +0xC is not below f12, returns holder/vtable/float; else
// combines the transforms of second and first, rotates third/fourth/position by the quaternion of first and passes
// three 4-vectors to 0x0896108C(self+0x104, records), returning its result.
void func_088A7F1C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    const u32 third = argument(ctx, 3);
    const u32 extra = argument(ctx, 4);
    const u32 fourth = argument(ctx, 5);
    const float f12 = float_argument(ctx, 0);
    const float f13 = float_argument(ctx, 1);
    const float f14 = float_argument(ctx, 2);
    GuestFrame frame(ctx, 0x110u);
    const u32 local = self + 0x104u;
    if (word(rt, local + 8u) == word(rt, local + 4u)) {
        const u32 holder = word(rt, local);
        const u32 table = word(rt, holder);
        const float probe = float_at(rt, table + 0xCu);
        give_pair(ctx, holder, table);
        give_float(ctx, probe);
        if (!(probe < f12)) return;
    }
    const u32 high_src = second + 0x50u;
    call(rt, ctx, 0x08BAE264u, {high_src, extra});
    put(rt, frame.at(0x2Cu), given(ctx));
    put(rt, frame.at(0x30u), given_high(ctx));
    call(rt, ctx, 0x08BAE250u, {second + 0x38u, frame.at(0x2Cu)});
    put(rt, frame.at(0x34u), given(ctx));
    put(rt, frame.at(0x38u), given_high(ctx));
    const u32 low_b = word(rt, frame.at(0x38u));
    call(rt, ctx, 0x08BAE2B0u, {frame.at(0x6Cu), word(rt, low_b), word(rt, low_b + 4u)});
    call(rt, ctx, 0x08BAE2FCu, {frame.at(0x3Cu), word(rt, frame.at(0x34u)), frame.at(0x6Cu)});

    call(rt, ctx, 0x08BAE264u, {first + 0x50u, third});
    put(rt, frame.at(0x1Cu), given(ctx));
    put(rt, frame.at(0x20u), given_high(ctx));
    call(rt, ctx, 0x08BAE250u, {first + 0x38u, frame.at(0x1Cu)});
    put(rt, frame.at(0x24u), given(ctx));
    put(rt, frame.at(0x28u), given_high(ctx));
    const u32 low_a = word(rt, frame.at(0x28u));
    call(rt, ctx, 0x08BAE2B0u, {frame.at(0x6Cu), word(rt, low_a), word(rt, low_a + 4u)});
    call(rt, ctx, 0x08BAE2FCu, {frame.at(0x48u), word(rt, frame.at(0x24u)), frame.at(0x6Cu)});
    call(rt, ctx, 0x08BAE330u, {frame.at(0x3Cu), frame.at(0x48u)});

    const u32 quaternion = call(rt, ctx, 0x08BAC230u, {first});
    put_float(rt, frame.at(0x78u), -float_at(rt, quaternion));
    put_float(rt, frame.at(0x7Cu), -float_at(rt, quaternion + 4u));
    put_float(rt, frame.at(0x80u), -float_at(rt, quaternion + 8u));
    put_float(rt, frame.at(0x84u), float_at(rt, quaternion + 0xCu));

    call(rt, ctx, 0x08BAE278u, {frame.at(0x78u), third});
    call(rt, ctx, 0x08BAC284u, {frame.at(0x54u), given(ctx), given_high(ctx)});
    call(rt, ctx, 0x08BAE278u, {frame.at(0x78u), fourth});
    call(rt, ctx, 0x08BAC284u, {frame.at(0x60u), given(ctx), given_high(ctx)});
    call(rt, ctx, 0x08BAE278u, {frame.at(0x78u), frame.at(0x3Cu)});
    call(rt, ctx, 0x08BAC284u, {frame.at(0x3Cu), given(ctx), given_high(ctx)});

    call(rt, ctx, 0x08BAE294u, {frame.at(0x88u), frame.at(0x54u)});
    call(rt, ctx, 0x08BAE294u, {frame.at(0x98u), frame.at(0x3Cu)});
    call(rt, ctx, 0x08BAE294u, {frame.at(0xA8u), frame.at(0x60u)});
    put_float(rt, frame.at(0x94u), f12);
    put_float(rt, frame.at(0xA4u), f13);
    put_float(rt, frame.at(0xB4u), f14);
    give(ctx, call(rt, ctx, 0x0896108Cu, {local, frame.at(0x88u)}));
}

// `source` (a0), `target` (a1): converts the vector at source (words +4, +8 and float +0x10) through 0x08B4FC34 into a
// frame buffer and stores the four floats at target+4, target, target+0xC and target+8.
void func_088A86BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 source = argument(ctx, 0);
    const u32 target = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const Saved saved(rt, ctx, frame, {{16u, 0x10u}, {31u, 0x14u}});
    call(rt, ctx, 0x08B4FC34u, {frame.at(0u), word(rt, source + 4u), word(rt, source + 8u)},
         {float_at(rt, source + 0x10u)});
    put_float(rt, target + 4u, float_at(rt, frame.at(4u)));
    put_float(rt, target, float_at(rt, frame.at(0u)));
    put_float(rt, target + 0xCu, float_at(rt, frame.at(0xCu)));
    put_float(rt, target + 8u, float_at(rt, frame.at(8u)));
}

// `object` (a0), `slot` (a1): blends the 4-float blocks at word(object+4)+0x34 and word(object+8)+0x34 scaled by the
// floats at object+0xC and +0x10 (0x08B4A6A0, 0x08B4A890), writes the result through 0x08BADAA8 and returns 0 in v0
// (1 if any float is non-zero) and the last float read in f0.
void func_088A8710(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 slot = argument(ctx, 1);
    GuestFrame frame(ctx, 0x60u);
    const Saved saved(rt, ctx, frame,
                      {{20u, 0x50u}, {31u, 0x4Cu}, {18u, 0x48u}, {17u, 0x44u}, {16u, 0x40u}});
    put(rt, frame.at(0x30u), slot);
    const u32 first = word(rt, object + 4u);
    const u32 second = word(rt, object + 8u);
    const float input_x = float_at(rt, object + 0xCu);
    const float input_y = float_at(rt, object + 0x10u);
    const u32 vec_a = frame.at(0x10u);
    const u32 vec_b = frame.at(0x0u);
    const u32 pack = frame.at(0x20u);
    for (u32 offset = 0u; offset < 16u; offset += 4u) {
        put_float(rt, vec_a + offset, float_at(rt, first + 0x34u + offset));
    }
    call(rt, ctx, 0x08B4A6A0u, {vec_a, first + 0x34u}, {input_x});
    for (u32 offset = 0u; offset < 16u; offset += 4u) {
        put_float(rt, vec_b + offset, float_at(rt, second + 0x34u + offset));
    }
    call(rt, ctx, 0x08B4A6A0u, {vec_b, first + 0x34u}, {input_y});
    for (u32 offset = 0u; offset < 16u; offset += 4u) {
        put_float(rt, pack + offset, float_at(rt, vec_a + offset));
    }
    call(rt, ctx, 0x08B4A890u, {pack, pack, vec_b});
    call(rt, ctx, 0x08BADAA8u, {frame.at(0x30u), pack});
    const u32 result = word(rt, frame.at(0x30u));
    float last = float_at(rt, result);
    if (last != 0.0f) {
        give(ctx, 1u);
        give_float(ctx, last);
        return;
    }
    last = float_at(rt, result + 4u);
    if (last != 0.0f) {
        give(ctx, 1u);
        give_float(ctx, last);
        return;
    }
    last = float_at(rt, result + 8u);
    if (last != 0.0f) {
        give(ctx, 1u);
        give_float(ctx, last);
        return;
    }
    last = float_at(rt, result + 0xCu);
    give(ctx, last == 0.0f ? 0u : 1u);
    give_float(ctx, last);
}

// `owner` (a0): if its member at +8 is non-null, tail-calls that member's virtual slot 0x18 with the member as a0.
void func_088A95A4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, argument(ctx, 0) + 8u);
    give(ctx, object);
    if (object == 0u) return;
    const u32 table = word(rt, object);
    give(ctx, table);
    tail_call(ctx, word(rt, table + 0x18u), {object});
}

} // namespace st_088A5D50
} // namespace gt::game

GT_DECOMP(0x088A5D50u, gt::game::st_088A5D50::func_088A5D50, gt::ReturnKind::Word);
GT_DECOMP(0x088A60E8u, gt::game::st_088A5D50::func_088A60E8, gt::ReturnKind::Word);
GT_DECOMP(0x088A693Cu, gt::game::st_088A5D50::func_088A693C, gt::ReturnKind::Word);
GT_DECOMP(0x088A7C20u, gt::game::st_088A5D50::func_088A7C20, gt::ReturnKind::Word);
GT_DECOMP(0x088A7C78u, gt::game::st_088A5D50::func_088A7C78, gt::ReturnKind::Word);
GT_DECOMP(0x088A7F1Cu, gt::game::st_088A5D50::func_088A7F1C, gt::ReturnKind::Word);
GT_DECOMP(0x088A86BCu, gt::game::st_088A5D50::func_088A86BC, gt::ReturnKind::Word);
GT_DECOMP(0x088A8710u, gt::game::st_088A5D50::func_088A8710, gt::ReturnKind::Word);
GT_DECOMP(0x088A95A4u, gt::game::st_088A5D50::func_088A95A4, gt::ReturnKind::Word);
