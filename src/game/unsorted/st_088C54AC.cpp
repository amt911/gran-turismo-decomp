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

// Sets up a probe record at frame + 0x18 from (x, y, z) (f12-f14) and the id words from the caller's stack (sp + 0xC0/+0xC4),
// calls method +8 of `object` (a0) with it; when the probe hits (byte +0x44) writes zeros to the outputs and answers 0, else
// writes height, flag, kind and type to a1, t2, t0, t1, the two slopes to a2 and t3, and answers 1.
void func_088C58F0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 height_out = argument(ctx, 1);
    const u32 slope_out = argument(ctx, 2);
    const u32 third_out = argument(ctx, 3);
    const u32 kind_out = argument(ctx, 4);
    const u32 type_out = argument(ctx, 5);
    const u32 flag_out = argument(ctx, 6);
    const float x = float_argument(ctx, 0);
    const float y = float_argument(ctx, 1);
    const float z = float_argument(ctx, 2);
    const float angle = float_argument(ctx, 3);
    GuestFrame frame(ctx, 0xC0u);
    const Saved saved(rt, ctx, frame,
                      {{31u, 0x84u}, {30u, 0x80u}, {23u, 0x7Cu}, {22u, 0x78u}, {21u, 0x74u}, {20u, 0x70u},
                       {19u, 0x6Cu}, {18u, 0x68u}, {17u, 0x64u}, {16u, 0x60u}});
    const u32 id_low = frame.at(0xC0u);  // the caller's stack words
    const u32 id_high = frame.at(0xC4u);
    const u32 record = frame.at(0x18u);
    const u32 pair = frame.at(0x10u);
    put(rt, frame.at(0x50u), third_out);
    call(rt, ctx, 0x089545BCu, {record});
    put(rt, frame.at(0x48u), id_low);
    put(rt, frame.at(0x4Cu), id_high);
    put_float(rt, frame.at(0x20u), -y);
    put(rt, pair, id_low);
    put(rt, frame.at(0x14u), id_high);
    put_float(rt, frame.at(0x18u), x);
    put_float(rt, frame.at(0x1Cu), z);
    call_virtual(rt, ctx, object, 8u, {object, record});
    const u32 probe_low = word(rt, frame.at(0x48u));
    const u32 probe_high = word(rt, frame.at(0x4Cu));
    const u32 hit_flag = u8_at(rt, frame.at(0x44u));
    put(rt, word(rt, frame.at(0x50u)), 0u);
    put(rt, pair, probe_low);
    put(rt, frame.at(0x14u), probe_high);
    put(rt, slope_out, 0u);
    if (hit_flag != 0u) {
        put(rt, height_out, 0u);
        put(rt, flag_out, 0u);
        put(rt, kind_out, 0u);
        put(rt, type_out, 0u);
        give(ctx, 0u);
        return;
    }
    const u32 low_bit = u8_at(rt, frame.at(0x47u)) & 1u;
    const float centre = float_at(rt, frame.at(0x24u));
    put_float(rt, height_out, centre);
    constexpr float kHalf = 0.5f;
    put(rt, flag_out, low_bit);
    const u32 kind = call(rt, ctx, 0x08954618u, {record});
    const u32 type_byte = u8_at(rt, frame.at(0x46u));
    put(rt, kind_out, kind);
    const float sine = call_float(rt, ctx, 0x08B49CC8u, {}, {angle});
    put(rt, type_out, type_byte);
    const float cosine = call_float(rt, ctx, 0x08B499B8u, {}, {angle});
    const float sin_half = psp_mul(sine, kHalf);
    const float cos_half = psp_mul(cosine, kHalf);
    const float corner1 = call_float(rt, ctx, 0x088C5834u, {object, pair, frame.at(0u)}, {x - sin_half, y + cos_half, z});
    const float corner2 = call_float(rt, ctx, 0x088C5834u, {object, pair, frame.at(4u)}, {x + sin_half, y - cos_half, z});
    const float corner3 = call_float(rt, ctx, 0x088C5834u, {object, pair, frame.at(8u)}, {x - cos_half, y - sin_half, z});
    const float corner4 = call_float(rt, ctx, 0x088C5834u, {object, pair, frame.at(0xCu)}, {x + cos_half, y + sin_half, z});
    const u32 flag1 = word(rt, frame.at(0u));
    const u32 flag2 = word(rt, frame.at(4u));
    const u32 flag3 = word(rt, frame.at(8u));
    const u32 flag4 = word(rt, frame.at(0xCu));
    if (flag1 != 0u && flag2 != 0u) {
        give(ctx, 0u);
        return;
    }
    if (flag3 != 0u && flag4 != 0u) {
        give(ctx, 0u);
        return;
    }
    float first;
    if (flag1 != 0u) first = call_float(rt, ctx, 0x08B4A430u, {}, {centre - corner2, kHalf});
    else if (flag2 != 0u) first = call_float(rt, ctx, 0x08B4A430u, {}, {corner1 - centre, kHalf});
    else first = call_float(rt, ctx, 0x08B4A430u, {}, {corner1 - corner2, 1.0f});
    put_float(rt, slope_out, first);
    float second;
    if (flag3 != 0u) second = call_float(rt, ctx, 0x08B4A430u, {}, {centre - corner4, kHalf});
    else if (flag4 != 0u) second = call_float(rt, ctx, 0x08B4A430u, {}, {corner3 - centre, kHalf});
    else second = call_float(rt, ctx, 0x08B4A430u, {}, {corner3 - corner4, 1.0f});
    put_float(rt, word(rt, frame.at(0x50u)), second);
    give(ctx, 1u);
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

