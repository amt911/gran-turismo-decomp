// Functions from 08B50000 on, in address order.
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/game/typed.hpp"
#include "gt/vfpu.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

// The float of a 2x2 table picked by the parity of the two (incremented) indices.
GT_FUNCTION(0x08B503ACu, func_08B503AC, Float, (Game &game, u32 table, u32 a1, u32 a2)) {
    const s32 column = static_cast<s32>(a1 + 1u);
    const s32 row = static_cast<s32>(a2 + 1u);
    const s32 index = (row % 2) * 2 + column % 2;
    return float_at(game, table + static_cast<u32>(index) * 4u);
}

// Writes an orthographic projection matrix for the box (f12, f13) x (f14, f15) x (f16, f17).
GT_FUNCTION(0x08B50424u, func_08B50424, Void,
            (Game &game, u32 out, float right, float left, float top, float bottom, float far_z, float near_z)) {
    const float width = 1.0f / (right - left);
    const float height = 1.0f / (top - bottom);
    const float depth = 1.0f / (far_z - near_z);
    put_float(game, out + 0x3Cu, 1.0f);
    put(game, out + 0x10u, 0u);
    put(game, out + 0x20u, 0u);
    put(game, out + 0x4u, 0u);
    put(game, out + 0x24u, 0u);
    put(game, out + 0x8u, 0u);
    put(game, out + 0x18u, 0u);
    put_float(game, out + 0x30u, hot::psp_mul(width, right + left));
    put_float(game, out + 0x0u, hot::psp_mul(width, -2.0f));
    put_float(game, out + 0x14u, hot::psp_mul(height, -2.0f));
    put_float(game, out + 0x34u, hot::psp_mul(height, top + bottom));
    put_float(game, out + 0x28u, depth + depth);
    put_float(game, out + 0x38u, hot::psp_mul(depth, far_z + near_z));
    put(game, out + 0xCu, 0u);
    put(game, out + 0x1Cu, 0u);
    put(game, out + 0x2Cu, 0u);
}

// Passes eight floats of the object (f12-f19) and one more on the stack to 0x08B513B0.
GT_FUNCTION(0x08B504B4u, func_08B504B4, Float, (Game &game, u32 self)) {
    const float extra = float_at(game, self + 0x20u);
    const float f12 = float_at(game, self + 0x0u);
    const float f13 = float_at(game, self + 0x4u);
    const float f14 = float_at(game, self + 0x8u);
    const float f15 = float_at(game, self + 0xCu);
    const float f16 = float_at(game, self + 0x10u);
    const float f17 = float_at(game, self + 0x14u);
    const float f18 = float_at(game, self + 0x18u);
    const float f19 = float_at(game, self + 0x1Cu);
    Frame frame(game, 0x20u);
    put_float(game, frame.at(0x0u), extra);
    const float result = func_08B513B0(game, f12, f13, f14, f15, f16, f17, f18, f19);
    return result;
}

// Gathers the wrapped 3x3 neighbourhood of a 4x4 float matrix (row i, column j) and returns the callee's measure of it.
GT_FUNCTION(0x08B504F4u, func_08B504F4, Float, (Game &game, u32 matrix, u32 row, u32 column)) {
    Frame frame(game, 0x40u);
    const u32 r1 = static_cast<u32>(static_cast<s32>(row + 1u) % 4);
    const u32 r2 = static_cast<u32>(static_cast<s32>(row + 2u) % 4);
    const u32 r3 = static_cast<u32>(static_cast<s32>(row + 3u) % 4);
    const u32 c1 = static_cast<u32>(static_cast<s32>(column + 1u) % 4) * 4u;
    const u32 c2 = static_cast<u32>(static_cast<s32>(column + 2u) % 4) * 4u;
    const u32 c3 = static_cast<u32>(static_cast<s32>(column + 3u) % 4) * 4u;
    const u32 m10 = word(game, matrix + (r1 + c2) * 4u);
    const u32 m20 = word(game, matrix + (r1 + c3) * 4u);
    const u32 m01 = word(game, matrix + (c1 + r2) * 4u);
    const u32 m11 = word(game, matrix + (c2 + r2) * 4u);
    const u32 m21 = word(game, matrix + (c3 + r2) * 4u);
    const u32 m02 = word(game, matrix + (c1 + r3) * 4u);
    const u32 m12 = word(game, matrix + (c2 + r3) * 4u);
    const u32 m22 = word(game, matrix + (c3 + r3) * 4u);
    const u32 m00 = word(game, matrix + (r1 + c1) * 4u);
    put(game, frame.at(0xCu), m10);
    put(game, frame.at(0x0u), m00);
    put(game, frame.at(0x18u), m20);
    put(game, frame.at(0x4u), m01);
    put(game, frame.at(0x10u), m11);
    put(game, frame.at(0x1Cu), m21);
    put(game, frame.at(0x8u), m02);
    put(game, frame.at(0x14u), m12);
    put(game, frame.at(0x20u), m22);
    return func_08B504B4(game, frame.at(0x0u));
}

// Passes a 4x4 matrix by value.
GT_FUNCTION(0x08B50698u, func_08B50698, Float, (Game &game, u32 matrix)) {
    float values[16];
    for (u32 i = 0u; i < 16u; ++i) values[i] = float_at(game, matrix + i * 4u);
    Frame frame(game, 0x30u);
    for (u32 i = 0u; i < 8u; ++i) put_float(game, frame.at(i * 4u), values[8u + i]);
    const float result = func_08B51400(game, values[0], values[1], values[2], values[3], values[4], values[5], values[6], values[7]);
    return result;
}

// Orthographic projection matrix.
GT_FUNCTION(0x08B50710u, func_08B50710, Void,
            (Game &game, u32 out, float left, float right, float bottom, float top, float near_plane, float far_plane)) {
    const float inverse_depth = 1.0f / (far_plane - near_plane);
    const float inverse_width = 1.0f / (right - left);
    const float inverse_height = 1.0f / (top - bottom);
    const float depth_offset = hot::psp_mul(near_plane, hot::psp_mul(far_plane, -2.0f));
    const float depth_sum = -(near_plane + far_plane);
    const float doubled_near = near_plane + near_plane;
    put_float(game, out + 0x2Cu, -1.0f);
    for (const u32 offset : {0x3Cu, 0x10u, 0x30u, 0x4u, 0x34u}) put(game, out + offset, 0u);
    put_float(game, out + 0x20u, hot::psp_mul(inverse_width, left + right));
    put_float(game, out + 0x0u, hot::psp_mul(inverse_width, doubled_near));
    put_float(game, out + 0x14u, hot::psp_mul(inverse_height, doubled_near));
    put_float(game, out + 0x24u, hot::psp_mul(inverse_height, bottom + top));
    put_float(game, out + 0x28u, hot::psp_mul(inverse_depth, depth_sum));
    put_float(game, out + 0x38u, hot::psp_mul(inverse_depth, depth_offset));
    for (const u32 offset : {0x8u, 0x18u, 0xCu, 0x1Cu}) put(game, out + offset, 0u);
}

