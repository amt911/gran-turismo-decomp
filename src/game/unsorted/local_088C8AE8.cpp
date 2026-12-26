// Functions that share the helpers of this file.
#include "gt/functions/088C.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"

#include <cmath>

namespace gt::game {

using namespace structured;

namespace {

void copy3(Runtime &rt, u32 to, u32 from) {
    put_float(rt, to, float_at(rt, from));
    put_float(rt, to + 4u, float_at(rt, from + 4u));
    put_float(rt, to + 8u, float_at(rt, from + 8u));
}

bool push_vertex(Runtime &rt, u32 self, u32 from) {
    const s32 index = static_cast<s32>(word(rt, self + 0xACCu));
    if (index >= 0x8C) return false;
    const u32 entry = self + 0x250u + static_cast<u32>(index) * 12u;
    put(rt, self + 0xACCu, static_cast<u32>(index + 1));
    put_float(rt, entry + 4u, float_at(rt, from));
    put_float(rt, entry + 8u, float_at(rt, from + 4u));
    put_float(rt, entry + 12u, float_at(rt, from + 8u));
    return true;
}

s32 trunc_w_s(float value) {
    if (value < -2147483648.0f) return static_cast<s32>(0x80000000u);  // Allegrex saturates both ways
    if (!(value < 2147483648.0f)) return 0x7FFFFFFF;
    return static_cast<s32>(value);
}

} // namespace

// 0x088C8AE8 (a0 = object, f12 = first sample, f13 = last sample, void): walks the samples in 5-unit bands (0x40A00000) from f12 to
// f13. The band's two ends come from 088D32E0 (which of the object's quality modes 088D2C30 answers yes for decides the
// mode: 9/2/6 for the band start, 8/1/6 for the rest — the first mode query of each pair stores its own code first, so a
// refused query leaves the default 6 there). Each band's four corner points are subtracted pairwise (08B4AA68, in place),
// the lengths are the roots of three 08B4A720 dot products (the first two land in f21 / f22, the third scales the
// normalisation), the two directions are normalised (08B4A5E8) and 088C896C emits the pair; the vertices land in the
// table at +0x250 in 12-byte steps while the count at +0xACC stays under 0x8C. The band count is
// max(1, trunc((f13 - f12) / 5)) at +0xAC8, the row count max(1, trunc(sqrt(len) / 5)) at +0xAC4; f20 carries the band
// start into the next band and is what the s7 direction is scaled by, as in the asm.
GT_FUNCTION(0x088C8AE8u, func_088C8AE8, Void, (Game &game, u32 self, float start, float end)) {
    constexpr float kStep = 5.0f;  // `lui $at, 0x40A0`
    Frame frame(game, 0xE0u);

    float f20 = end - start;
    if (func_088D2C30(game, word(game, self + 4u), 6u) == 0u) {
        put8(game, self + 8u, 0u);
        return;
    }
    if (f20 < 0.0f) {
        put8(game, self + 8u, 0u);
        return;  // v0 = that query's non-zero answer
    }

    u32 mode_start;
    if (func_088D2C30(game, word(game, self + 4u), 9u) != 0u) {
        mode_start = 9u;
    } else {
        mode_start = func_088D2C30(game, word(game, self + 4u), 2u) == 0u ? 6u : 2u;
    }
    u32 mode_rest = 8u;
    if (func_088D2C30(game, word(game, self + 4u), 8u) == 0u) {
        mode_rest = func_088D2C30(game, word(game, self + 4u), 1u) == 0u ? 6u : 1u;
    }

    const s32 bands = trunc_w_s(f20 / kStep);
    if (bands > 0) {
        put(game, self + 0xAC8u, static_cast<u32>(bands));
    } else {
        put(game, self + 0xAC8u, 1u);
    }
    put(game, self + 0xACCu, 0u);
    const s32 band_count = static_cast<s32>(word(game, self + 0xAC8u));
    if (band_count <= 0) return;

    u32 band = 0;
    for (;;) {
        f20 = start + static_cast<float>(static_cast<s32>(band)) * kStep;
        if (end < f20) f20 = end;
        const float pos_a = f20;
        float pos_b = f20 + kStep;
        if (end < pos_b) pos_b = end;

        func_088D32E0(game, frame.at(0x18u), word(game, self + 4u), mode_start, pos_a);
        func_088D32E0(game, frame.at(0x24u), word(game, self + 4u), mode_start, pos_b);
        func_088D32E0(game, frame.at(0x30u), word(game, self + 4u), mode_rest, pos_a);
        func_088D32E0(game, frame.at(0x3Cu), word(game, self + 4u), mode_rest, pos_b);

        copy3(game, frame.at(0x48u), frame.at(0x30u));
        func_08B4AA68(game, frame.at(0x48u), frame.at(0x48u), frame.at(0x18u));
        copy3(game, frame.at(0x54u), frame.at(0x3Cu));
        func_08B4AA68(game, frame.at(0x54u), frame.at(0x54u), frame.at(0x24u));

        const float length_sq_a = func_08B4A720(game, frame.at(0x48u));
        const float length_sq_b = func_08B4A720(game, frame.at(0x54u));
        const float length_sq_c = func_08B4A720(game, frame.at(0x48u));
        const float length_a = std::sqrt(length_sq_a);  // f21
        const float length_b = std::sqrt(length_sq_b);  // f22
        func_08B4A5E8(game, frame.at(0x48u), 1.0f / std::sqrt(length_sq_c));
        const float length_sq_d = func_08B4A720(game, frame.at(0x54u));
        func_08B4A5E8(game, frame.at(0x54u), 1.0f / std::sqrt(length_sq_d));

        const s32 rows = trunc_w_s(length_a / kStep);
        if (rows > 0) {
            put(game, self + 0xAC4u, static_cast<u32>(rows));
        } else {
            put(game, self + 0xAC4u, 1u);
        }

        if (static_cast<s32>(word(game, self + 0xAC4u)) >= 0) {
            u32 row = 0;
            for (;;) {
                for (u32 column = 0; column < 2u; ++column) {
                    const float limit = static_cast<float>(static_cast<s32>(row + column)) * kStep;
                    // f12 (the first direction's factor) is the smaller of the two, and f20 -- the band start the second
                    // direction is scaled by -- is set to f22 by the plain `bc1t`'s delay slot, then clamped by f1.
                    const float scale = length_a < limit ? length_a : limit;
                    f20 = length_b;
                    if (!(length_b < limit)) f20 = limit;

                    copy3(game, frame.at(0x0Cu), frame.at(0x48u));
                    func_08B4A5E8(game, frame.at(0x0Cu), scale);
                    copy3(game, frame.at(0x60u), frame.at(0x18u));
                    func_08B4AA34(game, frame.at(0x60u), frame.at(0x60u), frame.at(0x0Cu));
                    copy3(game, frame.at(0x00u), frame.at(0x54u));
                    func_08B4A5E8(game, frame.at(0x00u), f20);
                    copy3(game, frame.at(0x6Cu), frame.at(0x24u));
                    func_08B4AA34(game, frame.at(0x6Cu), frame.at(0x6Cu), frame.at(0x00u));
                    func_088C896C(game, self, frame.at(0x60u));
                    func_088C896C(game, self, frame.at(0x6Cu));
                    // A full table skips the second vertex and both go on with the next column.
                    if (push_vertex(game, self, frame.at(0x60u))) push_vertex(game, self, frame.at(0x6Cu));
                }
                row += 1u;
                if (static_cast<s32>(word(game, self + 0xAC4u)) >= static_cast<s32>(row)) continue;
                break;
            }
        }
        // The band's closing edges: one from the 0x3C corner and three from the 0x24 one, each skipped once the table is
        // full (the first two leave the whole band, the last two only the rest of the tail).
        if (push_vertex(game, self, frame.at(0x3Cu)) && push_vertex(game, self, frame.at(0x24u)) &&
            push_vertex(game, self, frame.at(0x24u))) {
            push_vertex(game, self, frame.at(0x24u));
        }

        band += 1u;
        if (static_cast<s32>(band) < static_cast<s32>(word(game, self + 0xAC8u))) continue;
        break;
    }
      // the loop's last `slt` answer
}

} // namespace gt::game
