// Structured rewrites of functions from 08876188 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0888.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08876188 {

using namespace gt::game::structured;

// Validates a replay header (a0 = record, or 0; big-endian words, magic "RPLY"): 1 when its stored values match the
// ones the game computes now, 0 otherwise or for a null record.
void func_0888FC28(Runtime &rt, AllegrexContext &ctx) {
    const u32 record = argument(ctx, 0);
    GuestFrame frame(ctx, 0x40u);
    const Saved saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {19u, 0x1Cu}, {20u, 0x20u},
                                      {21u, 0x24u}, {22u, 0x28u}, {23u, 0x2Cu}, {30u, 0x30u}, {31u, 0x34u}});
    if (record == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 stored_key = word(rt, record + 0xD8u);
    const u32 value_98 = call(rt, ctx, 0x088D4800u);
    const u32 value_9C = call(rt, ctx, 0x0888F390u);
    const u32 value_A8 = call(rt, ctx, 0x08894020u);
    const u32 value_B8 = call(rt, ctx, 0x088A1978u);
    const u32 value_C0 = call(rt, ctx, 0x088A6C78u);
    const u32 value_C4 = call(rt, ctx, 0x088A1954u);
    const u32 value_E4 = call(rt, ctx, 0x088D06A4u);
    const u32 value_C8 = call(rt, ctx, 0x08898874u, {__builtin_bswap32(stored_key)});
    const u32 value_D0 = call(rt, ctx, 0x088975C8u);
    put(rt, frame.at(4u), value_D0);
    const u32 value_D4 = call(rt, ctx, 0x08898230u);
    put(rt, frame.at(0u), value_D4);
    const auto field = [&](u32 offset) { return __builtin_bswap32(word(rt, record + offset)); };
    u32 valid = 0u;
    if (field(0u) == 0x52504C59u && call(rt, ctx, 0x0888FC14u, {record, 0u}) != 0u &&
        signed_of(call(rt, ctx, 0x088A364Cu, {argument(ctx, 0), 0u})) >= signed_of(field(0x10u)) &&
        value_98 == field(0x98u) && value_9C == field(0x9Cu) && value_A8 == field(0xA8u) &&
        value_B8 == field(0xB8u) && value_C0 == field(0xC0u) && value_C4 == field(0xC4u)) {
        const u32 optional = field(0xE4u);
        if ((optional == 0u || value_E4 == optional) && value_C8 == field(0xC8u) && word(rt, frame.at(4u)) == field(0xD0u) &&
            word(rt, frame.at(0u)) == field(0xD4u)) {
            valid = 1u;
        }
    }
    give(ctx, valid);
}

} // namespace st_08876188
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08876188;

// Destructor of the object at self (a0): first calls 0x08882854(word(self+0xC), word(self+8)), then, when the object
// at self+0x10 is set, calls its vtable slot 0 with (object, word(self+0xC)); clears self+0xC and self+0x10 and stores
// the base vtable 0x08CBF428 at self. Leaves v0 = 0x08CBF428.
GT_FUNCTION(0x08882DC0u, func_08882DC0, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const Saved saved(game.rt, game.ctx, frame, {{16u, 0u}, {17u, 4u}, {31u, 8u}});
    const u32 first = word(game, self + 0xCu);
    const u32 second = word(game, self + 8u);
    put(game, self, 0x08CC1460u);
    func_08882854(game, first, second);
    const u32 object = word(game, self + 0x10u);
    if (object != 0u) {
        call_virtual(game, object, 0u, {object, word(game, self + 0xCu)});
        put(game, self + 0xCu, 0u);
        put(game, self + 0x10u, 0u);
    }
    put(game, self, 0x08CBF428u);
    return 0x08CBF428u;
}

// Builds a 0x13 record in the frame with a 64-bit tick count (low, high) and the millisecond duration (milliseconds /
// 1000.0f), passes it to 0x088D9C70(self+4, low, high, milliseconds, extra), converts the ticks to seconds through
// 0x08B6EF68 (halving first when 0x08B6EE4C says they are not positive) and posts it to 0x088936A4(word(self+0x18)).
GT_FUNCTION(0x0888B980u, func_0888B980, Word, (Game &game, u32 self, u32 low, u32 high, s32 milliseconds, u32 extra)) {
    Frame frame(game, 0xB0u);
    const Saved saved(game.rt, game.ctx, frame, {{16u, 0xA0u}, {17u, 0xA4u}, {18u, 0xA8u}, {31u, 0xACu}});
    const float length = static_cast<float>(milliseconds) / 1000.0f;
    const u32 source = word(game, self + 4u);
    put(game, frame.at(0x10u), extra);
    put(game, frame.at(0xCu), high);
    put(game, frame.at(8u), low);
    put(game, frame.at(0u), 0x13u);
    put_float(game, frame.at(0x14u), length);
    const u64 count = func_088D9C70(game, source);
    float ticks;
    if (static_cast<s32>(func_08B6EE4C(game, static_cast<u32>(count), static_cast<u32>(count >> 32), 0u, 0u)) > 0) {
        ticks = func_08B6EF68(game, static_cast<u32>(count), static_cast<u32>(count >> 32));
    } else {
        // Unsigned 64-bit to float: convert half (keeping the low bit for rounding) and double it.
        const u32 shifted = static_cast<u32>(count) >> 1 | static_cast<u32>(count >> 32) << 31;
        const u32 half_high = static_cast<u32>(count >> 32) >> 1;
        const u32 low_bit = static_cast<u32>(count) & 1u;
        const float half = func_08B6EF68(game, low_bit | shifted, half_high);
        ticks = half + half;
    }
    const float seconds = ticks / 1000.0f;
    const u32 sink = word(game, self + 0x18u);
    put_float(game, frame.at(0x18u), seconds);
    return func_088936A4(game, sink, frame.at(0u));
}

