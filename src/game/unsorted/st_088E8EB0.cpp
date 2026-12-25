// Structured rewrites of functions from 088E8EB0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088E8EB0 {

using namespace gt::game::structured;

// Update the object (this, a, b, c, d): when shown (+0x2B4) with an object (+0xC) it remembers that in +0x2B5; with b
// set and the object enabled (+0x10) it calls the object's virtual +0x30(0), its virtual +0xD8 when 0x088E85E8 holds,
// then 0x088E8DE0(this, a, b, c, d); in display mode 1 the flags +0x17 / +0x16 follow the display's +0x35 / +0x34 (the
// object's virtuals +0x5C / +0x60, +0x68 / +0x6C when they change); finally 0x088E8D1C and +0x2B5 = +0x2B4.
void func_088E8EB0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 a = argument(ctx, 1);
    const u32 b = argument(ctx, 2);
    const u32 c = argument(ctx, 3);
    const u32 d = argument(ctx, 4);
    GuestFrame frame(ctx, 0x20u);
    u32 live = u8_at(rt, self + 0x2B4u) != 0u ? 1u : 0u;
    if (live != 0u && word(rt, self + 0xCu) == 0u) live = 0u;
    put8(rt, self + 0x2B5u, live);
    if (live == 0u) return;
    if (b == 0u) return;
    const u32 object = word(rt, self + 0xCu);
    if (object == 0u || u8_at(rt, self + 0x10u) == 0u) return;
    call_virtual(rt, ctx, object, 0x30u, {object, 0u});
    if (call(rt, ctx, 0x088E85E8u, {self}) != 0u) {
        const u32 again = word(rt, self + 0xCu);
        call_virtual(rt, ctx, again, 0xD8u, {again});
    }
    call(rt, ctx, 0x088E8DE0u, {self, a, b, c, d});
    const u32 display = word(rt, self + 0x2E4u);
    if (display != 0u && word(rt, self + 0x1Cu) == 1u) {
        const s32 wanted = s8_at(rt, display + 0x35u);
        if (signed_of(u8_at(rt, self + 0x17u)) != wanted) {
            const bool on = wanted != 0;
            put8(rt, self + 0x17u, on ? 1u : 0u);
            const u32 target = word(rt, self + 0xCu);
            call_virtual(rt, ctx, target, on ? 0x5Cu : 0x60u, {target});
        }
        const s32 wanted_second = s8_at(rt, display + 0x34u);
        if (signed_of(u8_at(rt, self + 0x16u)) != wanted_second) {
            const bool on = wanted_second != 0;
            put8(rt, self + 0x16u, on ? 1u : 0u);
            const u32 target = word(rt, self + 0xCu);
            call_virtual(rt, ctx, target, on ? 0x68u : 0x6Cu, {target});
        }
    }
    call(rt, ctx, 0x088E8D1Cu, {self});
    put8(rt, self + 0x2B5u, u8_at(rt, self + 0x2B4u));
}

// Forward to the listener at owner+0x134: (sender, index, index) to its virtual +0x88 when index is -1, its virtual
// +0x84 otherwise; v0 is -1 when owner or its listener is null, else the listener's vtable.
void func_088E97B0(Runtime &rt, AllegrexContext &ctx) {
    const u32 sender = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    const u32 owner = argument(ctx, 2);
    if (owner == 0u) return;
    const u32 listener = word(rt, owner + 0x134u);
    if (listener == 0u) {
        give(ctx, 0xFFFFFFFFu);
        return;
    }
    const u32 table = word(rt, listener);
    const u32 slot = index == 0xFFFFFFFFu ? 0x88u : 0x84u;
    give(ctx, table);
    tail_call(ctx, word(rt, table + slot), {listener, sender, index, index});
}

