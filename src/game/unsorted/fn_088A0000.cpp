// Functions from 088A0000 on, in address order.
#include "gt/functions/088A.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/0894.hpp"
#include "gt/functions/0895.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/game/typed.hpp"

#include <bit>
#include <cmath>

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x088A0088u, func_088A0088, Float, (Game &game, u32 self)) {
    const u32 left = word(game, self + 0x8u);
    const u32 right = word(game, self + 0xCu);
    const float rightWeight = float_at(game, self + 0x14u);
    const float leftValue = float_at(game, left + 0x78u);
    const float rightValue = float_at(game, right + 0x78u);
    const float leftWeight = float_at(game, self + 0x10u);
    const float rightTerm = hot::psp_mul(rightWeight, rightValue);
    const float leftTerm = hot::psp_mul(leftWeight, leftValue);
    return leftTerm + rightTerm;
}

// Bit field of a word in the object at a0+0xC.
GT_FUNCTION(0x088A00B0u, func_088A00B0, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0xCu);
    const u32 flags = word(game, object + 0xAB8u);
    return (flags >> 25u) & 0x1u;
}

// Low 10 bits of a word in the object at a0+0xC.
GT_FUNCTION(0x088A00C0u, func_088A00C0, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0xCu);
    return word(game, object + 0xAB8u) & 0x3FFu;
}

// func_0889FF48 with other constants:
GT_FUNCTION(0x088A00D0u, func_088A00D0, Float, (Game &game, u32 self, u32 a1)) {
    const u32 offset = a1 << 2;
    const u32 first = word(game, self + 0x8u) + offset;
    const u32 second = word(game, self + 0xCu) + offset;
    const float a = float_at(game, first + 0xC8u);
    const float second_weight = float_at(game, self + 0x14u);
    const float b = float_at(game, second + 0xC8u);
    const float first_weight = float_at(game, self + 0x10u);
    const float weighted = hot::psp_mul(second_weight, b);
    return hot::psp_mul(first_weight, a) + weighted;
}

// Bit field of a word in the object at a0+0x8.
GT_FUNCTION(0x088A0104u, func_088A0104, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0x8u);
    const u32 flags = word(game, object + 0xABCu);
    return (flags >> 6u) & 0x7u;
}

GT_FUNCTION(0x088A0114u, func_088A0114, Float, (Game &game, u32 self, u32 a1)) {
    const u32 offset = a1 << 2;
    const u32 first = word(game, self + 0x8u) + offset;
    const u32 second = word(game, self + 0xCu) + offset;
    const float a = float_at(game, first + 0x4E8u);
    const float second_weight = float_at(game, self + 0x14u);
    const float b = float_at(game, second + 0x4E8u);
    const float first_weight = float_at(game, self + 0x10u);
    const float weighted = hot::psp_mul(second_weight, b);
    return hot::psp_mul(first_weight, a) + weighted;
}

GT_FUNCTION(0x088A0148u, func_088A0148, Void, (Game &game, u32 self, u32 out, u32 a2_given)) {
    // Blends the three floats of one of four key frames from two tracks with the weights at +0x10/+0x14.
    const u32 slot = static_cast<u32>(static_cast<s32>(a2_given) % 4);
    const u32 offset = (slot << 4) + 0x130u;
    const u32 track_a = word(game, self + 8u) + offset;
    const u32 track_b = word(game, self + 0xCu) + offset;
    const float weight_a = float_at(game, self + 0x10u);
    const float weight_b = float_at(game, self + 0x14u);
    const float a0 = float_at(game, track_a + 8u);
    const float b0 = float_at(game, track_b + 8u);
    const float x = hot::psp_mul(a0, weight_a) + hot::psp_mul(b0, weight_b);
    const float a1 = float_at(game, track_a + 0xCu);
    const float b1 = float_at(game, track_b + 0xCu);
    const float a2 = float_at(game, track_a + 0x10u);
    const float b2 = float_at(game, track_b + 0x10u);
    put_float(game, out, x);
    const float y_weight_a = float_at(game, self + 0x10u);
    const float y_weight_b = float_at(game, self + 0x14u);
    put_float(game, out + 4u, hot::psp_mul(a1, y_weight_a) + hot::psp_mul(b1, y_weight_b));
    const float z_weight_b = float_at(game, self + 0x14u);
    const float z_weight_a = float_at(game, self + 0x10u);
    const float z_b = hot::psp_mul(b2, z_weight_b);
    put_float(game, out + 8u, hot::psp_mul(a2, z_weight_a) + z_b);
}

// Bit field of a word in the object at a0+0x8.
GT_FUNCTION(0x088A01E0u, func_088A01E0, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0x8u);
    const u32 flags = word(game, object + 0xABCu);
    return (flags >> 9u) & 0xfu;
}

// Copies the six words of record a2 (24 bytes each) to a1.
GT_FUNCTION(0x088A01F0u, func_088A01F0, Void, (Game &game, u32 self, u32 out, u32 index)) {
    const u32 record = (index << 5) - (index << 3) + word(game, self + 0x8u);
    const u32 last = word(game, record + 0xECu);
    const u32 a = word(game, record + 0xD8u);
    const u32 b = word(game, record + 0xDCu);
    const u32 c = word(game, record + 0xE0u);
    const u32 d = word(game, record + 0xE4u);
    const u32 e = word(game, record + 0xE8u);
    put(game, out + 0x14u, last);
    put(game, out + 0x0u, a);
    put(game, out + 0x4u, b);
    put(game, out + 0x8u, c);
    put(game, out + 0xCu, d);
    put(game, out + 0x10u, e);
}

// Bit field of a word in the object at a0+0xC.
GT_FUNCTION(0x088A0238u, func_088A0238, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0xCu);
    const u32 flags = word(game, object + 0xAB8u);
    return (flags >> 10u) & 0xfu;
}

// Bit field of a word in the object at a0+0xC.
GT_FUNCTION(0x088A0248u, func_088A0248, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0xCu);
    const u32 flags = word(game, object + 0xAB8u);
    return (flags >> 14u) & 0x7fu;
}

// Bit field of a word in the object at a0+0xC.
GT_FUNCTION(0x088A0274u, func_088A0274, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0xCu);
    const u32 flags = word(game, object + 0xAB8u);
    return (flags >> 26u) & 0x1u;
}

// Bit field of a word in the object at a0+0xC.
GT_FUNCTION(0x088A0284u, func_088A0284, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0xCu);
    const u32 flags = word(game, object + 0xAB8u);
    return (flags >> 27u) & 0x1u;
}

// Bit field of a word in the object at a0+0xC.
GT_FUNCTION(0x088A0294u, func_088A0294, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0xCu);
    const u32 flags = word(game, object + 0xAB8u);
    return (flags >> 28u) & 0x1u;
}

