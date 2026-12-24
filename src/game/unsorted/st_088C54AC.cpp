// Structured rewrites of functions from 088C54AC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088C54AC {

using namespace gt::game::structured;

// Reads the float at P+0x40+index*0x40+0x14, where P = 0x088C541C(a0, 4) is an entry of kind >= 6 and `key` (a1) picks
// the index through the table 0x08C89E7C; stores it at `out` (a2). v0 = 1 when stored, else 0; v1 = P, or the table address
// once the table was reached.
void func_088C54AC(Runtime &rt, AllegrexContext &ctx) {
    const u32 key = argument(ctx, 1);
    const u32 out = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    const Saved saved(rt, ctx, frame, {{17u, 0x4u}, {16u, 0x0u}, {31u, 0x8u}});
    const u32 entry = call(rt, ctx, 0x088C541Cu, {argument(ctx, 0), 4u});
    if (entry == 0u) {
        give_pair(ctx, 0u, 0u);
        return;
    }
    if (out == 0u) {
        give_pair(ctx, 0u, entry);
        return;
    }
    const u32 kind = word(rt, entry);
    if (signed_of(kind) < 6) {
        give_pair(ctx, 0u, entry);
        return;
    }
    if (key >= 6u) {
        give_pair(ctx, 0u, entry);
        return;
    }
    constexpr u32 kTable = 0x08C89E7Cu;
    const u32 handler = word(rt, kTable + key * 4u);
    s32 index;
    switch (handler) {
    case 0x088C5518u: index = 1; break;
    case 0x088C5520u: index = 2; break;
    case 0x088C5528u: index = 0; break;
    case 0x088C5530u: index = signed_of(kind) - 3; break;
    case 0x088C5538u: index = signed_of(kind) - 2; break;
    default: index = signed_of(kind) - 1; break;
    }
    if (index < 0) {
        give_pair(ctx, 0u, kTable);
        return;
    }
    const float value = float_at(rt, entry + 0x40u + static_cast<u32>(index) * 0x40u + 0x14u);
    give_float(ctx, value);
    put_float(rt, out, value);
    give_pair(ctx, 1u, kTable);
}

// f0 = the float at +0x14 of entry (a1 + 3) of the table 0x088C541C(a0, 4) (64-byte entries from table + 0x40) when the
// entry is in range, else 0.0.
void func_088C55FC(Runtime &rt, AllegrexContext &ctx) {
    const u32 index = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const Saved saved(rt, ctx, frame, {{31u, 0x4u}, {16u, 0x0u}});
    const u32 table = call(rt, ctx, 0x088C541Cu, {argument(ctx, 0), 4u});
    if (table != 0u) {
        const u32 rows = table + 0x40u;
        if (rows != 0u) {
            const s32 count = signed_of(word(rt, table));
            const s32 row = signed_of(index + 3u);
            if (row >= 0 && row < count) {
                give_float(ctx, float_at(rt, rows + static_cast<u32>(row) * 0x40u + 0x14u));
                return;
            }
        }
    }
    give_float(ctx, 0.0f);
}

// Constructor of the object at a0: vtable 0x08CC3348, then a 0x18-byte block from 0x08B62344(0x18) with vtable 0x08CC3420,
// four zero words and a zero byte at +0x14, stored at word(a0 + 4); v0 = the block.
void func_088C6454(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const Saved saved(rt, ctx, frame, {{31u, 0x4u}, {16u, 0x0u}});
    put(rt, self, 0x08CC3348u);
    const u32 block = call(rt, ctx, 0x08B62344u, {0x18u});
    put(rt, block, 0x08CC3420u);
    put(rt, block + 0x4u, 0u);
    put(rt, block + 0x8u, 0u);
    put(rt, block + 0xCu, 0u);
    put(rt, block + 0x10u, 0u);
    put8(rt, block + 0x14u, 0u);
    put(rt, self + 0x4u, block);
    give(ctx, block);
}

