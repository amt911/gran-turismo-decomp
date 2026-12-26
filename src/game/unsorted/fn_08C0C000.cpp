// Functions from 08C0C000 on, in address order.
#include "gt/functions/0896.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08C0C010u, func_08C0C010, Word, (Game &game)) {
    {
        Frame frame(game, 0x10u);
        if (s8_at(game, 0x08D76F10u) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D76F10u)) != 0u) {
            put(game, 0x08D76F1Cu + 16u, 0x08D76F1Cu + 4u);
            put(game, 0x08D76F1Cu + 20u, 0u);
            put(game, 0x08D76F1Cu + 4u, 0u);
            put(game, 0x08D76F1Cu + 8u, 0u);
            put(game, 0x08D76F1Cu + 12u, 0x08D76F1Cu + 4u);
            (void)func_08B64494(game, 0x08D76F10u);
            (void)func_08B77B1C(game, 0x089F6EE0u);
        }
    }
    return 0x08D76F1Cu;
}

GT_FUNCTION(0x08C0C090u, func_08C0C090, Word, (Game &game, u32 a0)) {
    return func_089F6EF0(game, a0 + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08C0C098u, func_08C0C098, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CBE980u);
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08C0C0A8u, func_08C0C0A8, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CBE980u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    func_08A5BC54(game, self);
}

// func_XXXXXXXX (call with pair): see call_with_pair.
GT_FUNCTION(0x08C0C1ECu, func_08C0C1EC, Word, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    Frame frame(game, 0x20u);
    const u32 t2 = word(game, a3 + 4u);
    const u32 t1 = word(game, a3);
    const u32 t3 = word(game, 0x08C8D9FCu + 4u);
    const u32 v0 = word(game, 0x08C8D9FCu);
    put(game, frame.at(0xCu), t2);
    put(game, frame.at(8u), t1);
    put(game, frame.at(0u), v0);
    put(game, frame.at(4u), t3);
    return func_08C0C0E4(game, a0, a1, frame.at(0u), a2, frame.at(8u));
}

GT_FUNCTION(0x08C0C238u, func_08C0C238, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CBE980u);
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08C0C248u, func_08C0C248, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CBE980u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    func_08A5BC54(game, self);
}

// func_08C0C284(this): vtable 0x08CCFC90, func_089F9B74(this + 48), func_089F9B74(this + 32), then func_089D6684(this) (tail call).
GT_FUNCTION(0x08C0C284u, func_08C0C284, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CCFC90u);
    {
        Frame frame(game, 0x10u);
        (void)func_089F9B74(game, self + 48u);
        (void)func_089F9B74(game, self + 32u);
    }
    return func_089D6684(game, self);
}

GT_FUNCTION(0x08C0C30Cu, func_08C0C30C, Word, (Game &game, u32 node)) {
    if (node != 0u) {
        put(game, node + 0xCu, word(game, 0x08D76F48u));
        put(game, 0x08D76F48u, node);
    }
    return word(game, 0x08D76F48u);
}

GT_FUNCTION(0x08C0C328u, func_08C0C328, Word, (Game &game, u32 a0, u32 a1, u32 a2)) {
    return func_089F78CC(game, a0 + 0xFFFFFFC8u, a1, a2);
}

GT_FUNCTION(0x08C0C330u, func_08C0C330, Void, (Game &game, u32 self, u32 a1, u32 pair)) {
    const u32 first = word(game, pair), second = word(game, pair + 4u);
    put(game, self, a1);
    put(game, self + 8u, second);
    put(game, self + 4u, first);
    put(game, self + 12u, 0u);
    func_08C0C30C(game, self);
}

GT_FUNCTION(0x08C0C34Cu, func_08C0C34C, Word, (Game &game, u32 node)) {
    if (node != 0u) {
        put(game, node + 0xCu, word(game, 0x08D76F4Cu));
        put(game, 0x08D76F4Cu, node);
    }
    return word(game, 0x08D76F4Cu);
}

GT_FUNCTION(0x08C0C368u, func_08C0C368, Word, (Game &game, u32 self, u32 a1, u32 pair)) {
    const u32 first = word(game, pair), second = word(game, pair + 4u);
    put(game, self, a1);
    put(game, self + 8u, second);
    put(game, self + 4u, first);
    put(game, self + 12u, 0u);
    return func_08C0C34C(game, self);
}

// ---- 0x08C0C384: 0x089FA280(&local, a1); 0x089FA8B4(this, &local); 0x089F9B74(&local); v0 = this. ----
GT_FUNCTION(0x08C0C384u, func_08C0C384, Void, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x20u);
    func_089FA280(game, frame.at(0u), a1);
    func_089FA8B4(game, self, frame.at(0u));
    func_089F9B74(game, frame.at(0u));
}