GT_FUNCTION(0x08B507B8u, func_08B507B8, Void, (Game &game, u32 a0)) {
    func_08B50D70(game, a0);
}

GT_FUNCTION(0x08B507C0u, func_08B507C0, Void, (Game &game, u32 a0, u32 a1)) {
    func_08B50C8C(game, a0, a1);
}

GT_FUNCTION(0x08B507C8u, func_08B507C8, Float, (Game &game, u32 a0)) {
    return func_08B50C18(game, a0);
}

GT_FUNCTION(0x08B507D0u, func_08B507D0, Float, (Game &game, u32 a0, u32 a1)) {
    return func_08B50BF8(game, a0, a1);
}

GT_FUNCTION(0x08B507D8u, func_08B507D8, Void, (Game &game, u32 a0)) {
    func_08B50C84(game, a0);
}

GT_FUNCTION(0x08B507E0u, func_08B507E0, Void, (Game &game, u32 a0, u32 a1)) {
    func_08B50C20(game, a0, a1);
}

// Loads the four floats of a0 and goes on in 08B513A0.
GT_FUNCTION(0x08B507E8u, func_08B507E8, Float, (Game &game, u32 vector)) {
    const float next_f3 = float_at(game, vector + 0xCu);
    const float next_f0 = float_at(game, vector);
    const float next_f1 = float_at(game, vector + 0x4u);
    const float next_f2 = float_at(game, vector + 0x8u);
    return func_08B513A0(game, next_f0, next_f1, next_f2, next_f3);
}

GT_FUNCTION(0x08B50938u, func_08B50938, Void, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    func_08C52EE4(game, a0, a1, a2, a3);
}

GT_FUNCTION(0x08B50940u, func_08B50940, Word, (Game &game, u32 a0, u32 a1, u32 a2)) {
    Frame frame(game, 0x10u);
    return func_08C52F8C(game, a0, a1, a2);
}

// 0x08B5095C: 0x08C53264(caller's a0-a2).
GT_FUNCTION(0x08B5095Cu, func_08B5095C, Word, (Game &game, u32 a0, u32 a1, u32 a2)) {
    Frame frame(game, 0x10u);
    return func_08C53264(game, a0, a1, a2);
}

// 0x08B50978: 0x08C5355C(caller's a0-a3).
GT_FUNCTION(0x08B50978u, func_08B50978, Word, (Game &game, u32 a0, u32 a1, u32 a2)) {
    Frame frame(game, 0x10u);
    return func_08C5355C(game, a0, a1, a2);
}

GT_FUNCTION(0x08B50994u, func_08B50994, Void, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    func_08C52718(game, a0, a1, a2, a3);
}

GT_FUNCTION(0x08B5099Cu, func_08B5099C, Void, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    func_08C52670(game, a0, a1, a2, a3);
}

GT_FUNCTION(0x08B509A4u, func_08B509A4, Void, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    func_08C5380C(game, a0, a1, a2, a3);
}

GT_FUNCTION(0x08B509ACu, func_08B509AC, Void, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    func_08C538B4(game, a0, a1, a2, a3);
}

GT_FUNCTION(0x08B509B4u, func_08B509B4, Void, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    func_08C5395C(game, a0, a1, a2, a3);
}

GT_FUNCTION(0x08B509BCu, func_08B509BC, Void, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    func_08C53A04(game, a0, a1, a2, a3);
}

GT_FUNCTION(0x08B509C4u, func_08B509C4, Void, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    func_08C52868(game, a0, a1, a2, a3);
}

GT_FUNCTION(0x08B509CCu, func_08B509CC, Void, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    func_08C527C0(game, a0, a1, a2, a3);
}

GT_FUNCTION(0x08B509D4u, func_08B509D4, Void, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    func_08C53AAC(game, a0, a1, a2, a3);
}

GT_FUNCTION(0x08B509DCu, func_08B509DC, Void, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    func_08C53B54(game, a0, a1, a2, a3);
}

GT_FUNCTION(0x08B509E4u, func_08B509E4, Void, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    func_08C53BFC(game, a0, a1, a2, a3);
}

// Orthographic-style projection matrix with its own scale for the diagonal.
GT_FUNCTION(0x08B50B50u, func_08B50B50, Void,
            (Game &game, u32 out, float left, float right, float bottom, float top, float near_plane, float far_plane, float scale)) {
    const float inverse_depth = 1.0f / (far_plane - near_plane);
    const float inverse_width = 1.0f / (right - left);
    const float inverse_height = 1.0f / (top - bottom);
    const float depth_offset = hot::psp_mul(near_plane, hot::psp_mul(far_plane, -2.0f));
    const float depth_sum = -(near_plane + far_plane);
    const float doubled_scale = scale + scale;
    put_float(game, out + 0x2Cu, -1.0f);
    for (const u32 offset : {0x3Cu, 0x10u, 0x30u, 0x4u, 0x34u}) put(game, out + offset, 0u);
    put_float(game, out + 0x20u, hot::psp_mul(inverse_width, left + right));
    put_float(game, out + 0x0u, hot::psp_mul(inverse_width, doubled_scale));
    put_float(game, out + 0x14u, hot::psp_mul(inverse_height, doubled_scale));
    put_float(game, out + 0x24u, hot::psp_mul(inverse_height, bottom + top));
    put_float(game, out + 0x28u, hot::psp_mul(inverse_depth, depth_sum));
    put_float(game, out + 0x38u, hot::psp_mul(inverse_depth, depth_offset));
    for (const u32 offset : {0x8u, 0x18u, 0xCu, 0x1Cu}) put(game, out + offset, 0u);
}

// Passes the four floats at a1 and the four fields of a0 on.
GT_FUNCTION(0x08B50BF8u, func_08B50BF8, Float, (Game &game, u32 self, u32 source)) {
    const float next_f3 = float_at(game, source + 0xCu);
    const float next_f0 = float_at(game, source);
    const float next_f1 = float_at(game, source + 4u);
    const float next_f2 = float_at(game, source + 8u);
    return func_08B50D78(game, self, self + 4u, self + 8u, self + 0xCu, next_f0, next_f1, next_f2, next_f3);
}

