// Functions from 08BF8000 on, in address order.
#include "gt/functions/089F.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08BF8258u, func_08BF8258, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CCE910u);
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08BF8268u, func_08BF8268, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CCE910u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08BF82A4u, func_08BF82A4, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CCE9A0u);
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08BF82B4u, func_08BF82B4, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CCE9A0u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08BF82F0u, func_08BF82F0, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CCEA30u);
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08BF8300u, func_08BF8300, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CCEA30u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    func_08A5BC54(game, self);
}

// Reads a value through two member-function pointers, formats it into a string for a1.
GT_FUNCTION(0x08BF8490u, func_08BF8490, Word, (Game &game, u32 self, u32 out, u32 holder)) {
    Frame frame(game, 0x20u);
    const u32 sp = frame.at(0u);
    const u32 delta = word(game, self + 0x18u);
    const u32 base = word(game, holder);
    const u32 pointer = word(game, self + 0x14u);
    const u32 object = base + static_cast<u32>(static_cast<s32>(delta) >> 1);
    u32 method = pointer;
    if ((delta & 1u) != 0u) method = word(game, word(game, object) + pointer);
    const u32 first = call_pointer(game, method, {object, pointer, base, delta}).v0;
    const u32 second_delta = word(game, self + 0x20u);
    const u32 second = first + static_cast<u32>(static_cast<s32>(second_delta) >> 1);
    u32 target;
    if ((second_delta & 1u) != 0u)
        target = word(game, word(game, second) + word(game, self + 0x1Cu));
    else
        target = word(game, self + 0x1Cu);
    const u32 value = call_pointer(game, target, {second, first}).v0;
    func_08A76ABC(game, sp, value);
    func_08BF7C60(game, sp + 4u, sp);
    if (out != sp + 4u) gt_core_holder_reset(game, out, word(game, sp + 4u));
    gt_core_holder_destroy(game, sp + 4u);
    return gt_core_holder_destroy(game, sp);
}

// The same pair of member-pointer calls as dispatch_pair, written out: the original sets a1 to the
// word at +0x14 before the first jalr and to the first result before the second, so the callee sees
// those in a1 (dispatch_pair passes only a0 and leaves a1 stale).
GT_FUNCTION(0x08BF863Cu, func_08BF863C, Word, (Game &game, u32 result_holder, u32 pairs, u32 base)) {
    Frame frame(game, 0x10u);
    const u32 first_offset = word(game, pairs + 0x18u);
    const u32 first_object = base + static_cast<u32>(signed_of(first_offset) >> 1);
    const u32 first_function = word(game, pairs + 0x14u);
    const u32 first_target = (first_offset & 1u) != 0u ? word(game, word(game, first_object) + first_function) : first_function;
    const u32 first_result = call_pointer(game, first_target, {first_object, first_function}).v0;
    const u32 second_offset = word(game, pairs + 0x20u);
    const u32 second_object = first_result + static_cast<u32>(signed_of(second_offset) >> 1);
    const u32 second_function = word(game, pairs + 0x1Cu);
    const u32 second_target = (second_offset & 1u) != 0u ? word(game, word(game, second_object) + second_function) : second_function;
    const u32 second_result = call_pointer(game, second_target, {second_object, first_result}).v0;
    func_08A76ABC(game, result_holder, second_result);
    return result_holder;
}

GT_FUNCTION(0x08BF89C0u, func_08BF89C0, Word, (Game &game, u32 self)) {
    return u8_at(game, self + 109u);
}

GT_FUNCTION(0x08BF89C8u, func_08BF89C8, Void, (Game &game, u32 self, u32 value)) {
    put8(game, self + 109u, value);
}

GT_FUNCTION(0x08BF89D0u, func_08BF89D0, Word, (Game &game, u32 self)) {
    return u8_at(game, self + 110u);
}

GT_FUNCTION(0x08BF89D8u, func_08BF89D8, Void, (Game &game, u32 self, u32 value)) {
    put8(game, self + 110u, value);
}

GT_FUNCTION(0x08BF89E0u, func_08BF89E0, Word, (Game &game, u32 self)) {
    return word(game, self + 112u);
}

GT_FUNCTION(0x08BF89E8u, func_08BF89E8, Void, (Game &game, u32 self, u32 value)) {
    put(game, self + 112u, value);
}

