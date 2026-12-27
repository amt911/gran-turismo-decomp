// Functions from 08BD4000 on, in address order.
#include "gt/functions/0890.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

// func_08BD4270(this, arg): s2 = this + 0xC; func_08909B00(s2, arg); s6 = func_08BD2DC4(arg, (signed byte) this[0x24]). With this[0x20] == 1: p = func_08AF296C(arg) (s3), func_08BD3210(p, p[0], p[1]), fp = func_08BD2E5C(sp + 0x10, arg, 0); k = func_089099A0(s2) (0: skip to the end); k == 1: x = func_08906304(fp, this[4][0][0x30] + func_089099FC(s2, 0) * 48 + 4) and
// func_08AF10C4(p, this) with f12 = x; otherwise func_08909A28(s2) / func_08909A38(s2) give (b, c) and func_08BD344C(sp + 0x50, b, c, sp + 0x20) with the record {sp[0x20] = p, this, s6, this[4][0], fp} (sp[0x24..0x30]); its five result words are copied to sp + 0x34..0x44. The end: func_08AF1124(p), func_08AF29C4(arg) and func_08AF1068(p, arg, (result ^ 1) & 0xFF).
// With this[0x20] != 1: p = this[4]; func_089099A0(s2) == 0 ends; 1: func_08AFA170(p[0], func_089099FC(s2, 0), p, s6); otherwise (func_08909A28(s2), func_08909A38(s2)) = (b, c), sp[0] = p, sp[4] = s6, func_08AF8904(p[0], p), func_08BD2F8C(sp + 8, b, c, sp) and func_08AF8434(sp[8][0]), func_08AF8434(sp[0][0]). v0 = the last callee's.
// The delay slots: s3 (= the answer of func_08AF296C) before func_08BD3210's result is dropped, s0 = this[4] before the call of func_089099A0 (k), s7 = s0[0] on both paths of the k == 1 test, s1 = func_08909A28's answer before func_08909A38.
// Branches the compared cases do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included): `if (word(rt, self + 0x20u) == 1u) {`; `if (kind != 0u) {`; `if (kind == 1u) {`; `} else {`; `for (u32 i = 0u; i < 5u; ++i) put(rt, frame.at(0x34u + 4u * i), word(rt, frame.at(0x50u + 4u * i)));`; `if (kind == 0u) return;`; `if (call_set(rt, ctx, 0x089099A0u, {sub}) == 1u) {`
GT_FUNCTION(0x08BD4270u, func_08BD4270, Void, (Game &game, u32 self, u32 arg)) {
    Frame frame(game, 0xA0u);
    const u32 sub = self + 0xCu;
    func_08909B00(game, sub, arg);
    const u32 chosen = func_08BD2DC4(game, arg, static_cast<u32>(static_cast<s32>(static_cast<s8>(u8_at(game, self + 0x24u)))));
    if (word(game, self + 0x20u) == 1u) {
        const u32 pointer = func_08AF296C(game, arg);
        func_08BD3210(game, pointer, word(game, pointer), word(game, pointer + 4u));
        const u32 built = func_08BD2E5C(game, frame.at(0x10u), arg, 0u);
        const u32 inner = word(game, self + 4u);
        const u32 kind = func_089099A0(game, sub);
        if (kind != 0u) {
            const u32 first = word(game, inner);  // s7: loaded in the delay slot of the bne
            if (kind == 1u) {
                const u32 index = func_089099FC(game, sub, 0u);
                const u32 table = word(game, first + 0x30u) + index * 48u + 4u;
                const float result = func_08906304(game, built, table);
                const float next_f0 = result;
                func_08AF10C4(game, pointer, self, next_f0);
            } else {
                const u32 b = func_08909A28(game, sub);
                const u32 c = func_08909A38(game, sub);
                put(game, frame.at(0x24u), self);
                put(game, frame.at(0x28u), chosen);
                put(game, frame.at(0x2Cu), first);
                put(game, frame.at(0x30u), built);
                put(game, frame.at(0x20u), pointer);  // the delay slot of the jal
                func_08BD344C(game, frame.at(0x50u), b, c, frame.at(0x20u));
                for (u32 i = 0u; i < 5u; ++i) put(game, frame.at(0x34u + 4u * i), word(game, frame.at(0x50u + 4u * i)));
            }
        }
        func_08AF1124(game, pointer);
        const u32 flag = func_08AF29C4(game, arg);
        func_08AF1068(game, pointer, arg, (flag ^ 1u) & 0xFFu);
        return;
    }
    const u32 inner = word(game, self + 4u);
    const u32 kind = func_089099A0(game, sub);
    if (kind == 0u) return;
    if (func_089099A0(game, sub) == 1u) {
        const u32 first = word(game, inner);
        const u32 index = func_089099FC(game, sub, 0u);
        func_08AFA170(game, first, index, inner, chosen);
        return;
    }
    const u32 b = func_08909A28(game, sub);
    const u32 c = func_08909A38(game, sub);
    put(game, frame.at(4u), chosen);
    put(game, frame.at(0u), inner);
    func_08AF8904(game, word(game, inner), inner);
    func_08BD2F8C(game, frame.at(8u), b, c, frame.at(0u));
    func_08AF8434(game, word(game, word(game, frame.at(8u))));
    func_08AF8434(game, word(game, word(game, frame.at(0u))));
}