// a0 = the mesh state, a1 = an object handed to 0x08AF26F0 untouched, f12 = a ratio. f12 * 255 becomes the alpha byte of
// the two colour words at sp + 0x10 / sp + 0x14 (0xFFFF5E20 / 0xFFFFFFFF once the byte no longer fits); each of the
// state's +0xACC vertices (0xC bytes each from the list at +0x254) is turned into the scratch block at sp by 0x088C7920,
// 0x08B5A7F0 writes three floats into it, and a 0x10-byte record (colour, then the floats) goes to the buffer 0x08B56A00
// returned. The colour alternates per column; the first vertex of every fourth level is 0x00FFFFFF. v0 = the last
// graphics-library call's result.
void func_088C7D50(Runtime &rt, AllegrexContext &ctx) {
    const u32 state = argument(ctx, 0);
    const u32 passed = argument(ctx, 1);
    const u32 third = argument(ctx, 2);
    const u32 fourth = argument(ctx, 3);
    const float ratio = float_argument(ctx, 0);
    GuestFrame frame(ctx, 0x60u);
    const Saved saved(rt, ctx, frame,
                      {{31u, 0x44u}, {30u, 0x40u}, {23u, 0x3Cu}, {22u, 0x38u}, {21u, 0x34u}, {20u, 0x30u},
                       {19u, 0x2Cu}, {18u, 0x28u}, {17u, 0x24u}, {16u, 0x20u}});
    const u32 sp = frame.at(0u);
    call(rt, ctx, 0x08AF26F0u, {passed, passed, third, fourth});
    constexpr float kTwoTo31 = 2147483648.0f;
    const float scaled = psp_mul(ratio, 255.0f);
    u32 alpha = static_cast<u32>(trunc_word(scaled));
    if (kTwoTo31 <= scaled) alpha = static_cast<u32>(trunc_word(scaled - kTwoTo31)) | 0x80000000u;
    if (alpha < 0x100u) {
        put(rt, sp + 0x14u, (alpha << 24) | 0x00FFFFFFu);
        put(rt, sp + 0x10u, (alpha << 24) | 0x00FF5E20u);
    } else {
        put(rt, sp + 0x10u, 0xFFFF5E20u);
        put(rt, sp + 0x14u, 0xFFFFFFFFu);
    }
    const u32 count = word(rt, state + 0xACCu);
    put(rt, sp + 0x18u, call(rt, ctx, 0x08B550E0u, {count << 4}));
    call(rt, ctx, 0x08B56A00u, {0u});
    u32 cursor = word(rt, sp + 0x18u);
    if (signed_of(count) > 0) {
        u32 column = 0u;
        u32 alternate = 0u;
        u32 entry = state + 0x254u;
        for (u32 vertex = 0; vertex != count; ++vertex) {
            const u32 stride = word(rt, state + 0xAC4u);
            u32 colour = word(rt, sp + 0x10u);
            if ((alternate & 1u) == 0u) colour = word(rt, sp + 0x14u);
            const s32 position = remainder(signed_of(column), signed_of(stride + 2u));
            const bool highlight = position == signed_of(stride + 1u);
            if (highlight) colour = 0x00FFFFFFu;
            const u32 record = entry;
            entry += 0xCu;
            call(rt, ctx, 0x088C7920u, {record, sp});
            call(rt, ctx, 0x08B5A7F0u, {sp, sp});
            put(rt, cursor, colour);
            put(rt, cursor + 4u, word(rt, sp));
            put(rt, cursor + 8u, word(rt, sp + 4u));
            put(rt, cursor + 0xCu, word(rt, sp + 8u));
            cursor += 0x10u;
            if (vertex % 4u == 3u) {
                if (!highlight) alternate += 1u;
                column += 1u;
            }
        }
    }
    call(rt, ctx, 0x08B569A0u, {});
    call(rt, ctx, 0x08B56510u, {});
    call(rt, ctx, 0x08B555F8u, {word(rt, sp + 0x18u)});
    call(rt, ctx, 0x08B556A0u, {0u, 0u, 0x103u, 0u, 3u, 0u});
    call(rt, ctx, 0x08B55588u, {4u, count});
    call(rt, ctx, 0x08B56940u, {});
}