// Spreads a nine-float matrix into the nine-pointer setter.
GT_FUNCTION(0x08B50C20u, func_08B50C20, Void, (Game &game, u32 self, u32 source)) {
    Frame frame(game, 0x20u);
    const float f0 = float_at(game, source);
    const float f1 = float_at(game, source + 0x4u);
    const float f2 = float_at(game, source + 0x8u);
    const float f3 = float_at(game, source + 0xCu);
    const float f4 = float_at(game, source + 0x10u);
    const float f5 = float_at(game, source + 0x14u);
    const float f6 = float_at(game, source + 0x18u);
    const float f7 = float_at(game, source + 0x1Cu);
    const u32 ninth = word(game, source + 0x20u);
    put(game, frame.at(0x0u), self + 0x20u);
    put(game, frame.at(0x4u), ninth);
    func_08B50DD4(game, self, self + 0x4u, self + 0x8u, self + 0xCu, self + 0x10u, self + 0x14u, self + 0x18u, self + 0x1Cu, f0, f1, f2, f3, f4, f5, f6, f7);
}

// Inverts the 2x2 matrix (f12 f13; f14 f15) into *a0..*a3 and returns the determinant.
GT_FUNCTION(0x08B50D78u, func_08B50D78, Float, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3, float a, float b, float c, float d)) {
    const float ad = hot::psp_mul(a, d);
    const float minus_b = -b;
    const float bc = hot::psp_mul(b, c);
    const float minus_c = -c;
    const float determinant = ad - bc;
    if (!(determinant == 0.0f)) {
        const float inverse = 1.0f / determinant;
        const float m3 = hot::psp_mul(a, inverse);
        const float m0 = hot::psp_mul(d, inverse);
        const float m1 = hot::psp_mul(inverse, minus_b);
        const float m2 = hot::psp_mul(inverse, minus_c);
        put_float(game, a0, m0);
        put_float(game, a1, m1);
        put_float(game, a2, m2);
        put_float(game, a3, m3);
    }
    return determinant;
}

// f12 * f15 - f13 * f14.
GT_FUNCTION(0x08B513A0u, func_08B513A0, Float, (Game &game, float f0, float f1, float f2, float f3)) {
    static_cast<void>(game.rt);
    const float left = hot::psp_mul(f0, f3);
    const float right = hot::psp_mul(f1, f2);
    return left - right;
}

// 0x08B5156C (a0 = the object, a1 / a2 = two arguments): the vtable 0x08CDAC58 at *this, 0x08B51508(this) stored at
// +0x14, a 0x28-byte node from 0x08B62344 filled by 0x08B52238(node, a1, a2, table) and stored at +0xC20, then the
// words at +0xC, +4 and +8 cleared.
GT_FUNCTION(0x08B5156Cu, func_08B5156C, Word, (Game &game, u32 self, u32 first, u32 second)) {
    u32 result = 0u;
    Frame frame(game, 0x20u);
    put(game, self, 0x08CDAC58u);
    const u32 table = func_08B51508(game, self, first);
    put(game, self + 0x14u, table);
    const u32 node = static_cast<u32>(func_08B62344(game, 0x28u));
    result = func_08B52238(game, node, first, second, table);
    put(game, self + 0xC20u, node);
    put(game, self + 0xCu, 0u);
    put(game, self + 0x4u, 0u);
    put(game, self + 0x8u, 0u);
    return result;
}

// func_08B516F4(this): this[0] = 0x08CDAC58; the child this[0xC20 / 4], if set, gets its vtable method at offset 4 called (a0 = child); then operator delete(this) (tail call).
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): a null child (no call; the routes always have a child).
GT_FUNCTION(0x08B516F4u, func_08B516F4, Void, (Game &game, u32 self)) {
    const u32 child = word(game, self + 0xC20u);
    put(game, self, 0x08CDAC58u);
    if (child != 0u) {
        Frame frame(game, 0x10u);
        call_slot(game, child, 4u, {child});
    }
    func_08B64654(game, self);
}

// 0x08B51774: reads tokens until a closing '>' (0x3E), recursing at each '<' (0x3C).
GT_FUNCTION(0x08B51774u, func_08B51774, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x30u);
    const u32 text = frame.at(0x1u);
    const u32 text_end = frame.at(0x7u);
    const u32 slot = frame.at(0x0u);
    u32 cursor = text;
    do {
        const u32 token = func_08B51F38(game, word(game, self + 0xC20u));
        if (token == 0u) {
            return 0u;
        }
        const u32 character = u8_at(game, token + 0xCu) == 0u ? 0u : static_cast<u32>(static_cast<s8>(u8_at(game, token + 4u)));
        put8(game, cursor++, character);
        if (character == 0x3Eu) {
            return 1u;
        }
        if (character == 0x3Cu) func_08B51774(game, self);
    } while (cursor != text_end);
    if (func_08B7C6BC(game, text, 0x08CB5768u, 6u) == 0u) {
        return func_08B51F7C(game, word(game, self + 0xC20u), 0x08CB5770u);
    }
    for (;;) {
        if (func_08B521A8(game, word(game, self + 0xC20u), slot) == 0u) {
            return 0u;
        }
        s8 character = static_cast<s8>(u8_at(game, slot));
        if (character == 0x3C) {
            func_08B51774(game, self);
            character = static_cast<s8>(u8_at(game, slot));
        }
        if (character == 0x3E) {
            return 1u;
        }
    }
}

