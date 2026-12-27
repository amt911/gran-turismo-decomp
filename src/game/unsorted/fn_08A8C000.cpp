// Functions from 08A8C000 on, in address order.
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

// Sets the byte at +8 of the object at +0x70.
GT_FUNCTION(0x08A8C004u, func_08A8C004, Void, (Game &game, u32 a0, u32 a1)) {
    const u32 object = word(game, a0 + 0x70u);
    put8(game, object + 0x8u, static_cast<u8>(a1));
}

GT_FUNCTION(0x08A8C010u, func_08A8C010, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return func_08A92114(game, 0x08CFF5D0u, 0x08CB1C68u, 0x7Cu, 0x08A8BF98u, 0x08A8E634u, 0x08A8BFBCu);
    }
    return 0xFFFFu;
}

// Releases the member at +0x70, then frees its 12 bytes.
GT_FUNCTION(0x08A8C06Cu, func_08A8C06C, Void, (Game &game, u32 a0)) {
    u32 member = 0u;
    {
        const Frame frame(game, 0x10u);
        member = word(game, a0 + 0x70u);
        func_08B5C094(game, member);
    }
    func_08A5BC54(game, member);
}

// Decrements a counter of the shared object.
GT_FUNCTION(0x08A8C0A0u, func_08A8C0A0, Word, (Game &game, u32 a0)) {
    const u32 shared = word(game, a0 + 0x60u);
    const u32 count = word(game, shared + 0x8u) - 1u;
    put(game, shared + 0x8u, count);
    return count;
}

// Allocates a 0xC-byte block (func_08A5BC20), stores the flag byte at +8 when the block is non-null, then tail-calls
// func_08B5C078 with (block, this + 0x6C).
GT_FUNCTION(0x08A8C0B4u, func_08A8C0B4, Word, (Game &game, u32 self, u32 a1)) {
    const u32 flag = a1 & 0xFFu;
    u32 block;
    {
        Frame frame(game, 0x10u);
        block = func_08A5BC20(game, 0x0Cu, 4u);
    }
    const u32 at8 = block + 8u;
    if (at8 != 0u) put8(game, at8, static_cast<u8>(flag));
    return func_08B5C078(game, block, self + 0x6Cu);
}

// Increments the word at *(self+0x60)+8 and returns it.
GT_FUNCTION(0x08A8C160u, func_08A8C160, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0x60u);
    const u32 next = word(game, object + 0x8u) + 1u;
    put(game, object + 0x8u, next);
    return next;
}

GT_FUNCTION(0x08A8C1BCu, func_08A8C1BC, Void, (Game &game, u32 a0)) {
    func_08A8C174(game, a0);
}

GT_FUNCTION(0x08A8C1C4u, func_08A8C1C4, Void, (Game &game, u32 a0)) {
    func_08A8C174(game, a0);
}

GT_FUNCTION(0x08A8C1CCu, func_08A8C1CC, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AB4(game, a0, a1);
}

GT_FUNCTION(0x08A8C1D4u, func_08A8C1D4, Void, (Game &game, u32 a0, u32 a1)) {
    func_08A76AB4(game, a0, a1);
}

GT_FUNCTION(0x08A8C1DCu, func_08A8C1DC, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AC4(game, a0, a1);
}

GT_FUNCTION(0x08A8C1E4u, func_08A8C1E4, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AC4(game, a0, a1);
}

// 0x08A8C298: call 0x08A76AB4(a0, 0x08CF6ED8); tail 0x08A8C1EC(a0, a1).
GT_FUNCTION(0x08A8C298u, func_08A8C298, Word, (Game &game, u32 self, u32 other)) {
    {
        Frame frame(game, 0x10u);
        func_08A76AB4(game, self, 0x08CF6ED8u);
    }
    return func_08A8C1EC(game, self, other);
}

GT_FUNCTION(0x08A8C2D8u, func_08A8C2D8, Word, (Game &game, u32 self, u32 argument_value)) {
    constexpr u32 kTableArgument = 0x08CF6ED8u;
    {
        Frame frame(game, 0x10u);
        func_08A76AB4(game, self, kTableArgument);
    }
    return func_08A8C1EC(game, self, argument_value);
}

GT_FUNCTION(0x08A8C318u, func_08A8C318, Word, (Game &game, u32 self, u32 arg)) {
    Frame frame(game, 0x10u);
    const u32 record = word(game, arg);
    u32 result = 0u;
    if (record != 0u) {
        const u32 found = func_08A8BF90(game);
        if (gt_game_isInstanceOf(game, record, found) != 0u) {
            gt_core_holder_reset(game, self, word(game, arg));
            result = 1u;
        }
    }
    return result;
}

