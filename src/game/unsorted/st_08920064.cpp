// Structured rewrites of functions from 08920064 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/088D.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08920064 {

using namespace gt::game::structured;

namespace {

// A virtual call that answers with a float: `object->vtable[slot / 4](arguments...)`.
static float virtual_float_750(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments,
                               std::initializer_list<float> floats = {}) {
    return call_float(rt, ctx, word(rt, word(rt, object) + slot), arguments, floats);
}

} // namespace

} // namespace st_08920064
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08920064;

// Arguments: a1 = an object, a2 = an index. When the index is not negative and 0x088DC90C(object, index) answers 1, goes on
// into 0x088DCD90(object, index); otherwise returns 0.
GT_FUNCTION(0x08920064u, func_08920064, Word, (Game &game, u32, u32 object, u32 index)) {
    bool forward = false;
    {
        Frame frame(game, 0x10u);
        if (signed_of(index) >= 0) forward = func_088DC90C(game, object, index) == 1u;
    }
    if (forward) {
        return func_088DCD90(game, object, index);
    } else {
        return 0u;
    }
}

// Arguments: a0 = the owner, a1 = a kind. Without an object at owner+0x244 returns 0. Kinds 0x1A-0x1D, 0x1F and 0x20 ask that
// object (virtual +0xC0) and return whether the answer is nonzero; every other kind returns 1.
GT_FUNCTION(0x089200F4u, func_089200F4, Word, (Game &game, u32 owner, u32 kind)) {
    Frame frame(game, 0x10u);
    const u32 object = word(game, owner + 0x244u);
    if (object == 0u) {
        return 0u;
    }
    if (kind - 0x1Au < 4u || kind == 0x1Fu || kind == 0x20u) {
        const u32 answer = call_virtual(game, object, 0xC0u, {object}).v0;
        return answer != 0u ? 1u : 0u;
    }
    return 1u;
}

// Dead zone: f12 = value, f13 = gain, f14 = result inside the zone, f15 = half width of the zone. Outside it returns the
// excess over the edge, rescaled by 1 / (1 - width), times the gain.
GT_FUNCTION(0x089202A0u, func_089202A0, Float, (Game &, float value, float gain, float inside, float width)) {
    float excess;
    if (value < -width) {
        excess = width + value;
    } else if (width < value) {
        excess = value - width;
    } else {
        return inside;
    }
    return psp_mul(psp_mul(excess, 1.0f / (1.0f - width)), gain);
}

// Calls 0x08921944(1, 0xFFFF).
GT_FUNCTION(0x089219DCu, func_089219DC, Word, (Game &game)) {
    return func_08921944(game, 1u, 0xFFFFu);
}

// Fills the record a0 for the owner a1 and the kind a2, and returns the record. +0..+0x14 are six floats, +0x18 a scale,
// +0x1C a flags word; they come from the owner's object at +0x244 (virtual +0xC8) or from defaults.
GT_FUNCTION(0x08921AF0u, func_08921AF0, Void, (Game &game, u32 record, u32 owner, u32 kind)) {
    Frame frame(game, 0x40u);
    const u32 default_flags = word(game, 0x08C8A87Cu);
    for (u32 offset = 0u; offset < 0x18u; offset += 4u) put(game, record + offset, 0u);
    put_float(game, record + 0x18u, 50.0f);
    put(game, record + 0x1Cu, default_flags);
    put(game, record + 0x18u, word(game, owner + 0x1F8u));
    const u32 state = func_0892074C(game, owner, kind);
    const bool known_kind = signed_of(kind) < 30;
    if (state == 1u) {
        if (known_kind) {
            const u32 object = word(game, owner + 0x244u);
            const u32 shape = frame.at(0u);
            call_virtual(game, object, 0xC8u, {shape, object, kind});
            const u32 scale = word(game, shape + 0x18u);
            const u32 third = word(game, shape + 8u);
            const u32 fourth = word(game, shape + 0xCu);
            const u32 fifth = word(game, shape + 0x10u);
            const u32 sixth = word(game, shape + 0x14u);
            const u32 first = word(game, shape);
            const u32 second = word(game, shape + 4u);
            put(game, record + 8u, third);
            put(game, record + 4u, second);
            put(game, record + 0xCu, fourth);
            put(game, record, first);
            put(game, record + 0x14u, sixth);
            put(game, record + 0x10u, fifth);
            put(game, record + 0x18u, scale);
            if (kind == 6u) {
                const float height = float_at(game, record + 8u);
                const float side = float_at(game, record + 4u);
                put_float(game, record + 0xCu, -0.1f);
                put_float(game, record + 8u, height + 3.4f);
                put_float(game, record + 4u, side + 0.8f);
            }
            if (float_at(game, record + 0x18u) <= 0.0f) put(game, record + 0x18u, word(game, owner + 0x1F8u));
        }
    } else if (known_kind) {
        if (func_089200F4(game, owner, kind) == 1u) {
            put_float(game, record + 4u, 1.0f);
            put(game, record + 0x1Cu, (default_flags & ~1u) | 0x14u);
            put(game, record, 0u);
            put(game, record + 8u, 0u);
        }
    }
}

// Forwards to 0x08922DF4 with the member at a0+0x200 as the second argument.
GT_FUNCTION(0x08922EB0u, func_08922EB0, Word, (Game &game, u32 object)) {
    return func_08922DF4(game, object, object + 0x200u);
}

// Clears the bits of the mask a1 in the words +0x30 and +0x38 of the object a0; returns the new +0x30.
GT_FUNCTION(0x08925BCCu, func_08925BCC, Void, (Game &game, u32 object, u32 a1)) {
    const u32 kept = ~a1;
    const u32 low = word(game, object + 0x30u) & kept;
    const u32 high = word(game, object + 0x38u) & kept;
    put(game, object + 0x38u, high);
    put(game, object + 0x30u, low);
}

// Calls 0x08B2213C(element, a1, index) for the current element (0x268 bytes each, array at a0+4, index at a0+0xC).
GT_FUNCTION(0x08925CA0u, func_08925CA0, Word, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x10u);
    const u32 base = word(game, self + 4u);
    const u32 index = word(game, self + 0xCu);
    return func_08B2213C(game, base + index * 0x268u, a1);
}

// Returns the low byte of 0x08B21410(part+0xF4, a1, part, index), where part is at +0x60 of the current element (0x268 bytes
// each, array at a0+4, index at a0+0xC).
GT_FUNCTION(0x08925CD4u, func_08925CD4, Word, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x10u);
    const u32 base = word(game, self + 4u);
    const u32 index = word(game, self + 0xCu);
    const u32 part = word(game, base + index * 0x268u + 0x60u);
    const u32 result = func_08B21410(game, word(game, part + 0xF4u), a1);
    return result & 0xFFu;
}

// Calls 0x08926454(1, 0xFFFF).
GT_FUNCTION(0x0892647Cu, func_0892647C, Word, (Game &game)) {
    return func_08926454(game, 1u, 0xFFFFu);
}

// Adds one to the counter at 0x08CF28BC and returns the value it had.
GT_FUNCTION(0x08927128u, func_08927128, Word, (Game &game)) {
    const u32 before = word(game, 0x08CF28BCu);
    put(game, 0x08CF28BCu, before + 1u);
    return before;
}

} // namespace gt::game
