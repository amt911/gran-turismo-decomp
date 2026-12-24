// Structured rewrites of functions from 088A693C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088A693C {

using namespace gt::game::structured;

namespace {

// Copies `bytes` (a multiple of 16) in 16-byte chunks: four words are read, then the four are written.
static void copy_chunks_r273(Runtime &rt, u32 to, u32 from, u32 bytes) {
    const bool unaligned = ((to | from) & 3u) != 0u;
    for (u32 offset = 0u; offset < bytes; offset += 16u) {
        const u32 first = word(rt, from + offset);
        const u32 second = word(rt, from + offset + 4u);
        const u32 third = word(rt, from + offset + 8u);
        const u32 fourth = word(rt, from + offset + 12u);
        if (unaligned) {
            put_unaligned(rt, to + offset, first);
            put_unaligned(rt, to + offset + 4u, second);
            put_unaligned(rt, to + offset + 8u, third);
            put_unaligned(rt, to + offset + 12u, fourth);
        } else {
            put(rt, to + offset, first);
            put(rt, to + offset + 4u, second);
            put(rt, to + offset + 8u, third);
            put(rt, to + offset + 12u, fourth);
        }
    }
}

} // namespace

// `record` (a0), `buffer` (a1): clears `size` bytes of buffer (0x088A5740 gives the size, 0x08B36018 the memset), copies
// 0x30 bytes of record+4 and the 0x180-byte block record+0x38+384*(s8)(record+8) after it; returns buffer+size.
void func_088A693C(Runtime &rt, AllegrexContext &ctx) {
    const u32 record = argument(ctx, 0);
    const u32 buffer = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const Saved saved(rt, ctx, frame, {{18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}, {31u, 0xCu}});
    const u32 size = call(rt, ctx, 0x088A5740u, {record});
    call(rt, ctx, guest::memset, {buffer, 0u, size});
    copy_chunks_r273(rt, buffer, record + 4u, 0x30u);
    const s32 level = s8_at(rt, record + 8u);
    const u32 block = record + static_cast<u32>(level) * 384u + 0x30u;
    copy_chunks_r273(rt, buffer + 0x30u, block + 8u, 0x180u);
    give(ctx, buffer + size);
}

// Asks the object at +0xC (the other arguments passed on), or answers 0.0 without one.
void func_088A8F70(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, argument(ctx, 0) + 0xCu);
    give(ctx, object);
    give_float(ctx, 0.0f);
    if (object == 0u) return;
    tail_call(ctx, 0x0895596Cu, {object, argument(ctx, 1), argument(ctx, 2), argument(ctx, 3)});
}

// Asks the object at +0xC (the other arguments passed on), or answers 0.0 without one.
void func_088A8F90(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, argument(ctx, 0) + 0xCu);
    give(ctx, object);
    give_float(ctx, 0.0f);
    if (object == 0u) return;
    tail_call(ctx, 0x08955960u, {object, argument(ctx, 1), argument(ctx, 2), argument(ctx, 3)});
}

// Asks the object at +0xC (the other arguments passed on), or answers 0.0 without one.
void func_088A902C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, argument(ctx, 0) + 0xCu);
    give(ctx, object);
    give_float(ctx, 0.0f);
    if (object == 0u) return;
    tail_call(ctx, 0x08955334u, {object, argument(ctx, 1), argument(ctx, 2), argument(ctx, 3)});
}

// Asks the object at +0xC (the other arguments passed on), or answers 0.0 without one.
void func_088A93F0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, argument(ctx, 0) + 0xCu);
    give(ctx, object);
    give_float(ctx, 0.0f);
    if (object == 0u) return;
    tail_call(ctx, 0x08946688u, {object, argument(ctx, 1), argument(ctx, 2), argument(ctx, 3)});
}

