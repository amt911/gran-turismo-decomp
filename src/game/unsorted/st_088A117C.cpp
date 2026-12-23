// Structured rewrites of functions from 088A117C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088A117C {

using namespace gt::game::structured;

// Under the lock at this + 4, calls 0x088A1004 on each 0x7C-byte record of the table at *(this + 0x3C) (count at this + 0x38),
// then unlocks; v0 is the unlock's answer.
void func_088A117C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 lock = self + 4u;
    {
        GuestFrame frame(ctx, 0x20u);
        call(rt, ctx, guest::heap_lock, {lock});
        if (s32_at(rt, self + 0x38u) > 0) {
            const u32 table = word(rt, self + 0x3Cu);
            for (s32 index = 0; index < s32_at(rt, self + 0x38u); ++index)
                call(rt, ctx, 0x088A1004u, {table + static_cast<u32>(index) * 0x7Cu});
        }
    }
    tail_call(ctx, guest::heap_unlock, {lock});
}

// Destructor of this: sets its vtable, frees the block at +0xC, calls vtable slot 4 of the object at +8, destroys the array
// at +4 from its last 0x7C-byte element to its first and frees its header, then tail-calls 0x08B64654(this).
void func_088A11F8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CC27E8u);
        const u32 block = word(rt, self + 0xCu);
        if (block != 0u) call(rt, ctx, 0x08B61FC0u, {block});
        const u32 object = word(rt, self + 8u);
        if (object != 0u) call_virtual(rt, ctx, object, 4u, {object});
        const u32 array = word(rt, self + 4u);
        if (array != 0u) {
            const u32 count = word(rt, array - 4u);
            const u32 end = array + count * 0x7Cu;
            u32 element = end;
            if (array != end) {
                for (u32 cursor = end - 0x7Cu; ; cursor -= 0x7Cu) {
                    element = cursor;
                    call_virtual(rt, ctx, element, 0u, {element});
                    if (word(rt, self + 4u) == element) break;
                }
            }
            call(rt, ctx, 0x08B61FC0u, {element - 4u});
        }
        put(rt, self, 0x08CC2990u);
    }
    tail_call(ctx, 0x08B64654u, {self});
}

// Calls the hook at self + 0x34 (if set) with (second, third, *(self + 0x38)); v0 is self either way.
void func_088A1538(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 second = argument(ctx, 1);
    const u32 third = argument(ctx, 2);
    const u32 hook = word(rt, self + 0x34u);
    if (hook == 0u) {
        give(ctx, self);
        return;
    }
    tail_call(ctx, hook, {second, third, word(rt, self + 0x38u)});
    give(ctx, self);
}

// Under the lock at *(this + 4) + 4, clears the two 0x34-byte arrays at this + 0x10 and this + 0x44 and the byte at +0x78,
// copies the 13 words at +0x10 to the buffer at *(this + 8) when there is one, then unlocks.
void func_088A2274(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, guest::heap_lock, {word(rt, self + 4u) + 4u});
        const u32 destination = word(rt, self + 8u);
        for (u32 offset = 0u; offset < 0x34u; offset += 4u) {
            put(rt, self + 0x10u + offset, 0u);
            put(rt, self + 0x44u + offset, 0u);
        }
        put8(rt, self + 0x78u, 0u);
        if (destination != 0u) {
            for (u32 offset = 0u; offset < 0x34u; offset += 4u)
                put(rt, destination + offset, word(rt, self + 0x10u + offset));
        }
    }
    tail_call(ctx, guest::heap_unlock, {word(rt, self + 4u) + 4u});
}

// Tells the object 0x088A2364 of `first` and `second`, then, for each that is not -1, stores the other's low byte in the
// byte table at *(this + 0xC).
void func_088A24D0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x088A2364u, {self, first});
    call(rt, ctx, 0x088A2364u, {self, second});
    if (first != 0xFFFFFFFFu) put8(rt, word(rt, self + 0xCu) + first, second);
    if (second != 0xFFFFFFFFu) put8(rt, word(rt, self + 0xCu) + second, first);
}

// Draws the list item `index` of this with a state chosen from `forced` (low byte of a2) and the object `object`, calls
// 0x088A24D0 with `first` when this + 0x18 is set, then tail-calls 0x088A258C with `first` and `second` when set.
void func_088A25A8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    const u32 forced = argument(ctx, 2) & 0xFFu;
    const u32 object = argument(ctx, 3);
    const u32 first = argument(ctx, 4);
    const u32 second = argument(ctx, 5);
    {
        GuestFrame frame(ctx, 0x20u);
        u32 state = 0u;
        u32 extra = 0u;
        if (forced != 0u) {
            state = 4u;
            if (object != 0u) extra = call(rt, ctx, 0x088970D4u, {object + 0x20u});
        } else if (object != 0u) {
            if (call_virtual(rt, ctx, object, 0x60u, {object}) != 0u) state = 2u;
            extra = call(rt, ctx, 0x088970D4u, {object + 0x20u});
        }
        const u32 kind = static_cast<u32>(s16_at(rt, word(rt, self + 0x10u) + index * 2u));
        const u32 record = word(rt, self + 0x4Cu) + kind * 0x7B0u;
        call(rt, ctx, 0x0894D9D0u, {word(rt, self + 0x54u), index, state, extra, record});
        if (u8_at(rt, self + 0x18u) == 0u) return;
        call(rt, ctx, 0x088A24D0u, {word(rt, self + 0x3Cu), index, first});
        if (second == 0u) return;
    }
    tail_call(ctx, 0x088A258Cu, {word(rt, self + 0x3Cu), first, second});
}