// 0x08C0C3C4 / 0x08C31850 / 0x08C319D8 / 0x08C32AD4 / 0x08C33F1C: one call on this, v0 = this.
GT_FUNCTION(0x08C0C3C4u, func_08C0C3C4, Void, (Game &game, u32 self, u32 a1)) {
    {
        Frame frame(game, 0x10u);
        func_089FA424(game, self, a1);
    }
}

GT_FUNCTION(0x08C0C3ECu, func_08C0C3EC, Word, (Game &)) {
    return 0x08C8DA5Cu;
}

GT_FUNCTION(0x08C0C3F8u, func_08C0C3F8, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C0C400u, func_08C0C400, Word, (Game &)) {
    return 0x08C8DA5Cu;
}

GT_FUNCTION(0x08C0C40Cu, func_08C0C40C, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C0C5F8u, func_08C0C5F8, DoubleWord, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    u32 first = word(game, a0);
    u32 second = word(game, a0 + 4u);
    if (first == 0x08B867ACu && second == 0u) {
        first = 0x08B867ACu;
        second = 0u;
    }
    return pair(first, second);
}

GT_FUNCTION(0x08C0C640u, func_08C0C640, Void, (Game &game, u32 a0)) {
    func_089F85E0(game, a0 + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08C0C648u, func_08C0C648, Word, (Game &game, u32 a0)) {
    return func_089F8674(game, a0 + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08C0C758u, func_08C0C758, Void, (Game &game, u32 a0, u32 a1, u32 source)) {
    Frame frame(game, 0x20u);
    const u32 arg_hi = word(game, source + 4u), arg_lo = word(game, source);
    const u32 static_hi = word(game, 0x08C8DAB0u + 4u), static_lo = word(game, 0x08C8DAB0u);
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    put(game, frame.at(0u), static_lo);
    put(game, frame.at(4u), static_hi);
    func_08C0C650(game, a0, a1, frame.at(0u), frame.at(8u));
}

GT_FUNCTION(0x08C0C7A0u, func_08C0C7A0, Word, (Game &game)) {
    {
        Frame frame(game, 0x10u);
        if (s8_at(game, 0x08D76F38u) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D76F38u)) != 0u) {
            put(game, 0x08D76F50u + 16u, 0x08D76F50u + 4u);
            put(game, 0x08D76F50u + 20u, 0u);
            put(game, 0x08D76F50u + 4u, 0u);
            put(game, 0x08D76F50u + 8u, 0u);
            put(game, 0x08D76F50u + 12u, 0x08D76F50u + 4u);
            (void)func_08B64494(game, 0x08D76F38u);
            (void)func_08B77B1C(game, 0x089F89C4u);
        }
    }
    return 0x08D76F50u;
}

GT_FUNCTION(0x08C0C820u, func_08C0C820, Word, (Game &game)) {
    {
        Frame frame(game, 0x10u);
        if (s8_at(game, 0x08D76F40u) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D76F40u)) != 0u) {
            put(game, 0x08D76F68u + 16u, 0x08D76F68u + 4u);
            put(game, 0x08D76F68u + 20u, 0u);
            put(game, 0x08D76F68u + 4u, 0u);
            put(game, 0x08D76F68u + 8u, 0u);
            put(game, 0x08D76F68u + 12u, 0x08D76F68u + 4u);
            (void)func_08B64494(game, 0x08D76F40u);
            (void)func_08B77B1C(game, 0x089F89D4u);
        }
    }
    return 0x08D76F68u;
}

GT_FUNCTION(0x08C0C8A0u, func_08C0C8A0, Word, (Game &game, u32 a0)) {
    return func_089F8A88(game, a0 + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08C0C8A8u, func_08C0C8A8, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CD4580u);
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C0C8B8u, func_08C0C8B8, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CD4580u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08C0C9FCu, func_08C0C9FC, Word, (Game &game, u32 a0, u32 a1, u32 source)) {
    Frame frame(game, 0x20u);
    const u32 arg_hi = word(game, source + 4u), arg_lo = word(game, source);
    const u32 static_hi = word(game, 0x08C8DAB8u + 4u), static_lo = word(game, 0x08C8DAB8u);
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    put(game, frame.at(0u), static_lo);
    put(game, frame.at(4u), static_hi);
    return func_08C0C8F4(game, a0, a1, frame.at(0u), frame.at(8u));
}

GT_FUNCTION(0x08C0CA44u, func_08C0CA44, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CD4580u);
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C0CA54u, func_08C0CA54, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CD4580u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08C0CB80u, func_08C0CB80, Void, (Game &game, u32 self)) {
    const u32 text = word(game, self + 4u);
    const u32 rep = text - 0xCu;
    Frame frame(game, 0x20u);
    put(game, self, 0x08CCD990u);
    if (rep == 0x08D74FD0u) return;
    if (static_cast<s32>(func_08B60804(game, text - 4u, 0xFFFFFFFFu)) > 0) return;
    func_08B8542C(game, rep);
}