// Advances the object's (a0) point at +0x3E0 along the direction of the entry at self + 0x70 + word(self + 0x3E8) * 68: builds vectors A
// and B, scales B by the ratio of its lengths against +0x3E0, adds the moved result to self + 8 and calls 0x088AB798(self, self + 4, 1)
// when the direction has positive length.
void func_088AD340(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x60u);
    const Saved saved(rt, ctx, frame, {{31u, 0x4Cu}, {18u, 0x48u}, {17u, 0x44u}, {16u, 0x40u}});
    // The saved f22, f21 and f20 (float arguments 10, 9 and 8 are those registers).
    put_float(rt, frame.at(0x58u), float_argument(ctx, 10));
    put_float(rt, frame.at(0x54u), float_argument(ctx, 9));
    put_float(rt, frame.at(0x50u), float_argument(ctx, 8));
    constexpr float kZero = 0.0f;
    const u32 vector_a = frame.at(0x18u);
    const u32 vector_b = frame.at(0x28u);
    const u32 position = self + 0x3E0u;
    const u32 point = word(rt, self + 0x3ECu);
    const u32 index = word(rt, self + 0x3E8u);
    const u32 entry = self + index * 68u + 0x70u;
    put_float(rt, vector_a, float_at(rt, point));
    put_float(rt, vector_a + 0x4u, -float_at(rt, point + 0x8u));
    put_float(rt, vector_a + 0x8u, float_at(rt, entry + 0x4u));
    put_float(rt, vector_b, float_at(rt, entry + 0x4u));
    put_float(rt, vector_b + 0x4u, float_at(rt, entry + 0x8u));
    put_float(rt, frame.at(0x24u), float_at(rt, entry + 0x8u));
    give(ctx, entry);  // still in v0 if the callees leave it alone
    call(rt, ctx, 0x08B4AC30u, {vector_b, vector_b, vector_a});
    const float length = call_float(rt, ctx, 0x08B4ABECu, {vector_b, position});
    if (!(kZero < length)) return;
    const float own = call_float(rt, ctx, 0x08B4A708u, {position});
    float scale = 1.0f;
    if (!(own == kZero)) scale = call_float(rt, ctx, 0x08B4ABCCu, {vector_b, position}) / own;
    const u32 copy = frame.at(0x8u), direction = frame.at(0u), moved = frame.at(0x10u), target = frame.at(0x30u);
    put_float(rt, copy, float_at(rt, vector_a));
    put_float(rt, copy + 0x4u, float_at(rt, vector_a + 0x4u));
    call(rt, ctx, 0x08B4AC30u, {copy, copy, frame.at(0x20u)});
    put_float(rt, direction + 0x4u, float_at(rt, position + 0x4u));
    put_float(rt, direction, float_at(rt, position));
    call(rt, ctx, 0x08B4A560u, {direction}, {scale});
    put_float(rt, moved, float_at(rt, copy));
    put_float(rt, moved + 0x4u, float_at(rt, copy + 0x4u));
    call(rt, ctx, 0x08B4AC0Cu, {moved, moved, direction});
    put_float(rt, target, float_at(rt, moved));
    put_float(rt, target + 0x4u, float_at(rt, moved + 0x4u));
    call(rt, ctx, 0x08B4AC0Cu, {self + 0x8u, self + 8u, target});
    call(rt, ctx, 0x088AB798u, {self, self + 4u, 1u});
}

} // namespace st_088A693C
} // namespace gt::game

GT_DECOMP(0x088A693Cu, gt::game::st_088A693C::func_088A693C, gt::ReturnKind::Word);
GT_DECOMP(0x088A8F70u, gt::game::st_088A693C::func_088A8F70, gt::ReturnKind::Float);
GT_DECOMP(0x088A8F90u, gt::game::st_088A693C::func_088A8F90, gt::ReturnKind::Float);
GT_DECOMP(0x088A902Cu, gt::game::st_088A693C::func_088A902C, gt::ReturnKind::Float);
GT_DECOMP(0x088A93F0u, gt::game::st_088A693C::func_088A93F0, gt::ReturnKind::Float);
GT_DECOMP(0x088AD340u, gt::game::st_088A693C::func_088AD340, gt::ReturnKind::Word);