// Tokenises the command record (command: text at +0x20, lengths at +0x1C/+0x14, kind at +0x18, context at +0x10, callbacks at +4/+8)
// with 0x08B52238/0x08B51F38 into records at fp+0x28, copies the prefix and the C-string table to stack allocations and
// invokes the callbacks the kind selects (1: +4, 2: +8, 3: both).
GT_FUNCTION(0x08B518F4u, func_08B518F4, Void, (Game &game, u32 command)) {
    Frame fixed(game, 0x880u);
    const SavedAndReloaded saved(game, fixed, {{16u, 0x850u}, {17u, 0x854u}, {18u, 0x858u}, {19u, 0x85Cu}, {20u, 0x860u}, {21u, 0x864u},
                                    {22u, 0x868u}, {23u, 0x86Cu}, {30u, 0x870u}, {31u, 0x874u}});
    VariableFrame frame(game, 0u);  // the alloca's below the fixed frame
    const u32 fp = frame.base();
    u32 records = 0u;
    u32 previous = 0u;
    u32 state = 0u;
    u32 counter = 0xFFFFFFFFu;
    u32 cursor = fp + 0x28u;
    u32 quoted = 0u;
    put(game, fp + 0x834u, command + 0x20u);
    func_08B52238(game, fp, command + 0x20u, word(game, command + 0x1Cu), word(game, command + 0x14u));
    put(game, fp + 0x830u, word(game, command + 0x18u) == 2u ? 1u : 0u);
    u32 limit = word(game, command + 0x1Cu) - 1u;
    for (;;) {
        const u32 token = func_08B51F38(game, fp);
        if (token == 0u) break;
        const u32 text = word(game, fp + 0x20u);
        s32 first = 0;
        if (u8_at(game, token + 0xCu) != 0u) first = s8_at(game, token + 0x04u);
        const u32 toggle = quoted ^ 1u;
        if (state == 1u && first == 0x3D) {
            put(game, cursor + 4u, previous);
            cursor += 8u;
            records += 1u;
            put(game, cursor, text);
            state = 2u;
        }
        if (first == 0x22) quoted = toggle;
        if (quoted != 0u) {
            counter += 1u;
            previous = text;
            continue;
        }
        if (first == 0x20 || first == 0x09 || first == 0x0D || first == 0x0A) {
            if (limit == word(game, command + 0x1Cu) - 1u) limit = counter;
            if (state >= 2u) {
                put(game, cursor + 4u, previous);
                records += 1u;
                cursor += 8u;
            }
            put(game, cursor, text);
            state = 1u;
        }
        counter += 1u;
        previous = text;
    }
    if (state >= 2u) {
        put(game, fp + 0x28u + records * 8u + 4u, previous);
        records += 1u;
    }
    const u32 length = limit - word(game, fp + 0x830u);
    const u32 prefix = frame.alloca_bytes(length, 0x20u, 4u);
    gt_libc_memset(game, prefix, 0u, length + 2u);
    const u32 source_text = word(game, fp + 0x834u);
    gt_libc_memcpy(game, prefix, source_text + word(game, fp + 0x830u), length + 1u);
    const u32 words = records * 4u;
    const u32 table = frame.alloca_bytes(words, 0x22u, 4u);
    put(game, table + words, 0u);
    u32 pointer_cursor = table;
    u32 record_cursor = fp + 0x2Cu;
    for (u32 index = 0u; index < records; ++index) {
        const u32 start = word(game, record_cursor - 4u);
        const u32 end = word(game, record_cursor);
        const u32 span = end - start;
        const u32 entry = frame.alloca_bytes(span, 0x1Fu, 4u);
        put(game, pointer_cursor, entry);
        u32 copy_length = span;
        u32 source = start;
        if (s8_at(game, start) == 0x22) {
            copy_length = span - 2u;
            source = start + 1u;
        }
        gt_libc_memcpy(game, entry, source, copy_length);
        record_cursor += 8u;
        put8(game, word(game, pointer_cursor) + copy_length, 0u);
        pointer_cursor += 4u;
    }
    const u32 kind = word(game, command + 0x18u);
    if (kind == 1u || kind == 3u) {
        const u32 callback = word(game, command + 0x04u);
        if (callback != 0u) call_pointer(game, callback, {word(game, command + 0x10u), prefix, table});
    }
    if (kind == 2u || kind == 3u) {
        const u32 callback = word(game, command + 0x08u);
        if (callback != 0u) call_pointer(game, callback, {word(game, command + 0x10u), prefix, table});
    }
    func_08B52284(game, fp);
}

// --- 0x08B51BF8: the next path segment of a character lexer ---------------------------------------------------------------
// The lexer at this + 0xC20 (0x08B51EE8 advances it: text at +0x18, length at +0x1C, position at +0x20, current character at +8,
// a has-character flag at +0xC, an ASCII flag at +0x10). 0x08B51F38 answers the current character entry (lexer + 4), or 0 at the end.
// The 0x800-byte buffer at this + 0x20 accumulates the characters of one segment; this + 0x18 holds its kind and this + 0x1C its
// length. A '"' toggles the quoted state and is copied like any other character; a '>' outside quotes ends the segment, and when the
// character copied before it was a '/' the segment is closed by a zero byte and the kind becomes 3.
GT_FUNCTION(0x08B51BF8u, func_08B51BF8, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x30u);
    const u32 buffer = self + 0x20u;
    gt_libc_memset(game, buffer, 0u, 0x800u);
    const u32 entry = word(game, self + 0xC20u);
    gt_libc_memcpy(game, buffer, entry + 8u, word(game, entry + 0xCu));
    u32 length = word(game, entry + 0xCu);
    put(game, self + 0x1Cu, 0u);
    const s32 first_character = u8_at(game, entry + 0x10u) != 0u ? s8_at(game, entry + 8u) : 0;
    put(game, self + 0x18u, first_character == 0x2F ? 2u : 1u);
    u32 quoted = 0u;
    u32 previous = 0u;
    u32 previous_start = 0u;
    for (;;) {
        const u32 current = func_08B51F38(game, word(game, self + 0xC20u));
        if (current == 0u) {
            return 0u;
        }
        const s32 character = u8_at(game, current + 0xCu) != 0u ? s8_at(game, current + 4u) : 0;
        if (character == 0x22) quoted ^= 1u;
        if (character == 0x3E && quoted == 0u) {
            if (previous != 0x2F) break;
            put8(game, buffer + previous_start, 0u);
            length -= 1u;
            put(game, self + 0x18u, 3u);
            break;
        }
        previous = static_cast<u32>(character);
        previous_start = length;
        const u32 lexer = word(game, self + 0xC20u);
        gt_libc_memcpy(game, buffer + length, lexer + 8u, word(game, lexer + 0xCu));
        length += word(game, word(game, self + 0xC20u) + 0xCu);
    }
    put(game, self + 0x1Cu, length);
    return word(game, self + 0x18u);
}

// Takes the next byte of the range [base, base + length) at +0x18 / +0x1C with the cursor at +0x20: when one is left, sets
// the flag at +0xC, the byte at +8, its bit 7 inverted at +0x10, advances the cursor and returns 1; else 0.
GT_FUNCTION(0x08B51EE8u, func_08B51EE8, Word, (Game &game, u32 object)) {
    u32 kept_v1 = 0u;
    const u32 base = word(game, object + 0x18u);
    const u32 length = word(game, object + 0x1Cu);
    const u32 cursor = word(game, object + 0x20u);
    kept_v1 = length;
    u32 result = 0u;
    if (cursor < base + length) {
        put(game, object + 0xCu, 1u);
        result = 1u;
        kept_v1 = u8_at(game, cursor);
        put8(game, object + 8u, kept_v1);
        put(game, object + 0x20u, cursor + 1u);
        put8(game, object + 0x10u, (~u8_at(game, cursor) >> 7u) & 1u);
    }
    return result;
}

GT_FUNCTION(0x08B51F74u, func_08B51F74, Word, (Game &game, u32 self)) {
    return u8_at(game, self + 36u);
}

// func_08B52238 with other constants:
GT_FUNCTION(0x08B52208u, func_08B52208, Word, (Game &game, u32 self, u32 a1, u32 a2, u32 a3)) {
    put(game, self + 0x14u, a3);
    put(game, self, 0x08CDAC68u);
    put(game, self + 4u, 0x08CDAC78u);
    put(game, self + 0x1Cu, a2);
    put(game, self + 0x20u, a1);
    put(game, self + 0x18u, a1);
    put8(game, self + 0x24u, 0u);
    return 0x08CDAC68u;
}