// 0x08A8C4F8 (a0 = self, a1 = delta): adds the delta to the counter of the self's member at +0x18, and when the first
// node's key is below it, stores the counter in the node; sets a byte flag when the delta is positive. v0 ends as 1.
GT_FUNCTION(0x08A8C4F8u, func_08A8C4F8, Word, (Game &game, u32 self, u32 delta)) {
    Frame frame(game, 0x20u);
    const u32 obj = word(game, self + 0x50u);
    put(game, obj + 0x18u, word(game, obj + 0x18u) + delta);
    const u32 s2 = word(game, obj + 0x18u);
    u32 s0 = word(game, self + 0x30u);
    if (s0 == 0u) (void)gt_core_null_object_check(game);
    s0 = word(game, s0 + 0x30u);
    if (s0 == 0u) (void)gt_core_null_object_check(game);
    if (signed_of(word(game, s0 + 0x10u)) < signed_of(s2)) {
        u32 t = word(game, self + 0x30u);
        if (t == 0u) (void)gt_core_null_object_check(game);
        t = word(game, t + 0x30u);
        if (t == 0u) (void)gt_core_null_object_check(game);
        put(game, t + 0x10u, s2);
    }
    if (signed_of(delta) > 0) put8(game, word(game, self + 0x50u) + 0x20u, 1u);
    return 1u;
}

// 08A8C72C: walks the list at +0x34 and, per element, calls two helpers; then frees the tail node's block.
GT_FUNCTION(0x08A8C72Cu, func_08A8C72C, Void, (Game &game, u32 self, u32 arg)) {
    Frame frame(game, 0x30u);
    const u32 s5 = self + 0x34u;
    const u32 list = word(game, s5 + 4u) + 0xCu;
    u32 i = 0u;
    u32 slot = 0u;
    // v0/v1 are kept as the original leaves them before each call: some callees pass them through untouched.
    for (;;) {
        const u32 begin = word(game, list);
        const u32 end = word(game, list + 4u);
        const u32 count = static_cast<u32>(static_cast<s32>(end - begin) >> 2);
        slot = begin + (i << 2);
        if (!(i < count)) break;
        const u32 element = word(game, slot);
        const u32 made = func_08A65A54(game, arg);
        func_08A8C5D0(game, self, element, made);
        ++i;
    }
    const u32 obj = word(game, s5 + 4u);
    func_08B5C094(game, obj);
    const u32 vec = obj + 0xCu;
    func_08C2AA40(game, word(game, obj + 0xCu), word(game, vec + 4u));
    const u32 data = word(game, obj + 0xCu);
    if (data != 0u) func_08A5BC54(game, data);
    func_08A69D68(game, obj + 8u);
    func_08A5BC54(game, obj);
}

// 0x08A8CE2C: container assign/insert driven by a key (a2 is the key container, a1 the source, a0 the destination
// result object). The two globals are the empty-node sentinels of the key container's maps; the frame slots are the
// iterator temporaries the library calls fill.
GT_FUNCTION(0x08A8CE2Cu, func_08A8CE2C, Void, (Game &game, u32 self, u32 source, u32 key)) {
    Frame frame(game, 0x50u);
    const u32 t0 = frame.at(0u), t4 = frame.at(4u), t8 = frame.at(8u), tC = frame.at(0xCu);
    const u32 t10 = frame.at(0x10u), t14 = frame.at(0x14u), t18 = frame.at(0x18u);
    gt_core_holder_copy_2(game, self, 0x08CF6ED8u);
    func_08A759E0(game, t14, key, 0u);
    const u32 empty_first = word(game, 0x08CF6F04u);
    const u32 first = word(game, t14);
    func_08A69D68(game, t14);
    u32 state;
    if (first == empty_first) {
        if (self == source + 0x24u) {
            state = word(game, self);
        } else {
            gt_core_holder_reset(game, self, word(game, source + 0x24u));
            state = word(game, self);
        }
    } else {
        func_08A759E0(game, t10, key, 0u);
        const u32 empty_second = word(game, 0x08CF6F18u);
        const u32 second = word(game, t10);
        func_08A69D68(game, t10);
        if (second == empty_second) {
            if (self == source + 0x20u) {
                state = word(game, self);
            } else {
                gt_core_holder_reset(game, self, word(game, source + 0x20u));
                state = word(game, self);
            }
        } else {
            func_08AAE3A8(game, t18, source + 0x20u);
            u32 element = word(game, t18);
            while (element != 0u) {
                func_08A759E0(game, tC, key, 0u);
                const u32 found = func_08C2B010(game, element + 0x24u, tC);
                func_08A69D68(game, tC);
                element = word(game, t18);
                if (element == 0u) gt_core_null_object_check(game);
                if (found == element + 0x28u) {
                    const s32 count = static_cast<s32>(word(game, key + 4u) - word(game, key)) >> 2;
                    if (static_cast<u32>(count) >= 2u) { // sra, then sltiu
                        element = word(game, t18);
                        if (element == 0u) gt_core_null_object_check(game);
                        func_08AAE358(game, t8, element);
                        gt_core_holder_reset(game, t18, word(game, t8));
                        gt_core_holder_destroy(game, t8);
                        element = word(game, t18);
                        if (element != 0u) continue;
                    }
                } else if (self != found + 0x14u) {
                    gt_core_holder_reset(game, self, word(game, found + 0x14u));
                }
                break;
            }
            gt_core_holder_destroy(game, t18);
            state = word(game, self);
        }
    }
    if (state != 0u) {
        for (u32 index = 1u; index < func_08A759BC(game, key); ++index) {
            u32 current = word(game, self);
            if (current == 0u) gt_core_null_object_check(game);
            if (word(game, current + 0x14u) == 8u) break;
            current = word(game, self);
            if (current == 0u) gt_core_null_object_check(game);
            const u32 slot = word(game, word(game, current) + 0x18u);
            call_pointer(game, slot, {t18, current});
            const u32 output = word(game, t18);
            if (output != 0u) {
                func_08A759E0(game, t4, key, index);
                const u32 found = func_08C2B010(game, output + 0x24u, t4);
                func_08A69D68(game, t4);
                const u32 holder = word(game, t18);
                if (holder == 0u) gt_core_null_object_check(game);
                if (found != holder + 0x28u) {
                    if (self != found + 0x14u) gt_core_holder_reset(game, self, word(game, found + 0x14u));
                } else {
                    gt_core_holder_copy_2(game, t0, 0x08CF6ED8u);
                    if (self != t0) gt_core_holder_reset(game, self, word(game, t0));
                    gt_core_holder_destroy(game, t0);
                    gt_core_holder_destroy(game, t18);
                    break;
                }
            }
            gt_core_holder_destroy(game, t18);
        }
    }
}

