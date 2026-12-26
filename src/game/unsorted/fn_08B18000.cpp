// Functions from 08B18000 on, in address order.
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BC.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08B18010u, func_08B18010, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CD9270u);
    {
        Frame frame(game, 0x10u);
        func_08B28BE0(game);
    }
    return func_08B24DA4(game, self);
}

GT_FUNCTION(0x08B18048u, func_08B18048, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CD9270u);
    {
        Frame frame(game, 0x10u);
        func_08B28BE0(game);
        func_08B24DA4(game, self);
    }
    func_08B64654(game, self);
}

// 0x08ABB2E4: the list at 0x08D77184 (next at +0, object at +4): virtual slot 0x68 on every object, func_08ABA3AC, then slot 0x6C on every object.
// 0x08ACEB40: slot a1 (240 bytes each) of the table at a0: when its flag byte (+0x4F5) is clear, set it, store a2 at +0x4C8,
// call func_08B24238(a2), func_08ACEA1C(a0, slot + 0x420) and tail-call func_08ACEA8C with the same pair.
// 0x08AEFF5C: func_08AF0910(0), then release the handles at 0x08D41AD0 + 0x538 / 0x53C when they are not negative (set to -1),
// and the object at +0x540 (func_08AD85C8, +0x540 and +0x544 cleared).
// 0x08B09824: under the lock 0x08D473E8: func_08B09394(*a0), func_08B3177C(*a0 + 0x120), the virtual at slot 0x20 of the object at (*a0)+0x110
// when set, func_08B093D4(a0) when the byte at (*a0)+0x11C is set; then the unlock tail call.
// 0x08B1815C: with the lock at a0 + 0x182C: when func_08B1A844() is zero, count a use at +0x1858; the first use skips the unlock-and-recheck;
// v0 = !func_08B1A844() after it (0 otherwise).
GT_FUNCTION(0x08B1815Cu, func_08B1815C, Word, (Game &game, u32 self)) {
    const u32 lock = self + 0x182Cu;
    Frame frame(game, 0x10u);
    func_08B34888(game, lock);
    u32 result = 0u;
    if (func_08B1A844(game) == 0u) {
        const u32 uses = word(game, self + 0x1858u) + 1u;
        put(game, self + 0x1858u, uses);
        if (uses != 1u) func_08B34B2C(game, lock);
        result = (func_08B1A844(game) ^ 1u) & 0xFFu;
    }
    func_08B34B24(game, lock);
    return result;
}

// func_0892C880 with other constants:
GT_FUNCTION(0x08B188B0u, func_08B188B0, Word, (Game &game, u32 a0)) {
    return func_08B20968(game, 0x08D68888u, a0);
}

GT_FUNCTION(0x08B188C0u, func_08B188C0, Word, (Game &game, u32 a0)) {
    return func_08B20A54(game, 0x08D68888u, a0, 0xFFFFFFFFu);
}

// Static initialiser: registers six name tables.
GT_FUNCTION(0x08B188D4u, func_08B188D4, Void, (Game &game, u32 construct, u32 priority)) {
    Frame frame(game, 0x10u);
    if (construct != 1u) {
        return;
    }
    if (priority != 0xFFFFu) {
        return;
    }
    func_08B2095C(game, 0x08D688B0u, 0x08C93130u, 7u);
    func_08B2095C(game, 0x08D688A8u, 0x08C930F0u, 8u);
    func_08B2095C(game, 0x08D688A0u, 0x08C930D0u, 4u);
    func_08B2095C(game, 0x08D68898u, 0x08C92F78u, 0x2Bu);
    func_08B2095C(game, 0x08D68890u, 0x08C92D20u, 0x4Bu);
    frame.close();
    func_08B2095C(game, 0x08D68888u, 0x08C92CC0u, 0xCu);
}

GT_FUNCTION(0x08B189A4u, func_08B189A4, Word, (Game &game, u32 a0)) {
    return func_08B20A54(game, 0x08D688B0u, a0, 0xFFFFFFFFu);
}

GT_FUNCTION(0x08B189B8u, func_08B189B8, Word, (Game &game, u32 a0)) {
    return func_08B20A54(game, 0x08D688A8u, a0, 0xFFFFFFFFu);
}

GT_FUNCTION(0x08B189CCu, func_08B189CC, Word, (Game &game, u32 a0)) {
    return func_08B20A54(game, 0x08D688A0u, a0, 0xFFFFFFFFu);
}

GT_FUNCTION(0x08B189E0u, func_08B189E0, Word, (Game &game, u32 a0)) {
    return func_08B20A54(game, 0x08D68898u, a0, 0xFFFFFFFFu);
}

GT_FUNCTION(0x08B189F4u, func_08B189F4, Word, (Game &game, u32 a0)) {
    return func_08B20A54(game, 0x08D68890u, a0, 0xFFFFFFFFu);
}

GT_FUNCTION(0x08B18A08u, func_08B18A08, Word, (Game &game, u32 a0)) {
    return func_08B20968(game, 0x08D688B0u, a0);
}

GT_FUNCTION(0x08B18A18u, func_08B18A18, Word, (Game &game, u32 a0)) {
    return func_08B20968(game, 0x08D688A8u, a0);
}

GT_FUNCTION(0x08B18A28u, func_08B18A28, Word, (Game &game, u32 a0)) {
    constexpr u32 kContext88A0 = 0x08D688A0u; return func_08B20968(game, kContext88A0, a0); }

GT_FUNCTION(0x08B18A38u, func_08B18A38, Word, (Game &game, u32 a0)) {
    return func_08B20968(game, 0x08D68898u, a0);
}

GT_FUNCTION(0x08B18A48u, func_08B18A48, Word, (Game &game, u32 a0)) {
    return func_08B20968(game, 0x08D68890u, a0);
}

// func_08B18A98(this): when active (+0x8), the virtual +0x1C of *this with (+0x0's object, +0x4);
// then clears all three.
GT_FUNCTION(0x08B18A98u, func_08B18A98, Word, (Game &game, u32 self)) {
    u32 result = 0u;
    u32 answer = 0u;
    answer = u8_at(game, self + 0x8u); result = answer;
    if (answer != 0u) {
        const u32 object = word(game, self);
        Frame frame(game, 0x10u);
        low_word_before(game, object);
        result = call_address(game, word(game, word(game, object) + 0x1Cu), {object, word(game, self + 0x4u)}).v0;
    }
    put8(game, self + 0x8u, 0u);
    put(game, self + 0x4u, 0u);
    put(game, self, 0u);
    return result;
}

// ---- 0x08B18B18: 0x08B18A98(this); 0x08B18A58(this, a1); v0 = this. ----
GT_FUNCTION(0x08B18B18u, func_08B18B18, Void, (Game &game, u32 self, u32 arg)) {
    Frame frame(game, 0x10u);
    func_08B18A98(game, self);
    func_08B18A58(game, self, arg);
}

// 0x08B18BF0: compares the word a0 points at with the word a1 points at; equal, the first object's vtable entry at
// +0x20 is called (a0 = that word, a1 = a0's +4, a2 = a1's +4) and the function returns 1, otherwise 0.
GT_FUNCTION(0x08B18BF0u, func_08B18BF0, Void, (Game &game, u32 left, u32 right)) {
    Frame frame(game, 0x10u);
    const u32 left_value = word(game, left), right_value = word(game, right);
    if (left_value != right_value) {
        return;
    }
    call_pointer(game, word(game, word(game, left_value) + 0x20u), {left_value, word(game, left + 0x4u), word(game, right + 0x4u)});
}

// func_08B18C3C(holder, a) -> 1 after the virtual +0x10 of *holder (object, a, holder[1]), 0 for null.
GT_FUNCTION(0x08B18C3Cu, func_08B18C3C, Void, (Game &game, u32 holder, u32 a1)) {
    const u32 object = word(game, holder);
    if (object != 0u) {
        Frame frame(game, 0x10u);
        call_pointer(game, word(game, word(game, object) + 0x10u), {object, a1, word(game, holder + 0x4u)});
    }
}

GT_FUNCTION(0x08B18CA4u, func_08B18CA4, Word, (Game &game, u32 self)) {
    return func_08B18AE4(game, word(game, self + 0x00000008u));
}

