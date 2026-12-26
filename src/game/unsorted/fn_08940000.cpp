// Functions from 08940000 on, in address order.
#include "gt/functions/0894.hpp"
#include "gt/functions/0895.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x089401FCu, func_089401FC, Void, (Game &game, u32 a0)) {
    u32 answer = 0u;
    float kept_f0 = 0.0f;
    answer = word(game, a0 + 8u);
    kept_f0 = float_at(game, answer + 0x714u);
    put(game, answer + 0x718u, bits_of(kept_f0));
}

GT_FUNCTION(0x0894020Cu, func_0894020C, Void, (Game &game, u32 a0, float f0)) {
    u32 answer = 0u;
    answer = word(game, a0 + 8u);
    put(game, answer + 0x714u, bits_of(f0));
    func_089401FC(game, a0);
}

GT_FUNCTION(0x08940BA8u, func_08940BA8, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    for (u32 index = 0u; index != 4u; ++index) func_08940A98(game, self, index);
}

// ----------------------------------------------------------------------------------------------------------------------------------------------------
// 0x08940BF8 (a0 = self): the initialiser of the agent's race state. Four per-lane records, each fetched with 0x08955300(self, lane),
// get their counters cleared (0x28 / 0x2C / 0x30 / 0x34 / 0x38 = 1.0 / 0x53 / 0x70 / 0x74 / 0x78 / 0x7C / 0x88 / 0x8C, and later their
// 0x84 and 0xA0 words), the two sub-objects at self+8 and self+0xC take a per-index flag derived from a byte of the other
// (bytes 0x60C+ i from bytes 0x284+ i: 1 when (b - 3) < 2; byte 0x5FA from byte 0x270: 1 for x-4 < 3 or x in {9, 0xA, 0xB}; and the
// word 0x5FC+4i cleared), the scales at self+0x528 / 0x52C take -/+ the float at other+0x78, and the object's own fields from
// 0x500 to 0x760 are zeroed with 1.0 at the unit scales. v0 ends at word(self+0x14) + 0xB0 (the last loop's pointer).
GT_FUNCTION(0x08940BF8u, func_08940BF8, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x30u);
    const u32 main = word(game, self + 8u);      // s0
    const u32 other = word(game, self + 0xCu);   // s3
    for (u32 lane = 0; lane < 4u; ++lane) {
        const u32 record = func_08955300(game, self, lane);
        put(game, record + 0x7Cu, 0u);
        put(game, record + 0x28u, 0u);
        put(game, record + 0x70u, 0u);
        put(game, record + 0x78u, 0u);
        put(game, record + 0x74u, 0u);
        put(game, record + 0x88u, 0u);
        put(game, record + 0x8Cu, 0u);
        put(game, record + 0x30u, 0u);
        put(game, record + 0x2Cu, 0u);
        put(game, record + 0x34u, 0u);
        put8(game, record + 0x53u, 0u);
        put_float(game, record + 0x38u, 1.0f);
    }
    for (u32 i = 0; i < 2u; ++i) {
        const u32 flag = static_cast<u8>(u8_at(game, other + 0x284u + i) - 3u) < 2u ? 1u : 0u;
        put8(game, main + 0x60Cu + i, flag);
        put(game, main + 0x5FCu + 4u * i, 0u);
    }
    put8(game, main + 0x5FAu, 0u);
    const u32 kind = u8_at(game, other + 0x270u);
    const bool special = static_cast<u8>(kind - 4u) < 3u || kind == 9u || kind == 0xAu || kind == 0xBu;
    put8(game, main + 0x5FAu, special ? 1u : 0u);
    put_float(game, main + 0x4F0u, 1.0f);
    put(game, main + 0x5F4u, 0u);
    put(game, main + 0x6F8u, 0u);
    put(game, main + 0x6F0u, 0u);
    put(game, main + 0x6F4u, 0u);
    put(game, main + 0x6E4u, 0u);
    put(game, main + 0x6E8u, 0u);
    put(game, main + 0x6ECu, 0u);
    put(game, main + 0x51Cu, 0u);
    put(game, main + 0x520u, 0u);
    const float turn = float_at(game, other + 0x78u);
    put_float(game, main + 0x528u, -turn);
    put(game, main + 0x524u, 0u);
    put_float(game, main + 0x52Cu, turn);
    func_089588BC(game, self);
    func_0895BABC(game, self);
    put8(game, main + 0x732u, 0xFFu);
    put(game, main + 0x760u, 0u);
    put(game, main + 0x75Cu, 0u);
    put(game, main + 0x758u, 0u);
    put(game, main + 0x750u, 0u);
    put(game, main + 0x754u, 0u);
    put8(game, main + 0x74Fu, 0u);
    put8(game, main + 0x733u, 0u);
    put(game, main + 0x6B0u, 0u);
    put(game, main + 0x67Cu, 0u);
    put(game, main + 0x680u, 0u);
    put(game, main + 0x6CCu, 0u);
    put(game, main + 0x6D0u, 0u);
    put(game, main + 0x6D4u, 0u);
    put(game, main + 0x518u, 0u);
    put16(game, main + 0x508u, 0u);
    put(game, main + 0x530u, 0u);
    put(game, main + 0x534u, 0u);
    put(game, main + 0x5E0u, 0u);
    put(game, main + 0x538u, 0u);
    put(game, main + 0x53Cu, 0u);
    for (u32 lane = 0; lane < 4u; ++lane) {
        const u32 record = func_08955300(game, self, lane);
        put(game, record + 0x84u, 0u);
    }
    put8(game, main + 0x50Au, 0u);
    put_float(game, main + 0x5A4u, 0.0f);
    put_float(game, main + 0x59Cu, 0.0f);
    put_float(game, main + 0x584u, 0.0f);
    put_float(game, main + 0x5A0u, 0.0f);
    put_float(game, main + 0x57Cu, 0.0f);
    put_float(game, main + 0x580u, 0.0f);
    put_float(game, main + 0x5A8u, 0.0f);
    put_float(game, main + 0x5ACu, 0.0f);
    put_float(game, main + 0x5B0u, 0.0f);
    put16(game, main + 0x58Au, 0u);
    put16(game, main + 0x588u, 0u);
    put16(game, main + 0x58Cu, 0u);
    put8(game, main + 0x57Bu, 0u);
    put8(game, main + 0x579u, 0u);
    func_0894020C(game, self, 0.0f);
    func_0895DCAC(game, self, 1u);
    put16(game, main + 0x58Eu, 0u);
    put8(game, main + 0x730u, 0u);
    put8(game, main + 0x731u, 0u);
    put(game, main + 0x744u, 0u);
    put(game, main + 0x740u, 0u);
    put8(game, main + 0x748u, 0u);
    put8(game, main + 0x749u, 0u);
    put8(game, main + 0x74Au, 0u);
    put(game, main + 0x738u, 0u);
    put(game, main + 0x73Cu, 0u);
    const u32 holder = func_08949AF4(game, self);
    func_08949AC4(game, holder);
    put8(game, main + 0x735u, 0x7Fu);
    put16(game, main + 0x500u, 0u);
    put16(game, main + 0x502u, 0u);
    put16(game, main + 0x504u, 0u);
    put16(game, main + 0x506u, 0u);
    put8(game, main + 0x734u, 0x7Fu);
    put8(game, main + 0x736u, 0u);
    for (u32 lane = 0; lane < 4u; ++lane) {
        const u32 record = func_08955300(game, self, lane);
        put(game, record + 0x108u, 0u);
        put(game, record + 0x20u, 0u);
        put(game, record + 0x4Cu, 0u);
        put(game, record + 0x24u, 0u);
        put(game, record + 0x3Cu, 0u);
        put(game, record + 0x68u, 0u);
        put(game, record + 0xC4u, 0u);
        put(game, record + 0xD4u, 0u);
        put(game, record + 0xDCu, 0u);
        put(game, record + 0xE0u, 0u);
        put(game, record + 0xF8u, 0u);
        put(game, record + 0xFCu, 0u);
        put(game, record + 0x6Cu, 0u);
        put(game, record + 0xF0u, 0u);
        put(game, record + 0xF4u, 0u);
        put(game, record + 0x80u, 0u);
        put(game, record + 0x44u, 0u);
        put(game, record + 0x48u, 0u);
        put(game, record + 0x40u, 0u);
        put(game, record + 0xC0u, 0u);
        put(game, record + 0x100u, 0u);
        put(game, record + 0x104u, 0u);
    }
    put_float(game, main + 0x6D8u, float_at(game, main + 0x704u));
    put8(game, main + 0x512u, 0x0Cu);
    put(game, main + 0x6C4u, 0u);
    put(game, main + 0x6C8u, 0u);
    put8(game, main + 0x5F9u, 0u);
    put(game, main + 0x5ECu, 0u);
    put(game, main + 0x590u, 0u);
    put8(game, main + 0x50Eu, 0u);
    put8(game, main + 0x50Fu, 0u);
    put(game, main + 0x6DCu, 0u);
    put8(game, main + 0x69Cu, 0u);
    put8(game, main + 0x50Bu, 0u);
    put8(game, main + 0x50Cu, 0u);
    put8(game, main + 0x50Du, 0u);
    put(game, main + 0x684u, 0u);
    put(game, main + 0x688u, 0u);
    put(game, main + 0x68Cu, 0u);
    put(game, main + 0x6B4u, 0u);
    put(game, main + 0x6B8u, 0u);
    put(game, main + 0x6BCu, 0u);
    put(game, main + 0x6C0u, 0u);
    put(game, main + 0x6E0u, 0u);
    put(game, main + 0x6A4u, 0u);
    put(game, main + 0x6ACu, 0u);
    for (u32 lane = 0; lane < 4u; ++lane) {
        const u32 record = func_08955300(game, self, lane);
        put(game, record + 0xA0u, 0u);
    }
    put_float(game, main + 0x564u, 1.0f);
    put16(game, main + 0x74Cu, 0u);
    put(game, main + 0x550u, 0u);
    put(game, main + 0x558u, 0u);
    put(game, main + 0x554u, 0u);
    put(game, main + 0x55Cu, 0u);
    put(game, main + 0x560u, 0u);
    put8(game, main + 0x74Eu, 0u);
    put8(game, main + 0x74Bu, 0u);
    put(game, main + 0x698u, 0u);
    func_0895F41C(game, self);
    const u32 block = word(game, self + 0x14u);
    for (u32 i = 0; i < 2u; ++i) put(game, block + 4u * i, 0u);
    for (u32 i = 0; i < 3u; ++i) put(game, block + 0x14u + 4u * i, 0u);
    put_float(game, block + 8u, 1.0f);
    put(game, block + 0xCu, 0u);
    put(game, block + 0x10u, 0u);
    u32 entry = block + 0x20u;
    for (u32 i = 0; i < 4u; ++i) {
        put(game, entry + 0x00u, 0u);
        put_float(game, entry + 0x04u, 1.0f);
        put(game, entry + 0x08u, 0u);
        put(game, entry + 0x0Cu, 0u);
        put_float(game, entry + 0x10u, 1.0f);
        put(game, entry + 0x14u, 0u);
        put(game, entry + 0x18u, 0u);
        put(game, entry + 0x1Cu, 0u);
        put8(game, entry + 0x20u, 0u);
        put8(game, entry + 0x21u, 0u);
        entry += 0x24u;
    }
      // the loop's last pointer increment, as the original leaves v0
}