GT_FUNCTION(0x08BF89F0u, func_08BF89F0, Word, (Game &game, u32 self)) {
    return u8_at(game, self + 248u);
}

GT_FUNCTION(0x08BF89F8u, func_08BF89F8, Void, (Game &game, u32 self, u32 value)) {
    put8(game, self + 248u, value);
}

GT_FUNCTION(0x08BF8A00u, func_08BF8A00, Word, (Game &game, u32 self)) {
    return u8_at(game, self + 249u);
}

GT_FUNCTION(0x08BF8A08u, func_08BF8A08, Void, (Game &game, u32 self, u32 value)) {
    put8(game, self + 249u, value);
}

GT_FUNCTION(0x08BF8A10u, func_08BF8A10, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CCEAA0u);
    return 0x08CCEAA0u;
}

GT_FUNCTION(0x08BF8A20u, func_08BF8A20, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CCEAA0u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BF8A30u, func_08BF8A30, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08BF8A38u, func_08BF8A38, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CCEA78u);
    func_089FD82C(game, self);
}

GT_FUNCTION(0x08BF8A48u, func_08BF8A48, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CCEA78u);
    {
        Frame frame(game, 0x10u);
        func_089FD82C(game, self);
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BF8B04u, func_08BF8B04, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CCEAB8u);
    func_089FD82C(game, self);
}

GT_FUNCTION(0x08BF8B14u, func_08BF8B14, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CCEAB8u);
    {
        Frame frame(game, 0x10u);
        func_089FD82C(game, self);
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BF8B48u, func_08BF8B48, Void, (Game &, u32 cursor, u32 last)) {
    while (cursor != last) cursor += 0x4u;
}

// func_XXXXXXXX: a1 = a constant, then the jump.
GT_FUNCTION(0x08BF8B58u, func_08BF8B58, Void, (Game &game, u32 a0)) {
    func_08B64604(game, a0);
}

GT_FUNCTION(0x08BF8BC4u, func_08BF8BC4, Void, (Game &, u32 cursor, u32 last)) {
    while (cursor != last) cursor += 0x8u;
}

// func_08BF8BFC / func_08BF8C48 / func_08C09730(ptmf, this, argument): calls the pointer to member function (see call_member_pointer).
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): the virtual side of the flag (bit 0 of ptmf[2]) in all three: the function is
// then *(vtable of this + adjustment + ptmf[1]), the load sitting in the delay slot of the j that joins the two sides; the delay slot of the jalr moves a2 into a1 on both,
// and the delay slot of the beqz computes this + adjustment on both.
GT_FUNCTION(0x08BF8BFCu, func_08BF8BFC, Word, (Game &game, u32 ptmf, u32 self, u32 argument)) {
    const u32 tagged = word(game, ptmf + 8u);
    const u32 target_this = self + static_cast<u32>(static_cast<s32>(tagged) >> 1);
    u32 function;
    if ((tagged & 1u) != 0u) {
        const u32 offset = word(game, ptmf + 4u);
        function = word(game, word(game, target_this) + offset);
    } else {
        function = word(game, ptmf + 4u);
    }
    Frame frame(game, 0x10u);
    return call_pointer(game, function, {target_this, argument}).v0;
}

GT_FUNCTION(0x08BF8C48u, func_08BF8C48, Word, (Game &game, u32 ptmf, u32 self, u32 argument)) {
    const u32 tagged = word(game, ptmf + 8u);
    const u32 target_this = self + static_cast<u32>(static_cast<s32>(tagged) >> 1);
    u32 function;
    if ((tagged & 1u) != 0u) {
        const u32 offset = word(game, ptmf + 4u);
        function = word(game, word(game, target_this) + offset);
    } else {
        function = word(game, ptmf + 4u);
    }
    Frame frame(game, 0x10u);
    return call_pointer(game, function, {target_this, argument}).v0;
}

GT_FUNCTION(0x08BF8C94u, func_08BF8C94, Word, (Game &)) {
    return 0x08C8C74Cu;
}

GT_FUNCTION(0x08BF8CA0u, func_08BF8CA0, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08BF8CA8u, func_08BF8CA8, Word, (Game &)) {
    return 0x08C8C74Cu;
}