// 08A8D14C: a call fills a pointer in the frame; when it is set, the pointer is passed to 2AA358 and, if the second word is set,
// 2AA5F0 runs with the record at +0x10; then 2579EC on the frame words. Ends with 2579EC on the frame's first word.
GT_FUNCTION(0x08A8D14Cu, func_08A8D14C, Word, (Game &game, u32 self, u32 arg)) {
    {
        Frame frame(game, 0x20u);
        func_08A8CE2C(game, frame.at(0), self, arg);
        const u32 pointer = word(game, frame.at(0));
        u32 a1 = pointer;
        if (pointer != 0u) {
            func_08AAE358(game, frame.at(4), a1);
            const u32 second = word(game, frame.at(4));
            if (second != 0u) {
                const u32 record = word(game, frame.at(0));
                if (record == 0u) gt_core_null_object_check(game);
                a1 = record + 0x10u;
                func_08AAE5F0(game, second, a1);
            }
            gt_core_holder_destroy(game, frame.at(4));
        }
        return gt_core_holder_destroy(game, frame.at(0));
    }
}

// 0x08A8D1E0 (a0 = this, a1 = a value, a2 = a second value): four stack holders. 0x08A9DD14(&first) answers an object,
// 0x08A9BC30(object) a property that 0x08A7C0F0(&second, property) holds; 0x08A7B544(&third, 0x08CF6F04, &second) builds
// the third, whose +0x28 virtual receives (this); 0x08A8CE2C(&fourth, this, a2) answers a holder whose +0x1C virtual
// receives a1, and all three are released.
GT_FUNCTION(0x08A8D1E0u, func_08A8D1E0, Void, (Game &game, u32 self, u32 value, u32 other)) {
    Frame frame(game, 0x30u);
    const u32 first = frame.at(0u);
    const u32 second = frame.at(0x4u);
    const u32 third = frame.at(0x8u);
    const u32 fourth = frame.at(0xCu);
    func_08A9DD14(game, first);
    const u32 object = word(game, first);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 property = func_08A9BC30(game, object);
    func_08A7C0F0(game, second, property);
    gt_core_holder_destroy(game, first);
    func_08A7B544(game, third, 0x08CF6F04u, second);
    const u32 wrapper = word(game, third);
    if (wrapper == 0u) gt_core_null_object_check(game);
    call_virtual(game, wrapper, 0x28u, {wrapper, self});
    func_08A8CE2C(game, fourth, self, other);
    const u32 result = word(game, fourth);
    if (result != 0u) call_virtual(game, result, 0x1Cu, {result, value});
    gt_core_holder_destroy(game, fourth);
    gt_core_holder_destroy(game, third);
    gt_core_holder_destroy(game, second);
}

// func_08876B74 with other constants:
GT_FUNCTION(0x08A8DAACu, func_08A8DAAC, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A8D574(game, a0, a1, 0x5u);
}