// Bit field of a word in the object at a0+0xC.
GT_FUNCTION(0x088A02A4u, func_088A02A4, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0xCu);
    const u32 flags = word(game, object + 0xAB8u);
    return (flags >> 29u) & 0x1u;
}

// Bit field of a word in the object at a0+0xC.
GT_FUNCTION(0x088A02B4u, func_088A02B4, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0xCu);
    const u32 flags = word(game, object + 0xAB8u);
    return (flags >> 30u) & 0x1u;
}

// Top bit of a word in the object at a0+0xC.
GT_FUNCTION(0x088A02C4u, func_088A02C4, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0xCu);
    return word(game, object + 0xAB8u) >> 31u;
}

// func_088A00C0 with other constants:
GT_FUNCTION(0x088A02D4u, func_088A02D4, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0xCu);
    return word(game, object + 0xABCu) & 0x1u;
}

// Bit field of a word in the object at a0+0xC.
GT_FUNCTION(0x088A02E4u, func_088A02E4, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0xCu);
    const u32 flags = word(game, object + 0xABCu);
    return (flags >> 1u) & 0x1u;
}

GT_FUNCTION(0x088A02F4u, func_088A02F4, Float, (Game &game, u32 self)) {
    const u32 left = word(game, self + 0x8u);
    const u32 right = word(game, self + 0xCu);
    const float rightWeight = float_at(game, self + 0x14u);
    const float leftValue = float_at(game, left + 0x7Cu);
    const float rightValue = float_at(game, right + 0x7Cu);
    const float leftWeight = float_at(game, self + 0x10u);
    const float rightTerm = hot::psp_mul(rightWeight, rightValue);
    const float leftTerm = hot::psp_mul(leftWeight, leftValue);
    return leftTerm + rightTerm;
}

GT_FUNCTION(0x088A031Cu, func_088A031C, Float, (Game &game, u32 self)) {
    const u32 left = word(game, self + 0x8u);
    const u32 right = word(game, self + 0xCu);
    const float rightWeight = float_at(game, self + 0x14u);
    const float leftValue = float_at(game, left + 0x80u);
    const float rightValue = float_at(game, right + 0x80u);
    const float leftWeight = float_at(game, self + 0x10u);
    const float rightTerm = hot::psp_mul(rightWeight, rightValue);
    const float leftTerm = hot::psp_mul(leftWeight, leftValue);
    return leftTerm + rightTerm;
}

GT_FUNCTION(0x088A0344u, func_088A0344, Float, (Game &game, u32 self)) {
    const u32 left = word(game, self + 0x8u);
    const u32 right = word(game, self + 0xCu);
    const float rightWeight = float_at(game, self + 0x14u);
    const float leftValue = float_at(game, left + 0x84u);
    const float rightValue = float_at(game, right + 0x84u);
    const float leftWeight = float_at(game, self + 0x10u);
    const float rightTerm = hot::psp_mul(rightWeight, rightValue);
    const float leftTerm = hot::psp_mul(leftWeight, leftValue);
    return leftTerm + rightTerm;
}

GT_FUNCTION(0x088A036Cu, func_088A036C, Float, (Game &game, u32 self)) {
    const u32 left = word(game, self + 0x8u);
    const u32 right = word(game, self + 0xCu);
    const float rightWeight = float_at(game, self + 0x14u);
    const float leftValue = float_at(game, left + 0x88u);
    const float rightValue = float_at(game, right + 0x88u);
    const float leftWeight = float_at(game, self + 0x10u);
    const float rightTerm = hot::psp_mul(rightWeight, rightValue);
    const float leftTerm = hot::psp_mul(leftWeight, leftValue);
    return leftTerm + rightTerm;
}

// Low 6 bits of a halfword in the object at a0+0xC.
GT_FUNCTION(0x088A0394u, func_088A0394, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0xCu);
    const u32 flags = u16_at(game, object + 0xABEu);
    return flags & 0x3Fu;
}

GT_FUNCTION(0x088A03A4u, func_088A03A4, Float, (Game &game, u32 self)) {
    return float_at(game, word(game, self + 8u) + static_cast<std::uint32_t>(140));
}

// func_0889FD38 with other constants:
GT_FUNCTION(0x088A03B0u, func_088A03B0, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0x8u);
    const u32 flags = word(game, object + 0xABCu);
    return (flags >> 2u) & 0x1u;
}

// Field 0xAC0u of the object at +0x8.
GT_FUNCTION(0x088A03C0u, func_088A03C0, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0x8u);
    return static_cast<u32>(s8_at(game, object + 0xAC0u));
}

GT_FUNCTION(0x088A03CCu, func_088A03CC, Word, (Game &game, u32 self)) {
    return word(game, self + 8u) + static_cast<std::uint32_t>(2757);
}

// A signed 24-bit value: the word without its low byte.
GT_FUNCTION(0x088A03D8u, func_088A03D8, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0x8u);
    const s32 value = static_cast<s32>(word(game, object + 0xAC0u));
    return static_cast<u32>(value >> 8);
}

// Field 0xAC4u of the object at +0x8.
GT_FUNCTION(0x088A03E8u, func_088A03E8, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0x8u);
    return static_cast<u32>(s8_at(game, object + 0xAC4u));
}

// Copies a byte of the object at a0+0xC to *a1; v0 is left with the object.
GT_FUNCTION(0x088A03F4u, func_088A03F4, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 object = word(game, a0 + 0xCu);
    const u8 value = u8_at(game, object + 0xA78u);
    put8(game, a1, value);
    return object;
}

// Copies the 0x3C bytes at +0xA78 of the object at +0xC to a1.
GT_FUNCTION(0x088A0404u, func_088A0404, Word, (Game &game, u32 a0, u32 destination)) {
    const u32 object = word(game, a0 + 0xCu);
    u32 source = object + 0xA78u;
    const u32 end = object + 0xAA8u;
    for (; source != end; source += 0x10u, destination += 0x10u) {
        const u32 first = word(game, source);
        const u32 second = word(game, source + 4u);
        const u32 third = word(game, source + 8u);
        const u32 fourth = word(game, source + 0xCu);
        put(game, destination, first);
        put(game, destination + 4u, second);
        put(game, destination + 8u, third);
        put(game, destination + 0xCu, fourth);
    }
    const u32 last = word(game, source + 8u);
    const u32 head = word(game, source);
    const u32 next = word(game, source + 4u);
    put(game, destination + 8u, last);
    put(game, destination, head);
    put(game, destination + 4u, next);
    return last;
}

// func_088A05D4(o, out): out = func_08B4FC34(o's words +8 and +12, the float +20) as four floats.
GT_FUNCTION(0x088A05D4u, func_088A05D4, Void, (Game &game, u32 o, u32 out)) {
    Frame frame(game, 0x20u);
    (void)func_08B4FC34(game, frame.at(0u), word(game, o + 8u), word(game, o + 12u), float_at(game, o + 20u));
    put(game, out + 4u, word(game, frame.at(4u)));
    put(game, out, word(game, frame.at(0u)));
    put(game, out + 12u, word(game, frame.at(12u)));
    put(game, out + 8u, word(game, frame.at(8u)));
}

