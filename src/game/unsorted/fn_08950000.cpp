// Functions from 08950000 on, in address order.
#include "gt/functions/0894.hpp"
#include "gt/functions/0895.hpp"
#include "gt/functions/0896.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

// func_089503E0(this): blends the pair at +0x750 of the object at +0x8 towards +0x534 / +0x538 by the
// factors at 0x08CDE09C / 0x08CDE098 (PSP float products).
GT_FUNCTION(0x089503E0u, func_089503E0, Void, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0x8u);
    const float k1 = float_at(game, 0x08CDE09Cu);
    const float k2 = float_at(game, 0x08CDE098u);
    const float x = hot::psp_mul(float_at(game, object + 0x534u), k1) + hot::psp_mul(float_at(game, object + 0x750u), 1.0f - k1);
    put(game, object + 0x750u, std::bit_cast<u32>(x));
    const float y = hot::psp_mul(float_at(game, object + 0x538u), k2) + hot::psp_mul(float_at(game, object + 0x754u), 1.0f - k2);
    put(game, object + 0x754u, std::bit_cast<u32>(y));
}

// Remaps the two bytes at +0x168 through an 8-entry table.
GT_FUNCTION(0x089506D8u, func_089506D8, Void, (Game &game, u32 self)) {
    for (u32 i = 0; i != 0x2u; ++i) {
        u32 value = u8_at(game, self + i + 0x168u);
        if (value < 0x8u) value = u8_at(game, 0x08CDE0A0u + value);
        put8(game, self + i + 0x168u, static_cast<u8>(value));
    }
}

GT_FUNCTION(0x08950770u, func_08950770, Word, (Game &game, u32 a0)) {
    return u8_at(game, a0 + 0x13u) != 0u ? 1u : 0u;
}

// 0x08951280 (a0 = dst, a1 = src): three helpers on two 0x110-byte stack blocks, then 0x089511BC on the second with a2 = a1.
GT_FUNCTION(0x08951280u, func_08951280, Void, (Game &game, u32 a0, u32 a1)) {
    Frame frame(game, 0x230u);
    const u32 first = frame.at(0x110u);
    const u32 second = frame.at(0x20u);
    func_08958324(game, frame.at(0));
    func_0894C460(game, first, a0, 0u, 0u);
    func_0895077C(game, a0, second, first);
    func_089511BC(game, second, first, a1);
}

// func_08951304(a0, a1, a2 = out, a3): a frame of 0x240 bytes holds two scratch objects (sp + 0 initialised by func_08958324, sp + 0x20 and sp + 0x110): func_08958324(sp); func_0894C460(sp + 0x110, a0, 0, 0); func_0895077C(a0, sp + 0x20, sp + 0x110, 0); func_0894CA04(sp + 0x110, a2, a3 or sp when a3 is zero); func_089511BC(sp + 0x20, sp + 0x110, a1); then the float at *a2 gets func_08947A30(sp + 0x20) added (f0) and the sum is stored back; v0 = the sum truncated toward zero.
// Branches the routes do not take (checked against the asm by hand): a3 != 0 (the caller's own pointer instead of the frame).
GT_FUNCTION(0x08951304u, func_08951304, Void, (Game &game, u32 s4, u32 s5, u32 s3, u32 a3)) {
    Frame frame(game, 0x240);
    const u32 s0 = a3 != 0u ? a3 : frame.at(0u);
    const u32 s2 = frame.at(0x20u), s1 = frame.at(0x110u);
    func_08958324(game, frame.at(0u));
    func_0894C460(game, s1, s4, 0u, 0u);
    func_0895077C(game, s4, s2, s1);
    func_0894CA04(game, s1, s3, s0);
    func_089511BC(game, s2, s1, s5);
    float sum = float_at(game, s3);
    const float added = func_08947A30(game, s2);
    sum = sum + added;
    put_float(game, s3, sum);
}

