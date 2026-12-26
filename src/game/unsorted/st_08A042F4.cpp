// Structured rewrites of functions from 08A042F4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0896.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A042F4 {

using namespace gt::game::structured;

namespace {

// Element `index` of the 96-byte element table at object+0xA8, where index is the word at +0xA4; with the byte at +0x8C set it
// counts from the end of the virtual +0x1C8 count instead.
static u32 current_element_577(Runtime &rt, AllegrexContext &ctx, u32 object) {
    GuestFrame frame(ctx, 0x10u);
    u32 index;
    if (u8_at(rt, object + 0x8Cu) != 0u) {
        const u32 count = call_virtual(rt, ctx, object, 0x1C8u, {object});
        index = count - word(rt, object + 0xA4u) - 1u;
    } else {
        index = word(rt, object + 0xA4u);
    }
    return word(rt, object + 0xA8u) + index * 96u;
}

} // namespace

} // namespace st_08A042F4
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08A042F4;

// Unless `target` is null or 0x089660E8 answers non-zero for it (result 0), runs the virtual `slot` of `target` as a tail
// call with (target, a1, a0).
static u32 forward_to_target_577(Game &game, u32 self, u32 source, u32 target, u32 slot) {
    u32 function;
    {
        Frame frame(game, 0x10u);
        if (target == 0u || func_089660E8(game, target) != 0u) {
            return 0u;
        }
        function = word(game, word(game, target) + slot);
    }
    return call_pointer(game, function, {target, source, self}).v0;
}

// Allocates 0x40 bytes, constructs an object there from `source`, and hands a pointer to that pointer to 0x08A76AB4 with `out`.
GT_FUNCTION(0x08A042F4u, func_08A042F4, Void, (Game &game, u32 out, u32 source)) {
    Frame frame(game, 0x20u);
    const u32 object = func_08A5BC20(game, 0x40u, 4u);
    func_08A03BB8(game, object, source);
    put(game, frame.at(0u), object);
    func_08A76AB4(game, out, frame.at(0u));
}

// Address of the field at +0x40 of the current 96-byte element of `object`.
GT_FUNCTION(0x08A04F44u, func_08A04F44, Word, (Game &game, u32 a0)) {
    return current_element_577(game.rt, game.ctx, a0) + 0x40u;
}

// Calls 0x089D8A60 on `out` with the data at 0x08CF6ED8, then goes on to 0x08A05058(out, source).
GT_FUNCTION(0x08A05104u, func_08A05104, Void, (Game &game, u32 out, u32 source)) {
    {
        Frame frame(game, 0x10u);
        func_089D8A60(game, out, 0x08CF6ED8u);
    }
    func_08A05058(game, out, source);
}

// Address of the field at +0x20 of the current 96-byte element of `object`.
GT_FUNCTION(0x08A051A4u, func_08A051A4, Word, (Game &game, u32 a0)) {
    return current_element_577(game.rt, game.ctx, a0) + 0x20u;
}

// Runs the virtual +0x1B8 of `object` with -1 as its argument.
GT_FUNCTION(0x08A06E9Cu, func_08A06E9C, Word, (Game &game, u32 object)) {
    const u32 vtable = word(game, object);
    low_word_before(game, vtable);
    return call_address(game, word(game, vtable + 0x1B8u), {object, 0xFFFFFFFFu}).v0;
}

// Destructor of `object`: resets its vtables, destroys the member at +0x10C, frees the buffers of the vectors at +0x100,
// +0xF4 and +0xE8, then runs 0x0896BC0C on the object.
GT_FUNCTION(0x08A08A38u, func_08A08A38, Word, (Game &game, u32 object)) {
    Frame frame(game, 0x20u);
    put(game, object, 0x08CBC288u);
    put(game, object + 0x38u, 0x08CBC4C0u);
    func_089F9B74(game, object + 0x10Cu);

    func_08C12060(game, word(game, object + 0x100u), word(game, object + 0x104u));
    const u32 buffer = word(game, object + 0x100u);
    if (buffer != 0u) gt_libc_free(game, buffer);

    func_08BEEA84(game, word(game, object + 0xF4u), word(game, object + 0xF8u));
    const u32 second = word(game, object + 0xF4u);
    if (second != 0u) func_08A5BC54(game, second);

    func_08BEEA84(game, word(game, object + 0xE8u), word(game, object + 0xECu));
    const u32 first = word(game, object + 0xE8u);
    if (first != 0u) func_08A5BC54(game, first);

    return func_0896BC0C(game, object);
}