// 0x08A8DAB4(first, second, third): the vector at first + 0x14 gets one more element: when its end (+4) differs from its
// limit (+8) the slot is built by func_08AAE3A8(end, first + 0x20) and the end steps by 4, otherwise func_08C2B298
// grows it; then a tail jump to func_08A8D574(first, second, third).
GT_FUNCTION(0x08A8DAB4u, func_08A8DAB4, Void, (Game &game, u32 first, u32 second, u32 third)) {
    {
        Frame frame(game, 0x20u);
        const u32 vector = first + 0x14u;
        const u32 current = word(game, vector + 4u);
        if (current == word(game, vector + 8u)) {
            func_08C2B298(game, vector, current, first + 0x20u);  // a2 = a3 = first + 0x20, set before the branch
        } else {
            if (current != 0u) func_08AAE3A8(game, current, first + 0x20u);
            put(game, vector + 4u, word(game, vector + 4u) + 4u);
        }
    }
    func_08A8D574(game, first, second, third);
}

// 0x088A3710: j 0x088A5E5C; addiu a0, a0, 0x8
// 0x089F0AF4: j 0x08B0B8CC; addiu a0, a0, 0xC
// 0x08A8DB8C: j 0x08A8DAB4; addiu a2, zero, 0x5
GT_FUNCTION(0x08A8DB8Cu, func_08A8DB8C, Void, (Game &game, u32 a0, u32 a1)) {
    func_08A8DAB4(game, a0, a1, 0x5u);
}

// 0x08A8DBC8: builds a local object with 0x08A8DB94(out, a0, a1, 8), then returns 0x08A5B9EC(out).
GT_FUNCTION(0x08A8DBC8u, func_08A8DBC8, Word, (Game &game, u32 a0, u32 a1)) {
    Frame frame(game, 0x20u);
    const u32 out = frame.at(0u);
    func_08A8DB94(game, out, a0, a1, 8u);
    return gt_core_holder_destroy(game, out);
}

GT_FUNCTION(0x08A8DBF8u, func_08A8DBF8, Word, (Game &game, u32 a0, u32 a1)) {
    Frame frame(game, 0x20u);
    func_08A8DB94(game, frame.at(0u), a0, a1, 0x2u);
    return gt_core_holder_destroy(game, frame.at(0u));
}

GT_FUNCTION(0x08A8DC28u, func_08A8DC28, Word, (Game &game, u32 a0, u32 a1)) {
    Frame frame(game, 0x20u);
    func_08A8DB94(game, frame.at(0u), a0, a1, 0x4u);
    return gt_core_holder_destroy(game, frame.at(0u));
}

GT_FUNCTION(0x08A8DC58u, func_08A8DC58, Word, (Game &game, u32 a0, u32 a1)) {
    Frame frame(game, 0x20u);
    func_08A8DB94(game, frame.at(0u), a0, a1, 0x6u);
    return gt_core_holder_destroy(game, frame.at(0u));
}

GT_FUNCTION(0x08A8DC88u, func_08A8DC88, Word, (Game &game, u32 a0, u32 a1)) {
    Frame frame(game, 0x20u);
    func_08A8DB94(game, frame.at(0u), a0, a1, 0x0u);
    return gt_core_holder_destroy(game, frame.at(0u));
}

// 0x08A8DE58 (a0 = out, a1 = object): releases the members at +0x68, +0x60, +0x58 and the list at +0x28..+0x50; v0 = out.
GT_FUNCTION(0x08A8DE58u, func_08A8DE58, Word, (Game &game, u32 out, u32 obj)) {
    Frame frame(game, 0x30u);
    const u32 sp = frame.at(0u);
    const u32 a = word(game, obj + 0x68u);
    func_08B5C094(game, a);
    func_08A5BC54(game, a);
    const u32 b = word(game, obj + 0x60u);
    func_08B5C094(game, b);
    func_08A5BC54(game, b);
    put(game, obj + 0x48u, word(game, obj + 0x48u) - 4u);
    const u32 c = word(game, obj + 0x50u);
    if (c != 0u) {
        func_08C2BA70(game, c, word(game, c + 8u));
        func_08B64654(game, c);
    }
    const u32 cur = word(game, obj + 0x44u);
    const u32 n = word(game, obj + 0x48u);
    if (cur == n) put(game, obj + 0x50u, 0u);
    else put(game, obj + 0x50u, word(game, n - 4u));
    const u32 d = word(game, obj + 0x58u);
    const u32 s3 = obj + 0x30u;
    const u32 s2 = obj + 0x28u;
    func_08B5C094(game, d);
    func_08A5BC54(game, d);
    func_08A90480(game, out, s3);
    const u32 e = word(game, s2 + 4u);
    func_08B5C094(game, e);
    gt_core_holder_destroy(game, e + 8u);
    func_08A5BC54(game, e);
    if (word(game, obj + 0x28u) != s2) {
        const u32 head = word(game, s2 + 4u);
        if (head + 8u != s3) gt_core_holder_reset(game, s3, word(game, head + 8u));
    } else {
        func_08A90470(game, sp, 0x08CF6ED8u);
        if (s3 != sp) gt_core_holder_reset(game, s3, word(game, sp));
        gt_core_holder_destroy(game, sp);
    }
    return out;
}

