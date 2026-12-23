// Structured rewrites of functions from 088DE3F0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088DE3F0 {

using namespace gt::game::structured;

// Runs the 0x2F8-byte entry at word(object + 0xC0) + index for object's index, driving the object's handlers and
// callbacks; returns 1 when the entry's body ran (the +4 word was 1), 0 otherwise.
void func_088DE3F0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    u32 ran = 0u;
    if (call(rt, ctx, 0x088DE24Cu, {object, 0u, 0u}) != 0u) {
        const u32 entry = word(rt, object + 0xC0u) + index * 0x2F8u;
        if (word(rt, entry + 0x4u) == 1u) {
            const u32 flag = word(rt, entry + 0x1Cu) != 0u ? 1u : 0u;
            const u32 extra = word(rt, entry + 0xCu);
            const u32 kept = call(rt, ctx, 0x088F8D58u, {word(rt, object + 0x14Cu), index});
            if (call(rt, ctx, 0x088DA0BCu, {object}) != 0u) {
                const u32 handler = word(rt, object + 0x148u);
                call_virtual(rt, ctx, handler, 0x40u, {handler, index, flag, kept});
            }
            const u32 first_handler = word(rt, object + 0x134u);
            if (first_handler != 0u) call_virtual(rt, ctx, first_handler, 0x14u, {first_handler, index, flag, extra, kept});
            const u32 second_handler = word(rt, object + 0x5CCu);
            if (second_handler != 0u) call_virtual(rt, ctx, second_handler, 0x18u, {second_handler, index});
            if (call(rt, ctx, 0x088E85E8u, {entry}) != 0u) {
                const u32 handler = word(rt, object + 0x148u);
                call_virtual(rt, ctx, handler, 0x38u, {handler, index});
            }
            const u32 handler = word(rt, object + 0x148u);
            call_virtual(rt, ctx, handler, 0x28u, {handler, index});
            const u32 third_handler = word(rt, object + 0x14Cu);
            call_virtual(rt, ctx, third_handler, 0xCu, {third_handler, index});
            call(rt, ctx, 0x088E82ACu, {entry});
            const u32 callback = word(rt, object + 0x11Cu);
            if (callback != 0u) {
                const u32 argument_value = word(rt, object + 0x128u);
                put(rt, frame.at(0x0u), word(rt, entry));
                put(rt, frame.at(0x8u), argument_value);
                put(rt, frame.at(0x4u), word(rt, entry + 0x1Cu));
                put(rt, frame.at(0xCu), word(rt, entry + 0xCu));
                call_pointer(rt, ctx, callback, {index, frame.at(0u), argument_value});
            }
            call(rt, ctx, 0x088DB3CCu, {object, index});
            const u32 gate = word(rt, object + 0x640u);
            if (gate != 0u && word(rt, entry + 0x1Cu) == 0u) call(rt, ctx, 0x088E46BCu, {gate, index});
            call(rt, ctx, 0x088E8A84u, {entry, 0u});
            call(rt, ctx, 0x088E7F1Cu, {entry});
            call(rt, ctx, 0x088DC180u, {word(rt, object + 0x130u), index, 0u, 0xFFFFFFFFu});
            ran = 1u;
        }
        call(rt, ctx, 0x088D9BBCu, {object, 0u, 0u});
    }
    give(ctx, ran);
}

// When 0x088D9E58(self) answers zero, runs 0x088DC48C(self) if byte +0x20 is set; otherwise runs 0x088DE740(self) if
// byte +0x21 is set. Then calls 0x088D9E58(self) again and returns its answer.
void func_088DE874(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 first = call(rt, ctx, 0x088D9E58u, {self});
    if (first == 0u) {
        if (u8_at(rt, self + 0x20u) != 0u) call(rt, ctx, 0x088DC48Cu, {self});
    } else {
        if (u8_at(rt, self + 0x21u) != 0u) call(rt, ctx, 0x088DE740u, {self});
    }
    call(rt, ctx, 0x088D9E58u, {self});
}

// When 0x088D9E58(self) is non-zero, returns byte +0x5B8 of self, clearing byte +0x25 when it is zero; returns 0 when
// the gate says no.
void func_088DF394(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 gate = call(rt, ctx, 0x088D9E58u, {self});
    if (gate == 0u) return;
    const u32 value = u8_at(rt, self + 0x5B8u);
    if (value == 0u) put8(rt, self + 0x25u, 0u);
    give(ctx, value);
}