// 0x08B52238: initialises the object at a0 (two vtable pointers and the a1 / a2 / a3 fields, flag at +0x24
// cleared); v0 = 0x08CDAC68.
GT_FUNCTION(0x08B52238u, func_08B52238, Word, (Game &game, u32 self, u32 a1, u32 a2, u32 a3)) {
    put(game, self + 0x14u, a3);
    put(game, self, 0x08CDAC68u);
    put(game, self + 4u, 0x08CDAC78u);
    put(game, self + 0x1Cu, a2);
    put(game, self + 0x20u, a1);
    put(game, self + 0x18u, a1);
    put8(game, self + 0x24u, 0u);
    return 0x08CDAC68u;
}

// func_08B52284 with other constants:
GT_FUNCTION(0x08B52268u, func_08B52268, Word, (Game &game, u32 a0)) {
    u32 kept_v1 = 0u;
    kept_v1 = 0x08CDAC68u;
    put(game, a0 + 4u, 0x08CDAC78u);
    put(game, a0, kept_v1);
    return 0x08CDAC78u;
}

GT_FUNCTION(0x08B52284u, func_08B52284, Word, (Game &game, u32 a0)) {
    u32 kept_v1 = 0u;
    kept_v1 = 0x08CDAC68u;
    put(game, a0 + 4u, 0x08CDAC78u);
    put(game, a0, kept_v1);
    return 0x08CDAC78u;
}

GT_FUNCTION(0x08B522A0u, func_08B522A0, Void, (Game &game, u32 self)) {
    put(game, self + 4u, 0x08CDAC78u);
    put(game, self, 0x08CDAC68u);
    func_08B64654(game, self);
}

// func_08876B7C with other constants:
GT_FUNCTION(0x08B52550u, func_08B52550, Void, (Game &game, u32 a0, u32 a1)) {
    func_08B5240C(game, a0, a1, 0u);
}

GT_FUNCTION(0x08B52558u, func_08B52558, Void, (Game &)) {
}

// func_08B52814(a0, a1, a2): v0 = a2.
GT_FUNCTION(0x08B52814u, func_08B52814, Word, (Game &, u32, u32, u32 a2)) {
    return a2;
}

GT_FUNCTION(0x08B5281Cu, func_08B5281C, Void, (Game &game, u32 a0)) {
    func_08B59ADC(game, a0);
}

GT_FUNCTION(0x08B52824u, func_08B52824, Word, (Game &, u32, u32 second)) {
    return second;
}

GT_FUNCTION(0x08B5282Cu, func_08B5282C, Void, (Game &)) {
}

GT_FUNCTION(0x08B52834u, func_08B52834, Void, (Game &)) {
}

GT_FUNCTION(0x08B5283Cu, func_08B5283C, Void, (Game &)) {
}

GT_FUNCTION(0x08B52844u, func_08B52844, Void, (Game &)) {
}

GT_FUNCTION(0x08B5284Cu, func_08B5284C, Void, (Game &game, u32 a0)) {
    for (u32 offset = 0u; offset < 0x20u; offset += 4u) put(game, a0 + offset, 0u);
}

GT_FUNCTION(0x08B52910u, func_08B52910, Word, (Game &game, u32 self)) {
    u32 result = 0u;
    Frame frame(game, 0x10u);
    result = func_08B59ADC(game, word(game, self));
    put(game, self, 0u);
    return result;
}

GT_FUNCTION(0x08B52958u, func_08B52958, Void, (Game &game, u32 self)) {
    // Rebuilds the rectangle at +0x10 (left, top, right, bottom) as origin and size for 0x08B58A54, then draws it
    // with 0x08B58978.
    const u32 left = word(game, self + 0x10u);
    const u32 top = word(game, self + 0x14u);
    const u32 width = word(game, self + 0x18u) - left;
    const u32 height = word(game, self + 0x1Cu) - top;
    {
        Frame frame(game, 0x20u);
        func_08B58A54(game, left, top, width, height);
    }
    func_08B58978(game, left, top, width, height);
}

GT_FUNCTION(0x08B529C8u, func_08B529C8, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    {
        const u32 self = a0;
        const u32 a1 = word(game, self + 4u);
        const u32 a2 = word(game, self + 8u);
        const u32 a3 = word(game, self + 0xCu);
        func_08B58D08(game, word(game, self), a1, a2, a3);
        func_08B52958(game, self);
        return 1u;
    }
}

GT_FUNCTION(0x08B52A08u, func_08B52A08, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    {
        const u32 self = a0;
        const u32 a1 = word(game, self + 4u);
        const u32 a2 = word(game, self + 8u);
        const u32 a3 = word(game, self + 0xCu);
        func_08B58C9C(game, word(game, self), a1, a2, a3);
        func_08B52958(game, self);
        return 1u;
    }
}

// ---- 0x08B52A48 ---- Calls itself without any exit condition.
GT_FUNCTION(0x08B52A48u, func_08B52A48, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    return func_08B52A48(game, a0);
}

GT_FUNCTION(0x08B52AF8u, func_08B52AF8, Void, (Game &)) {
}

GT_FUNCTION(0x08B52B00u, func_08B52B00, Void, (Game &)) {
}

// Byte address of a pixel: base + bytes-per-pixel (2 for format 3, else 4) * (x + y * stride rounded up to 64).
GT_FUNCTION(0x08B52B08u, func_08B52B08, Word, (Game &game, u32 self, u32 x, u32 y)) {
    const u32 stride = (word(game, self + 0x8u) + 0x3Fu) & ~0x3Fu;
    const u32 format = word(game, self + 0x4u);
    const u32 pixel = x + stride * y;
    const u32 base = word(game, self + 0x0u);
    const u32 bytes = (format ^ 0x3u) != 0u ? 0x2u : 0x4u;
    return base + bytes * pixel;
}

// two_step_add rows
GT_FUNCTION(0x08B52B48u, func_08B52B48, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        func_08B5284C(game, self);
    }
    func_08B54808(game, self + 32u);
}

GT_FUNCTION(0x08B52C84u, func_08B52C84, Word, (Game &game, u32 a0)) {
    return func_08B52910(game, a0);
}

// Reads the old value of the member at +0x20, then stores a1 into it.
GT_FUNCTION(0x08B52C8Cu, func_08B52C8C, Word, (Game &game, u32 a0, u32 value)) {
    const u32 member = a0 + 0x20u;
    Frame frame(game, 0x10u);
    const u32 old = func_08B54728(game, member);
    func_08B54720(game, member, value);
    return old;
}

GT_FUNCTION(0x08B52CDCu, func_08B52CDC, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    func_08B54760(game, a0 + 32u, a1, a2);
}

GT_FUNCTION(0x08B52CE4u, func_08B52CE4, Void, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3, u32 a4)) {
    func_08B5293C(game, a0, a1, a2, a3, a4);
}