GT_FUNCTION(0x08BF8CB4u, func_08BF8CB4, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08BF8CBCu, func_08BF8CBC, Word, (Game &)) {
    return 0x08C8C74Cu;
}

GT_FUNCTION(0x08BF8CC8u, func_08BF8CC8, Word, (Game &)) {
    return 44u;
}

GT_FUNCTION(0x08BF8CD0u, func_08BF8CD0, Word, (Game &)) {
    return 0x08C8C74Cu;
}

GT_FUNCTION(0x08BF8CDCu, func_08BF8CDC, Word, (Game &)) {
    return 44u;
}

GT_FUNCTION(0x08BF8CE4u, func_08BF8CE4, Word, (Game &)) {
    return 0x08C8C74Cu;
}

GT_FUNCTION(0x08BF8CF0u, func_08BF8CF0, Word, (Game &)) {
    return 44u;
}

GT_FUNCTION(0x08BF8CF8u, func_08BF8CF8, Word, (Game &)) {
    return 0x08C8C74Cu;
}

GT_FUNCTION(0x08BF8D04u, func_08BF8D04, Word, (Game &)) {
    return 44u;
}

GT_FUNCTION(0x08BF8D0Cu, func_08BF8D0C, Word, (Game &)) {
    return 0x08C8C74Cu;
}

GT_FUNCTION(0x08BF8D18u, func_08BF8D18, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08BF8D20u, func_08BF8D20, Word, (Game &)) {
    return 0x08C8C74Cu;
}

GT_FUNCTION(0x08BF8D2Cu, func_08BF8D2C, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08BF8D34u, func_08BF8D34, Word, (Game &)) {
    return 0x08C8C74Cu;
}

GT_FUNCTION(0x08BF8D40u, func_08BF8D40, Word, (Game &)) {
    return 36u;
}

// Merge the pair (word(a1), word(a1+4)) into the pairs below a1, writing downwards from a0. A pair moves up one slot while its
// +0x134 key is below the one being placed (equal keys: the second word decides); the pair goes in the slot it stops at.
GT_FUNCTION(0x08BF8E6Cu, func_08BF8E6C, Void, (Game &game, u32 a0, u32 a1)) {
    const u32 first = word(game, a1);
    const u32 first_tail = word(game, a1 + 4u);
    u32 out = a0;
    u32 source = a0 - 8u;
    for (;;) {
        const u32 element = word(game, source);
        const s32 key_first = static_cast<s32>(word(game, first + 0x134u));
        const s32 key_element = static_cast<s32>(word(game, element + 0x134u));
        if (key_first < key_element) {
            // moves
        } else if (key_element < key_first) {
            break;
        } else {
            const u32 source_tail = word(game, source + 4u);
            if (!(static_cast<s32>(first_tail) < static_cast<s32>(source_tail))) {
                break;
            }
        }
        put(game, out + 4u, word(game, source + 4u));
        put(game, out, element);
        out = source;
        source -= 8u;
    }
    put(game, out, first);
    put(game, out + 4u, first_tail);
}

GT_FUNCTION(0x08BF8ECCu, func_08BF8ECC, Void, (Game &game, u32 begin, u32 end)) {
    constexpr u32 kKeyOffset = 0x134u;
    Frame frame(game, 0x30u);
    if (begin == end) return;
    u32 current = begin + 8u;
    if (current == end) return;
    u32 distance = current - begin;
    while (current != end) {
        const u32 object = word(game, current);
        const u32 extra = word(game, current + 4u);
        const s32 first_key = static_cast<s32>(word(game, word(game, begin) + kKeyOffset));
        const s32 key = static_cast<s32>(word(game, object + kKeyOffset));
        bool before_first;
        if (key < first_key) before_first = true;
        else if (first_key < key) before_first = false;
        else before_first = static_cast<s32>(extra) < static_cast<s32>(word(game, begin + 4u));
        if (before_first) {
            const s32 count = static_cast<s32>(distance) >> 3;
            for (s32 i = 0; i < count; ++i) {
                const u32 from = current - 8u * static_cast<u32>(i + 1);
                const u32 to = current - 8u * static_cast<u32>(i);
                put(game, to, word(game, from));
                put(game, to + 4u, word(game, from + 4u));
            }
            put(game, begin + 4u, extra);
            put(game, begin, object);
        } else {
            put(game, frame.at(4u), extra);
            put(game, frame.at(0u), object);
            func_08BF8E6C(game, current, frame.at(0u));
        }
        current += 8u;
        distance += 8u;
    }
}