// Per-frame pass over the list self[0x58][0x10] (a0 = self, a1 = flag byte): virtual 0xA8 of self[0xB04] fills four 0x10-byte entries;
// when some entry's first float is above 0, links a stack record into self[0xB88][0x68] and draws each element whose entry is lit.
GT_FUNCTION(0x0889B810u, func_0889B810, Void, (Game &game, u32 self, u32 a1)) {
    const u32 flag = a1 & 0xFFu;
    Frame frame(game, 0xA0u);
    const u32 holder = word(game, self + 0x58u);
    put(game, frame.at(0x50u), flag);
    if (holder == 0u) return;
    const u32 list = word(game, holder + 0x10u);
    if (list == 0u) return;
    const u32 objects = word(game, self + 0xB88u);
    if (objects == 0u) return;
    const u32 entries = frame.at(0xCu);
    for (u32 index = 0u; index < 4u; ++index) {
        const u32 entry = entries + index * 0x10u;
        put(game, entry, 0u);
        put_float(game, entry + 4u, 1.0f);
        put(game, entry + 8u, 0u);
        put8(game, entry + 0xCu, 0u);
    }
    u32 lit = 0u;
    for (u32 index = 0u; index < 4u; ++index) {
        const u32 object = word(game, self + 0xB04u);
        call_virtual(game, object, 0xA8u, {object, entries + index * 0x10u, index});
        if (0.0f < float_at(game, entries + index * 0x10u)) lit = 1u;
    }
    if (lit == 0u) return;
    const u32 owner = word(game, word(game, self + 0xB88u) + 0x68u);
    const u32 record = frame.at(0u);
    put(game, record, 0x08CC2260u);
    put(game, record + 4u, owner);
    put(game, record + 8u, 0u);
    put(game, owner + 4u, record);
    s32 count = s32_at(game, list + 0x38u);
    // The flag is read back from the frame: the calls above can write over it.
    const u32 flag_slot = count > 0 ? self + word(game, frame.at(0x50u)) * 4u : self;
    u32 offset = 0u;
    for (s32 index = 0; index < count; ++index, offset += 0x18u) {
        const u32 entry = entries + (static_cast<u32>(index) & 3u) * 0x10u;
        const float height = float_at(game, entry);
        if (height <= 0.0f) continue;
        const u32 element = word(game, list + 0x3Cu) + offset;
        func_08B569A0(game);
        func_08B56364(game, float_at(game, element), float_at(game, element + 4u), float_at(game, element + 8u));
        const float raw = func_08B66D54(game, float_at(game, element + 0x10u));
        const float angle = psp_mul(raw, 180.0f) / float_of(0x40490FDBu) - 90.0f;
        const float other = func_08B66FBC(game, float_at(game, element + 0xCu), float_at(game, element + 0x14u));
        func_08B5606C(game, psp_mul(other, 180.0f) / float_of(0x40490FDBu));
        float scale;
        if (word(game, frame.at(0x50u)) == 0u) {
            func_08B56128(game, angle);
            func_08B55FB0(game, float_at(game, entry + 8u));
            scale = float_at(game, 0x08CE2FE0u + 8u);
        } else {
            scale = float_at(game, 0x08CE2FE0u + 0xCu);
        }
        const float size = psp_mul(scale, float_at(game, entry + 4u));
        func_08B562E0(game, size, size, size);
        put_float(game, record + 8u, height);
        put_float(game, owner + 0x1Cu, height);
        func_08B54FB8(game, 0x6Du);
        func_08AFA170(game, word(game, self + 0xB88u), word(game, flag_slot + 0xB8Cu), 0u, 0u);
        func_08B58874(game, 0x6Du);
        func_08B56940(game);
        count = s32_at(game, list + 0x38u);
    }
    put(game, owner + 4u, 0u);
    put(game, record, 0x08CC2260u);
    func_08AF86DC(game, record);
}

} // namespace gt::game

GT_DECOMP(0x0888FC28u, gt::game::st_08876188::func_0888FC28, gt::ReturnKind::Word);
