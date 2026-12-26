// Functions from 089D0000 on, in address order.
#include "gt/functions/0896.hpp"
#include "gt/functions/0899.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x089D027Cu, func_089D027C, Void, (Game &game, u32 self, u32 second)) {
    u32 result;
    {
        Frame frame(game, 0x10u);
        result = func_089BD668(game, self);
    }
    func_089CFE68(game, self, result, second);
}

// 0x089D02B8 (a0 = the key, a2 = the mode, a3 = the record): only mode 1 does anything: 0x089CD62C(sp) gives a key
// (asserted at 0x08CA69B8), the record at *a3 (asserted at 0x08CA697C) answers its virtual at +0x3C, and
// 0x089D027C(key, answer) runs; then sp is destroyed. Every other mode returns without touching anything.
GT_FUNCTION(0x089D02B8u, MListBox_setItemCount, Word, (Game &game, u32, u32 a1, u32 mode, u32 source)) {
    Frame frame(game, 0x20u);
    if (mode != 1u) return 1u;
    func_089CD62C(game, frame.at(0u), a1);
    const u32 key = word(game, frame.at(0u));
    if (key == 0u) gt_core_null_object_check(game);
    const u32 record = word(game, source);
    if (record == 0u) gt_core_null_object_check(game);
    const u32 answer = call_pointer(game, word(game, word(game, record) + 0x3Cu), {record}).v0;
    func_089D027C(game, key, answer);
    return gt_core_holder_destroy(game, frame.at(0u));
}

GT_FUNCTION(0x089D0348u, func_089D0348, Void, (Game &game)) {
    const u32 argument_value = word(game, 0x08D76DDCu + 0x8u);
    func_08BE9B60(game, 0x08D76DDCu, argument_value);
}

GT_FUNCTION(0x089D0398u, func_089D0398, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    const u32 list = func_08C03524(game);
    func_08BE9B60(game, list, word(game, list + 8u));
    put(game, list + 0x10u, list + 4u);
    put(game, list + 0x14u, 0u);
    put(game, list + 0xCu, list + 4u);
    put(game, list + 8u, 0u);
    return list + 4u;
}

// --- the destructors ------------------------------------------------------------------------------------------
// 0x089D05FC (a0 = this): stores the two vtables (0 and +0x38), releases the four handles at +0x188..+0x17C, then walks the
// two 0xC-byte elements at +0x16C and +0x160 downwards from end (+0x178) to begin (+0x160) releasing each one's block,
// releases +0x154, then the block at +0x150 (unless it is the empty sentinel 0x08D74FD0) and finally 0x08995714(this).
GT_FUNCTION(0x089D05FCu, func_089D05FC, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x30u);
    const u32 begin = self + 0x160u;
    put(game, self, 0x08CC9D60u);
    put(game, self + 0x38u, 0x08CC9FB8u);
    gt_core_holder_destroy(game, self + 0x188u);
    gt_core_holder_destroy(game, self + 0x184u);
    gt_core_holder_destroy(game, self + 0x180u);
    gt_core_holder_destroy(game, self + 0x17Cu);
    if (begin != 0u) {
        u32 cursor = self + 0x178u;
        while (begin != cursor) {
            cursor -= 0xCu;
            const u32 first = word(game, cursor);
            const u32 last = word(game, cursor + 4u);
              // a1 = [s0+4] and a2 = s3 (sp+1) are what the original leaves for this call
            func_08C02614(game, first, last, frame.at(1u));
            const u32 block = word(game, cursor);
              // the original's a1 after the sll (a1 = bytes), a2 = 4 set before the release call
            if (block != 0u) func_08A5BC54(game, block);
        }
    }
    gt_core_holder_destroy(game, self + 0x154u);
    const u32 stored = word(game, self + 0x150u);
    const u32 minus_twelve = stored - 0xCu;
    if (minus_twelve != 0x08D74FD0u) {
          // addiu a1, zero, -1 in the delay slot of the 0x08B60804 call
        if (static_cast<s32>(func_08B60804(game, stored - 4u, 0xFFFFFFFFu)) <= 0) {
              // addu a1, sp, zero in the delay slot of the 0x08B8542C call
            func_08B8542C(game, minus_twelve);
        }
    }
    return func_08995714(game, self);
}

GT_FUNCTION(0x089D0860u, func_089D0860, Void, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 object = func_08A5BC20(game, 0x1D0u, 0x4u);
    func_089D0704(game, object);
    put(game, frame.at(0u), object);
    func_0899537C(game, out, frame.at(0u));
}

