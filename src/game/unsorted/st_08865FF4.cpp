// Structured rewrites of functions from 08865FF4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08865FF4 {

using namespace gt::game::structured;

// Per-frame update of the object in a0: decides from 0x088DE9CC / 0x088D9CCC (and, with byte +0x19, the state of 0x0892BB10)
// whether to run an action and which of two kinds, then reports it to 0x088936A4 when word +0x10 is set.
void func_08865FF4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0xC0u);
    const u32 object = word(rt, self + 8u);
    if (object == 0u) return;
    const u32 enabled = u8_at(rt, self + 0x18u);
    give(ctx, enabled);
    if (enabled == 0u) return;
    const u32 owner = word(rt, self + 4u);
    if (owner == 0u) return;
    const u32 uses_state = u8_at(rt, self + 0x19u);
    give(ctx, uses_state);
    bool run = false;
    u32 kind = 0u;
    if (uses_state != 0u) {
        const u32 state = call(rt, ctx, 0x0892BB10u, {owner});
        const u32 state_flags = word(rt, state + 0x20u);
        const u32 changed = state_flags & (state_flags ^ word(rt, self + 0x1Cu));
        run = bit_field(changed, 7u, 1u) != 0u;
        const u32 state_value = word(rt, state + 0x28u);
        if (run) {
            if (call(rt, ctx, 0x088DE9CCu, {word(rt, self + 8u)}) != 0u) {
                const u32 field_24 = u8_at(rt, self + 0x24u);
                give(ctx, field_24);
                kind = field_24 == 0u ? 1u : 0u;
            } else {
                kind = call(rt, ctx, 0x088D9CCCu, {word(rt, self + 8u)}) != 0u ? 0u : 1u;
            }
        }
        put(rt, self + 0x1Cu, state_flags);
        put(rt, self + 0x20u, state_value);
    } else {
        if (call(rt, ctx, 0x088DE9CCu, {object}) != 0u) {
            const u32 field_24 = u8_at(rt, self + 0x24u);
            give(ctx, field_24);
            run = field_24 != 0u;
        } else {
            run = call(rt, ctx, 0x088D9CCCu, {word(rt, self + 8u)}) != 0u;
        }
        put(rt, self + 0x1Cu, 0u);
        put(rt, self + 0x20u, 0u);
    }
    if (!run) return;
    if (call(rt, ctx, 0x088DA0BCu, {word(rt, self + 8u)}) == 0u) return;
    if (call(rt, ctx, 0x088DE9CCu, {word(rt, self + 8u)}) != 0u) {
        call(rt, ctx, 0x08865F7Cu, {self, kind});
    } else {
        call(rt, ctx, 0x088D7744u, {word(rt, self + 8u), kind});
    }
    const u32 listener = word(rt, self + 0x10u);
    give(ctx, listener);
    if (listener == 0u) return;
    const u32 target = word(rt, self + 8u);
    put8(rt, frame.at(8u), kind);
    put(rt, frame.at(0u), 0u);
    const u32 answer = call(rt, ctx, 0x088DE9CCu, {target});
    const u32 receiver = word(rt, self + 0x10u);
    put8(rt, frame.at(9u), answer);
    call(rt, ctx, 0x088936A4u, {receiver, frame.at(0u)});
}

// a0 = phase, a1 = priority: at priority 0xFFFF, phase 1 jumps to 0x08B28DCC and phase 0 to 0x08B28DC4 for the object at 0x08CE2DCC.
void func_088664B4(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = argument(ctx, 0);
    const u32 priority = argument(ctx, 1);
    give(ctx, 0xFFFFu);
    if (phase == 1u) {
        if (priority == 0xFFFFu) tail_call(ctx, 0x08B28DCCu, {0x08CE2DCCu});
    } else if (phase == 0u) {
        if (priority == 0xFFFFu) tail_call(ctx, 0x08B28DC4u, {0x08CE2DCCu});
    }
}