// func_088A0628(self, a1): p = self[8], q = self[0xC] (two records with a four-float vector at +0x34), r = self[0x10], s = self[0x14] (floats). The vector sp[0x10..0x1C] = p's, rotated by func_08B4A6A0(sp + 0x10; f12 = r); sp[0..0xC] = q's, rotated by func_08B4A6A0(sp; f12 = s); sp[0x20..0x2C] = a copy of sp[0x10..0x1C];
// func_08B4A890(sp + 0x20, sp + 0x20, sp); sp[0x30] = a1 and func_08BADAA8(sp + 0x30, sp + 0x20) leave in sp[0x30] a pointer to four floats: v0 = 0 when all four are 0.0f, else 1.
// Branches the compared cases do not take (checked against the asm by hand, branch targets and delay slots included): see the PR.
GT_FUNCTION(0x088A0628u, func_088A0628, Word, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x60u);
    const u32 p = word(game, self + 8u);
    put(game, frame.at(0x30u), a1);
    const u32 q = word(game, self + 0xCu);
    const float r = float_at(game, self + 0x10u);
    const float s = float_at(game, self + 0x14u);
    for (u32 i = 0u; i != 4u; ++i) put(game, frame.at(0x10u + 4u * i), word(game, p + 0x34u + 4u * i));
    func_08B4A6A0(game, frame.at(0x10u), r);
    for (u32 i = 0u; i != 4u; ++i) put(game, frame.at(4u * i), word(game, q + 0x34u + 4u * i));
    func_08B4A6A0(game, frame.at(0u), s);
    for (u32 i = 0u; i != 4u; ++i) put(game, frame.at(0x20u + 4u * i), word(game, frame.at(0x10u + 4u * i)));
    func_08B4A890(game, frame.at(0x20u), frame.at(0x20u), frame.at(0u));
    func_08BADAA8(game, frame.at(0x30u), frame.at(0x20u));
    const u32 values = word(game, frame.at(0x30u));
    bool any = false;
    for (u32 i = 0u; i != 4u; ++i) any = any || float_at(game, values + 4u * i) != 0.0f;
    return any ? 1u : 0u;
}

// func_088A09DC(self = a0, first = a1, second = a2, t = f12): constructor. The two pointers default to each other
// (movz), 1 - t and t go to +0x10 / +0x14, four 0x1C-byte rows at +0x18 with vtable 0x08CC2C68 and four 0x14-byte
// rows at +0x88 with vtable 0x08CC3630. Four rounds then fill each row pair from func_088A8B14 (a0 = frame +0x14,
// the row's two sources at + (0x170 + i * 0xB8) + 8, f12 = t). v0 = 4.
GT_FUNCTION(0x088A09DCu, func_088A09DC, Word, (Game &game, u32 self, u32 first_arg, u32 second_arg, float t)) {
    Frame frame(game, 0x70u);
    const u32 sp = frame.at(0u);

    const float one_minus_t = 1.0f - t;
    const float f20 = t;
    const u32 first = (first_arg == 0u) ? second_arg : first_arg;
    const u32 second = (second_arg == 0u) ? first_arg : second_arg;

    put(game, self, 0x08CC2590u);
    put(game, self + 0x04u, 0x08CC26B4u);
    put(game, self + 0x0Cu, second);
    put(game, self + 0x08u, first);
    put_float(game, self + 0x10u, one_minus_t);
    put_float(game, self + 0x14u, t);

    u32 row = self + 0x18u;
    for (u32 i = 0; i != 4u; ++i, row += 0x1Cu) {
        put(game, row, 0x08CC2C68u);
        put(game, row + 0x14u, 0x08CC4110u);
        put(game, row + 0x18u, 0u);
    }
    u32 small = self + 0x88u;
    for (u32 i = 0; i != 4u; ++i, small += 0x14u) put(game, small, 0x08CC3630u);

    u32 source_offset = 0x170u;
    u32 aux_offset = 0x450u;
    u32 row2 = self + 0x18u;
    u32 small2 = self + 0x88u;
    for (u32 i = 0; i != 4u; ++i) {
        const u32 source1 = word(game, self + 0x08u) + source_offset + 8u;
        const u32 source2 = word(game, self + 0x0Cu) + source_offset + 8u;
        func_088A8B14(game, sp + 0x14u, source1, source2, f20);

        put(game, row2 + 0x04u, word(game, sp + 0x18u));
        put_float(game, row2 + 0x0Cu, float_at(game, sp + 0x20u));
        put(game, row2 + 0x08u, word(game, sp + 0x1Cu));
        put_float(game, row2 + 0x10u, float_at(game, sp + 0x24u));
        put(game, row2 + 0x18u, word(game, sp + 0x2Cu));
        row2 += 0x1Cu;

        const u32 cand1 = word(game, self + 0x08u) + aux_offset + 8u;
        const u32 cand2 = word(game, self + 0x0Cu) + aux_offset + 8u;
        const u32 chosen1 = (cand1 == 0u) ? cand2 : cand1;  // movz
        const u32 chosen2 = (cand2 != 0u) ? cand2 : cand1;  // movn
        put(game, small2 + 0x04u, chosen1);
        put(game, small2 + 0x08u, chosen2);
        put_float(game, small2 + 0x0Cu, one_minus_t);
        put_float(game, small2 + 0x10u, f20);
        small2 += 0x14u;

        put(game, sp + 0x28u, 0x08CC2760u);
        put(game, sp + 0x00u, 0x08CC2790u);
        put(game, sp + 0x04u, chosen1);
        put(game, sp + 0x08u, chosen2);
        put_float(game, sp + 0x0Cu, one_minus_t);
        put_float(game, sp + 0x10u, f20);
        put(game, sp + 0x14u, 0x08CBF428u);

        source_offset += 0xB8u;
        aux_offset += 0x24u;
    }
    return 4u;
}

GT_FUNCTION(0x088A0FD4u, func_088A0FD4, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CC27C0u);
    return 0x08CC27C0u;
}

GT_FUNCTION(0x088A0FE4u, func_088A0FE4, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CC27C0u);
    return 0x08CC27C0u;
}

GT_FUNCTION(0x088A0FF4u, func_088A0FF4, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC27C0u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x088A1128u, func_088A1128, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CC27D0u);
    return func_08B08340(game, self);
}

GT_FUNCTION(0x088A1138u, func_088A1138, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CC27D0u);
    return func_08B08340(game, self);
}

GT_FUNCTION(0x088A1148u, func_088A1148, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC27D0u);
    {
        Frame frame(game, 0x10u);
        func_08B08340(game, self);
    }
    func_08B64654(game, self);
}

