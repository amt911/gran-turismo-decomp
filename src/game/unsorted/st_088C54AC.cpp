// Structured rewrites of functions from 088C54AC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0889.hpp"
#include "gt/types/088C.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088C.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Reads the float at P+0x40+index*0x40+0x14, where P = 0x088C541C(a0, 4) is an entry of kind >= 6 and `key` (a1) picks
// the index through the table 0x08C89E7C; stores it at `out` (a2). v0 = 1 when stored, else 0; v1 = P, or the table address
// once the table was reached.
GT_FUNCTION(0x088C54ACu, func_088C54AC, Word, (Game &game, Ptr<Object_088C541C> a0, u32 key, Ptr<float> out)) {
    Frame frame(game, 0x10u);
    const Saved saved(game.rt, game.ctx, frame, {{17u, 0x4u}, {16u, 0x0u}, {31u, 0x8u}});
    const Ptr<Object_088C54AC_entry> entry = func_088C541C(game, a0, 4u);
    if (entry == 0u) {
        return 0u;
    }
    if (out == 0u) {
        return 0u;
    }
    const u32 kind = entry->f0;
    if (signed_of(kind) < 6) {
        return 0u;
    }
    if (key >= 6u) {
        return 0u;
    }
    constexpr u32 kTable = 0x08C89E7Cu;
    const u32 handler = word(game, kTable + key * 4u);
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
        return 0u;
    }
    const float value = entry->f54[index].f0;
    *out = value;
    return 1u;
}

// f0 = the float at +0x14 of entry (a1 + 3) of the table 0x088C541C(a0, 4) (64-byte entries from table + 0x40) when the
// entry is in range, else 0.0.
GT_FUNCTION(0x088C55FCu, func_088C55FC, Float, (Game &game, Ptr<Object_088C541C> a0, u32 index)) {
    Frame frame(game, 0x10u);
    const Saved saved(game.rt, game.ctx, frame, {{31u, 0x4u}, {16u, 0x0u}});
    const Ptr<Object_088C55FC_table> table = func_088C541C(game, a0, 4u);
    if (table != 0u) {
        const Ptr<Object_088C55FC_rows> rows = address_of(table->f40);
        if (rows != 0u) {
            const s32 count = signed_of(table->f0);
            const s32 row = signed_of(index + 3u);
            if (row >= 0 && row < count) {
                return rows[row].f14;
            }
        }
    }
    return 0.0f;
}

// Constructor of the object at a0: vtable 0x08CC3348, then a 0x18-byte block from 0x08B62344(0x18) with vtable 0x08CC3420,
// four zero words and a zero byte at +0x14, stored at word(a0 + 4); v0 = the block.
GT_FUNCTION(0x088C6454u, func_088C6454, Word, (Game &game, Ptr<Object_0889867C_1> self)) {
    Frame frame(game, 0x10u);
    const Saved saved(game.rt, game.ctx, frame, {{31u, 0x4u}, {16u, 0x0u}});
    self->f0 = 0x08CC3348u;
    const Ptr<Object_088C541C> block = static_cast<u32>(func_08B62344(game, 0x18u));
    block->f0 = 0x08CC3420u;
    block->f4 = 0u;
    block->f8 = 0.0f;
    block->fC = 0u;
    block->f10 = 0u;
    block->f14 = 0u;
    self->f4 = block;
    return block;
}