// Whether the object is owned by the current thread and holds a lock count.
GT_FUNCTION(0x08B18CACu, func_08B18CAC, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 owner = word(game, self);
    const u32 current = static_cast<u32>(func_08B9CEBC(game));
    u32 count = 0u;
    if (owner == current) count = word(game, self + 0x4u);
    return count != 0u ? 1u : 0u;
}

// Advances the ring of nodes at a0 (their next pointers at +0x30): moves the current index to the next node, and when that node is
// the last one, unlinks the node after it, relinks the head, and returns 1 for a relinked ring or 0 for an emptied one. v0 = flag.
GT_FUNCTION(0x08B18CECu, func_08B18CEC, Word, (Game &game, u32 self)) {
    u32 v1 = word(game, self + 0xCu);
    const u32 slot = v1 == 0u ? 0u : v1 + 4u;
    put(game, self + 0x10u, v1);
    const u32 limit = word(game, self + 0x14u);
    const u32 item = word(game, slot);
    put(game, self + 0xCu, item);
    u32 flag = 1u;
    if (item == limit) {
        const u32 head = word(game, self);
        v1 = head;
        const u32 tail = word(game, self + 8u);
        if (head == tail) {
            flag = 0u;
            put(game, self + 8u, 0u);
        } else {
            u32 node = head;
            u32 next = word(game, node + 0x30u);
            while (next != tail) {
                node = next;
                next = word(game, node + 0x30u);
            }
            put(game, self + 8u, node);
            flag = 1u;
            const u32 following = word(game, node + 0xCu);
            put(game, self + 0x10u, 0u);
            put(game, self + 0xCu, following);
            v1 = word(game, node + 0x10u);
            put(game, self + 0x14u, 0u);
            put(game, self + 0x18u, v1);
        }
    }
    return flag;
}

// func_08B18DFC(node): appends node to the list at 0x08D688FC (head, tail +0x4, count +0x8; next +0x4).
GT_FUNCTION(0x08B18DFCu, func_08B18DFC, Word, (Game &game, u32 node)) {
    constexpr u32 kList = 0x08D688FCu;
    const u32 tail = word(game, kList + 4u);
    put(game, kList + 4u, node);
    if (tail != 0u) put(game, tail + 4u, node);
    else put(game, kList, node);
    put(game, node != 0u ? node + 4u : 0u, 0u);
    put(game, kList + 8u, word(game, kList + 8u) + 1u);
    return node != 0u ? node + 4u : 0u;
}

// Appends a node to the list at +0x1C and counts it.
GT_FUNCTION(0x08B18E78u, func_08B18E78, Word, (Game &game, u32 self, u32 node)) {
    const u32 list = self + 0x1Cu;
    const u32 tail = word(game, list + 0x4u);
    put(game, list + 0x4u, node);
    if (tail != 0u) put(game, tail, node);
    else put(game, self + 0x1Cu, node);
    put(game, node, 0u);
    const u32 count = word(game, list + 0x8u) + 1u;
    put(game, list + 0x8u, count);
    return count;
}

// 0x08B18EA8: walks the list from word(a0+0x1C): r = 0x08B35FD8(word(node+4), a1). r == 0 answers word(node+8)
// (0 if node is null); otherwise continue with the next node; v0 = 0 at the end.
GT_FUNCTION(0x08B18EA8u, func_08B18EA8, Word, (Game &game, u32 self, u32 arg)) {
    Frame frame(game, 0x10u);
    u32 node = word(game, self + 0x1Cu);
    if (node == 0u) {
        return 0u;
    }
    do {
        const u32 r = gt_libc_strcmp(game, word(game, node + 4u), arg);
        if (r == 0u) {
            return node != 0u ? word(game, node + 8u) : 0u;
        }
        node = word(game, node);
    } while (node != 0u);
    return 0u;
}

// func_08B19154 with other constants:
GT_FUNCTION(0x08B1913Cu, func_08B1913C, Word, (Game &game, u32 a0, u32 a1)) {
    put(game, a0, a1);
    put(game, a0 + 0x18u, 0u);
    put(game, a0 + 0xCu, 0u);
    put(game, a0 + 0x10u, 0u);
    put(game, a0 + 0x14u, 0u);
    return func_08B18D64(game, a0);
}

GT_FUNCTION(0x08B19154u, func_08B19154, Void, (Game &game, u32 a0, u32 a1)) {
    put(game, a0, a1);
    put(game, a0 + 0x18u, 0u);
    put(game, a0 + 0xCu, 0u);
    put(game, a0 + 0x10u, 0u);
    put(game, a0 + 0x14u, 0u);
    func_08B18D64(game, a0);
}

// 0x08B1916C (a0 = object, a1 = a begin, a2 = an end or 0): 0x08B19154 seeds a walk at sp; every node's string at +8
// is compared byte for byte with [a1, a2) (or, with a2 == 0, checked by 0x08B35FD8), the node answers the address when
// it matches and 0x08B18CEC moves to the next node. v0 = the node or 0.
GT_FUNCTION(0x08B1916Cu, func_08B1916C, Word, (Game &game, u32 a0, u32 begin, u32 end)) {
    Frame frame(game, 0x30u);
    func_08B19154(game, frame.at(0u), word(game, a0));
    if (word(game, frame.at(8u)) == 0u) {
        return 0u;
    }
    for (;;) {
        const u32 node = word(game, frame.at(0xCu));
        const u32 text = word(game, node + 8u);
        // The registers the original sets before the mismatch jump to 0x08B18CEC: a1 = the right-hand cursor, a2 = begin - end.
        bool compared = false;
        if (end != 0u) {
            if (end == begin) {
                return node;
            }
            u32 left = begin;
            u32 right = text;
            bool equal = true;
            compared = true;
            do {
                if (u8_at(game, left) != u8_at(game, right)) {
                    equal = false;
                    break;
                }
                ++left;
                ++right;
            } while (left != end);
            if (equal) {
                return node;
            }
        } else if (gt_libc_strcmp(game, begin, text) == 0u) {
            return node;
        }
        if (compared) func_08B18CEC(game, frame.at(0u));
        else func_08B18CEC(game, frame.at(0u));
        if (word(game, frame.at(8u)) == 0u) {
            return 0u;
        }
    }
}

// Copies the a1 object into the frame slot through its virtual at +0xC, then builds self from the slot and releases
// it; returns self.
GT_FUNCTION(0x08B19244u, func_08B19244, Void, (Game &game, u32 self, u32 a1, u32 a2)) {
    Frame frame(game, 0x20u);
    const u32 slot = frame.at(0x0u);
    const u32 object = word(game, a1);
    call_address(game, word(game, object + 0xCu), {slot, a1, a2});
    func_08B18A58(game, self, slot);
    func_08B18A98(game, slot);
}

GT_FUNCTION(0x08B19354u, func_08B19354, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08B1928C(game, a0, a1, 1u);
}

GT_FUNCTION(0x08B19390u, func_08B19390, Void, (Game &game, u32 self, u32 a1, u32 third)) {
    u32 result;
    {
        Frame frame(game, 0x10u);
        result = func_08B1935C(game, self, a1);
    }
    func_08B18BCC(game, self, result, third);
}

// 0x08B193CC (a0 = object): a1 = 0x08B1935C(a0); tail 0x08B18C78(a0, a1).
GT_FUNCTION(0x08B193CCu, func_08B193CC, Word, (Game &game, u32 object, u32 a1)) {
    u32 value;
    {
        Frame frame(game, 0x10u);
        value = func_08B1935C(game, object, a1);
    }
    return func_08B18C78(game, object, value);
}

// Constructs a string joining the pieces two other objects hold.
GT_FUNCTION(0x08B193F8u, func_08B193F8, Word, (Game &game, u32 self, u32 other)) {
    Frame frame(game, 0x10u);
    put(game, self, 0x08D752A4u);
    const u32 source = word(game, other + 0x2Cu);
    if (source != 0u) {
        const u32 base = word(game, source + 0x8u);
        if (base != 0u) {
            func_08C4CD2C(game, base, self);
            if (word(game, word(game, self) - 0xCu) != 0u) func_08B952A8(game, self, 0x08CB5288u, 2u);
            const u32 piece = word(game, source + 0x4u);
            const u32 length = gt_libc_strlen(game, piece);
            func_08B952A8(game, self, piece, length);
        }
    }
    if (word(game, word(game, self) - 0xCu) != 0u) func_08B952A8(game, self, 0x08CB5288u, 2u);
    const u32 tail = word(game, other + 0x8u);
    const u32 tail_length = gt_libc_strlen(game, tail);
    func_08B952A8(game, self, tail, tail_length);
    return self;
}

