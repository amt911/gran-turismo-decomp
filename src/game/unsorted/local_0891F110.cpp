// Functions that share the helpers of this file.
#include "gt/functions/088D.hpp"
#include "gt/functions/0891.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

namespace {

void put_matrix(Runtime &rt, u32 at, float x, float y, float z) {
    put_float(rt, at + 0x00u, 1.0f);
    put_float(rt, at + 0x04u, 0.0f);
    put_float(rt, at + 0x08u, 0.0f);
    put_float(rt, at + 0x0Cu, 0.0f);
    put_float(rt, at + 0x10u, 0.0f);
    put_float(rt, at + 0x14u, 1.0f);
    put_float(rt, at + 0x18u, 0.0f);
    put_float(rt, at + 0x1Cu, 0.0f);
    put_float(rt, at + 0x20u, 0.0f);
    put_float(rt, at + 0x24u, 0.0f);
    put_float(rt, at + 0x28u, 1.0f);
    put_float(rt, at + 0x2Cu, 0.0f);
    put_float(rt, at + 0x30u, x);
    put_float(rt, at + 0x34u, y);
    put_float(rt, at + 0x38u, z);
    put_float(rt, at + 0x3Cu, 1.0f);
}

} // namespace

// 0x0891F110 (a0 = entity, a1 = the asset object the index is resolved on, a2 = a step record: a float at +0 and a signed
// word at +0xC, a3 = an index, signed): advances the entity's phase counter (+0x23C) through 0..3 with the height at
// +0x238 as the timer, blends the two table rows the phase picks out of 0x08CF27B4 (7 floats each) by a 0..1 factor, writes
// them to +0x21C..+0x234 and rebuilds the entity's transform at +0x10 from the referenced node's own two vectors. When the
// index does not resolve, the transform row at +0x1E4 is cleared instead. Both exits leave v0 = entity + 0x1E4 (the row
// the asm loads into v0 before the stores) and, on the node path, v1 = the row at +0x50 it copied there.
GT_FUNCTION(0x0891F110u, func_0891F110, Word, (Game &game, u32 self, u32 owner, u32 source, s32 index)) {
    Frame frame(game, 0x140u);
    const float blend = float_at(game, source);
    const float radians = std::bit_cast<float>(0x3C8EFA35u);  // degrees to radians
    const u32 row_a = self + 0x1F8u;
    const u32 row_b = self + 0x204u;
    const u32 row_c = self + 0x210u;

    const s32 steps = static_cast<s32>(word(game, source + 0xCu));
    put_float(game, self + 0x238u, float_at(game, self + 0x238u) + static_cast<float>(steps));
    func_08B28DE4(game, row_a, -10.0f, 2.0f);
    func_08B28DE4(game, row_b, 180.0f, 2.0f);
    func_08B28DE4(game, row_c, 4.0f, 1.0f);
    func_08B28F50(game, row_a, blend, 3.0f);
    func_08B28F50(game, row_b, blend, 2.0f);
    func_08B28F50(game, row_c, blend, 2.0f);

    // The phase: 0 starts at the bottom (a factor of the 180-unit ramp), 1 and 2 sit on one table row each, 3 hands over to
    // the node's own state (0x089281E4) or sits on the last row.
    float factor = 0.0f;
    u32 previous = 0u;
    u32 current = 1u;
    const u32 phase = word(game, self + 0x23Cu);
    if (phase == 0u) {
        const float height = float_at(game, self + 0x238u);
        factor = height / 180.0f;
        if (180.0f <= height) {
            put(game, self + 0x23Cu, 1u);
            put(game, self + 0x240u, 0u);
        }
        if (1.0f < factor) factor = 1.0f;
    } else if (phase == 1u) {
        if (word(game, self + 0x240u) == 0u) {
            put(game, self + 0x240u, 1u);
            put8(game, self + 0xC0u, 1u);
        }
        if (240.0f <= float_at(game, self + 0x238u)) {
            put(game, self + 0x23Cu, 2u);
            put(game, self + 0x240u, 0u);
        }
        previous = 1u;
        current = 1u;
    } else if (phase == 2u) {
        if (word(game, self + 0x240u) == 0u) {
            put(game, self + 0x240u, 1u);
            put8(game, self + 0xC0u, 1u);
        }
        if (300.0f <= float_at(game, self + 0x238u)) {
            put(game, self + 0x23Cu, 3u);
            put(game, self + 0x240u, 0u);
        }
        previous = 2u;
        current = 2u;
    } else if (phase == 3u) {
        if (word(game, self + 0x240u) == 0u) {
            put(game, self + 0x240u, 1u);
            put8(game, self + 0xC0u, 1u);
        }
        const u32 node = word(game, self + 0x1E0u);
        if (u8_at(game, node + 0x1FBCu) == 0u && u8_at(game, node + 0x1FBDu) == 0u) {
            func_089281E4(game, node, 0u);
            put(game, self + 0x23Cu, word(game, self + 0x23Cu) + 1u);
            put(game, self + 0x240u, 0u);
        } else if (420.0f <= float_at(game, self + 0x238u)) {
            func_089281E4(game, node, 3u);
            put(game, self + 0x23Cu, word(game, self + 0x23Cu) + 1u);
            put(game, self + 0x240u, 0u);
            previous = 3u;
            current = 3u;
        } else {
            previous = 3u;
            current = 3u;
        }
    } else if (1.0f < factor) {
        factor = 1.0f;
    }

    // The blend of the two 28-byte table rows, then the seven results into the entity.
    const u32 table = 0x08CF27B4u;
    func_0891C7C4(game, frame.at(0x20), self, table + previous * 28u, table + current * 28u, factor);
    put_float(game, self + 0x21Cu, float_at(game, frame.at(0x20)));
    put_float(game, self + 0x220u, float_at(game, frame.at(0x24)));
    put_float(game, self + 0x224u, float_at(game, frame.at(0x28)));
    put_float(game, self + 0x228u, float_at(game, frame.at(0x2C)));
    put_float(game, self + 0x22Cu, float_at(game, frame.at(0x30)));
    put_float(game, self + 0x230u, float_at(game, frame.at(0x34)));
    put_float(game, self + 0x234u, float_at(game, frame.at(0x38)));
    func_08B4E648(game, self + 0x10u);
    func_08B4E648(game, frame.at(0x40));
    func_08B4E648(game, frame.at(0x80));

    if (index >= 0 && func_088DC90C(game, owner, static_cast<u32>(index)) == 1u) {
        const u32 node = func_088DCD90(game, owner, static_cast<u32>(index));
        if (node != 0u) {
            // The node's two vectors: +0 is the translation row, +0x10 the three angles. a1 is handed on as the index the
            // two resolutions above were given (neither callee writes it).
            const u32 index_value = static_cast<u32>(index);
            const u32 origin = call_virtual(game, node, 0x38u, {node, index_value}).v0;
            put_float(game, frame.at(0x00), float_at(game, origin));
            put_float(game, frame.at(0x04), float_at(game, origin + 4u));
            put_float(game, frame.at(0x08), float_at(game, origin + 8u));
            put_float(game, frame.at(0x0C), float_at(game, origin + 0xCu));
            const u32 angles = call_virtual(game, node, 0x3Cu, {node, index_value}).v0;
            put_float(game, frame.at(0x10), float_at(game, angles));
            put_float(game, frame.at(0x14), float_at(game, angles + 4u));
            put_float(game, frame.at(0x18), float_at(game, angles + 8u));
            put_float(game, frame.at(0x1C), float_at(game, angles + 0xCu));

            put_matrix(game, frame.at(0xC0), float_at(game, frame.at(0x00)), float_at(game, frame.at(0x04)),
                       float_at(game, frame.at(0x08)));
            func_08B4E9D4(game, frame.at(0x40), frame.at(0xC0));
            func_08B4F3B0(game, frame.at(0x40), float_at(game, frame.at(0x14)));
            func_08B4F2E4(game, frame.at(0x40), float_at(game, frame.at(0x10)));
            func_08B4F47C(game, frame.at(0x40), -float_at(game, frame.at(0x18)));
            func_08B4F3B0(game, frame.at(0x80), float_at(game, self + 0x22Cu) * radians);
            func_08B4F2E4(game, frame.at(0x80), float_at(game, self + 0x228u) * radians);
            put_matrix(game, frame.at(0xC0), float_at(game, self + 0x21Cu), float_at(game, self + 0x220u),
                       float_at(game, self + 0x224u));
            func_08B4E9D4(game, frame.at(0x80), frame.at(0xC0));
            func_08B4E9D4(game, self + 0x10u, frame.at(0x40));
            func_08B4E9D4(game, self + 0x10u, frame.at(0x80));

            // The transform's last row becomes the position row at +0x1E4 and +0x50, the two angles the Y and X rotation.
            put_float(game, self + 0x1E4u, float_at(game, self + 0x40u));
            put_float(game, self + 0x1E8u, float_at(game, self + 0x44u));
            put_float(game, self + 0x1ECu, float_at(game, self + 0x48u));
            put_float(game, self + 0x1F0u, float_at(game, self + 0x4Cu));
            put_float(game, self + 0x50u, float_at(game, self + 0x1E4u));
            put_float(game, self + 0x54u, float_at(game, self + 0x1E8u));
            put_float(game, self + 0x58u, float_at(game, self + 0x1ECu));
            put_float(game, self + 0x5Cu, float_at(game, self + 0x1F0u));
            put_float(game, self + 0x60u, float_at(game, self + 0x228u) * radians);
            put_float(game, self + 0x64u, float_at(game, self + 0x22Cu) * radians);
            put(game, self + 0x6Cu, 0u);
            put(game, self + 0x68u, 0u);
            return self + 0x1E4u;
        }
    }
    // No node: clear the position row (the asm zeroes +0x1E4, +0x1F0, +0x1E8 and +0x1EC in that order).
    put(game, self + 0x1E4u, 0u);
    put(game, self + 0x1F0u, 0u);
    put(game, self + 0x1E8u, 0u);
    put(game, self + 0x1ECu, 0u);
    return self + 0x1E4u;
}

} // namespace gt::game