// Resets self's state: clears its flags, stores 0x088D5DF8(self + 4) at +0x59C, fills the -1 tables, calls
// 0x088DC1B8(self, 3), resets the object at +0x130 and each entry from 0x088D9F80, then ends with
// memset(*(self + 0x644), 0, 0x340) as a tail call.
void func_088DF790(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 sub = self + 4u;
    {
    GuestFrame frame(ctx, 0x30u);
    put8(rt, self + 0x5BDu, 0u);
    put(rt, self + 0xC4u, 0u);
    put8(rt, self + 0x5BEu, 0u);
    put8(rt, self + 0x5BFu, 0u);
    put(rt, self + 0x5C4u, 0u);
    const u32 created = call(rt, ctx, 0x088D5DF8u, {sub});
    put(rt, self + 0x59Cu, created);
    put(rt, self + 0xA8u, 0u);
    put(rt, self + 0xACu, 0u);
    put(rt, self + 0xA4u, 0u);
    put(rt, self + 0xA0u, 0x1Eu);
    put8(rt, self + 0x27u, 1u);
    put(rt, self + 0x5A0u, 0u);
    put8(rt, self + 0x5C0u, 0u);
    put(rt, self + 0x5A4u, 0u);
    put(rt, self + 0x5A8u, 0u);
    put(rt, self + 0x5ACu, 0u);
    put8(rt, self + 0x1Cu, 0u);
    put8(rt, self + 0x1Du, 0u);
    put8(rt, self + 0x22u, 0u);
    put8(rt, self + 0x23u, 0u);
    put(rt, self + 0x98u, 0u);
    put8(rt, self + 0x5C1u, 0u);
    put8(rt, self + 0x5BAu, 0u);
    put(rt, self + 0x144u, 0u);
    put8(rt, self + 0x1Fu, 0u);
    put8(rt, self + 0x5B9u, 0u);
    put8(rt, self + 0x5B6u, 0u);
    put8(rt, self + 0x5BBu, 0u);
    put(rt, self + 0x5B0u, 0u);
    put8(rt, self + 0x24u, 1u);
    put8(rt, self + 0x25u, 1u);
    put8(rt, self + 0x28u, 0u);
    for (u32 index = 0u; index < 4u; ++index) {
        put(rt, word(rt, self + 0x77Cu) + index * 0x38u + 0x20u, 0xFFFFFFFFu);
        put(rt, word(rt, self + 0x780u) + index * 8u, 0xFFFFFFFFu);
    }
    call(rt, ctx, 0x088DC1B8u, {self, 3u});

    put(rt, self + 0x38u, 0u);
    put(rt, self + 0x3Cu, 0u);
    put8(rt, self + 0x44u, 0u);
    put8(rt, self + 0x45u, 0u);
    put8(rt, self + 0x50u, 0u);
    call(rt, ctx, 0x088D1F30u, {word(rt, self + 0x618u)});

    const u32 table = word(rt, self + 0x130u);
    put(rt, table + 0x2Cu, 0u);
    put(rt, table + 0x28u, 0u);
    put(rt, table + 0x3Cu, 0u);
    put(rt, table + 0x38u, 0u);
    put(rt, table + 0x44u, 0u);
    put(rt, table + 0x40u, 0u);
    put16(rt, table + 0x8u, 1u);
    put16(rt, table + 0xAu, 5u);
    put(rt, table + 0x48u, 0u);
    put(rt, table + 0x4Cu, 0u);
    put(rt, table + 0x14u, 0u);
    put8(rt, table + 0xFu, 0u);
    put8(rt, table + 0x18u, 0u);
    put8(rt, table + 0x19u, 0u);

    const u32 holder = word(rt, self + 0x130u);
    const u64 made = call_wide(rt, ctx, 0x088D5E80u, {sub});
    put(rt, holder + 0x20u, static_cast<u32>(made));
    put(rt, holder + 0x24u, static_cast<u32>(made >> 32));
    put8(rt, self + 0x624u, 0u);
    call(rt, ctx, 0x088DE24Cu, {self, 1u, 0u});

    u32 index = 0u;
    u32 offset = 0u;
    for (;;) {
        const s32 count = signed_of(call(rt, ctx, 0x088D9F80u, {self}));
        if (!(signed_of(index) < count)) break;
        const u32 entry = word(rt, self + 0xC0u) + offset;
        call(rt, ctx, 0x088E8184u, {entry});
        put(rt, entry + 0x2D0u, 0u);
        put(rt, entry + 0x2D4u, 0u);
        put8(rt, entry + 0x2B4u, 1u);
        call(rt, ctx, 0x088E8CC0u, {entry});
        const u32 slot = self + index * 8u;
        put(rt, slot + 0x50u, 0u);
        put(rt, slot + 0x54u, 0u);
        const u32 state = word(rt, self + 0x130u);
        put8(rt, state + index + 0x50u, 0xFFu);
        put8(rt, state + index + 0x54u, index);
        put8(rt, state + index + 0x58u, 0u);
        put(rt, word(rt, self + 0x12Cu) + index * 4u, 0xFFFFFFFFu);
        offset += 0x2F8u;
        ++index;
    }

    if (word(rt, self + 0x14Cu) != 0u) call(rt, ctx, 0x088F89ACu, {word(rt, self + 0x14Cu)});
    call(rt, ctx, 0x088D9BBCu, {self, 0u, 0u});
    put(rt, self + 0x638u, 0u);
    }
    tail_call(ctx, 0x08B36018u, {word(rt, self + 0x644u), 0u, 0x340u});
}