// Scales four floats in place: the a0 and a2 words by f13, the a1 and a3 words by f12, updating f13
// and f12 to the products.
GT_FUNCTION(0x08941750u, func_08941750, Void, (Game &game, u32 a, u32 b, u32 c, u32 d, float f0, float f1)) {
    float kept_f0 = 0.0f;
    float kept_f1 = 0.0f;
    kept_f1 = hot::psp_mul(float_at(game, a), f1);
    put(game, a, bits_of(kept_f1));
    kept_f0 = float_at(game, c);
    const float next_f1 = hot::psp_mul(f1, kept_f0);
    put(game, c, bits_of(next_f1));
    kept_f0 = hot::psp_mul(float_at(game, b), f0);
    put(game, b, bits_of(kept_f0));
    kept_f1 = float_at(game, d);
    const float next_f0 = hot::psp_mul(f0, kept_f1);
    put(game, d, bits_of(next_f0));
}

// 0x089418AC: stores whether the byte at 0x08CDE656 is set (0 or 1) at 0x08CF2A48. When it is, the four bytes of each of the two
// records at 0x08CDE659 are converted to floats into four arrays of 4-byte floats: byte +0 times 0.01 at 0x08CF2A40, byte +4 times
// 0.01 at 0x08CF2A30, byte +2 divided by 100 at 0x08CF2A38 and byte +6 divided by 100 at 0x08CF2A28. Leaves v0 and v1 (and f0 the last
// value written) as the original does.
GT_FUNCTION(0x089418ACu, func_089418AC, Void, (Game &game)) {
    const u32 enabled = u8_at(game, 0x08CDE656u) != 0u ? 1u : 0u;
    put8(game, 0x08CF2A48u, enabled);
    if (enabled == 0u) {
        return;
    }
    const float scale = std::bit_cast<float>(0x3C23D70Au);
    const float divisor = std::bit_cast<float>(0x42C80000u);
    const u32 end = 0x08CDE65Bu;
    u32 source = 0x08CDE659u;
    u32 out_scaled = 0x08CF2A40u;
    u32 out_scaled_second = 0x08CF2A30u;
    u32 out_divided = 0x08CF2A38u;
    u32 out_divided_second = 0x08CF2A28u;
    do {
        const float byte0 = hot::psp_mul(static_cast<float>(static_cast<s32>(u8_at(game, source + 0u))), scale);
        const float byte4 = hot::psp_mul(static_cast<float>(static_cast<s32>(u8_at(game, source + 4u))), scale);
        const float byte2 = static_cast<float>(static_cast<s32>(u8_at(game, source + 2u))) / divisor;
        const float byte6 = static_cast<float>(static_cast<s32>(u8_at(game, source + 6u))) / divisor;
        put_float(game, out_scaled, byte0);
        out_scaled += 4u;
        put_float(game, out_scaled_second, byte4);
        out_scaled_second += 4u;
        put_float(game, out_divided, byte2);
        out_divided += 4u;
        put_float(game, out_divided_second, byte6);
        out_divided_second += 4u;
        source += 1u;
    } while (source != end);
}

