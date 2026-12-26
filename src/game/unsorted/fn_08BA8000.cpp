// Functions from 08BA8000 on, in address order.
#include "gt/functions/0888.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

// 0x08BA8C48 (a0 = this): the vtable 0x08CC1918 is stored, the array ending at this + 0x28 (records of 0xC before
// this + 0x4C) is walked from the end with 0x08BA76B8(record, record + 4, &flag) and each held object released with
// 0x08B35254; then the vtable 0x08CC18E0, the reference counts at node + 4 and node + 8 of the node at this + 0x1C
// (each one released with the virtual at +8 / +0xC when it drops to zero), 0x08B8E5D8(word + 8, word + 0xC, sp),
// 0x08B35254(word(this + 8)) and the vtable 0x08CBF518 finish. v0 = 0x08CBF518.
GT_FUNCTION(0x08BA8C48u, func_08BA8C48, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x30u);
    const u32 begin = self + 0x28u;
    put(game, self, 0x08CC1918u);
    if (begin != 0u) {
        u32 node = self + 0x40u;
        if (self + 0x4Cu != begin) {
            for (;;) {
                func_08BA76B8(game, word(game, node), word(game, node + 4u), frame.at(1u));
                const u32 held = word(game, node);
                if (held != 0u) gt_libc_free(game, held);
                if (node == begin) break;
                node -= 0xCu;
            }
        }
    }
    const u32 element = word(game, self + 0x1Cu);
    put(game, self, 0x08CC18E0u);
    if (element != 0u) {
        const u32 count = word(game, element + 4u);
        put(game, element + 4u, count - 1u);
        if (count == 1u) {
            call_pointer(game, word(game, word(game, element) + 8u), {element});
            const u32 other = word(game, element + 8u);
            put(game, element + 8u, other - 1u);
            if (other == 1u) call_pointer(game, word(game, word(game, element) + 0xCu), {element});
        }
    }
    func_08B8E5D8(game, word(game, self + 8u), word(game, self + 0xCu), frame.at(0u));
    const u32 member = word(game, self + 8u);
    if (member != 0u) gt_libc_free(game, member);
    put(game, self, 0x08CBF518u);
    return 0x08CBF518u;
}

GT_FUNCTION(0x08BA8D78u, func_08BA8D78, Void, (Game &)) {
}

GT_FUNCTION(0x08BA8D80u, func_08BA8D80, Word, (Game &game, u32 a0)) {
    return func_088884E8(game, a0 + 0xFFFFFFF8u);
}

GT_FUNCTION(0x08BA8D88u, func_08BA8D88, Word, (Game &game, u32 a0)) {
    return func_088884F0(game, a0 + 0xFFFFFFF8u);
}

// Adjustor thunk: moves the second argument back to the object start.
GT_FUNCTION(0x08BA8E48u, func_08BA8E48, Word, (Game &game, u32 a0, u32 a1, u32 a2)) {
    const u32 next_a1 = a1 - (0x8u);
    return func_088885E4(game, a0, next_a1, a2);
}

// Adjustor thunk: moves the second argument back to the object start.
GT_FUNCTION(0x08BA8E50u, func_08BA8E50, Word, (Game &game, u32 a0, u32 a1, u32 a2)) {
    const u32 next_a1 = a1 - (0x8u);
    return func_08888640(game, a0, next_a1, a2);
}

// Adjustor thunk: moves the second argument back to the object start.
GT_FUNCTION(0x08BA8E58u, func_08BA8E58, Word, (Game &game, u32 a0, u32 a1, u32 a2)) {
    const u32 next_a1 = a1 - (0x8u);
    return func_08888694(game, a0, next_a1, a2);
}

// The entry of a secondary base: `this` moved to the whole object, then the function itself.
GT_FUNCTION(0x08BA8E60u, func_08BA8E60, Void, (Game &game, u32 a0)) {
    func_08BA8E68(game, a0 - 8u);
}

// Deleting destructor (this is 8 bytes into the object): releases three entries and a buffer.
GT_FUNCTION(0x08BA8E68u, func_08BA8E68, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x30u);
    const u32 first = self + 0x1Cu;
    put(game, self, 0x08CC19B0u);
    put(game, self + 8u, 0x08CC19ECu);
    if (first != 0u && first != self + 0x40u) {
        u32 entry = self + 0x34u;
        for (u32 left = 3u; left != 0u; --left) {
            func_08BA8D90(game, word(game, entry), word(game, entry + 4u), frame.at(1u));
            const u32 block = word(game, entry);
            if (block != 0u) gt_libc_free(game, block);
            entry -= 0xCu;
        }
    }
    put(game, self, 0x08CC1950u);
    const u32 buffer = word(game, self + 0xCu);
    const u32 size = word(game, self + 0x10u);
    put(game, self + 8u, 0x08CC198Cu);
    func_08B8E594(game, buffer, size, frame.at(0u));
    const u32 block = word(game, self + 0xCu);
    if (block != 0u) gt_libc_free(game, block);
    put(game, self + 8u, 0x08CBF578u);
    put(game, self, 0x08CBF518u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BA8F6Cu, func_08BA8F6C, Void, (Game &game, u32 at, u32 last, u32)) {
    if (last == at) return;
    Frame frame(game, 0x10u);
    do {
        func_0888879C(game, at);
        at += 8u;
    } while (last != at);
}