// 0x08A8DFC8 (a0 = a stack-like object: top pointer at +0x48 (end at +0x44), current item at +0x50): pops the top slot (-4),
// finishes the item that was current (0x08C2BA70(item, item->+8), 0x08B64654(item)), makes the new top current (or clears it
// when the stack is empty) and ends in a tail call: 0x08A8C688(this) when empty or when the old item's flag byte (+0x20) was
// clear, else 0x08A8C628(this, 0x08A67DE4(this->0x60->+8, 0x08A8BFE8(this))).
GT_FUNCTION(0x08A8DFC8u, func_08A8DFC8, Void, (Game &game, u32 self)) {
    const u32 stack = self + 0x44u;
    u32 tail = 0u;
    u32 argument_value = 0u;
    {
        Frame frame(game, 0x20u);
        const u32 old_item = word(game, self + 0x50u);
        u32 top = word(game, stack + 4u) - 4u;
        const u32 flag = u8_at(game, old_item + 0x20u);
        put(game, stack + 4u, top);
        const u32 item = word(game, self + 0x50u);
        if (item != 0u) {
            func_08C2BA70(game, item, word(game, item + 8u));
            func_08B64654(game, item);
            top = word(game, stack + 4u);
        }
        if (word(game, self + 0x44u) == top) {
            put(game, self + 0x50u, 0u);
            tail = 0x08A8C688u;
        } else {
            put(game, self + 0x50u, word(game, top - 4u));
            if (flag == 0u) {
                tail = 0x08A8C688u;
            } else {
                const u32 owner = word(game, self + 0x60u);
                const u32 base = word(game, owner + 8u);
                const u32 first = func_08A8BFE8(game, self);
                argument_value = func_08A67DE4(game, base, first);
                tail = 0x08A8C628u;
            }
        }
    }
    if (tail == 0x08A8C628u) call_address(game, tail, {self, argument_value});
    else call_address(game, tail, {self});
}

// 0x08A8E090 (a0 = object): 0x08A8DFC8, unlink the node at +0x58 with 0x08B5C094, free it with 0x08A5BC54(node, 0xC, 4),
// then decrement the counter at word(+0x60) + 8. v0 = the new counter, v1 = the counter block.
GT_FUNCTION(0x08A8E090u, func_08A8E090, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_08A8DFC8(game, self);
    const u32 node = word(game, self + 0x58u);
    func_08B5C094(game, node);
    func_08A5BC54(game, node);
    const u32 counter = word(game, self + 0x60u);
    const u32 value = word(game, counter + 8u) - 1u;
    put(game, counter + 8u, value);
    return value;
}

// 0x08A8E1A4 (a0 = this): 0x08A8E0E8(this, 0); block = 0x08A5BC20(12, 4); when block+8 is nonzero, block+8 = word(this+0x50);
// then 0x08B5C078(block, this+0x54); holder = word(this+0x60); word(holder+8) += 1, and v0 = the new value.
GT_FUNCTION(0x08A8E1A4u, func_08A8E1A4, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_08A8E0E8(game, self, 0u);
    const u32 block = func_08A5BC20(game, 0xCu, 4u);
    if (block + 8u != 0u) put(game, block + 8u, word(game, self + 0x50u));
    func_08B5C078(game, block, self + 0x54u);
    const u32 holder = word(game, self + 0x60u);
    const u32 count = word(game, holder + 8u) + 1u;
    put(game, holder + 8u, count);
    return count;
}