// Collect the keys: for each index below 0x088D9F80(self), the record at self+0xC0 of the halfword key at
// self+0x138[index] is kept when its +0xC is set, its +4 is 1, 0x088E85E8(record) holds and its bytes +0x55 and +0x56
// are clear; the key goes to the next halfword of self+0x13C and 0x088E8518(record, 0) runs. When any were kept,
// tail-call the listener's (self+0x134) virtual +0x6C with (listener, self+4, keys, count, 1, 1).
void func_088EA900(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    u32 collected = 0u;
    for (u32 index = 0u;; ++index) {
        if (signed_of(index) >= signed_of(call(rt, ctx, 0x088D9F80u, {self}))) break;
        const u32 key = u16_at(rt, word(rt, self + 0x138u) + index * 2u);
        const u32 record = word(rt, self + 0xC0u) + key * 0x2F8u;
        if (word(rt, record + 0xCu) == 0u || word(rt, record + 4u) != 1u) continue;
        if (call(rt, ctx, 0x088E85E8u, {record}) == 0u) continue;
        if (u8_at(rt, record + 0x55u) != 0u || u8_at(rt, record + 0x56u) != 0u) continue;
        put16(rt, word(rt, self + 0x13Cu) + collected * 2u, key);
        ++collected;
        call(rt, ctx, 0x088E8518u, {record, 0u});
    }
    if (collected == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 object = word(rt, self + 0x134u);
    const u32 table = word(rt, object);
    give(ctx, table);
    tail_call(ctx, word(rt, table + 0x6Cu), {object, self + 4u, word(rt, self + 0x13Cu), collected, 1u, 1u});
}

// Initialize the object (a0): 0x088EAFA8(self, 0), vtable 0x08CC3800 at +0, then the new object from 0x08B0979C handed
// to 0x08B0A458(created, 5), whose result goes to +0x538.
void func_088EAA34(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x088EAFA8u, {self, 0u});
    put(rt, self, 0x08CC3800u);
    const u32 created = call(rt, ctx, 0x08B0979Cu, {});
    put(rt, self + 0x538u, call(rt, ctx, 0x08B0A458u, {created, 5u}));
}

// Run the object's (a0) virtual +0x34: a zero answer clears +0x574, +0x560, +0x564, +0x568 and +0x570; a nonzero
// answer leaves them, but a zero word at +0x530 becomes 3. Answers 1.
void func_088EAB20(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 answer = call_virtual(rt, ctx, self, 0x34u, {self});
    if (answer == 0u) {
        put(rt, self + 0x574u, 0u);
        put(rt, self + 0x560u, 0u);
        put(rt, self + 0x564u, 0u);
        put(rt, self + 0x568u, 0u);
        put(rt, self + 0x570u, 0u);
    } else if (word(rt, self + 0x530u) == 0u) {
        put(rt, self + 0x530u, 3u);
    }
    give(ctx, 1u);
}

// Query the member at self+0x538: its virtual +0xA0(self, byte), else its virtual +0x38(self, word(self+0xA8), byte).
// When either answers nonzero, word +0x560 is cleared and the result is 2; otherwise 0.
void func_088EABC8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 byte = argument(ctx, 1) & 0xFFu;
    GuestFrame frame(ctx, 0x10u);
    const u32 member = word(rt, self + 0x538u);
    if (call_virtual(rt, ctx, member, 0xA0u, {member, argument(ctx, 1)}) != 0u) {
        put(rt, self + 0x560u, 0u);
        give(ctx, 2u);
        return;
    }
    const u32 other = word(rt, self + 0x538u);
    if (call_virtual(rt, ctx, other, 0x38u, {other, word(rt, self + 0xA8u), byte}) != 0u) {
        put(rt, self + 0x560u, 0u);
        give(ctx, 2u);
        return;
    }
    give(ctx, 0u);
}

// Forward (byte a1) to the member at self+0x538's virtual +0x8C.
void func_088EB1BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, argument(ctx, 0) + 0x538u);
    const u32 table = word(rt, object);
    const u32 target = word(rt, table + 0x8Cu);
    give(ctx, target);
    tail_call(ctx, target, {object, argument(ctx, 1) & 0xFFu});
}

// Run the component's (self+0x538) virtual +0xBC: answers 1 when that is nonzero, word(self+0x558) is not -1 and
// word(self+0x530) is 6; 0 otherwise.
void func_088EB3B0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 component = word(rt, self + 0x538u);
    if (call_virtual(rt, ctx, component, 0xBCu, {component}) == 0u) {
        give(ctx, 0u);
        return;
    }
    if (word(rt, self + 0x558u) == 0xFFFFFFFFu) {
        give(ctx, 0u);
        return;
    }
    give(ctx, word(rt, self + 0x530u) == 6u ? 1u : 0u);
}

// Forward to the member at self+0x538's virtual +0xE8.
void func_088EB714(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, argument(ctx, 0) + 0x538u);
    const u32 table = word(rt, object);
    const u32 target = word(rt, table + 0xE8u);
    give(ctx, target);
    tail_call(ctx, target, {object});
}

