// Structured rewrites of functions from 08AA6178 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AA6178 {

using namespace gt::game::structured;

// `self` (argument 0) and `slot` (argument 1): calls 0x08AA5E90(self, the offset word(slot) - 0xC) first, then tail-calls
// 0x08AA5D2C(self, word(slot), that offset), or returns 0 when the offset is zero.
void func_08AA6178(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 slot = argument(ctx, 1);
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08AA5E90u, {self, word(rt, word(rt, slot) - 0xCu)});
        const u32 object = word(rt, slot);
        const u32 offset = word(rt, object - 0xCu);
        give(ctx, offset);
        if (offset == 0u) return;
        tail_call(ctx, 0x08AA5D2Cu, {self, object, offset});
    }
}

// `self` (argument 0) and `out` (argument 1): 0x08AA623C(self) gives a 64-bit value that is stored at out and out + 4;
// returns self.
void func_08AA6298(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 out = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const GuestResult result = call_full(rt, ctx, 0x08AA623Cu, {self});
    put(rt, out, result.v0);
    put(rt, out + 4u, result.v1);
    give(ctx, self);
}

// Copies up to `count` bytes (t0) from the run that *out (argument 2) points to into the buffer word(word(self) + 0x14),
// capped by the room (argument 3 minus *out), through 0x08A951B8; backwards when argument 1's low byte is set. Then
// advances *out by the copied count and returns self (argument 0).
void func_08AA6CBC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const bool reverse = (argument(ctx, 1) & 0xFFu) != 0u;
    const u32 out = argument(ctx, 2);
    const u32 room = argument(ctx, 3) - word(rt, out);
    const u32 count = argument(ctx, 4) < room ? argument(ctx, 4) : room;
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x08A951B8u, {self, count});
    if (count != 0u) {
        const u32 destination = word(rt, word(rt, self) + 0x14u);
        const u32 source = word(rt, out);
        for (u32 i = 0u; i != count; ++i) {
            const u32 offset = reverse ? count - 1u - i : i;
            put8(rt, destination + offset, u8_at(rt, source + i));
        }
    }
    put(rt, out, word(rt, out) + count);
    give(ctx, self);
}

// When argument 0 is 1 and argument 1 is 0xFFFF, copies 17 words from the table 0x08CDF7D8..0x08CDF804 to 0x08CFF7D8 and
// returns 0x08CE0000; otherwise returns 1 or 0xFFFF, whichever test failed, without copying.
void func_08AA8E00(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    give(ctx, 1u);
    if (argument(ctx, 0) != 1u) return;
    give(ctx, 0xFFFFu);
    if (argument(ctx, 1) != 0xFFFFu) return;
    static constexpr u32 source[17] = {0x08CDF804u, 0x08CDF7FCu, 0x08CDF7F8u, 0x08CDF7F4u, 0x08CDF7F0u,
                                       0x08CDF7DCu, 0x08CDF7D4u, 0x08CDF7D0u, 0x08CDF7CCu, 0x08CDF7C8u,
                                       0x08CDF7C4u, 0x08CDF800u, 0x08CDF7ECu, 0x08CDF7E8u, 0x08CDF7E4u,
                                       0x08CDF7E0u, 0x08CDF7D8u};
    for (u32 i = 0u; i < 17u; ++i) put(rt, 0x08CFF7D8u + i * 4u, word(rt, source[i]));
    give(ctx, 0x08CE0000u);
}

// `self` (argument 0), float argument 0: takes the object at self + 4 (reporting a null one through 0x08A5BB7C with
// 0x08CB30B0) and tail-calls 0x08C31394(object, float).
void func_08AA9070(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const float value = float_argument(ctx, 0);
    u32 object;
    {
        GuestFrame frame(ctx, 0x20u);
        object = word(rt, self + 4u);
        // the float argument reaches the tail callee in f12 (f20 is restored to value before the jump)
        if (object == 0u) call_full(rt, ctx, 0x08A5BB7Cu, {0x08CB30B0u}, {value});
        tail_call(ctx, 0x08C31394u, {object});
    }
}