// 0x08BD44C4 (a0 = record, a1 = context): after the lock 0x08909B30(record + 0xC), the kind word +0x20 picks the path: 3 ->
// 0x08AF2978(context, record, float +0x28); other than 2 -> 0x08AF213C(record, context, 0); 2 -> 0x08BD2E04 and 0x08BD2DDC(context, signed byte +0x24)
// then 0x089099A0(record + 0xC) says how to continue: zero ends; 1 -> 0x08906304(first, table +0x30 of **(record + 4) + 48 * 0x089099FC() + 4)
// gives the float for 0x08AF2978(context, record); other -> 0x08909A28/0x08909A38 and 0x08BD32F8 build a 20-byte result at sp+0x40
// (arguments context, record, ..., at sp+0x10) that is copied to sp+0x24.
GT_FUNCTION(0x08BD44C4u, func_08BD44C4, Word, (Game &game, u32 record, u32 context)) {
    Frame frame(game, 0x80u);
    const u32 lock = record + 0xCu;
    func_08909B30(game, lock, context);
    const u32 kind = word(game, record + 0x20u);
    if (kind == 3u) {
        return func_08AF2978(game, context, record, float_at(game, record + 0x28u));
    }
    if (kind != 2u) {
        return func_08AF213C(game, record, context);
    }
    const u32 value_six = func_08BD2E04(game, frame.at(0u), context, 0u);
    const u32 inner = word(game, record + 4u);
    const u32 saved_result = func_08BD2DDC(game, context, static_cast<u32>(s8_at(game, record + 0x24u)));
    const u32 answer = func_089099A0(game, lock);
    if (answer == 0u) return answer;
    const u32 fifth = word(game, inner);
    if (answer == 1u) {
        const u32 index = func_089099FC(game, lock, 0u);
        const u32 table = word(game, fifth + 0x30u) + index * 48u + 4u;
        const float scale = func_08906304(game, value_six, table);
        return func_08AF2978(game, context, record, scale);
    }
    const u32 answer_2 = func_08909A28(game, lock);
    const u32 first = answer_2;
    const u32 second = func_08909A38(game, lock);
    put(game, frame.at(0x10u), context);
    put(game, frame.at(0x14u), record);
    put(game, frame.at(0x18u), saved_result);
    put(game, frame.at(0x1Cu), fifth);
    put(game, frame.at(0x20u), value_six);
    func_08BD32F8(game, frame.at(0x40u), first, second, frame.at(0x10u));
    put(game, frame.at(0x24u), word(game, frame.at(0x40u)));
    put(game, frame.at(0x28u), word(game, frame.at(0x44u)));
    put(game, frame.at(0x2Cu), word(game, frame.at(0x48u)));
    put(game, frame.at(0x30u), word(game, frame.at(0x4Cu)));
    put(game, frame.at(0x34u), word(game, frame.at(0x50u)));
    return word(game, frame.at(0x50u));
}