GT_FUNCTION(0x08BAA16Cu, func_08BAA16C, Word, (Game &game, u32 a0)) {
    return func_088899CC(game, a0 + 0xFFFFFFF8u);
}

// The entry of a secondary base: `this` moved to the whole object, then the function itself.
GT_FUNCTION(0x08BAA174u, func_08BAA174, Word, (Game &game, u32 a0)) {
    return func_08BAA17C(game, a0 - 8u);
}

GT_FUNCTION(0x08BAA17Cu, func_08BAA17C, Word, (Game &game, u32 self)) {
    // Destructor.
    Frame frame(game, 0x20);
    const u32 holder = word(game, self + 0xC);
    const u32 item = word(game, self + 0x10);
    put(game, self, 0x08CC1950u);
    put(game, self + 0x8, 0x08CC198Cu);
    func_08B8E594(game, holder, item, frame.at(0));
    const u32 owned = word(game, self + 0xC);
    if (owned != 0) gt_libc_free(game, owned);
    put(game, self, 0x08CBF518u);
    put(game, self + 0x8, 0x08CBF578u);
    return 0x08CBF518u;
}

// The entry of a secondary base: `this` moved to the whole object, then the function itself.
GT_FUNCTION(0x08BAA1F0u, func_08BAA1F0, Void, (Game &game, u32 a0)) {
    func_08BAA1F8(game, a0 - 8u);
}

GT_FUNCTION(0x08BAA1F8u, func_08BAA1F8, Void, (Game &game, u32 self)) {
    // Deleting destructor.
    Frame frame(game, 0x20);
    const u32 holder = word(game, self + 0xC);
    const u32 item = word(game, self + 0x10);
    put(game, self, 0x08CC1950u);
    put(game, self + 0x8, 0x08CC198Cu);
    func_08B8E594(game, holder, item, frame.at(0));
    const u32 owned = word(game, self + 0xC);
    if (owned != 0) gt_libc_free(game, owned);
    put(game, self + 0x8, 0x08CBF578u);
    put(game, self, 0x08CBF518u);
    func_08B64654(game, self);
}

// The entry of a secondary base: `this` moved to the whole object, then the function itself.
GT_FUNCTION(0x08BAA274u, func_08BAA274, Word, (Game &game, u32 a0)) {
    return func_08BAA27C(game, a0 - 8u);
}

// Destructor (this is 8 bytes into the object): releases three entries and a buffer.
GT_FUNCTION(0x08BAA27Cu, func_08BAA27C, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x30u);
    const u32 first = self + 0x1Cu;
    put(game, self, 0x08CC19B0u);
    put(game, self + 8u, 0x08CC19ECu);
    if (first != 0u && first != self + 0x40u) {
        u32 entry = self + 0x34u;
        for (u32 left = 3u; left != 0u; --left) {
            func_08BA8D90(game, word(game, entry), word(game, entry + 4u), frame.at(1u));
            const u32 block = word(game, entry);
            if (block != 0u) gt_libc_free(game, block);
            entry -= 0xCu;
        }
    }
    put(game, self, 0x08CC1950u);
    const u32 buffer = word(game, self + 0xCu);
    const u32 size = word(game, self + 0x10u);
    put(game, self + 8u, 0x08CC198Cu);
    func_08B8E594(game, buffer, size, frame.at(0u));
    const u32 block = word(game, self + 0xCu);
    if (block != 0u) gt_libc_free(game, block);
    put(game, self, 0x08CBF518u);
    put(game, self + 8u, 0x08CBF578u);
    return 0x08CBF518u;
}

GT_FUNCTION(0x08BAA378u, func_08BAA378, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BAA380u, func_08BAA380, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BAA388u, func_08BAA388, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CC1AA8u);
    return 0x08CC1AA8u;
}

GT_FUNCTION(0x08BAA398u, func_08BAA398, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC1AA8u);
    func_08B64654(game, self);
}

// func_08BAA3A8(this, value) -> whether it changed: sets this[0] = value.
GT_FUNCTION(0x08BAA3A8u, func_08BAA3A8, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 old = word(game, a0);
    put(game, a0, a1);
    return (old ^ a1) != 0u ? 1u : 0u;
}

GT_FUNCTION(0x08BAA3BCu, func_08BAA3BC, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 member = word(game, a0 + 272u);
    if (member == 0u) return 0u;
    return func_08888578(game, member, a1);
}

GT_FUNCTION(0x08BAA3DCu, func_08BAA3DC, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 member = word(game, a0 + 276u);
    if (member == 0u) return 0u;
    return func_088882C0(game, member, a1);
}

GT_FUNCTION(0x08BAA3FCu, func_08BAA3FC, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 member = word(game, a0 + 276u);
    if (member == 0u) return 0u;
    return func_088870C0(game, member, a1);
}