GT_FUNCTION(0x08BF9044u, func_08BF9044, Void, (Game &, u32 cursor, u32 last)) {
    while (cursor != last) cursor += 0x4u;
}

GT_FUNCTION(0x08BF9054u, func_08BF9054, Void, (Game &game, u32 vec, u32 first, u32 last)) {
    const u32 bytes = (last - first) & ~3u;
    const u32 tail = word(game, vec + 4u) - last;
    Frame frame(game, 0x30u);
    (void)gt_libc_memmove(game, first, last, tail);
    (void)func_08BF9044(game, tail + first, word(game, vec + 4u));
    put(game, vec + 4u, word(game, vec + 4u) - bytes);
}

GT_FUNCTION(0x08BF919Cu, func_08BF919C, Void, (Game &, u32 cursor, u32 last)) {
    while (cursor != last) cursor += 0x4u;
}

GT_FUNCTION(0x08BF91D8u, func_08BF91D8, Void, (Game &, u32 cursor, u32 last)) {
    while (cursor != last) cursor += 0x4u;
}

// func_08BF9240(dest, count, src): count times, the two words at src are copied to dest (a null dest skipped), dest advancing 8 each time; v0 = the
// first of those words when a copy happened.
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): count == 0 (returns with v0 untouched), and a null dest (skipped, v0 untouched).
GT_FUNCTION(0x08BF9240u, func_08BF9240, Void, (Game &game, u32 destination, u32 count, u32 source)) {
    if (count == 0u) return;
    u32 done = 0u;
    do {
        ++done;
        if (destination != 0u) {
            const u32 first = word(game, source), second = word(game, source + 4u);
            put(game, destination, first);
            put(game, destination + 4u, second);
        }
        destination += 8u;
    } while (count != done);
}

// 0x08BF930C: copies a1 pairs of words from a2 to a0, skipping the write when a0 is 0; v0 = the last word
// copied, unchanged when every destination was skipped (a1 <= 0 returns at once).
GT_FUNCTION(0x08BF930Cu, func_08BF930C, Void, (Game &game, u32 destination, u32 count, u32 source)) {
    if (static_cast<s32>(count) <= 0) return;
    u32 copied = 0u;
    do {
        ++copied;
        if (destination != 0u) {
            const u32 first = word(game, source);
            put(game, destination, first);
            put(game, destination + 4u, word(game, source + 4u));
        }
        destination += 8u;
    } while (count != copied);
}

// Merge step over 8-byte elements in [a0, a1) with half-size a3 (two runs of a3 * 2 elements are merged by 0x08BF93C8 in blocks of
// 16 * a3 bytes); the last piece is merged with the shorter of the leftover and a3. a2 is passed through 0x08BF93C8 as the
// previous result, as the asm does (t0). Returns the last call's v0.
GT_FUNCTION(0x08BF94D8u, func_08BF94D8, Void, (Game &game, u32 base, u32 end, u32 carry, u32 half)) {
    Frame frame(game, 0x40u);
    put(game, frame.at(0x10u), half);
    const s32 pair_value = static_cast<s32>(half << 1);
    s32 count = static_cast<s32>(end - base) >> 3;
    u32 pos = base;
    while (count >= pair_value) {
        const u32 middle = pos + (half << 3);
        carry = func_08BF93C8(game, pos, middle, middle, pos + (half << 4), carry);
        pos += half << 4;
        count = static_cast<s32>(end - pos) >> 3;
    }
    const bool half_is_shorter = static_cast<s32>(half) < count;
    put(game, frame.at(0u), static_cast<u32>(count));
    const u32 span = half_is_shorter ? half : static_cast<u32>(count);
    put(game, frame.at(0x10u), span);
    func_08BF93C8(game, pos, pos + (span << 3), pos + (span << 3), end, carry);
}

