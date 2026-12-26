// Functions from 088E8000 on, in address order.
#include "gt/functions/088A.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/088E.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

// func_088E8078(this, on): as func_088E80C0 with the flag +0x17, the display's +0x35 and the virtuals
// +0x5C / +0x60.
GT_FUNCTION(0x088E8078u, func_088E8078, Word, (Game &game, u32 self, u32 a1)) {
    const u32 on = a1 & 0xFFu;
    const u32 display = word(game, self + 740u);
    put8(game, self + 23u, static_cast<u8>(static_cast<u8>(on)));
    if (display != 0u && word(game, self + 28u) == 0u) put8(game, display + 53u, static_cast<u8>(static_cast<u8>(on)));
    const u32 object = word(game, self + 12u);
    return call_address(game, word(game, word(game, object) + (u8_at(game, self + 23u) != 0u ? 92u : 96u)), {object}).v0;
}

// func_088E80C0(this, on): sets the flag +0x16 (and the attached display's +0x34 when there is no
// override +0x1C), then the object +0xC's virtual +0x68 (on) or +0x6C (off).
GT_FUNCTION(0x088E80C0u, func_088E80C0, Word, (Game &game, u32 self, u32 a1)) {
    const u32 on = a1 & 0xFFu;
    const u32 display = word(game, self + 740u);
    put8(game, self + 22u, static_cast<u8>(static_cast<u8>(on)));
    if (display != 0u && word(game, self + 28u) == 0u) put8(game, display + 52u, static_cast<u8>(static_cast<u8>(on)));
    const u32 object = word(game, self + 12u);
    return call_address(game, word(game, word(game, object) + (u8_at(game, self + 22u) != 0u ? 104u : 108u)), {object}).v0;
}

// func_088E8108(this) -> whether it switched to busy: only when func_08B1A844 says no, with an object
// (+0xC), not busy (+0x10), pending (+0x11) and the display's (+0x2B0) +0x2C clear — then +0x10 = 1 and
// +0x11 = 0; an already busy one also answers 1.
GT_FUNCTION(0x088E8108u, func_088E8108, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        if (func_08B1A844(game) != 0u) return;
    }
    if (word(game, self + 12u) == 0u) return;
    if (u8_at(game, self + 16u) != 0u) {
        return;
    }
    if (u8_at(game, self + 17u) == 0u || word(game, word(game, self + 688u) + 44u) != 0u) return;
    put8(game, self + 16u, 1u);
    put8(game, self + 17u, 0u);
}

GT_FUNCTION(0x088E82E4u, func_088E82E4, Word, (Game &game, u32 table, u32 index)) {
    if (index != 0xFFFFFFFFu) {
        return word(game, table + index * 4u + 0x2A4u);
    }
    u32 sum = 0u;
    for (u32 slot = 0u; slot < 3u; ++slot) sum += word(game, table + slot * 4u + 0x2A4u);
    return sum;
}

// Copies a byte of the attached object, when there is one.
GT_FUNCTION(0x088E832Cu, func_088E832C, Word, (Game &game, u32 self)) {
    u32 value = word(game, self + 0x2E4u);
    if (value != 0u) {
        value = u8_at(game, value + 0x36u);
        put8(game, self + 0x18u, static_cast<u8>(value));
    }
    return value;
}

GT_FUNCTION(0x088E8348u, func_088E8348, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    u32 result = 1u;
    if (word(game, self + 0x1Cu) != 0u) {
        result = 0u;
        if (word(game, self + 0x2E4u) != 0u && word(game, self + 0x24u) != 0u)
            result = u8_at(game, func_088E7EA0(game, self) + 5u) != 0u ? 1u : 0u;
    }
    return result;
}

GT_FUNCTION(0x088E845Cu, func_088E845C, Word, (Game &game, u32 a0)) {
    u32 result = 0u;
    u32 kept_v1 = 0u;
    kept_v1 = word(game, a0 + 0x2E4u);
    result = word(game, a0 + 0x2E0u);
    if (kept_v1 != 0u) return word(game, kept_v1 + 0x30u);
    return result;
}

// func_088E8474(this) -> 0 when the byte at +0x2B4 is clear; else 1 when the word at +0x1FC is -1 or
// more; else whether the bytes at +0x14 and +0x15 are both set.
GT_FUNCTION(0x088E8474u, func_088E8474, Word, (Game &game, u32 self)) {
    u32 result = 0u;
    if (u8_at(game, self + 0x2B4u) != 0u) {
        if (static_cast<s32>(word(game, self + 0x1FCu)) >= -1) result = 1u;
        else if (u8_at(game, self + 0x14u) != 0u && u8_at(game, self + 0x15u) != 0u) result = 1u;
    }
    return result;
}

GT_FUNCTION(0x088E84B0u, func_088E84B0, Void, (Game &)) {
}

// 0x088E84B8: store a2/a3 at self + 0x2D8/+0x2DC; when the object at self + 0x2E4 exists and self + 0x1C is
// clear, store them there too (at +0x18/+0x1C).
GT_FUNCTION(0x088E84B8u, func_088E84B8, Void, (Game &game, u32 self, u32, u32 a2, u32 a3)) {
    const u32 target = word(game, self + 0x2E4u);
    put(game, self + 0x2D8u, a2);
    put(game, self + 0x2DCu, a3);
    if (target == 0u) return;
    const u32 link = word(game, self + 0x1Cu);
    if (link != 0u) return;
    put(game, target + 0x18u, a2);
    put(game, target + 0x1Cu, a3);
}

// 0x088E84E4 (a0 = object, a1 kept): 0x088D0918(a0 + 0x30), then a tail call of 0x088E84B8(a0, a1, -1, -1).
GT_FUNCTION(0x088E84E4u, func_088E84E4, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_088D0918(game, self + 0x30u);
    frame.close();
    func_088E84B8(game, self, 0u, 0xFFFFFFFFu, 0xFFFFFFFFu);
}

GT_FUNCTION(0x088E8518u, func_088E8518, Void, (Game &game, u32 self, u32 a1)) {
    const u32 flag = a1 & 0xFFu;
    {
        Frame frame(game, 0x10u);
        const u32 ready = u8_at(game, self + 0x30u + 0x26u);
        if (ready == 0u) func_088D08B8(game, self + 0x30u, flag);
    }
    func_088E84B8(game, self, flag, 0xFFFFFFFFu, 0xFFFFFFFFu);
}