// a0 = the mesh state, a1 = an object handed to 0x08AF26F0 untouched, f12 = a ratio. f12 * 255 becomes the alpha byte of
// the two colour words at sp + 0x10 / sp + 0x14 (0xFFFF5E20 / 0xFFFFFFFF once the byte no longer fits); each of the
// state's +0xACC vertices (0xC bytes each from the list at +0x254) is turned into the scratch block at sp by 0x088C7920,
// 0x08B5A7F0 writes three floats into it, and a 0x10-byte record (colour, then the floats) goes to the buffer 0x08B56A00
// returned. The colour alternates per column; the first vertex of every fourth level is 0x00FFFFFF. v0 = the last
// graphics-library call's result.
GT_FUNCTION(0x088C7D50u, func_088C7D50, Void, (Game &game, Ptr<Object_088C7948> state, u32 passed, float ratio)) {
    Frame frame(game, 0x60u);
    const Saved saved(game.rt, game.ctx, frame,
                      {{31u, 0x44u}, {30u, 0x40u}, {23u, 0x3Cu}, {22u, 0x38u}, {21u, 0x34u}, {20u, 0x30u},
                       {19u, 0x2Cu}, {18u, 0x28u}, {17u, 0x24u}, {16u, 0x20u}});
    const u32 sp = frame.at(0u);
    func_08AF26F0(game, passed);
    constexpr float kTwoTo31 = 2147483648.0f;
    const float scaled = psp_mul(ratio, 255.0f);
    u32 alpha = static_cast<u32>(trunc_word(scaled));
    if (kTwoTo31 <= scaled) alpha = static_cast<u32>(trunc_word(scaled - kTwoTo31)) | 0x80000000u;
    if (alpha < 0x100u) {
        put(game, sp + 0x14u, (alpha << 24) | 0x00FFFFFFu);
        put(game, sp + 0x10u, (alpha << 24) | 0x00FF5E20u);
    } else {
        put(game, sp + 0x10u, 0xFFFF5E20u);
        put(game, sp + 0x14u, 0xFFFFFFFFu);
    }
    const u32 count = state->fACC;
    put(game, sp + 0x18u, func_08B550E0(game, count << 4));
    func_08B56A00(game, 0u);
    Ptr<Object_088C7D50_cursor> cursor = word(game, sp + 0x18u);
    if (signed_of(count) > 0) {
        u32 column = 0u;
        u32 alternate = 0u;
        Ptr<Vector3> entry = address_of(state->f254);
        for (u32 vertex = 0; vertex != count; ++vertex) {
            const u32 stride = state->fAC4;
            u32 colour = word(game, sp + 0x10u);
            if ((alternate & 1u) == 0u) colour = word(game, sp + 0x14u);
            const s32 position = remainder(signed_of(column), signed_of(stride + 2u));
            const bool highlight = position == signed_of(stride + 1u);
            if (highlight) colour = 0x00FFFFFFu;
            const Ptr<Vector3> record = entry;
            ++entry;
            func_088C7920(game, record, sp);
            func_08B5A7F0(game, sp, sp);
            cursor->f0 = colour;
            cursor->f4 = word(game, sp);
            cursor->f8 = word(game, sp + 4u);
            cursor->fC = word(game, sp + 8u);
            ++cursor;
            if (vertex % 4u == 3u) {
                if (!highlight) alternate += 1u;
                column += 1u;
            }
        }
    }
    func_08B569A0(game);
    func_08B56510(game);
    func_08B555F8(game, word(game, sp + 0x18u));
    func_08B556A0(game, 0u, 0u, 0x103u, 0u, 3u, 0u);
    func_08B55588(game, 4u, count);
    func_08B56940(game);
}

// a0 = the object (word +4 = a finder), a1 = a position vector (3 floats, updated in place). 0x088D2D10(word(a0 + 4),
// frame + 0x30, frame + 0x18) looks at the point (x, y + 10, z): found, the vector becomes the hit point and the normal at
// frame + 0x4C is the up direction; otherwise the up direction is (0, 1, 0). The direction is normalised, scaled by 0.04
// and added to the vector; v0 = the last call's result.
GT_FUNCTION(0x088C896Cu, func_088C896C, Void, (Game &game, Ptr<Object_088C896C> object, Ptr<Vector3> vector)) {
    Frame frame(game, 0xA0u);
    const Saved saved(game.rt, game.ctx, frame,
                      {{19u, 0x7Cu}, {18u, 0x78u}, {16u, 0x70u}, {52u, 0x90u}, {31u, 0x80u}, {17u, 0x74u}});
    const u32 direction = frame.at(0x24u);
    const u32 scaled = frame.at(0xCu);
    const float y = vector->y + 10.0f;
    const float x = vector->x;
    const float z = vector->z;
    put(game, frame.at(0x64u), 0xFFFFFFFFu);
    put_float(game, frame.at(0x18u), x);
    put_float(game, frame.at(0x20u), z);
    put_float(game, frame.at(0x1Cu), y);
    put(game, frame.at(0x60u), 0u);
    u32 output;
    if (func_088D2D10(game, object->f4, frame.at(0x30u), frame.at(0x18u)) != 0u) {
        vector->y = float_at(game, frame.at(0x34u));
        vector->z = float_at(game, frame.at(0x38u));
        vector->x = float_at(game, frame.at(0x30u));
        put_float(game, direction, float_at(game, frame.at(0x4Cu)));
        put_float(game, direction + 4u, float_at(game, frame.at(0x50u)));
        put_float(game, direction + 8u, float_at(game, frame.at(0x54u)));
        output = scaled;
    } else {
        put(game, direction, 0u);
        put_float(game, direction + 4u, 1.0f);
        put(game, direction + 8u, 0u);
        output = frame.at(0u);
    }
    const float length_squared = func_08B4A720(game, direction);
    const float inverse_length = 1.0f / std::sqrt(length_squared);
    func_08B4A5E8(game, direction, inverse_length);
    Ptr<Vector3>(output)->x = float_at(game, direction);
    Ptr<Vector3>(output)->y = float_at(game, direction + 4u);
    Ptr<Vector3>(output)->z = float_at(game, direction + 8u);
    func_08B4A5E8(game, address_of(Ptr<Vector3>(output)->x), 0.04f);
    func_08B4AA34(game, address_of(vector->x), address_of(vector->x), address_of(Ptr<Vector3>(output)->x));
}

} // namespace gt::game