GT_FUNCTION(0x08BAA41Cu, func_08BAA41C, Word, (Game &game, u32 a0)) {
    const u32 member = word(game, a0 + 280u);
    if (member == 0u) return 0u;
    return func_088F9538(game, member);
}

GT_FUNCTION(0x08BAA43Cu, func_08BAA43C, Word, (Game &)) {
    return 0u;
}

// func_08BAA444(this, a, b, p*) -> this: this[0] = a, this[1] = b, this[2] = p[0], this[3] = p[1].
GT_FUNCTION(0x08BAA444u, func_08BAA444, Void, (Game &game, u32 self, u32 a1, u32 a2, u32 a3)) {
    const u32 third = word(game, a3);
    const u32 fourth = word(game, a3 + 4u);
    put(game, self, a1);
    put(game, self + 4u, a2);
    put(game, self + 12u, fourth);
    put(game, self + 8u, third);
}

GT_FUNCTION(0x08BAA504u, func_08BAA504, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CC1B60u);
    return 0x08CC1B60u;
}

GT_FUNCTION(0x08BAA514u, func_08BAA514, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC1B60u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BAA524u, func_08BAA524, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CC1B30u);
    return 0x08CC1B30u;
}

GT_FUNCTION(0x08BAA534u, func_08BAA534, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC1B30u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BAA544u, func_08BAA544, Void, (Game &game, u32, u32 object)) {
    if (object == 0u) return;
    const u32 handler = word(game, word(game, object) + 4u);
    call_address(game, handler, {object});
}

GT_FUNCTION(0x08BAA564u, func_08BAA564, Void, (Game &game, u32, u32 a1)) {
    func_08B64654(game, a1);
}

// func_08BAA56C(begin, end, pair): for_each over the circular list that starts at *begin and ends at *end (the next element of e is *(e + 4)), calling the pointer to member function
// {pair[0], pair[1]} (adjust bit 0: virtual, pair[0] an offset into the vtable) on e + (adjust >> 1) with no further argument. v0 = pair[0], v1 = pair[1].
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): the plain (non-virtual) form of the pointer to member (adjust bit 0 clear), and an element 0 (`movz`: the next pointer is read from address 0). The compared cases walk non-empty lists with the virtual form.
GT_FUNCTION(0x08BAA56Cu, func_08BAA56C, Word, (Game &game, u32 begin, u32 end_pointer, u32 pair)) {
    Frame frame(game, 0x40u);
    u32 element = word(game, begin);
    const u32 end = word(game, end_pointer);
    const u32 function_word = word(game, pair), adjust = word(game, pair + 4u);
    low_word_before(game, element);
    if (element != end) {
        for (;;) {
            const u32 receiver = element + static_cast<u32>((static_cast<s32>(adjust) >> 1));
            const u32 function = (adjust & 1u) != 0u ? word(game, word(game, receiver) + function_word) : function_word;
            call_address(game, function, {receiver});
            const u32 next = word(game, element == 0u ? 0u : element + 4u);
            if (next == end) break;
            element = next;
        }
    }
    return function_word;
}

// 0x08BAA61C
GT_FUNCTION(0x08BAA61Cu, func_08BAA61C, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    if (s8_at(game, 0x08D75E70u) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D75E70u)) != 0u) {
        put(game, 0x08D75E80u, 0x08CC1B18u);
        func_08B64494(game, 0x08D75E70u);
    }
    return 0x08D75E80u;
}

// 0x08BAA694
GT_FUNCTION(0x08BAA694u, func_08BAA694, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    if (s8_at(game, 0x08D75E78u) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D75E78u)) != 0u) {
        put(game, 0x08D75E84u, 0x08CC1B48u);
        func_08B64494(game, 0x08D75E78u);
    }
    return 0x08D75E84u;
}

// func_08BAA778(out, begin, end, functor): for_each over the circular list that starts at *begin and ends at *end (the next element of e is *(e + 4)); each element e runs the
// pointer-to-member function {functor[2], functor[3]} (adjust bit 0: virtual, so functor[2] is an offset into the vtable) on e + (adjust >> 1) with (functor[0], functor[1]); the functor's four
// words are then copied to out. v0 = out.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): the plain (non-virtual) form of the pointer to member (adjust bit 0 clear: v1 stays the function word), and an element 0 (`movz`: the next pointer is read from address 0). The compared cases walk non-empty lists with the virtual form.
GT_FUNCTION(0x08BAA778u, func_08BAA778, Word, (Game &game, u32 out, u32 begin, u32 end_pointer, u32 functor)) {
    Frame frame(game, 0x30u);
    u32 element = word(game, begin);
    const u32 end = word(game, end_pointer);
    const u32 adjust = word(game, functor + 0xCu), second = word(game, functor + 4u), first = word(game, functor), function_word = word(game, functor + 8u);
    low_word_before(game, element);
    if (element != end) {
        for (;;) {
            const u32 receiver = element + static_cast<u32>((static_cast<s32>(adjust) >> 1));
            const u32 function = (adjust & 1u) != 0u ? word(game, word(game, receiver) + function_word) : function_word;
            call_address(game, function, {receiver, first, second});
            const u32 next = word(game, element == 0u ? 0u : element + 4u);
            if (next == end) break;
            element = next;
        }
    }
    put(game, out + 4u, second);
    put(game, out, first);
    put(game, out + 8u, function_word);
    put(game, out + 0xCu, adjust);
    return out;
}