// 0x089513D8: two steps over four byte tables (0x08CDE0DC, 0x08CDE0D8, 0x08CDE0D4 and 0x08CDE0D0, one byte each): each byte divided
// by 100 as a float goes to one of four float arrays (0x08CDE0C0, 0x08CDE0B8, 0x08CDE0B0 and 0x08CDE0A8, 4-byte steps). Ends with v0 = the
// end sentinel 0x08CDE0DE, v1 = the last array pointer and f0 = the last value written.
GT_FUNCTION(0x089513D8u, func_089513D8, Void, (Game &game)) {
    const float hundred = std::bit_cast<float>(0x42C80000u);
    const u32 end = 0x08CDE0DEu;
    u32 source_a = 0x08CDE0DCu;
    u32 source_b = 0x08CDE0D8u;
    u32 source_c = 0x08CDE0D4u;
    u32 source_d = 0x08CDE0D0u;
    u32 out_a = 0x08CDE0C0u;
    u32 out_b = 0x08CDE0B8u;
    u32 out_c = 0x08CDE0B0u;
    u32 out_d = 0x08CDE0A8u;
    do {
        const float a = static_cast<float>(static_cast<s32>(u8_at(game, source_a))) / hundred;
        const float b = static_cast<float>(static_cast<s32>(u8_at(game, source_b))) / hundred;
        const float c = static_cast<float>(static_cast<s32>(u8_at(game, source_c))) / hundred;
        const float d = static_cast<float>(static_cast<s32>(u8_at(game, source_d))) / hundred;
        put_float(game, out_a, a);
        put_float(game, out_b, b);
        put_float(game, out_c, c);
        put_float(game, out_d, d);
        out_a += 4u;
        out_b += 4u;
        out_c += 4u;
        out_d += 4u;
        source_a += 1u;
        source_b += 1u;
        source_c += 1u;
        source_d += 1u;
    } while (source_a != end);
}

// Three parameters of entry a1 of the byte tables at a0 + 0x1C8..0x1E4 (a car's settings): *a3 = 5 * byte +0x1C8
// thousandths (10 when 0), times the percentage byte +0x1E4 when it is neither 0 nor 100; *t0 = that * byte +0x1CC * 0.05,
// less half the signed byte +0x1E2 in units of 0.0254 when it is not 0 (bounded so the sum keeps 0.0254, and the result
// at least 0.0127); *a2, returned, = byte +0x1CA * 0.0254 * 0.05 plus *t0 before that adjustment.
GT_FUNCTION(0x089514A4u, func_089514A4, Void, (Game &game, u32 a0, u32 a1, u32 total_out, u32 base_out, u32 part_out)) {
    const u32 entry = a1 + a0;
    const float inch = std::bit_cast<float>(0x3CD013A9u), twentieth = std::bit_cast<float>(0x3D4CCCCDu);
    const u32 steps = u8_at(game, entry + 0x1C8u) * 5u;
    const float units = steps == 0u ? 10.0f : static_cast<float>(static_cast<s32>(steps));
    const float base = hot::psp_mul(units, std::bit_cast<float>(0x3A83126Fu));
    put_float(game, base_out, base);
    const float width = static_cast<float>(u8_at(game, entry + 0x1CCu));
    const float extra = hot::psp_mul(hot::psp_mul(static_cast<float>(u8_at(game, entry + 0x1CAu)), inch), twentieth);
    const float part = hot::psp_mul(hot::psp_mul(base, width), twentieth);
    put_float(game, part_out, part);
    put_float(game, total_out, extra + part);
    const auto shift = s8_at(game, entry + 0x1E2u);
    if (shift != 0) {
        float half = hot::psp_mul(hot::psp_mul(static_cast<float>(shift), inch), 0.5f);
        if (extra + half < inch) half = inch - extra;
        const float floor = std::bit_cast<float>(0x3C5013A9u);
        const float adjusted = float_at(game, part_out) - half;
        put_float(game, part_out, adjusted < floor ? floor : adjusted);
    }
    const u32 percent = u8_at(game, entry + 0x1E4u);
    if (percent != 0u && percent != 100u)
        put_float(game, base_out, hot::psp_mul(float_at(game, base_out), static_cast<float>(static_cast<s32>(percent)) / 100.0f));
}