// 0x088E855C (a0 = the object, a2 = x, a3 = y): a leaf that returns the pair (v0, v1) of the range it computes: the bounds are the object's
// words at +0x2D8 (lo) and +0x2DC (hi), or the bounds of the node at +0x2E4 (its words at +0x18 and +0x1C) when that node exists and the
// word at +0x1C is 1. A lo of -1 is "unset": both unset gives (-1, -1). Otherwise v0 = x - lo, and v1 = y - hi - (x < v0), with
// (v0, v1) = (0, 0) when v1 is negative.
GT_FUNCTION(0x088E855Cu, func_088E855C, DoubleWord, (Game &game, u32 object, u32, u32 x, u32 y)) {
    u64 result = 0u;
    const u32 unset = 0xFFFFFFFFu;
    const u32 node = word(game, object + 0x2E4u);
    u32 lo = word(game, object + 0x2D8u);
    u32 hi = word(game, object + 0x2DCu);
    if (node != 0u && word(game, object + 0x1Cu) == 1u) {
        lo = word(game, node + 0x18u);
        hi = word(game, node + 0x1Cu);
    }
    const u32 span = x - lo;
    if (lo == unset) {
        result = pair(unset, unset);
        if (hi == unset) return result;
    }
    const u32 borrow = x < span ? 1u : 0u;
    const u32 rest = y - hi - borrow;
    result = pair(span, rest);
    if (static_cast<s32>(rest) >= 0) return result;
    return pair(0u, 0u);
}

// func_088E85C4(this) -> the word at +0x38 of the object at +0x2E4 when it is set and +0x1C is 1,
// the word at +0x8 otherwise.
GT_FUNCTION(0x088E85C4u, func_088E85C4, Word, (Game &game, u32 self)) {
    const u32 object = word(game, self + 0x2E4u);
    u32 value = word(game, self + 0x8u);
    if (object != 0u && word(game, self + 0x1Cu) == 1u) value = word(game, object + 0x38u);
    return value;
}

// func_088E85E8(this) -> the flag byte at +0x2B7, except when the object at +0x2E4 exists and the
// mode at +0x1C is 1: then whether both the flag and that object's byte at +3 are set.
GT_FUNCTION(0x088E85E8u, func_088E85E8, Word, (Game &game, u32 a0)) {
    const u32 flag = u8_at(game, a0 + 0x2B7u);
    const u32 other = word(game, a0 + 0x2E4u);
    u32 result = flag;
    if (other != 0u && word(game, a0 + 0x1Cu) == 1u) {
        result = (flag != 0u && u8_at(game, other + 0x3u) != 0u) ? 1u : 0u;
    }
    return result;
}

// 0x088E862C (a0 = object, a1 = a byte): when the object at +0x2E4 exists and the word at +0x1C is 0, stores the byte at +0x36 of it.
GT_FUNCTION(0x088E862Cu, func_088E862C, Void, (Game &game, u32 object, u32 a1)) {
    u32 answer = 0u;
    const u32 inner = word(game, object + 0x2E4u);
    const u32 next_a1 = a1 & (0xFFu);
    if (inner == 0u) return;
    answer = word(game, object + 0x1Cu);
    if (answer == 0u) put8(game, inner + 0x36u, static_cast<u8>(next_a1));
}

// The pending kind of the attached record, or 0 when there is nothing new.
GT_FUNCTION(0x088E864Cu, func_088E864C, Word, (Game &game, u32 self)) {
    const u32 record = word(game, self + 0x2E4u);
    u32 result = 0u;
    if (record != 0u) {
        const u32 kind = u8_at(game, record + 0x36u);
        if (kind != 0u && word(game, self + 0x1Cu) == 0u && u8_at(game, self + 0x18u) != kind) result = kind;
    }
    return result;
}

GT_FUNCTION(0x088E8688u, func_088E8688, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 ready = word(game, self + 0x2E4u);
    if (ready == 0u) return ready;
    const u32 target = word(game, self + 0x24u);
    if (target == 0u) return target;
    const u32 busy = word(game, self + 0x1Cu);
    if (busy != 0u) return busy;
    const u32 entry = func_088E7EA0(game, self);
    put8(game, entry + 5u, 1u);
    return entry;
}

// func_088E86D0(this, int *a, int *b) -> whether a pair is known (+0x2B4): the slot +0x2E4's signed bytes
// +0x3E / +0x3D when its entry (func_088E7EA0(this, 1)) is live (+0x5), or this's +0x2A1 / +0x2A0
// without a slot.
GT_FUNCTION(0x088E86D0u, func_088E86D0, Word, (Game &game, u32 self, u32 a, u32 b)) {
    auto signed_byte = [&](u32 at) {
        return static_cast<u32>(s8_at(game, at));
    };
    u32 result = 0u;
    if (u8_at(game, self + 0x2B4u) != 0u) {
        const u32 slot = word(game, self + 0x2E4u);
        if (slot == 0u) {
            put(game, a, signed_byte(self + 0x2A1u));
            put(game, b, signed_byte(self + 0x2A0u));
            result = 1u;
        } else {
            Frame frame(game, 0x20u);
            const u32 entry = func_088E7EA0(game, self);
            if (entry != 0u && signed_byte(entry + 0x5u) != 0u) {
                put(game, a, signed_byte(slot + 0x3Eu));
                put(game, b, signed_byte(word(game, self + 0x2E4u) + 0x3Du));
                result = 1u;
            }
        }
    }
    return result;
}

// func_088E8778(this, a, b) -> whether the pair (a, b) was taken (+0x2C0 / +0x2BC, bytes +0x2A1 / +0x2A0, and
// the slot +0x2E4's +0x3E / +0x3D unless +0x1C is set): only when known (+0x2B4), the slot's entry is live,
// the state (func_088E85C4) is not 3 and a changed.
GT_FUNCTION(0x088E8778u, func_088E8778, Word, (Game &game, u32 self, u32 a, u32 b)) {
    if (u8_at(game, self + 692u) == 0u) return 0u;
    Frame frame(game, 0x20u);
    const u32 slot = word(game, self + 740u);
    if (slot != 0u) {
        const u32 entry = func_088E7EA0(game, self);
        if (entry == 0u || u8_at(game, entry + 5u) == 0u) {
            return 0u;
        }
    }
    if (func_088E85C4(game, self) == 3u || word(game, self + 704u) == a) {
        return 0u;
    }
    put(game, self + 704u, a);
    put(game, self + 700u, b);
    put8(game, self + 672u, static_cast<u8>(b));
    put8(game, self + 673u, static_cast<u8>(a));
    if (slot != 0u && word(game, self + 28u) == 0u) {
        put8(game, slot + 61u, static_cast<u8>(b));
        put8(game, word(game, self + 740u) + 62u, static_cast<u8>(a));
    }
    return 1u;
}

// func_088E884C(this, a, b, c) -> with the object (+0xC), not busy (+0x10) and shown (+0x2B4): the object's
// virtual +0xCC(this + 0x2B0, a, b, c), kept in +0x11 and returned; else 0.
GT_FUNCTION(0x088E884Cu, func_088E884C, Word, (Game &game, u32 self, u32 a1, u32 a2, u32 a3)) {
    const u32 object = word(game, self + 12u);
    if (object == 0u || u8_at(game, self + 16u) != 0u || u8_at(game, self + 692u) == 0u) return 0u;
    Frame frame(game, 0x10u);
    const u32 result = call_pointer(game, word(game, word(game, object) + 204u), {object, self + 688u, a1, a2, a3}).v0;
    put8(game, self + 17u, result);
    return u8_at(game, self + 17u);
}