// func_08BD4724(self, target): applies the entry self+0xC (negative = every entry) of self+4's table to target. Mode
// self+0x10 other than 1 hands it to func_08AFA0F0 / func_08AFA170 with the code func_08BD2DC4(target, (s8)self+0x14).
// Mode 1 works on target's block func_08AF296C(target): for each selected 0x30-byte entry of the table that
// func_089063A8(table, code, index) accepts, the weight func_08906304(func_08BD2E5C(..., target, 0), entry+4) goes to
// func_08AF10C4(block, func_08BD2EB4(self, &index) or self); then func_08AF1124(block) and
// func_08AF1068(block, target, !func_08AF29C4(target)).
GT_FUNCTION(0x08BD4724u, func_08BD4724, Void, (Game &game, u32 self, u32 target)) {
    Frame frame(game, 0x60u);
    const u32 code = func_08BD2DC4(game, target, static_cast<u32>(static_cast<s32>(static_cast<s8>(u8_at(game, self + 0x14u)))));
    if (word(game, self + 0x10u) != 1u) {
        const u32 index = word(game, self + 0xCu);
        const u32 holder = word(game, self + 4u);
        if (signed_of(index) < 0) {
            func_08AFA0F0(game, word(game, holder), holder, code);
        } else {
            func_08AFA170(game, word(game, holder), index, holder, code);
        }
        return;
    }
    const u32 block = func_08AF296C(game, target);
    func_08BD3210(game, block, word(game, block), word(game, block + 4u));
    put(game, frame.at(0x20u), func_08BD2E5C(game, frame.at(4u), target, 0u));
    const u32 table = word(game, word(game, self + 4u));
    const u32 only = word(game, self + 0xCu);
    if (signed_of(only) < 0) {
        u32 entry = word(game, table + 0x30u);
        const u32 end = entry + u16_at(game, table + 0x10u) * 0x30u;
        for (u32 index = 0u; entry != end; entry += 0x30u, ++index) {
            if (func_089063A8(game, table, code, index) == 0u) continue;
            put(game, frame.at(0u), index);
            const u32 slot = func_08BD2EB4(game, self, frame.at(0u));
            const float answer = func_08906304(game, word(game, frame.at(0x20u)), entry + 4u);
            const float weight = answer;
            func_08AF10C4(game, block, slot, weight);
        }
    } else if (func_089063A8(game, table, code, only) != 0u) {
        const float answer_2 = func_08906304(game, word(game, frame.at(0x20u)), word(game, table + 0x30u) + only * 0x30u + 4u);
        func_08AF10C4(game, block, self, answer_2);
    }
    func_08AF1124(game, block);
    const u32 still = func_08AF29C4(game, target);
    func_08AF1068(game, block, target, (still ^ 1u) & 0xFFu);
}

// 0x08BD48FC switches on the word at +0x10: 3 hands the float at +0x18 with (a1, this) to 0x08AF2978 and returns; anything
// but 2 goes to 0x08AF213C(this). For 2 it reads the table held at word(this + 4) (word +0x30 entries, u16 +0x10 of
// 0x30-byte records), asks 0x089063A8 whether the key matches one record (the signed byte at +0x14 when the word at +0x0C is
// negative, or its value as an index) and then formats that record's float at +4 through 0x08906304 into 0x08AF2978(a1,
// record). The split when the word at +0x0C is negative is "every record" (0x08BD2EB4 supplies the index each time) against
// one record. v0 = the last call's answer (the table span when the loop is empty).
GT_FUNCTION(0x08BD48FCu, func_08BD48FC, Word, (Game &game, u32 self, u32 argument_value)) {
    u32 result = 0u;
    Frame frame(game, 0x50u);
    const u32 kind = word(game, self + 0x10u);
    if (kind == 3u) {
        return func_08AF2978(game, argument_value, self, float_at(game, self + 0x18u));
    }
    if (kind != 2u) {
        return func_08AF213C(game, self, argument_value);
    }
    const u32 formatter = func_08BD2E04(game, frame.at(4u), argument_value, 0u);
    const u32 key_byte = static_cast<u32>(s8_at(game, self + 0x14u));
    const u32 holder = word(game, self + 4u);
    const u32 key = func_08BD2DDC(game, argument_value, key_byte);
    const u32 index = word(game, self + 0xCu);
    const u32 object = word(game, holder);
    if (static_cast<s32>(index) >= 0) {
        if ((result = func_089063A8(game, object, key, index)) == 0u) return result;
        const u32 record = word(game, object + 0x30u) + index * 48u;
        const float formatted = func_08906304(game, formatter, record + 4u);
        return func_08AF2978(game, argument_value, self, formatted);
    }
    const u32 entries = word(game, object + 0x30u);
    const u32 span = static_cast<u32>(u16_at(game, object + 0x10u)) * 48u;
    u32 record = entries;
    const u32 end = entries + span;
    u32 entry_index = 0u;
    if (record == end) return span;
    do {
        if ((result = func_089063A8(game, object, key, entry_index)) != 0u) {
            put(game, frame.at(0u), entry_index);
            const u32 value = func_08BD2EB4(game, self, frame.at(0u));
            const float formatted = func_08906304(game, formatter, record + 4u);
            result = func_08AF2978(game, argument_value, value, formatted);
        }
        record += 0x30u;
        ++entry_index;
    } while (record != end);
    return result;
}

