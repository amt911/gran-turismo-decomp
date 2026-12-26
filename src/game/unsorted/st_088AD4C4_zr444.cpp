// Structured rewrites of functions from 088AD4C4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/088A.hpp"
#include "gt/functions/088B.hpp"
#include "gt/functions/088C.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Computes a pair of floats for out from the object (+0x3E0, +0x3E4, current 40-byte entry at +0x284, +0x42C, +0x430), a
// 4-float vector and a further record. Arguments: object, out, vector, record.
GT_FUNCTION(0x088AD4C4u, func_088AD4C4, Void, (Game &game, u32 object, u32 out, u32 vector, u32 record)) {
    Frame frame(game, 0x70u);
    const u32 copy = frame.at(0u), pair = frame.at(8u), turned = frame.at(0x10u), pushed = frame.at(0x18u);
    const u32 quad = frame.at(0x20u);
    const float negated = -float_at(game, object + 0x3E4u);
    const float vector_z = float_at(game, vector + 8u);
    const float vector_y = float_at(game, vector + 4u);
    const float vector_w = float_at(game, vector + 0xCu);
    const float lateral = float_at(game, object + 0x3E0u);
    const float vector_x = float_at(game, vector);
    put_float(game, quad + 8u, vector_z);
    put_float(game, quad + 4u, vector_y);
    put_float(game, quad + 0xCu, vector_w);
    put_float(game, pair + 4u, lateral);
    put_float(game, quad, vector_x);
    put_float(game, pair, negated);
    const float constant = float_at(game, 0x08CDD108u);
      // left in v0 for a callee that does not write it
    func_08B4D0C8(game, quad);
    func_08B4AD90(game, turned, quad, pair);
    u32 index = word(game, object + 0x3E8u);
    const float projected = func_08B4ABEC(game, object + 0x284u + index * 40u, turned);
    const float divisor = float_at(game, object + 0x430u);
    index = word(game, object + 0x3E8u);
    const float scaled = -1.0f / divisor;
    func_088AB868(game, pushed, vector, object + 0x284u + index * 40u);
    const float product = psp_mul(projected, scaled);
    const float inverse = 1.0f / float_at(game, object + 0x42Cu);
    const float along = func_08B4ABCC(game, pushed, pair);
    const float denominator = inverse + psp_mul(product, along);
    float factor = 0.0f;
    if (denominator != 0.0f) {  // a NaN denominator is divided by too
        const float cross = func_08B4ABCC(game, record, pair);
        factor = psp_mul(-(constant + 1.0f), cross) / denominator;
    }
    const float x = float_at(game, pair);
    const float y = float_at(game, pair + 4u);
    put_float(game, copy, x);
    put_float(game, copy + 4u, y);
    func_08B4A560(game, copy, factor);
    const float result_y = float_at(game, copy + 4u);
    const float result_x = float_at(game, copy);
    put_float(game, out + 4u, result_y);
    put_float(game, out, result_x);
}

// Classifies a state from the mode byte at *(self+0x24)+0xF using the flags a1-a3 and angles f12/f13; returns 0, 1 or
// 2, or for another mode possibly the mode byte.
// Mode 2 may query a virtual function and measure an angle (088DF13C, 088BC0C4, 0893C60C) against the thresholds.
GT_FUNCTION(0x088C0DCCu, func_088C0DCC, Word, (Game &game, u32 self, u32 flag_a, u32 flag_b, u32 flag_c, float angle, float angle2)) {
    Frame frame(game, 0x40u);
    const u32 info = word(game, self + 0x24u);
    const u32 mode = u8_at(game, info + 0xFu);
    const float small = float_of(0x3E8E38E4u);
    const float small_neg = float_of(0xBE8E38E4u);
    const float third = float_of(0x3F860A92u);

    if (mode == 1u) {
        u32 result = 1u;  // the mode value is also the default answer (v0 = s4)
        if (angle < angle2) {
            if (float_of(0x3F555556u) < float_at(game, word(game, self + 8u) + 0x6C4u)) {
                result = 0u;
            } else {
                result = 2u;
            }
        } else if (flag_c != 0u) {
            result = 2u;
        }
        return result;
    }
    if (mode == 2u) {
        if (!(float_of(0x3F32B8C2u) <= angle) && !(float_at(game, word(game, self + 8u) + 0x6C4u) <= float_of(0x41055556u))) {
            return 0u;
        }
        if (flag_b == 0u) {
            return 2u;
        }
        const u32 owner = word(game, self + 0x1Cu);
        const u32 answer = call_virtual(game, owner, 0x18u, {owner, u8_at(game, info + 0x10u)}).v0;
        if (answer != 0u) {
            const u32 first = word(game, self + 0xCu);
            const u32 second = word(game, self + 0x10u);
            const u32 holder = word(game, self + 0x1Cu);
            const u32 byte0 = u8_at(game, info + 0x10u);
            const u32 byte1 = u8_at(game, info + 0x11u);
            const u32 values = func_088DF13C(game, first, second);
            const float measured_angle = func_088BC0C4(game, holder, byte0, byte1, 0u, float_at(game, values));
            const u32 model = word(game, self + 8u);
            put_float(game, frame.at(4u), measured_angle);
            put_float(game, frame.at(0u), float_at(game, model + 0x704u));
            const float measured = func_0893C60C(game, frame.at(4u), frame.at(0u));
            put_float(game, frame.at(4u), measured);
            if (measured < 0.0f) put_float(game, frame.at(4u), -measured);
            const float magnitude = float_at(game, frame.at(4u));
            if (third < magnitude) {
                return 1u;
            }
        }
        const float limit = float_at(game, word(game, self + 8u) + 0x6C4u);
        if (!(small <= limit) && !(limit <= small_neg)) {
            return 1u;
        }
        if (flag_a != 0u) {
            return 1u;
        }
        if (third < angle) {
            return 1u;
        }
        return 2u;
    }
    if (angle2 <= angle) {
        return 2u;
    }
    if (flag_a != 0u) {
        return 1u;
    }
    if (flag_b != 0u) {
        const float limit = float_at(game, word(game, self + 8u) + 0x6C4u);
        if (!(small <= limit) && !(limit <= small_neg)) {
            return 1u;
        }
    }
    if (flag_c != 0u && !(angle <= float_of(0x3F490FDBu))) {
        return 2u;
    }
    return mode;
}

} // namespace gt::game
