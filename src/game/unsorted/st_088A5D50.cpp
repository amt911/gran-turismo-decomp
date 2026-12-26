// Structured rewrites of functions from 088A5D50 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/088A.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// `object` (a0): allocates a 0x18-byte record, initialises it with 0x0892F820 and keeps it at object+0x4C0; resolves the
// level record object+0x38+384*(s8)(object+8) through 0x08932558 and tail-calls 0x0892FCE0(record, -, low, high).
GT_FUNCTION(0x088A5D50u, func_088A5D50, Void, (Game &game, u32 object)) {
    {
        Frame frame(game, 0x10u);
        const Saved saved(game.rt, game.ctx, frame, {{17u, 0x4u}, {16u, 0x0u}, {31u, 0x8u}});
        const u32 made = static_cast<u32>(func_08B62344(game, 0x18u));
        func_0892F820(game, made);
        put(game, object + 0x4C0u, made);
        const s32 level = s8_at(game, object + 8u);
        const u32 record = object + static_cast<u32>(level) * 384u + 0x38u;
        const u64 both = func_08932558(game, record);
        const u32 low = static_cast<u32>(both);
        const u32 high = static_cast<u32>(both >> 32);
        frame.close();
        func_0892FCE0(game, made, 0u, low, high);
    }
}

// `object` (a0): calls 0x08AF569C(object); returns -1 when it gives 0, else (found - word(object+0x9C)) >> 7 (signed).
GT_FUNCTION(0x088A7C20u, func_088A7C20, Word, (Game &game, u32 object, u32 a1, u32 a2, u32 a3)) {
    Frame frame(game, 0x10u);
    const Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    const u32 found = func_08AF569C(game, object, a1, a2, a3);
    if (found == 0u) {
        return 0xFFFFFFFFu;
    }
    const s32 difference = signed_of(found - word(game, object + 0x9Cu));
    return static_cast<u32>(difference >> 7);
}

// `self` (a0), `value` (a1): when self+0x30 is set and the halfword at +0xE0 of 0x08B03BB4(self+8) is 0x1000,
// tail-calls slot 8 of self+0x30's vtable with (self+0x30, self+0x2C, value); otherwise returns 0 or 0x1000 in v0.
GT_FUNCTION(0x088A7C78u, func_088A7C78, Word, (Game &game, u32 self, u32 value)) {
    if (word(game, self + 0x30u) == 0u) {
        return 0u;
    }
    Frame frame(game, 0x10u);
    const Saved saved(game.rt, game.ctx, frame, {{17u, 0x4u}, {16u, 0x0u}, {31u, 0x8u}});
    const u32 entry = func_08B03BB4(game, word(game, self + 8u), value);
    if (s16_at(game, entry + 0xE0u) != 0x1000) {
        return 0x1000u;
    }
    const u32 object = word(game, self + 0x30u);
    const u32 table = word(game, object);
    const u32 method = word(game, table + 8u);
    frame.close();
    low_word_before(game, table);
    return call_address(game, method, {object, word(game, self + 0x2Cu), value}).v0;
}

// `source` (a0), `target` (a1): converts the vector at source (words +4, +8 and float +0x10) through 0x08B4FC34 into a
// frame buffer and stores the four floats at target+4, target, target+0xC and target+8.
GT_FUNCTION(0x088A86BCu, func_088A86BC, Void, (Game &game, u32 source, u32 target)) {
    Frame frame(game, 0x20u);
    const Saved saved(game.rt, game.ctx, frame, {{16u, 0x10u}, {31u, 0x14u}});
    func_08B4FC34(game, frame.at(0u), word(game, source + 4u), word(game, source + 8u), float_at(game, source + 0x10u));
    put_float(game, target + 4u, float_at(game, frame.at(4u)));
    put_float(game, target, float_at(game, frame.at(0u)));
    put_float(game, target + 0xCu, float_at(game, frame.at(0xCu)));
    put_float(game, target + 8u, float_at(game, frame.at(8u)));
}

// `object` (a0), `slot` (a1): blends the 4-float blocks at word(object+4)+0x34 and word(object+8)+0x34 scaled by the
// floats at object+0xC and +0x10 (0x08B4A6A0, 0x08B4A890), writes the result through 0x08BADAA8 and returns 0 in v0
// (1 if any float is non-zero) and the last float read in f0.
GT_FUNCTION(0x088A8710u, func_088A8710, Word, (Game &game, u32 object, u32 slot)) {
    u32 returned = 0u;
    Frame frame(game, 0x60u);
    const Saved saved(game.rt, game.ctx, frame,
                      {{20u, 0x50u}, {31u, 0x4Cu}, {18u, 0x48u}, {17u, 0x44u}, {16u, 0x40u}});
    put(game, frame.at(0x30u), slot);
    const u32 first = word(game, object + 4u);
    const u32 second = word(game, object + 8u);
    const float input_x = float_at(game, object + 0xCu);
    const float input_y = float_at(game, object + 0x10u);
    const u32 vec_a = frame.at(0x10u);
    const u32 vec_b = frame.at(0x0u);
    const u32 pack = frame.at(0x20u);
    for (u32 offset = 0u; offset < 16u; offset += 4u) {
        put_float(game, vec_a + offset, float_at(game, first + 0x34u + offset));
    }
    func_08B4A6A0(game, vec_a, input_x);
    for (u32 offset = 0u; offset < 16u; offset += 4u) {
        put_float(game, vec_b + offset, float_at(game, second + 0x34u + offset));
    }
    func_08B4A6A0(game, vec_b, input_y);
    for (u32 offset = 0u; offset < 16u; offset += 4u) {
        put_float(game, pack + offset, float_at(game, vec_a + offset));
    }
    func_08B4A890(game, pack, pack, vec_b);
    func_08BADAA8(game, frame.at(0x30u), pack);
    const u32 result = word(game, frame.at(0x30u));
    float last = float_at(game, result);
    if (last != 0.0f) {
        return 1u;
    }
    last = float_at(game, result + 4u);
    if (last != 0.0f) {
        return 1u;
    }
    last = float_at(game, result + 8u);
    if (last != 0.0f) {
        return 1u;
    }
    last = float_at(game, result + 0xCu);
    returned = last == 0.0f ? 0u : 1u;
    return returned;
}

// `owner` (a0): if its member at +8 is non-null, tail-calls that member's virtual slot 0x18 with the member as a0.
GT_FUNCTION(0x088A95A4u, func_088A95A4, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 8u);
    if (object == 0u) return object;
    const u32 table = word(game, object);
    low_word_before(game, table);
    return call_address(game, word(game, table + 0x18u), {object}).v0;
}

} // namespace gt::game
