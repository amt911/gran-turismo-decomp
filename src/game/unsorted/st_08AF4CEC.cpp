// Structured rewrites of functions from 08AF4CEC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AF4CEC {

using namespace gt::game::structured;

// (phase, priority): answers 0xFFFF, or tail-calls 0x08B28DC4 for phase 0 / 0x08B28DCC for phase 1 with 0x08D470C4 when priority is 0xFFFF.
void func_08AF4F34(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    const u32 phase = argument(ctx, 0);
    const u32 priority = argument(ctx, 1);
    give(ctx, 0xFFFFu);
    if (phase == 1u) {
        if (priority == 0xFFFFu) tail_call(ctx, 0x08B28DCCu, {0x08D470C4u});
        return;
    }
    if (phase == 0u && priority == 0xFFFFu) tail_call(ctx, 0x08B28DC4u, {0x08D470C4u});
}

// (object, flag): runs the sub-object slots 0x14 (flag byte at +0x426 set, flag zero) or sets up the sub-objects and runs the slots
// 0x18/0x3C and 0x08AF5040 (byte clear, flag non-zero), stores the flag at +0x427 and unlocks the mutex after the frame is closed.
void func_08AF5164(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 flag = argument(ctx, 1) & 0xFFu;
    {
        GuestFrame frame(ctx, 0x20u);
        const u32 first_sub = self + 0x1A8u;
        const u32 second_sub = self + 0x27Cu;
        const u32 third_sub = self + 0xD4u;
        if (u8_at(rt, self + 0x426u) != 0u) {
            if (flag == 0u) {
                call_virtual(rt, ctx, first_sub, 0x14u, {first_sub});
                call_virtual(rt, ctx, second_sub, 0x14u, {second_sub});
            }
        } else if (flag != 0u) {
            call(rt, ctx, 0x08AFAD8Cu, {first_sub, 0x1E0u, 0x110u, 3u, 0u, 0u});
            call(rt, ctx, 0x08AFAD8Cu, {second_sub, 0x1E0u, 0x110u, 3u, 0u, 0u});
            call_virtual(rt, ctx, first_sub, 0x18u, {first_sub});
            call_virtual(rt, ctx, self, 0x3Cu, {self, 0u, 0u});
            call(rt, ctx, 0x08AF5040u, {self, 0u, 0u}, {0.0f, 0.0f, 480.0f, 272.0f, 0.0f, 0.0f, 1.0f, 1.0f});
            call_virtual(rt, ctx, second_sub, 0x18u, {second_sub});
            call_virtual(rt, ctx, third_sub, 0x3Cu, {third_sub, 0u, 0u});
            call(rt, ctx, 0x08AF5040u, {third_sub, 0u, 0u}, {0.0f, 0.0f, 480.0f, 272.0f, 0.0f, 0.0f, 1.0f, 1.0f});
        }
        call(rt, ctx, guest::heap_lock, {0x08D470C4u});
        put8(rt, self + 0x427u, flag);
    }
    tail_call(ctx, guest::heap_unlock, {0x08D470C4u});
}

// (self, key): looks up key (a1) in the table at word(self + 0xA0) with count u16_at(self + 0x9A) through 0x08C3FE50;
// answers the found entry's +4 word, or -1 when the lookup returns null.
void func_08AF5668(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 key = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 node = call(rt, ctx, 0x08C3FE50u, {word(rt, self + 0xA0u), u16_at(rt, self + 0x9Au), key});
    u32 result = 0xFFFFFFFFu;
    if (node != 0u) result = word(rt, node + 4u);
    give(ctx, result);
}

