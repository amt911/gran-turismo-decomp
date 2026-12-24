// Structured rewrites of functions from 08ACA438 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08ACA438 {

using namespace gt::game::structured;

// a0 = holder of an object pointer, a1 = buffer, a2 = length: with a null object returns 0x80001002 (v0 = 0, v1 = a0),
// otherwise tail-calls 0x08ACA378(object, [holder+4], buffer, length).
void func_08ACA438(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = argument(ctx, 0);
    const u32 object = word(rt, holder);
    if (object == 0u) {
        give_pair(ctx, 0x80001002u, holder);
        return;
    }
    tail_call(ctx, 0x08ACA378u, {object, word(rt, holder + 4u), argument(ctx, 1), argument(ctx, 2)});
}

// Loops on the record at self(a0) + 0x164: locks it (0x08B344E0), reads flags +0x305 (enabled), +0x306 (stop), +0x304
// (zero flag), probes 0x08C7ADA8(self + 0x1C0) while enabled and not stopping, unlocks (0x08B3457C). When stop is set,
// tail-calls 0x08ACE768(self) after closing the frame; else 0x08ACE7A8(self) if probe >= 1 and zero flag clear, or 0x08B2E2B8(0x1388).
void func_08ACE898(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 record = self + 0x164u;
    {
        GuestFrame frame(ctx, 0x20u);
        for (;;) {
            call(rt, ctx, 0x08B344E0u, {record});
            const u32 enabled = u8_at(rt, self + 0x305u);
            u32 stop = u8_at(rt, self + 0x306u) & 0xFFu;
            const u32 zero_flag = u8_at(rt, self + 0x304u) & 0xFFu;
            u32 idle = 1u;
            if (enabled == 0u) {
                stop = 1u;
            } else if (stop == 0u) {
                call(rt, ctx, 0x08C7ADA8u, {self + 0x1C0u});
                idle = given(ctx) < 1u ? 1u : 0u;
            }
            call(rt, ctx, 0x08B3457Cu, {record});
            if (stop != 0u) break;
            if (idle == 0u && zero_flag == 0u) {
                call(rt, ctx, 0x08ACE7A8u, {self});
            } else {
                call(rt, ctx, 0x08B2E2B8u, {0x1388u});
            }
        }
    }
    tail_call(ctx, 0x08ACE768u, {self});
}

// a0 = self, a1 = 8 name pointers: sizes every named resource, loads them (through a temporary area when memory allows)
// and creates one object per loaded name at self+0x74+4*i. Ends in the unlock tail call 0x08B34B24(self + 4).
void func_08AD0C9C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 names = argument(ctx, 1);
    u32 lock;
    {
        GuestFrame frame(ctx, 0x140u);
        const u32 pointers = frame.at(0x0u);
        const u32 sizes = frame.at(0x20u);
        const u32 vtable = word(rt, self);
        put(rt, frame.at(0x100u), self + 4u);
        call_pointer(rt, ctx, word(rt, vtable + 0x6Cu), {self, names});
        call(rt, ctx, 0x08B34888u, {word(rt, frame.at(0x100u))});
        for (u32 offset = 0u; offset != 0x20u; offset += 4u) {
            put(rt, pointers + offset, 0u);
            put(rt, sizes + offset, 0u);
        }

        u32 total = 0u;
        for (u32 offset = 0u; offset != 0x20u; offset += 4u) {
            const u32 name = word(rt, names + offset);
            if (name == 0u) break;
            if (s8_at(rt, name) == 0) continue;
            call(rt, ctx, 0x08B0EC60u, {frame.at(0x80u), name});
            for (u32 i = 0u; i < 0x24u; ++i) put(rt, frame.at(0x40u) + i * 4u, word(rt, frame.at(0x80u) + i * 4u));
            if (word(rt, frame.at(0x40u)) != 0u) continue;
            const u32 size = (word(rt, frame.at(0x50u)) + 0x7Fu) & ~0x7Fu;
            put(rt, sizes + offset, size);
            total = total + size + 0x80u;
        }

        if (total != 0u) {
            const u32 saved = call(rt, ctx, 0x08B2E0B0u);
            const u32 available = call(rt, ctx, 0x08B35418u);
            u32 reserve = 0u;
            if (total < available) {
                const u32 spare = (available - total) >> 1;
                if (spare != 0u) reserve = call(rt, ctx, guest::malloc, {spare});
            }
            for (u32 offset = 0u; offset != 0x20u; offset += 4u) {
                const u32 name = word(rt, names + offset);
                if (name == 0u) break;
                if (s8_at(rt, name) == 0) continue;
                const u32 size = word(rt, sizes + offset);
                if (size != 0u) {
                    const u32 pointer = call(rt, ctx, 0x08B15490u, {size, 1u});
                    put(rt, pointers + offset, pointer);
                }
            }
            call(rt, ctx, guest::free, {reserve});
            call(rt, ctx, 0x08B2E0A4u, {saved});
        }

        u32 object = self;
        for (u32 offset = 0u; offset != 0x20u; offset += 4u, object += 4u) {
            const u32 name = word(rt, names + offset);
            put(rt, object + 0x74u, 0u);
            if (name == 0u) break;
            if (s8_at(rt, name) == 0) continue;
            const u32 size = word(rt, sizes + offset);
            if (size == 0u) continue;
            call(rt, ctx, 0x08B10170u, {frame.at(0xC0u), name, word(rt, pointers + offset), size, 1u});
            for (u32 i = 0u; i < 0x24u; ++i) put(rt, frame.at(0x40u) + i * 4u, word(rt, frame.at(0xC0u) + i * 4u));
            const u32 created = word(rt, frame.at(0x60u));
            put(rt, object + 0x74u, created);
            if (call(rt, ctx, 0x08AF6CE8u, {created}) == 0u) continue;
            call(rt, ctx, 0x08AF771Cu, {created, 0u});
            call(rt, ctx, 0x08AF7B0Cu, {created, 0xFFFFFFFFu});
        }
        lock = word(rt, frame.at(0x100u));
    }
    tail_call(ctx, 0x08B34B24u, {lock});
}