// 0x089D08B0 (size 0x1D0): func_089D0704, then func_0899537C(this, &block).
GT_FUNCTION(0x089D08B0u, func_089D08B0, Word, (Game &game, u32 container)) {
    Frame frame(game, 0x20u);
    const u32 object = func_08A5BC20(game, 0x1D0u, 4u);
    func_089D0704(game, object);
    put(game, frame.at(0u), object);
    return func_0899537C(game, container, frame.at(0u));
}

GT_FUNCTION(0x089D0900u, func_089D0900, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        func_08994FD4(game, self);
        put(game, self, 0x08CC9D60u);
        put(game, self + 0x38u, 0x08CC9FB8u);
        const u32 flags = (word(game, self + 0x14Cu) | 1u) & ~0x7Eu;
        put(game, self + 0x134u, 0x3E4CCCCDu);
        put(game, self + 0x14Cu, flags);
        put(game, self + 0x150u, 0x08D74FDCu);
        put(game, self + 0x130u, 1u);
        put(game, self + 0x13Cu, 0x3F800000u);
        put(game, self + 0x12Cu, 1u);
        put(game, self + 0x138u, 0x3F800000u);
        put(game, self + 0x140u, 0x3F000000u);
        put(game, self + 0x144u, 0u);
        put(game, self + 0x148u, 0u);
        func_08969188(game, self + 0x154u, 0x08CF6ED8u);
        put(game, self + 0x15Cu, 0x41800000u);
        put(game, self + 0x158u, 0x41800000u);
        for (u32 i = 0; i < 6u; ++i) put(game, self + 0x160u + 4u * i, 0u);
        put(game, self + 0x178u, 0u);
        func_08A76AA0(game, self + 0x17Cu);
        func_08A76AA0(game, self + 0x180u);
        func_08A76AA0(game, self + 0x184u);
        func_08969188(game, self + 0x188u, 0x08CF6ED8u);
        const u32 e0 = word(game, self + 0xE0u);
        put(game, self + 0x1BCu, 0xFFFFFFFFu);
        put(game, self + 0xE0u, e0 & ~(1u << 24));
        put(game, self + 0x18Cu, 0u);
        put(game, self + 0x190u, 0u);
        put(game, self + 0x194u, 0u);
        put(game, self + 0x198u, 0u);
        put(game, self + 0x19Cu, 0xFFFFFFFFu);
        put(game, self + 0x1A0u, 0xFFFFFFFFu);
        put(game, self + 0x1A4u, 0xFFFFFFFFu);
        put(game, self + 0x1A8u, 0xFFFFFFFFu);
        put(game, self + 0x1B0u, 0u);
        put(game, self + 0x1B4u, 0xFFFFFFFFu);
        put(game, self + 0x1B8u, 0u);
        put(game, self + 0x1C0u, 0u);
        put8(game, self + 0x1C4u, 0u);
    }
    func_089689C8(game, self, 1u);
}

GT_FUNCTION(0x089D0B80u, func_089D0B80, Void, (Game &game)) {
    u32 object;
    {
        Frame frame(game, 0x10u);
        object = func_08C03524(game);
    }
    func_089D0A5C(game, object);
}

GT_FUNCTION(0x089D0BA0u, func_089D0BA0, Word, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 made = frame.at(0u);
    func_089D0860(game, made);
    if (out != made) gt_core_holder_reset(game, out, word(game, made));
    return gt_core_holder_destroy(game, made);
}