// ---------------------------------------------------------------------------------------------------------------------
// 0x08A8E20C (210 insns): the per-object reset: allocates the node blocks, unlinks the two intrusive lists at +0x2C and
// +0x30 (asserts when a head is null), then appends a new node to the vector at +0x44 and resets the three slots.
// Frame 0x50. Stack: 0x04 = node p, 0x08 = new block, 0x0C..0x14 = the callee's output, 0x18..0x20 = a small array.
GT_FUNCTION(0x08A8E20Cu, func_08A8E20C, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x50u);
    const u32 sp = frame.at(0u);
    const u32 sp_04 = frame.at(4u);
    const u32 sp_08 = frame.at(8u);
    const u32 sp_0c = frame.at(0x0Cu);
    const u32 sp_10 = frame.at(0x10u);
    const u32 sp_14 = frame.at(0x14u);
    const u32 sp_18 = frame.at(0x18u);
    const u32 sp_1c = frame.at(0x1Cu);
    const u32 sp_20 = frame.at(0x20u);

    const u32 p = func_08A5BC20(game, 0x34u, 4u);
    func_08A90FE4(game, p, 0x0Cu);
    put(game, sp_04, p);
    func_08A76AB4(game, sp_14, sp_04);

    const u32 q = func_08A5BC20(game, 0x0Cu, 4u);
    if (q + 8u != 0u) func_08A90480(game, q + 8u, sp_14);
    func_08B5C078(game, q, self + 0x28u);

    const u32 t = word(game, self + 0x2Cu);
    if (self + 0x30u != t + 8u) gt_core_holder_reset(game, self + 0x30u, word(game, t + 8u));
    u32 s0 = word(game, self + 0x30u);

    // Null checks of the first list head: a null head asserts, then the node pointer is read from +0x30 of it.
    u32 a0 = s0 != 0u ? s0 + 0x24u : 0x24u;
    if (s0 == 0u) gt_core_null_object_check(game);
    put(game, sp_18, 0);
    put(game, sp_1c, 0);
    put(game, sp_20, 0);
    if (a0 != sp_18) func_08C2B54C(game, a0, sp_18);

    func_08C2AE8C(game, word(game, sp_18), word(game, sp_1c), sp + 1u);
    {
        const u32 w18 = word(game, sp_18);
        if (w18 != 0u) func_08A5BC54(game, w18);
    }

    // Three list steps, each: head = word(self+0x30); asserts when null; then the entry at +0x30 of it.
    {
        const u32 n = word(game, self + 0x30u);
        if (n == 0u) gt_core_null_object_check(game);
        s0 = word(game, n + 0x30u);
    }
    if (s0 == 0u) gt_core_null_object_check(game);
    put(game, s0 + 0x14u, 0);
    {
        const u32 n = word(game, self + 0x30u);
        if (n == 0u) gt_core_null_object_check(game);
        s0 = word(game, n + 0x30u);
        if (s0 == 0u) gt_core_null_object_check(game);
        put(game, s0 + 0x10u, 0);
    }

    const u32 s1 = word(game, self + 0x30u);
    if (s1 == 0u) gt_core_null_object_check(game);
    func_08A9DD14(game, sp_0c);

    const u32 w0c = word(game, sp_0c);
    if (w0c == 0u) gt_core_null_object_check(game);
    func_08A9CD70(game, sp_10, w0c, self + 0x74u);

    const u32 s0f = word(game, s1 + 0x30u);
    if (s0f == 0u) gt_core_null_object_check(game);
    func_08B855E0(game, s0f + 0x28u, sp_10);

    // Unlink step on the callee's result (the value at sp+0x10).
    const u32 w10 = word(game, sp_10);
    const u32 g0 = w10 - 0x0Cu;
    if (g0 != 0x08D74FD0u) {
        const u32 r = func_08B60804(game, w10 - 4u, 0xFFFFFFFFu);
        if (static_cast<s32>(r) <= 0) func_08B8542C(game, g0);
    }
    gt_core_holder_destroy(game, sp_0c);

    // New node: 0x24 bytes, appended to the vector at +0x44 (or grown when end == capacity).
    const u32 block = static_cast<u32>(func_08B62344(game, 0x24u));
    put(game, block + 0x10u, block + 4u);
    put8(game, block + 0x21u, 1);
    put(game, block + 0x14u, 0);
    put(game, block + 4u, 0);
    put(game, block + 8u, 0);
    put(game, block + 0x0Cu, block + 4u);
    put(game, block + 0x18u, 0);
    put(game, block + 0x1Cu, 0);
    put8(game, block + 0x20u, 0);

    const u32 vec = self + 0x44u;
    put(game, sp_08, block);
    const u32 end = word(game, vec + 4u);
    if (end == word(game, vec + 8u)) {
        func_08C2ABE4(game, vec, word(game, self + 0x48u), sp_08);
    } else {
        if (end != 0u) put(game, end, block);
        put(game, vec + 4u, end + 4u);
    }

    const u32 vend = word(game, self + 0x48u);
    put(game, self + 0x50u, word(game, vend - 4u));
    const u32 q2 = func_08A5BC20(game, 0x0Cu, 4u);
    if (q2 + 8u != 0u) put(game, q2 + 8u, word(game, self + 0x50u));
    func_08B5C078(game, q2, self + 0x54u);

    const u32 q3 = func_08A5BC20(game, 0x0Cu, 4u);
    if (q3 + 8u != 0u) put(game, q3 + 8u, 0);
    func_08B5C078(game, q3, self + 0x5Cu);

    const u32 q4 = func_08A5BC20(game, 0x0Cu, 4u);
    if (q4 + 8u != 0u) put(game, q4 + 8u, 0);
    func_08B5C078(game, q4, self + 0x64u);

    return gt_core_holder_destroy(game, sp_14);
}

