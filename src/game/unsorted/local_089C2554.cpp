// Functions that share the helpers of this file.
#include "gt/types/089C.hpp"
#include "gt/types/shared.hpp"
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
GT_FUNCTION(0x089C2554u, func_089C2554, Word, (Game &game, Ptr<Object_089C172C> self, Ptr<Object_08809BB0_1> argument)) {
    const float kSixtieth = std::bit_cast<float>(0x3C888889u);
    Frame frame(game, 0x80u);
    const Ptr<Object_089C1A1C_1> forward = address_of(self->f80);
    const Ptr<Object_089C1A1C_1> backward = address_of(self->f90);
    const Ptr<Vector4> state = address_of(self->fB0);
    u32 changed = 0u;
    if ((self->f60 & 0x80000u) == 0u) {
        const float before = self->fCC;
        const float added = psp_add(before, func_089A8E8C(game, argument));
        self->fCC = added;
        const auto differences = [&](Ptr<Vector4> at, Ptr<Vector4> from, Ptr<Vector4> to) {
            at->x = psp_sub(from->x, to->x);
            at->y = psp_sub(from->y, to->y);
            at->z = psp_sub(from->z, to->z);
            at->w = psp_sub(from->w, to->w);
        };
        for (;;) {
            const float remaining = self->fCC;
            if (!(0.0f < remaining)) break;
            self->fCC = psp_sub(remaining, kSixtieth);
            if (self->fC8 != 0u) {
                if (self->fCA != 0u) {
                    differences(frame.at(0x30u), pointer_cast<Vector4>(backward), pointer_cast<Vector4>(forward));
                    func_089C2024(game, state, pointer_cast<Vector4>(backward), frame.at(0x30u), self->fC4);
                    func_089C1FDC(game, address_of(self->fC0), address_of(self->fA0), psp_sub(self->fA0, 1.0f), self->fC4);
                } else {
                    func_089C1F00(game, state, pointer_cast<Vector4>(backward), self->fC4);
                    func_089C1EAC(game, address_of(self->fC0), address_of(self->fA0), self->fC4);
                }
                if (state->x == backward->f0 &&
                    state->y == backward->f4 &&
                    state->z == backward->f8 &&
                    state->w == backward->fC &&
                    self->fC0 == self->fA0)
                    changed = 1u;
            } else {
                if (self->fCA != 0u) {
                    differences(frame.at(0x20u), pointer_cast<Vector4>(forward), pointer_cast<Vector4>(backward));
                    func_089C2024(game, state, pointer_cast<Vector4>(forward), frame.at(0x20u), self->fC4);
                    put_float(game, frame.at(4u), 1.0f);
                    func_089C1FDC(game, address_of(self->fC0), frame.at(4u), psp_sub(1.0f, self->fA0), self->fC4);
                } else {
                    func_089C1F00(game, state, pointer_cast<Vector4>(forward), self->fC4);
                    put_float(game, frame.at(0u), 1.0f);
                    func_089C1EAC(game, address_of(self->fC0), frame.at(0u), self->fC4);
                }
                if (state->x == forward->f0 &&
                    state->y == forward->f4 &&
                    state->z == forward->f8 &&
                    state->w == forward->fC &&
                    self->fC0 == 1.0f)
                    changed = 1u;
            }
        }
        self->fCC = 0.0f;
        if (changed != 0u) {
            if (self->fC9 == 0u) {
                changed = 1u;
            } else if (self->fCB == 0u) {
                call_virtual(game, self, 0x19Cu, {self});
                changed = 0u;
            } else {
                func_08A0F16C(game, pointer_cast<Object_089D83F4>(self));
                changed = 0u;
            }
        }
    }
    if ((self->f60 & 0x40000u) == 0u) return 1u;
    const u32 vector = frame.at(0x40u);
    const Ptr<Vector4> stored = address_of(self->fD0);
    if (self->fC0 == 1.0f) {
        put_float(game, vector, state->x);
        put_float(game, vector + 4u, state->y);
        put_float(game, vector + 8u, state->z);
        put_float(game, vector + 0xCu, state->w);
    } else {
        func_089B30A8(game, vector, state, self->fC0);
    }
    if (!(stored->x == float_at(game, vector) &&
          stored->y == float_at(game, vector + 4u) &&
          stored->z == float_at(game, vector + 8u) &&
          stored->w == float_at(game, vector + 0xCu))) {
        if (stored != vector) {
            stored->w = float_at(game, vector + 0xCu);
            stored->x = float_at(game, vector);
            stored->y = float_at(game, vector + 4u);
            stored->z = float_at(game, vector + 8u);
        }
        put_float(game, frame.at(0x14u), float_at(game, vector));
        put_float(game, frame.at(0x10u), float_at(game, vector + 4u));
        put_float(game, frame.at(0xCu), float_at(game, vector + 8u));
        put_float(game, frame.at(8u), float_at(game, vector + 0xCu));
        func_0896A9C4(game, self->f78, frame.at(0x14u), frame.at(0x10u), frame.at(0xCu), frame.at(8u));
    }
    return changed;
}

} // namespace gt::game
