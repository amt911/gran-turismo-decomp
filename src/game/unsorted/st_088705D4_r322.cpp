// Structured rewrites of functions from 088705D4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088705D4_r322 {

using namespace gt::game::structured;

// Per-frame update of the record at self+0xC with the owner at self+8: applies its three pending values and its pending block,
// then advances the angle at record+0x90 by (object's virtual +0x1C) * 0x0886B0F8(owner) * record[0x94] and rotates by it.
void func_088705D4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 object = argument(ctx, 1);
    GuestFrame frame(ctx, 0xD0u);
    const u32 record = word(rt, self + 0xCu);
    const u32 owner = word(rt, self + 8u);
    put(rt, frame.at(0x80u), self + 0xCu);
    const u32 values = frame.at(0u);
    for (u32 i = 0u; i < 3u; ++i) {
        const u32 entry = record + 0xCu * i;
        const u32 pending = u8_at(rt, entry + 0x98u);
        if (pending == 0u) continue;
        const u32 name = word(rt, entry + 0xA0u);
        float value = float_at(rt, entry + 0x9Cu);
        give(ctx, pending);
        if (call(rt, ctx, 0x0886CBE8u, {owner, values, name}) != 0u) value = value + float_at(rt, values + 0x30u + 4u * i);
        put_float(rt, record + 0x30u + 4u * i, value);
        put8(rt, entry + 0x98u, 0u);
    }
    const u32 text = word(rt, record + 0x88u);
    const u32 length = word(rt, text - 0xCu);
    if (length != 0u) {
        give(ctx, length);
        const u32 block = frame.at(0x40u);
        if (call(rt, ctx, 0x0886CBE8u, {owner, block, text}) != 0u) {
            const u32 whole = u8_at(rt, record + 0x8Cu);
            give(ctx, whole);
            if (whole != 0u) {
                const u32 x = word(rt, block + 0x30u);
                const u32 y = word(rt, block + 0x34u);
                const u32 z = word(rt, block + 0x38u);
                const u32 w = word(rt, block + 0x3Cu);
                put(rt, frame.at(4u), y);
                put(rt, frame.at(8u), z);
                put(rt, frame.at(0xCu), w);
                put(rt, frame.at(0u), x);
                put(rt, record + 0x30u, x);
                put(rt, record + 0x34u, word(rt, frame.at(4u)));
                put(rt, record + 0x38u, word(rt, frame.at(8u)));
                put(rt, record + 0x3Cu, word(rt, frame.at(0xCu)));
                call(rt, ctx, 0x08B4E9D4u, {record, record + 0x40u});
            } else {
                call(rt, ctx, 0x08B4E9CCu, {record, block, record + 0x40u});
            }
        }
    }
    const u32 method = word(rt, word(rt, object) + 0x1Cu);
    give(ctx, method);
    const float step = call_float(rt, ctx, method, {object});
    const float factor = call_float(rt, ctx, 0x0886B0F8u, {word(rt, self + 8u)});
    const float amount = psp_mul(step, factor);
    const u32 holder = word(rt, frame.at(0x80u));
    const u32 current = word(rt, holder);
    const float rate = float_at(rt, current + 0x94u);
    float angle = float_at(rt, current + 0x90u);
    if (!(rate == 0.0f)) {
        angle = angle + psp_mul(amount, rate);
        put_float(rt, current + 0x90u, angle);
        if (angle <= -180.0f) {
            do {
                angle = angle + 360.0f;
            } while (angle <= -180.0f);
            put_float(rt, current + 0x90u, angle);
        }
        if (180.0f < angle) {
            do {
                angle = angle - 360.0f;
            } while (180.0f < angle);
            put_float(rt, current + 0x90u, angle);
        }
    }
    give(ctx, holder);
    if (angle == 0.0f) return;
    const u32 x = word(rt, current + 0x30u);
    const u32 y = word(rt, current + 0x34u);
    const u32 z = word(rt, current + 0x38u);
    const u32 w = word(rt, current + 0x3Cu);
    put(rt, frame.at(0u), x);
    put(rt, frame.at(4u), y);
    put(rt, frame.at(8u), z);
    put(rt, frame.at(0xCu), w);
    call(rt, ctx, 0x08B4F174u, {current}, {float_at(rt, current + 0x90u) * float_of(0x3C8EFA35u)});
    put(rt, current + 0x30u, word(rt, frame.at(0u)));
    put(rt, current + 0x34u, word(rt, frame.at(4u)));
    put(rt, current + 0x38u, word(rt, frame.at(8u)));
    put(rt, current + 0x3Cu, word(rt, frame.at(0xCu)));
}

// Stores a float into the object at self+0x44 (+0x1C): the float at self+0x164, or what the +0x50 virtual of the owner at
// self+0x48 leaves in f0 when that owner's +0x14 virtual answers non-zero (arg goes to +0x50); when bit 14 of self+0x78 is
// set, 0x08B6728C runs first with the value and 1.0 and its f0 is stored.
void func_08884BD8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 arg = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    u32 target = word(rt, self + 0x44u);
    if (target == 0u) return;
    bool loaded = true;
    float value = 0.0f;
    const u32 owner = word(rt, self + 0x48u);
    if (owner != 0u) {
        if (call_virtual(rt, ctx, owner, 0x14u, {owner}) != 0u) {
            const u32 owner_again = word(rt, self + 0x48u);
            const u32 method = word(rt, word(rt, owner_again) + 0x50u);
            give(ctx, method);
            value = call_float(rt, ctx, method, {owner_again, arg});
            loaded = false;
        }
        target = word(rt, self + 0x44u);
    }
    if (loaded) {
        value = float_at(rt, self + 0x164u);
        give_float(ctx, value);
    }
    const u32 limited = bit_field(word(rt, self + 0x78u), 14u, 1u);
    give(ctx, limited);
    if (limited != 0u) value = call_float(rt, ctx, 0x08B6728Cu, {}, {value, 1.0f});
    put_float(rt, target + 0x1Cu, value);
}

} // namespace st_088705D4_r322
} // namespace gt::game

GT_DECOMP(0x088705D4u, gt::game::st_088705D4_r322::func_088705D4, gt::ReturnKind::Word);
GT_DECOMP(0x08884BD8u, gt::game::st_088705D4_r322::func_08884BD8, gt::ReturnKind::Word);