// func_089D1720(this, a1): func_08994B6C(this); this[0x1A4] = func_089CFCCC(this, this[0x198]); func_089CFE68(this, a1, 0); the vectors at this + 0x160 and this + 0x16C are cleared and released (func_08C02614 destroys their elements, func_08A5BC54 frees the blocks); two temporaries made by func_08969188(&t, D_08CF6ED8)
// go to func_089CDA4C(this, a1, &t) and func_089CDDF8(this, a1, &t) and are destroyed (func_08A5B9EC); then the string slots this[0x17C], this[0x180] and this[0x184] each take a fresh func_08A76AAC(&t, D_08CF6ED8) value (func_08A5BAD8(slot, *t)) and the temporary is destroyed. v0 = the last call's result.
// Branches the routes do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included): `if (self + slot != frame.at(temp)) (void)call_set(rt, ctx, 0x08A5BAD8u, {self + slot, word(rt, frame.at(temp))`
GT_FUNCTION(0x089D1720u, func_089D1720, Word, (Game &game, u32 self, u32 extra)) {
    u32 result = 0u;
    Frame frame(game, 0x50u);
    func_08994B6C(game, self, extra);
    const u32 made = func_089CFCCC(game, self, word(game, self + 0x198u));
    put(game, self + 0x1A4u, made);
    func_089CFE68(game, self, extra, 0u);
    {
        u32 vector = self + 0x160u;
        u32 slot = frame.at(1u);
        const u32 begin = word(game, vector), end = word(game, vector + 4u), capacity = word(game, vector + 8u);
        put(game, vector, 0u);
        put(game, vector + 4u, 0u);
        put(game, vector + 8u, 0u);
        put(game, frame.at(0x24u), begin);
        put(game, frame.at(0x24u + 8u), capacity);
        put(game, frame.at(0x24u + 4u), end);  // the delay slot of the jal
        func_08C02614(game, begin, end, slot);
        const u32 block = word(game, frame.at(0x24u));
        const u32 words = static_cast<u32>(signed_of(word(game, frame.at(0x24u + 8u)) - block) >> 2);
        if (block != 0u) (void)func_08A5BC54(game, block);
    }
    {
        u32 vector = self + 0x16Cu;
        u32 slot = frame.at(0u);
        const u32 begin = word(game, vector), end = word(game, vector + 4u), capacity = word(game, vector + 8u);
        put(game, vector, 0u);
        put(game, vector + 4u, 0u);
        put(game, vector + 8u, 0u);
        put(game, frame.at(0x18u), begin);
        put(game, frame.at(0x18u + 8u), capacity);
        put(game, frame.at(0x18u + 4u), end);  // the delay slot of the jal
        func_08C02614(game, begin, end, slot);
        const u32 block = word(game, frame.at(0x18u));
        const u32 words = static_cast<u32>(signed_of(word(game, frame.at(0x18u + 8u)) - block) >> 2);
        if (block != 0u) (void)func_08A5BC54(game, block);
    }
    const u32 first = frame.at(0x14u), second = frame.at(0x10u);
    func_08969188(game, first, 0x08CF6ED8u);
    func_089CDA4C(game, self, extra, first);
    gt_core_holder_destroy(game, first);
    func_08969188(game, second, 0x08CF6ED8u);
    func_089CDDF8(game, self, extra, second);
    result = gt_core_holder_destroy(game, second);
    for (const auto [slot, temp] : {std::pair<u32, u32>{0x17Cu, 0xCu}, {0x180u, 8u}, {0x184u, 4u}}) {
        func_08A76AAC(game, frame.at(temp), 0x08CF6ED8u);
        if (self + slot != frame.at(temp)) (void)gt_core_holder_reset(game, self + slot, word(game, frame.at(temp)));
        result = gt_core_holder_destroy(game, frame.at(temp));
    }
    return result;
}

// func_089D27A8(this, x): after func_08A00AB0, a visible list (func_08968C38) under the lock 0x08CF5134 —
// when its cursor is valid (func_089CE170) — refreshes (func_089D1908) and lays out its rows
// +0x1B0..+0x1B4 (func_089CE23C; func_08A009CC unless the row is the header +0x154); the cursor row, when
// focus is pending (+0x1C0, unless bit 24 of +0xE0), focuses its target (+0x188 or the row; func_08968C84,
// func_089AFF3C) — pending cleared.
GT_FUNCTION(0x089D27A8u, func_089D27A8, Void, (Game &game, u32 self, u32 x)) {
    constexpr u32 kLock = 0x08CF5134u;
    {
        Frame frame(game, 0x20u);
        (void)func_08A00AB0(game, self, x);
        if (func_08968C38(game, self) == 0u) return;
        (void)gt_libc_page_heap_heap_lock(game, kLock);
        if (static_cast<s32>(func_089CE170(game, self, word(game, self + 408u))) >= 0) {
            (void)func_089D1908(game, self, x);
            for (auto row = static_cast<s32>(word(game, self + 432u)); !(static_cast<s32>(word(game, self + 436u)) < row); ++row) {
                const auto index = static_cast<u32>(row);
                u32 item = func_089CE23C(game, self, index);
                if (item != 0u) {
                    const u32 header = word(game, self + 340u);
                    if (header == 0u || item != header) (void)func_08A009CC(game, self, x, item);
                }
                if (func_08969330(game, self) == 0u || index != word(game, self + 408u)) continue;
                if (word(game, self + 448u) != 0u && (word(game, self + 224u) & 0x1000000u) == 0u) {
                    if (const u32 target = word(game, self + 392u); target != 0u) item = target;
                    if (item != 0u && func_08968C84(game, item) != 0u) (void)func_089AFF3C(game, x, item);
                }
                put(game, self + 448u, 0u);
            }
        }
    }
    gt_libc_page_heap_heap_unlock(game, kLock);
}