// a0 = owner, a1 = source object: for each row of the table 0x08893788 returns, asks the source (virtual +0x1C) for the row's
// item, lets the item fill a stack buffer (virtual +0x10) and hands it to 0x088679D4 with the row's float and 0x80-byte cell.
void func_08867D0C(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x40u);
    const u32 table = call(rt, ctx, 0x08893788u, {owner + 0x600u, source});
    const s32 count = s32_at(rt, table + 0x263Cu);
    for (s32 i = 0; i < count; ++i) {
        const u32 row = table + static_cast<u32>(i) * 4u;
        const u32 cell = table + 0x230Cu + static_cast<u32>(i) * 0x80u;
        const u32 key = word(rt, row + 0x22F4u);
        const float amount = float_at(rt, row + 0x22C4u);
        const u32 item = call_virtual(rt, ctx, source, 0x1Cu, {source, key});
        if (item != 0u) {
            const u32 methods = word(rt, item);
            give(ctx, methods);
            call(rt, ctx, word(rt, methods + 0x10u), {item, frame.at(0u)});
            call(rt, ctx, 0x088679D4u, {owner, frame.at(0u), cell}, {50.0f, amount, 1.0f});
        }
    }
}

// Calls 0x08869CCC and 0x08869CE8 with 0 on the member at a0 + 0x1B0, then jumps to 0x08869148(a0).
void func_088691D8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08869CCCu, {self + 0x1B0u, 0u});
        call(rt, ctx, 0x08869CE8u, {self + 0x1B0u, 0u});
    }
    tail_call(ctx, 0x08869148u, {self});
}

// Under the lock of a0, looks up an object by (a1, a2) in the member at +0x1B0 and returns its virtual +0x18, or 0 without one.
void func_088693CC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 first_key = argument(ctx, 1);
    const u32 second_key = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, guest::heap_lock, {self});
    const u32 object = call(rt, ctx, 0x0886A020u, {self + 0x1B0u, first_key, second_key});
    u32 answer = 0u;
    if (object != 0u) answer = call_virtual(rt, ctx, object, 0x18u, {object});
    call(rt, ctx, guest::heap_unlock, {self});
    give(ctx, answer);
}

// a0 = this: resets the member at +0x90, reloads it from the source at +0x1B0 when 0x08869E84 says so, then builds a 0x30-byte
// description of it for 0x089098B8 and passes it to the listener at +0x1C0 (virtual +0x30), refreshed under the lock.
void func_08869514(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 state = self + 0x90u;
    const u32 source = self + 0x1B0u;
    GuestFrame frame(ctx, 0x50u);
    call(rt, ctx, 0x0890B56Cu, {state});
    call(rt, ctx, 0x0890B3D8u, {state});
    if (call(rt, ctx, 0x08869E84u, {source, 0u}) != 0u) {
        const u32 data = call(rt, ctx, 0x08869EC0u, {source, 0u});
        const u32 count = call(rt, ctx, 0x08869ECCu, {source, 0u});
        call(rt, ctx, 0x0890B3E0u, {state, data, 0u}, {1.0f});
        put(rt, state + 0x30u, count);
        if (count != 0u) {
            const u32 has_field_FC = word(rt, state + 0xFCu) != 0u ? 1u : 0u;
            const u32 field_8 = word(rt, state + 8u);
            const u32 field_20 = word(rt, state + 0x20u);
            call(rt, ctx, 0x0890B00Cu, {count, field_20, field_8, data, has_field_FC});
        }
    }
    const u32 field_E0 = word(rt, state + 0xE0u);
    const u32 current = call(rt, ctx, 0x08869ECCu, {source, 0u});
    // All loads come before the first store into the record.
    const u32 field_28 = word(rt, state + 0x28u);
    const u32 field_20 = word(rt, state + 0x20u);
    const u32 field_8 = word(rt, state + 8u);
    const u32 field_10 = word(rt, state + 0x10u);
    const u32 field_18 = word(rt, state + 0x18u);
    put(rt, frame.at(4u), field_20);
    put(rt, frame.at(8u), field_8);
    put(rt, frame.at(0xCu), field_10);
    put(rt, frame.at(0x10u), field_18);
    put(rt, frame.at(0x14u), field_28);
    put(rt, frame.at(0x18u), current);
    put(rt, frame.at(0u), self + 0x1A0u);
    put(rt, frame.at(0x24u), field_E0);
    put(rt, frame.at(0x1Cu), 0u);
    put(rt, frame.at(0x20u), 0u);
    put8(rt, frame.at(0x28u), 0u);
    put(rt, frame.at(0x2Cu), 0u);
    call(rt, ctx, 0x089098B8u, {frame.at(0u), 0u, field_20, field_8, field_10, field_18, field_28});
    const u32 listener = word(rt, self + 0x1C0u);
    call_virtual(rt, ctx, listener, 0x30u, {listener, frame.at(0u)});
    call(rt, ctx, guest::heap_lock, {self});
    const u32 locked_listener = word(rt, self + 0x1C0u);
    call_virtual(rt, ctx, locked_listener, 0x14u, {locked_listener});
    call(rt, ctx, guest::heap_unlock, {self});
    const u32 last_listener = word(rt, self + 0x1C0u);
    call_virtual(rt, ctx, last_listener, 0x30u, {last_listener, 0u});
}