// Swaps the 8-byte elements of [a0, a1) with those at a2; answers the end of the second range.
GT_FUNCTION(0x08BF95B0u, func_08BF95B0, Void, (Game &game, u32 first, u32 last, u32 other)) {
    if (last != first) {
        do {
            const u32 other_low = word(game, other + 0x0u);
            const u32 other_high = word(game, other + 0x4u);
            const u32 high = word(game, first + 0x4u);
            const u32 low = word(game, first + 0x0u);
            put(game, first + 0x4u, other_high);
            put(game, first + 0x0u, other_low);
            first += 0x8u;
            put(game, other + 0x4u, high);
            put(game, other + 0x0u, low);
            other += 0x8u;
        } while (first != last);
    }
}

// ---- the member-only destructors ----
GT_FUNCTION(0x08BF97A4u, func_08BF97A4, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        put(game, self, 0x08CCED68u);
        gt_core_holder_destroy(game, self + 0x1Cu);
    }
    func_089FD82C(game, self);
}

// ---- 0x08BF97DC ----
// vtable 0x08CCED68 at +0; the member at +0x1C is destroyed, then 0x089FD82C(this) and 0x08B64654(this).
GT_FUNCTION(0x08BF97DCu, func_08BF97DC, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        put(game, self, 0x08CCED68u);
        gt_core_holder_destroy(game, self + 0x1Cu);
        func_089FD82C(game, self);
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BF9B6Cu, func_08BF9B6C, Void, (Game &game, u32 vec, u32 first, u32 last)) {
    const u32 bytes = (last - first) & ~3u;
    const u32 tail = word(game, vec + 4u) - last;
    Frame frame(game, 0x30u);
    (void)gt_libc_memmove(game, first, last, tail);
    (void)func_08BF91D8(game, tail + first, word(game, vec + 4u));
    put(game, vec + 4u, word(game, vec + 4u) - bytes);
}

GT_FUNCTION(0x08BF9BECu, func_08BF9BEC, DoubleWord, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    u32 first = word(game, a0);
    u32 second = word(game, a0 + 4u);
    if (first == 0x08B867ACu && second == 0u) {
        first = 0x08B867ACu;
        second = 0u;
    }
    return pair(first, second);
}

GT_FUNCTION(0x08BF9ECCu, func_08BF9ECC, Word, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3, u32 a4)) {
    return func_08BF9F3C(game, a0, a1, a2, a3, a4);
}

// Lower-bound search over 8-byte entries {object, key2} from a0 up to a1 (count = (a1 - a0) >> 3, arithmetic). An entry is before
// the key when word(object+0x134) is below the key's (the key is the object word(a2)), or equal and its +4 word is not above
// word(a2+4). Returns the first entry that is not before (a0 when the count is 0 or less); the count is left in a1.
GT_FUNCTION(0x08BFA300u, func_08BFA300, Word, (Game &game, u32 a0, u32 a1, u32 a2)) {
    u32 result = 0u;
u32 entry = a0;
s32 count = static_cast<s32>(static_cast<u32>(static_cast<s32>((a1 - entry)) >> 3));
if (count > 0) {
    const s32 key = static_cast<s32>(word(game, word(game, a2) + 0x134u));
    const s32 key2 = static_cast<s32>(word(game, a2 + 4u));
    while (count > 0) {
        const s32 half = count >> 1;
        const u32 mid = entry + (static_cast<u32>(half) << 3);
        const s32 mid_key = static_cast<s32>(word(game, word(game, mid) + 0x134u));
        bool before = mid_key < key;
        if (!before && mid_key == key) before = !(key2 < static_cast<s32>(word(game, mid + 4u)));
        if (before) {
            entry = mid + 8u;
            count = count - half - 1;
        } else {
            count = half;
        }
    }
}
result = entry;
    return result;
}

// Lower-bound search over 8-byte entries {object, key2} from a0 up to a1 (count = (a1 - a0) >> 3, arithmetic). An entry is before
// the key when word(object+0x134) is below the key's (the key is the object word(a2)), or equal and its +4 word is below
// word(a2+4). Returns the first entry that is not before (a0 when the count is 0 or less); the count is left in a1.
GT_FUNCTION(0x08BFA370u, func_08BFA370, Word, (Game &game, u32 a0, u32 a1, u32 a2)) {
    u32 result = 0u;
u32 entry = a0;
s32 count = static_cast<s32>(static_cast<u32>(static_cast<s32>((a1 - entry)) >> 3));
if (count > 0) {
    const s32 key = static_cast<s32>(word(game, word(game, a2) + 0x134u));
    const s32 key2 = static_cast<s32>(word(game, a2 + 4u));
    while (count > 0) {
        const s32 half = count >> 1;
        const u32 mid = entry + (static_cast<u32>(half) << 3);
        const s32 mid_key = static_cast<s32>(word(game, word(game, mid) + 0x134u));
        bool before = mid_key < key;
        if (!before && mid_key == key) before = static_cast<s32>(word(game, mid + 4u)) < key2;
        if (before) {
            entry = mid + 8u;
            count = count - half - 1;
        } else {
            count = half;
        }
    }
}
result = entry;
    return result;
}