// Fills the section output from the packed record, the percentage byte, the mode and the config object; scale_in is a
// scale. Writes the height, two vector pairs and the scalar parameters.
GT_FUNCTION(0x089419D8u, func_089419D8, Void, (Game &game, u32 output, u32 record, u32 percentage_arg, u32 mode_arg, u32 config, float scale_in)) {
    const u32 percentage = percentage_arg & 0xFFu;
    const s32 mode = signed_of(mode_arg);
    Frame frame(game, 0x70u);
    const float factor = psp_mul(static_cast<float>(static_cast<s32>(percentage)), 0.01f);
    const s32 first_angle = s16_at(game, record + 0x12u);
    if ((mode == 1 || mode == 3) && first_angle > 0) {
        func_0895EDD8(game, frame.at(0x28u), frame.at(0x2Cu), scale_in, factor,
                      static_cast<float>(first_angle) / 100.0f);
        put_float(game, output + 0x14u, float_at(game, frame.at(0x2Cu)));
    } else {
        const float other = static_cast<float>(s16_at(game, record + 0x10u));
        put_float(game, output + 0x14u, psp_mul(factor, psp_mul(factor, other * 980.0f)));
    }
    const float scale = func_089416B8(game, percentage);
    const bool spline = mode == 1 || mode == 2;
    bool vectors_from_floats = false;
    if (spline) {
        const s32 high = s16_at(game, record + 0x14u);
        if (high > 0) {
            const s32 second_angle = s16_at(game, record + 0x16u);
            if (second_angle > 0) {
                func_0895EE04(game, frame.at(0x10u), frame.at(0x14u), frame.at(0x18u), frame.at(0x1Cu),
                              frame.at(0x20u), frame.at(0x24u), scale_in, float_at(game, output + 0x14u), factor,
                              static_cast<float>(high) / 100.0f, static_cast<float>(second_angle) / 100.0f);
                put_float(game, frame.at(0x0u), float_at(game, frame.at(0x20u)));
                put_float(game, frame.at(0x4u), float_at(game, frame.at(0x24u)));
                put_float(game, frame.at(0x8u), float_at(game, frame.at(0x10u)));
                put_float(game, frame.at(0xCu), float_at(game, frame.at(0x18u)));
                vectors_from_floats = true;
            }
        }
    }
    if (!vectors_from_floats) {
        func_089416D4(game, frame.at(0x0u), frame.at(0x8u), frame.at(0x4u), frame.at(0xCu), u8_at(game, record + 4u),
                      u8_at(game, record + 5u), u8_at(game, record + 6u), u8_at(game, record + 7u));
    }
    func_08941750(game, frame.at(0x0u), frame.at(0x8u), frame.at(0x4u), frame.at(0xCu), factor, scale);
    if (u8_at(game, 0x08CDE655u) != 0u) {
        put_float(game, output + 0x18u, float_at(game, frame.at(0x0u)));
        put_float(game, output + 0x1Cu, float_at(game, frame.at(0x8u)));
        put_float(game, output + 0x20u, float_at(game, frame.at(0x4u)));
        put_float(game, output + 0x24u, float_at(game, frame.at(0xCu)));
    } else {
        func_08941784(game, output + 0x18u, output + 0x1Cu, output + 0x20u, float_at(game, frame.at(0x0u)),
                      float_at(game, frame.at(0x8u)), float_at(game, frame.at(0x4u)),
                      float_at(game, frame.at(0xCu)));
    }
    if (vectors_from_floats) {
        put_float(game, frame.at(0x0u), float_at(game, frame.at(0x20u)));
        put_float(game, frame.at(0x4u), float_at(game, frame.at(0x24u)));
        put_float(game, frame.at(0x8u), float_at(game, frame.at(0x14u)));
        put_float(game, frame.at(0xCu), float_at(game, frame.at(0x1Cu)));
    } else {
        func_089416D4(game, frame.at(0x0u), frame.at(0x8u), frame.at(0x4u), frame.at(0xCu), u8_at(game, record + 8u),
                      u8_at(game, record + 9u), u8_at(game, record + 0xAu), u8_at(game, record + 0xBu));
    }
    func_08941750(game, frame.at(0x0u), frame.at(0x8u), frame.at(0x4u), frame.at(0xCu), factor, scale);
    if (u8_at(game, 0x08CDE655u) != 0u) {
        put_float(game, output + 0x28u, float_at(game, frame.at(0x0u)));
        put_float(game, output + 0x2Cu, float_at(game, frame.at(0x8u)));
        put_float(game, output + 0x30u, float_at(game, frame.at(0x4u)));
        put_float(game, output + 0x34u, float_at(game, frame.at(0xCu)));
    } else {
        func_08941784(game, output + 0x28u, output + 0x2Cu, output + 0x30u, float_at(game, frame.at(0x0u)),
                      float_at(game, frame.at(0x8u)), float_at(game, frame.at(0x4u)),
                      float_at(game, frame.at(0xCu)));
    }
    put(game, output + 0x38u, 0u);
    put(game, output + 0x50u, 0u);
    put8(game, output + 0x5Cu, 0u);
    put_float(game, output + 0x38u, psp_mul(psp_mul(static_cast<float>(u8_at(game, record + 1u)), 10.0f), 9.8f));
    const u32 second_byte = u8_at(game, record + 2u);
    put_float(game, output + 0x3Cu, psp_mul(psp_mul(static_cast<float>(second_byte), 10000.0f), 9.8f));
    put_float(game, output + 0x48u, psp_mul(psp_mul(static_cast<float>(u8_at(game, record + 0xDu)), 10.0f), 9.8f));
}

// func_0894268C(this, row, column) -> &this->slots[table[row / 2][column]] (slots of 0x268 bytes at
// +0x4A8; the byte table, rows of 0x18, at +0x1318).
GT_FUNCTION(0x0894268Cu, func_0894268C, Word, (Game &game, u32 self, u32 a1, u32 a2)) {
    const auto row = static_cast<u32>(static_cast<s32>(a1) >> 1);
    const u32 slot = u8_at(game, self + row * 0x18u + a2 + 0x1318u);
    return self + slot * 0x268u + 0x4A8u;
}

} // namespace gt::game
