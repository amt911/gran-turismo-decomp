// Structured rewrites of functions from 08AA6178 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AA6178 {

using namespace gt::game::structured;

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

} // namespace st_08AA6178
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08AA6178;

// `self` (argument 0) and `slot` (argument 1): calls 0x08AA5E90(self, the offset word(slot) - 0xC) first, then tail-calls
// 0x08AA5D2C(self, word(slot), that offset), or returns 0 when the offset is zero.
GT_FUNCTION(0x08AA6178u, func_08AA6178, Word, (Game &game, u32 self, u32 slot)) {
    {
        Frame frame(game, 0x10u);
        func_08AA5E90(game, self, word(game, word(game, slot) - 0xCu));
        const u32 object = word(game, slot);
        const u32 offset = word(game, object - 0xCu);
        if (offset == 0u) return offset;
        frame.close();
        return func_08AA5D2C(game, self, object, offset);
    }
}

// `self` (argument 0) and `out` (argument 1): 0x08AA623C(self) gives a 64-bit value that is stored at out and out + 4;
// returns self.
GT_FUNCTION(0x08AA6298u, func_08AA6298, Word, (Game &game, u32 self, u32 out)) {
    Frame frame(game, 0x10u);
    const u64 result = func_08AA623C(game, self);
    put(game, out, static_cast<u32>(result));
    put(game, out + 4u, static_cast<u32>(result >> 32));
    return self;
}

// Copies up to `count` bytes (t0) from the run that *out (argument 2) points to into the buffer word(word(self) + 0x14),
// capped by the room (argument 3 minus *out), through 0x08A951B8; backwards when argument 1's low byte is set. Then
// advances *out by the copied count and returns self (argument 0).
GT_FUNCTION(0x08AA6CBCu, func_08AA6CBC, Void, (Game &game, u32 self, u32 a1, u32 out, u32 a3, u32 a4)) {
    const bool reverse = (a1 & 0xFFu) != 0u;
    const u32 room = a3 - word(game, out);
    const u32 count = a4 < room ? a4 : room;
    Frame frame(game, 0x20u);
    func_08A951B8(game, self, count);
    if (count != 0u) {
        const u32 destination = word(game, word(game, self) + 0x14u);
        const u32 source = word(game, out);
        for (u32 i = 0u; i != count; ++i) {
            const u32 offset = reverse ? count - 1u - i : i;
            put8(game, destination + offset, u8_at(game, source + i));
        }
    }
    put(game, out, word(game, out) + count);
}

// When argument 0 is 1 and argument 1 is 0xFFFF, copies 17 words from the table 0x08CDF7D8..0x08CDF804 to 0x08CFF7D8 and
// returns 0x08CE0000; otherwise returns 1 or 0xFFFF, whichever test failed, without copying.
GT_FUNCTION(0x08AA8E00u, func_08AA8E00, Word, (Game &game, u32 a0, u32 a1)) {
    Frame frame(game, 0x10u);
    if (a0 != 1u) return 1u;
    if (a1 != 0xFFFFu) return 0xFFFFu;
    static constexpr u32 source[17] = {0x08CDF804u, 0x08CDF7FCu, 0x08CDF7F8u, 0x08CDF7F4u, 0x08CDF7F0u,
                                       0x08CDF7DCu, 0x08CDF7D4u, 0x08CDF7D0u, 0x08CDF7CCu, 0x08CDF7C8u,
                                       0x08CDF7C4u, 0x08CDF800u, 0x08CDF7ECu, 0x08CDF7E8u, 0x08CDF7E4u,
                                       0x08CDF7E0u, 0x08CDF7D8u};
    for (u32 i = 0u; i < 17u; ++i) put(game, 0x08CFF7D8u + i * 4u, word(game, source[i]));
    return 0x08CE0000u;
}

// Destructor of `self` (argument 0): stores the vtable 0x08CD5358, tears down the list at +0x38 through 0x08C2FBF8 with a
// stack output, frees its buffer (0x08A5BC54, element size 4) when set, then +0x20 (0x08C32A04), +8 (0x08C3295C),
// +4 (0x08A5B9EC) and the object itself (0x08B64654).
GT_FUNCTION(0x08AA961Cu, func_08AA961C, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    const u32 list = self + 0x38u;
    put(game, self, 0x08CD5358u);
    func_08C2FBF8(game, word(game, list), word(game, list + 4u));
    const u32 begin = word(game, list);
    if (begin != 0u) func_08A5BC54(game, begin);
    const u32 part = self + 0x20u;
    func_08C32A04(game, part, word(game, part + 8u));
    func_08C3295C(game, self + 8u, word(game, self + 0x10u));
    gt_core_holder_destroy(game, self + 4u);
    func_08B64654(game, self);
}