// Templates of their families (the members are the batch 150 rows below).
GT_FUNCTION(0x089518F4u, func_089518F4, Void, (Game &game, u32 a0, u32 a1)) {
    put16(game, a0 + 0u, static_cast<u16>(a1));
}

// Batch 150 rows (tools.family_rows).
GT_FUNCTION(0x08951904u, func_08951904, Void, (Game &game, u32 a0, u32 a1)) {
    put16(game, a0 + 2u, static_cast<u16>(a1));
}

// 0x08951914 (a0 = object): the halfword at +0 gets 1 through 0x089518F4, then a tail call of 0x08951904 sets the one at +2.
GT_FUNCTION(0x08951914u, func_08951914, Void, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    func_089518F4(game, a0, 1u);
    frame.close();
    func_08951904(game, a0, 1u);
}

// 0x08951944 (a0 = output record, a1 = parameter bytes): decodes the parameter block into the record.
//   +0 / +4 / +8       flag byte and two durations: 0 / 1.0f / 1.0f when byte 3 or 4 is zero or byte 4 is 100,
//                      else 1 and byte 4 / byte 5 over 100.0f (byte 5 zero repeats the byte 4 value).
//   +0xC..+0x14        flag byte = 1 when byte 2 and the halfword at byte 0 are non-zero; byte 0 / 1000.0f and
//                      byte 1 * 0.027777778f in that case, else 0 / 0.
//   +0x18, +0x1C..     boolean "any of bytes 6, 7, 8" and three of them * 0.01f.
//   +0x28..+0x3C       byte 9 as a word, byte 0xC as a word, bytes 0xA/0xB/0xD/0xE * 0.01f.
//   +0x40..+0x4C       byte 0x2E != 0 and bytes 0x2F/0x30/0x31 as floats.
//   +0x50..+0x60       byte 0x33 != 0 && byte 0x32 < byte 0x33; 0x32 and 0x33 * 10 * 0.2777778f; 0x34 and 0x35
//                      * 10 * 0.1f.
//   +0x64..+0x6C       byte 0x3A < byte 0x3B and both * 10 * 0.2777778f.
//   +0x70..+0x9C       two passes of two 12-byte angle blocks: the signed halfwords at 0x3C/0x40/0x44 and
//                      0x48/0x4C/0x50 of a1 + 2 * i, * pi/180, at a0 + 4 * i (stride 4, each pass fills 0x14 bytes).
//   +0xA0..+0xAC       byte 0xD of the table at 0x08CDE230, 15 * its byte 0x1CF * pi/180, and bytes 0x10/0x11
//                      (each != 0) as two booleans.
//   +0xAC..+0x10C      two passes of a fixed 10-field block (bytes 0x14..0x26 * 0.01f, stride 8 and 4); bytes
//                      0x28 and 0x2A of a1 + i: 0 writes 0 / 0 / 0 at +0xFC (byte, stride 1) / +0x100 / +0x108, else 1 at
//                      +0xFC and (below 100: * 0.01f, else 1.0f) at +0x100, and at +0x108 the same for byte 0x2A, the
//                      +0x28 value when byte 0x2A is zero and 1.0f when it is 100 or more.
// v0 is the byte 0x2A of the last pass (0 when that pass's byte 0x28 or 0x2A was zero), v1 the last "below 100" test
// (1 unless that byte 0x2A was 100 or more). No frame and no callee.
GT_FUNCTION(0x08951944u, func_08951944, Void, (Game &game, u32 out, u32 in)) {
    const float kOne = std::bit_cast<float>(0x3F800000u);              // 1.0f
    const float kHundredth = std::bit_cast<float>(0x3C23D70Au);        // 0.01f, the asm's own rounding
    const float kTenth = std::bit_cast<float>(0x3DCCCCCDu);            // 0.1f
    const float kThirtySixth = std::bit_cast<float>(0x3CE38E3Au);      // 0.027777778f (one ulp over 1/36)
    const float kTenThirtySixths = std::bit_cast<float>(0x3E8E38E4u);  // 0.2777778f
    const float kRadians = std::bit_cast<float>(0x3C8EFA35u);          // 0.017453292f

    bool scaled = false;
    if (u8_at(game, in + 3u) != 0u) {
        const u32 fourth = u8_at(game, in + 4u);
        if (fourth != 0u && fourth != 100u) {
            const float per_hundred = static_cast<float>(fourth) / 100.0f;
            put8(game, out, 1u);
            put_float(game, out + 4u, per_hundred);
            const u32 fifth = u8_at(game, in + 5u);
            // Byte 5 zero leaves the byte 4 value in $f1: the same number is stored at +8.
            put_float(game, out + 8u, fifth != 0u ? static_cast<float>(fifth) / 100.0f : per_hundred);
            scaled = true;
        }
    }
    if (!scaled) {
        put8(game, out, 0u);
        put_float(game, out + 4u, kOne);
        put_float(game, out + 8u, kOne);
    }

    if (u8_at(game, in + 2u) != 0u && u16_at(game, in) != 0u) {
        put8(game, out + 0xCu, 1u);
        put_float(game, out + 0x10u, static_cast<float>(u8_at(game, in)) / 1000.0f);
        put_float(game, out + 0x14u, static_cast<float>(u8_at(game, in + 1u)) * kThirtySixth);
    } else {
        put8(game, out + 0xCu, 0u);
        put(game, out + 0x10u, 0u);
        put(game, out + 0x14u, 0u);
    }

    put8(game, out + 0x18u, 0u);
    put(game, out + 0x1Cu, 0u);
    put(game, out + 0x20u, 0u);
    put(game, out + 0x24u, 0u);
    for (u32 index = 0u; index < 3u; ++index) {
        const u32 factor = u8_at(game, in + 6u + index);
        if (factor == 0u) continue;
        put8(game, out + 0x18u, 1u);
        put_float(game, out + 0x1Cu + 4u * index, static_cast<float>(factor) * kHundredth);
    }

    put(game, out + 0x28u, u8_at(game, in + 9u));
    put_float(game, out + 0x2Cu, static_cast<float>(u8_at(game, in + 0xAu)) * kHundredth);
    put_float(game, out + 0x30u, static_cast<float>(u8_at(game, in + 0xBu)) * kHundredth);
    put(game, out + 0x34u, u8_at(game, in + 0xCu));
    put_float(game, out + 0x38u, static_cast<float>(u8_at(game, in + 0xDu)) * kHundredth);
    put_float(game, out + 0x3Cu, static_cast<float>(u8_at(game, in + 0xEu)) * kHundredth);
    put8(game, out + 0x40u, u8_at(game, in + 0x2Eu) != 0u ? 1u : 0u);
    put_float(game, out + 0x44u, static_cast<float>(u8_at(game, in + 0x2Fu)));
    put_float(game, out + 0x48u, static_cast<float>(u8_at(game, in + 0x30u)));
    put_float(game, out + 0x4Cu, static_cast<float>(u8_at(game, in + 0x31u)));
    put_float(game, out + 0x5Cu, static_cast<float>(u8_at(game, in + 0x34u) * 10u) * kTenth);
    put_float(game, out + 0x60u, static_cast<float>(u8_at(game, in + 0x35u) * 10u) * kTenth);

    const u32 high = u8_at(game, in + 0x33u);
    const u32 low = u8_at(game, in + 0x32u);
    put8(game, out + 0x50u, high != 0u && low < high ? 1u : 0u);
    put_float(game, out + 0x54u, static_cast<float>(low * 10u) * kTenThirtySixths);
    put_float(game, out + 0x58u, static_cast<float>(high * 10u) * kTenThirtySixths);

    // First angle pass: a3 starts at a1 and moves 2 bytes per pass, a2 at a0 and 4 bytes per pass.
    for (u32 index = 0u; index < 2u; ++index) {
        const u32 source = in + 2u * index;
        const u32 target = out + 4u * index;
        put_float(game, target + 0x70u, static_cast<float>(s16_at(game, source + 0x3Cu)) * kRadians);
        put_float(game, target + 0x78u, static_cast<float>(s16_at(game, source + 0x40u)) * kRadians);
        put_float(game, target + 0x80u, static_cast<float>(s16_at(game, source + 0x44u)) * kRadians);
    }

    put8(game, out + 0x64u, 1u);
    const u32 before = u8_at(game, in + 0x3Au);
    const u32 after = u8_at(game, in + 0x3Bu);
    if (!(before < after)) put8(game, out + 0x64u, 0u);
    put_float(game, out + 0x68u, static_cast<float>(before * 10u) * kTenThirtySixths);
    put_float(game, out + 0x6Cu, static_cast<float>(after * 10u) * kTenThirtySixths);

    // Second angle pass: the same shape with the halfwords at 0x48 / 0x4C / 0x50 into 0x88 / 0x90 / 0x98.
    for (u32 index = 0u; index < 2u; ++index) {
        const u32 source = in + 2u * index;
        const u32 target = out + 4u * index;
        put_float(game, target + 0x88u, static_cast<float>(s16_at(game, source + 0x48u)) * kRadians);
        put_float(game, target + 0x90u, static_cast<float>(s16_at(game, source + 0x4Cu)) * kRadians);
        put_float(game, target + 0x98u, static_cast<float>(s16_at(game, source + 0x50u)) * kRadians);
    }

    constexpr u32 kTable = 0x08CDE230u;
    put(game, out + 0xA0u, u8_at(game, kTable + 0xDu));
    put_float(game, out + 0xA4u, static_cast<float>(u8_at(game, kTable + 0x1CFu) * 15u) * kRadians);
    put8(game, out + 0xA8u, u8_at(game, in + 0x10u) != 0u ? 1u : 0u);
    put8(game, out + 0xA9u, u8_at(game, in + 0x11u) != 0u ? 1u : 0u);

    // The two final passes: t0 (the +0xFC byte) moves 1 byte per pass, a2 (the fields) 4 bytes, so each pass writes the
    // 0xAC..0xF4 block 8 bytes apart and its own flag byte.
    for (u32 index = 0u; index < 2u; ++index) {
        const u32 source = in + index;
        const u32 target = out + 4u * index;
        float scale = kOne;
        constexpr u32 kSourceOffsets[10] = {0x14u, 0x16u, 0x18u, 0x1Au, 0x1Cu, 0x1Eu, 0x20u, 0x22u, 0x24u, 0x26u};
        for (u32 field = 0u; field < 10u; ++field) {
            put_float(game, target + 0xACu + 8u * field,
                      static_cast<float>(u8_at(game, source + kSourceOffsets[field])) * kHundredth);
        }
        const u32 first = u8_at(game, source + 0x28u);
        if (first == 0u) {
            put8(game, out + 0xFCu + index, 0u);
            put(game, target + 0x100u, 0u);
            put(game, target + 0x108u, 0u);
            continue;
        }
        if (first < 100u) scale = static_cast<float>(first) * kHundredth;
        put8(game, out + 0xFCu + index, 1u);
        put_float(game, target + 0x100u, scale);
        const u32 second = u8_at(game, source + 0x2Au);
        if (second == 0u) {
            put_float(game, target + 0x108u, scale);
        } else if (second < 100u) {
            put_float(game, target + 0x108u, static_cast<float>(second) * kHundredth);
        } else {
            put_float(game, target + 0x108u, kOne);
        }
    }
}