// Clears the array of +0x14 words at +0x20.
GT_FUNCTION(0x088A12C8u, func_088A12C8, Word, (Game &game, u32 self)) {
    u32 result = word(game, self + 0x14u);
    if (static_cast<s32>(result) > 0) {
        s32 index = 0;
        do {
            const u32 array = word(game, self + 0x20u);
            put(game, array + static_cast<u32>(index) * 4u, 0u);
            ++index;
        } while (index < static_cast<s32>(word(game, self + 0x14u)));
        result = 0u;
    }
    return result;
}

GT_FUNCTION(0x088A1300u, func_088A1300, Word, (Game &)) {
    return 64u;
}

// Calls the same method on every element of the array at +8.
GT_FUNCTION(0x088A1324u, func_088A1324, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const s32 count = static_cast<s32>(word(game, self + 0x14u));
    if (count <= 0) return static_cast<u32>(count);
    s32 index = 0;
    u32 offset = 0u;
    bool more = true;
    while (more) {
        const u32 array = word(game, self + 8u);
        ++index;
        func_088A3F90(game, array + offset);
        more = index < static_cast<s32>(word(game, self + 0x14u));
        offset += 0x430u;
    }
    return 0u;
}

// func_088A1384(this, x): func_088A3F98(entry i, x) for each 1072-byte entry of the array +0x8 (count +0x14).
GT_FUNCTION(0x088A1384u, func_088A1384, Void, (Game &game, u32 self, u32 x)) {
    if (static_cast<s32>(word(game, self + 20u)) <= 0) return;
    Frame frame(game, 0x20u);
    s32 i = 0;
    do {
        (void)func_088A3F98(game, word(game, self + 8u) + 1072u * static_cast<u32>(i), x);
        ++i;
    } while (i < static_cast<s32>(word(game, self + 20u)));
}

GT_FUNCTION(0x088A1408u, func_088A1408, Void, (Game &game, u32 self, u32 second, u32 first)) {
    put(game, self + 40u, first);
    put(game, self + 36u, second);
}

GT_FUNCTION(0x088A1414u, func_088A1414, Void, (Game &game, u32 self, u32 second, u32 first)) {
    put(game, self + 48u, first);
    put(game, self + 44u, second);
}

// The byte at +0x20 of the object at +0x50, or 0 without one.
GT_FUNCTION(0x088A1420u, func_088A1420, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0x50u);
    return object != 0u ? u8_at(game, object + 0x20u) : 0u;
}

// func_088852C4 with other constants:
GT_FUNCTION(0x088A1438u, func_088A1438, Void, (Game &game, u32 first, u32 second)) {
    (void)first;
    (void)second;
    func_0894D038(game, word(game, first + 0x54u), second & 0xFFu);
}

GT_FUNCTION(0x088A152Cu, func_088A152C, Void, (Game &game, u32 self, u32 second, u32 first)) {
    put(game, self + 56u, first);
    put(game, self + 52u, second);
}

GT_FUNCTION(0x088A155Cu, func_088A155C, Word, (Game &game, u32 owner, u32 limit, u32 out)) {
    Frame frame(game, 0x10u);
    const u32 target = word(game, owner + 0x54u);
    if (target == 0u || !(static_cast<s32>(limit) < static_cast<s32>(word(game, owner + 0x14u)))) {
        return 0u;
    }
    return func_089591A0(game, target, limit, out, out + 4u, out + 8u, out + 0xCu, out + 0x10u, out + 0x14u);
}

GT_FUNCTION(0x088A15B0u, func_088A15B0, Word, (Game &game, u32 self, u32 index, u32 record)) {
    Frame frame(game, 0x10u);
    const u32 sampler = word(game, self + 0x54u);
    if (sampler == 0u || !(static_cast<s32>(index) < static_cast<s32>(word(game, self + 0x14u)))) return 0u;
    const float answer = func_08959344(game);
    put_float(game, record + 0x34u, answer);
    func_0895935C(game);
    return func_089592BC(game, word(game, self + 0x54u), index, record + 0x38u, record + 0x3Cu, record + 0x40u);
}

// Address of the a1-th used entry (index map of 16-bit slots), or 0.
GT_FUNCTION(0x088A164Cu, func_088A164C, Word, (Game &game, u32 self, u32 skip)) {
    const s32 count = static_cast<s32>(word(game, self + 0x14u));
    if (count > 0) {
        u32 map = word(game, self + 0x10u);
        for (s32 i = 0; i != count; ++i, map += 2u) {
            const s32 slot = s16_at(game, map);
            if (slot == -1) continue;
            if (skip == 0u) {
                return word(game, self + 8u) + static_cast<u32>(slot) * 0x430u;
            }
            --skip;
        }
    }
    return 0u;
}

// Clears two words of the object at +0x54 and goes on in 0894D6C0 with it.
GT_FUNCTION(0x088A16A8u, func_088A16A8, Void, (Game &game, u32 self)) {
    const u32 first = word(game, self + 0x54u);
    put(game, first + 0x18u, 0u);
    const u32 second = word(game, self + 0x54u);
    put(game, second + 0x14u, 0u);
    func_0894D6C0(game);
}

GT_FUNCTION(0x088A16C0u, func_088A16C0, Void, (Game &game, u32 self, u32 index, float step)) {
    // Asks entry `index` of the table whether it is active; if so forwards the time step to its target.
    u32 target = 0u;
    {
        Frame frame(game, 0x20u);
        const u32 slot = static_cast<u32>(static_cast<s16>(u16_at(game, word(game, self + 0x10u) + (index << 1))));
        const u32 entry = word(game, self + 8u) + ((((slot << 6) + (slot << 2)) - slot) << 4);
        if (call_pointer(game, word(game, word(game, entry) + 0x7Cu), {entry, slot}).v0 == 0u) return;
        target = func_0894CFF8(game, word(game, self + 0x54u), index);
    }
    func_08940610(game, target, step);
}

GT_FUNCTION(0x088A1760u, func_088A1760, Void, (Game &)) {
}

GT_FUNCTION(0x088A1768u, func_088A1768, Void, (Game &)) {
}

GT_FUNCTION(0x088A1770u, func_088A1770, Void, (Game &)) {
}

// Passes the record (1072 bytes) named by entry a1 of the halfword table to 088A3978.
GT_FUNCTION(0x088A1778u, func_088A1778, Word, (Game &game, u32 self, u32 a1)) {
    const u32 table = word(game, self + 0x10u);
    const u32 records = word(game, self + 0x8u);
    const u32 at = (a1 << 1) + table;
    const u32 index = static_cast<u32>(s16_at(game, at));
    return func_088A3978(game, records + index * 1072u);
}