// Releases the holder at self+0x10, then stores the base vtable 0x08CBF488 at self and returns it.
GT_FUNCTION(0x08BD5108u, func_08BD5108, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    const u32 holder = word(game, self + 0x10u);
    put(game, self, 0x08CC5570u);
    func_08B34888(game, holder);
    if (word(game, holder + 0x2Cu) == 0u) {
        func_08B34B24(game, holder);
        const u32 held = word(game, holder + 0x38u);
        if (held != 0u) {
            call_virtual(game, held, 0u, {held, word(game, holder + 0x34u)});
            put(game, holder + 0x38u, 0u);
            put(game, holder + 0x34u, 0u);
        }
        func_08B28BE0(game);
        func_08B64654(game, holder);
    } else {
        u32 first = 0u;
        u32 second = 0u;
        put(game, holder + 0x2Cu, word(game, holder + 0x2Cu) - 1u);
        if (word(game, holder + 0x2Cu) == 0u) {
            const u32 held = word(game, holder + 0x34u);
            if (held != 0u) {
                second = word(game, holder + 0x38u);
                first = held;
                put(game, holder + 0x34u, 0u);
                put(game, holder + 0x38u, 0u);
            }
            if (u8_at(game, holder + 0x30u) != 0u) func_08B34C1C(game, holder);
        }
        func_08B34B24(game, holder);
        if (first != 0u) call_virtual(game, first, 8u, {first});
        if (second != 0u) call_virtual(game, second, 0u, {second, first});
    }
    put(game, self, 0x08CBF488u);
    return 0x08CBF488u;
}

GT_FUNCTION(0x08BD5374u, func_08BD5374, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CBF488u);
    return 0x08CBF488u;
}

GT_FUNCTION(0x08BD5384u, func_08BD5384, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CBF488u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BD5AF4u, func_08BD5AF4, Void, (Game &game, u32 a0, u32 a1)) {
    const u32 current = word(game, a1);
    const u32 sum = current + a0;
    if (current != 0u) put(game, a1, sum);
}

GT_FUNCTION(0x08BD5B0Cu, func_08BD5B0C, Void, (Game &game, u32 a0, u32 a1)) {
    const u32 current = word(game, a1);
    const u32 sum = current + a0;
    if (current != 0u) put(game, a1, sum);
}

GT_FUNCTION(0x08BD5B24u, func_08BD5B24, Void, (Game &game, u32 a0, u32 a1)) {
    const u32 current = word(game, a1);
    const u32 sum = current + a0;
    if (current != 0u) put(game, a1, sum);
}

GT_FUNCTION(0x08BD5B3Cu, func_08BD5B3C, Void, (Game &game, u32 a0, u32 a1)) {
    const u32 current = word(game, a1);
    const u32 sum = current + a0;
    if (current != 0u) put(game, a1, sum);
}

GT_FUNCTION(0x08BD5B54u, func_08BD5B54, Void, (Game &game, u32 a0, u32 a1)) {
    const u32 current = word(game, a1);
    const u32 sum = current + a0;
    if (current != 0u) put(game, a1, sum);
}

GT_FUNCTION(0x08BD5BECu, func_08BD5BEC, Void, (Game &game, u32 a0, u32 a1)) {
    const u32 current = word(game, a1);
    const u32 sum = current + a0;
    if (current != 0u) put(game, a1, sum);
}

GT_FUNCTION(0x08BD5D0Cu, func_08BD5D0C, Word, (Game &game, u32 self)) {
    const u32 target = word(game, self + 0x8u);
    put(game, self + 0x10u, 0x08BD696Cu);
    put(game, self + 0x14u, self);
    put(game, target + 0x78u, self);
    put(game, target + 0x74u, 0x08BD6860u);
    put(game, target + 0x6Cu, 0u);
    put(game, target + 0x70u, 0u);
    return 0x08BD6860u;
}

GT_FUNCTION(0x08BD5D3Cu, func_08BD5D3C, Word, (Game &)) {
    return 0x08BD787Cu;
}