GT_FUNCTION(0x08BAAA28u, func_08BAAA28, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CC1B60u);
    return 0x08CC1B60u;
}

GT_FUNCTION(0x08BAAA38u, func_08BAAA38, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC1B60u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BAAA48u, func_08BAAA48, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CC1B30u);
    return 0x08CC1B30u;
}

GT_FUNCTION(0x08BAAA58u, func_08BAAA58, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC1B30u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BAAA68u, func_08BAAA68, Word, (Game &game, u32 self, u32 index)) {
    // Address of a 0xAC-byte item of the current group's vector, or 0.
    const u32 group = word(game, self + 0x108);
    const u32 record = self + (group << 4) + (group << 6) + 0x10;
    u32 item = 0;
    if (static_cast<s32>(group) >= 0 && record != 0 && static_cast<s32>(index) >= 0) {
        const u32 end = word(game, record + 0x44);
        const u32 begin = word(game, record + 0x40);
        const u32 count = static_cast<u32>(static_cast<s32>(end - begin) >> 2) * 0x2FA0BE83u;
        if (static_cast<s32>(index) < static_cast<s32>(count)) item = begin + index * 0xAC + 0xA4;
    }
    return item;
}

// ---- 0x08BAAAE0 ----
// (a0, a1, a2) = source begin / source end / destination: copies 0xAC-byte records (0xA4 payload bytes, 0x08CC3528 at
// +0xA4, the source's +0xA8 word at +0xA8) until the source reaches its end; a null destination only advances. The
// original's lwl/lwr half copies blocks, which is the same bytes as the word copy below. v0 = the final destination.
GT_FUNCTION(0x08BAAAE0u, func_08BAAAE0, Void, (Game &game, u32 source_begin, u32 source_end, u32 destination)) {
    u32 source = source_begin;
    if (source_begin != source_end) {
        do {
            if (destination != 0u) {
                for (u32 offset = 0u; offset <= 0xA0u; offset += 4u)
                    put(game, destination + offset, word(game, source + offset));
                const u32 carried = word(game, source + 0xA8u);
                put(game, destination + 0xA4u, 0x08CC3528u);
                put(game, destination + 0xA8u, carried);
            }
            source += 0xACu;
            destination += 0xACu;
        } while (source != source_end);
    }
}

// last word handled separately, then advances the cursor through 0x08BAAD78. Returns the original a1.
GT_FUNCTION(0x08BAAD9Cu, func_08BAAD9C, Void, (Game &game, u32 self, u32 destination, u32 source)) {
    Frame frame(game, 0x20u);
    // the distance in elements of 172 bytes; the product wraps, so it is made of unsigned numbers
    const u32 count = static_cast<u32>(static_cast<s32>(word(game, self + 4u) - source) >> 2) * 0x2FA0BE83u;
    const s32 records = static_cast<s32>(count);
    u32 to = destination;
    u32 from = source;
    for (s32 i = 0; i < records; ++i) {
        for (u32 k = 0u; k < 0xA0u; k += 4u) put(game, to + k, word(game, from + k));
        put(game, to + 0xA0u, word(game, from + 0xA0u));
        put(game, to + 0xA8u, word(game, from + 0xA8u));
        from += 0xACu;
        to += 0xACu;
    }
    func_08BAAD78(game, to, word(game, self + 4u));
    put(game, self + 4u, word(game, self + 4u) - ((source - destination) & ~3u));
}

// Copies a run of 0xAC-byte records: each record moves 0xA0 bytes in 0x10-byte pieces plus one trailing word,
// word by word when both pointers are word-aligned and byte by byte (the original's unaligned `swl`/`swr`
// pair) when they are not, and then gets the type word 0x08CC3528 at +0xA4 with the source's +0xA8 word.
// Answers the advanced destination pointer.
GT_FUNCTION(0x08BAAFC8u, func_08BAAFC8, Word, (Game &game, u32 source, u32 source_end, u32 destination)) {
    if (source == source_end) {
        return destination;
    }
    u32 cursor = source, output = destination;
    do {
        if (output != 0u) {
            const bool unaligned = ((cursor | output) & 0x3u) != 0u;
            // an unaligned 32-bit store is the original's `swl`/`swr` pair: four bytes, little-endian
            auto store_word = [&](u32 to, u32 value) {
                if (unaligned) {
                    for (unsigned byte = 0; byte < 4u; ++byte) put8(game, to + byte, value >> (byte * 8u));
                } else {
                    put(game, to, value);
                }
            };
            u32 from = cursor, to = output;
            for (;;) {
                const u32 first = word(game, from), second = word(game, from + 0x4u);
                const u32 third = word(game, from + 0x8u), fourth = word(game, from + 0xCu);
                store_word(to, first);
                store_word(to + 0x4u, second);
                store_word(to + 0x8u, third);
                store_word(to + 0xCu, fourth);
                from += 0x10u;
                to += 0x10u;
                if (from == cursor + 0xA0u) break;
            }
            store_word(to, word(game, from));
            put(game, output + 0xA4u, 0x08CC3528u);
            put(game, output + 0xA8u, word(game, cursor + 0xA8u));
        }
        cursor += 0xACu;
        output += 0xACu;
    } while (cursor != source_end);
    return output;
}