GT_FUNCTION(0x088A17A8u, func_088A17A8, Void, (Game &game, u32 self, u32 index)) {
    // For an active entry `index` of the table: notifies the listener, then releases the entry.
    u32 entry = 0u;
    {
        Frame frame(game, 0x10u);
        const u32 table = word(game, self + 0x10u);
        const u32 base = word(game, self + 8u);
        const u32 slot = static_cast<u32>(static_cast<s16>(u16_at(game, table + (index << 1))));
        entry = base + ((((slot << 6) + (slot << 2)) - slot) << 4);
        if (call_pointer(game, word(game, word(game, entry) + 0x7Cu), {entry, base}).v0 == 0u) return;
        if (func_088A3844(game, entry) == 0u) return;
        func_088AF2F8(game, word(game, self + 0x50u), index);
    }
    func_088A3718(game, entry);
}

GT_FUNCTION(0x088A194Cu, func_088A194C, Word, (Game &game, u32 self)) {
    return func_0894DD9C(game, word(game, self + 0x00000054u));
}

GT_FUNCTION(0x088A1954u, func_088A1954, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    return (func_0894D6C8(game) + 15u) & ~15u;
}

GT_FUNCTION(0x088A1978u, func_088A1978, Word, (Game &)) {
    return 16u;
}

// func_088A1980(_, buffer) -> buffer + n: the n = func_088A1978() bytes of buffer = 0xFE.
GT_FUNCTION(0x088A1980u, func_088A1980, Word, (Game &game, u32, u32 buffer)) {
    Frame frame(game, 0x10u);
    const u32 n = func_088A1978(game);
    for (u32 k = 0u; static_cast<s32>(k) < static_cast<s32>(n); ++k) put8(game, buffer + k, 0xFEu);
    return buffer + n;
}

// func_088A19CC(a0, base) -> base + func_088A1978(a0, base).
GT_FUNCTION(0x088A19CCu, func_088A19CC, Void, (Game &game, u32, u32 base)) {
    Frame frame(game, 0x10u);
    (void)(base + func_088A1978(game));
}

// func_088A3DB8 with other constants:
GT_FUNCTION(0x088A19F4u, func_088A19F4, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0x3Cu);
    return object == 0u ? 0u : word(game, object + 0x8u);
}

// func_088A1A0C(this, g): func_08955490(func_0894CFF8(the object at +0x54), g).
GT_FUNCTION(0x088A1A0Cu, func_088A1A0C, Void, (Game &game, u32 a0, u32 a1, float rate)) {
    u32 target;
    {
        Frame frame(game, 0x20u);
        target = func_0894CFF8(game, word(game, a0 + 0x54u), a1);
    }
    func_08955490(game, target, rate);
}

// func_088A1AF4(this, i): with the slot index (half i of the table +0x10) not -1: the 1072-byte record of the array +0x8 gets its virtual +0x7C; when that is
// non-zero this's virtual +0x28(i) runs; then the record's virtual +0xE0 takes func_0894CFF8(the object +0x54, i) after func_0894D1EC / func_0894D24C, and
// +0x26C = this +0x48.
GT_FUNCTION(0x088A1AF4u, func_088A1AF4, Void, (Game &game, u32 self, u32 index)) {
    const auto slot = static_cast<s32>(static_cast<s16>(u16_at(game, word(game, self + 16u) + 2u * index)));
    if (slot == -1) return;
    Frame frame(game, 0x10u);
    const u32 record = word(game, self + 8u) + static_cast<u32>(slot) * 1072u;
    if (call_pointer(game, word(game, word(game, record) + 124u), {record}).v0 != 0u) (void)call_address(game, word(game, word(game, self) + 40u), {self, index});
    (void)func_0894D1EC(game, word(game, self + 84u), index);
    (void)func_0894D24C(game, word(game, self + 84u), index);
    const u32 value = func_0894CFF8(game, word(game, self + 84u), index);
    (void)call_address(game, word(game, word(game, record) + 224u), {record, value});
    put(game, record + 620u, word(game, self + 72u));
}

// Stores the byte a1 at +0x20 of the object at +0x50, if there is one.
GT_FUNCTION(0x088A205Cu, func_088A205C, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 object = word(game, a0 + 0x50u);
    if (object != 0u) put8(game, object + 0x20u, static_cast<u8>(a1 & 0xFFu));
    return object;
}

// 0x088A2198 (a0 = object, a1 = count, a2 = owner): 0x08B083E4(a0, a1, a2); this->vtable = 0x08CC27D0; +0x3C = owner; +0x38 =
// count; for each i < count: word(word(this + 0x3C) + 0x7C * i + 4) = this. v0 = the last element, or the vtable if count <= 0.
GT_FUNCTION(0x088A2198u, func_088A2198, Word, (Game &game, u32 self, u32 count, u32 owner)) {
    u32 last = 0x08CC27D0u;
    {
        Frame frame(game, 0x10u);
        func_08B083E4(game, self);
        put(game, self, 0x08CC27D0u);
        put(game, self + 0x3Cu, owner);
        put(game, self + 0x38u, count);
        if (static_cast<s32>(count) > 0) {
            for (u32 i = 0u; i != count; ++i) {
                const u32 element = word(game, self + 0x3Cu) + i * 0x7Cu;
                put(game, element + 4u, self);
                last = element;
            }
        }
    }
    return last;
}

// func_088A220C(this, _, n) -> n + func_088A1954(), after func_0894DB6C(the member +0x54, ...).
GT_FUNCTION(0x088A220Cu, func_088A220C, Word, (Game &game, u32 a0, u32 a1, u32 n)) {
    Frame frame(game, 0x10u);
    (void)func_0894DB6C(game, word(game, a0 + 84u), a1, n);
    return n + func_088A1954(game);
}

// func_088A2240(this, a1, base) -> base + func_088A1954() after func_0894D6D0(this->+0x54).
GT_FUNCTION(0x088A2240u, func_088A2240, Void, (Game &game, u32 a0, u32 a1, u32 base)) {
    Frame frame(game, 0x10u);
    func_0894D6D0(game, word(game, a0 + 0x54u), a1, base);
    (void)(base + func_088A1954(game));
}

// func_088A2364(self, index): unlinks the free node `index` of the table at self->+0xC (a signed byte link per node); when
// the node it pointed at is a real one, that node is marked -1 and func_088A2274 hands its 124-byte record (table
// self->+4) back. Then `index` itself is marked and its record handed back — a tail jump to func_088A2274.
GT_FUNCTION(0x088A2364u, func_088A2364, Word, (Game &game, u32 self, u32 index)) {
    Frame frame(game, 0x10u);
    u32 links = word(game, self + 0xCu);
    const u32 next = static_cast<u32>(static_cast<s32>(static_cast<s8>(u8_at(game, links + index))));
    if (next != 0xFFFFFFFFu) {
        put8(game, links + next, 0xFFFFFFFFu);
        func_088A2274(game, word(game, self + 4u) + next * 124u);
        links = word(game, self + 0xCu);
    }
    put8(game, links + index, 0xFFFFFFFFu);
    frame.close();
    return func_088A2274(game, word(game, self + 4u) + index * 124u);
}