GT_FUNCTION(0x08B52CECu, func_08B52CEC, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    return func_08B529C8(game, a0);
}

GT_FUNCTION(0x08B52D08u, func_08B52D08, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    return func_08B52A08(game, a0);
}

// 0x08B52A48: 0x10-byte frame, ra spilled, `jal` to its own entry with a nop delay slot. Nothing can
// follow it; the reference loops here (the jal resolves to a label of the same function) until the
// guest stack runs out, which is what the jump models without exhausting the host stack.
// 0x08B52D24: the same frame and a real `jal` to 0x08B52A48 (nop delay slot) with the frame still
// up, so the callee sees sp - 0x10; the epilogue (lw ra, jr ra, addiu sp) follows the call.
GT_FUNCTION(0x08B52D24u, func_08B52D24, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    return func_08B52A48(game, a0);
}

GT_FUNCTION(0x08B52D40u, func_08B52D40, Void, (Game &)) {
}

GT_FUNCTION(0x08B52D48u, func_08B52D48, Word, (Game &game, u32 a0, u32 a1, u32 a2)) {
    return func_08B52B08(game, a0, a1, a2);
}

GT_FUNCTION(0x08B52D50u, func_08B52D50, Word, (Game &)) {
    return 0u;
}

// func_08B52D58(a0 = &{w0, w1, w2, w3}): func_08B58E28(w0, w1, w2, w3) (a tail call). v0 = a0.
GT_FUNCTION(0x08B52D58u, func_08B52D58, Void, (Game &game, u32 source)) {
    const u32 w3 = word(game, source + 12u);
    const u32 w1 = word(game, source + 4u);
    const u32 w0 = word(game, source);
    const u32 w2 = word(game, source + 8u);
    func_08B58E28(game, w0, w1, w2, w3);
}

// func_08B52D70(a0, a1, a2): a tail call of func_08B54F24(0x08D695C8, a0, a1, a2); v0 / v1 stay a0 / a1.
// Branches the routes do not take: none (a straight line).
GT_FUNCTION(0x08B52D70u, func_08B52D70, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    func_08B54F24(game, 0x08D695C8u, a0, a1);
}

// func_08B52D90(x): func_08B54CE4(0x08D695C8, x).
GT_FUNCTION(0x08B52D90u, func_08B52D90, Word, (Game &game, u32)) {
    return func_08B54CE4(game, 0x08D695C8u);
}

// func_08B5A2E8 with other constants:
GT_FUNCTION(0x08B52DA0u, func_08B52DA0, Word, (Game &game)) {
    static_cast<void>(game.rt);
    return func_08B54E98(game, 0x08D695C8u, 0x200u);
}

GT_FUNCTION(0x08B52DB0u, func_08B52DB0, Word, (Game &game)) {
    return word(game, 0x08D695BCu);
}

GT_FUNCTION(0x08B52DBCu, func_08B52DBC, Word, (Game &game)) {
    return word(game, 0x08D695C0u);
}

// Clears two globals.
GT_FUNCTION(0x08B52DC8u, func_08B52DC8, Void, (Game &game)) {
    put(game, 0x08D695BCu, 0u);
    put(game, 0x08D695C0u, 0u);
}

// static_init rows
GT_FUNCTION(0x08B52DDCu, func_08B52DDC, Word, (Game &game, float f0, float f1, float f2, float f3)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    answer = func_08B57E40(game, f0, f1, f2, f3); result = answer;
    put(game, 0x08CE0DCCu, answer);
    return result;
}

// func_08B52E00(f15): f15 * the float at 0x08CB6184 goes to func_08B57E40; its result is stored at 0x08CE0DC8. v0 = that result.
GT_FUNCTION(0x08B52E00u, func_08B52E00, Void, (Game &game, float f0, float f1, float f2, float f3)) {
    float kept_f0 = 0.0f;
    const Frame original_frame(game, 0x10u);
    kept_f0 = float_at(game, 0x08CB6184u);
    const float next_f3 = hot::psp_mul(f3, kept_f0);
    const u32 result = func_08B57E40(game, f0, f1, f2, next_f3);
    put(game, 0x08CE0DC8u, result);
}

// The four bytes of a packed word, each as a fraction of a constant, into the non-null outputs.
GT_FUNCTION(0x08B52E2Cu, func_08B52E2C, Void, (Game &game, u32 first, u32 second, u32 third, u32 fourth)) {
    if (first != 0u) {
        const u32 byte = word(game, 0x08CE0DC8u) & 0xFFu;
        put_float(game, first, static_cast<float>(byte) / float_at(game, 0x08CB6188u));
    }
    if (second != 0u) {
        const u32 byte = (word(game, 0x08CE0DC8u) >> 8) & 0xFFu;
        put_float(game, second, static_cast<float>(byte) / float_at(game, 0x08CB6188u));
    }
    if (third != 0u) {
        const u32 byte = u16_at(game, 0x08CE0DCAu) & 0xFFu;
        put_float(game, third, static_cast<float>(byte) / float_at(game, 0x08CB6188u));
    }
    if (fourth != 0u) {
        const u32 byte = u8_at(game, 0x08CE0DCBu) & 0xFFu;
        put_float(game, fourth, static_cast<float>(byte) / float_at(game, 0x08CB6188u));
    }
}