GT_FUNCTION(0x08BAB0A0u, func_08BAB0A0, Void, (Game &game, u32 self, u32 position, u32 count, u32 value)) {
    Frame frame(game, 0x100u);
    if (count == 0u) return;
    const u32 finish = word(game, self + 4u);
    const u32 capacity = word(game, self + 8u);
    if (((static_cast<u32>(static_cast<s32>(((capacity - finish))) >> 2) * 0x2FA0BE83u) < count)) {
        // No room after `finish`: rebuild the vector with room for max(existing, count) more elements.
        const u32 begin = word(game, self);
        const u32 existing = (static_cast<u32>(static_cast<s32>(((finish - begin))) >> 2) * 0x2FA0BE83u);
        put(game, frame.at(8u), existing);
        if (0x017D05F4u - existing < count) func_08B5ADDC(game, 0x08CA0758u);
        const u32 wanted = existing + (existing < count ? count : existing);
        u32 new_bytes = 0u;
        u32 new_begin = 0u;
        if (wanted < existing || wanted != 0u) {
            new_bytes = wanted < existing ? 0xFFFFFFF0u : wanted * 0xACu;
            new_begin = static_cast<u32>(gt_libc_malloc(game, new_bytes));
        }
        const u32 source = word(game, self);
        const u32 middle = func_08BAAFC8(game, source, position, new_begin);
        func_08BAAEF0(game, middle, count, value);
        // The third range's destination is the first copy's end plus the inserted run (s0 still holds the first result).
        const u32 third = func_08BAAFC8(game, position, finish, middle + count * 0xACu);
        func_08BAA4E0(game, word(game, self), word(game, self + 4u));
        const u32 end_value = new_begin + new_bytes;
        if (word(game, self) != 0u) gt_libc_free(game, word(game, self));
        put(game, self + 8u, end_value);
        put(game, self + 4u, third);
        put(game, self, new_begin);
        return;
    }
    // Room enough: the temporary element is a copy of `value` whose +0xA4 word is the empty static.
    const u32 temporary = frame.at(0xCu);
    for (u32 offset = 0u; offset != 0xA0u; offset += 0x10u) {
        for (u32 index = 0u; index != 4u; ++index)
            put(game, temporary + offset + 4u * index, word(game, value + offset + 4u * index));
    }
    put(game, temporary + 0xA0u, word(game, value + 0xA0u));
    const u32 tail_words = static_cast<u32>(static_cast<s32>((finish - position)) >> 2);  // s5, the tail in words
    const u32 after = (static_cast<u32>(static_cast<s32>(((finish - position))) >> 2) * 0x2FA0BE83u);
    put(game, frame.at(0xB0u), 0x08CC3528u);
    put(game, temporary + 0xA8u, word(game, value + 0xA8u));
    const u32 old_finish = finish;
    if (count >= after) {
        // The tail is shorter than the inserted run: fill past the end, then move the tail after it.
        func_08BAACA0(game, finish, count - after, temporary);
        const u32 middle = word(game, self + 4u) + (count - after) * 0xACu;
        put(game, self + 4u, middle);  // stored before the move (the `sw` in the jal's delay slot)
        func_08BAABC8(game, position, old_finish, middle);
        const u32 new_finish = word(game, self + 4u) + tail_words * 4u;
        put(game, self + 4u, new_finish);
        func_08BAA70C(game, position, old_finish, temporary);
    } else {
        // The tail covers the inserted run: move it forward first, then fill the gap.
        func_08BAAAE0(game, old_finish - count * 0xACu, old_finish, old_finish);
        const u32 split = old_finish - count * 0xACu;
        const u32 moved = (static_cast<u32>(static_cast<s32>(((split - position))) >> 2) * 0x2FA0BE83u);
        put(game, self + 4u, word(game, self + 4u) + count * 0xACu);
        // Backward copy of the elements before the split, one whole element per step.
        u32 source = split - 0xACu;
        u32 destination = old_finish - 0xACu;
        s32 remaining = static_cast<s32>(moved);
        while (remaining > 0) {  // `blez`: an end that is not a whole element can make this negative
            for (u32 offset = 0u; offset != 0xA0u; offset += 0x10u) {
                for (u32 index = 0u; index != 4u; ++index)
                    put(game, destination + offset + 4u * index, word(game, source + offset + 4u * index));
            }
            put(game, destination + 0xA0u, word(game, source + 0xA0u));
            put(game, destination + 0xA8u, word(game, source + 0xA8u));
            source -= 0xACu;
            destination -= 0xACu;
            --remaining;
        }
        func_08BAA70C(game, position, position + count * 0xACu, temporary);
    }
    put(game, frame.at(0xB0u), 0x08CC1AA8u);
}