// func_08B19590(a, b, c, d) -> a, after func_08B19538(a, b, func_08B1935C(b, c), d).
GT_FUNCTION(0x08B19590u, func_08B19590, Void, (Game &game, u32 a, u32 b, u32 c, u32 d)) {
    Frame frame(game, 0x10u);
    const u32 found = func_08B1935C(game, b, c);
    (void)func_08B19538(game, a, b, found, d);
}

GT_FUNCTION(0x08B1965Cu, func_08B1965C, Word, (Game &game, u32 self, u32 a1, u32 a2, u32 a3)) {
    Frame frame(game, 0x10u);
    const u32 found = func_08B1935C(game, a1, a2);
    func_08B195EC(game, self, a1, found, a3);
    return self;
}

// Parses the dot-separated / bracketed `string` against `source`, building up the result in `self`; `fallback` is the separator
// argument for a part without brackets. A null string, or its end, copies `source` into `self`; a failed parse clears `self`.
GT_FUNCTION(0x08B196B8u, func_08B196B8, Void, (Game &game, u32 self, u32 source, u32 string, u32 fallback)) {
    Frame frame(game, 0x30u);
    if (string == 0u) {
        func_08B18A58(game, self, source);
        return;
    }
    const auto clear = [&]() {
        put(game, self, 0u);
        put(game, self + 4u, 0u);
        put8(game, self + 8u, 0u);
    };
    u32 cursor = string;
    while (s8_at(game, cursor) != 0) {
        u32 closing = 0u;
        u32 tail = 0u;
        const u32 token = func_08B18B58(game, cursor);
        if (token != 0u && s8_at(game, token) == 0x5B) {
            const u32 inside = token + 1u;
            closing = func_08B7BA50(game, inside, 0x5Du);
            if (closing == 0u) {
                clear();
                return;
            }
            tail = func_08B18B98(game, inside, closing);
        }
        const u32 value = func_08B1916C(game, source, cursor, token);
        const u32 selected = (closing | token) != 0u ? tail : fallback;
        cursor = token + 1u;
        if (value == 0u) {
            clear();
            return;
        }
        func_08B19538(game, frame.at(0u), source, value, selected);
        func_08B18B18(game, source, frame.at(0u));
        func_08B18A98(game, frame.at(0u));
        if (token == 0u) break;
        if (closing != 0u) {
            const s32 after = s8_at(game, closing + 1u);
            cursor = after == 0x2E ? closing + 2u : closing + 1u;
        }
    }
    func_08B18A58(game, self, source);
}

// func_08B19814(out, a, b, c) -> out: func_08B196B8 of a copy of a (func_08B18A58) with (b, c), copied into
// out; the temporaries destroyed (func_08B18A98).
GT_FUNCTION(0x08B19814u, func_08B19814, Void, (Game &game, u32 out, u32 a1, u32 a2, u32 a3)) {
    Frame frame(game, 0x40u);
    (void)func_08B18A58(game, frame.at(0u), a1);
    (void)func_08B196B8(game, frame.at(12u), frame.at(0u), a2, a3);
    (void)func_08B18A58(game, out, frame.at(12u));
    (void)func_08B18A98(game, frame.at(12u));
    (void)func_08B18A98(game, frame.at(0u));
}

GT_FUNCTION(0x08B19894u, func_08B19894, Word, (Game &game)) {
    put(game, 0x08D68930u, 0x08CBFF88u);
    return 0x08CBFF88u;
}

// 0x08B198A8: a one-time static initialiser. When the guard byte at 0x08D68928 is clear and 0x08B6441C answers
// non-zero, the block at 0x08D68930 gets its vtable (+0 and +8) and cleared fields, 0x08B64494 runs on the guard and
// 0x08B77B1C registers 0x08B19894. v0 = the block.
GT_FUNCTION(0x08B198A8u, func_08B198A8, Word, (Game &game)) {
    constexpr u32 kGuard = 0x08D68928u;
    constexpr u32 kBlock = 0x08D68930u;
    Frame frame(game, 0x10u);
    if (static_cast<u32>(static_cast<s32>(static_cast<s8>(u8_at(game, kGuard)))) == 0u) {
        if (static_cast<u32>(func_08B6441C(game, kGuard)) != 0u) {
            put(game, kBlock + 0x8u, 0x08CB528Cu);
            put(game, kBlock + 0x30u, 0u);
            put(game, kBlock + 0x4u, 0u);
            put(game, kBlock + 0xCu, 0u);
            put(game, kBlock + 0x10u, 0u);
            put(game, kBlock + 0x14u, 0u);
            put(game, kBlock + 0x1Cu, 0u);
            put(game, kBlock + 0x20u, 0u);
            put(game, kBlock + 0x24u, 0u);
            put(game, kBlock + 0x2Cu, 0u);
            put(game, kBlock, 0x08CD92E0u);
            func_08B64494(game, kGuard);
            func_08B77B1C(game, 0x08B19894u);
        }
    }
    return kBlock;
}

// ---------------------------------------------------------------------------------------------------------------------
// 0x08B19948: tests the word at a0 against ten type probes; the first that matches with a non-zero word at +4 wins
// (returns 1), the last probe also answers 0 when it matches with +4 zero.
GT_FUNCTION(0x08B19948u, func_08B19948, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    (void)frame;
    auto matches = [&](u32 probe) -> bool {
        if (word(game, self) != call_address(game, probe, {self}).v0) return false;
        return word(game, self + 4u) != 0u;
    };
    if (matches(0x08BC473Cu) || matches(0x08BC48B4u) || matches(0x08BC45C4u) || matches(0x08BC444Cu) ||
        matches(0x08BC42D4u) || matches(0x08B9E8D4u) || matches(0x08BC415Cu) || matches(0x08BC3FE4u) ||
        matches(0x08BC4A2Cu)) {
        return 1u;
    }
    const u32 s0 = word(game, self);
    const u32 last = static_cast<u32>(func_08B9CEBC(game));
    return (s0 == last && word(game, self + 4u) != 0u) ? 1u : 0u;
}