// 0x08B52F58 (a0 = the object, a1 = a delta; v0 as described): the table of eight words at 0x08C955E4 is copied to the frame, then the command words at
// object[+0x10] + delta (opcode = the top byte, ended by opcode 0xB) are scanned: opcodes 0xA0-0xA7 or in the frame word (opcode - 0xA0) their low 24 bits, 0xA8-0xAF
// or the bits 16-23 shifted up by 8 into the word (opcode - 0xA8), 0xB0 / 0xB1 collect the low 24 bits / the bits 16-23 shifted up in an accumulator. Every frame
// word then gets the delta added. With a stream that starts with the end opcode v0 = 0xB and nothing more happens. Otherwise the command words are
// rewritten in a second pass: opcodes 0xA0-0xA7 keep their top byte and take the low 24 bits of the frame word, 0xA8-0xAF keep all but the bits 16-23 and
// take the frame word's bits 8-15 moved to 16-23 (as the original masks them), 0xB0 takes the low 24 bits of (accumulator + delta), 0xB1 the same sum
// shifted into the bits 16-23; other opcodes are left alone. v0 is the last word computed (stored, or for opcodes the pass ignores the 0xB1 candidate).
GT_FUNCTION(0x08B52F58u, func_08B52F58, Void, (Game &game, u32 object, u32 delta)) {
    Frame frame(game, 0x20u);
    for (u32 i = 0; i < 8u; ++i) put(game, frame.at(4u * i), word(game, 0x08C955E4u + 4u * i));
    const u32 stream = word(game, object + 0x10u) + delta;
    const u32 first_opcode = word(game, stream) >> 24;
    u32 accumulator = 0u;
    if (first_opcode != 0xBu) {
        for (u32 cursor = stream;; cursor += 4u) {
            const u32 command = word(game, cursor);
            const u32 opcode = command >> 24;
            if (opcode == 0xBu) break;
            if (opcode - 0xA0u < 8u) {
                const u32 slot = frame.at(4u * (opcode - 0xA0u));
                put(game, slot, word(game, slot) | with_bit_field(command, 0u, 24u, 8u));
            } else if (opcode - 0xA8u < 8u) {
                const u32 slot = frame.at(4u * (opcode - 0xA8u));
                put(game, slot, word(game, slot) | ((command & 0x00FF0000u) << 8));
            } else if (opcode == 0xB0u) {
                accumulator |= with_bit_field(command, 0u, 24u, 8u);
            } else if (opcode == 0xB1u) {
                accumulator |= (command & 0x00FF0000u) << 8;
            }
        }
    }
    for (u32 i = 0; i < 8u; ++i) put(game, frame.at(4u * i), word(game, frame.at(4u * i)) + delta);
    if (first_opcode == 0xBu) return;
    const u32 sum = accumulator + delta;
    const u32 sum_low = with_bit_field(sum, 0u, 24u, 8u);
    const u32 sum_high = (sum >> 8) & 0x00FF0000u;
    for (u32 cursor = stream;; cursor += 4u) {
        const u32 command = word(game, cursor);
        const u32 opcode = command >> 24;
        if (opcode == 0xBu) break;
        u32 result;
        bool store = true;
        if (opcode - 0xA0u < 8u) {
            result = with_bit_field(command, 0u, 0u, 24u) | with_bit_field(word(game, frame.at(4u * (opcode - 0xA0u))), 0u, 24u, 8u);
        } else if (opcode - 0xA8u < 8u) {
            result = with_bit_field(command, 0u, 16u, 8u) | ((word(game, frame.at(4u * (opcode - 0xA8u))) >> 8) & 0x00FF0000u);
        } else if (opcode == 0xB0u) {
            result = with_bit_field(command, 0u, 0u, 24u) | sum_low;
        } else {
            result = with_bit_field(command, 0u, 16u, 8u) | sum_high;
            store = opcode == 0xB1u;
        }
        if (store) put(game, cursor, result);
    }
}

// 0x08B5314C (a0 = an object with a 16-bit count at +4): walks the count entries from a0 + 0x20, 0x20 bytes apart, calling 0x08B52F58 on each
// with a1 = a0 - *(a0 + 0x1C), and finally stores a0 at a0 + 0x1C; v0 = the count when the walk is skipped and 0 after it.
GT_FUNCTION(0x08B5314Cu, func_08B5314C, Void, (Game &game, u32 object)) {
    const u32 count = u16_at(game, object + 0x4u);
    Frame frame(game, 0x10u);
    if (static_cast<s32>(count) > 0) {
        u32 entry = object + 0x20u;
        s32 done = 0;
        u32 more = 1u;
        while (more != 0u) {
            func_08B52F58(game, entry, object - word(game, object + 0x1Cu));
            ++done;
            entry += 0x20u;
            more = done < static_cast<s32>(u16_at(game, object + 0x4u)) ? 1u : 0u;
        }
    }
    put(game, object + 0x1Cu, object);
}

// func_08B5371C(enable, r, g, b): two 3-word records at 0x08CE0DA8 and 0x08CE0DB8: with `enable` (low byte) nonzero they take the shifted
// components (c + 24) << 24 = r', g', b' as {r', g', b'} and {r' + 1, g' + 1, b' + 1}; without it both start with 0x0B000000 (the other words
// stay). v0 = b' + 1, or 0x08CE0000 when `enable` is 0.
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): enable == 0 (the 0x0B000000 stores, v0 = 0x08CE0000).
GT_FUNCTION(0x08B5371Cu, func_08B5371C, Void, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    constexpr u32 kLow = 0x08CE0DA8u, kHigh = 0x08CE0DB8u;
    const u32 r = (a1 + 24u) << 24;
    const u32 g = (a2 + 24u) << 24;
    const u32 b = (a3 + 24u) << 24;
    if ((a0 & 255u) == 0u) {
        put(game, kLow, 0x0B000000u);
        put(game, kHigh, 0x0B000000u);
        return;
    }
    put(game, kHigh + 8u, b + 1u);
    put(game, kLow + 8u, b);
    put(game, kHigh + 4u, g + 1u);
    put(game, kLow, r + 1u);
    put(game, kLow + 4u, g);
    put(game, kHigh, r);
}

// swapped rows
GT_FUNCTION(0x08B5378Cu, func_08B5378C, Void, (Game &game, u32 a, u32 a1)) {
    func_08B531B4(game, a1, a);
}

GT_FUNCTION(0x08B5379Cu, func_08B5379C, Void, (Game &game, u32 a, u32 a1, u32 a2, u32 a3, u32 a4)) {
    func_08B53528(game, a1, a, a2, a3, a4);
}

GT_FUNCTION(0x08B537ACu, func_08B537AC, Void, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5)) {
    func_08B53258(game, a0, a1, a2, a3, a4, a5);
}

GT_FUNCTION(0x08B537B4u, func_08B537B4, Void, (Game &)) {
}

GT_FUNCTION(0x08B537BCu, func_08B537BC, Void, (Game &)) {
}

GT_FUNCTION(0x08B537C4u, func_08B537C4, Void, (Game &)) {
}

// func_08B537CC(a, b): func_08B5358C(b, a).
GT_FUNCTION(0x08B537CCu, func_08B537CC, Word, (Game &game, u32 a, u32 b, u32 a2, u32 a3, float f0)) {
    return func_08B5358C(game, b, a, a2, a3, f0);
}

GT_FUNCTION(0x08B537DCu, func_08B537DC, Void, (Game &)) {
}

GT_FUNCTION(0x08B537E4u, func_08B537E4, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08B537ECu, func_08B537EC, Void, (Game &)) {
}

GT_FUNCTION(0x08B537F4u, func_08B537F4, Void, (Game &)) {
}

GT_FUNCTION(0x08B537FCu, func_08B537FC, Word, (Game &, u32 first)) {
    return first;
}

GT_FUNCTION(0x08B53804u, func_08B53804, Word, (Game &, u32 first)) {
    return first;
}

GT_FUNCTION(0x08B5380Cu, func_08B5380C, Void, (Game &)) {
}

GT_FUNCTION(0x08B53814u, func_08B53814, Word, (Game &game, u32 initialise, u32 priority)) {
    if (initialise == 1u && priority == 0xFFFFu) return func_08B54F34(game, 0x08D695C8u);
    return 0xFFFFu;
}