// 0x089D291C(self = a0, value = a1): rebuilds the self's two object lists under the heap lock at 0x08CF5134.
// Lock; take first = self->+0x198 and last = self->+0x19C (storing `first` back to +0x19C when they differ, else
// last = -1); unlock; 0x089CE09C(self, first) zero returns 0. A map at sp+0x20 (0x08A983D8(..., 0x08CF6ED8)) is
// filled: when 0x089CFC00(self, first) is zero, 0x089CEE5C(self, first, 1), 0x089CE9B8(self, first, 0), 0x089CF978 and
// 0x089CF8C8 (both non-zero to go on), then holder slots sp+0x1C / sp+0x18: 0x08A98C1C(&slot, 1) -> reset the map's
// value, reset slot +0x14 of the map's word to the new holder; every path continues where the map's word at +0 and the
// holder at sp+0x20 are non-zero: two holders at sp+0x28 / sp+0x2C (0x08A76AA0), a holder from `value` at sp+0x14 with
// 0x08A76AAC, the map reset, a holder at sp+0x24 and the virtual at vtable +0xCC of self->+0x180 with (self->+0x180,
// &sp+0x24, 2, &sp+0x28); then, when self->+0x184 is set and last != first, the same with three holders (sp+0x28,
// sp+0x2C, sp+0x30), two integer holders from `first` / `last` (0x08A85B1C), slot 0xCC with (..., &sp+0x24, 3,
// &sp+0x28). Every holder is destroyed (0x08A5B9EC) and the map's holder too; v0 is 0x089CE09C's zero or the last
// destroy's.
// The compared cases need a0 = a live self with +0x180/+0x184 object pointers (shapes: a0 struct 416, those + ptr).
GT_FUNCTION(0x089D291Cu, func_089D291C, Void, (Game &game, u32 self, u32 value)) {
    u32 kept_v1 = 0u;
    Frame frame(game, 0x70u);
    const u32 map = frame.at(0x20u);
    gt_libc_page_heap_heap_lock(game, 0x08CF5134u);
    const u32 first = word(game, self + 0x198u);
    u32 last = word(game, self + 0x19Cu);
    if (first != last) put(game, self + 0x19Cu, first);
    else last = 0xFFFFFFFFu;
    gt_libc_page_heap_heap_unlock(game, 0x08CF5134u);
    if (func_089CE09C(game, self, first) == 0u) {
        return;
    }
    func_08A983D8(game, map, 0x08CF6ED8u);
    bool skip_construction = func_089CFC00(game, self, first) != 0u;
    if (!skip_construction) {
        func_089CEE5C(game, self, first, 1u);
        func_089CE9B8(game, self, first, 0u);
        skip_construction = func_089CF978(game, self, first) == 0u ||
                            func_089CF8C8(game, self, first) == 0u;
    }
    if (!skip_construction) {
        const u32 temp = frame.at(0x1Cu);
        func_08A98C1C(game, temp, 1u);
        gt_core_holder_reset(game, map, word(game, temp));
        gt_core_holder_destroy(game, temp);
        const u32 next = word(game, word(game, map) + 0x14u);
        adhoc_new_integer_object(game, frame.at(0x18u), first);
        if (next != frame.at(0x18u)) (void)gt_core_holder_reset(game, next, word(game, frame.at(0x18u)));
        gt_core_holder_destroy(game, frame.at(0x18u));
    }
    u32 first_slot = 0u;
    if (word(game, self + 0x180u) != 0u && word(game, map) != 0u) {
        first_slot = frame.at(0x28u);
        for (u32 slot = first_slot; slot != frame.at(0x30u); slot += 4u) (void)func_08A76AA0(game, slot);
        put(game, frame.at(0x10u), value);
        func_08A76AAC(game, frame.at(0x14u), frame.at(0x10u));
        if (first_slot != frame.at(0x14u))
            gt_core_holder_reset(game, first_slot, word(game, frame.at(0x14u)));
        gt_core_holder_destroy(game, frame.at(0x14u));
        if (frame.at(0x2Cu) != map) (void)gt_core_holder_reset(game, frame.at(0x2Cu), word(game, map));
        func_08A76AA0(game, frame.at(0x24u));
        const u32 object = word(game, self + 0x180u);
        if (object == 0u) (void)gt_core_null_object_check(game);
        const u32 table = word(game, object);
        kept_v1 = word(game, table + 0xCCu);
        call_address(game, kept_v1, {object, frame.at(0x24u), 2u, first_slot});
        gt_core_holder_destroy(game, frame.at(0x24u));
        for (u32 slot = frame.at(0x2Cu);;) {
            gt_core_holder_destroy(game, slot);
            if (slot == first_slot) break;
            slot -= 4u;
        }
    }
    if (word(game, self + 0x184u) != 0u && last != first) {
        const u32 second_slot = frame.at(0x28u);
        for (u32 slot = second_slot; slot != frame.at(0x34u); slot += 4u) (void)func_08A76AA0(game, slot);
        put(game, frame.at(8u), value);
        func_08A76AAC(game, frame.at(0xCu), frame.at(8u));
        if (second_slot != frame.at(0xCu))
            gt_core_holder_reset(game, second_slot, word(game, frame.at(0xCu)));
        gt_core_holder_destroy(game, frame.at(0xCu));
        adhoc_new_integer_object(game, frame.at(4u), first);
        if (frame.at(0x2Cu) != frame.at(4u))
            gt_core_holder_reset(game, frame.at(0x2Cu), word(game, frame.at(4u)));
        gt_core_holder_destroy(game, frame.at(4u));
        adhoc_new_integer_object(game, frame.at(0u), last);
        if (frame.at(0x30u) != frame.at(0u))
            gt_core_holder_reset(game, frame.at(0x30u), word(game, frame.at(0u)));
        gt_core_holder_destroy(game, frame.at(0u));
        func_08A76AA0(game, frame.at(0x24u));
        const u32 object = word(game, self + 0x184u);
        if (object == 0u) (void)gt_core_null_object_check(game);
        const u32 table = word(game, object);
        kept_v1 = word(game, table + 0xCCu);
        call_address(game, kept_v1, {object, frame.at(0x24u), 3u, second_slot});
        gt_core_holder_destroy(game, frame.at(0x24u));
        for (u32 slot = frame.at(0x30u);;) {
            gt_core_holder_destroy(game, slot);
            if (slot == second_slot) break;
            slot -= 4u;
        }
    }
    gt_core_holder_destroy(game, map);
}