// 0x08C0CBE4: stores the vtable 0x08CCD990, releases the shared string at +0x4, then calls 0x08B64654(self).
GT_FUNCTION(0x08C0CBE4u, func_08C0CBE4, Void, (Game &game, u32 a0)) {
    Frame frame(game, 0x20u);
    {
        const u32 self = a0;
        const u32 characters = word(game, self + 0x4u);
        const u32 header = characters - 0xCu;
        put(game, self, 0x08CCD990u);
        if (header != 0x08D74FD0u) {
            const s32 remaining = static_cast<s32>(func_08B60804(game, characters - 4u, 0xFFFFFFFFu));
            if (remaining <= 0) func_08B8542C(game, header);
        }
        func_08B64654(game, self);
    }
}

GT_FUNCTION(0x08C0CC58u, func_08C0CC58, Void, (Game &game, u32 self)) {
    const u32 text = word(game, self + 4u);
    const u32 rep = text - 0xCu;
    Frame frame(game, 0x20u);
    put(game, self, 0x08CCD990u);
    if (rep == 0x08D74FD0u) return;
    if (static_cast<s32>(func_08B60804(game, text - 4u, 0xFFFFFFFFu)) > 0) return;
    func_08B8542C(game, rep);
}

// 0x08C0CCBC: stores the vtable 0x08CCD990, releases the shared string at +0x4, then calls 0x08B64654(self).
GT_FUNCTION(0x08C0CCBCu, func_08C0CCBC, Void, (Game &game, u32 a0)) {
    Frame frame(game, 0x20u);
    {
        const u32 self = a0;
        const u32 characters = word(game, self + 0x4u);
        const u32 header = characters - 0xCu;
        put(game, self, 0x08CCD990u);
        if (header != 0x08D74FD0u) {
            const s32 remaining = static_cast<s32>(func_08B60804(game, characters - 4u, 0xFFFFFFFFu));
            if (remaining <= 0) func_08B8542C(game, header);
        }
        func_08B64654(game, self);
    }
}

GT_FUNCTION(0x08C0CD30u, func_08C0CD30, Void, (Game &game, u32 self)) {
    const u32 text = word(game, self + 4u);
    const u32 rep = text - 0xCu;
    Frame frame(game, 0x20u);
    put(game, self, 0x08CCD990u);
    if (rep == 0x08D74FD0u) return;
    if (static_cast<s32>(func_08B60804(game, text - 4u, 0xFFFFFFFFu)) > 0) return;
    func_08B8542C(game, rep);
}

// 0x08C0CD94: stores the vtable 0x08CCD990, releases the shared string at +0x4, then calls 0x08B64654(self).
GT_FUNCTION(0x08C0CD94u, func_08C0CD94, Void, (Game &game, u32 a0)) {
    Frame frame(game, 0x20u);
    {
        const u32 self = a0;
        const u32 characters = word(game, self + 0x4u);
        const u32 header = characters - 0xCu;
        put(game, self, 0x08CCD990u);
        if (header != 0x08D74FD0u) {
            const s32 remaining = static_cast<s32>(func_08B60804(game, characters - 4u, 0xFFFFFFFFu));
            if (remaining <= 0) func_08B8542C(game, header);
        }
        func_08B64654(game, self);
    }
}