// 0x08BAB554 (a0 = object): the destructor. Vtable 0x08CC1A10 at +0; the three 0x50-byte records from +0x10
// (ignored when the object is at 0xFFFFFFF0) run func_08BAA4E0(word(+0x40), word(+0x44), sp) and release their
// +0x40 through func_08B35254; the member at +0xC gets its virtual 0 (a1 = the word at +8) and both slots are
// cleared; the vtable 0x08CBF368 goes to +0 and the tail call func_08B64654(a0) ends it.
GT_FUNCTION(0x08BAB554u, func_08BAB554, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    put(game, self, 0x08CC1A10u);
    const u32 first = self + 0x10u;
    const u32 slot = self + 8u;
    if (first != 0u && first != self + 0x100u) {
        u32 record = self + 0x100u;
        u32 counter = 3u;
        for (;;) {
            record -= 0x50u;
            func_08BAA4E0(game, word(game, record + 0x40u), word(game, record + 0x44u));
            const u32 member = word(game, record + 0x40u);
            if (member != 0u) gt_libc_free(game, member);
            if (--counter == 0u) break;
        }
    }
    const u32 member = word(game, slot + 4u);
    if (member != 0u) {
        call_pointer(game, word(game, word(game, member)), {member, word(game, self + 8u)});
        put(game, slot + 4u, 0u);
        put(game, self + 8u, 0u);
    }
    put(game, self, 0x08CBF368u);
    // A plain jal, not a tail jump: the epilogue follows it, so the callee runs with the frame still allocated.
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BAB624u, func_08BAB624, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CC1C48u);
    return 0x08CC1C48u;
}

GT_FUNCTION(0x08BAB634u, func_08BAB634, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC1C48u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BAB644u, func_08BAB644, Void, (Game &)) {
}

GT_FUNCTION(0x08BAB64Cu, func_08BAB64C, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08BAB654u, func_08BAB654, Void, (Game &)) {
}

GT_FUNCTION(0x08BAB65Cu, func_08BAB65C, Void, (Game &)) {
}

GT_FUNCTION(0x08BAB664u, func_08BAB664, Void, (Game &)) {
}

GT_FUNCTION(0x08BAB66Cu, func_08BAB66C, Void, (Game &)) {
}

GT_FUNCTION(0x08BAB674u, func_08BAB674, Void, (Game &)) {
}

GT_FUNCTION(0x08BAB67Cu, func_08BAB67C, Void, (Game &)) {
}

GT_FUNCTION(0x08BAB684u, func_08BAB684, Void, (Game &)) {
}

GT_FUNCTION(0x08BAB68Cu, func_08BAB68C, Void, (Game &)) {
}

GT_FUNCTION(0x08BAB694u, func_08BAB694, Void, (Game &)) {
}

GT_FUNCTION(0x08BAB69Cu, func_08BAB69C, Void, (Game &)) {
}

GT_FUNCTION(0x08BAB6A4u, func_08BAB6A4, Void, (Game &)) {
}

GT_FUNCTION(0x08BAB6ACu, func_08BAB6AC, Void, (Game &)) {
}

GT_FUNCTION(0x08BAB6B4u, func_08BAB6B4, Void, (Game &)) {
}

GT_FUNCTION(0x08BAB6BCu, func_08BAB6BC, Void, (Game &)) {
}

GT_FUNCTION(0x08BAB6C4u, func_08BAB6C4, Void, (Game &)) {
}

GT_FUNCTION(0x08BAB6CCu, func_08BAB6CC, Void, (Game &)) {
}

GT_FUNCTION(0x08BAB6D4u, func_08BAB6D4, Void, (Game &)) {
}

GT_FUNCTION(0x08BAB6DCu, func_08BAB6DC, Void, (Game &)) {
}

GT_FUNCTION(0x08BAB6E4u, func_08BAB6E4, Void, (Game &)) {
}

GT_FUNCTION(0x08BAB6ECu, func_08BAB6EC, Void, (Game &)) {
}

GT_FUNCTION(0x08BAB6F4u, func_08BAB6F4, Void, (Game &)) {
}

GT_FUNCTION(0x08BAB6FCu, func_08BAB6FC, Void, (Game &)) {
}

GT_FUNCTION(0x08BAB704u, func_08BAB704, Void, (Game &)) {
}

GT_FUNCTION(0x08BAB70Cu, func_08BAB70C, Void, (Game &)) {
}

GT_FUNCTION(0x08BAB714u, func_08BAB714, Void, (Game &)) {
}

GT_FUNCTION(0x08BAB71Cu, func_08BAB71C, Void, (Game &)) {
}

GT_FUNCTION(0x08BAB724u, func_08BAB724, Void, (Game &)) {
}

GT_FUNCTION(0x08BAB72Cu, func_08BAB72C, Void, (Game &)) {
}

GT_FUNCTION(0x08BAB734u, func_08BAB734, Void, (Game &)) {
}

GT_FUNCTION(0x08BAB73Cu, func_08BAB73C, Void, (Game &)) {
}

GT_FUNCTION(0x08BAB744u, func_08BAB744, Void, (Game &)) {
}

GT_FUNCTION(0x08BAB74Cu, func_08BAB74C, Void, (Game &)) {
}