GT_FUNCTION(0x089D2EA8u, func_089D2EA8, Void, (Game &game, u32 a0, u32 a1)) {
    const u32 member = a0 + 0x17Cu;
    if (member == a1) return;
    gt_core_holder_reset(game, member, word(game, a1));
}

GT_FUNCTION(0x089D2FB0u, func_089D2FB0, Void, (Game &game, u32 a0, u32 a1)) {
    const u32 member = a0 + 0x180u;
    if (member == a1) return;
    gt_core_holder_reset(game, member, word(game, a1));
}

GT_FUNCTION(0x089D30B8u, func_089D30B8, Void, (Game &game, u32 a0, u32 a1)) {
    const u32 member = a0 + 0x184u;
    if (member == a1) return;
    gt_core_holder_reset(game, member, word(game, a1));
}

// Passes a member to the visitor through a temporary field descriptor, then releases its name string.
GT_FUNCTION(0x089D3CBCu, func_089D3CBC, Void, (Game &game, u32 self, u32 visitor)) {
    const Frame frame(game, 0x30u);
    const u32 table = word(game, visitor);
    put(game, frame.at(0x8u), 0x08D74FD0u + 0xCu);
    put(game, frame.at(0xCu), 0xFFFFFFFFu);
    put(game, frame.at(0x4u), 0x08CCD9F0u);
    put(game, frame.at(0x10u), self + 0x140u);
    call_pointer(game, word(game, table + 0x8u), {visitor, frame.at(0x4u), self + 0x140u, table});
    const u32 text = word(game, frame.at(0x8u));
    const u32 header = text - 0xCu;
    put(game, frame.at(0x4u), 0x08CCD990u);
    if (header == 0x08D74FD0u) return;
    if (static_cast<s32>(func_08B60804(game, text - 0x4u, 0xFFFFFFFFu)) <= 0)
        func_08B8542C(game, header);
}

} // namespace gt::game