// Jumps to 0x0886B9AC for the member at +0x4238 of the object in word +4 of a0, with 0 and the constant at 0x08C9F654.
void func_08869D58(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, argument(ctx, 0) + 4u);
    tail_call(ctx, 0x0886B9ACu, {object + 0x4238u, 0u, 0x08C9F654u});
}

// a0 = this, a1 = text, a2 = flag byte. With the flag, appends the text to the 128-entry ring (0x84 bytes each) of the object
// in word +4, under its lock, unless the ring is full; without it, jumps to 0x088750C8 for the member at +8.
void func_0886A074(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 text = argument(ctx, 1);
    const u32 flag = argument(ctx, 2) & 0xFFu;
    if (flag == 0u) {
        const u32 member_owner = word(rt, self + 4u);
        tail_call(ctx, 0x088750C8u, {member_owner + 8u, text, 0u});
        return;
    }
    u32 mutex = 0u;
    {
        GuestFrame frame(ctx, 0x20u);
        const u32 owner = word(rt, self + 4u);
        mutex = owner + 0x4210u;
        const u32 ring = owner + 0xCu;
        call(rt, ctx, guest::heap_lock, {mutex});
        const u32 index = u16_at(rt, ring + 0x4200u);
        const u32 read_index = u16_at(rt, ring + 0x4202u);
        const u32 offset = index * 0x84u;
        const u32 entry = ring + offset;
        const u32 next = (index + 1u) & 0x7Fu;
        give(ctx, offset);
        if (read_index != next) {
            give(ctx, 1u);
            put8(rt, entry + 4u, 1u);
            call(rt, ctx, 0x08B7C830u, {entry + 5u, text, 0x7Eu, read_index});
            put(rt, entry, 0u);
            put16(rt, ring + 0x4200u, next);
        }
    }
    tail_call(ctx, guest::heap_unlock, {mutex});
}

// Constructor of the object in a0: vtable 0x08CBF680, a new 0x4244-byte block at +4 and the static instance 0x08D752D8 at +8,
// which is set up on first use (guard byte at 0x08D752D0).
void func_0886A658(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    put(rt, object, 0x08CBF680u);
    const u32 block = call(rt, ctx, 0x08B62344u, {0x4244u});
    call(rt, ctx, 0x0886A5C8u, {block});
    put(rt, object + 4u, block);
    const s32 initialised = s8_at(rt, 0x08D752D0u);
    give(ctx, 0x08D70000u);
    if (initialised == 0) {
        if (call(rt, ctx, 0x08B6441Cu, {0x08D752D0u, 0u}) != 0u) {
            give(ctx, 0x08CBF690u);
            put(rt, 0x08D752D8u, 0x08CBF690u);
            call(rt, ctx, 0x08B64494u, {0x08D752D0u, 0x08D70000u});
        }
    }
    put(rt, object + 8u, 0x08D752D8u);
}