// func_08C0CECC(self, other): the assignment of a vector {begin, end, capacity} of 0x40-byte elements, built like vector_assign (func_08BECF40) but with the element count = byte length >> 6 and copy_element_0x40 as the element copy: other == self does nothing. room < count: block = func_08A5BC20(count << 6, 4), func_08C0CE08(other.begin, other.end, block, sp) copies into it, func_08BE5B74(self.begin, self.end, sp + 3) destroys the old ones,
// a non-null old block is freed with func_08A5BC54(begin, ((capacity - begin) >> 6) << 6, 4) and self = {block, block + bytes, block + bytes}. Otherwise size = (end - begin) >> 6: size >= count copies `count` elements and destroys the rest with func_08BE5988(begin + count * 0x40, end, sp + 2); size < count copies `size` and func_08C0CE08(other.begin + (self length & ~63), other.end, self.end, sp + 1) constructs the remaining ones.
// self.end = self.begin + count * 0x40 in the last two cases. v0 = self.
// Branches the routes do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included): `if (other != self) {`; `if (old_block != 0u) (void)call_set(rt, ctx, 0x08A5BC54u, {old_block, units << 6, 4u});`; `if (!(size < count)) {`; `if (signed_of(count) > 0) {`; `for (u32 i = 0u; i != count; ++i, dest += 0x40u, other_begin += 0x40u) copy_element_0x40(r`; `(void)call_set(rt, ctx, 0x08BE5988u, {dest, signed_of(count) > 0 ? word(rt, self + 4u) : end, frame.`; `if (signed_of(size) > 0) {`; `for (u32 i = 0u; i != size; ++i, dest += 0x40u, other_begin += 0x40u) copy_element_0x40(rt`
GT_FUNCTION(0x08C0CECCu, func_08C0CECC, Word, (Game &game, u32 self, u32 other)) {
    Frame frame(game, 0x30u);
    if (other != self) {
        u32 other_end = word(game, other + 4u), other_begin = word(game, other);
        const u32 begin = word(game, self);
        u32 count = static_cast<u32>(signed_of(other_end - other_begin) >> 6);
        const u32 room = static_cast<u32>(signed_of(word(game, self + 8u) - begin) >> 6);
        u32 used;
        if (room < count) {
            const u32 bytes = count << 6;
            const u32 block = func_08A5BC20(game, bytes, 4u);
            func_08C0CE08(game, other_begin, other_end, block);
            func_08BE5B74(game, word(game, self), word(game, self + 4u), frame.at(3u));
            const u32 old_block = word(game, self);
            if (old_block != 0u) (void)func_08A5BC54(game, old_block);
            put(game, self + 8u, block + bytes);
            put(game, self, block);  // the delay slot of the j
            used = bytes;
        } else {
            const u32 end = word(game, self + 4u);
            const u32 size = static_cast<u32>(signed_of(end - begin) >> 6);
            if (!(size < count)) {
                u32 dest = begin;
                if (signed_of(count) > 0) {
                    for (u32 i = 0u; i != count; ++i, dest += 0x40u, other_begin += 0x40u) {
                                                                                                         const u32 w8 = word(game, other_begin + 8u), wc = word(game, other_begin + 0xCu), w10 = word(game, other_begin + 0x10u), w14 = word(game, other_begin + 0x14u), w18 = word(game, other_begin + 0x18u), w1c = word(game, other_begin + 0x1Cu), w4 = word(game, other_begin + 4u);
                                                                                                         put(game, dest + 8u, w8);
                                                                                                         put(game, dest + 0xCu, wc);
                                                                                                         put(game, dest + 0x10u, w10);
                                                                                                         put(game, dest + 0x14u, w14);
                                                                                                         put(game, dest + 0x18u, w18);
                                                                                                         put(game, dest + 0x1Cu, w1c);
                                                                                                         put(game, dest + 4u, w4);  // the delay slot of the first jal
                                                                                                         func_089FB570(game, dest + 0x20u, other_begin + 0x20u);
                                                                                                         func_089FB570(game, dest + 0x30u, other_begin + 0x30u);
                                                                                                     }
                }
                func_08BE5988(game, dest, signed_of(count) > 0 ? word(game, self + 4u) : end, frame.at(2u));
            } else {
                u32 dest = begin;
                if (signed_of(size) > 0) {
                    for (u32 i = 0u; i != size; ++i, dest += 0x40u, other_begin += 0x40u) {
                                                                                                        const u32 w8 = word(game, other_begin + 8u), wc = word(game, other_begin + 0xCu), w10 = word(game, other_begin + 0x10u), w14 = word(game, other_begin + 0x14u), w18 = word(game, other_begin + 0x18u), w1c = word(game, other_begin + 0x1Cu), w4 = word(game, other_begin + 4u);
                                                                                                        put(game, dest + 8u, w8);
                                                                                                        put(game, dest + 0xCu, wc);
                                                                                                        put(game, dest + 0x10u, w10);
                                                                                                        put(game, dest + 0x14u, w14);
                                                                                                        put(game, dest + 0x18u, w18);
                                                                                                        put(game, dest + 0x1Cu, w1c);
                                                                                                        put(game, dest + 4u, w4);  // the delay slot of the first jal
                                                                                                        func_089FB570(game, dest + 0x20u, other_begin + 0x20u);
                                                                                                        func_089FB570(game, dest + 0x30u, other_begin + 0x30u);
                                                                                                    }
                    other_begin = word(game, other);
                    other_end = word(game, other + 4u);
                }
                const u32 this_end = word(game, self + 4u);
                const u32 done_bytes = (this_end - word(game, self)) & ~63u;
                func_08C0CE08(game, other_begin + done_bytes, other_end, this_end);
            }
            used = count << 6;
        }
        put(game, self + 4u, word(game, self) + used);
    }
    return self;
}

// func_08C0D7F8(first, last, dest) -> dest after the copy: for each 32-byte element, func_0896418C(dest, element) and dest[+16] = element[+16] (a null dest skipped).
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): a null dest (skipped; the source and the destination still advance).
GT_FUNCTION(0x08C0D7F8u, func_08C0D7F8, Word, (Game &game, u32 source, u32 last, u32 destination)) {
    u32 answer = 0u;
    Frame frame(game, 0x20u);
    if (source != last) {
        do {
            const u32 current = source;
            source += 32u;
            if (destination != 0u) {
                (void)func_0896418C(game, destination, current);
                answer = word(game, current + 16u);
                put(game, destination + 16u, answer);
            }
            destination += 32u;
        } while (source != last);
    }
    return destination;
}

GT_FUNCTION(0x08C0D870u, func_08C0D870, Void, (Game &, u32 cursor, u32 last)) {
    while (cursor != last) cursor += 0x20u;
}