GT_FUNCTION(0x08BAB754u, func_08BAB754, Void, (Game &)) {
}

GT_FUNCTION(0x08BAB75Cu, func_08BAB75C, Void, (Game &)) {
}

GT_FUNCTION(0x08BAB764u, func_08BAB764, Void, (Game &)) {
}

GT_FUNCTION(0x08BAB76Cu, func_08BAB76C, Void, (Game &)) {
}

GT_FUNCTION(0x08BAB774u, func_08BAB774, Void, (Game &)) {
}

GT_FUNCTION(0x08BAB77Cu, func_08BAB77C, Void, (Game &)) {
}

GT_FUNCTION(0x08BAB784u, func_08BAB784, Void, (Game &)) {
}

GT_FUNCTION(0x08BAB78Cu, func_08BAB78C, Void, (Game &)) {
}

GT_FUNCTION(0x08BAB794u, func_08BAB794, Void, (Game &)) {
}

GT_FUNCTION(0x08BAB79Cu, func_08BAB79C, Void, (Game &)) {
}

GT_FUNCTION(0x08BAB7A4u, func_08BAB7A4, Void, (Game &)) {
}

GT_FUNCTION(0x08BAB7ACu, func_08BAB7AC, Void, (Game &)) {
}

GT_FUNCTION(0x08BAB7B4u, func_08BAB7B4, Void, (Game &)) {
}

GT_FUNCTION(0x08BAB7BCu, func_08BAB7BC, Void, (Game &)) {
}

GT_FUNCTION(0x08BAB7C4u, func_08BAB7C4, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CC1D30u);
    return 0x08CC1D30u;
}

GT_FUNCTION(0x08BAB7D4u, func_08BAB7D4, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC1D30u);
    func_08B64654(game, self);
}

// Deletes a1: its base and members, then the memory.
GT_FUNCTION(0x08BAB7E4u, func_08BAB7E4, Void, (Game &game, u32, u32 self)) {
    {
        Frame frame(game, 0x10u);
        if (self == 0u) return;
        func_0888EA68(game, self);
        func_08893CC0(game, self + 0x198u);
        func_08894028(game, self + 0x190u);
        func_088D5CF0(game, self + 0x188u);
    }
    func_08B64654(game, self);
}

// 0x08BAB840
GT_FUNCTION(0x08BAB840u, func_08BAB840, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    if (s8_at(game, 0x08D75E88u) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D75E88u)) != 0u) {
        put(game, 0x08D75E90u, 0x08CC1D18u);
        func_08B64494(game, 0x08D75E88u);
    }
    return 0x08D75E90u;
}

GT_FUNCTION(0x08BAB8B8u, func_08BAB8B8, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CC1D30u);
    return 0x08CC1D30u;
}

GT_FUNCTION(0x08BAB8C8u, func_08BAB8C8, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC1D30u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BAB8D8u, func_08BAB8D8, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CC1D60u);
    return 0x08CC1D60u;
}

GT_FUNCTION(0x08BAB8E8u, func_08BAB8E8, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC1D60u);
    func_08B64654(game, self);
}

// Deletes a1: clears it when in use, destroys its members, then the memory.
GT_FUNCTION(0x08BAB8F8u, func_08BAB8F8, Void, (Game &game, u32, u32 self)) {
    {
        Frame frame(game, 0x10u);
        if (self == 0u) return;
        const u32 used = word(game, self);
        if (used != 0u) func_08891650(game, self);
        func_08891014(game, self + 0x14u);
        func_0888F3E0(game);
    }
    func_08B64654(game, self);
}

// 0x08BAB954
GT_FUNCTION(0x08BAB954u, func_08BAB954, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    if (s8_at(game, 0x08D75E98u) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D75E98u)) != 0u) {
        put(game, 0x08D75EA0u, 0x08CC1D48u);
        func_08B64494(game, 0x08D75E98u);
    }
    return 0x08D75EA0u;
}

GT_FUNCTION(0x08BAB9CCu, func_08BAB9CC, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CC1D60u);
    return 0x08CC1D60u;
}

GT_FUNCTION(0x08BAB9DCu, func_08BAB9DC, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC1D60u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BAB9ECu, func_08BAB9EC, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CC1D90u);
    return 0x08CC1D90u;
}

GT_FUNCTION(0x08BAB9FCu, func_08BAB9FC, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC1D90u);
    func_08B64654(game, self);
}

// Deletes a non-null object: destroys the member at +4 and frees it.
GT_FUNCTION(0x08BABA0Cu, func_08BABA0C, Void, (Game &game, u32, u32 object)) {
    {
        Frame frame(game, 0x10u);
        if (object == 0u) return;
        func_08B28DC4(game, object + 0x4u);
    }
    func_08B64654(game, object);
}

// 0x08BABA50
GT_FUNCTION(0x08BABA50u, func_08BABA50, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    if (s8_at(game, 0x08D75EA8u) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D75EA8u)) != 0u) {
        put(game, 0x08D75EB0u, 0x08CC1D78u);
        func_08B64494(game, 0x08D75EA8u);
    }
    return 0x08D75EB0u;
}