// 0x088E89CC: sets the two flag bytes at +0x13 and +0x14 of the object, then jumps into 0x088D08B0 with the
// sub-object at +0x30 as a0 (tail call; v0 = the object, v1 = 1 as the asm leaves them).
GT_FUNCTION(0x088E89CCu, func_088E89CC, Void, (Game &game, u32 object)) {
    put8(game, object + 0x14u, 1u);
    put8(game, object + 0x13u, 1u);
    func_088D08B0(game, object + 0x30u);
}

GT_FUNCTION(0x088E89E4u, func_088E89E4, Void, (Game &game, u32 a0)) {
    u32 answer_2 = 0u;
    u32 answer = 0u;
    answer = u8_at(game, a0 + 0x13u);
    if (answer == 0u) return;
    answer_2 = u8_at(game, a0 + 0x14u);
    if (answer_2 == 0u) return;
    put8(game, a0 + 0x14u, 0u);
    put8(game, a0 + 0x13u, 0u);
}

// func_088E8CC0(this): resets the race state +0x30 (func_088D1A90, func_088D07C0) and the table +0x200
// (func_088D0514); flags +0x13..+0x17 = 0, 0, 1, 0, 1.
GT_FUNCTION(0x088E8CC0u, func_088E8CC0, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        (void)func_088D1A90(game, self + 48u);
        (void)func_088D07C0(game, self + 48u);
        func_088D0514(game, self + 512u);
    }
    put8(game, self + 23u, 1u);
    put8(game, self + 19u, 0u);
    put8(game, self + 20u, 0u);
    put8(game, self + 21u, 1u);
    put8(game, self + 22u, 0u);
}

// 0x088E8D1C: 0x088E85C4 on the record at +0x30 gives a kind (v1); when the record's +0x54 is zero, kind 3 runs 0x088E8A44 (a1 = 7),
// a kind other than 0 that is below the +0x14 limit runs it with a1 = 0, and the byte at +0x2A2 is cleared; otherwise kind 0 or 7
// stores word +0x14 as a halfword at +0x20 and tail-jumps to 0x088E8A44 (a1 = 3).
GT_FUNCTION(0x088E8D1Cu, func_088E8D1C, Void, (Game &game, u32 object)) {
    const u32 record = object + 0x30u;
    Frame frame(game, 0x10u);
    const u32 state = func_088E85C4(game, object);
    const u32 flag = word(game, record + 0x54u);
    if (flag != 0u) {
        if (state == 0u || state == 7u) {
            put16(game, object + 0x20u, word(game, record + 0x14u));
            func_088E8A44(game, object, 3u);
        }
        return;
    }
    if (state == 3u) {
        func_088E8A44(game, object, 7u);
    } else if (state == 0u) {
    } else {
        const s32 level = s16_at(game, object + 0x20u);
        if (level + 1 < static_cast<s32>(word(game, record + 0x14u))) func_088E8A44(game, object, 0u);
    }
    put8(game, object + 0x2A2u, 0u);
}

// func_088E9054(this, a, b, flag, x): func_088D1BD0 on the race state (+0x30) with the colour the
// object +0xC gives (virtual +0x38), a, b, flag and x.
GT_FUNCTION(0x088E9054u, func_088E9054, Word, (Game &game, u32 self, u32 a, u32 b, u32 a3, float x)) {
    const u32 flag = a3 & 0xFFu;
    Frame frame(game, 0x40u);
    const u32 object = word(game, self + 12u);
    const u32 colour = call_pointer(game, word(game, word(game, object) + 56u), {object, a, b, a3}).v0;
    for (u32 k = 0u; k < 16u; k += 4u) put(game, frame.at(k), word(game, colour + k));
    return func_088D1BD0(game, self + 48u, frame.at(0u), a, b, flag, x);
}

// 0x088E9258 (a0 / a2 = the two records, a1 = the selector 0..5): the two are compared field by field - 0: the flag
// pair (word(+0xC) != 0 and word(+4) == 1 and 0x088E85E8) of each, signed; 1: word(+0x48), signed; 2: float(+0x30);
// 3: word(+0xAC), unsigned; 4: 0x088D09CC(+0x30) of each, unsigned; 5: 0x088A595C(word(+0xC) + 8) of each, signed.
// Selectors above 5 answer 0.
GT_FUNCTION(0x088E9258u, func_088E9258, Word, (Game &game, u32 first, u32 a1, u32 second)) {
    Frame frame(game, 0x10u);
    u32 answer = 0u;
    switch (a1) {
    case 0u: {
        u32 left = 0u;
        if (word(game, first + 0xCu) != 0u && word(game, first + 4u) == 1u)
            left = func_088E85E8(game, first) != 0u ? 1u : 0u;
        const u32 masked = left & 0xFFu;
        u32 right = 0u;
        if (word(game, second + 0xCu) != 0u && word(game, second + 4u) == 1u)
            right = func_088E85E8(game, second) != 0u ? 1u : 0u;
        answer = static_cast<s32>(right) < static_cast<s32>(masked) ? 1u : 0u;
        break;
    }
    case 1u:
        answer = static_cast<s32>(word(game, second + 0x48u)) < static_cast<s32>(word(game, first + 0x48u)) ? 1u : 0u;
        break;
    case 2u:
        answer = float_at(game, second + 0x30u) < float_at(game, first + 0x30u) ? 1u : 0u;
        break;
    case 3u:
        answer = word(game, first + 0xACu) < word(game, second + 0xACu) ? 1u : 0u;
        break;
    case 4u: {
        const u32 left = func_088D09CC(game, first + 0x30u);
        const u32 right = func_088D09CC(game, second + 0x30u);
        answer = left < right ? 1u : 0u;
        break;
    }
    case 5u: {
        const u32 left = word(game, first + 0xCu);
        if (left != 0u) {
            const u32 right = word(game, second + 0xCu);
            if (right != 0u) {
                const u32 left_key = CarParameter_race_class_id(game, left + 8u);
                const u32 right_key = CarParameter_race_class_id(game, right + 8u);
                answer = static_cast<s32>(left_key) < static_cast<s32>(right_key) ? 1u : 0u;
            }
        }
        break;
    }
    default:
        break;
    }
    return answer;
}