// Feeds the motion of the object (a0): its target at +0x10 receives +0x1C * +0x20 and +0x1C * +0x24 (0x08AE0520,
// 0x08AE0620), the hook at 0x08CDFA84 with 0.25 * +0x14, then tail-calls 0x08AE06B8(target, +0x18) after closing the frame.
void func_08AD56AC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 target = word(rt, self + 0x10u);
    const float scale = float_at(rt, self + 0x1Cu);
    {
        GuestFrame frame(ctx, 0x20u);
        call(rt, ctx, 0x08AE0520u, {target}, {scale * float_at(rt, self + 0x20u)});
        call(rt, ctx, 0x08AE0620u, {target}, {scale * float_at(rt, self + 0x24u)});
        const u32 hook = word(rt, 0x08CDFA84u);
        call_pointer(rt, ctx, hook, {target}, {float_at(rt, self + 0x14u) * float_of(0x3E800000u)});
    }
    const float final_value = float_at(rt, self + 0x18u);
    call(rt, ctx, 0x08AE06B8u, {target}, {final_value});  // frame closed: the original jumps to it with this f12
    tail_call(ctx, 0x08AE06B8u, {target});
}

// Writes a float at +8 of entry a1 (self a0 + 4 + 16 * a1): the unsigned +8 word of its record (picked by the entry's s8
// at +5) times 1/4096, and, when the byte at self+0x44 is zero, also times a2 (integer) divided by the record's s16 at +0.
void func_08AD7E28(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 entry = self + 0x4u + argument(ctx, 1) * 16u;
    const u32 record = word(rt, self + 0x24u) + static_cast<u32>(s8_at(rt, entry + 5u)) * 16u;
    const u32 raw = word(rt, record + 8u);
    const float numerator = static_cast<float>(signed_of(argument(ctx, 2)));
    float value;
    if (signed_of(raw) < 0) {
        const float halved = static_cast<float>(signed_of((raw >> 1) | (raw & 1u)));
        value = halved + halved;
    } else {
        value = static_cast<float>(signed_of(raw));
    }
    const s32 skip_ratio = s8_at(rt, self + 0x44u);
    give(ctx, static_cast<u32>(skip_ratio));
    const float unit = float_of(0x39800000u);
    const float scaled = value * unit;
    if (skip_ratio != 0) {
        give_float(ctx, scaled);
        put_float(rt, entry + 8u, scaled);
        return;
    }
    const float divisor = static_cast<float>(s16_at(rt, record));
    const float result = scaled * (numerator / divisor);
    give_float(ctx, result);
    put_float(rt, entry + 8u, result);
}

// a0 = self, a1 = table, a2 = index (8-byte entries), a3 = argument: copies entry words +0xC and +0x10 to self+0x28 and
// self+0x24, runs 0x08AD7CA0(self + 4, entry) and 0x08AD7CA0(self + 0x14, entry), then tail-calls 0x08AD8308(self, a3).
void func_08AD8334(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 table = argument(ctx, 1);
    const u32 entry = table + argument(ctx, 2) * 8u;
    const u32 argument_value = argument(ctx, 3);
    {
        GuestFrame frame(ctx, 0x20u);
        put(rt, self + 0x28u, word(rt, entry + 0xCu));
        put(rt, self + 0x24u, word(rt, entry + 0x10u));
        for (u32 i = 0u; i < 2u; ++i) call(rt, ctx, 0x08AD7CA0u, {self + 4u + i * 0x10u, entry});
    }
    tail_call(ctx, 0x08AD8308u, {self, argument_value});
}

} // namespace st_08ACA438
} // namespace gt::game

GT_DECOMP(0x08ACA438u, gt::game::st_08ACA438::func_08ACA438, gt::ReturnKind::Word);
GT_DECOMP(0x08ACE898u, gt::game::st_08ACA438::func_08ACE898, gt::ReturnKind::Word);
GT_DECOMP(0x08AD0C9Cu, gt::game::st_08ACA438::func_08AD0C9C, gt::ReturnKind::Word);
GT_DECOMP(0x08AD56ACu, gt::game::st_08ACA438::func_08AD56AC, gt::ReturnKind::Word);
GT_DECOMP(0x08AD7E28u, gt::game::st_08ACA438::func_08AD7E28, gt::ReturnKind::Word);
GT_DECOMP(0x08AD8334u, gt::game::st_08ACA438::func_08AD8334, gt::ReturnKind::Word);
