// Structured rewrites of functions from 08941784 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0893.hpp"
#include "gt/functions/0894.hpp"
#include "gt/functions/0895.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// a0 = object. Calls 0x0894A520(object) and stores (f(+0x6DC) * f(+0x6F8) * 4.0) / f0 at +0x6C0 of word(object + 8).
GT_FUNCTION(0x0894A5BCu, func_0894A5BC, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 owner = word(game, self + 8u);
    const float divisor = func_0894A520(game, self);
    const float scale = float_at(game, owner + 0x6DCu);
    const float factor = float_at(game, owner + 0x6F8u);
    float result = psp_mul(scale, factor);
    result = psp_mul(result, 4.0f);
    result = result / divisor;
    put_float(game, owner + 0x6C0u, result);
}

// a0 = object, a1 = second object. Takes a value from 0x0894D048(object, -1, 1) (or -1 for a null object) into
// 0x089466A0(second, value, 1), runs 0x0895FE28(object) and a chain of plug-in initialisers, and tail-calls 0x0893BA0C.
GT_FUNCTION(0x0894D114u, func_0894D114, Void, (Game &game, u32 a0, u32 a1)) {
    const u32 object = a0, second = a1;
    {
        Frame frame(game, 0x10u);
        if (object != 0u) {
            const u32 value = func_0894D048(game, object);
            func_089466A0(game, second, value, 0x1u);
        } else {
            func_089466A0(game, second, 0xFFFFFFFFu, 0x1u);
        }
        func_0895FE28(game, object);
        func_089594D8(game);
        func_0894E678(game);
        func_0895EEF8(game, 0x08CF35F0u, 0x08CDE700u, 0x4u, 0x2u);
        func_08958354(game);
        func_08954898(game);
        func_089513D8(game);
        func_0895871C(game);
        func_0895B454(game);
        func_089455E0(game);
        func_08954F2C(game);
        func_08951F24(game);
    }
    func_0893BA0C(game);
}

// (world, i, a, b, source, tint, colour) -> whether car i was loaded: checks i < world->count and the slot from
// 0x0894CF40, binds it (0x089555B4), copies the setup, completes it (0x08957478) and builds it (0x089408D0) with the tint.
GT_FUNCTION(0x0894D2E0u, func_0894D2E0, Void, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6)) {
    const u32 world = a0, i = a1;
    const u32 a = a2, b = a3;
    const u32 source = a4, tint = a5, colour = a6;
    Frame frame(game, 0x6D0u);
    if (!(signed_of(i) < signed_of(word(game, world + 8u)))) {
        return;
    }
    const u32 slot = func_0894CF40(game, world, i);
    if (word(game, slot + 4u) == 0u) {
        return;
    }
    put(game, slot + 8u, 0u);
    const u32 index = colour != 0u ? u8_at(game, colour + 1u) : 255u;
    const u32 kind = func_0894D2C0(game, a);
    const u32 car = func_0894CFF8(game, world, i);
    func_089555B4(game, car, world, i);
    const u32 setup = frame.at(16u);
    for (u32 k = 0u; k < 1680u; k += 4u) put(game, setup + k, word(game, source + k));
    const u32 base = func_0894D048(game, world);
    func_08957478(game, setup, index, base);
    func_0894BF50(game, frame.at(0u));
    if (tint != 0u) {
        for (u32 k = 0u; k < 16u; ++k) put8(game, frame.at(k), u8_at(game, tint + k));
    }
    func_089408D0(game, car, setup, kind, b, i, frame.at(0u), 0u, index);
}

// a0 = object, state record = word(object + 8). Raises the limit at record + 0x534 from the manager's count through
// 0x0894F514, returns 0 when bit 2 of byte(record + 7) is clear or the signed byte +3 / byte +0xE is non-zero, else raises
// the limit from a quadratic in the record fields. Returns word(object) in v0.
GT_FUNCTION(0x0894FCA8u, func_0894FCA8, Void, (Game &game, u32 object)) {
    Frame frame(game, 0x20u);
    const u32 base = word(game, object);
    const u32 record = word(game, object + 8u);
    const u32 manager = word(game, base + 0x10u);
    if (manager != 0u) {
        const u32 count = call_virtual(game, manager, 0x20u, {manager, u8_at(game, record)}).v0;
        if (signed_of(count) > 0) {
            const float f1 = func_0894F514(game, object, psp_mul(static_cast<float>(signed_of(count)), float_of(0x3E8E38E4u)));
            if (f1 < float_at(game, record + 0x534u)) {
                const bool flag_a = s8_at(game, record + 0x510u) == 0;
                const bool flag_b = u8_at(game, record + 0x5F8u) == 0;
                if (flag_a != flag_b) put_float(game, record + 0x534u, f1);
            }
        }
    }
    if ((u8_at(game, record + 7u) & 2u) == 0u) {
        return;
    }
    const s32 signed_3 = s8_at(game, record + 3u);
    if (signed_3 != 0) {
        return;
    }
    const u32 byte_e = u8_at(game, record + 0xEu);
    if (byte_e != 0u) {
        return;
    }
    const float f5 = func_0894F514(game, object, float_at(game, record + 0x6C4u));
    const u32 owner = word(game, object);
    const float level = float_at(game, record + 0x6C0u);
    const float share = float_at(game, record + 0x538u);
    float linear = float_at(game, owner + 0x3B0u);
    const float level_sq = psp_mul(level, level);
    linear = psp_mul(linear, share);
    const float quadratic = float_at(game, owner + 0x3ACu);
    float value = float_at(game, owner + 0x3A8u);
    const float curved = psp_mul(quadratic, level_sq);
    value = value - linear;
    value = value + curved;
    if (1.0f < value) {
        value = 1.0f;
    } else if (value < 0.0f) {
        value = 0.0f;
    }
    const float result = psp_mul(value, f5);
    if (float_at(game, record + 0x530u) < result) put_float(game, record + 0x534u, result);
}

} // namespace gt::game