GT_FUNCTION(0x088E939Cu, func_088E939C, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    put(game, self + 8u, 9u);
    put(game, self, 0xFFFFFFFFu);
    put(game, self + 4u, 3u);
    put(game, self + 0xCu, 0u);
    put8(game, self + 0x10u, 0u);
    put8(game, self + 0x11u, 0u);
    put8(game, self + 0x12u, 0u);
    put8(game, self + 0x13u, 0u);
    put8(game, self + 0x14u, 0u);
    put8(game, self + 0x15u, 1u);
    put8(game, self + 0x16u, 0u);
    put8(game, self + 0x17u, 1u);
    put8(game, self + 0x18u, 0u);
    put8(game, self + 0x19u, 0u);
    put(game, self + 0x1Cu, 0u);
    put16(game, self + 0x20u, 0xFFFFu);
    put8(game, self + 0x22u, 0u);
    put(game, self + 0x24u, 0u);
    put(game, self + 0x28u, 0u);
    put(game, self + 0x2Cu, 0u);
    put(game, self + 0x1FCu, 0xFFFFFFFFu);
    func_088D0578(game, self + 0x200u);
    put8(game, self + 0x2A0u, 0xFFu);
    put8(game, self + 0x2A1u, 0u);
    put8(game, self + 0x2A2u, 0u);
    const u32 s1 = static_cast<u32>(func_08B62344(game, 0x3Cu));
    func_08B28D34(game, s1);
    put(game, s1 + 0x2Cu, 0u);
    put8(game, s1 + 0x30u, 0u);
    put(game, s1 + 0x34u, 0u);
    put(game, s1 + 0x38u, 0u);
    put(game, self + 0x2D0u, 0u);
    put(game, self + 0x2D4u, 0u);
    put8(game, self + 0x2B4u, 1u);
    put(game, self + 0x2B0u, s1);
    put(game, self + 0x2BCu, 0xFFFFFFFFu);
    put(game, self + 0x2C8u, 3u);
    put(game, self + 0x2D8u, 0xFFFFFFFFu);
    put(game, self + 0x2DCu, 0xFFFFFFFFu);
    put8(game, self + 0x2B5u, 0u);
    put8(game, self + 0x2B6u, 0u);
    put8(game, self + 0x2B7u, 0u);
    put(game, self + 0x2B8u, 0xFFFFFFFFu);
    put(game, self + 0x2C0u, 0u);
    put(game, self + 0x2C4u, 3u);
    put(game, self + 0x2E0u, 0u);
    put(game, self + 0x2E4u, 0u);
    put(game, self + 0x2E8u, 0x08CC3778u);
    put(game, self + 0x2F4u, 0u);
    put(game, self + 0x2ECu, 0u);
    put(game, self + 0x2F0u, 0u);
    for (u32 i = 0; i < 3u; ++i) put(game, self + 0x2A4u + 4u * i, 0u);
    return 0xFFFFFFFFu;
}

// Initialises a float and four words of 8.
GT_FUNCTION(0x088E9504u, func_088E9504, Word, (Game &game, u32 self, float f0)) {
    put(game, self + 0x10u, 8u);
    put_float(game, self, f0);
    put(game, self + 4u, 8u);
    put(game, self + 8u, 8u);
    put(game, self + 0xCu, 8u);
    return 8u;
}

// Forwards to the inner object's vtable slot 0x8C, when there is one.
GT_FUNCTION(0x088E9804u, func_088E9804, Void, (Game &game, u32 first, u32 second, u32 owner)) {
    if (owner == 0u) return;
    const u32 inner = word(game, owner + 0x134u);
    if (inner == 0u) return;
    const u32 table = word(game, inner);
    call_address(game, word(game, table + 0x8Cu), {inner, first, second});
}

GT_FUNCTION(0x088E9838u, func_088E9838, Void, (Game &game, u32 self, u32 from, u32 to)) {
    Frame frame(game, 0x60u);
    put(game, frame.at(8u), 0u);
    put(game, frame.at(0xCu), 0u);
    put(game, frame.at(0x10u), 0u);
    put(game, frame.at(0x14u), 0u);
    float value;
    if (from == to) {
        value = 1.0f;
    } else {
        const u32 first = func_088DA788(game, self, from);
        put(game, frame.at(8u), word(game, first + 0x14u));
        const u32 second = func_088DA788(game, self, from);
        put_float(game, frame.at(0xCu), float_at(game, second));
        const u32 third = func_088DA788(game, self, to);
        put(game, frame.at(0x10u), word(game, third + 0x14u));
        const u32 fourth = func_088DA788(game, self, to);
        put_float(game, frame.at(0x14u), float_at(game, fourth));
        if (RaceParameter_online_on(game, self + 4u) != 0u) {
            const u32 from_record = func_088DA788(game, self, from);
            put(game, frame.at(8u), word(game, from_record + 0x18u));
            const u32 to_record = func_088DA788(game, self, to);
            put(game, frame.at(0x10u), word(game, to_record + 0x18u));
        }
        const u64 pair = func_088D0F98(game, frame.at(8u), frame.at(0x10u), func_088FB028(game, func_088DB5C4(game, self)));
        put(game, frame.at(4u), static_cast<u32>(pair >> 32));
        put(game, frame.at(0x20u), static_cast<u32>(pair));
        put(game, frame.at(0x24u), static_cast<u32>(pair >> 32));
        put(game, frame.at(0u), static_cast<u32>(pair));
        float magnitude = float_at(game, frame.at(4u));
        u32 count = static_cast<u32>(pair);
        u32 sign;
        if (signed_of(count) < 0) {
            magnitude = -magnitude;
            count = 0u - count;
            sign = 1u;
        } else if (magnitude < 0.0f) {
            magnitude = -magnitude;
            count = 0u - count;
            sign = 1u;
        } else {
            sign = 0u;
        }
        if (signed_of(count) > 0) {
            value = func_088D4E84(game, self + 4u, sign) + 1.0f;
        } else {
            const float limit = func_088D4F64(game, self + 4u, sign);
            if (limit <= magnitude) {
                value = func_088D4E84(game, self + 4u, sign) + 1.0f;
            } else {
                const float second_limit = func_088D4F00(game, self + 4u, sign);
                if (second_limit < magnitude) {
                    const float a = func_088D4F00(game, self + 4u, sign);
                    const float b = func_088D4F64(game, self + 4u, sign);
                    const float c = func_088D4F00(game, self + 4u, sign);
                    const float d = func_088D4E84(game, self + 4u, sign);
                    value = ((magnitude - a) / (b - c)) * d + 1.0f;
                } else {
                    value = 1.0f;
                }
            }
        }
    }
    const u32 record = func_088DA788(game, self, to);
    put_float(game, record + 0x50u, value);
    const GuestResult result = call_virtual(game, word(game, self + 0x148u), 0x74u, {word(game, self + 0x148u), to}, {value});
}

