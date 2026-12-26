// Functions that share the helpers of this file.
#include "gt/functions/0896.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/game/typed.hpp"

#include <bit>
#include <cmath>

namespace gt::game {

using namespace structured;

namespace {

inline float psp_add(float a, float b) {
    if (std::isinf(a) && std::isinf(b) && std::signbit(a) != std::signbit(b)) return std::bit_cast<float>(0x7FC00000u);
    return a + b;
}
inline float psp_sub(float a, float b) {
    if (std::isinf(a) && std::isinf(b) && std::signbit(a) == std::signbit(b)) return std::bit_cast<float>(0x7FC00000u);
    return a - b;
}

} // namespace

// Steps the direction countdown at self+0xCC while positive, updating the four floats at self+0xB0 from the
// direction selected by bytes self+0xC8 and self+0xCA, and handles the flags at self+0xC9/0xCB.
// With bit 18 of self+0x60 set, copies or scales self+0xB0 into self+0xD0 and reports changes to func_0896A9C4.
GT_FUNCTION(0x089C2554u, func_089C2554, Word, (Game &game, u32 self, u32 argument)) {
    const float kSixtieth = std::bit_cast<float>(0x3C888889u);
    Frame frame(game, 0x80u);
    const u32 forward = self + 0x80u;
    const u32 backward = self + 0x90u;
    const u32 state = self + 0xB0u;
    u32 changed = 0u;
    if ((word(game, self + 0x60u) & 0x80000u) == 0u) {
        const float before = float_at(game, self + 0xCCu);
        const float added = psp_add(before, func_089A8E8C(game, argument));
        put_float(game, self + 0xCCu, added);
        const auto differences = [&](u32 at, u32 from, u32 to) {
            put_float(game, at, psp_sub(float_at(game, from), float_at(game, to)));
            put_float(game, at + 4u, psp_sub(float_at(game, from + 4u), float_at(game, to + 4u)));
            put_float(game, at + 8u, psp_sub(float_at(game, from + 8u), float_at(game, to + 8u)));
            put_float(game, at + 0xCu, psp_sub(float_at(game, from + 0xCu), float_at(game, to + 0xCu)));
        };
        for (;;) {
            const float remaining = float_at(game, self + 0xCCu);
            if (!(0.0f < remaining)) break;
            put_float(game, self + 0xCCu, psp_sub(remaining, kSixtieth));
            if (u8_at(game, self + 0xC8u) != 0u) {
                if (u8_at(game, self + 0xCAu) != 0u) {
                    differences(frame.at(0x30u), backward, forward);
                    func_089C2024(game, state, backward, frame.at(0x30u), float_at(game, self + 0xC4u));
                    func_089C1FDC(game, self + 0xC0u, self + 0xA0u,
                                   psp_sub(float_at(game, self + 0xA0u), 1.0f), float_at(game, self + 0xC4u));
                } else {
                    func_089C1F00(game, state, backward, float_at(game, self + 0xC4u));
                    func_089C1EAC(game, self + 0xC0u, self + 0xA0u, float_at(game, self + 0xC4u));
                }
                if (float_at(game, state) == float_at(game, backward) &&
                    float_at(game, state + 4u) == float_at(game, backward + 4u) &&
                    float_at(game, state + 8u) == float_at(game, backward + 8u) &&
                    float_at(game, state + 0xCu) == float_at(game, backward + 0xCu) &&
                    float_at(game, self + 0xC0u) == float_at(game, self + 0xA0u))
                    changed = 1u;
            } else {
                if (u8_at(game, self + 0xCAu) != 0u) {
                    differences(frame.at(0x20u), forward, backward);
                    func_089C2024(game, state, forward, frame.at(0x20u), float_at(game, self + 0xC4u));
                    put_float(game, frame.at(4u), 1.0f);
                    func_089C1FDC(game, self + 0xC0u, frame.at(4u),
                                   psp_sub(1.0f, float_at(game, self + 0xA0u)), float_at(game, self + 0xC4u));
                } else {
                    func_089C1F00(game, state, forward, float_at(game, self + 0xC4u));
                    put_float(game, frame.at(0u), 1.0f);
                    func_089C1EAC(game, self + 0xC0u, frame.at(0u), float_at(game, self + 0xC4u));
                }
                if (float_at(game, state) == float_at(game, forward) &&
                    float_at(game, state + 4u) == float_at(game, forward + 4u) &&
                    float_at(game, state + 8u) == float_at(game, forward + 8u) &&
                    float_at(game, state + 0xCu) == float_at(game, forward + 0xCu) &&
                    float_at(game, self + 0xC0u) == 1.0f)
                    changed = 1u;
            }
        }
        put_float(game, self + 0xCCu, 0.0f);
        if (changed != 0u) {
            if (u8_at(game, self + 0xC9u) == 0u) {
                changed = 1u;
            } else if (u8_at(game, self + 0xCBu) == 0u) {
                call_virtual(game, self, 0x19Cu, {self});
                changed = 0u;
            } else {
                func_08A0F16C(game, self);
                changed = 0u;
            }
        }
    }
    if ((word(game, self + 0x60u) & 0x40000u) == 0u) return 1u;
    const u32 vector = frame.at(0x40u);
    const u32 stored = self + 0xD0u;
    if (float_at(game, self + 0xC0u) == 1.0f) {
        put_float(game, vector, float_at(game, state));
        put_float(game, vector + 4u, float_at(game, state + 4u));
        put_float(game, vector + 8u, float_at(game, state + 8u));
        put_float(game, vector + 0xCu, float_at(game, state + 0xCu));
    } else {
        func_089B30A8(game, vector, state, float_at(game, self + 0xC0u));
    }
    if (!(float_at(game, stored) == float_at(game, vector) &&
          float_at(game, stored + 4u) == float_at(game, vector + 4u) &&
          float_at(game, stored + 8u) == float_at(game, vector + 8u) &&
          float_at(game, stored + 0xCu) == float_at(game, vector + 0xCu))) {
        if (stored != vector) {
            put_float(game, stored + 0xCu, float_at(game, vector + 0xCu));
            put_float(game, stored, float_at(game, vector));
            put_float(game, stored + 4u, float_at(game, vector + 4u));
            put_float(game, stored + 8u, float_at(game, vector + 8u));
        }
        put_float(game, frame.at(0x14u), float_at(game, vector));
        put_float(game, frame.at(0x10u), float_at(game, vector + 4u));
        put_float(game, frame.at(0xCu), float_at(game, vector + 8u));
        put_float(game, frame.at(8u), float_at(game, vector + 0xCu));
        func_0896A9C4(game, word(game, self + 0x78u), frame.at(0x14u), frame.at(0x10u), frame.at(0xCu), frame.at(8u));
    }
    return changed;
}

} // namespace gt::game