GT_FUNCTION(0x08C0DC90u, func_08C0DC90, Void, (Game &game, u32 a0, u32 a1)) {
    Frame frame(game, 0x20u);
    {
        u32 cursor = a0;
        const u32 last = a1;
        while (cursor != last) {
            func_08BE5888(game, word(game, cursor + 0u), word(game, cursor + 4u));
            const u32 member = word(game, cursor + 0u);
            cursor += 0xCu;
            if (member != 0u) gt_libc_free(game, member);
        }
    }
}

GT_FUNCTION(0x08C0DCF0u, func_08C0DCF0, Void, (Game &game, u32 a0, u32 a1)) {
    Frame frame(game, 0x20u);
    {
        u32 cursor = a0;
        const u32 last = a1;
        while (cursor != last) {
            func_08BE5888(game, word(game, cursor + 0u), word(game, cursor + 4u));
            const u32 member = word(game, cursor + 0u);
            cursor += 0xCu;
            if (member != 0u) gt_libc_free(game, member);
        }
    }
}

// Inserts `count` copies of the element range `elements` at `position` of a container of 12-byte elements
// {block at +0, end of the used part at +4, end of the block at +8}. A full block is replaced by a larger one;
// otherwise the range is copied to a temporary on the frame and the tail is shifted up to make room.
GT_FUNCTION(0x08C0E874u, func_08C0E874, Void, (Game &game, u32 container, u32 position, u32 count, u32 elements)) {
    constexpr u32 element_estimate = 0xAAAAAAABu;  // the compiler's multiply for a division by 12
    Frame frame(game, 0x60u);
    put(game, frame.at(0x20u), count);  // the original reads the count back from here after its calls
    if (count == 0u) return;
    const u32 room = static_cast<u32>(static_cast<s32>(word(game, container + 8u) - word(game, container + 4u)) >> 2) * element_estimate;
    if (room < count) {
        const u32 used = static_cast<u32>(static_cast<s32>(word(game, container + 4u) - word(game, container)) >> 2) * element_estimate;
        put(game, frame.at(0xCu), used);
        if (0x15555555u - used < count) func_08B5ADDC(game, 0x08CA8644u);
        const u32 grow = word(game, frame.at(used < count ? 0x20u : 0xCu));
        const u32 total = used + grow;
        const u32 bytes = total < used ? 0xFFFFFFFCu : total * 12u;
        const u32 block = func_08A5BC20(game, bytes, 4u);
        const u32 inserted = func_08C0E0F8(game, word(game, container), position, block);
        func_08C0E1AC(game, inserted, word(game, frame.at(0x20u)), elements);
        const u32 new_end = func_08C0E0F8(game, position, word(game, container + 4u), word(game, frame.at(0x20u)) * 12u + inserted);
        func_08C0DC90(game, word(game, container), word(game, container + 4u));
        const u32 old_block = word(game, container);
        if (old_block != 0u) {
            word(game, container + 8u);  // the size of the old block, which the release does not read
            func_08A5BC54(game, old_block);
        }
        put(game, container + 8u, block + bytes);
        put(game, container + 4u, new_end);
        put(game, container, block);
        return;
    }
    const u32 range_begin = word(game, elements);
    const u32 range_size = (word(game, elements + 4u) - range_begin) & ~0x1Fu;
    put(game, frame.at(0x10u), 0u);
    put(game, frame.at(0x14u), 0u);
    put(game, frame.at(0x18u), 0u);
    const u32 copy = static_cast<u32>(gt_libc_memalign(game, 0x10u, range_size));
    put(game, frame.at(0x18u), copy + range_size);
    put(game, frame.at(0x10u), copy);
    put(game, frame.at(0x14u), copy);
    const u32 copy_end = func_08C0D7F8(game, word(game, elements), word(game, elements + 4u), copy);
    put(game, frame.at(0x14u), copy_end);
    const u32 end = word(game, container + 4u);
    const u32 shifted = static_cast<u32>(static_cast<s32>(end - position) >> 2);
    const u32 after = shifted * element_estimate;
    const u32 wanted = word(game, frame.at(0x20u));
    if (wanted < after) {
        func_08C0E054(game, end - wanted * 12u, end, end);
        u32 added = word(game, frame.at(0x20u));
        const u32 moved = end - added * 12u;
        const u32 steps = static_cast<u32>(static_cast<s32>(moved - position) >> 2) * element_estimate;
        put(game, container + 4u, word(game, container + 4u) + added * 12u);
        if (static_cast<s32>(steps) > 0) {
            u32 source = end - 0xCu;
            u32 target = moved - 0xCu;
            for (u32 done = 0u;;) {
                if (source != target) func_08C0E654(game, source, target);
                if (++done == steps) break;
                source -= 0xCu;
                target -= 0xCu;
            }
            added = word(game, frame.at(0x20u));
        }
        func_08C0E814(game, position, position + added * 12u, frame.at(0x10u));
    } else {
        const u32 range = frame.at(0x10u);
        func_08C0E30C(game, end, wanted - after, range);
        const u32 filled = word(game, container + 4u) + (word(game, frame.at(0x20u)) - after) * 12u;
        put(game, container + 4u, filled);
        func_08C0E258(game, position, end, filled);
        put(game, container + 4u, word(game, container + 4u) + (shifted << 2));
        func_08C0E814(game, position, end, range);
    }
    const u32 copy_block = word(game, frame.at(0x10u));
    func_08BE5888(game, copy_block, word(game, frame.at(0x14u)));
    if (word(game, frame.at(0x10u)) != 0u) gt_libc_free(game, word(game, frame.at(0x10u)));
}

