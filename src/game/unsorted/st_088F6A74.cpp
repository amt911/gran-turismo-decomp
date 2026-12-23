// Structured rewrites of functions from 088F6A74 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088F6A74 {

using namespace gt::game::structured;

// Normalises the 3-float vector at vec by d = |v| * (f12 * f14) + 1 (f14 first scaled by f13), stores the components
// divided by d when d is non-zero, then writes the y component minus the scaled f14 back as y and returns it.
void func_088F6A74(Runtime &rt, AllegrexContext &ctx) {
    const u32 vec = argument(ctx, 0);
    const float y = float_at(rt, vec + 4u);
    const float x = float_at(rt, vec);
    const float z = float_at(rt, vec + 8u);
    const float length = __builtin_sqrtf(x * x + y * y + z * z);
    const float d = float_argument(ctx, 0) * float_argument(ctx, 2) * length + 1.0f;
    const float scale = float_argument(ctx, 2) * float_argument(ctx, 1);
    float new_y = y;
    if (d != 0.0f) {
        put_float(rt, vec + 8u, z / d);
        put_float(rt, vec, x / d);
        new_y = y / d;
        put_float(rt, vec + 4u, new_y);
    }
    const float result = new_y - scale;
    put_float(rt, vec + 4u, result);
    give_float(ctx, result);
}

// Returns the word at +4 of element ((index * 2 + selector) * 4) of the table at base.
void func_088F89FC(Runtime &rt, AllegrexContext &ctx) {
    const u32 base = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    const u32 selector = argument(ctx, 2);
    const u32 entry = base + ((index << 1) + selector) * 4u;
    give(ctx, word(rt, entry + 4u));
}

// Tail call to 0x088F9548 with a0 = 1 and a1 = 0xFFFF.
void func_088F9570(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x088F9548u, {1u, 0xFFFFu});
}

// Packs seven virtual answers of src into the bit fields of word *dest: slots 8, 14, 18, 1C, 20 one bit each into
// bits 0..4, then slots C and 10 eight bits each into bits 5..12 and 13..20. Returns the last answer.
void func_088FA224(Runtime &rt, AllegrexContext &ctx) {
    const u32 dest = argument(ctx, 0);
    const u32 src = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    give(ctx, call_virtual(rt, ctx, src, 0x8u, {src}));
    put(rt, dest, with_bit_field(word(rt, dest), given(ctx), 0u, 1u));
    give(ctx, call_virtual(rt, ctx, src, 0x14u, {src}));
    put(rt, dest, with_bit_field(word(rt, dest), given(ctx), 1u, 1u));
    give(ctx, call_virtual(rt, ctx, src, 0x18u, {src}));
    put(rt, dest, with_bit_field(word(rt, dest), given(ctx), 2u, 1u));
    give(ctx, call_virtual(rt, ctx, src, 0x1Cu, {src}));
    put(rt, dest, with_bit_field(word(rt, dest), given(ctx), 3u, 1u));
    give(ctx, call_virtual(rt, ctx, src, 0x20u, {src}));
    put(rt, dest, with_bit_field(word(rt, dest), given(ctx), 4u, 1u));
    give(ctx, call_virtual(rt, ctx, src, 0xCu, {src}));
    put(rt, dest, with_bit_field(word(rt, dest), given(ctx), 5u, 8u));
    give(ctx, call_virtual(rt, ctx, src, 0x10u, {src}));
    put(rt, dest, with_bit_field(word(rt, dest), given(ctx), 13u, 8u));
}

// Returns the word at +0x4C of the second object (this+4), else the halfword at +0x3A of the first (this+0), else 0.
void func_088FAED4(Runtime &rt, AllegrexContext &ctx) {
    const u32 second = word(rt, argument(ctx, 0) + 4u);
    if (second != 0u) {
        give(ctx, word(rt, second + 0x4Cu));
        return;
    }
    const u32 first = word(rt, argument(ctx, 0));
    give(ctx, first != 0u ? u16_at(rt, first + 0x3Au) : 0u);
}