// Static registrations: for (first=1, second=0xFFFF) clears two global lists, registers thirteen factory objects
// and three further object pairs, then returns the final list-add; any other pair returns 1 or 0xFFFF at once.
GT_FUNCTION(0x08B19A8Cu, func_08B19A8C, Word, (Game &game, u32 first, u32 second)) {
    if (first != 1u) return 1u;
    if (second != 0xFFFFu) return 0xFFFFu;
    Frame frame(game, 0x10u);
    const u32 table_a = 0x08D688ECu;
    const u32 table_b = 0x08D688FCu;
    put(game, table_a + 8u, 0u);
    put(game, table_a + 4u, 0u);
    put(game, table_b + 8u, 0u);
    put(game, table_b + 4u, 0u);
    put(game, table_a, 0u);
    put(game, table_b, 0u);
    const auto prepare_object = [&](u32 object, u32 vtable) {
        put(game, object + 8u, vtable);
        put(game, object + 0x30u, 0u);
        put(game, object + 0x2Cu, 0u);
    };
    {
        const u32 object = func_08BC48B4(game);
        prepare_object(object, 0x08CB5294u);
        func_08B18DFC(game, func_08BC48B4(game));
    }
    {
        const u32 object = static_cast<u32>(func_08B9CEBC(game));
        prepare_object(object, 0x08CB52A4u);
        func_08B18DFC(game, static_cast<u32>(func_08B9CEBC(game)));
    }
    {
        const u32 object = static_cast<u32>(func_08B9DDB0(game));
        prepare_object(object, 0x08CB52ACu);
        func_08B18DFC(game, static_cast<u32>(func_08B9DDB0(game)));
    }
    {
        const u32 object = func_08C4D18C(game);
        prepare_object(object, 0x08CB52B4u);
        func_08B18DFC(game, func_08C4D18C(game));
    }
    {
        const u32 object = func_08BC4A2C(game);
        prepare_object(object, 0x08CB52BCu);
        func_08B18DFC(game, func_08BC4A2C(game));
    }
    {
        const u32 object = func_08BC473C(game);
        prepare_object(object, 0x08CB52C4u);
        func_08B18DFC(game, func_08BC473C(game));
    }
    {
        const u32 object = func_08BC45C4(game);
        prepare_object(object, 0x08CB52CCu);
        func_08B18DFC(game, func_08BC45C4(game));
    }
    {
        const u32 object = func_08BC42D4(game);
        prepare_object(object, 0x08CB52D4u);
        func_08B18DFC(game, func_08BC42D4(game));
    }
    {
        const u32 object = func_08BC415C(game);
        prepare_object(object, 0x08CB52DCu);
        func_08B18DFC(game, func_08BC415C(game));
    }
    {
        const u32 object = func_08BC48B4(game);
        prepare_object(object, 0x08CB52E4u);
        func_08B18DFC(game, func_08BC48B4(game));
    }
    {
        const u32 object = func_08BC444C(game);
        prepare_object(object, 0x08CB52ECu);
        func_08B18DFC(game, func_08BC444C(game));
    }
    {
        const u32 object = static_cast<u32>(func_08B9E8D4(game));
        prepare_object(object, 0x08CB52F8u);
        func_08B18DFC(game, static_cast<u32>(func_08B9E8D4(game)));
    }
    {
        const u32 object = func_08BC3FE4(game);
        prepare_object(object, 0x08CB5304u);
        func_08B18DFC(game, func_08BC3FE4(game));
    }
    u32 node = 0u;
    {
        const u32 object = func_08C4CC3C(game);
        const u32 child = func_08B9BF48(game);
        put(game, object + 8u, child);
        put(game, object + 4u, 0x08CB5310u);
        node = func_08BC4BA4(game);
    }
    {
        const u32 creator = func_08C4CC3C(game);
        put(game, node + 8u, 0x08CB5314u);
        put(game, node + 0x2Cu, creator);
        put(game, node + 0x30u, 0u);
        node = func_08BC4BA4(game);
        func_08B18DFC(game, node);
    }
    {
        const u32 object = func_08C4CCB4(game);
        const u32 child = func_08B9BF48(game);
        put(game, object + 8u, child);
        put(game, object + 4u, 0x08CB531Cu);
        node = func_08BC4D2C(game);
    }
    {
        const u32 creator = func_08C4CCB4(game);
        put(game, node + 8u, 0x08CB5324u);
        put(game, node + 0x2Cu, creator);
        put(game, node + 0x30u, 0u);
        node = func_08BC4D2C(game);
        func_08B18DFC(game, node);
    }
    {
        const u32 object = func_08BC4EB4(game);
        const u32 creator = func_08C4CCB4(game);
        put(game, object + 8u, 0x08CB5340u);
        put(game, object + 0x2Cu, creator);
        put(game, object + 0x30u, 0u);
        node = func_08BC4EB4(game);
    }
    frame.close();
    return func_08B18DFC(game, node);
}

// Whether the calling thread holds it.
GT_FUNCTION(0x08B19DC8u, func_08B19DC8, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 owner = word(game, self);
    u32 result = 0u;
    if (owner == static_cast<u32>(func_08B9DDB0(game)) && word(game, self + 0x4u) != 0u) {
        result = 1u;
    } else {
        const u32 again = word(game, self);
        if (again == func_08C4D18C(game) && word(game, self + 0x4u) != 0u) result = 1u;
    }
    return result;
}

// 0x08B19E30: 0x08C4D2E4(caller's a0, a1 & 0xFF) — the delay slot masks the second argument to a byte.
GT_FUNCTION(0x08B19E30u, func_08B19E30, Word, (Game &game, u32 a0, u32 a1)) {
    Frame frame(game, 0x10u);
    return func_08C4D2E4(game, a0, a1 & 0xFFu);
}

// 0x08B19E68: 0x08C4D7D4 with all four argument registers the caller passed.
GT_FUNCTION(0x08B19E68u, func_08B19E68, Word, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    Frame frame(game, 0x10u);
    return func_08C4D7D4(game, a0, a1, a2, a3);
}

GT_FUNCTION(0x08B19E84u, func_08B19E84, Void, (Game &game, u32 a0, u32 a1)) {
    Frame frame(game, 0x10u);
    func_08C4DA5C(game, a0, a1);
}

// 0x08B19EA0: 0x08C4DC48(caller's a0, a1).
GT_FUNCTION(0x08B19EA0u, func_08B19EA0, Word, (Game &game, u32 a0, u32 a1)) {
    Frame frame(game, 0x10u);
    return func_08C4DC48(game, a0, a1);
}

// 0x08B19EBC: 0x08C4DF20(caller's a0, a1).
GT_FUNCTION(0x08B19EBCu, func_08B19EBC, Word, (Game &game, u32 a0, u32 a1)) {
    Frame frame(game, 0x10u);
    return func_08C4DF20(game, a0, a1);
}

// 0x08B19ED8: 0x08C4E244(caller's a0, a1).
GT_FUNCTION(0x08B19ED8u, func_08B19ED8, Word, (Game &game, u32 a0, u32 a1)) {
    Frame frame(game, 0x10u);
    return func_08C4E244(game, a0, a1);
}

// 0x08B19EF4: 0x08C4E448(caller's a0, a1).
GT_FUNCTION(0x08B19EF4u, func_08B19EF4, Word, (Game &game, u32 a0, u32 a1)) {
    Frame frame(game, 0x10u);
    return func_08C4E448(game, a0, a1);
}

// func_08B19FA4() -> 0x08D6896C.
GT_FUNCTION(0x08B19FA4u, func_08B19FA4, Word, (Game &)) {
    return 0x08D6896Cu;
}

// 0x08ACC6B4: j 0x08ACC640; lw a0, 0x0(a0)
// 0x08AD096C: j 0x08B2E9F8; nop
// 0x08B19FEC: j 0x08B19FB0; lw a0, 0x0(a0)
GT_FUNCTION(0x08B19FECu, func_08B19FEC, Void, (Game &game, u32 a0)) {
    func_08B19FB0(game, word(game, a0 + 0x0u));
}

// ---- 0x08B1A02C: 0x08B34888(this); 0x08B34B24(this); v0 = the byte at +0x2C read between the calls. ----
GT_FUNCTION(0x08B1A02Cu, func_08B1A02C, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_08B34888(game, self);
    const u32 value = u8_at(game, self + 0x2Cu);
    func_08B34B24(game, self);
    return value;
}

// 0x08B1A06C: a0 = the word at a0; calls 0x08B1A02C.
GT_FUNCTION(0x08B1A06Cu, func_08B1A06C, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    const u32 argument_value = word(game, a0);
    return func_08B1A02C(game, argument_value);
}

// 0x08A8DB8C: j 0x08A8DAB4; addiu a2, zero, 5
// 0x08ACC0EC: j 0x08ACBC10; lw a0, 0(a0)
// 0x08AD096C: j 0x08B2E9F8; nop
// 0x08B19FEC: j 0x08B19FB0; lw a0, 0(a0)
// 0x08B1A0B4: j 0x08B1A088; lw a0, 0(a0)
GT_FUNCTION(0x08B1A0B4u, func_08B1A0B4, Void, (Game &game, u32 a0)) {
    func_08B1A088(game, word(game, a0 + 0x0u));
}

// Waits under the lock until one of the two flags is set.
GT_FUNCTION(0x08B1A0BCu, func_08B1A0BC, Word, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        func_08B34888(game, self);
        for (;;) {
            u32 ready = u8_at(game, self + 0x2Cu);
            if (ready == 0u) ready = u8_at(game, self + 0x2Du);
            if (ready != 0u) break;
            func_08B34B2C(game, self);
        }
    }
    return static_cast<u32>(func_08B34B24(game, self));
}

GT_FUNCTION(0x08B1A128u, func_08B1A128, Word, (Game &game, u32 self)) {
    return func_08B1A0BC(game, word(game, self + 0x00000000u));
}

// Lock/unlock pair around a flag byte: 0x08B34888(a0), byte +0x2D = 1, 0x08B34CA0(a0), then tail call 0x08B34B24(a0).
GT_FUNCTION(0x08B1A130u, func_08B1A130, Void, (Game &game, u32 self)) {
    const Frame frame(game, 0x10u);
    func_08B34888(game, self);
    put8(game, self + 0x2Du, 1u);
    func_08B34CA0(game, self);
    func_08B34B24(game, self);
}

GT_FUNCTION(0x08B1A16Cu, func_08B1A16C, Void, (Game &game, u32 self)) {
    func_08B1A130(game, word(game, self + 0x00000000u));
}