// Destructor of `self` (argument 0): stores the vtable 0x08CD5358, tears down the list at +0x38 through 0x08C2FBF8 with a
// stack output, frees its buffer (0x08A5BC54, element size 4) when set, then +0x20 (0x08C32A04), +8 (0x08C3295C),
// +4 (0x08A5B9EC) and the object itself (0x08B64654).
void func_08AA961C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 list = self + 0x38u;
    put(rt, self, 0x08CD5358u);
    call(rt, ctx, 0x08C2FBF8u, {word(rt, list), word(rt, list + 4u), frame.at(0u)});
    const u32 begin = word(rt, list);
    const u32 span = static_cast<u32>(signed_of(word(rt, list + 8u) - begin) >> 2) << 2;
    if (begin != 0u) call(rt, ctx, 0x08A5BC54u, {begin, span, 4u});
    const u32 part = self + 0x20u;
    call(rt, ctx, 0x08C32A04u, {part, word(rt, part + 8u)});
    call(rt, ctx, 0x08C3295Cu, {self + 8u, word(rt, self + 0x10u)});
    call(rt, ctx, 0x08A5B9ECu, {self + 4u});
    call(rt, ctx, 0x08B64654u, {self});
}

// `self` (argument 0): for every node of the list at self + 0x14 (sentinel self + 0xC) calls the virtual +4 of the
// object at node + 0x14 when set and advances with 0x08B5F100; resets both lists (+8 and +0x20) through 0x08C3295C /
// 0x08C32A04, then empties the vector at +0x38 through 0x08C2FBF8(sp) and frees its buffer (0x08A5BC54) when set.
void func_08AA97D4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    const u32 head = self + 8u;
    const u32 sentinel = self + 0xCu;
    u32 node = word(rt, self + 0x14u);
    if (node != sentinel) {
        do {
            const u32 object = word(rt, node + 0x14u);
            if (object != 0u) (void)call_pointer(rt, ctx, word(rt, word(rt, object) + 4u), {object});
            node = call(rt, ctx, 0x08B5F100u, {node});
        } while (node != sentinel);
    }
    call(rt, ctx, 0x08C3295Cu, {head, word(rt, self + 0x10u)});
    const u32 second = self + 0x20u;
    put(rt, self + 0x18u, sentinel);
    put(rt, self + 0x10u, 0u);
    put(rt, self + 0x1Cu, 0u);
    put(rt, self + 0x14u, sentinel);
    call(rt, ctx, 0x08C32A04u, {second, word(rt, second + 8u)});
    put(rt, second + 0x10u, self + 0x24u);
    put(rt, second + 0x14u, 0u);
    put(rt, second + 0xCu, self + 0x24u);
    put(rt, second + 8u, 0u);
    const u32 begin = word(rt, self + 0x38u);
    const u32 middle = word(rt, self + 0x3Cu);
    const u32 end = word(rt, self + 0x40u);
    put(rt, self + 0x38u, 0u);
    put(rt, self + 0x40u, 0u);
    put(rt, self + 0x3Cu, 0u);
    put(rt, frame.at(4u), begin);
    put(rt, frame.at(0xCu), end);
    put(rt, frame.at(8u), middle);
    call(rt, ctx, 0x08C2FBF8u, {begin, middle, frame.at(0u)});
    const u32 freed = word(rt, frame.at(4u));
    const u32 words = static_cast<u32>(signed_of(word(rt, frame.at(0xCu)) - freed) >> 2);
    give(ctx, words);
    if (freed != 0u) call(rt, ctx, 0x08A5BC54u, {freed, words << 2, 4u});
}

// `self` (argument 0) and `ref` (argument 1, a pointer to an object): with a null *ref tail-calls 0x08AAAB6C(self,
// word(0x08CDF804)). Otherwise gets r = (*ref)->vtable[0xEC](*ref), s3 = 0x08AA9AC8(self, r), calls *ref's vtable +0xEC
// again (reporting a null *ref through 0x08A5BB7C with 0x08CB30B8), hands that to 0x08AAAB6C(self, r2), and tail-calls
// s3->vtable[8](s3, self, ref).
void func_08AAACF4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 ref = argument(ctx, 1);
    u32 target, handler;
    {
        GuestFrame frame(ctx, 0x20u);
        const u32 first = word(rt, ref);
        if (first == 0u) {
            give(ctx, 0u);
            tail_call(ctx, 0x08AAAB6Cu, {self, word(rt, 0x08CDF804u)});
        }
        const u32 value = call_virtual(rt, ctx, first, 0xECu, {first});
        handler = call(rt, ctx, 0x08AA9AC8u, {self, value});
        const u32 second = word(rt, ref);
        give(ctx, 0x08CB30B8u);
        if (second == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB30B8u});
        const u32 again = call_virtual(rt, ctx, second, 0xECu, {second});
        (void)call(rt, ctx, 0x08AAAB6Cu, {self, again});
        const u32 table = word(rt, handler);
        give(ctx, table);
        target = word(rt, table + 8u);
    }
    tail_call(ctx, target, {handler, self, ref});
}