GT_FUNCTION(0x088A2544u, func_088A2544, Word, (Game &game, u32 self, u32 a1)) {
    u32 lock = 0u;
    {
        Frame frame(game, 0x10u);
        gt_libc_page_heap_heap_lock(game, word(game, self + 4u) + 4u);
        lock = word(game, self + 4u) + 4u;
        put(game, self + 0xCu, a1);
        put(game, self + 8u, 0u);
    }
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, lock));
}

// 0x08C76328 (a0 = base, a1 = from, a2 = to, a3 = object): a3 = *a3, t0 = word(a3 - 0xC),
// a2 = a2 - a1 and a1 = a1 - *a0 (the subtraction sits in the `j`'s delay slot), then 0x08C75FF8.
// 0x08869CCC (a0 = holder, a1 = value): store a1 at +0 of the object the word at a0+4 points to, then
// 0x0886C12C(object + 0x4238, 0, the stored word); v0 = that object.
// 0x08869CE8: the same with the store and the value at +4 of that object and a1 = 1.
// 0x088A258C (a0 = table holder, a1 = index, a2 = value): a0 = word(a0+4) + index * 124 (the
// `sll 7` minus `sll 2`), a1 = value, then 0x088A2544.
GT_FUNCTION(0x088A258Cu, func_088A258C, Word, (Game &game, u32 a0, u32 index, u32 a2)) {
    const u32 base = word(game, a0 + 4u);
    const u32 entry = base + (index << 7) - (index << 2);
    return func_088A2544(game, entry, a2);
}

// 0x088A28C4 (a0 = this, a1, a2): a stack object is built by 0x088A79AC(sp, 0) and fed a2 through 0x088A5820, handed to
// 0x088A2898(this, a1, sp) whose result is kept, and released by 0x088A7548. v0 = the kept result.
GT_FUNCTION(0x088A28C4u, func_088A28C4, Word, (Game &game, u32 self, u32 second, u32 third)) {
    Frame frame(game, 0x20u);
    func_088A79AC(game, frame.at(0u), 0u);
    func_088A5820(game, frame.at(0u), third);
    const u32 result = func_088A2898(game, self, second, frame.at(0u));
    func_088A7548(game, frame.at(0u));
    return result;
}

// 0x088A2934 (a0 = an object, a1 = the output block): under the lock 0x08B344E0(*(object + 4) + 4) a set object (+8) has the 13 words at
// +0x10 (or at +0x44 when the byte +0x78 is set) copied to the block and v0 = 1; the lock is released (0x08B3457C); 0 otherwise.
GT_FUNCTION(0x088A2934u, func_088A2934, Word, (Game &game, u32 self, u32 out)) {
    Frame frame(game, 0x10u);
    u32 result = 0u;
    gt_libc_page_heap_heap_lock(game, word(game, self + 4u) + 4u);
    if (word(game, self + 8u) != 0u) {
        const u32 source = self + (u8_at(game, self + 0x78u) == 0u ? 0x10u : 0x44u);
        for (u32 offset = 0u; offset < 13u * 4u; offset += 4u) put(game, out + offset, word(game, source + offset));
        result = 1u;
    }
    gt_libc_page_heap_heap_unlock(game, word(game, self + 4u) + 4u);
    return result;
}

// ---- 0x088A2A1C: the signed byte at this->+0xC + a1 (or a1 when that byte is -1) scales a this->+4 entry
// by 124; v0 = 0x088A2934(this->+4 + value * 124, a2). ----
GT_FUNCTION(0x088A2A1Cu, func_088A2A1C, Word, (Game &game, u32 self, u32 index, u32 a2)) {
    Frame frame(game, 0x10u);
    const u32 raw = static_cast<u32>(s8_at(game, word(game, self + 0xCu) + index));
    const u32 value = (~raw) != 0u ? raw : index;
    const u32 scaled = (value << 7u) - (value << 2u);
    return func_088A2934(game, word(game, self + 4u) + scaled, a2);
}

// Passes the record (124 bytes) of slot a1, remapped unless -1, to 088A2A64 with a2.
GT_FUNCTION(0x088A2AE8u, func_088A2AE8, Word, (Game &game, u32 self, u32 slot, u32 a2)) {
    const u32 map = word(game, self + 0xCu);
    const u32 records = word(game, self + 0x4u);
    const u32 mapped = static_cast<u32>(s8_at(game, map + slot));
    u32 index = slot;
    if (~mapped != 0u) index = mapped;
    return func_088A2A64(game, records + index * 124u, a2);
}

// 0x088A3070 (a0 = this): destructor: vtable 0x08CC27E8; 0x08B61FC0 frees the buffer at +0xC; the object at +8 is released
// through its vtable slot 4; the array at +4 (count in the word before it, elements of 0x7C bytes) is destroyed last to first
// through each element's vtable slot 0 and its header freed with 0x08B61FC0; vtable 0x08CC2990.
GT_FUNCTION(0x088A3070u, func_088A3070, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 buffer = word(game, self + 0xCu);
    put(game, self, 0x08CC27E8u);
    if (buffer != 0u) func_08B61FC0(game, buffer);
    const u32 held = word(game, self + 8u);
    if (held != 0u) call_virtual(game, held, 4u, {held});
    const u32 array = word(game, self + 4u);
    if (array != 0u) {
        const u32 count = word(game, array - 4u);
        const u32 end = array + count * 0x7Cu;
        u32 current = end;
        if (array != end) {
            u32 element = end - 0x7Cu;
            do {
                current = element;
                const u32 table = word(game, element);
                const u32 target = word(game, table);
                low_word_before(game, table); call_address(game, target, {element});
                element -= 0x7Cu;
            } while (word(game, self + 4u) != current);
        }
        func_08B61FC0(game, current - 4u);
    }
    put(game, self, 0x08CC2990u);
    return 0x08CC2990u;
}

// func_088A31B4 with other constants:
GT_FUNCTION(0x088A313Cu, func_088A313C, Void, (Game &game, u32 self, u32 a1)) {
    put(game, self, 0x08CC2800u);
    put(game, self + 4u, 0x08CC2898u);
    put(game, self + 96u, 0u);
    for (u32 offset = 8u; offset <= 92u; offset += 4u) {
        if (offset == 24u || offset == 64u) continue;
        put(game, self + offset, 0u);
    }
    put8(game, self + 24u, 0u);
    put8(game, self + 64u, 0u);
    func_088A2CD4(game, self, a1);
}