// `self` (argument 0): for every node of the list at self + 0x14 (sentinel self + 0xC) calls the virtual +4 of the
// object at node + 0x14 when set and advances with 0x08B5F100; resets both lists (+8 and +0x20) through 0x08C3295C /
// 0x08C32A04, then empties the vector at +0x38 through 0x08C2FBF8(sp) and frees its buffer (0x08A5BC54) when set.
GT_FUNCTION(0x08AA97D4u, func_08AA97D4, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x30u);
    const u32 head = self + 8u;
    const u32 sentinel = self + 0xCu;
    u32 node = word(game, self + 0x14u);
    if (node != sentinel) {
        do {
            const u32 object = word(game, node + 0x14u);
            if (object != 0u) (void)call_pointer(game, word(game, word(game, object) + 4u), {object});
            node = func_08B5F100(game, node);
        } while (node != sentinel);
    }
    func_08C3295C(game, head, word(game, self + 0x10u));
    const u32 second = self + 0x20u;
    put(game, self + 0x18u, sentinel);
    put(game, self + 0x10u, 0u);
    put(game, self + 0x1Cu, 0u);
    put(game, self + 0x14u, sentinel);
    func_08C32A04(game, second, word(game, second + 8u));
    put(game, second + 0x10u, self + 0x24u);
    put(game, second + 0x14u, 0u);
    put(game, second + 0xCu, self + 0x24u);
    put(game, second + 8u, 0u);
    const u32 begin = word(game, self + 0x38u);
    const u32 middle = word(game, self + 0x3Cu);
    const u32 end = word(game, self + 0x40u);
    put(game, self + 0x38u, 0u);
    put(game, self + 0x40u, 0u);
    put(game, self + 0x3Cu, 0u);
    put(game, frame.at(4u), begin);
    put(game, frame.at(0xCu), end);
    put(game, frame.at(8u), middle);
    func_08C2FBF8(game, begin, middle);
    const u32 freed = word(game, frame.at(4u));
    if (freed != 0u) func_08A5BC54(game, freed);
}

// `self` (argument 0), argument 1 (unused), argument 2 (object): takes the object at +0x1C or, when null, the one at
// +0x18 (reporting a null one with 0x08CB32D4) and its +0xC word; 0x08A97A6C builds a value from its first byte != 0
// on the stack, 0x08A76ABC(self, value) stores it and 0x08A5B9EC drops the temporary; returns self.
GT_FUNCTION(0x08AAC6BCu, func_08AAC6BC, Word, (Game &game, u32 self, u32, u32 object)) {
    Frame frame(game, 0x20u);
    u32 source = word(game, object + 0x1Cu);
    if (source == 0u) {
        const u32 fallback = word(game, object + 0x18u);
        if (fallback == 0u) gt_core_null_object_check(game);
        source = word(game, fallback + 0xCu);
    }
    const s32 byte = s8_at(game, source);
    adhoc_new_bool_object(game, frame.at(0u), byte != 0 ? 1u : 0u);
    func_08A76ABC(game, self, frame.at(0u));
    gt_core_holder_destroy(game, frame.at(0u));
    return self;
}

// `self` (argument 0): 0x08AACE40(self, 0), 0x08B28DC4(self + 0x84) and 0x08C345A8(self + 0x68, word(self + 0x70));
// when self is not null and not self + 0x68, calls 0x08A69D68 on 26 words before self + 0x68, from the last backwards.
GT_FUNCTION(0x08AAD510u, func_08AAD510, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_08AACE40(game, self, 0u);
    const u32 member = self + 0x68u;
    func_08B28DC4(game, self + 0x84u);
    func_08C345A8(game, member, word(game, member + 8u));
    if (self == 0u || self == member) return;
    u32 cursor = member;
    for (u32 remaining = 0x1Au; remaining != 0u; --remaining) {
        cursor -= 4u;
        func_08A69D68(game, cursor);
    }
}

} // namespace gt::game

GT_DECOMP(0x08AA9070u, gt::game::st_08AA6178::func_08AA9070, gt::ReturnKind::Word);
GT_DECOMP(0x08AAB9D8u, gt::game::st_08AA6178::func_08AAB9D8, gt::ReturnKind::Word);