// The race's per-frame notices: collects car keys (halfwords at race+0x13C) for each kind of event, tells the listener (race+0x134) through its
// virtual slots, records cars for the session (race+0x640), advances car states and finishes the cars past the time limit.
// Arguments: the race and the 64-bit time (low, high). Nothing is done without a world (race+0x148).
GT_FUNCTION(0x088E9B90u, func_088E9B90, Void, (Game &game, u32 race, u32, u32 time_lo, u32 time_hi)) {
    Frame frame(game, 0x70u);
    put(game, frame.at(0x28u), time_lo);
    put(game, frame.at(0x2Cu), time_hi);
    if (word(game, race + 0x148u) == 0u) return;
    const u32 rules = race + 4u;
    // Counters and results that the original keeps in its frame and reads back after the calls.
    const auto kept = [&](u32 offset) { return word(game, frame.at(offset)); };
    const auto keep = [&](u32 offset, u32 value) { put(game, frame.at(offset), value); };
    const auto key_at = [&](u32 index) { return u16_at(game, word(game, race + 0x138u) + index * 2u); };
    const auto car_of = [&](u32 key) { return word(game, race + 0xC0u) + key * 0x2F8u; };
    const auto keys = [&]() { return word(game, race + 0x13Cu); };
    const auto listener = [&]() { return word(game, race + 0x134u); };
    const auto skipped = [&](u32 car) {
        return u8_at(game, car + 0x55u) != 0u || u8_at(game, car + 0x57u) != 0u || u8_at(game, car + 0x56u) != 0u;
    };
    const auto notify = [&](u32 slot, u32 collected) {
        const u32 object = listener();
        if (object != 0u && collected != 0u) call_virtual(game, object, slot, {object, rules, keys(), collected});
    };
    // A record per collected car for the session (`started`: the byte +5).
    const auto record_cars = [&](u32 bound, bool started) {
        if (s32_at(game, frame.at(bound)) <= 0) return;
        for (u32 index = 0u; index != kept(bound); ++index) {
            const u32 key = u16_at(game, keys() + index * 2u);
            const u32 car = car_of(key);
            if (word(game, car + 0x1Cu) != 0u) continue;
            const u32 state = car + 0x30u;
            const u32 record = func_088E4C08(game, word(game, race + 0x640u), key);
            const u32 slot = word(game, state + 0x30u);
            put16(game, record, key);
            put16(game, record + 2u, word(game, state + 0x10u));
            put8(game, record + 4u, slot);
            put8(game, record + 5u, started ? 1u : 0u);
            put(game, record + slot * 4u + 0x10u, func_088D09A8(game, state, slot));
            const u32 body = word(game, word(game, race + 0xC0u) + key * 0x2F8u + 0xCu);
            const float velocity = call_virtual(game, body, 0x1Cu, {body}).f0;
            const u32 speed = truncated_word(psp_mul(velocity, float_of(0x40666666u)));
            if (started) {
                put16(game, record + 0xCu, 0u);
                put16(game, record + 0xEu, 0u);
            }
            put16(game, record + slot * 2u + 0x50u, speed);
            if (started) {
                put(game, record + 8u, word(game, state + 0x78u));
                put(game, record + 0x70u, word(game, state + 0x70u));
            } else {
                put(game, record + 0x70u, word(game, state + 0x140u));
            }
            put(game, record + 0x78u, word(game, race + 0x80u));
            put(game, record + 0x7Cu, word(game, race + 0x84u));
            func_088E4BC8(game, word(game, race + 0x640u), key);
        }
    };

    if (RaceParameter_with_ghost(game, rules) == 0u) func_088E9A6C(game, race);
    const u32 count = func_088DA160(game, race);
    const bool any = signed_of(count) > 0;
    func_088E9614(game, race);
    const u64 clock = func_088DAAF4(game, race);
    const u32 mode_a = static_cast<u32>(func_08B702B4(game, static_cast<u32>(clock), static_cast<u32>(clock >> 32), 0xEA60u, 0u));
    keep(0x1Cu, mode_a);
    keep(0x18u, RaceParameter_complete_type(game, rules));

    u32 collected = 0u;
    for (u32 index = 0u; any && index != count; ++index) {
        const u32 key = key_at(index);
        const u32 car = car_of(key);
        if (skipped(car) || u8_at(game, car + 0x8Bu) == 0u) continue;
        put16(game, keys() + collected * 2u, key);
        ++collected;
    }
    notify(0x60u, collected);
    collected = 0u;
    for (u32 index = 0u; any && index != count; ++index) {
        const u32 key = key_at(index);
        const u32 car = car_of(key);
        if (skipped(car) || u8_at(game, word(game, race + 0x618u)) == 0u) continue;
        if (word(game, car + 0x1Cu) != 0u || u8_at(game, car + 0x88u) == 0u || u8_at(game, car + 0x89u) != 0u) continue;
        put16(game, keys() + collected * 2u, key);
        ++collected;
    }
    notify(0x64u, collected);
    if (any) {
        collected = 0u;
        for (u32 index = 0u; index != count; ++index) {
            const u32 key = key_at(index);
            const u32 car = car_of(key);
            if (skipped(car) || word(game, car + 0x1Cu) != 0u || u8_at(game, car + 0x8Au) == 0u) continue;
            put16(game, keys() + collected * 2u, key);
            ++collected;
        }
        notify(0x68u, collected);
        keep(0x4u, 0u);
        for (u32 index = 0u; index != count; ++index) {
            const u32 key = key_at(index);
            const u32 car = car_of(key);
            if (skipped(car) || u8_at(game, car + 0x64u) == 0u || s32_at(game, car + 0x5Cu) <= 0) continue;
            if (s32_at(game, car + 0x1FCu) < -1) continue;
            const u32 at = kept(0x4u) * 2u;
            keep(0x4u, kept(0x4u) + 1u);
            put16(game, keys() + at, key);
        }
        if (kept(0x4u) != 0u) {
            notify(0x5Cu, kept(0x4u));
            if (word(game, race + 0x640u) != 0u && u8_at(game, race + 0x27u) != 0u) record_cars(0x4u, false);
        }
    }

    // the state pass
    keep(0xCu, RaceParameter_race_limit_laps(game, rules));
    keep(0x8u, RaceParameter_race_limit_minute(game, rules));
    keep(0x0u, 0u);      // cars collected
    keep(0x24u, 0u);     // cars done
    keep(0x20u, ~0u);    // the first one done
    keep(0x14u, ~0u);    // the first one past
    keep(0x10u, 0u);     // cars past
    for (u32 index = 0u; any && index != count; ++index) {
        const u32 key = key_at(index);
        const u32 car = car_of(key);
        if (skipped(car)) continue;
        const u32 state = car + 0x30u;
        u32 next = kept(0x0u);
        if (u8_at(game, state + 0x24u) != 0u) {
            put16(game, keys() + next * 2u, key);
            const u32 type = RaceParameter_start_type(game, rules);
            next = kept(0x0u) + 1u;
            const bool starting = type == 1u || RaceParameter_start_type(game, rules) == 6u;
            if (starting && word(game, state + 0x14u) == 1u) {
                if (signed_of(func_088DB2E4(game, race)) < 0 || signed_of(RaceParameter_rolling_player_grid(game, rules)) < 0) {
                    if (kept(0x14u) == ~0u) keep(0x14u, kept(0x0u));
                    keep(0x10u, kept(0x10u) + 1u);
                } else if (func_088DB2E4(game, race) == key && listener() != 0u) {
                    const u32 object = listener();
                    call_virtual(game, object, 0x44u, {object, rules, word(game, race + 0x138u), count});
                }
            }
            bool finished = false;
            if (kept(0x18u) == 1u) {
                finished = kept(0x8u) != 0u && s32_at(game, frame.at(0x1Cu)) >= s32_at(game, frame.at(0x8u));
            } else if (kept(0x18u) == 0u && kept(0xCu) != 0u) {
                finished = word(game, state + 0x14u) == kept(0xCu) + 1u;
            }
            if (finished) {
                keep(0x20u, kept(0x20u) != ~0u ? kept(0x20u) : kept(0x0u));
                keep(0x24u, kept(0x24u) + 1u);
                func_088E8518(game, car, 1u);
            }
            if (listener() != 0u && func_088D6310(game, rules) == 1u) {
                if (RaceParameter_with_ghost(game, rules) == 0u) {
                    const u32 object = listener();
                    call_virtual(game, object, 0xBCu, {object, key, key});
                } else {
                    const u32 target = word(game, car + 0x1FCu);
                    if (signed_of(target) >= 0) {
                        const u32 object = listener();
                        call_virtual(game, object, 0xBCu, {object, key, target});
                        const u32 world = word(game, race + 0x148u);
                        call_virtual(game, world, 0x48u, {world, target});
                    } else if (signed_of(target) < -1) {
                        const u32 object = listener();
                        call_virtual(game, object, 0xBCu, {object, key, 0xFFFFFFFFu});
                    }
                }
            }
        }
        if (func_088DAA84(game, race) != 0u && listener() != 0u && word(game, state + 0x44u) != word(game, state + 0x40u)) {
            const u32 viewer = word(game, race + 0x630u);
            const u32 behind = word(game, car + 0x70u);
            const u32 ahead = word(game, car + 0x74u);
            if (viewer != 0u && signed_of(behind) < signed_of(ahead)) func_088E77D0(game, viewer, key, key_at(ahead));
            const u32 reporter = listener();
            call_virtual(game, reporter, 0x74u, {reporter, rules, key, word(game, car + 0x74u), word(game, car + 0x70u)});
        }
        keep(0x0u, next);
    }
    if (listener() != 0u) {
        if (kept(0x0u) != 0u) {
            notify(0x50u, kept(0x0u));
            if (word(game, race + 0x640u) != 0u && u8_at(game, race + 0x27u) != 0u) record_cars(0x0u, true);
        }
        if (kept(0x10u) != 0u) {
            const u32 object = listener();
            call_virtual(game, object, 0x44u, {object, rules, keys() + kept(0x14u) * 2u, kept(0x10u)});
        }
        // the car states
        for (u32 index = 0u; any && index != count; ++index) {
            const u32 key = key_at(index);
            const u32 car = car_of(key);
            const u32 status = word(game, car + 0x84u);
            u32 slot = 0u;
            if (status == 1u) {
                func_088E8A44(game, car, 3u);
                slot = 0x9Cu;
            } else if (status == 3u) {
                func_088E8A44(game, car, 4u);
                slot = 0xA0u;
            } else if (status - 5u < 2u && u8_at(game, car + 0x57u) == 0u) {
                func_088E8A44(game, car, 7u);
                slot = 0xA4u;
            }
            if (slot == 0u) continue;
            const u32 object = listener();
            call_virtual(game, object, slot, {object, key});
        }
    }
    // the mode's closing report
    const u32 mode = kept(0x18u);
    if (mode == 0u) {
        if (kept(0x24u) != 0u) {
            const u32 object = listener();
            call_virtual(game, object, 0xA8u, {object, rules, keys() + kept(0x20u) * 2u, kept(0x24u), 0u, 1u});
        }
    } else if (mode == 1u) {
        if (kept(0x8u) != 0u && listener() != 0u && s32_at(game, frame.at(0x1Cu)) >= s32_at(game, frame.at(0x8u))) {
            if (RaceParameter_immediate_finish(game, rules) != 0u) {
                keep(0x24u, 0u);
                for (u32 index = 0u; any && index != count; ++index) {
                    const u32 key = key_at(index);
                    const u32 car = car_of(key);
                    const u32 at = kept(0x24u) * 2u;
                    if (u8_at(game, car + 0x55u) != 0u) continue;
                    put16(game, keys() + at, key);
                    keep(0x24u, kept(0x24u) + 1u);
                    func_088E8518(game, car, 0u);
                }
                if (any) keep(0x20u, 0u);
            }
            if (kept(0x24u) != 0u) {
                const u32 object = listener();
                call_virtual(game, object, 0x6Cu, {object, rules, keys() + kept(0x20u) * 2u, kept(0x24u), 0u, 1u});
            }
        }
    } else if (mode == 3u) {
        const u32 object = listener();
        if (object != 0u) call_virtual(game, object, 0xA8u, {object, rules, word(game, race + 0x138u), count, 0u, 1u});
    }
    // the cars past the time limit
    const u32 limit_minutes = func_088D5D34(game, rules);
    if (signed_of(limit_minutes) < 0) return;
    const u64 limit = static_cast<u64>(static_cast<s64>(signed_of(limit_minutes)) * 60000);
    collected = 0u;
    for (u32 index = 0u; any && index != count; ++index) {
        const u32 key = key_at(index);
        const u32 car = car_of(key);
        if (u8_at(game, car + 0x55u) != 0u) continue;
        const u64 taken = func_088E855C(game, car, 0u, kept(0x28u), kept(0x2Cu));
        if (static_cast<s64>(limit - taken) > 0) continue;
        put16(game, keys() + collected * 2u, key);
        ++collected;
        func_088E8518(game, car, 0u);
    }
    const u32 object = listener();
    if (object == 0u || collected == 0u) return;
    frame.close();
    call_virtual(game, object, 0x6Cu, {object, rules, keys(), collected, 0u, 1u});
}