// func_08A8E85C with other constants:
GT_FUNCTION(0x08A8E640u, func_08A8E640, Word, (Game &game, u32 object)) {
    Frame frame(game, 0x40u);
    func_08A76ACC(game, object);
    put(game, object + 0x0u, 0x08CCD480u);
    put(game, object + 0x18u, 0u);
    put(game, object + 0x1Cu, 0u);
    put(game, object + 0x14u, 0u);
    func_08AAE204(game, object + 0x20u, 0x08CF6ED8u);
    func_08AAE204(game, object + 0x24u, 0x08CF6ED8u);
    put(game, object + 0x28u, object + 0x28u);
    put(game, object + 0x2Cu, object + 0x28u);
    func_08A90470(game, object + 0x30u, 0x08CF6ED8u);
    put(game, object + 0x34u, object + 0x34u);
    put(game, object + 0x38u, object + 0x34u);
    put(game, object + 0x3Cu, object + 0x3Cu);
    put(game, object + 0x40u, object + 0x3Cu);
    put(game, object + 0x44u, 0u);
    put(game, object + 0x48u, 0u);
    put(game, object + 0x4Cu, 0u);
    put(game, object + 0x50u, 0u);
    put(game, object + 0x54u, object + 0x54u);
    put(game, object + 0x58u, object + 0x54u);
    put(game, object + 0x5Cu, object + 0x5Cu);
    put(game, object + 0x60u, object + 0x5Cu);
    put(game, object + 0x64u, object + 0x64u);
    put(game, object + 0x68u, object + 0x64u);
    put(game, object + 0x6Cu, object + 0x6Cu);
    put(game, object + 0x70u, object + 0x6Cu);
    put(game, object + 0x74u, 0x08D74FDCu);
    put(game, object + 0x78u, 1u);
    func_08AAE320(game, frame.at(0x4u), 0x08CF6ED8u);
    const u32 kind = word(game, object + 0x78u);  // read before the allocation
    const u32 made = func_08A5BC20(game, 0x48u, 0x4u);
    func_08AAEBF0(game, made, frame.at(0x4u), 0x08CF6F04u, 5u, object + 0x74u, kind);
    put(game, made + 0x0u, 0x08CD5618u);
    put(game, made + 0x34u, made + 0x28u);
    put(game, made + 0x38u, 0u);
    put(game, made + 0x28u, 0u);
    put(game, made + 0x2Cu, 0u);
    put(game, made + 0x30u, made + 0x28u);
    put(game, made + 0x44u, 0u);
    put(game, made + 0x3Cu, 0u);
    put(game, made + 0x40u, 0u);
    put(game, frame.at(0x0u), made);
    func_08AAE204(game, frame.at(0x8u), frame.at(0x0u));
    if (object + 0x20u != frame.at(0x8u)) gt_core_holder_reset(game, object + 0x20u, word(game, frame.at(0x8u)));
    if (object + 0x24u != object + 0x20u) gt_core_holder_reset(game, object + 0x24u, word(game, object + 0x20u));
    gt_core_holder_destroy(game, frame.at(0x8u));
    gt_core_holder_destroy(game, frame.at(0x4u));
    const u32 footer = func_08A5BC20(game, 0xCu, 0x4u);
    if (footer + 0x8u != 0u) put8(game, footer + 0x8u, 0u);
    return func_08B5C078(game, footer, object + 0x6Cu);
}