// a0 = the object (word +4 = a finder), a1 = a position vector (3 floats, updated in place). 0x088D2D10(word(a0 + 4),
// frame + 0x30, frame + 0x18) looks at the point (x, y + 10, z): found, the vector becomes the hit point and the normal at
// frame + 0x4C is the up direction; otherwise the up direction is (0, 1, 0). The direction is normalised, scaled by 0.04
// and added to the vector; v0 = the last call's result.
void func_088C896C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 vector = argument(ctx, 1);
    GuestFrame frame(ctx, 0xA0u);
    const Saved saved(rt, ctx, frame,
                      {{19u, 0x7Cu}, {18u, 0x78u}, {16u, 0x70u}, {52u, 0x90u}, {31u, 0x80u}, {17u, 0x74u}});
    const u32 direction = frame.at(0x24u);
    const u32 scaled = frame.at(0xCu);
    const float y = float_at(rt, vector + 4u) + 10.0f;
    const float x = float_at(rt, vector);
    const float z = float_at(rt, vector + 8u);
    put(rt, frame.at(0x64u), 0xFFFFFFFFu);
    put_float(rt, frame.at(0x18u), x);
    put_float(rt, frame.at(0x20u), z);
    put_float(rt, frame.at(0x1Cu), y);
    put(rt, frame.at(0x60u), 0u);
    u32 output;
    if (call(rt, ctx, 0x088D2D10u, {word(rt, object + 4u), frame.at(0x30u), frame.at(0x18u)}) != 0u) {
        put_float(rt, vector + 4u, float_at(rt, frame.at(0x34u)));
        put_float(rt, vector + 8u, float_at(rt, frame.at(0x38u)));
        put_float(rt, vector, float_at(rt, frame.at(0x30u)));
        put_float(rt, direction, float_at(rt, frame.at(0x4Cu)));
        put_float(rt, direction + 4u, float_at(rt, frame.at(0x50u)));
        put_float(rt, direction + 8u, float_at(rt, frame.at(0x54u)));
        output = scaled;
    } else {
        put(rt, direction, 0u);
        put_float(rt, direction + 4u, 1.0f);
        put(rt, direction + 8u, 0u);
        output = frame.at(0u);
    }
    const float length_squared = call_float(rt, ctx, 0x08B4A720u, {direction});
    const float inverse_length = 1.0f / std::sqrt(length_squared);
    call_float(rt, ctx, 0x08B4A5E8u, {direction}, {inverse_length});
    put_float(rt, output, float_at(rt, direction));
    put_float(rt, output + 4u, float_at(rt, direction + 4u));
    put_float(rt, output + 8u, float_at(rt, direction + 8u));
    call_float(rt, ctx, 0x08B4A5E8u, {output}, {0.04f});
    call(rt, ctx, 0x08B4AA34u, {vector, vector, output});
}

} // namespace st_088C54AC
} // namespace gt::game

GT_DECOMP(0x088C54ACu, gt::game::st_088C54AC::func_088C54AC, gt::ReturnKind::Word);
GT_DECOMP(0x088C55FCu, gt::game::st_088C54AC::func_088C55FC, gt::ReturnKind::Float);
GT_DECOMP(0x088C6454u, gt::game::st_088C54AC::func_088C6454, gt::ReturnKind::Word);
GT_DECOMP(0x088C7D50u, gt::game::st_088C54AC::func_088C7D50, gt::ReturnKind::Word);
GT_DECOMP(0x088C896Cu, gt::game::st_088C54AC::func_088C896C, gt::ReturnKind::Word);