GT_FUNCTION(0x088EAA7Cu, func_088EAA7C, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_088EAFA8(game, self, 0u);
    put(game, self, 0x08CC3800u);
    const u32 handle = func_08B0979C(game);
    put(game, self + 0x538u, func_08B0A458(game, handle, 5u));
}

GT_FUNCTION(0x088EAAC4u, func_088EAAC4, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CC3800u);
    return func_088EB168(game, self);
}

GT_FUNCTION(0x088EAAD4u, func_088EAAD4, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CC3800u);
    return func_088EB168(game, self);
}

GT_FUNCTION(0x088EAAE4u, func_088EAAE4, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC3800u);
    {
        Frame frame(game, 0x10u);
        func_088EB168(game, self);
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x088EAB18u, func_088EAB18, Word, (Game &)) {
    return 1u;
}

// Sets state 4 and calls virtual slot +0x40 of the member at +0x538.
GT_FUNCTION(0x088EAB7Cu, func_088EAB7C, Word, (Game &game, u32 self)) {
    put(game, self + 0x4E8u, 0x4u);
    const u32 member = word(game, self + 0x538u);
    const u32 vtable = word(game, member);
    low_word_before(game, vtable);
    return call_address(game, word(game, vtable + 0x40u), {member}).v0;
}

GT_FUNCTION(0x088EAB98u, func_088EAB98, Word, (Game &)) {
    return 1u;
}

