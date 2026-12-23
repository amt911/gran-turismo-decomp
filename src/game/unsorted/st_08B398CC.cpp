// Structured rewrites of functions from 08B398CC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B398CC {

using namespace gt::game::structured;

namespace {

// Copy-and-swap of the handle pair at `slot` (new payload at +4) with the held payload at `held_at`: the old payload
// loses a reference (slot +4 of its vtable runs at zero), the new one gains one and is stored, then 08C50CCC destroys `slot`.
static void swap_handle(Runtime &rt, AllegrexContext &ctx, u32 slot, u32 held_at) {
    const u32 old = word(rt, held_at);
    if (old != 0u) {
        const u32 left = word(rt, old + 4u) - 1u;
        put(rt, old + 4u, left);
        if (left == 0u) call_virtual(rt, ctx, old, 4u, {old});
    }
    const u32 fresh = word(rt, slot + 4u);
    if (fresh != 0u) {
        put(rt, held_at, fresh);
        put(rt, fresh + 4u, word(rt, fresh + 4u) + 1u);
    }
    call(rt, ctx, 0x08C50CCCu, {slot});
}

} // namespace

// (out, source, state_holder): builds the two-word handle at out and advances the state; state 0 makes a fresh payload from
// source+0xC, state 2 builds one from source and, when the next state is 3 and byte +0xD of *source is set, a second payload
// from the spare pair; any other state clears the handle. Returns out.
void func_08B398CC(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const u32 state_holder = argument(ctx, 2);
    const u32 basic_table = 0x08CDA8F8u;
    const u32 derived_table = 0x08CDA908u;
    GuestFrame frame(ctx, 0x50u);
    const u32 held_at = frame.at(0x1Cu);
    const u32 spare_at = frame.at(0x18u);
    put(rt, held_at, 0u);
    put(rt, spare_at, derived_table);

    const u32 state = word(rt, state_holder);
    if (state == 0u) {
        const u32 created = call(rt, ctx, 0x08B62344u, {0x24u});
        call(rt, ctx, 0x08B39484u, {created, source + 0xCu});
        put(rt, frame.at(0x10u), basic_table);
        put(rt, frame.at(0x14u), created);
        if (created != 0u) put(rt, created + 4u, word(rt, created + 4u) + 1u);
        put(rt, frame.at(0x10u), derived_table);
        swap_handle(rt, ctx, frame.at(0x10u), held_at);
        put(rt, state_holder, call(rt, ctx, 0x08B39148u, {source}));
    } else if (state == 2u) {
        const u32 kept = call(rt, ctx, 0x08B1EB40u, {word(rt, source)});
        put(rt, state_holder, call(rt, ctx, 0x08B39148u, {source}));
        call(rt, ctx, 0x08B396D4u, {frame.at(8u), source, state_holder});
        swap_handle(rt, ctx, frame.at(8u), held_at);
        if (word(rt, state_holder) == 3u) {
            const u32 object = word(rt, source);
            if (u8_at(rt, object + 0xDu) != 0u) {
                const u32 created = call(rt, ctx, 0x08B62344u, {0x24u});
                call(rt, ctx, 0x08B39548u, {created, 4u, kept, spare_at});
                put(rt, frame.at(0u), basic_table);
                put(rt, frame.at(4u), created);
                if (created != 0u) put(rt, created + 4u, word(rt, created + 4u) + 1u);
                put(rt, frame.at(0u), derived_table);
                swap_handle(rt, ctx, frame.at(0u), held_at);
            }
            put(rt, state_holder, call(rt, ctx, 0x08B39148u, {source}));
        } else {
            put(rt, state_holder, call(rt, ctx, 0x08B388D4u, {0x08CB5600u}));
            put(rt, out, derived_table);
            put(rt, out + 4u, 0u);
            call(rt, ctx, 0x08C50CCCu, {spare_at});
            give(ctx, out);
            return;
        }
    }

    const u32 held = word(rt, held_at);
    put(rt, out, basic_table);
    put(rt, out + 4u, held);
    if (held != 0u) put(rt, held + 4u, word(rt, held + 4u) + 1u);
    put(rt, out, derived_table);
    call(rt, ctx, 0x08C50CCCu, {spare_at});
    give(ctx, out);
}

// (self): when word +0x58 is set calls 0x08B2CE7C(word +0x5C, that word); then when word +4 is set tail-calls
// 0x08B2CE7C(word +0x5C, that word); otherwise returns word +4.
void func_08B3E5F8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 first = word(rt, self + 0x58u);
    if (first != 0u) call(rt, ctx, 0x08B2CE7Cu, {word(rt, self + 0x5Cu), first});
    const u32 second = word(rt, self + 4u);
    if (second != 0u) {
        const u32 owner = word(rt, self + 0x5Cu);
        tail_call(ctx, 0x08B2CE7Cu, {owner, second});
        return;
    }
    give(ctx, second);
}

// (self): tail-calls 0x08B79A88(word +0x58, word +4, word +0xC), returns self.
void func_08B3E65C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    give(ctx, self);
    tail_call(ctx, 0x08B79A88u, {word(rt, self + 0x58u), word(rt, self + 4u), word(rt, self + 0xCu)});
}