// 0x08C0EBC0 (a0 = container with its end pointer at +4, a1 = destination, a2 = source): copies the range
// [a2, word(a0+4)) in 12-byte elements, each through 0x08C0E654 when destination and source differ, appends through
// 0x08C0DCF0 and shrinks the container's size by the copied byte count with the low two bits cleared.
// v0 = a1, v1 = the new size.
GT_FUNCTION(0x08C0EBC0u, func_08C0EBC0, Void, (Game &game, u32 self, u32 destination, u32 source)) {
    Frame frame(game, 0x40u);
    const s32 count = static_cast<s32>(static_cast<u32>(static_cast<s32>((word(game, self + 4u) - source)) >> 2) * 0xAAAAAAABu);
    u32 out = destination;
    if (count > 0) {
        u32 from = source;
        for (s32 i = 0; i < count; ++i) {
            if (out != from) func_08C0E654(game, out, from);
            from += 0xCu;
            out += 0xCu;
        }
    }
    func_08C0DCF0(game, out, word(game, self + 4u));
    const u32 size = word(game, self + 4u);
    const u32 new_size = size - ((source - destination) & ~3u);
    put(game, self + 4u, new_size);
}

GT_FUNCTION(0x08C0EC9Cu, func_08C0EC9C, Word, (Game &game, u32 a0)) {
    return func_089FC76C(game, a0 + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08C0ECA4u, func_08C0ECA4, Void, (Game &game, u32 a0)) {
    func_089FC788(game, a0 + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08C0ECACu, func_08C0ECAC, Word, (Game &game, u32 node)) {
    if (node != 0u) {
        put(game, node + 0xCu, word(game, 0x08D76F88u));
        put(game, 0x08D76F88u, node);
    }
    return word(game, 0x08D76F88u);
}

GT_FUNCTION(0x08C0ECC8u, func_08C0ECC8, Word, (Game &game, u32 a0, u32 a1, u32 a2)) {
    return func_089FC908(game, a0 + 0xFFFFFFC8u, a1, a2);
}

GT_FUNCTION(0x08C0ECD0u, func_08C0ECD0, Word, (Game &game, u32 self, u32 a1, u32 pair)) {
    const u32 first = word(game, pair), second = word(game, pair + 4u);
    put(game, self, a1);
    put(game, self + 8u, second);
    put(game, self + 4u, first);
    put(game, self + 12u, 0u);
    return func_08C0ECAC(game, self);
}

GT_FUNCTION(0x08C0ECECu, func_08C0ECEC, Word, (Game &game, u32 a0)) {
    return func_089FCFB8(game, a0 + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08C0ECF4u, func_08C0ECF4, Void, (Game &game, u32 a0)) {
    func_089FD040(game, a0 + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08C0ECFCu, func_08C0ECFC, Word, (Game &game)) {
    {
        Frame frame(game, 0x10u);
        if (s8_at(game, 0x08D76F80u) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D76F80u)) != 0u) {
            put(game, 0x08D76F8Cu + 16u, 0x08D76F8Cu + 4u);
            put(game, 0x08D76F8Cu + 20u, 0u);
            put(game, 0x08D76F8Cu + 4u, 0u);
            put(game, 0x08D76F8Cu + 8u, 0u);
            put(game, 0x08D76F8Cu + 12u, 0x08D76F8Cu + 4u);
            (void)func_08B64494(game, 0x08D76F80u);
            (void)func_08B77B1C(game, 0x089FD3E4u);
        }
    }
    return 0x08D76F8Cu;
}

GT_FUNCTION(0x08C0ED7Cu, func_08C0ED7C, Word, (Game &game, u32 a0)) {
    return func_089FD3F4(game, a0 + 0xFFFFFFC8u);
}

// func_08C0ED84(list, pos, x): a 12-byte node (func_08A5BC20(12, 4)) whose holder at +8 is set by func_089FDAC8(node + 8, x) (skipped when
// node + 8 is 0), linked before `pos` (func_08B5C078(node, pos)); v0 = the node.
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): node + 8 == 0 (the holder set is skipped).
GT_FUNCTION(0x08C0ED84u, func_08C0ED84, Void, (Game &game, u32, u32 pos, u32 x)) {
    Frame frame(game, 0x10u);
    const u32 node = func_08A5BC20(game, 12u, 4u);
    if (node + 8u != 0u) (void)func_089FDAC8(game, node + 8u, x);
    (void)func_08B5C078(game, node, pos);
}

GT_FUNCTION(0x08C0EE44u, func_08C0EE44, Word, (Game &)) {
    return 0x08C8DB34u;
}

GT_FUNCTION(0x08C0EE50u, func_08C0EE50, Word, (Game &)) {
    return 20u;
}

GT_FUNCTION(0x08C0EE58u, func_08C0EE58, Word, (Game &game, u32 node)) {
    if (node != 0u) {
        put(game, node + 0xCu, word(game, 0x08D76FB0u));
        put(game, 0x08D76FB0u, node);
    }
    return word(game, 0x08D76FB0u);
}

GT_FUNCTION(0x08C0EE74u, func_08C0EE74, Word, (Game &game, u32 a0, u32 a1, u32 a2)) {
    return func_089FE4F8(game, a0 + 0xFFFFFFC8u, a1, a2);
}

GT_FUNCTION(0x08C0EE7Cu, func_08C0EE7C, Word, (Game &game, u32 self, u32 a1, u32 pair)) {
    const u32 first = word(game, pair), second = word(game, pair + 4u);
    put(game, self, a1);
    put(game, self + 8u, second);
    put(game, self + 4u, first);
    put(game, self + 12u, 0u);
    return func_08C0EE58(game, self);
}

GT_FUNCTION(0x08C0EE98u, func_08C0EE98, Word, (Game &game, u32 a0)) {
    return func_089FE9AC(game, a0 + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08C0EEA0u, func_08C0EEA0, Void, (Game &game, u32 a0)) {
    func_089FE9C8(game, a0 + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08C0EF28u, func_08C0EF28, Word, (Game &game, u32 a0)) {
    return func_089FEC18(game, a0 + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08C0EF30u, func_08C0EF30, Word, (Game &game, u32 self)) {
    return word(game, self + 148u);
}

GT_FUNCTION(0x08C0EF38u, func_08C0EF38, Void, (Game &game, u32 self, u32 value)) {
    put(game, self + 148u, value);
}

GT_FUNCTION(0x08C0EF40u, func_08C0EF40, Word, (Game &game, u32 node)) {
    if (node != 0u) {
        put(game, node + 0xCu, word(game, 0x08D76FD8u));
        put(game, 0x08D76FD8u, node);
    }
    return word(game, 0x08D76FD8u);
}

GT_FUNCTION(0x08C0EF5Cu, func_08C0EF5C, Word, (Game &game, u32 a0, u32 a1, u32 a2)) {
    return func_089FF214(game, a0 + 0xFFFFFFC8u, a1, a2);
}

GT_FUNCTION(0x08C0EF64u, func_08C0EF64, Word, (Game &game, u32 self, u32 a1, u32 pair)) {
    const u32 first = word(game, pair), second = word(game, pair + 4u);
    put(game, self, a1);
    put(game, self + 8u, second);
    put(game, self + 4u, first);
    put(game, self + 12u, 0u);
    return func_08C0EF40(game, self);
}

GT_FUNCTION(0x08C0EF80u, func_08C0EF80, Word, (Game &)) {
    return 0x08C8DB50u;
}

GT_FUNCTION(0x08C0EF8Cu, func_08C0EF8C, Word, (Game &)) {
    return 44u;
}

GT_FUNCTION(0x08C0F02Cu, func_08C0F02C, DoubleWord, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    u32 first = word(game, a0);
    u32 second = word(game, a0 + 4u);
    if (first == 0x08B867ACu && second == 0u) {
        first = 0x08B867ACu;
        second = 0u;
    }
    return pair(first, second);
}

GT_FUNCTION(0x08C0F074u, func_08C0F074, Word, (Game &game, u32 a0)) {
    return func_089FFDA0(game, a0 + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08C0F07Cu, func_08C0F07C, Void, (Game &game, u32 a0)) {
    func_089FFDE4(game, a0 + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08C0F084u, func_08C0F084, Word, (Game &game)) {
    {
        Frame frame(game, 0x10u);
        if (s8_at(game, 0x08D76FD0u) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D76FD0u)) != 0u) {
            put(game, 0x08D76FDCu + 16u, 0x08D76FDCu + 4u);
            put(game, 0x08D76FDCu + 20u, 0u);
            put(game, 0x08D76FDCu + 4u, 0u);
            put(game, 0x08D76FDCu + 8u, 0u);
            put(game, 0x08D76FDCu + 12u, 0x08D76FDCu + 4u);
            (void)func_08B64494(game, 0x08D76FD0u);
            (void)func_08B77B1C(game, 0x089FFF5Cu);
        }
    }
    return 0x08D76FDCu;
}

GT_FUNCTION(0x08C0F104u, func_08C0F104, Word, (Game &game, u32 a0)) {
    return func_089FFF6C(game, a0 + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08C0F498u, func_08C0F498, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CCE540u);
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08C0F4A8u, func_08C0F4A8, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CCE540u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08C0F4E4u, func_08C0F4E4, Void, (Game &game, u32 self)) {
    const u32 text = word(game, self + 4u);
    const u32 rep = text - 0xCu;
    Frame frame(game, 0x20u);
    put(game, self, 0x08CCD990u);
    if (rep == 0x08D74FD0u) return;
    if (static_cast<s32>(func_08B60804(game, text - 4u, 0xFFFFFFFFu)) > 0) return;
    func_08B8542C(game, rep);
}

// 0x08C0F548: stores the vtable 0x08CCD990, releases the shared string at +0x4, then calls 0x08B64654(self).
GT_FUNCTION(0x08C0F548u, func_08C0F548, Void, (Game &game, u32 a0)) {
    Frame frame(game, 0x20u);
    {
        const u32 self = a0;
        const u32 characters = word(game, self + 0x4u);
        const u32 header = characters - 0xCu;
        put(game, self, 0x08CCD990u);
        if (header != 0x08D74FD0u) {
            const s32 remaining = static_cast<s32>(func_08B60804(game, characters - 4u, 0xFFFFFFFFu));
            if (remaining <= 0) func_08B8542C(game, header);
        }
        func_08B64654(game, self);
    }
}

GT_FUNCTION(0x08C0F5BCu, func_08C0F5BC, Word, (Game &game, u32 node)) {
    if (node != 0u) {
        put(game, node + 0xCu, word(game, 0x08D77000u));
        put(game, 0x08D77000u, node);
    }
    return word(game, 0x08D77000u);
}

GT_FUNCTION(0x08C0F5D8u, func_08C0F5D8, Word, (Game &game, u32 a0, u32 a1, u32 a2)) {
    return func_08A0048C(game, a0 + 0xFFFFFFC8u, a1, a2);
}

GT_FUNCTION(0x08C0F5E0u, func_08C0F5E0, Word, (Game &game, u32 self, u32 a1, u32 pair)) {
    const u32 first = word(game, pair), second = word(game, pair + 4u);
    put(game, self, a1);
    put(game, self + 8u, second);
    put(game, self + 4u, first);
    put(game, self + 12u, 0u);
    return func_08C0F5BC(game, self);
}

GT_FUNCTION(0x08C0F5FCu, func_08C0F5FC, Word, (Game &)) {
    return 0x08C8DBA4u;
}

GT_FUNCTION(0x08C0F608u, func_08C0F608, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C0F610u, func_08C0F610, Word, (Game &)) {
    return 0x08C8DBA4u;
}

GT_FUNCTION(0x08C0F61Cu, func_08C0F61C, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C0F624u, func_08C0F624, Word, (Game &)) {
    return 0x08C8DBA4u;
}

GT_FUNCTION(0x08C0F630u, func_08C0F630, Word, (Game &)) {
    return 44u;
}

GT_FUNCTION(0x08C0F6D0u, func_08C0F6D0, DoubleWord, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    u32 first = word(game, a0);
    u32 second = word(game, a0 + 4u);
    if (first == 0x08B867ACu && second == 0u) {
        first = 0x08B867ACu;
        second = 0u;
    }
    return pair(first, second);
}

GT_FUNCTION(0x08C0FAA4u, func_08C0FAA4, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CCDBB8u);
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08C0FAB4u, func_08C0FAB4, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CCDBB8u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08C0FB70u, func_08C0FB70, Word, (Game &game, u32 a0)) {
    return func_08A027C8(game, a0 + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08C0FDA0u, func_08C0FDA0, Void, (Game &game, u32 a0)) {
    func_08A0284C(game, a0 + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08C0FDA8u, func_08C0FDA8, Word, (Game &game, u32 a0)) {
    return func_08A028F4(game, a0 + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08C0FDB0u, func_08C0FDB0, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CD4580u);
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C0FDC0u, func_08C0FDC0, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CD4580u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08C0FF04u, func_08C0FF04, Void, (Game &game, u32 a0, u32 a1, u32 source)) {
    Frame frame(game, 0x20u);
    const u32 arg_hi = word(game, source + 4u), arg_lo = word(game, source);
    const u32 static_hi = word(game, 0x08C8DC18u + 4u), static_lo = word(game, 0x08C8DC18u);
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    put(game, frame.at(0u), static_lo);
    put(game, frame.at(4u), static_hi);
    func_08C0FDFC(game, a0, a1, frame.at(0u), frame.at(8u));
}

GT_FUNCTION(0x08C0FF4Cu, func_08C0FF4C, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CD4580u);
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C0FF5Cu, func_08C0FF5C, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CD4580u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    func_08A5BC54(game, self);
}

} // namespace gt::game
