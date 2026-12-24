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

// Rebuilds the vector of 8-byte entries at self+0xC (begin/end at +0xC/+0x10) from the source object at a2 and the element
// vector word(list): resizes the vector (0x08BA9498 shrink, 0x08BA996C grow), calls 0x0888879C(frame), then per entry
// clears or rebuilds it through word(self+0x18) slot 8 and calls the entry's slot 0x1C(entry, list, a). When source is null
// or list's element vector is empty, the vector is simply cleared (0x08BA9498(entries, begin, end)).
void func_08889244(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 list = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    GuestFrame frame(ctx, 0x50u);
    const u32 entries = self + 0xCu;
    if (source != 0u) {
        const u32 vector = word(rt, list);
        give(ctx, vector);
        if (signed_of(word(rt, vector + 4u) - word(rt, vector)) >> 4 != 0) {
            const u32 wanted = call_virtual(rt, ctx, source, 8u, {source});
            const u32 begin = word(rt, entries);
            put(rt, frame.at(0u), 0u);
            put(rt, frame.at(4u), 0u);
            const bool shrinks = wanted < static_cast<u32>(signed_of(word(rt, entries + 4u) - begin) >> 3);
            give(ctx, shrinks ? 1u : 0u);
            if (shrinks) {
                call(rt, ctx, 0x08BA9498u, {entries, begin + wanted * 8u, word(rt, entries + 4u), begin});
            } else {
                const u32 last = word(rt, entries + 4u);
                call(rt, ctx, 0x08BA996Cu, {entries, last, wanted - static_cast<u32>(signed_of(last - begin) >> 3), frame.at(0u)});
            }
            call(rt, ctx, 0x0888879Cu, {frame.at(0u)});
            if (signed_of(wanted) <= 0) return;
            for (u32 index = 0u; index != wanted; ++index) {
                const u32 base = word(rt, entries);
                const u32 entry = base + index * 8u;
                u32 a = call_virtual(rt, ctx, source, 0x1Cu, {source, index, base});
                const u32 holder = call_virtual(rt, ctx, source, 0x18u, {source, index});
                s32 b = -1;
                if (holder != 0u) b = signed_of(call_virtual(rt, ctx, holder, 8u, {holder}));
                if (word(rt, entry) != 0u) {
                    if (a == 0u || call_virtual(rt, ctx, a, 0x24u, {a}) != 0u) {
                        const u32 old_block = word(rt, entry + 4u);
                        put(rt, entry, 0u);
                        put(rt, entry + 4u, 0u);
                        release_block(rt, ctx, old_block);
                        continue;
                    }
                    const u32 existing = word(rt, entry);
                    if (existing != 0u) {
                        call_virtual(rt, ctx, existing, 0x1Cu, {existing, list, a});
                        continue;
                    }
                }
                if (a == 0u || b < 0) continue;
                const u32 vector = word(rt, list);
                const u32 first = word(rt, vector);
                const bool in_range = b < (signed_of(word(rt, vector + 4u) - first) >> 4);
                give(ctx, in_range ? 1u : 0u);
                if (!in_range) continue;
                const u32 maker = word(rt, self + 0x18u);
                const u32 table = word(rt, maker);
                give(ctx, table);
                call(rt, ctx, word(rt, table + 8u),
                     {frame.at(8u), maker, a, first + static_cast<u32>(b) * 16u, vector + 0xCu});
                const u32 made = word(rt, frame.at(8u));
                const u32 old_block = word(rt, entry + 4u);
                u32 block = word(rt, frame.at(0xCu));
                put(rt, entry, made);
                put(rt, frame.at(0x10u), entry + 4u);
                give(ctx, old_block);
                if (block != old_block) {
                    retain_block(rt, ctx, block);
                    const u32 slot = word(rt, frame.at(0x10u));
                    give(ctx, slot);
                    release_block(rt, ctx, word(rt, slot));
                    put(rt, word(rt, frame.at(0x10u)), block);
                    block = word(rt, frame.at(0xCu));
                }
                release_block(rt, ctx, block);
                const u32 target = word(rt, entry);
                if (target != 0u) call_virtual(rt, ctx, target, 0x1Cu, {target, list, a});
            }
            return;
        }
    }
    call(rt, ctx, 0x08BA9498u, {entries, word(rt, entries), word(rt, entries + 4u)});
}

} // namespace st_088705D4_r322
} // namespace gt::game

GT_DECOMP(0x088705D4u, gt::game::st_088705D4_r322::func_088705D4, gt::ReturnKind::Word);
GT_DECOMP(0x08884BD8u, gt::game::st_088705D4_r322::func_08884BD8, gt::ReturnKind::Word);
GT_DECOMP(0x08889244u, gt::game::st_088705D4_r322::func_08889244, gt::ReturnKind::Word);