// 0x08A8E85C (a0 = the object; v0 = 0x08B5C078's): an object constructor. 0x08A76ACC(a0) runs first, then the vtable
// 0x08CCD480 is stored and the fields at +0x14 .. +0x1C are cleared. 0x08AAE204(+0x20, 0x08CF6ED8) and (+0x24, same) build two
// node objects, +0x28 and +0x34 and +0x3C become self-linked pairs, +0x44 .. +0x50 are zero, +0x54 / +0x5C / +0x64 / +0x6C become
// self-linked pairs, and +0x74 gets the empty string header 0x08D74FDC with count 1 at +0x78. 0x08AAE320(sp + 4, 0x08CF6ED8) is a
// local node; a 0x48-byte object is made (0x08A5BC20(0x48, 4)) and built by 0x08AAEBF0(it, sp + 4, 0x08CF6F04, 5, +0x74, 1), given
// vtable 0x08CD5618 and its +0x24 .. +0x3C fields cleared; it is stored at sp + 0 and 0x08AAE204(sp + 8, sp) registers it. When
// +0x20 is not the local node at sp + 8 it is released (0x08A5BAD8(+0x20, word(sp + 8))) and +0x24 is released as well
// (0x08A5BAD8(+0x24, word(+0x20))). Both locals are freed (0x08A5B9EC), a 0xC-byte object is made (0x08A5BC20(0xC, 4)) whose byte
// +8 is cleared, and 0x08B5C078(it, +0x6C) runs last.
GT_FUNCTION(0x08A8E85Cu, func_08A8E85C, Void, (Game &game, u32 object)) {
    Frame frame(game, 0x40u);
    func_08A76ACC(game, object);
    put(game, object + 0x0u, 0x08CCD480u);
    put(game, object + 0x18u, 0u);
    put(game, object + 0x1Cu, 0u);
    put(game, object + 0x14u, 0u);
    func_08AAE204(game, object + 0x20u, 0x08CF6ED8u);
    func_08AAE204(game, object + 0x24u, 0x08CF6ED8u);
    put(game, object + 0x28u, object + 0x28u);
    put(game, object + 0x2Cu, object + 0x28u);
    func_08A90470(game, object + 0x30u, 0x08CF6ED8u);
    put(game, object + 0x34u, object + 0x34u);
    put(game, object + 0x38u, object + 0x34u);
    put(game, object + 0x3Cu, object + 0x3Cu);
    put(game, object + 0x40u, object + 0x3Cu);
    put(game, object + 0x44u, 0u);
    put(game, object + 0x48u, 0u);
    put(game, object + 0x4Cu, 0u);
    put(game, object + 0x50u, 0u);
    put(game, object + 0x54u, object + 0x54u);
    put(game, object + 0x58u, object + 0x54u);
    put(game, object + 0x5Cu, object + 0x5Cu);
    put(game, object + 0x60u, object + 0x5Cu);
    put(game, object + 0x64u, object + 0x64u);
    put(game, object + 0x68u, object + 0x64u);
    put(game, object + 0x6Cu, object + 0x6Cu);
    put(game, object + 0x70u, object + 0x6Cu);
    put(game, object + 0x74u, 0x08D74FDCu);
    put(game, object + 0x78u, 1u);
    func_08AAE320(game, frame.at(0x4u), 0x08CF6ED8u);
    const u32 count = word(game, object + 0x78u);  // read before the allocation
    const u32 made = func_08A5BC20(game, 0x48u, 0x4u);
    func_08AAEBF0(game, made, frame.at(0x4u), 0x08CF6F04u, 5u, object + 0x74u, count);
    put(game, made + 0x0u, 0x08CD5618u);
    put(game, made + 0x34u, made + 0x28u);
    put(game, made + 0x38u, 0u);
    put(game, made + 0x28u, 0u);
    put(game, made + 0x2Cu, 0u);
    put(game, made + 0x30u, made + 0x28u);
    put(game, made + 0x44u, 0u);
    put(game, made + 0x3Cu, 0u);
    put(game, made + 0x40u, 0u);
    put(game, frame.at(0x0u), made);
    func_08AAE204(game, frame.at(0x8u), frame.at(0x0u));
    if (object + 0x20u != frame.at(0x8u)) gt_core_holder_reset(game, object + 0x20u, word(game, frame.at(0x8u)));
    if (object + 0x24u != object + 0x20u) gt_core_holder_reset(game, object + 0x24u, word(game, object + 0x20u));
    gt_core_holder_destroy(game, frame.at(0x8u));
    gt_core_holder_destroy(game, frame.at(0x4u));
    const u32 footer = func_08A5BC20(game, 0xCu, 0x4u);
    if (footer + 0x8u != 0u) put8(game, footer + 0x8u, 0u);
    func_08B5C078(game, footer, object + 0x6Cu);
}

// Destructor of an object: sets its table, resets two holders, drops the shared node at +0x74 and tears down its lists and arrays.
GT_FUNCTION(0x08A8EC08u, func_08A8EC08, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x30u);
    const u32 record_a = frame.at(0x8u);
    const u32 record_b = frame.at(0x4u);

    put(game, self, 0x08CCD480u);
    func_08AAE204(game, record_a, 0x08CF6ED8u);
    if (self + 0x20u != record_a) gt_core_holder_reset(game, self + 0x20u, word(game, record_a));
    gt_core_holder_destroy(game, record_a);

    func_08AAE204(game, record_b, 0x08CF6ED8u);
    if (self + 0x24u != record_b) gt_core_holder_reset(game, self + 0x24u, word(game, record_b));
    gt_core_holder_destroy(game, record_b);

    const u32 list = word(game, self + 0x74u);
    const u32 node = list - 0xCu;
    if (node != 0x08D74FD0u) {
        const u32 left = func_08B60804(game, list - 4u, 0xFFFFFFFFu);
        if (static_cast<s32>(left) <= 0) func_08B8542C(game, node);
    }

    func_08C2AB00(game, self + 0x6Cu);
    func_08C2AB4C(game, self + 0x64u);
    func_08C2AB4C(game, self + 0x5Cu);
    func_08C2AB98(game, self + 0x54u);

    func_08C2AA30(game, word(game, self + 0x44u), word(game, self + 0x48u));
    const u32 first = word(game, self + 0x44u);
    if (first != 0u) func_08A5BC54(game, first);
    func_08C2B458(game, self + 0x3Cu);
    func_08C2B458(game, self + 0x34u);
    gt_core_holder_destroy(game, self + 0x30u);
    func_08C2AF5C(game, self + 0x28u);
    gt_core_holder_destroy(game, self + 0x24u);
    gt_core_holder_destroy(game, self + 0x20u);

    func_08C2AD44(game, word(game, self + 0x14u), word(game, self + 0x18u), frame.at(0x0u));
    const u32 head_first = word(game, self + 0x14u);
    if (head_first != 0u) func_08A5BC54(game, head_first);
    return func_08A780B0(game, self);
}

} // namespace gt::game