GT_FUNCTION(0x08BABAC8u, func_08BABAC8, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CC1D90u);
    return 0x08CC1D90u;
}

GT_FUNCTION(0x08BABAD8u, func_08BABAD8, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC1D90u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BABAE8u, func_08BABAE8, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CC1DC0u);
    return 0x08CC1DC0u;
}

GT_FUNCTION(0x08BABAF8u, func_08BABAF8, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC1DC0u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BABB08u, func_08BABB08, Void, (Game &game, u32, u32 a1)) {
    func_08B64654(game, a1);
}

GT_FUNCTION(0x08BABB88u, func_08BABB88, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CC1DC0u);
    return 0x08CC1DC0u;
}

GT_FUNCTION(0x08BABB98u, func_08BABB98, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC1DC0u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BABBA8u, func_08BABBA8, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CC1DF0u);
    return 0x08CC1DF0u;
}

GT_FUNCTION(0x08BABBB8u, func_08BABBB8, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC1DF0u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BABBC8u, func_08BABBC8, Void, (Game &game, u32, u32 a1)) {
    func_08B64654(game, a1);
}

GT_FUNCTION(0x08BABC48u, func_08BABC48, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CC1DF0u);
    return 0x08CC1DF0u;
}

GT_FUNCTION(0x08BABC58u, func_08BABC58, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC1DF0u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BABC68u, func_08BABC68, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08BABC70u, func_08BABC70, Void, (Game &)) {
}

GT_FUNCTION(0x08BABC78u, func_08BABC78, Void, (Game &)) {
}

GT_FUNCTION(0x08BABC80u, func_08BABC80, Void, (Game &)) {
}

GT_FUNCTION(0x08BABC88u, func_08BABC88, Word, (Game &game, u32 self)) {
    return u8_at(game, self + 80u);
}

// func_08BABD2C(a0, p): the signed half at p += func_08894D88(a0, p).
GT_FUNCTION(0x08BABD2Cu, func_08BABD2C, Void, (Game &game, u32 a0, u32 p)) {
    const u32 before = static_cast<u32>(static_cast<s32>(static_cast<s16>(u16_at(game, p))));
    Frame frame(game, 0x10u);
    const u32 delta = func_08894D88(game, a0);
    put16(game, p, before + delta);
}

GT_FUNCTION(0x08BABD64u, func_08BABD64, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CC1F48u);
    return 0x08CC1F48u;
}

GT_FUNCTION(0x08BABD74u, func_08BABD74, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC1F48u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BABD84u, func_08BABD84, Void, (Game &game, u32, u32 a1)) {
    func_08B64654(game, a1);
}

GT_FUNCTION(0x08BABE04u, func_08BABE04, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CC1F48u);
    return 0x08CC1F48u;
}

GT_FUNCTION(0x08BABE14u, func_08BABE14, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC1F48u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BABE24u, func_08BABE24, Word, (Game &game, u32 self)) {
    return word(game, self + 252u);
}

GT_FUNCTION(0x08BABE2Cu, func_08BABE2C, Void, (Game &game, u32 self)) {
    put(game, self + 252u, 0u);
}

GT_FUNCTION(0x08BABE34u, func_08BABE34, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CC2008u);
    return 0x08CC2008u;
}

GT_FUNCTION(0x08BABE44u, func_08BABE44, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC2008u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BABE54u, func_08BABE54, Void, (Game &game, u32, u32 a1)) {
    func_08B64654(game, a1);
}

GT_FUNCTION(0x08BABED4u, func_08BABED4, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CC2008u);
    return 0x08CC2008u;
}

GT_FUNCTION(0x08BABEE4u, func_08BABEE4, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC2008u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BABEF4u, func_08BABEF4, Void, (Game &)) {
}

GT_FUNCTION(0x08BABF40u, func_08BABF40, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CC2020u);
    {
        Frame frame(game, 0x10u);
        func_088978B4(game, self + 32u);
    }
    put(game, self, 0x08CC3E60u);
    return 0x08CC3E60u;
}

GT_FUNCTION(0x08BABF80u, func_08BABF80, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CC20E8u);
    return 0x08CC20E8u;
}

GT_FUNCTION(0x08BABF90u, func_08BABF90, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC20E8u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BABFA0u, func_08BABFA0, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BABFA8u, func_08BABFA8, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BABFB0u, func_08BABFB0, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BABFB8u, func_08BABFB8, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BABFC0u, func_08BABFC0, Void, (Game &)) {
}

GT_FUNCTION(0x08BABFC8u, func_08BABFC8, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BABFD0u, func_08BABFD0, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BABFD8u, func_08BABFD8, Void, (Game &)) {
}

GT_FUNCTION(0x08BABFE0u, func_08BABFE0, Float, (Game &)) {
    return 0.0f;
}

GT_FUNCTION(0x08BABFE8u, func_08BABFE8, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BABFF0u, func_08BABFF0, Void, (Game &)) {
}

GT_FUNCTION(0x08BABFF8u, func_08BABFF8, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CC2158u);
    return 0x08CC2158u;
}

} // namespace gt::game