// func_088A31B4(this): vtables 0x08CC2800 (+0x0) and 0x08CC2898 (+0x4), the members cleared, then func_088A2CD4(this) (tail call).
GT_FUNCTION(0x088A31B4u, func_088A31B4, Void, (Game &game, u32 self, u32 a1)) {
    put(game, self, 0x08CC2800u);
    put(game, self + 4u, 0x08CC2898u);
    put(game, self + 96u, 0u);
    for (u32 offset = 8u; offset <= 92u; offset += 4u) {
        if (offset == 24u || offset == 64u) continue;
        put(game, self + offset, 0u);
    }
    put8(game, self + 24u, 0u);
    put8(game, self + 64u, 0u);
    func_088A2CD4(game, self, a1);
}

// func_088A34BC(self), a destructor: both vtable stores at +0 and +4, func_088A322C(self), the release of the object at
// +0x5C (first virtual slot, self->+0x58 as the argument) with both pointers cleared, then the +4 and +0 vtable stores
// and a tail jump to func_08B64654(self).
GT_FUNCTION(0x088A34BCu, func_088A34BC, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    put(game, self, 0x08CC2800u);
    put(game, self + 4u, 0x08CC2898u);
    func_088A322C(game, self);
    const u32 member_slot = self + 0x58u;
    const u32 member = word(game, member_slot + 4u);
    if (member != 0u) {
        call_virtual(game, member, 0u, {member, word(game, member_slot)});
        put(game, member_slot + 4u, 0u);
        put(game, member_slot, 0u);
    }
    put(game, self + 4u, 0x08CC28E0u);
    put(game, self, 0x08CC28F8u);
    frame.close();
    func_08B64654(game, self);
}

// --- 132-byte functions
// 0x08804028: run the static constructors once (guard byte at 0x08CE1400): while the word the cursor at 0x08CDC504 points at
// is non-zero, advance the cursor and call it; then func_08B76A84(0x08C7C430) and the guard byte = 1.
// 0x0885BF5C: scan the entries of the object at a0 + 4: -1 at (*a0)+0x10, then the index of the first entry func_0885E4DC accepts.
// 0x088A3544: destructor shape: vtables, a base call, a virtual call (slot 0) on the member at +0x5C with +0x58 when set, the member
// fields cleared, then the final vtables (v0 / v1).
GT_FUNCTION(0x088A3544u, func_088A3544, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    put(game, self, 0x08CC2800u);
    put(game, self + 4u, 0x08CC2898u);
    func_088A322C(game, self);
    const u32 member = word(game, self + 0x58u + 4u);
    if (member != 0u) {
        call_virtual(game, member, 0u, {member, word(game, self + 0x58u)});
        put(game, self + 0x58u, 0u);
        put(game, self + 0x58u + 4u, 0u);
    }
    put(game, self, 0x08CC28F8u);
    put(game, self + 4u, 0x08CC28E0u);
    return 0x08CC28F8u;
}

// 0x088A35C8 (a0 = object): a derived destructor: the vtable word 0x08CC2800 at +0 and 0x08CC2898 at +4 (stored in the
// call's delay slot, before the base destructor runs); 0x088A322C(object); the member at +0x5C released through its own
// vtable slot 0 with +0x58 as the argument (both cleared after), then the class's base vtable words 0x08CC28F8 at +0 and
// 0x08CC28E0 at +4. v0 = 0x08CC28F8, the word the original ends with.
GT_FUNCTION(0x088A35C8u, func_088A35C8, Word, (Game &game, u32 self)) {
    const u32 member_slot = self + 0x58u;  // the original takes s1 = a0 + 0x58 and addresses the pair through it
    Frame frame(game, 0x10u);
    put(game, self, 0x08CC2800u);
    put(game, self + 4u, 0x08CC2898u);
    func_088A322C(game, self);
    const u32 member = word(game, member_slot + 4u);
    if (member != 0u) {
        call_pointer(game, word(game, word(game, member)), {member, word(game, member_slot)});
        put(game, member_slot, 0u);
        put(game, member_slot + 4u, 0u);
    }
    put(game, self, 0x08CC28F8u);
    put(game, self + 4u, 0x08CC28E0u);
    return 0x08CC28F8u;
}

// func_088A364C() -> 127.
GT_FUNCTION(0x088A364Cu, func_088A364C, Word, (Game &)) {
    return 127u;
}

GT_FUNCTION(0x088A3654u, func_088A3654, Word, (Game &, u32 self)) {
    return self + 488u;
}

// True when the object at +0x1E4 exists and its flag at +0x439 is set.
GT_FUNCTION(0x088A365Cu, func_088A365C, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0x1E4u);
    const u32 result = object != 0u && u8_at(game, object + 0x439u) != 0u ? 1u : 0u;
    return result;
}

// func_088A365C with other constants:
GT_FUNCTION(0x088A3680u, func_088A3680, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0x1E4u);
    const u32 result = object != 0u && u8_at(game, object + 0x43Au) != 0u ? 1u : 0u;
    return result;
}

// func_08B3F7A8 with other constants:
GT_FUNCTION(0x088A36A4u, func_088A36A4, Word, (Game &game, u32 a0)) {
    put8(game, a0 + 0x2F8u, static_cast<u8>(1u));
    return 1u;
}

GT_FUNCTION(0x088A36B0u, func_088A36B0, Void, (Game &game, u32 self)) {
    put8(game, self + 760u, 0u);
}

GT_FUNCTION(0x088A36B8u, func_088A36B8, Word, (Game &game, u32 self)) {
    return u8_at(game, self + 760u);
}

GT_FUNCTION(0x088A3700u, func_088A3700, Void, (Game &game, u32 self, u32 value)) {
    put8(game, self + 617u, value);
}

GT_FUNCTION(0x088A3708u, func_088A3708, Word, (Game &game, u32 self)) {
    return u8_at(game, self + 617u);
}

// 0x0885F428: j 0x0885F3FC; lw a0, 0x0(a0)
// 0x08891560: j 0x088910E4; lw a0, 0x0(a0)
// 0x088A3710: j 0x088A5E5C; addiu a0, a0, 0x8
GT_FUNCTION(0x088A3710u, func_088A3710, Void, (Game &game, u32 a0, u32 a1)) {
    func_088A5E5C(game, a0 + 0x8u, a1);
}

// func_088A3718(this): the virtual at +0x30 with (this, 0), then sets the byte at +0x59.
GT_FUNCTION(0x088A3718u, func_088A3718, Word, (Game &game, u32 self)) {
    u32 result;
    {
        Frame frame(game, 0x10u);
        result = call_pointer(game, word(game, word(game, self) + 0x30u), {self, 0u}).v0;
    }
    put8(game, self + 0x59u, 1u);
    return result;
}

GT_FUNCTION(0x088A3794u, func_088A3794, Word, (Game &game, u32 a0)) {
    const u32 next_a0 = a0 + (0x270u);
    {
                      Frame frame(game, 0x10u);
                      {
                          const u32 result = func_088AA6C8(game, next_a0);
                          return result;
                      }
                  }
}