// Tail call to 0x08B1A16C with this + 0x10 (the delay slot's addiu runs before the jump).
GT_FUNCTION(0x08B1A174u, func_08B1A174, Void, (Game &game, u32 a0)) {
    func_08B1A16C(game, a0 + 0x10u);
}

// Releases the queued references while the queue is marked active.
GT_FUNCTION(0x08B1A17Cu, func_08B1A17C, Word, (Game &game, u32 self)) {
    u32 result = 0u;
    u32 answer_2 = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x20u);
    const u32 queue = self + 0x2Cu;
    answer = u8_at(game, self + 0x60u); result = answer;
    while (answer != 0u) {
        if (func_08B1F3A8(game, self + 0x3Cu) != 0u) {
            func_08B28C44(game, self);
            answer_2 = u8_at(game, self + 0x60u); result = answer_2;
            if (answer_2 == 0u) return result;
        }
        const u32 node = func_08B1F2B8(game, queue);
        if (node != 0u) {
            func_08B19FF4(game, node);
            const u32 shared = word(game, node + 0x14u);
            if (shared != 0u) {
                const u32 uses = word(game, shared + 4u);
                put(game, shared + 4u, uses - 1u);
                if (uses == 1u) {
                    const u32 table = word(game, shared);
                    call_pointer(game, word(game, table + 8u), {shared});
                    const u32 weak = word(game, shared + 8u);
                    put(game, shared + 8u, weak - 1u);
                    if (weak == 1u) {
                        const u32 weakTable = word(game, shared);
                        call_pointer(game, word(game, weakTable + 0xCu), {shared});
                    }
                }
            }
            func_08B34DA0(game);
            func_08B64654(game, node);
        }
        answer = u8_at(game, self + 0x60u); result = answer;
    }
    return result;
}

// 0x08B1A284 (a0 = this): 0x08B2E924(this), then the tail call 0x08B1A17C(this); its v0 is the answer.
GT_FUNCTION(0x08B1A284u, func_08B1A284, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_08B2E924(game);
    return func_08B1A17C(game, self);
}

// 0x08B1A338 (a0 = a source, a1 = a target, a2 = a pair): 0x08B1A2AC(source, target) and 0x08B1A0B4(source); a 0x20-byte block
// (two zeroed head words, 0x08B34DA8 on its tail) takes the source's {+0, +4} at +0x10/+0x14 - the word at +4 with its count at
// +4 bumped when set - and the pair at +0x18/+0x1C; 0x08B1F1C4(target+0x2C, block), 0x08B28C74(target), v0 = source.
GT_FUNCTION(0x08B1A338u, func_08B1A338, Word, (Game &game, u32 source, u32 target, u32 pair_value)) {
    Frame frame(game, 0x20u);
    func_08B1A2AC(game, source);
    func_08B1A0B4(game, source);
    const u32 block = static_cast<u32>(func_08B62344(game, 0x20u));
    put(game, block, 0u);
    put(game, block + 4u, 0u);
    func_08B34DA8(game, block + 8u);
    put(game, block + 0x10u, word(game, source));
    const u32 shared = word(game, source + 4u);
    put(game, block + 0x14u, shared);
    if (shared != 0u) put(game, shared + 4u, word(game, shared + 4u) + 1u);
    const u32 first = word(game, pair_value);
    const u32 second = word(game, pair_value + 4u);
    put(game, block + 0x18u, first);
    put(game, block + 0x1Cu, second);
    func_08B1F1C4(game, target + 0x2Cu, block);
    func_08B28C74(game, target);
    return source;
}

// 0x08B1A4F4 (a0 = self): a 0x30-byte block is allocated and 0x08B28D34 builds in it (its answer is dropped), the block's
// bytes +0x2C / +0x2D are set and *self takes the block; a 0x10-byte block is then filled (vtable 0x08CD9310, two 1s and the
// first block) into *(self+4); the tail 0x08B8E380 gets (self+4, block, block).
GT_FUNCTION(0x08B1A4F4u, func_08B1A4F4, Void, (Game &game, u32 self)) {
    u32 block;
    {
        Frame frame(game, 0x10u);
        block = static_cast<u32>(func_08B62344(game, 0x30u));
        func_08B28D34(game, block);
        put8(game, block + 0x2Cu, 1u);
        put8(game, block + 0x2Du, 0u);
        put(game, self, block);
        const u32 second = static_cast<u32>(func_08B62344(game, 0x10u));
        put(game, second, 0x08CD9310u);
        put(game, second + 4u, 1u);
        put(game, second + 8u, 1u);
        put(game, second + 0xCu, block);
        put(game, self + 4u, second);
    }
    func_08B8E380(game, self + 4u, block, block);
}

// 0x08B1A580: func_08B28D34(this), func_08B1F478(this + 0x2C), clears +0x5C and the byte at +0x60.
GT_FUNCTION(0x08B1A580u, func_08B1A580, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_08B28D34(game, self);
    func_08B1F478(game, self + 0x2Cu);
    put8(game, self + 0x60u, 0u);
    put(game, self + 0x5Cu, 0u);
}

// func_08B1A5B4(this): func_08B28D34(this), func_08B1F478(this + 0x2C), byte +0x60 = 0, +0x5C = 0.
GT_FUNCTION(0x08B1A5B4u, func_08B1A5B4, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        (void)func_08B28D34(game, self);
        (void)func_08B1F478(game, self + 44u);
    }
    put8(game, self + 96u, 0u);
    put(game, self + 92u, 0u);
}

GT_FUNCTION(0x08B1A76Cu, func_08B1A76C, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CD9328u);
    return 0x08CD9328u;
}

GT_FUNCTION(0x08B1A77Cu, func_08B1A77C, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CD9328u);
    return 0x08CD9328u;
}

GT_FUNCTION(0x08B1A78Cu, func_08B1A78C, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CD9328u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08B1A79Cu, func_08B1A79C, Word, (Game &)) {
    return 0u;
}

// func_08B1A7A4() -> 0 as soon as the virtual +0x8 of an object of the chain at 0x08D773D8 returns 0, else 1.
GT_FUNCTION(0x08B1A7A4u, func_08B1A7A4, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    for (u32 node = word(game, 0x08D773D8u); node != 0u; node = word(game, node)) {
        const u32 object = word(game, node + 4u);
        if (call_pointer(game, word(game, word(game, object) + 8u), {object}).v0 == 0u) {
            return 0u;
        }
    }
    return 1u;
}

// 0x08B1A824: calls 0x08C19BEC with a0 = 0x08D68A0C.
GT_FUNCTION(0x08B1A824u, func_08B1A824, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    return func_08C19BEC(game, 0x08D68A0Cu);
}

// func_08B1A844(): func_08C19DFC(the static object at 0x08D689D0).
GT_FUNCTION(0x08B1A844u, func_08B1A844, Word, (Game &game)) {
    constexpr u32 kStaticObject = 0x08D689D0u;
    Frame frame(game, 0x10u);
    return func_08C19DFC(game, kStaticObject);
}

// Whether the first flag is set and the second is not.
GT_FUNCTION(0x08B1A864u, func_08B1A864, Word, (Game &game)) {
    u32 result = 0u;
    if (u8_at(game, 0x08D68A2Cu) != 0u && u8_at(game, 0x08D68A24u) == 0u) result = 1u;
    return result;
}

// 0x08B1A890: loop: while (0x08B1A844() == 0) 0x08B2E064(); v0 = the last 0x08B1A844 answer.
GT_FUNCTION(0x08B1A890u, func_08B1A890, Word, (Game &game)) {
    u32 result = 0u;
    Frame frame(game, 0x10u);
    while ((result = func_08B1A844(game)) == 0u) {
        func_08B2E064(game);
    }
    return result;
}

// func_08B1A8BC(v): the global 0x08D68A28 = v.
GT_FUNCTION(0x08B1A8BCu, func_08B1A8BC, Void, (Game &game, u32 a0)) {
    put(game, 0x08D68A28u, a0);
}

GT_FUNCTION(0x08B1A8C8u, func_08B1A8C8, Word, (Game &game)) {
    return u8_at(game, 0x08D68A24u);
}

GT_FUNCTION(0x08B1A8D4u, func_08B1A8D4, Void, (Game &game)) {
    put8(game, 0x08D68A24u, 1u);
}