GT_FUNCTION(0x08BD5D48u, func_08BD5D48, Word, (Game &)) {
    return 0x08BD74BCu;
}

GT_FUNCTION(0x08BD5E00u, func_08BD5E00, Word, (Game &game, u32 self, u32 a1)) {
    const u32 enable = a1 & 0xFFu;
    const u32 target = word(game, self + 8u);
    if (enable != 0u) {
        put(game, target + 0x6Cu, 0x08BD7070u);
        put(game, target + 0x74u, 0x08BD6E64u);
        put(game, target + 0x70u, self);
        put(game, target + 0x78u, self);
        return target;
    }
    put(game, target + 0x78u, self);
    put(game, target + 0x74u, 0x08BD6E64u);
    put(game, target + 0x6Cu, 0u);
    put(game, target + 0x70u, 0u);
    return 0x08BD6E64u;
}

GT_FUNCTION(0x08BD5E54u, func_08BD5E54, Word, (Game &game, u32 self)) {
    const u32 target = word(game, self + 0x8u);
    put(game, self + 0x10u, 0x08BD6F70u);
    put(game, self + 0x14u, self);
    put(game, target + 0x78u, self);
    put(game, target + 0x74u, 0x08BD6E64u);
    put(game, target + 0x6Cu, 0u);
    put(game, target + 0x70u, 0u);
    return 0x08BD6E64u;
}

GT_FUNCTION(0x08BD5E84u, func_08BD5E84, Word, (Game &game, u32 self, u32 a1)) {
    const u32 enable = a1 & 0xFFu;
    const u32 target = word(game, self + 8u);
    if (enable != 0u) {
        put(game, target + 0x6Cu, 0x08BD6A6Cu);
        put(game, target + 0x74u, 0x08BD6860u);
        put(game, target + 0x70u, self);
        put(game, target + 0x78u, self);
        return target;
    }
    put(game, target + 0x78u, self);
    put(game, target + 0x74u, 0x08BD6860u);
    put(game, target + 0x6Cu, 0u);
    put(game, target + 0x70u, 0u);
    return 0x08BD6860u;
}

GT_FUNCTION(0x08BD5ED8u, func_08BD5ED8, Word, (Game &game, u32 a0)) {
    const u32 child = word(game, a0 + 12u);
    if (child == 0u) return child;
    {
        const u32 table = word(game, child);
        const u32 method = word(game, table + 4u);
        low_word_before(game, table);
        return call_address(game, method, {child}).v0;
    }
}

GT_FUNCTION(0x08BD5EFCu, func_08BD5EFC, Word, (Game &game, u32 a0)) {
    const u32 child = word(game, a0 + 12u);
    if (child == 0u) return child;
    {
        const u32 table = word(game, child);
        const u32 method = word(game, table + 4u);
        low_word_before(game, table);
        return call_address(game, method, {child}).v0;
    }
}

// Copies the shared-pointer pair of the weak reference at a1 (object +0x20, control block +0x24) into the pointer at a0 and returns it.
// Takes a use on the control block (its count at +4) only while that count is nonzero: an ll/sc loop, read again when it changed.
GT_FUNCTION(0x08BD7468u, func_08BD7468, Void, (Game &game, u32 out, u32 source)) {
    const u32 control = word(game, source + 0x24u);
    put(game, out + 4u, control);
    if (control != 0u) {
        for (;;) {
            const u32 uses = word(game, control + 4u);
            if (uses == 0u) break;
            if (word(game, control + 4u) == uses) {
                put(game, control + 4u, uses + 1u);
                break;
            }
        }
    }
    const u32 object = word(game, source + 0x20u);
    put(game, out, object);
}

// Copies the shared-pointer pair of the weak reference at a1 (object +0x20, control block +0x24) into the pointer at a0 and returns it.
// Takes a use on the control block (its count at +4) only while that count is nonzero: an ll/sc loop, read again when it changed.
GT_FUNCTION(0x08BD7828u, func_08BD7828, Void, (Game &game, u32 out, u32 source)) {
    const u32 control = word(game, source + 0x24u);
    put(game, out + 4u, control);
    if (control != 0u) {
        for (;;) {
            const u32 uses = word(game, control + 4u);
            if (uses == 0u) break;
            if (word(game, control + 4u) == uses) {
                put(game, control + 4u, uses + 1u);
                break;
            }
        }
    }
    const u32 object = word(game, source + 0x20u);
    put(game, out, object);
}

} // namespace gt::game