// 0x088EABA0: a virtual call (slot 0xA4) on the object at a0 + 0x538.
GT_FUNCTION(0x088EABA0u, func_088EABA0, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    const u32 object = word(game, a0 + 0x538u);
    return call_virtual(game, object, 0xA4u, {object}).v0;
}

GT_FUNCTION(0x088EB168u, func_088EB168, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CC38B8u);
    return func_088ED12C(game, self);
}

GT_FUNCTION(0x088EB178u, func_088EB178, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CC38B8u);
    return func_088ED12C(game, self);
}

GT_FUNCTION(0x088EB188u, func_088EB188, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC38B8u);
    {
        Frame frame(game, 0x10u);
        func_088ED12C(game, self);
    }
    func_08B64654(game, self);
}

// Sets the value and its duration; a duration of 0 or less becomes 100.
GT_FUNCTION(0x088EB1D4u, func_088EB1D4, Void, (Game &game, u32 self, u32 a1, s32 duration)) {
    put(game, self + 0x590u, a1);
    if (duration > 0) {
        put(game, self + 0x594u, static_cast<u32>(duration));
        return;
    }
    put(game, self + 0x594u, 0x64u);
}

GT_FUNCTION(0x088EB1F0u, func_088EB1F0, Word, (Game &game, u32 self)) {
    return word(game, self + 1428u);
}

// Increments the counter at a1+0x570.
GT_FUNCTION(0x088EB1F8u, func_088EB1F8, Word, (Game &game, u32, u32 object)) {
    const u32 count = word(game, object + 0x570u) + 1u;
    put(game, object + 0x570u, count);
    return count;
}

// func_088EB1F8 with other constants:
GT_FUNCTION(0x088EB208u, func_088EB208, Word, (Game &game, u32, u32 object)) {
    const u32 count = word(game, object + 0x574u) + 1u;
    put(game, object + 0x574u, count);
    return count;
}

// func_088EAB7C with other constants:
GT_FUNCTION(0x088EB218u, func_088EB218, Word, (Game &game, u32 self)) {
    put(game, self + 0x4E8u, 0x4u);
    const u32 member = word(game, self + 0x538u);
    const u32 vtable = word(game, member);
    low_word_before(game, vtable);
    return call_address(game, word(game, vtable + 0x54u), {member}).v0;
}

GT_FUNCTION(0x088EB300u, func_088EB300, Word, (Game &game, u32 a0)) {
    return word(game, a0 + 0x530u) != 0u ? 1u : 0u;
}

GT_FUNCTION(0x088EB30Cu, func_088EB30C, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    u32 result = 0u;
    if (func_088EB300(game, self) != 0u) {
        const u32 object = word(game, self + 0x538u);
        result = call_pointer(game, word(game, word(game, object) + 0xA4u), {object}).v0 != 0u ? 1u : 0u;
    }
    return result;
}

// 0x088EB388: the word at +0x538 is the object, its vtable's slot 0xB4 answers.
GT_FUNCTION(0x088EB388u, func_088EB388, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    const u32 self = word(game, a0 + 0x538u);
    const u32 vtable = word(game, self);
    return call_pointer(game, word(game, vtable + 0xB4u), {self}).v0;
}

// 0x088EB410 (a0 = this): a 0x1B-byte descriptor on the stack (twelve 0xFFFF halfwords and three zero bytes) and a
// 0x120-byte buffer at stack + 0x20. The host at +0x538 is asked through +0x68 with the signed half at +0x57C,
// 0x08CA0AD8, the descriptor and 1, then through +0x70 with the answer; the results land at +0x55C and +0x11C. The
// buffer is cleared (0x08B36018, 0x120) and the same two calls run with the half at +0x580, 0x08CA0B14 and the buffer;
// the answers land at +0x558 and feed 0x088ED6F4(this, second answer) and the +0x84 virtual with the sign-extended
// halfword of the first one.
GT_FUNCTION(0x088EB410u, func_088EB410, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x150u);
    const u32 descriptor = frame.at(0u);
    const u32 buffer = frame.at(0x20u);
    for (u32 offset = 0u; offset < 0x18u; offset += 2u) put16(game, descriptor + offset, 0xFFFFu);
    put8(game, descriptor + 0x18u, 0u);
    put8(game, descriptor + 0x19u, 0u);
    put8(game, descriptor + 0x1Au, 0u);
    const u32 host = word(game, self + 0x538u);
    const u32 first = call_pointer(game, word(game, word(game, host) + 0x68u), {host, static_cast<u32>(s16_at(game, self + 0x57Cu)), 0x08CA0AD8u, 0u, descriptor, 1u}).v0;
    put(game, self + 0x55Cu, first);
    const u32 host2 = word(game, self + 0x538u);
    const u32 second = call_pointer(game, word(game, word(game, host2) + 0x70u), {host2, first}).v0;
    put(game, self + 0x11Cu, second);
    gt_libc_memset(game, buffer, 0u, 0x120u);
    const u32 host3 = word(game, self + 0x538u);
    const u32 third = call_pointer(game, word(game, word(game, host3) + 0x68u), {host3, static_cast<u32>(s16_at(game, self + 0x580u)), 0x08CA0B14u, 0u, buffer, 1u}).v0;
    put(game, self + 0x558u, third);
    const u32 host4 = word(game, self + 0x538u);
    const u32 fourth = call_pointer(game, word(game, word(game, host4) + 0x70u), {host4, third}).v0;
    func_088ED6F4(game, self, fourth);
    const u32 host5 = word(game, self + 0x538u);
    return call_pointer(game, word(game, word(game, host5) + 0x84u), {host5, static_cast<u32>(static_cast<s32>(static_cast<s16>(third)))}).v0;
}

GT_FUNCTION(0x088EB644u, func_088EB644, Word, (Game &game, u32 self, u32 other)) {
    u32 result = 0u;
    bool tail = false;
    u32 object = 0u;
    u32 vtable = 0u;
    u32 target = 0u;
    u32 tail_arg = 0u;
    {
        Frame frame(game, 0x10u);
        const u32 first = word(game, self + 0x538u);
        call_pointer(game, word(game, word(game, first) + 0x80u), {first, word(game, other + 4u)});
        const u32 second = word(game, self + 0x538u);
        result = call_pointer(game, word(game, word(game, second) + 0x80u), {second, word(game, other + 8u)}).v0;
        if (word(game, other + 0x10u) != 0u) {
            object = word(game, self + 0x538u);
            vtable = word(game, object);
            target = word(game, vtable + 0x80u);
            tail_arg = word(game, other + 0xCu);
            tail = true;
        }
    }
    if (tail) {
        low_word_before(game, target);
        return call_pointer(game, target, {object, tail_arg}).v0;
    }
    return result;
}