// Resets the body at this + 0x270 (0x088AB024) and configures it with a, b, c, d (0x088AAC74, 0x088AAAE8, 0x088AAE08);
// returns 1.
void func_088A37B0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    const u32 third = argument(ctx, 3);
    const u32 fourth = argument(ctx, 4);
    const u32 body = self + 0x270u;
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x088AB024u, {body, first, second, third, fourth});
    call(rt, ctx, 0x088AAC74u, {body, second, third});
    call(rt, ctx, 0x088AAAE8u, {body, fourth});
    call(rt, ctx, 0x088AAE08u, {body, first, self + 8u});
    give(ctx, 1u);
}

// With a child at this + 0x18, tail-calls 0x0893AD80(child); without one, writes zero to the word and four floats given.
void func_088A3D88(Runtime &rt, AllegrexContext &ctx) {
    const u32 child = word(rt, argument(ctx, 0) + 0x18u);
    if (child != 0u) {
        tail_call(ctx, 0x0893AD80u, {child});
        give(ctx, child);
        return;
    }
    give_float(ctx, 0.0f);
    put(rt, argument(ctx, 1), 0u);
    put_float(rt, argument(ctx, 2), 0.0f);
    put_float(rt, argument(ctx, 3), 0.0f);
    put_float(rt, argument(ctx, 4), 0.0f);
    put_float(rt, argument(ctx, 5), 0.0f);
}

// Looks up the five keys (5, 6, 4, 1, 2) in the table at *(this + 0x18) with 0x089445D8, stores each present value
// (0x089444F8) in a stack array of -1s, and passes it to 0x088A6628(this + 8, array).
void func_088A40B0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    const u32 values = frame.at(0u);
    for (u32 offset = 0u; offset <= 0x10u; offset += 4u) put(rt, values + offset, 0xFFFFFFFFu);
    const u32 keys[5] = {5u, 6u, 4u, 1u, 2u};
    for (unsigned index = 0; index < 5u; ++index) {
        const u32 table = word(rt, self + 0x18u);
        if (call(rt, ctx, 0x089445D8u, {table, keys[index]}) == 1u)
            put(rt, values + 4u * index, call(rt, ctx, 0x089444F8u, {table, keys[index], 0u, 0u}));
    }
    call(rt, ctx, 0x088A6628u, {self + 8u, values});
}

// Sets the vtable at this + 0 to 0x08CC2BD0, then calls 0x08932448 on the three 0x180-byte records below this + 0x4B8
// (this + 0x338, +0x1B8, +0x38) unless the end record is this + 0x4B8 (or 0, impossible for a real address).
void func_088A532C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    put(rt, self, 0x08CC2BD0u);
    give(ctx, 0x08CC2BD0u);
    const u32 end_record = self + 0x38u;
    if (end_record != 0u && end_record != self + 0x4B8u) {
        for (u32 record = self + 0x338u, remaining = 3u; remaining != 0u; --remaining, record -= 0x180u)
            call(rt, ctx, 0x08932448u, {record});
    }
}

// Same as 0x088A532C: sets the vtable at this + 0 to 0x08CC2BD0 and calls 0x08932448 on the three 0x180-byte records below
// this + 0x4B8 unless the end record is this + 0x4B8.
void func_088A5388(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    put(rt, self, 0x08CC2BD0u);
    give(ctx, 0x08CC2BD0u);
    const u32 end_record = self + 0x38u;
    if (end_record != 0u && end_record != self + 0x4B8u) {
        for (u32 record = self + 0x338u, remaining = 3u; remaining != 0u; --remaining, record -= 0x180u)
            call(rt, ctx, 0x08932448u, {record});
    }
}

} // namespace st_088A117C
} // namespace gt::game

GT_DECOMP(0x088A117Cu, gt::game::st_088A117C::func_088A117C, gt::ReturnKind::Word);
GT_DECOMP_NESTED(0x088A11F8u, gt::game::st_088A117C::func_088A11F8, gt::ReturnKind::Word);
GT_DECOMP(0x088A1538u, gt::game::st_088A117C::func_088A1538, gt::ReturnKind::Word);
GT_DECOMP(0x088A2274u, gt::game::st_088A117C::func_088A2274, gt::ReturnKind::Word);
GT_DECOMP(0x088A24D0u, gt::game::st_088A117C::func_088A24D0, gt::ReturnKind::Word);
GT_DECOMP(0x088A25A8u, gt::game::st_088A117C::func_088A25A8, gt::ReturnKind::Word);
GT_DECOMP(0x088A37B0u, gt::game::st_088A117C::func_088A37B0, gt::ReturnKind::Word);
GT_DECOMP(0x088A3D88u, gt::game::st_088A117C::func_088A3D88, gt::ReturnKind::Void);
GT_DECOMP(0x088A40B0u, gt::game::st_088A117C::func_088A40B0, gt::ReturnKind::Word);
GT_DECOMP(0x088A532Cu, gt::game::st_088A117C::func_088A532C, gt::ReturnKind::Word);
GT_DECOMP(0x088A5388u, gt::game::st_088A117C::func_088A5388, gt::ReturnKind::Word);