// (self): returns 1 when guest::memcmp(word +4, word +0x58, word +0xC) is non-zero, else 0.
void func_08B3E6BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 compared = call(rt, ctx, 0x08B36170u, {word(rt, self + 4u), word(rt, self + 0x58u), word(rt, self + 0xCu)});
    give(ctx, compared != 0u ? 1u : 0u);
}

// (self): calls 0x08B3FA98(self + 0x12) then tail-calls 0x08B3E788(self).
void func_08B3F478(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08B3FA98u, {self + 0x12u});
    }
    tail_call(ctx, 0x08B3E788u, {self});
}

// (self): compares the 6-byte key at self+0x10 with an all-zero key on the frame; returns 1 when guest::memcmp reports a
// difference, 0 when the keys are equal.
void func_08B3F910(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 key_at = frame.at(0u);
    put(rt, key_at, 0u);
    put16(rt, key_at + 4u, 0u);
    const u32 compared = call(rt, ctx, 0x08B36170u, {self + 0x10u, key_at, 6u});
    give(ctx, compared != 0u ? 1u : 0u);
}

// (self, argument, raw): calls 0x08B3F838(self, argument, raw), then 0x08B3FA3C(self, raw & 0xFFFF), then tail-calls
// 0x08B3F7A8(self, 2).
void func_08B3FF44(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 second = argument(ctx, 1);
    const u32 raw = argument(ctx, 2);
    const u32 masked = raw & 0xFFFFu;
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08B3F838u, {self, second, raw});
        call(rt, ctx, 0x08B3FA3Cu, {self, masked});
    }
    tail_call(ctx, 0x08B3F7A8u, {self, 2u});
}

// (self): resets the state record: -1 at +0x93C and +0xC0, zeroes the fields between, calls 0x08B3EAE4(self + 0x154),
// memsets +0x454, +0x654 (0x200 bytes) and +0x854 (0x80 bytes) to zero, clears +0x8D8, then tail-calls 0x08B3EBFC(self + 0x8DC).
void func_08B3FF98(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self + 0x93Cu, 0xFFFFFFFFu);
        for (u32 k = 0u; k < 8u; ++k) put(rt, self + 0x910u + k * 4u, 0u);
        put(rt, self + 0xC0u, 0xFFFFFFFFu);
        put8(rt, self + 0xADu, 0u);
        put(rt, self + 0xB0u, 0u);
        put16(rt, self + 0xB4u, 0u);
        for (u32 k = 0u; k < 5u; ++k) put8(rt, self + 0xB6u + k, 0u);
        put(rt, self + 0xBCu, 0u);
        put(rt, self + 0xC4u, 0u);
        put(rt, self + 0x930u, 0u);
        put16(rt, self + 0x934u, 0u);
        put8(rt, self + 0x936u, 0u);
        put16(rt, self + 0x938u, 0u);
        put(rt, self + 0x940u, 0u);
        put(rt, self + 0x944u, 0u);
        put(rt, self + 0x988u, 0u);
        put(rt, self + 0x98Cu, 0u);
        call(rt, ctx, 0x08B3EAE4u, {self + 0x154u});
        call(rt, ctx, 0x08B36018u, {self + 0x454u, 0u, 0x200u});
        call(rt, ctx, 0x08B36018u, {self + 0x654u, 0u, 0x200u});
        call(rt, ctx, 0x08B36018u, {self + 0x854u, 0u, 0x80u});
        put(rt, self + 0x8D8u, 0u);
    }
    tail_call(ctx, 0x08B3EBFCu, {self + 0x8DCu});
}

// (self): calls 0x08B40238(self) and stores the low byte of its result at self + 0xB6; returns that result.
void func_08B402AC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 result = call(rt, ctx, 0x08B40238u, {self});
    put8(rt, self + 0xB6u, result);
    give(ctx, result);
}

} // namespace st_08B398CC
} // namespace gt::game

GT_DECOMP(0x08B398CCu, gt::game::st_08B398CC::func_08B398CC, gt::ReturnKind::Word);
GT_DECOMP(0x08B3E5F8u, gt::game::st_08B398CC::func_08B3E5F8, gt::ReturnKind::Word);
GT_DECOMP(0x08B3E65Cu, gt::game::st_08B398CC::func_08B3E65C, gt::ReturnKind::Word);
GT_DECOMP(0x08B3E6BCu, gt::game::st_08B398CC::func_08B3E6BC, gt::ReturnKind::Word);
GT_DECOMP(0x08B3F478u, gt::game::st_08B398CC::func_08B3F478, gt::ReturnKind::Word);
GT_DECOMP(0x08B3F910u, gt::game::st_08B398CC::func_08B3F910, gt::ReturnKind::Word);
GT_DECOMP(0x08B3FF44u, gt::game::st_08B398CC::func_08B3FF44, gt::ReturnKind::Word);
GT_DECOMP(0x08B3FF98u, gt::game::st_08B398CC::func_08B3FF98, gt::ReturnKind::Word);
GT_DECOMP(0x08B402ACu, gt::game::st_08B398CC::func_08B402AC, gt::ReturnKind::Word);