GT_FUNCTION(0x088EB6C4u, func_088EB6C4, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    {
        u32 object = word(game, a0 + 0x538u);
        return call_pointer(game, word(game, word(game, object) + 0xE0u), {object}).v0;
    }
}

GT_FUNCTION(0x088EB6ECu, func_088EB6EC, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    {
        u32 object = word(game, a0 + 0x538u);
        return call_pointer(game, word(game, word(game, object) + 0xE4u), {object}).v0;
    }
}

// func_088EB6C4 with other constants:
GT_FUNCTION(0x088EB72Cu, func_088EB72C, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    {
        u32 object = word(game, a0 + 0x538u);
        return call_pointer(game, word(game, word(game, object) + 0xB0u), {object}).v0;
    }
}

GT_FUNCTION(0x088EB7B4u, func_088EB7B4, Word, (Game &game, u32 self)) {
    return u8_at(game, self + 1464u);
}

GT_FUNCTION(0x088EB7BCu, func_088EB7BC, Word, (Game &game, u32 self)) {
    return u8_at(game, self + 1465u);
}

// 0x088EB7C4 (a0 = object): store the four vtable results at +0x548/+0x54C/+0x550, return 6 when the
// +0xBC virtual reports, else run the +0x10 virtual and return 0.
GT_FUNCTION(0x088EB7C4u, func_088EB7C4, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_088EB530(game, self);
    const u32 object1 = word(game, self + 0x538u);
    put(game, self + 0x548u, call_address(game, word(game, word(game, object1) + 0x94u), {object1}).v0);
    const u32 object2 = word(game, self + 0x538u);
    put(game, self + 0x54Cu, call_address(game, word(game, word(game, object2) + 0x90u), {object2}).v0);
    const u32 object3 = word(game, self + 0x538u);
    put(game, self + 0x550u, call_address(game, word(game, word(game, object3) + 0x98u), {object3}).v0);
    const u32 object4 = word(game, self + 0x538u);
    const u32 report = call_address(game, word(game, word(game, object4) + 0xBCu), {object4}).v0;
    if (report != 0u) { low_word_before(game, 6u); return 6u;  }
    const u32 table = word(game, self);
    call_address(game, word(game, table + 0x10u), {self});
    return 0u;
}

// func_088F0F9C with other constants:
GT_FUNCTION(0x088EB954u, func_088EB954, Word, (Game &game, u32 a0, u32 a1)) {
    return func_088EB868(game, a1, (a0));
}

// Sets up the screen: resets its four slots, registers the handlers and the widget callbacks; 0 if the widget is not ready.
GT_FUNCTION(0x088EB964u, func_088EB964, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 widget = word(game, self + 0x538u);
    if (call_pointer(game, word(game, word(game, widget) + 0x9Cu), {widget}).v0 == 0u) {
        func_08B0A998(game, 0x25u);
        return 0u;
    }
    put8(game, self + 0x588u, 0u);
    u32 slot = self;
    for (u32 i = 0; i != 4u; ++i) {
        put(game, slot + 0x598u, 0xFFFFFFFFu);
        put(game, slot + 0x5A8u, 0u);
        slot += 0x4u;
    }
    put(game, 0x08CDD564u + 0x1Cu, 0x088EC61Cu);
    put(game, 0x08CDD400u, 0x088EBCBCu);
    put(game, 0x08CDD3B0u + 0x18u, 0x088EC3C4u);
    put(game, 0x08CDD3E0u, 0x088EBCFCu);
    put(game, 0x08CDD564u + 0x18u, 0x088EC56Cu);
    put(game, 0x08CDD3B0u + 0x14u, 0x088EC328u);
    func_08B08544(game, word(game, self + 0x538u), 0x088EB1F8u, self);
    func_08B0859C(game, word(game, self + 0x538u), 0x088EB208u, self);
    const u32 third = word(game, self + 0x538u);
    put(game, self + 0x570u, 0u);
    put(game, self + 0x574u, 0u);
    func_08B085F4(game, third, 0x088EB954u, self);
    const u32 fourth = word(game, self + 0x538u);
    call_pointer(game, word(game, word(game, fourth) + 0xF8u), {fourth, 0x088EC28Cu, self});
    const u32 fifth = word(game, self + 0x538u);
    put8(game, self + 0x5B8u, 0u);
    put8(game, self + 0x5B9u, 0u);
    func_08B087C0(game, fifth, 0x088EE14Cu, self);
    func_08B086A4(game, word(game, self + 0x538u), 0x088ED758u, self);
    return 1u;
}

// Both virtual checks (+0x9C, then +0x4C with the argument) of the member at +0x538.
GT_FUNCTION(0x088EBB90u, func_088EBB90, Word, (Game &game, u32 self, u32 argument_value)) {
    Frame frame(game, 0x10u);
    const u32 member = word(game, self + 0x538u);
    u32 accepted = 0u;
    if (call_pointer(game, word(game, word(game, member) + 0x9Cu), {member}).v0 != 0u) {
        const u32 again = word(game, self + 0x538u);
        if (call_pointer(game, word(game, word(game, again) + 0x4Cu), {again, argument_value}).v0 != 0u) accepted = 1u;
    }
    return accepted;
}

// -------------------------------------------------------------------------------------------------------------------------
// 0x088EBBF8 (a0 = self, a1 = a flag byte): the virtual at +0x9C of the device at +0x538 must answer non-zero. Then
// 0x08B08AC0(word(self + 0xA8)) is the third argument, 0x088D4808() the fourth (and its v0 is what the context holds when
// the device's virtual at +0x2C starts), and the call is (device, argument, third, fourth, flag). A non-zero answer clears
// self's +0x574 and +0x560..+0x570 and gives 1; anything else 0.
GT_FUNCTION(0x088EBBF8u, func_088EBBF8, Word, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x20u);
    const u32 flag = a1 & 0xFFu;
    const u32 device = word(game, self + 0x538u);
    if (call_virtual(game, device, 0x9Cu, {device}).v0 == 0u) {
        return 0u;
    }
    const u32 owner = word(game, self + 0x538u);
    const u32 argument_value = word(game, self + 0xA8u);
    const u32 function = word(game, word(game, owner) + 0x2Cu);
    const u32 produced = func_08B08AC0(game, argument_value);
    const u32 extra = func_088D4808(game);
    if (call_address(game, function, {owner, argument_value, produced, extra, flag}).v0 == 0u) {
        return 0u;
    }
    put(game, self + 0x574u, 0u);
    put(game, self + 0x560u, 0u);
    put(game, self + 0x564u, 0u);
    put(game, self + 0x568u, 0u);
    put(game, self + 0x570u, 0u);
    return 1u;
}

} // namespace gt::game