// func_088A3844(this) -> 1 when this->ptr18 exists and the byte at +2 of its ptr8 is set.
GT_FUNCTION(0x088A3844u, func_088A3844, Word, (Game &game, u32 a0)) {
    const u32 owner = word(game, a0 + 0x18u);
    return (owner != 0u && u8_at(game, word(game, owner + 0x8u) + 0x2u) != 0u) ? 1u : 0u;
}

GT_FUNCTION(0x088A3978u, func_088A3978, Word, (Game &game, u32 a0)) {
    return func_088A8420(game, a0 + 792u);
}

GT_FUNCTION(0x088A3980u, func_088A3980, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    func_088A7C6C(game, a0 + 792u, a1, a2);
}

// Sets up an object's sub-block at +0x20, runs its virtual +0x30, then dispatches a list of
// handlers at +0x300 (or none) through their vtable +0x8.
GT_FUNCTION(0x088A3988u, func_088A3988, Word, (Game &game, u32 self)) {
    u32 result = 0u;
    Frame frame(game, 0x20u);
    const u32 sub = self + 0x20u;
    func_088AA230(game, sub, std::bit_cast<float>(0x3C888889u));
    put8(game, sub + 0x18u, u8_at(game, self + 0x269u));
    if (func_088A3844(game, self) == 0u) {
        func_088A81A0(game, self + 0x318u, sub);
    }
    const u32 vtable = word(game, self);
    call_pointer(game, word(game, vtable + 0x30u), {self, 0u});
    const u32 target = word(game, self + 0x1E4u);
    if (target != 0u) {
        put8(game, target + 0x43Eu, u8_at(game, self + 0x2F8u));
    }
    if ((result = func_088A3844(game, self)) != 0u) return result;
    s32 count = static_cast<s32>(word(game, self + 0x310u));
    for (s32 index = 0; index < count; ++index) {
        const u32 handler = word(game, self + 0x300u + static_cast<u32>(index) * 4u);
        if (handler == 0u) continue;
        call_pointer(game, word(game, word(game, handler) + 0x8u), {handler, word(game, self + 0x18u), self, sub, self + 0x270u});
        count = static_cast<s32>(word(game, self + 0x310u));  // a handler may add or remove some
    }
    return 0u;  // the loop's last comparison
}

// func_088A3A8C(this) -> 3.6 * the length of the vector func_08955358(the object at +0x18) gives, 0.0
// without the object (a speed in km/h).
GT_FUNCTION(0x088A3A8Cu, func_088A3A8C, Float, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0x18u);
    if (object == 0u) return 0.0f;
    Frame frame(game, 0x20u);
    func_08955358(game, object, frame.at(0u));
    const float x = float_at(game, frame.at(0u)), y = float_at(game, frame.at(4u)), z = float_at(game, frame.at(8u));
    const float sum = hot::psp_mul(x, x) + hot::psp_mul(y, y) + hot::psp_mul(z, z);
    return hot::psp_mul(std::sqrt(sum), std::bit_cast<float>(0x40666666u));
}

// func_088A3AF0(this) -> func_08955380(this->ptr18), or 1 without ptr18.
GT_FUNCTION(0x088A3AF0u, func_088A3AF0, Word, (Game &game, u32 a0)) {
    const u32 owner = word(game, a0 + 0x18u);
    u32 result = 1u;
    if (owner != 0u) {
        Frame frame(game, 0x10u);
        result = func_08955380(game, owner);
    }
    return result;
}

// func_0891A558 with other constants:
GT_FUNCTION(0x088A3B84u, func_088A3B84, Void, (Game &game, u32 a0, float f0)) {
    put(game, a0 + 0x0000003Cu, std::bit_cast<u32>(f0));
}

// func_088A3B8C(this) -> func_089445D8(this->ptr18), or -1 without it.
GT_FUNCTION(0x088A3B8Cu, func_088A3B8C, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 owner = word(game, a0 + 0x18u);
    if (owner != 0u) return func_089445D8(game, owner, a1);
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x088A3D68u, func_088A3D68, Word, (Game &game, u32 a0)) {
    const u32 member = word(game, a0 + 24u);
    if (member == 0u) return 0u;
    return func_0893AD74(game, member);
}

GT_FUNCTION(0x088A3DB8u, func_088A3DB8, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0x18u);
    return object == 0u ? 0u : word(game, object + 0xCu);
}

// func_088A3DD0() -> the float at +0x1358 of func_088A3DB8()'s car, or 1.0 without one.
GT_FUNCTION(0x088A3DD0u, func_088A3DD0, Float, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    const u32 car = func_088A3DB8(game, a0);
    return car != 0u ? float_at(game, car + 0x1358u) : 1.0f;
}

// 4 when the word at a0+0x18 is set, else 0.
GT_FUNCTION(0x088A3DFCu, func_088A3DFC, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, a0 + 0x18u);
    return value != 0u ? 4u : 0u;
}

// func_088A3E0C(this, i) -> whether that entry's kind (func_08954670) is non-zero; 0 without ptr18.
GT_FUNCTION(0x088A3E0Cu, func_088A3E0C, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 owner = word(game, a0 + 0x18u);
    u32 result = 0u;
    if (owner != 0u) {
        Frame frame(game, 0x10u);
        const u32 entry = func_0893C780(game, owner, a1);
        result = func_08954670(game, entry) != 0u ? 1u : 0u;
    }
    return result;
}

// func_088A3E48(this, i) -> bit 0 of the byte at +0x2F of this->ptr18's entry i; 0 without ptr18.
GT_FUNCTION(0x088A3E48u, func_088A3E48, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 owner = word(game, a0 + 0x18u);
    u32 result = 0u;
    if (owner != 0u) {
        Frame frame(game, 0x10u);
        const u32 entry = func_0893C780(game, owner, a1);
        result = u8_at(game, entry + 0x2Fu) & 1u;
    }
    return result;
}

GT_FUNCTION(0x088A3F90u, func_088A3F90, Void, (Game &game, u32 self)) {
    put(game, self + 784u, 0u);
}

GT_FUNCTION(0x088A3FC0u, func_088A3FC0, Word, (Game &, u32 self)) {
    return self + 696u;
}

GT_FUNCTION(0x088A3FC8u, func_088A3FC8, Word, (Game &, u32 self)) {
    return self + 712u;
}

GT_FUNCTION(0x088A3FD0u, func_088A3FD0, Word, (Game &, u32 self)) {
    return self + 728u;
}

GT_FUNCTION(0x088A3FD8u, func_088A3FD8, Word, (Game &, u32 self)) {
    return self + 744u;
}

GT_FUNCTION(0x088A3FE0u, func_088A3FE0, Word, (Game &game, u32 a0)) {
    return CarParameter_race_class_id(game, a0 + 0x8u);
}

GT_FUNCTION(0x088A3FE8u, func_088A3FE8, Word, (Game &game, u32 a0, u32 a1)) {
    return CarParameter_set_race_class_id(game, a0 + 0x8u, a1);
}

} // namespace gt::game