// 0x08951F24: rebuilds a block of tunable globals from the byte configuration at 0x08CDE230; no argument register is read.
// Six factors (100 / (byte * 120), each capped at 1.0) go to the six-float table at 0x08CDE10C, then a set of
// percentage/degree conversions from the same block, two tables filled through 0x08951944 and four tacho/pedal helpers.
GT_FUNCTION(0x08951F24u, func_08951F24, Void, (Game &game)) {
    const Frame original_frame(game, 0x20u);
    constexpr u32 kConfig = 0x08CDE230u;
    constexpr u32 kFactors = 0x08CDE10Cu;
    const float seconds = float_of(0x42700000u);    // 120.0
    const float hundred = float_of(0x42C80000u);    // 100.0
    const float one = float_of(0x3F800000u);        // 1.0
    const float percent = float_of(0x3C23D70Au);    // 0.01
    const float per_tenth = float_of(0x3E8E38E4u);  // 1 / 3.6
    const float degrees = float_of(0x3C8EFA35u);    // pi / 180
    const float tenth = float_of(0x3DCCCCCDu);      // 0.1

    put_float(game, kFactors + 0x00u, hundred / (static_cast<float>(u8_at(game, kConfig + 0x14u)) * seconds));
    put_float(game, kFactors + 0x14u, hundred / (static_cast<float>(u8_at(game, kConfig + 0x19u)) * seconds));
    put_float(game, kFactors + 0x04u, hundred / (static_cast<float>(u8_at(game, kConfig + 0x15u)) * seconds));
    put_float(game, kFactors + 0x08u, hundred / (static_cast<float>(u8_at(game, kConfig + 0x16u)) * seconds));
    put_float(game, kFactors + 0x0Cu, hundred / (static_cast<float>(u8_at(game, kConfig + 0x17u)) * seconds));
    put_float(game, kFactors + 0x10u, hundred / (static_cast<float>(u8_at(game, kConfig + 0x18u)) * seconds));
    for (const u32 slot : {0x00u, 0x04u, 0x08u, 0x0Cu, 0x10u, 0x14u}) {
        if (one < float_at(game, kFactors + slot)) put_float(game, kFactors + slot, one);
    }

    // The speed limits: ten times the byte count, in km/h, with a floor of 2.7777 (10 / 3.6).
    const float floor_speed = float_of(0x4031C71Du);
    const float speed_a = static_cast<float>(u8_at(game, kConfig + 0x1C2u) * 10u) * per_tenth;
    const float speed_b = static_cast<float>(u8_at(game, kConfig + 0x1C3u) * 10u) * per_tenth;
    put_float(game, 0x08CDE108u, static_cast<float>(u8_at(game, kConfig + 0x00u)) * percent);
    put_float(game, 0x08CF3014u, static_cast<float>(u8_at(game, kConfig + 0x1C1u)) * percent);
    put_float(game, 0x08CF2FECu, float_of(0x3DE3C879u));  // 0.1111
    put_float(game, 0x08CF2FECu + 0x04u, float_of(0x3E2AD65Bu));  // 0.1666
    put(game, 0x08CF2FECu + 0x08u, word(game, kFactors + 0x08u));
    put(game, 0x08CF2FECu + 0x0Cu, word(game, kFactors + 0x0Cu));
    put(game, 0x08CF2FECu + 0x10u, word(game, kFactors + 0x10u));
    put(game, 0x08CF2FECu + 0x14u, word(game, kFactors + 0x14u));
    put_float(game, 0x08CF3018u, speed_a < floor_speed ? floor_speed : speed_a);
    put_float(game, 0x08CF3010u, speed_b < floor_speed ? floor_speed : speed_b);

    // A heading in radians (0 leaves a quarter turn there) and three more angles, the first at +0x1C7.
    const float heading = static_cast<float>(u8_at(game, kConfig + 0x1C6u)) * degrees;
    put_float(game, 0x08CF3008u, static_cast<float>(u8_at(game, kConfig + 0x1C4u)) * percent);
    put_float(game, 0x08CF3004u, heading == 0.0f ? float_of(0x3F490FDBu) : heading);
    put_float(game, 0x08CF300Cu, static_cast<float>(u8_at(game, kConfig + 0x1C7u)) * degrees);
    put_float(game, 0x08CF2F90u, static_cast<float>(u8_at(game, 0x08CDE508u + 0x184u)) * tenth);
    put_float(game, 0x08CF2F88u, static_cast<float>(u8_at(game, 0x08CDE508u + 0x181u)) * tenth);
    put_float(game, 0x08CF2F8Cu, static_cast<float>(u8_at(game, 0x08CDE508u + 0x180u)) * tenth);
    func_08951944(game, 0x08CF323Cu, 0x08CDE24Cu);
    func_08951944(game, 0x08CF312Cu, 0x08CDE2A0u);
    func_08951944(game, 0x08CF301Cu, 0x08CDE2F4u);

    put_float(game, 0x08CDE12Cu, static_cast<float>(u8_at(game, kConfig + 0x1D0u)) * degrees);
    put_float(game, 0x08CDE128u, static_cast<float>(u8_at(game, kConfig + 0x1D1u)) * degrees);
    put_float(game, 0x08CDE124u, static_cast<float>(u8_at(game, kConfig + 0x1D2u)) * degrees);
    // Two gears' ratio: 900 / (60 * byte * 8192), or the tiny constant when the byte is 0.
    const u32 teeth_5 = u8_at(game, kConfig + 0x1D5u);
    put_float(game, 0x08CDE104u, teeth_5 == 0u
                                   ? float_of(0x39000000u)
                                   : float_of(0x44610000u) / (static_cast<float>(teeth_5 * 60u) * float_of(0x46000000u)));
    const u32 teeth_6 = u8_at(game, kConfig + 0x1D6u);
    put_float(game, 0x08CDE100u, teeth_6 == 0u
                                   ? float_of(0x39000000u)
                                   : float_of(0x44610000u) / (static_cast<float>(teeth_6 * 60u) * float_of(0x46000000u)));

    put_float(game, 0x08CF2F94u, static_cast<float>(u8_at(game, kConfig + 0x1DDu)) * float_of(0x393702D3u));
    put8(game, 0x08CF2F98u, static_cast<u8>(u8_at(game, kConfig + 0x1DCu)));
    func_08960A48(game, 0x08CF2FDCu, u8_at(game, kConfig + 0x0Eu), u8_at(game, kConfig + 0x0Fu));
    func_08960A48(game, 0x08CF2FCCu, u8_at(game, kConfig + 0x10u), u8_at(game, kConfig + 0x11u));
    func_08960A48(game, 0x08CF2FBCu, u8_at(game, kConfig + 0x12u), u8_at(game, kConfig + 0x13u));
    func_08960A48(game, 0x08CF2FACu, u8_at(game, kConfig + 0x1E0u), u8_at(game, kConfig + 0x1E1u));
    func_08960A48(game, 0x08CF2F9Cu, u8_at(game, kConfig + 0x1E4u), u8_at(game, kConfig + 0x1E5u));
}

// func_089588F0 with other constants:
GT_FUNCTION(0x089525C0u, func_089525C0, Word, (Game &game, u32 a0)) {
    u32 kept_v1 = 0u;
    kept_v1 = word(game, a0 + 0x8u);
    return (u8_at(game, kept_v1 + 0x4u) ^ 6u) == 0u ? 1u : 0u;
}

GT_FUNCTION(0x089525D4u, func_089525D4, Void, (Game &game, u32 a0, u32 a1)) {
    u32 answer = 0u;
    answer = word(game, a0 + 0x8u);
    put8(game, answer + 0x5u, static_cast<u8>(a1));
}

// Field 0x5u of the object at +0x8.
GT_FUNCTION(0x089525E0u, func_089525E0, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0x8u);
    return static_cast<u32>(s8_at(game, object + 0x5u));
}

} // namespace gt::game