// 0x08B1AA98 (a0 = flag): 0x08B344E0(0x08D689E4); gate = byte 0x08D68A2D; previous = byte 0x08D68A2E;
// byte 0x08D68A2E = flag & 0xFF; if gate != 0 and flag == 0: 0x08B1A9E4(). Then 0x08B3457C(0x08D689E4); v0 = previous.
GT_FUNCTION(0x08B1AA98u, func_08B1AA98, Word, (Game &game, u32 a0)) {
    const u32 flag = a0 & 0xFFu;
    Frame frame(game, 0x10u);
    gt_libc_page_heap_heap_lock(game, 0x08D689E4u);
    const u32 gate = static_cast<u32>(u8_at(game, 0x08D68A2Du));
    const u32 previous = static_cast<u32>(u8_at(game, 0x08D68A2Eu));
    put8(game, 0x08D68A2Eu, static_cast<u8>(flag));
    if (gate != 0u && flag == 0u) {
        func_08B1A9E4(game);
    }
    gt_libc_page_heap_heap_unlock(game, 0x08D689E4u);
    return previous;
}

// Raises a global flag and runs the common path.
GT_FUNCTION(0x08B1AB54u, func_08B1AB54, Word, (Game &game)) {
    put8(game, 0x08D68A2Cu, 1u);
    return func_08B1AB08(game);
}

// UTF-8 length of the UCS-2 range [begin, end).
GT_FUNCTION(0x08B1AB64u, func_08B1AB64, Word, (Game &game, u32 text, s32 begin, s32 end)) {
    u32 total = 0u;
    if (begin < end) {
        u32 at = text + static_cast<u32>(begin) * 2u;
        const u32 count = static_cast<u32>(end) - static_cast<u32>(begin);
        u32 done = 0u;
        do {
            const u32 unit = u16_at(game, at);
            ++done;
            at += 2u;
            total += 3u - (unit < 0x800u ? 1u : 0u) - (unit < 0x80u ? 1u : 0u);
        } while (done != count);
    }
    return total;
}

GT_FUNCTION(0x08B1ABB0u, func_08B1ABB0, Word, (Game &game, u32 cursor)) {
    u32 count = 0u;
    const u32 first = u8_at(game, cursor);
    if (first != 0u) {
        u32 step = static_cast<u32>(static_cast<s32>(static_cast<s8>(u8_at(game, (0x08C9316Cu + first)))));
        while (step != 0u) {
            cursor += step;
            const u32 byte = u8_at(game, cursor);
            count += 1u;
            if (byte == 0u) break;
            step = static_cast<u32>(static_cast<s32>(static_cast<s8>(u8_at(game, (0x08C9316Cu + byte)))));
        }
    }
    return count;
}

// func_08B1AC1C(const char **cursor) -> the UTF-8 code point at *cursor; *cursor moves past it.
// Continuation bytes are taken while the lead byte has more 1 bits (not checked to be 10xxxxxx);
// a stray continuation byte as lead gives its low 6 bits.
GT_FUNCTION(0x08B1AC1Cu, func_08B1AC1C, Word, (Game &game, u32 cursor)) {
    u32 p = word(game, cursor);
    u32 code = u8_at(game, p);
    ++p;
    if ((code & 0x80u) != 0u) {
        if ((code & 0x40u) == 0u) {
            code &= 0x3Fu;
        } else {
            u32 lead = code;
            u32 mask = 0xFFFFFFC0u;
            bool more;
            do {
                const u32 next = u8_at(game, p);
                lead <<= 1;
                code = (code << 6) | (next & 0x3Fu);
                ++p;
                mask <<= 5;
                more = (lead & 0x40u) != 0u;
            } while (more);
            code &= ~mask;
        }
    }
    put(game, cursor, p);
    return code;
}

// 0x08B1AD24 (a0 = out, a1 = u16 source, a2 = count): 0x08B1AC90(out, *source, 1) `count` times, source stepping two
// bytes (the count down in the call's delay slot), then a zero byte at the end; v0 = a0.
GT_FUNCTION(0x08B1AD24u, func_08B1AD24, Word, (Game &game, u32 self, u32 source, s32 count)) {
    Frame frame(game, 0x10u);
    u32 out = self;
    for (s32 remaining = count; remaining > 0; --remaining) {
        const u32 unit = u16_at(game, source);
        out = func_08B1AC90(game, out, unit, 1u);
        source += 2u;
    }
    put8(game, out, 0u);
    return self;
}

// 0x08B1AD88: copies a 0-terminated u16 string from a1 to a0, one 0x08B1AC90(dst, char, 1) per char (its result is the next
// dst), then a zero byte at the end. Returns the original a0.
GT_FUNCTION(0x08B1AD88u, func_08B1AD88, Word, (Game &game, u32 start, u32 src)) {
    Frame frame(game, 0x10u);
    u32 dst = start;
    u32 c = static_cast<u32>(u16_at(game, src));
    if (c != 0u) {
        u32 s0 = src + 2u;
        do {
            dst = func_08B1AC90(game, dst, c, 1u);
            c = static_cast<u32>(u16_at(game, s0));
            s0 += 2u;
        } while (c != 0u);
    }
    put8(game, dst, 0u);
    return start;
}

// UTF-8 length of a UTF-16 string.
GT_FUNCTION(0x08B1ADE4u, func_08B1ADE4, Word, (Game &game, u32 text)) {
    u32 unit = u16_at(game, text);
    u32 length = 0u;
    while (unit != 0u) {
        text += 0x2u;
        const u32 bytes = 3u - (unit < 0x800u ? 1u : 0u) - (unit < 0x80u ? 1u : 0u);
        unit = u16_at(game, text);
        length += bytes;
    }
    return length;
}

// 0x08B1AF14 (a0 = out, a1 = text): the text pointer goes in the frame slot. For each byte of the text, 0x08B1AE1C(slot, 1)
// answers; its low half is stored at out (2 bytes further each time), and a zero answer returns 0 at once. At the end a zero
// half is stored and v0 = out.
GT_FUNCTION(0x08B1AF14u, func_08B1AF14, Word, (Game &game, u32 out, u32 text)) {
    Frame frame(game, 0x20u);
    const u32 slot = frame.at(0u);
    put(game, slot, text);
    u32 cursor = out;
    for (;;) {
        const u32 pointer = word(game, slot);
        if (u8_at(game, pointer) == 0u) break;
        const u32 answer = func_08B1AE1C(game, slot, 1u) & 0xFFFFu;
        put16(game, cursor, static_cast<u16>(answer));
        if (answer == 0u) return answer;
        cursor += 2u;
    }
    put16(game, cursor, static_cast<u16>(0u));
    return out;
}

// 0x08B1AF7C: func_324DCC(this); this+0x28..0x34 = 0 (8-byte pairs); v0 = v1 = 0.
GT_FUNCTION(0x08B1AF7Cu, func_08B1AF7C, Word, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        func_08B28DCC(game, self);
    }
    put(game, self + 0x30u, 0u);
    put(game, self + 0x34u, 0u);
    put(game, self + 0x28u, 0u);
    put(game, self + 0x2Cu, 0u);
    return 0u;
}

// func_08B1AFB8(this): func_08B28DCC(this), then +0x30, +0x34, +0x28, +0x2C = 0.
GT_FUNCTION(0x08B1AFB8u, func_08B1AFB8, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        (void)func_08B28DCC(game, self);
    }
    for (const u32 offset : {48u, 52u, 40u, 44u}) put(game, self + offset, 0u);
}

GT_FUNCTION(0x08B1AFF4u, func_08B1AFF4, Void, (Game &game, u32 a0, u32, u32 a2, u32 a3)) {
    put(game, a0 + 0x30u, a2);
    put(game, a0 + 0x34u, a3);
}

// func_08B1B198(this) -> the 64-bit value at +0x30, read under the mutex at this.
GT_FUNCTION(0x08B1B198u, func_08B1B198, DoubleWord, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    (void)gt_libc_page_heap_heap_lock(game, self);
    const u32 low = word(game, self + 0x30u);
    const u32 high = word(game, self + 0x34u);
    (void)gt_libc_page_heap_heap_unlock(game, self);
    return pair(low, high);
}