// Merges the sorted 8-byte elements [first, middle) and [middle, last) (lengths len1, len2) using buffer (size elements): a half
// that fits is parked and merged (0x08BF9DBC / 0x08BF9C34), else both are cut, the middle rotated, the left side merged by
// recursion and the right side by going round again.
GT_FUNCTION(0x08BFA3E0u, func_08BFA3E0, Void, (Game &game, u32 first, u32 middle, u32 last, u32 len1, u32 len2, u32 buffer, u32 size)) {
    s32 left_length = signed_of(len1);
    s32 right_length = signed_of(len2);
    for (;;) {
        Frame frame(game, 0x40u);
        put(game, frame.at(4u), last);
        if (right_length < left_length) {
            if (signed_of(size) >= right_length) {
                u32 parked_end = buffer;
                const s32 count = signed_of(last - middle) >> 3;
                for (s32 i = 0; i < count; ++i, parked_end += 8u) {
                    const u32 low = word(game, middle + i * 8u);
                    const u32 high = word(game, middle + i * 8u + 4u);
                    put(game, parked_end, low);
                    put(game, parked_end + 4u, high);
                }
                const u32 end = word(game, frame.at(4u));
                frame.close();
                func_08BF9C34(game, first, middle, buffer, parked_end, end);
                return;
            }
        } else if (signed_of(size) >= left_length) {
            u32 parked_end = buffer;
            const s32 count = signed_of(middle - first) >> 3;
            for (s32 i = 0; i < count; ++i, parked_end += 8u) {
                const u32 low = word(game, first + i * 8u);
                const u32 high = word(game, first + i * 8u + 4u);
                put(game, parked_end, low);
                put(game, parked_end + 4u, high);
            }
            const u32 end = word(game, frame.at(4u));
            frame.close();
            func_08BF9DBC(game, buffer, parked_end, middle, end, first);
            return;
        }
        u32 first_cut;
        s32 first_half;
        s32 second_half;
        if (right_length < left_length) {
            first_half = left_length / 2;
            first_cut = first + first_half * 8u;
            const u32 found = func_08BFA370(game, middle, word(game, frame.at(4u)), first_cut);
            put(game, frame.at(0u), found);
            second_half = signed_of(found - middle) >> 3;
        } else {
            second_half = right_length / 2;
            const u32 cut = middle + second_half * 8u;
            put(game, frame.at(0u), cut);
            first_cut = func_08BFA300(game, first, middle, cut);
            first_half = signed_of(first_cut - first) >> 3;
        }
        const u32 new_middle = func_08BFA134(game, first_cut, middle, word(game, frame.at(0u)), left_length - first_half, second_half,
                                             buffer, size);
        func_08BFA3E0(game, first, first_cut, new_middle, first_half, second_half, buffer, size);
        // The right side: the original jumps back to its own entry.
        first = new_middle;
        middle = word(game, frame.at(0u));
        last = word(game, frame.at(4u));
        left_length -= first_half;
        right_length -= second_half;
    }
}