// (self, arg): creates two resources through 0x08B52814 when self +0x10 / +0x1C are unset and their +0xC / +0x18 are set, stores
// the results; then tail-calls 0x08B537B4 with word(word(self + 0x2C) + 0x30) and leaves word(self + 0x2C) in v0.
void func_08AF89B4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 arg = argument(ctx, 1);
    {
        GuestFrame frame(ctx, 0x10u);
        if (word(rt, self + 0x10u) == 0u) {
            const u32 part = word(rt, self + 0xCu);
            if (part != 0u) {
                const u32 count = word(rt, self + 8u);
                const u32 flag = u8_at(rt, arg + 0x19u);
                const u32 result = call(rt, ctx, 0x08B52814u, {0x8892u, count * flag, part});
                put(rt, self + 0x10u, result);
            }
        }
        if (word(rt, self + 0x1Cu) == 0u) {
            const u32 part = word(rt, self + 0x18u);
            if (part != 0u) {
                const u32 scale = (word(rt, self) & 0x40u) != 0u ? 4u : 2u;
                const u32 result = call(rt, ctx, 0x08B52814u, {0x8893u, word(rt, self + 0x14u) * scale, part, scale});
                put(rt, self + 0x1Cu, result);
            }
        }
        const u32 record = word(rt, self + 0x2Cu);
        give(ctx, record);
        const u32 handle = word(rt, record + 0x30u);
        tail_call(ctx, 0x08B537B4u, {handle});
    }
}

// (object, argument, second, third): when second is set, counts its null-terminated 8-byte entries when third is zero, then for
// each index below u16_at(object + 0x1E) looks the entry (from word(object + 0x58) + index*8) up through 0x08C40B9C and stores
// the found node's +4 word at word(argument + 0x14) + index*4. Answers 0.
void func_08AF92E8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 argument1 = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    const u32 third = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    if (second == 0u) return;
    u32 count = third;
    if (third == 0u) {
        count = 0u;
        if (word(rt, second) != 0u) {
            u32 cursor = second + 8u;
            while (word(rt, cursor) != 0u) cursor += 8u;
            count = static_cast<u32>(signed_of(cursor - second) >> 3);
        }
    }
    const u32 limit = u16_at(rt, object + 0x1Eu);
    for (u32 index = 0u; index < limit; ++index) {
        const u32 entry = word(rt, word(rt, object + 0x58u) + index * 8u);
        const u32 node = call(rt, ctx, 0x08C40B9Cu, {second, count, entry});
        if (node != 0u) {
            const u32 table = word(rt, argument1 + 0x14u);
            put(rt, table + index * 4u, word(rt, node + 4u));
        }
    }
    give(ctx, 0u);
}

// (self, value): calls 0x08C42424(word(self + 0x34), word(self + 0x34) + u16_at(self + 0x12)*8, frame + 0x10) after storing value
// at frame + 0x10.
void func_08AF9DF0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    GuestFrame frame(ctx, 0x40u);
    const u32 base = word(rt, self + 0x34u);
    put(rt, frame.at(0x10u), value);
    call(rt, ctx, 0x08C42424u, {base, base + u16_at(rt, self + 0x12u) * 8u, frame.at(0x10u)});
}

// (self): calls 0x08AFAC58(self), then tail-calls 0x08B52910(self + 0x2C) after the frame is closed.
void func_08AFACA4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08AFAC58u, {self});
        const u32 field = self + 0x2Cu;
        tail_call(ctx, 0x08B52910u, {field});
    }
}

} // namespace st_08AF4CEC
} // namespace gt::game

GT_DECOMP(0x08AF4F34u, gt::game::st_08AF4CEC::func_08AF4F34, gt::ReturnKind::Word);
GT_DECOMP(0x08AF5164u, gt::game::st_08AF4CEC::func_08AF5164, gt::ReturnKind::Word);
GT_DECOMP(0x08AF5668u, gt::game::st_08AF4CEC::func_08AF5668, gt::ReturnKind::Word);
GT_DECOMP(0x08AF89B4u, gt::game::st_08AF4CEC::func_08AF89B4, gt::ReturnKind::Word);
GT_DECOMP(0x08AF92E8u, gt::game::st_08AF4CEC::func_08AF92E8, gt::ReturnKind::Word);
GT_DECOMP(0x08AF9DF0u, gt::game::st_08AF4CEC::func_08AF9DF0, gt::ReturnKind::Word);
GT_DECOMP(0x08AFACA4u, gt::game::st_08AF4CEC::func_08AFACA4, gt::ReturnKind::Word);