// (self, kind, low, high, radius, extra, point_out, normal_out): asks the world object at self + 0xC for a contact probe
// (frame + 0x38: mode 3, sub-kind 2 when kind == 4 else 0, contact kind from method +0x24 or 6) and runs its query with
// the 64-bit candidate at frame + 0x30. The listener at self + 0x14 may accept (frame + 0x2C cleared): point_out + 4
// becomes the hit y, normal_out (when given) the normal at frame + 0x18 normalised, and the accepted pair is returned;
// on rejection up to three candidates are tried (low/high, then frame + 0x58, then frame + 0x90). v0:v1 = the pair.
void func_088CA2BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 kind = argument(ctx, 1);
    u32 low = argument(ctx, 2);
    u32 high = argument(ctx, 3);
    const float radius = float_argument(ctx, 0);
    const float extra = float_argument(ctx, 1);
    const u32 point_out = argument(ctx, 4);
    const u32 normal_out = argument(ctx, 5);
    GuestFrame frame(ctx, 0xE0u);
    const Saved saved(rt, ctx, frame,
                      {{31u, 0xC4u}, {30u, 0xC0u}, {23u, 0xBCu}, {22u, 0xB8u}, {21u, 0xB4u}, {20u, 0xB0u},
                       {19u, 0xACu}, {18u, 0xA8u}, {17u, 0xA4u}, {16u, 0xA0u}});
    put(rt, frame.at(0x38u), 3u);
    put(rt, frame.at(0x3Cu), kind == 4u ? 2u : 0u);
    const u32 world = word(rt, self + 0xCu);
    if (call_virtual(rt, ctx, world, 0x18u, {world}) != 0u) {
        const u32 queried = word(rt, self + 0xCu);
        put(rt, frame.at(0x40u), call_virtual(rt, ctx, queried, 0x24u, {queried, kind}));
    } else {
        put(rt, frame.at(0x40u), 6u);
    }
    const u32 querier = word(rt, self + 0xCu);
    put(rt, frame.at(0x48u), bits_of(extra));
    put(rt, frame.at(0x44u), 0u);
    put(rt, frame.at(0x4Cu), 0u);
    const u32 helper = call_virtual(rt, ctx, querier, 0x1Cu, {querier});
    call_virtual(rt, ctx, helper, 8u, {helper, word(rt, self + 0xCu), frame.at(0x38u)});
    const float y = -float_at(rt, frame.at(0x64u));
    const float x = float_at(rt, frame.at(0x60u));
    const float z = float_at(rt, frame.at(0x68u));
    const u32 first_low = word(rt, frame.at(0x50u));
    const u32 first_high = word(rt, frame.at(0x54u));
    const u32 second_low = word(rt, frame.at(0x58u));
    const u32 second_high = word(rt, frame.at(0x5Cu));
    put(rt, frame.at(0x90u), first_low);
    put(rt, frame.at(0x94u), first_high);
    call(rt, ctx, 0x089545BCu, {frame.at(0u)});
    put8(rt, frame.at(0x2Cu), 1u);
    put_float(rt, frame.at(4u), radius);
    put_float(rt, point_out, x);
    put_float(rt, point_out + 8u, y);
    put_float(rt, frame.at(0u), x);
    put_float(rt, frame.at(8u), y);
    for (u32 attempt = 0u; attempt < 3u; ++attempt) {
        if (attempt == 1u) {
            put(rt, frame.at(0x30u), second_low);
            put(rt, frame.at(0x34u), second_high);
        } else if (attempt == 2u) {
            put(rt, frame.at(0x30u), word(rt, frame.at(0x90u)));
            put(rt, frame.at(0x34u), word(rt, frame.at(0x94u)));
        } else {
            put(rt, frame.at(0x30u), low);
            put(rt, frame.at(0x34u), high);
        }
        const u32 listener = word(rt, self + 0x14u);
        if (listener != 0u) call_virtual(rt, ctx, listener, 0x18u, {listener, frame.at(0u)});
        if (u8_at(rt, frame.at(0x2Cu)) == 0u) {
            const u32 reflect_y = word(rt, frame.at(0xCu));
            low = word(rt, frame.at(0x30u));
            high = word(rt, frame.at(0x34u));
            put(rt, point_out + 4u, reflect_y);
            if (normal_out != 0u) {
                put(rt, frame.at(0x3Cu), word(rt, frame.at(0x1Cu)));
                put(rt, frame.at(0x38u), word(rt, frame.at(0x18u)));
                put(rt, frame.at(0x40u), word(rt, frame.at(0x20u)));
                put(rt, frame.at(0x44u), 0u);
                const float squared = call_float(rt, ctx, 0x08B4A744u, {frame.at(0x38u)});
                const float scale = 1.0f / std::sqrt(squared);
                call_float(rt, ctx, 0x08B4A6A0u, {frame.at(0x38u)}, {scale});
                put_float(rt, normal_out + 4u, float_at(rt, frame.at(0x3Cu)));
                put_float(rt, normal_out, float_at(rt, frame.at(0x38u)));
                put_float(rt, normal_out + 8u, float_at(rt, frame.at(0x40u)));
            }
            break;
        }
        if (attempt == 2u) {
            put_float(rt, point_out + 4u, z);
            if (normal_out != 0u) {
                put_float(rt, normal_out + 4u, 1.0f);
                put(rt, normal_out + 8u, 0u);
                put(rt, normal_out, 0u);
            }
        }
    }
    give_pair(ctx, low, high);
}

} // namespace st_088C54AC
} // namespace gt::game

GT_DECOMP(0x088C54ACu, gt::game::st_088C54AC::func_088C54AC, gt::ReturnKind::Word);
GT_DECOMP(0x088C55FCu, gt::game::st_088C54AC::func_088C55FC, gt::ReturnKind::Float);
GT_DECOMP(0x088C58F0u, gt::game::st_088C54AC::func_088C58F0, gt::ReturnKind::Word);
GT_DECOMP(0x088C6454u, gt::game::st_088C54AC::func_088C6454, gt::ReturnKind::Word);
GT_DECOMP(0x088C7D50u, gt::game::st_088C54AC::func_088C7D50, gt::ReturnKind::Word);
GT_DECOMP(0x088C896Cu, gt::game::st_088C54AC::func_088C896C, gt::ReturnKind::Word);
GT_DECOMP(0x088CA2BCu, gt::game::st_088C54AC::func_088CA2BC, gt::ReturnKind::DoubleWord);