// Inserts the word at `source` before `position` in the vector of words `self` (first +0, end +4, capacity end +8).
// With room left the tail moves up one place; without, the words go to a new block of twice the size.
GT_FUNCTION(0x08BFAA94u, func_08BFAA94, Word, (Game &game, u32 self, u32 position, u32 source)) {
    Frame frame(game, 0x30u);
    u32 end = word(game, self + 4u);
    if (end != word(game, self + 8u)) {
        if (end != 0u) {
            put(game, end, word(game, end - 4u));
            end = word(game, self + 4u);
        }
        put(game, self + 4u, end + 4u);
        const u32 bytes = (end - 4u - position) & ~3u;
        const u32 value = word(game, source);
        const u32 left = gt_libc_memmove(game, end - bytes, position, bytes);
        put(game, position, value);
        return left;
    }
    u32 count = static_cast<u32>(signed_of(end - word(game, self)) >> 2);
    if (count == 0x3FFFFFFFu) count = static_cast<u32>(func_08B5ADDC(game, 0x08CA5140u));
    u32 size = 4u;
    if (count != 0u) {
        const u32 doubled = count << 1;
        size = doubled < count ? 0xFFFFFFFCu : doubled << 2;
    }
    const u32 block = func_08A5BC20(game, size, 4u);
    const u32 slot = func_08BF90D4(game, word(game, self), position, block);
    if (slot != 0u) put(game, slot, word(game, source));
    const u32 new_end = func_08BF90D4(game, position, word(game, self + 4u), slot + 4u);
    func_08BF9044(game, word(game, self), word(game, self + 4u));
    const u32 first = word(game, self);
    if (first != 0u) func_08A5BC54(game, first);
    const u32 capacity_end = block + size;
    put(game, self + 8u, capacity_end);
    put(game, self + 4u, new_end);
    put(game, self, block);
    return capacity_end;
}

GT_FUNCTION(0x08BFABF4u, func_08BFABF4, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CCEAA0u);
    return 0x08CCEAA0u;
}

GT_FUNCTION(0x08BFAC04u, func_08BFAC04, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CCEAA0u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BFAC14u, func_08BFAC14, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CCEAA0u);
    return 0x08CCEAA0u;
}

GT_FUNCTION(0x08BFAC24u, func_08BFAC24, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CCEAA0u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BFAC34u, func_08BFAC34, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CCEAA0u);
    return 0x08CCEAA0u;
}

GT_FUNCTION(0x08BFAC44u, func_08BFAC44, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CCEAA0u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BFAC54u, func_08BFAC54, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CBEA10u);
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08BFAC64u, func_08BFAC64, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CBEA10u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08BFACA0u, func_08BFACA0, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CCDBB8u);
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08BFACB0u, func_08BFACB0, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CCDBB8u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08BFACECu, func_08BFACEC, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CBE980u);
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08BFACFCu, func_08BFACFC, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CBE980u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08BFAD38u, func_08BFAD38, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CCE540u);
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08BFAD48u, func_08BFAD48, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CCE540u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    func_08A5BC54(game, self);
}

// 08BFAD84: two list operations through a0, then a virtual call on the object at +0x1C; v0 is that call's result.
GT_FUNCTION(0x08BFAD84u, func_08BFAD84, Word, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x30u);
    const u32 sp = frame.at(0u);
    const u32 s1 = sp + 4u;
    const u32 s2 = sp + 8u;
    const u32 s4 = sp + 0xCu;
    func_08A76AA0(game, s2);
    put(game, sp, a1);
    func_08A76AAC(game, s1, sp);
    if (s2 != s1) gt_core_holder_reset(game, s2, word(game, sp + 4u));
    gt_core_holder_destroy(game, s1);
    func_08A76AA0(game, s4);
    const u32 obj = word(game, self + 0x1Cu);
    if (obj == 0u) gt_core_null_object_check(game);
    call_address(game, word(game, word(game, obj) + 0xCCu), {obj, s4, 1u, s2});
    const u32 owner = word(game, sp + 0xCu);
    if (owner == 0u) gt_core_null_object_check(game);
    const u32 ret = call_pointer(game, word(game, word(game, owner) + 0x30u), {owner}).v0;
    gt_core_holder_destroy(game, s4);
    gt_core_holder_destroy(game, s2);
    return ret;
}

GT_FUNCTION(0x08BFB644u, func_08BFB644, Void, (Game &game, u32 a0, u32 a1, u32 source)) {
    Frame frame(game, 0x20u);
    const u32 arg_hi = word(game, source + 4u), arg_lo = word(game, source);
    const u32 static_hi = word(game, 0x08C8C7B8u + 4u), static_lo = word(game, 0x08C8C7B8u);
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    put(game, frame.at(0u), static_lo);
    put(game, frame.at(4u), static_hi);
    func_08BFB53C(game, a0, a1, frame.at(0u), frame.at(8u));
}

} // namespace gt::game