// Read word(self+0x5A8 + 4*index) (self, index): index -1 first asks the component at self+0x538 through its virtual
// +0x90; the result is 0 when the index (given or answered) is -1.
void func_088EB754(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    u32 index = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    if (index == 0xFFFFFFFFu) {
        const u32 component = word(rt, self + 0x538u);
        index = call_virtual(rt, ctx, component, 0x90u, {component});
    }
    if (index == 0xFFFFFFFFu) {
        give(ctx, 0u);
        return;
    }
    give(ctx, word(rt, self + 0x5A8u + index * 4u));
}

// Run self's virtual +0xA4(self, a1), then the member's (self+0x538) virtual +0x44(self, a1): when that is nonzero,
// word +0x56C is cleared and the answer is 5; otherwise self's virtual +0x10 runs again and the answer is 0.
void func_088EC13C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    call_virtual(rt, ctx, self, 0xA4u, {self, argument(ctx, 1)});
    const u32 member = word(rt, self + 0x538u);
    if (call_virtual(rt, ctx, member, 0x44u, {member, argument(ctx, 1)}) != 0u) {
        put(rt, self + 0x56Cu, 0u);
        give(ctx, 5u);
        return;
    }
    call_virtual(rt, ctx, self, 0x10u, {self, argument(ctx, 1)});
    give(ctx, 0u);
}

// Advance one animation step (object, argument): 0x08B0979C(object, argument) gives the id and 0x08B099A4(id, 1) a
// scale, whose span (scale * 0x3C) is compared with the counter +0x56C. When the component's (object+0x538) virtual
// +0xBC holds, it runs the component's +0xA0, the object's +0xA8 (only when that answered) and its +0xAC, and answers
// 6; when span < counter it runs the object's virtual +0x10 and 0x08B0A998(0x1E), answering 0; otherwise it answers 5.
// The counter is bumped either way.
void func_088EC1A8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 id = call(rt, ctx, 0x08B0979Cu, {object, argument(ctx, 1)});
    const u32 scale = call(rt, ctx, 0x08B099A4u, {id, 1u});
    const u32 span = scale * 0x3Cu;
    const u32 child = word(rt, object + 0x538u);
    u32 answer = 0u;
    if (call_virtual(rt, ctx, child, 0xBCu, {child}) != 0u) {
        const u32 other_child = word(rt, object + 0x538u);
        if (call_virtual(rt, ctx, other_child, 0xA0u, {other_child}) != 0u) {
            call_virtual(rt, ctx, object, 0xA8u, {object});
        }
        call_virtual(rt, ctx, object, 0xACu, {object});
        answer = 6u;
    } else if (span < word(rt, object + 0x56Cu)) {
        call_virtual(rt, ctx, object, 0x10u, {object});
        call(rt, ctx, 0x08B0A998u, {0x1Eu});
        answer = 0u;
    } else {
        answer = 5u;
    }
    put(rt, object + 0x56Cu, word(rt, object + 0x56Cu) + 1u);
    give(ctx, answer);
}

} // namespace st_088E8EB0
} // namespace gt::game

GT_DECOMP(0x088E8EB0u, gt::game::st_088E8EB0::func_088E8EB0, gt::ReturnKind::Void);
GT_DECOMP(0x088E97B0u, gt::game::st_088E8EB0::func_088E97B0, gt::ReturnKind::Word);
GT_DECOMP(0x088EA900u, gt::game::st_088E8EB0::func_088EA900, gt::ReturnKind::Word);
GT_DECOMP(0x088EAA34u, gt::game::st_088E8EB0::func_088EAA34, gt::ReturnKind::Word);
GT_DECOMP(0x088EAB20u, gt::game::st_088E8EB0::func_088EAB20, gt::ReturnKind::Word);
GT_DECOMP(0x088EABC8u, gt::game::st_088E8EB0::func_088EABC8, gt::ReturnKind::Word);
GT_DECOMP(0x088EB1BCu, gt::game::st_088E8EB0::func_088EB1BC, gt::ReturnKind::Word);
GT_DECOMP(0x088EB3B0u, gt::game::st_088E8EB0::func_088EB3B0, gt::ReturnKind::Word);
GT_DECOMP(0x088EB714u, gt::game::st_088E8EB0::func_088EB714, gt::ReturnKind::Word);
GT_DECOMP(0x088EB754u, gt::game::st_088E8EB0::func_088EB754, gt::ReturnKind::Word);
GT_DECOMP(0x088EC13Cu, gt::game::st_088E8EB0::func_088EC13C, gt::ReturnKind::Word);
GT_DECOMP(0x088EC1A8u, gt::game::st_088E8EB0::func_088EC1A8, gt::ReturnKind::Word);