// Returns &entry index (16 bytes each) of the second object's table at +0x50, else of the first's at +0x5C, else 0.
void func_088FAF3C(Runtime &rt, AllegrexContext &ctx) {
    const u32 second = word(rt, argument(ctx, 0) + 4u);
    const u32 offset = argument(ctx, 1) << 4;
    if (second != 0u) {
        give(ctx, word(rt, second + 0x50u) + offset);
        return;
    }
    const u32 first = word(rt, argument(ctx, 0));
    give(ctx, first != 0u ? word(rt, first + 0x5Cu) + offset : 0u);
}

// Returns the word at +0xAC of the second object (this+4), else the halfword at +0x52 of the first (this+0), else 0.
void func_088FAF74(Runtime &rt, AllegrexContext &ctx) {
    const u32 second = word(rt, argument(ctx, 0) + 4u);
    if (second != 0u) {
        give(ctx, word(rt, second + 0xACu));
        return;
    }
    const u32 first = word(rt, argument(ctx, 0));
    give(ctx, first != 0u ? u16_at(rt, first + 0x52u) : 0u);
}

// Returns &entry index (16 bytes each) of the second object's table at +0xB0, else of the first's at +0x90, else 0x08C8A46C.
void func_088FAF9C(Runtime &rt, AllegrexContext &ctx) {
    const u32 second = word(rt, argument(ctx, 0) + 4u);
    const u32 offset = argument(ctx, 1) << 4;
    if (second != 0u) {
        give(ctx, word(rt, second + 0xB0u) + offset);
        return;
    }
    const u32 first = word(rt, argument(ctx, 0));
    give(ctx, first != 0u ? word(rt, first + 0x90u) + offset : 0x08C8A46Cu);
}

// Returns the float at +0x18 of the second object (this+4), else of the first (this+0), else 0.0.
void func_088FAFD8(Runtime &rt, AllegrexContext &ctx) {
    const u32 second = word(rt, argument(ctx, 0) + 4u);
    if (second != 0u) {
        give_float(ctx, float_at(rt, second + 0x18u));
        return;
    }
    const u32 first = word(rt, argument(ctx, 0));
    give_float(ctx, first != 0u ? float_at(rt, first + 0x18u) : 0.0f);
}

// Returns element (i, j) of the float matrix at this: row j (8 bytes each) from the table at this+0x14, when
// j < the u16 count at this+8; otherwise 0.0.
void func_088FB218(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 i = argument(ctx, 1);
    const u32 j = argument(ctx, 2);
    if (static_cast<s32>(j) >= static_cast<s32>(u16_at(rt, self + 8u))) {
        give_float(ctx, 0.0f);
        return;
    }
    const u32 row = word(rt, self + 0x14u) + (j << 3);
    give_float(ctx, float_at(rt, word(rt, row + 4u) + (i << 2)));
}

} // namespace st_088F6A74
} // namespace gt::game

GT_DECOMP(0x088F6A74u, gt::game::st_088F6A74::func_088F6A74, gt::ReturnKind::Word);
GT_DECOMP(0x088F89FCu, gt::game::st_088F6A74::func_088F89FC, gt::ReturnKind::Word);
GT_DECOMP(0x088F9570u, gt::game::st_088F6A74::func_088F9570, gt::ReturnKind::Word);
GT_DECOMP(0x088FA224u, gt::game::st_088F6A74::func_088FA224, gt::ReturnKind::Word);
GT_DECOMP(0x088FAED4u, gt::game::st_088F6A74::func_088FAED4, gt::ReturnKind::Word);
GT_DECOMP(0x088FAF3Cu, gt::game::st_088F6A74::func_088FAF3C, gt::ReturnKind::Word);
GT_DECOMP(0x088FAF74u, gt::game::st_088F6A74::func_088FAF74, gt::ReturnKind::Word);
GT_DECOMP(0x088FAF9Cu, gt::game::st_088F6A74::func_088FAF9C, gt::ReturnKind::Word);
GT_DECOMP(0x088FAFD8u, gt::game::st_088F6A74::func_088FAFD8, gt::ReturnKind::Float);
GT_DECOMP(0x088FB218u, gt::game::st_088F6A74::func_088FB218, gt::ReturnKind::Float);
