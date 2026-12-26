// Structured rewrites of functions from 088A117C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/088A.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088A117C {

using namespace gt::game::structured;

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

} // namespace st_088A117C
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_088A117C;

// Under the lock at *(this + 4) + 4, clears the two 0x34-byte arrays at this + 0x10 and this + 0x44 and the byte at +0x78,
// copies the 13 words at +0x10 to the buffer at *(this + 8) when there is one, then unlocks.
GT_FUNCTION(0x088A2274u, func_088A2274, Word, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        gt_libc_page_heap_heap_lock(game, word(game, self + 4u) + 4u);
        const u32 destination = word(game, self + 8u);
        for (u32 offset = 0u; offset < 0x34u; offset += 4u) {
            put(game, self + 0x10u + offset, 0u);
            put(game, self + 0x44u + offset, 0u);
        }
        put8(game, self + 0x78u, 0u);
        if (destination != 0u) {
            for (u32 offset = 0u; offset < 0x34u; offset += 4u)
                put(game, destination + offset, word(game, self + 0x10u + offset));
        }
    }
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, word(game, self + 4u) + 4u));
}

// Resets the body at this + 0x270 (0x088AB024) and configures it with a, b, c, d (0x088AAC74, 0x088AAAE8, 0x088AAE08);
// returns 1.
GT_FUNCTION(0x088A37B0u, func_088A37B0, Word, (Game &game, u32 self, u32 first, u32 second, u32 third, u32 fourth)) {
    const u32 body = self + 0x270u;
    Frame frame(game, 0x20u);
    func_088AB024(game, body);
    func_088AAC74(game, body, second, third);
    func_088AAAE8(game, body, fourth);
    func_088AAE08(game, body, first, self + 8u);
    return 1u;
}

// Sets the vtable at this + 0 to 0x08CC2BD0, then calls 0x08932448 on the three 0x180-byte records below this + 0x4B8
// (this + 0x338, +0x1B8, +0x38) unless the end record is this + 0x4B8 (or 0, impossible for a real address).
GT_FUNCTION(0x088A532Cu, func_088A532C, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    put(game, self, 0x08CC2BD0u);
    const u32 end_record = self + 0x38u;
    if (end_record != 0u && end_record != self + 0x4B8u) {
        for (u32 record = self + 0x338u, remaining = 3u; remaining != 0u; --remaining, record -= 0x180u)
            func_08932448(game);
    }
}

// Same as 0x088A532C: sets the vtable at this + 0 to 0x08CC2BD0 and calls 0x08932448 on the three 0x180-byte records below
// this + 0x4B8 unless the end record is this + 0x4B8.
GT_FUNCTION(0x088A5388u, func_088A5388, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    put(game, self, 0x08CC2BD0u);
    const u32 end_record = self + 0x38u;
    if (end_record != 0u && end_record != self + 0x4B8u) {
        for (u32 record = self + 0x338u, remaining = 3u; remaining != 0u; --remaining, record -= 0x180u)
            func_08932448(game);
    }
}

} // namespace gt::game

GT_DECOMP_NESTED(0x088A11F8u, gt::game::st_088A117C::func_088A11F8, gt::ReturnKind::Word);
GT_DECOMP(0x088A1538u, gt::game::st_088A117C::func_088A1538, gt::ReturnKind::Word);
GT_DECOMP(0x088A3D88u, gt::game::st_088A117C::func_088A3D88, gt::ReturnKind::Void);