// func_08B53844(x): records x at 0x08D695C4 and appends 0x2C000000 | bits(K - x) >> 8 and 0x2D000000 | bits(x) >> 8, K the float at 0x08CB618C.
GT_FUNCTION(0x08B53844u, func_08B53844, Void, (Game &game, float x)) {
    const float complement = float_at(game, 0x08CB618Cu) - x;
    const u32 second = 0x2C000000u | (std::bit_cast<u32>(complement) >> 8);
    const u32 first = 0x2D000000u | (std::bit_cast<u32>(x) >> 8);
    const u32 list = word(game, hot::kGuListPointer);
    put_float(game, 0x08D695C4u, x);
    put(game, list, second);
    put(game, list + 4u, first);
    put(game, hot::kGuListPointer, list + 8u);
}

// Writes a3's two coordinates per vertex and a colour into a new block of a1 vertices of the display list and appends
// its draw commands: a0 the primitive, a1 the matrix, a2 the vertex count, t0 optional source colours.
GT_FUNCTION(0x08B53EFCu, func_08B53EFC, Void, (Game &game, u32 primitive, u32 matrix, u32 count, u32 coordinates, u32 colours, float f0)) {
    if (count == 0u) return;
    const u32 state = 0x08D6CE00u;
    u32 vertices;
    if (colours != 0u) {
        const u32 top = word(game, state + 0x60u);
        vertices = top - (count << 4);
        const u32 depth = std::bit_cast<u32>(f0);
        put(game, state + 0x60u, vertices);
        vfpu::unary(game.ctx, 0u, 1u, 0u, 4u);
        vfpu::unary(game.ctx, 0u, 2u, 0u, 4u);
        vfpu::load_scalar(game.rt, game.ctx, 1u, matrix);
        vfpu::move_to(game.ctx, depth, 96u);
        vfpu::load_scalar(game.rt, game.ctx, 33u, matrix + 0xCu);
        vfpu::load_scalar(game.rt, game.ctx, 65u, matrix + 0x18u);
        vfpu::unary(game.ctx, 0u, 4u, 0u, 4u);
        vfpu::vector_init(game.ctx, 69u, 1u, true);
        vfpu::load_half(game.ctx, 4u, 0x5BF8u);
        vfpu::load_scalar(game.rt, game.ctx, 2u, matrix + 4u);
        vfpu::load_half(game.ctx, 36u, 0x5BF8u);
        vfpu::load_scalar(game.rt, game.ctx, 34u, matrix + 0x10u);
        vfpu::load_half(game.ctx, 68u, 0x5BF8u);
        vfpu::load_scalar(game.rt, game.ctx, 66u, matrix + 0x1Cu);
        vfpu::binary(game.ctx, vfpu::Binary::Mul, 100u, 100u, 4u, 1u);
        vfpu::unary(game.ctx, 0u, 6u, 1u, 4u);
        vfpu::vector_init(game.ctx, 99u, 1u, false);
        if (static_cast<s32>(count) > 0) {
            u32 out = vertices;
            u32 done = 0u;
            do {
                vfpu::load_quad(game.rt, game.ctx, 0u, colours);
                vfpu::unary(game.ctx, 0u, 1u, 5u, 4u);
                vfpu::load_scalar(game.rt, game.ctx, 1u, coordinates);
                vfpu::unary(game.ctx, 4u, 0u, 0u, 4u);
                vfpu::load_scalar(game.rt, game.ctx, 33u, coordinates + 4u);
                ++done;
                vfpu::binary(game.ctx, vfpu::Binary::Mul, 0u, 0u, 4u, 4u);
                vfpu::unary(game.ctx, 0u, 5u, 1u, 4u);
                colours += 0x10u;
                coordinates += 8u;
                vfpu::float_to_int(game.ctx, 16u, 0u, 0u, 23u, 4u);
                vfpu::pack_ints(game.ctx, 0u, 3u, 0u, 4u);
                vfpu::dot(game.ctx, 35u, 6u, 5u, 3u);
                vfpu::dot(game.ctx, 67u, 2u, 5u, 3u);
                vfpu::store_quad_left(game.rt, game.ctx, 3u, out + 0xCu);
                vfpu::store_quad_right(game.rt, game.ctx, 3u, out);
                out += 0x10u;
            } while (count != done);
        }
    } else {
        const u32 top = word(game, state + 0x60u);
        vertices = top - (count << 4);
        put(game, state + 0x60u, vertices);
        vfpu::unary(game.ctx, 0u, 1u, 0u, 4u);
        vfpu::load_scalar(game.rt, game.ctx, 2u, state + 0x2C4u);
        vfpu::load_scalar(game.rt, game.ctx, 0u, matrix);
        vfpu::load_scalar(game.rt, game.ctx, 32u, matrix + 0xCu);
        vfpu::load_scalar(game.rt, game.ctx, 64u, matrix + 0x18u);
        vfpu::vector_init(game.ctx, 98u, 1u, false);
        vfpu::load_scalar(game.rt, game.ctx, 1u, matrix + 4u);
        vfpu::vector_init(game.ctx, 67u, 1u, true);
        vfpu::load_scalar(game.rt, game.ctx, 33u, matrix + 0x10u);
        vfpu::load_scalar(game.rt, game.ctx, 65u, matrix + 0x1Cu);
        vfpu::unary(game.ctx, 0u, 4u, 0u, 4u);
        if (static_cast<s32>(count) > 0) {
            u32 out = vertices;
            u32 done = 0u;
            do {
                vfpu::unary(game.ctx, 0u, 0u, 3u, 4u);
                vfpu::load_scalar(game.rt, game.ctx, 0u, coordinates);
                vfpu::load_scalar(game.rt, game.ctx, 32u, coordinates + 4u);
                ++done;
                coordinates += 8u;
                vfpu::unary(game.ctx, 0u, 3u, 0u, 4u);
                vfpu::dot(game.ctx, 34u, 4u, 3u, 3u);
                vfpu::dot(game.ctx, 66u, 1u, 3u, 3u);
                vfpu::store_quad_left(game.rt, game.ctx, 2u, out + 0xCu);
                vfpu::store_quad_right(game.rt, game.ctx, 2u, out);
                out += 0x10u;
            } while (count != done);
        }
    }
    const u32 list = word(game, state + 0x5Cu);
    const u32 base = 0x10000000u | ((vertices >> 24) << 16);
    const u32 draw = 0x04000000u | ((primitive & 7u) << 16) | (count & 0xFFFFu);
    const u32 address = 0x01000000u | (vertices & 0x00FFFFFFu);
    const u32 format = 0x1200019Cu;
    put(game, list, base);
    put(game, list + 4u, address);
    put(game, list + 8u, format);
    put(game, list + 0xCu, draw);
    put(game, state + 0x5Cu, list + 0x10u);
}

} // namespace gt::game