// Constructor of `object`: base 0x0896BDF8, its vtables, three empty vectors, the member at +0x10C and the default values
// of the blocks from +0x11C to +0x1A0.
GT_FUNCTION(0x08A08D14u, func_08A08D14, Void, (Game &game, u32 object)) {
    Frame frame(game, 0x10u);
    func_0896BDF8(game, object);
    put(game, object, 0x08CBC288u);
    put(game, object + 0x38u, 0x08CBC4C0u);
    put(game, object + 0xF0u, 0u);
    put(game, object + 0xECu, 0u);
    put(game, object + 0xFCu, 0u);
    put(game, object + 0xF8u, 0u);
    put(game, object + 0xE8u, 0u);
    put(game, object + 0xF4u, 0u);
    put(game, object + 0x100u, 0u);
    put(game, object + 0x108u, 0u);
    put(game, object + 0x104u, 0u);
    func_089FA09C(game, object + 0x10Cu);

    put(game, object + 0x11Cu, 0u);
    put(game, object + 0x120u, 0u);
    put_float(game, object + 0x130u, 1.0f);
    put(game, object + 0x140u, 0xFFFFFFFFu);
    put_float(game, object + 0x134u, 1.0f);
    put_float(game, object + 0x138u, 1.0f);
    put(game, object + 0x13Cu, 0u);
    put(game, object + 0x150u, 0u);
    put(game, object + 0x154u, 0u);
    put(game, object + 0x158u, 0u);
    put_float(game, object + 0x160u, 0.5f);
    put_float(game, object + 0x168u, 0.5f);
    put_float(game, object + 0x16Cu, 1.0f);
    put(game, object + 0x170u, 0xFFFFFFFFu);
    put_float(game, object + 0x164u, 0.5f);
    put(game, object + 0x180u, 0u);
    put(game, object + 0x190u, 0xFFFFFFFFu);
    put(game, object + 0x184u, 0u);
    put(game, object + 0x188u, 0u);
    put(game, object + 0x18Cu, 0u);
    const u32 flags = word(game, object + 0x1A0u) & ~0xFFu;
    put(game, object + 0x1A0u, flags);
}

// Forwards (a0, a1) to the virtual +0x1F8 of the object in a2, as (a2, a1, a0); 0 when a2 is null or refused.
GT_FUNCTION(0x08A0BA5Cu, func_08A0BA5C, Word, (Game &game, u32 self, u32 source, u32 target)) {
    return forward_to_target_577(game, self, source, target, 0x1F8u);
}

// Forwards (a0, a1) to the virtual +0x1E0 of the object in a2, as (a2, a1, a0); 0 when a2 is null or refused.
GT_FUNCTION(0x08A0C0A4u, func_08A0C0A4, Word, (Game &game, u32 self, u32 source, u32 target)) {
    return forward_to_target_577(game, self, source, target, 0x1E0u);
}

// Forwards (a0, a1) to the virtual +0x1DC of the object in a2, as (a2, a1, a0); 0 when a2 is null or refused.
GT_FUNCTION(0x08A0C500u, func_08A0C500, Word, (Game &game, u32 self, u32 source, u32 target)) {
    return forward_to_target_577(game, self, source, target, 0x1DCu);
}

// Hands a1, a2, a3 and t0 to four setters of `object`, the last one as a tail call.
GT_FUNCTION(0x08A0D51Cu, func_08A0D51C, Word, (Game &game, u32 object, u32 first, u32 second, u32 third, u32 fourth)) {
    {
        Frame frame(game, 0x20u);
        func_08A0D4B0(game, object, first);
        func_08A0D4D4(game, object, second);
        func_08A0D4F8(game, object, third);
    }
    return func_08A0D024(game, object, fourth);
}

// Constructor of `object`: base 0x08A76ACC, its vtable, 1.0 at +0x18 and zeros at +0x14, +0x1C and +0x1D.
GT_FUNCTION(0x08A0E888u, func_08A0E888, Word, (Game &game, u32 object)) {
    Frame frame(game, 0x10u);
    func_08A76ACC(game, object);
    put(game, object, 0x08CC6BD0u);
    put_float(game, object + 0x18u, 1.0f);
    put8(game, object + 0x1Du, 0u);
    put(game, object + 0x14u, 0u);
    put8(game, object + 0x1Cu, 0u);
    return 0x08CC6BD0u;
}

} // namespace gt::game