// Sets self up for a key: 0x088D4824(self + 4, arg1), 0x088DF790(self), 0x088D5028(self + 4, *(self + 0x130) + 0x5C),
// then checks 0x088D4C9C(self + 4) (returning 0 early on 0x088DC1F0 == 0 or 0x088E4EF8 == 0), drives the handler at
// self + 0x148, updates self's state, sets up the race-type objects and returns 0x088DC32C(self, flag, 1).
void func_088DFB68(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 arg1 = argument(ctx, 1);
    u32 key = argument(ctx, 2);
    const u32 flag = argument(ctx, 4) & 0xFFu;
    const u32 inner = self + 4u;
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x088D4824u, {inner, arg1});
    call(rt, ctx, 0x088DF790u, {self});
    call(rt, ctx, 0x088D5028u, {inner, word(rt, self + 0x130u) + 0x5Cu});
    const u32 ok = call(rt, ctx, 0x088D4C9Cu, {inner});
    if (ok != 0u) {
        if (call(rt, ctx, 0x088DC1F0u, {self}) == 0u) {
            give(ctx, 0u);
            return;
        }
        if (call(rt, ctx, 0x088E4EF8u, {word(rt, self + 0x640u), inner, key}) == 0u) {
            const u32 handler = word(rt, self + 0x148u);
            const u32 named = word(rt, self + 0x640u);
            const u32 answer = call_virtual(rt, ctx, handler, 0x70u, {handler});
            call(rt, ctx, 0x088E49D0u, {named, answer});
            put(rt, self + 0x640u, 0u);
            give(ctx, 0u);
            return;
        }
    }
    const u32 handler = word(rt, self + 0x148u);
    if (handler != 0u) {
        const u32 named = word(rt, self + 0x640u) != 0u ? 1u : 0u;
        if (named != 0u) {
            if (key == 0u) {
                key = 0xFFFFFFFFu;
            } else {
                key = word(rt, key + 0x7Cu);
                if (signed_of(key) <= 0) key = 0xFFFFFFFFu;
            }
            const u32 answer = call_virtual(rt, ctx, handler, 0x10u, {handler});
            call(rt, ctx, 0x088E43D0u, {word(rt, self + 0x640u), answer, key});
        }
        const u32 again = word(rt, self + 0x148u);
        call_virtual(rt, ctx, again, 0xCu, {again, named});
        const u32 last = word(rt, self + 0x148u);
        const u32 current = word(rt, self + 0x640u);
        call_virtual(rt, ctx, last, 0x80u, {last, current != 0u ? 1u : 0u});
    }
    put8(rt, self + 0x5B5u, ok == 0u ? 1u : 0u);
    call(rt, ctx, 0x088DC784u, {self, 1u});
    call(rt, ctx, 0x088D776Cu, {self, 1u});
    const u32 layout = call(rt, ctx, 0x088D4C6Cu, {inner});
    call(rt, ctx, 0x088FD974u, {layout});
    if (call(rt, ctx, 0x088D62FCu, {inner}) == 2u) {
        const u32 object = word(rt, self + 0x62Cu);
        put(rt, self + 0x628u, object);
        call(rt, ctx, 0x088CEF14u, {object, self, inner, word(rt, self + 0x134u), word(rt, self + 0x14u)});
        call(rt, ctx, 0x088CEF38u, {word(rt, self + 0x628u), 0u});
        const u32 value = call(rt, ctx, 0x088D4C50u, {inner});
        call(rt, ctx, 0x088CEF58u, {word(rt, self + 0x628u), value});
    }
    if (call(rt, ctx, 0x088D62FCu, {inner}) == 4u) {
        const u32 object = word(rt, self + 0x634u);
        put(rt, self + 0x630u, object);
        call(rt, ctx, 0x088E7790u, {object, self, inner, word(rt, self + 0x134u), word(rt, self + 0x14u)});
        call(rt, ctx, 0x088E77A4u, {word(rt, self + 0x630u), 0u});
    }
    call(rt, ctx, 0x088DC32Cu, {self, flag, 1u});
}

} // namespace st_088DE3F0
} // namespace gt::game

GT_DECOMP(0x088DE3F0u, gt::game::st_088DE3F0::func_088DE3F0, gt::ReturnKind::Word);
GT_DECOMP(0x088DE874u, gt::game::st_088DE3F0::func_088DE874, gt::ReturnKind::Word);
GT_DECOMP(0x088DF394u, gt::game::st_088DE3F0::func_088DF394, gt::ReturnKind::Word);
GT_DECOMP(0x088DF790u, gt::game::st_088DE3F0::func_088DF790, gt::ReturnKind::Word);
GT_DECOMP(0x088DFB68u, gt::game::st_088DE3F0::func_088DFB68, gt::ReturnKind::Word);