// `self` (argument 0), variadic (a3 is the alignment word, t2/t3 are the caller's last two words): 0x08B70F28 formats
// the float argument as a 64-bit value, 0x08B3767C writes "%s/%s/rtext.rt2" into a stack buffer with it, 0x08B35F60
// measures the text and 0x08BEED1C(self, text, length) applies it; returns self.
void func_08AAB9D8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 pad = argument(ctx, 3);
    const u32 tail_first = argument(ctx, 6);
    const u32 tail_second = argument(ctx, 7);
    GuestFrame frame(ctx, 0x30u);
    const GuestResult value = call_full(rt, ctx, 0x08B70F28u, {self});
    call(rt, ctx, 0x08B3767Cu, {frame.at(0u), 0x20u, 0x08CB31A8u, pad, value.v0, value.v1, tail_first, tail_second});
    const u32 measured = call(rt, ctx, 0x08B35F60u, {frame.at(0u)});
    call(rt, ctx, 0x08BEED1Cu, {self, frame.at(0u), measured});
    give(ctx, self);
}

// `self` (argument 0), argument 1 (unused), argument 2 (object): takes the object at +0x1C or, when null, the one at
// +0x18 (reporting a null one with 0x08CB32D4) and its +0xC word; 0x08A97A6C builds a value from its first byte != 0
// on the stack, 0x08A76ABC(self, value) stores it and 0x08A5B9EC drops the temporary; returns self.
void func_08AAC6BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 object = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    u32 source = word(rt, object + 0x1Cu);
    give(ctx, source);
    if (source == 0u) {
        const u32 fallback = word(rt, object + 0x18u);
        give(ctx, 0x08CB32D4u);
        if (fallback == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB32D4u});
        source = word(rt, fallback + 0xCu);
    }
    const s32 byte = s8_at(rt, source);
    call(rt, ctx, 0x08A97A6Cu, {frame.at(0u), byte != 0 ? 1u : 0u});
    call(rt, ctx, 0x08A76ABCu, {self, frame.at(0u)});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
    give(ctx, self);
}

// `self` (argument 0): 0x08AACE40(self, 0), 0x08B28DC4(self + 0x84) and 0x08C345A8(self + 0x68, word(self + 0x70));
// when self is not null and not self + 0x68, calls 0x08A69D68 on 26 words before self + 0x68, from the last backwards.
void func_08AAD510(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08AACE40u, {self, 0u});
    const u32 member = self + 0x68u;
    call(rt, ctx, 0x08B28DC4u, {self + 0x84u});
    call(rt, ctx, 0x08C345A8u, {member, word(rt, member + 8u)});
    if (self == 0u || self == member) return;
    u32 cursor = member;
    for (u32 remaining = 0x1Au; remaining != 0u; --remaining) {
        cursor -= 4u;
        call(rt, ctx, 0x08A69D68u, {cursor});
    }
}

} // namespace st_08AA6178
} // namespace gt::game

GT_DECOMP(0x08AA6178u, gt::game::st_08AA6178::func_08AA6178, gt::ReturnKind::Word);
GT_DECOMP(0x08AA6298u, gt::game::st_08AA6178::func_08AA6298, gt::ReturnKind::Word);
GT_DECOMP(0x08AA6CBCu, gt::game::st_08AA6178::func_08AA6CBC, gt::ReturnKind::Word);
GT_DECOMP(0x08AA8E00u, gt::game::st_08AA6178::func_08AA8E00, gt::ReturnKind::Word);
GT_DECOMP(0x08AA9070u, gt::game::st_08AA6178::func_08AA9070, gt::ReturnKind::Word);
GT_DECOMP(0x08AA961Cu, gt::game::st_08AA6178::func_08AA961C, gt::ReturnKind::Word);
GT_DECOMP(0x08AA97D4u, gt::game::st_08AA6178::func_08AA97D4, gt::ReturnKind::Word);
GT_DECOMP(0x08AAACF4u, gt::game::st_08AA6178::func_08AAACF4, gt::ReturnKind::Word);
GT_DECOMP(0x08AAB9D8u, gt::game::st_08AA6178::func_08AAB9D8, gt::ReturnKind::Word);
GT_DECOMP(0x08AAC6BCu, gt::game::st_08AA6178::func_08AAC6BC, gt::ReturnKind::Word);
GT_DECOMP(0x08AAD510u, gt::game::st_08AA6178::func_08AAD510, gt::ReturnKind::Word);