// func_08B1B1E4(this): under the mutex at this, +0x30 = now - the previous stamp (+0x28, when positive),
// then the stamp = now (func_08B2E05C, 64-bit).
GT_FUNCTION(0x08B1B1E4u, func_08B1B1E4, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        const u64 now = func_08B2E05C(game);
        (void)gt_libc_page_heap_heap_lock(game, self);
        const u32 low = word(game, self + 0x28u), high = word(game, self + 0x2Cu);
        const u64 delta = ((static_cast<u64>(static_cast<u32>(now >> 32)) << 32) | static_cast<u32>(now)) - ((static_cast<u64>(high) << 32) | low);
        if (static_cast<s32>(high) > 0 || (high == 0u && low != 0u)) {
            put(game, self + 0x30u, static_cast<u32>(delta));
            put(game, self + 0x34u, static_cast<u32>(delta >> 32));
        }
        put(game, self + 0x28u, static_cast<u32>(now));
        put(game, self + 0x2Cu, static_cast<u32>(now >> 32));
    }
    gt_libc_page_heap_heap_unlock(game, self);
}

// Binary search of the signed key a0 over the halfwords at a1, with a2 as the end: lo = 0, hi = a2; while lo + 1 < hi, mid = (lo + hi) >> 1,
// and key < table[mid] moves hi to mid, otherwise lo to mid. Returns lo.
GT_FUNCTION(0x08B1B268u, func_08B1B268, Word, (Game &game, s32 key, u32 table, u32 hi)) {
    u32 lo = 0u;
    do {
        const u32 mid = static_cast<u32>(static_cast<s32>((lo + hi)) >> 1u);
        const u32 entry = table + (mid << 1);
        if (key < static_cast<s32>(u16_at(game, entry))) hi = mid;
        else lo = mid;
    } while (static_cast<s32>(lo + 1u) < static_cast<s32>(hi));
    return lo;
}

// Leap-year test of a signed year.
GT_FUNCTION(0x08B1B2A8u, func_08B1B2A8, Word, (Game &, s32 year)) {
    const s32 century = year / 100;
    const bool by_four = (year & 3) == 0;
    bool leap = (century & 3) == 0;
    if (year - century * 100 != 0) leap = by_four;
    return leap ? 1u : 0u;
}

// func_08B1B2F4(year, month, day) -> the day number of the date (Gregorian, month 1..12, 1721425 for
// 0001-01-01's eve; cumulative month lengths at 0x08C9326C, leap rows 13 halves on).
GT_FUNCTION(0x08B1B2F4u, func_08B1B2F4, Word, (Game &game, u32 a0, u32 a1, u32 day)) {
    const auto year = static_cast<s32>(a0);
    const auto month = static_cast<s32>(a1 - 1u);
    s32 month_in_year = month - (month / 12) * 12;
    s32 full_year = month / 12 + year;
    if (month_in_year < 0) {
        full_year -= 1;
        month_in_year += 12;
    }
    const s32 before = full_year - 1;
    const s32 centuries = before / 100;
    u32 leap = (before & 3) == 3 ? 1u : 0u;
    if (before - centuries * 100 == 99) leap = (centuries & 3) == 3 ? 1u : 0u;
    const u32 days_before = static_cast<u32>(before) * 365u + static_cast<u32>(before / 4) - static_cast<u32>(centuries);
    const u32 month_start = u16_at(game, 0x08C9326Cu + (leap * 13u + static_cast<u32>(month_in_year)) * 2u);
    return day + (static_cast<u32>(centuries / 4) + days_before + month_start) + 0x1A4451u;
}

// func_08B1B668(this): func_08B1B620(func_08B1B40C(this), func_08B1B60C(this + 4)).
GT_FUNCTION(0x08B1B668u, func_08B1B668, DoubleWord, (Game &game, u32 self)) {
    u32 first = 0u, second = 0u;
    {
        Frame frame(game, 0x10u);
        first = func_08B1B40C(game, self);
        second = func_08B1B60C(game, self + 4u);
    }
    return func_08B1B620(game, first, second);
}

// Seconds (a0:a1, 64-bit) to the date and time: t = seconds + 12 h; v0 = func_08B1B420(t / 86400) and
// v1 = func_08B1B6A8(t % 86400) (the 64-bit division routines func_08B6F518 and func_08B6FBA4). The original packs them
// through stack bytes field by field; every bit lands where it was.
GT_FUNCTION(0x08B1B740u, func_08B1B740, DoubleWord, (Game &game, u32 a0, u32 a1)) {
    const u32 low = a0 + 0xA8C0u;
    const u32 high = a1 + (low < a0 ? 1u : 0u);
    Frame frame(game, 0x20u);
    const u32 days = func_08B6F518(game, low, high, 0x15180u, 0u);
    const u32 date = func_08B1B420(game, days);
    const u32 seconds = func_08B6FBA4(game, low, high, 0x15180u, 0u);
    const u32 time = func_08B1B6A8(game, seconds);
    return pair(date, time);
}

// func_08B1B87C(): runs every registered callback (list at 0x08D773E0: next +0x0, entry +0x4 = {function,
// argument}).
GT_FUNCTION(0x08B1B87Cu, func_08B1B87C, Void, (Game &game)) {
    Frame frame(game, 0x10u);
    for (u32 node = word(game, 0x08D773E0u); node != 0u; node = word(game, node)) {
        const u32 entry = word(game, node + 4u);
        if (const u32 function = word(game, entry); function != 0u) (void)call_pointer(game, function, {word(game, entry + 4u)});
    }
}

GT_FUNCTION(0x08B1B8F0u, func_08B1B8F0, Void, (Game &game)) {
    func_08B2E20C(game);
}

GT_FUNCTION(0x08B1B8F8u, func_08B1B8F8, Void, (Game &game)) {
    func_08B2E20C(game);
}

// func_08B1B900(a, b) -> func_08B2E7DC(&{0, 0}, a, b).
GT_FUNCTION(0x08B1B900u, func_08B1B900, Word, (Game &game, u32 a0, u32 a1)) {
    Frame frame(game, 0x20u);
    put(game, frame.at(0u), 0u);
    put(game, frame.at(4u), 0u);
    return func_08B2E7DC(game, frame.at(0u), a0, a1);
}

// ---- 0x08B1B92C: obj = 0x08B2E7DC(a0, a1, a2, a3); obj->+0xC = a3 & 0xFF; 0x08B2E214(obj); v0 = obj. ----
GT_FUNCTION(0x08B1B92Cu, func_08B1B92C, Word, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    Frame frame(game, 0x10u);
    const u32 byte = a3 & 0xFFu;
    const u32 object = func_08B2E7DC(game, a0, a1, a2);
    put8(game, object + 0xCu, static_cast<u8>(byte));
    func_08B2E214(game, object);
    return object;
}

// func_08B1B96C(a, b, flag) -> func_08B1B92C(a, &local pair (0, 0), b, flag).
GT_FUNCTION(0x08B1B96Cu, func_08B1B96C, Word, (Game &game, u32 a, u32 b, u32 a2)) {
    const u32 flag = a2 & 0xFFu;
    Frame frame(game, 0x20u);
    put(game, frame.at(0x0u), 0u);
    put(game, frame.at(0x4u), 0u);
    return func_08B1B92C(game, a, frame.at(0x0u), b, flag);
}

// 0x08B1B99C: func_08B2E224(this) then func_08B2E28C(this), both with this in a0.
GT_FUNCTION(0x08B1B99Cu, func_08B1B99C, Word, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        func_08B2E224(game, self);
    }
    return func_08B2E28C(game, self);
}

// 0x08B1B9C4 (72 B): calls 0x08B2E1F8(a0, a1), then stores the byte a1 & 0xFF at +0xC and clears the rest of the record.
GT_FUNCTION(0x08B1B9C4u, func_08B1B9C4, Word, (Game &game, u32 self, u32 a1)) {
    u32 result = 0u;
    Frame frame(game, 0x10u);
    const u32 flag = a1 & 0xFFu;
    result = func_08B2E1F8(game, self);
    put8(game, self + 0xCu, flag);
    put(game, self + 0x14u, 0u);
    put(game, self + 0x4u, 0u);
    put(game, self + 0x8u, 0u);
    put8(game, self + 0xDu, 0u);
    put(game, self + 0x10u, 0u);
    return result;
}