// a0 = this, a1 = index, a2 = value: stores the value in the array at +0x10 and forwards (index, value) to the virtual +0x14
// of each of the eight children at +0x24.
void func_0886A8B8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    const u32 value = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    give(ctx, self + index * 4u);
    put(rt, self + index * 4u + 0x10u, value);
    for (u32 i = 0u; i < 8u; ++i) {
        const u32 child = word(rt, self + 0x24u + i * 4u);
        give(ctx, child);
        if (child != 0u) {
            const u32 methods = word(rt, child);
            give(ctx, methods);
            call(rt, ctx, word(rt, methods + 0x14u), {child, index, value});
        }
    }
}

// a0 = this, a1 = index: removes child `index` (below 8) at +0x24: its virtual +0x14 with (0..2, 0), then 0x0887E1C8, then null.
void func_0886AA0C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    if (index >= 8u) {
        give(ctx, 0u);
        return;
    }
    const u32 slot = self + index * 4u;
    const u32 child = word(rt, slot + 0x24u);
    give(ctx, child);
    if (child != 0u) {
        for (u32 channel = 0u; channel < 3u; ++channel) {
            const u32 object = word(rt, slot + 0x24u);
            call_virtual(rt, ctx, object, 0x14u, {object, channel, 0u});
        }
        call(rt, ctx, 0x0887E1C8u, {word(rt, slot + 0x24u), 0u});
    }
    give(ctx, slot);
    put(rt, slot + 0x24u, 0u);
}

// a0 = this, a1 = flag byte: passes the three parts of the member at +0x1C to this's virtual +8, refreshes +4 and +0x64 from
// that member and stores the flag at +0x20.
void func_0886ADEC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 flag = argument(ctx, 1) & 0xFFu;
    GuestFrame frame(ctx, 0x20u);
    for (u32 i = 0u; i < 3u; ++i) {
        const u32 methods = word(rt, self);
        const u32 member = word(rt, self + 0x1Cu);
        const u32 method = word(rt, methods + 8u);
        give(ctx, methods);
        const u32 part = call(rt, ctx, 0x0886AF70u, {member, i});
        call(rt, ctx, method, {self, i, part});
    }
    call(rt, ctx, 0x0886BD48u, {word(rt, self + 0x1Cu), self + 4u});
    const u32 object = call(rt, ctx, 0x0886B438u, {word(rt, self + 0x1Cu)});
    call(rt, ctx, 0x0887D33Cu, {object, self + 0x64u});
    put8(rt, self + 0x20u, flag);
}

} // namespace st_08865FF4
} // namespace gt::game

GT_DECOMP(0x08865FF4u, gt::game::st_08865FF4::func_08865FF4, gt::ReturnKind::Word);
GT_DECOMP(0x088664B4u, gt::game::st_08865FF4::func_088664B4, gt::ReturnKind::Word);
GT_DECOMP(0x08867D0Cu, gt::game::st_08865FF4::func_08867D0C, gt::ReturnKind::Word);
GT_DECOMP(0x088691D8u, gt::game::st_08865FF4::func_088691D8, gt::ReturnKind::Word);
GT_DECOMP(0x088693CCu, gt::game::st_08865FF4::func_088693CC, gt::ReturnKind::Word);
GT_DECOMP(0x08869514u, gt::game::st_08865FF4::func_08869514, gt::ReturnKind::Word);
GT_DECOMP(0x08869D58u, gt::game::st_08865FF4::func_08869D58, gt::ReturnKind::Word);
GT_DECOMP(0x0886A074u, gt::game::st_08865FF4::func_0886A074, gt::ReturnKind::Word);
GT_DECOMP(0x0886A658u, gt::game::st_08865FF4::func_0886A658, gt::ReturnKind::Word);
GT_DECOMP(0x0886A8B8u, gt::game::st_08865FF4::func_0886A8B8, gt::ReturnKind::Word);
GT_DECOMP(0x0886AA0Cu, gt::game::st_08865FF4::func_0886AA0C, gt::ReturnKind::Word);
GT_DECOMP(0x0886ADECu, gt::game::st_08865FF4::func_0886ADEC, gt::ReturnKind::Word);