// func_08B1BA0C(this, flag): base func_08B2E1F8, then the byte +0xC = flag and the rest cleared.
GT_FUNCTION(0x08B1BA0Cu, func_08B1BA0C, Void, (Game &game, u32 self, u32 a1)) {
    const u32 flag = a1 & 0xFFu;
    {
        Frame frame(game, 0x10u);
        func_08B2E1F8(game, self);
    }
    put8(game, self + 0xCu, static_cast<u8>(flag));
    put(game, self + 0x14u, 0u);
    put(game, self + 0x4u, 0u);
    put(game, self + 0x8u, 0u);
    put8(game, self + 0xDu, 0u);
    put(game, self + 0x10u, 0u);
}

// func_08B1BA54(a, b) -> func_08B2E7DC(a, &{0, 0}, b).
GT_FUNCTION(0x08B1BA54u, func_08B1BA54, Word, (Game &game, u32 a0, u32 a1)) {
    Frame frame(game, 0x20u);
    put(game, frame.at(0u), 0u);
    put(game, frame.at(4u), 0u);
    return func_08B2E7DC(game, a0, frame.at(0u), a1);
}

// 0x08B1BA7C: a zeroed two-word block goes to the callee as a0; v0 is the callee's.
GT_FUNCTION(0x08B1BA7Cu, func_08B1BA7C, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0x20u);
    put(game, frame.at(0u), 0u);
    put(game, frame.at(4u), 0u);
    return func_08B1BA54(game, frame.at(0u), a0);
}

GT_FUNCTION(0x08B1BAA4u, func_08B1BAA4, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 mask = 1u << (a1 & 31u);
    return (word(game, a0 + 0u) & mask) != 0u ? 1u : 0u;
}

// func_08B1BB00 with other constants:
GT_FUNCTION(0x08B1BABCu, func_08B1BABC, Word, (Game &game, u32 self)) {
    put(game, self + 0x48u, 0x411Au);
    put(game, self + 0x4Cu, 0u);
    put(game, self + 0x40u, 0u);
    put(game, self + 0x44u, 0u);
    put(game, self, 2u);
    put(game, self + 0xCu, 1u);
    put(game, self + 4u, 1u);
    put(game, self + 8u, 0u);
    put(game, self + 0x10u, 0u);
    put(game, self + 0x14u, 0u);
    return 2u;
}

// Initialises the block's counters: a 0x411A limit at +0x48, mode 2 at +0, +4 and +0xC set to 1, the rest zeroed.
GT_FUNCTION(0x08B1BB00u, func_08B1BB00, Void, (Game &game, u32 self)) {
    put(game, self + 0x48u, 0x411Au);
    put(game, self + 0x4Cu, 0u);
    put(game, self + 0x40u, 0u);
    put(game, self + 0x44u, 0u);
    put(game, self, 2u);
    put(game, self + 0xCu, 1u);
    put(game, self + 4u, 1u);
    put(game, self + 8u, 0u);
    put(game, self + 0x10u, 0u);
    put(game, self + 0x14u, 0u);
}

// Advances a five-slot ring cursor: the cursor (+0) moves into +0xC, the number it displaced (+0xC) into +0x10, then the
// cursor steps on and keeps stepping while it names one of the three remembered slots (+4, +8, the old +0xC). The bit of
// the slot it stops on is cleared in the +0x14 mask; v0 = the complement mask the original leaves behind.
GT_FUNCTION(0x08B1BB44u, func_08B1BB44, Void, (Game &game, u32 self)) {
    u32 answer = 0u;
    const u32 cursor = word(game, self);
    const u32 remembered = word(game, self + 0xCu);
    const u32 skip_a = word(game, self + 4u);
    const u32 skip_b = word(game, self + 8u);
    // The compiler's signed division by 5: `mult` by 0x66666667, `mfhi`, `sra 1`, minus the sign.
    const auto divided_by_five = [](u32 value) {
        const s32 signed_value = static_cast<s32>(value);
        const s64 product = static_cast<s64>(signed_value) * 0x66666667LL;
        const s32 high = static_cast<s32>(static_cast<u64>(product) >> 32);
        return static_cast<u32>((high >> 1) - (signed_value >> 31));
    };
    put(game, self + 0xCu, cursor);
    put(game, self + 0x10u, remembered);
    u32 index = (cursor + 1u) - 5u * divided_by_five(cursor + 1u);
    put(game, self, index);
    for (;;) {
        const u32 next = index + 1u;
        if (skip_a != index && skip_b != index && remembered != index) break;
        index = next - 5u * divided_by_five(next);
        put(game, self, index);
    }
    answer = ~(1u << (index & 31u));
    put(game, self + 0x14u, word(game, self + 0x14u) & answer);
}

GT_FUNCTION(0x08B1BBECu, func_08B1BBEC, Void, (Game &game, u32 a0)) {
    u32 answer = 0u;
    u32 kept_v1 = 0u;
    answer = word(game, a0 + 0xCu);
    kept_v1 = word(game, a0 + 0x10u);
    put(game, a0 + 4u, answer);
    put(game, a0 + 8u, kept_v1);
}

GT_FUNCTION(0x08B1BC00u, func_08B1BC00, Void, (Game &game, u32 a0)) {
    put(game, a0 + 8u, 0u);
    put(game, a0 + 0u, 0u);
    put(game, a0 + 4u, 0u);
}

GT_FUNCTION(0x08B1BC10u, func_08B1BC10, Void, (Game &game, u32 a0)) {
    put(game, a0 + 8u, 0u);
    put(game, a0 + 0u, 0u);
    put(game, a0 + 4u, 0u);
}

GT_FUNCTION(0x08B1BC8Cu, func_08B1BC8C, Void, (Game &game, u32 a0)) {
    u32 answer = 0u;
    answer = word(game, a0 + 8u);
    put(game, a0 + 4u, answer);
}

GT_FUNCTION(0x08B1BE28u, func_08B1BE28, Word, (Game &game, u32 self)) {
    return word(game, self + 40u);
}

GT_FUNCTION(0x08B1BE38u, func_08B1BE38, Word, (Game &game, u32 self)) {
    return word(game, self + 44u);
}

GT_FUNCTION(0x08B1BE40u, func_08B1BE40, Word, (Game &game, u32 self)) {
    return word(game, self + 48u);
}

GT_FUNCTION(0x08B1BE48u, func_08B1BE48, Word, (Game &game, u32 self)) {
    return word(game, self + 120u);
}

GT_FUNCTION(0x08B1BE50u, func_08B1BE50, Word, (Game &game, u32, u32 a1)) {
    return func_08B1BE48(game, a1);
}

GT_FUNCTION(0x08B1BE58u, func_08B1BE58, Word, (Game &game, u32 self)) {
    return word(game, self + 124u);
}

GT_FUNCTION(0x08B1BEACu, func_08B1BEAC, Float, (Game &game, u32 self)) {
    return float_at(game, self + 136u);
}

GT_FUNCTION(0x08B1BEB4u, func_08B1BEB4, Float, (Game &game, u32 self)) {
    return float_at(game, self + 140u);
}

GT_FUNCTION(0x08B1BEBCu, func_08B1BEBC, Void, (Game &game, u32 a0, u32 a1)) {
    Frame frame(game, 0x10u);
    {
        const u32 self = a0;
        if (a1 != 0u) put(game, self + 4u, func_08B1BE30(game, self, a1));
    }
}

GT_FUNCTION(0x08B1BEECu, func_08B1BEEC, Void, (Game &game, u32 a0, u32 a1)) {
    Frame frame(game, 0x10u);
    {
        const u32 self = a0;
        if (a1 != 0u) put(game, self + 4u, func_08B1BE50(game, self, a1));
    }
}

// Fills whichever of two signed words is negative from the other; true when the result is not negative.
GT_FUNCTION(0x08B1BF4Cu, func_08B1BF4C, Word, (Game &game, u32 left, u32 right)) {
    u32 first = word(game, left);
    if (static_cast<s32>(first) < 0) {
        first = word(game, right);
        put(game, left, first);
    }
    if (static_cast<s32>(word(game, right)) < 0) {
        put(game, right, first);
        first = word(game, left);
    }
    return (~first) >> 31;
}

// 0x08B1BF80: 0x08B28DC4(this + 0x98); then tail call 0x08B28DC4(this).
GT_FUNCTION(0x08B1BF80u, func_08B1BF80, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_08B28DC4(game, self + 0x98u);
    frame.close();
    return func_08B28DC4(game, self);
}

} // namespace gt::game
