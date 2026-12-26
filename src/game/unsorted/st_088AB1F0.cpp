// Structured rewrites of functions from 088AB1F0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/088A.hpp"
#include "gt/functions/088B.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088AB1F0 {

using namespace gt::game::structured;

// Destroys the object at a0: frees the blocks at +0xC and +8 (when set, clearing +4 first and the slot after), then calls the vtable slot
// +0 of each 0x440-byte element of the array at +0x10 from the last to the first and frees the array block (array - 4); +0x10 becomes 0.
void func_088AF1D0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const Saved saved(rt, ctx, frame, {{18u, 0x8u}, {31u, 0xCu}, {17u, 0x4u}, {16u, 0x0u}});
    const u32 first_block = word(rt, self + 0xCu);
    put(rt, self + 4u, 0u);
    if (first_block != 0u) {
        call(rt, ctx, 0x08B61FC0u, {first_block});
        put(rt, self + 0xCu, 0u);
    }
    const u32 second_block = word(rt, self + 8u);
    if (second_block != 0u) {
        call(rt, ctx, 0x08B61FC0u, {second_block});
        put(rt, self + 8u, 0u);
    }
    const u32 array = word(rt, self + 0x10u);
    if (array == 0u) return;
    const u32 count = word(rt, array - 4u);
    const u32 end = array + count * 0x440u;
    if (array != end) {
        u32 element = end;
        for (;;) {
            element -= 0x440u;
            call_virtual(rt, ctx, element, 0u, {element});
            if (word(rt, self + 0x10u) == element) break;
        }
    }
    call(rt, ctx, 0x08B61FC0u, {end - 4u});
    put(rt, self + 0x10u, 0u);
}

} // namespace st_088AB1F0
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_088AB1F0;

// Resets the object `a0`: clears its words +0..+0x1C and +0x4C..+0x58, runs 0x08B28DCC on the sub-object at +0x20, sets +0x48 to -1 and
// byte +0x2DC to 0. v0 ends as -1.
GT_FUNCTION(0x088AB1F0u, func_088AB1F0, Void, (Game &game, u32 object)) {
    Frame frame(game, 0x10u);
    const Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    put(game, object, 0u);
    for (u32 offset = 0x4u; offset <= 0x1Cu; offset += 4u) put(game, object + offset, 0u);
    func_08B28DCC(game, object + 0x20u);
    put(game, object + 0x48u, 0xFFFFFFFFu);
    put8(game, object + 0x2DCu, 0u);
    for (u32 offset = 0x4Cu; offset <= 0x58u; offset += 4u) put(game, object + offset, 0u);
}

// Walks the node list starting at word(object + 0x14) with sentinel object + 0xC: stops at the first node whose next node (+0x18) is null
// or whose next node's word +4 is null, or when 0x08B5F100(node, node) returns the sentinel; returns that node (or the sentinel) in v0 and
// v1.
GT_FUNCTION(0x088AFB3Cu, func_088AFB3C, Word, (Game &game, u32 object)) {
    Frame frame(game, 0x10u);
    const Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    const u32 sentinel = object + 0xCu;
    u32 node = word(game, object + 0x14u);
    u32 result = sentinel;
    if (node != sentinel) {
        for (;;) {
            const u32 next = word(game, node + 0x18u);
            if (next == 0u) {
                result = node;
                break;
            }
            if (word(game, next + 0x4u) == 0u) {
                result = node;
                break;
            }
            node = func_08B5F100(game, node);
            if (node == sentinel) break;
        }
    }
    return result;
}

// Constructs the object at a0 with 0x08AC0640(self, a1, a2), sets the vtables +0x30 and +0, clears +0x20..+0x2C and +0x34, stores a1's
// words +0/+4 at +0x38/+0x3C and a2's at +0x48/+0x4C (retaining each non-null block at +4), and stores 0x08D752A4 at +0x58 with
// +0x5C/+0x50/+0x54 cleared; v0 = 0x08D752A4.
GT_FUNCTION(0x088B0418u, func_088B0418, Void, (Game &game, u32 self, u32 first, u32 second)) {
    Frame frame(game, 0x10u);
    const Saved saved(game.rt, game.ctx, frame, {{18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}, {31u, 0xCu}});
    func_08AC0640(game, self);
    put(game, self + 0x30u, 0x088B0C18u);
    put(game, self, 0x08CC2FC0u);
    put(game, self + 0x20u, 0u);
    put(game, self + 0x24u, 0u);
    put(game, self + 0x28u, 0u);
    put(game, self + 0x2Cu, 0u);
    put(game, self + 0x34u, 0u);
    put(game, self + 0x38u, word(game, first));
    const u32 first_block = word(game, first + 0x4u);
    put(game, self + 0x3Cu, first_block);
    if (first_block != 0u) count_up(game, first_block + 4u);
    put(game, self + 0x48u, word(game, second));
    const u32 second_block = word(game, second + 0x4u);
    put(game, self + 0x4Cu, second_block);
    if (second_block != 0u) count_up(game, second_block + 4u);
    put(game, self + 0x58u, 0x08D752A4u);
    put(game, self + 0x5Cu, 0u);
    put(game, self + 0x50u, 0u);
    put(game, self + 0x54u, 0u);
}

// Sets up the object at a0: 0x08B34888 on the sub-object at +0x20, 0x08B9355C on self + 8 with its word +8, the four words at self +
// 0x14..+0x20 make an empty buffer pointing at self + 0xC, then 0x08B34B24(self + 0x20) is tail-called.
GT_FUNCTION(0x088B0754u, func_088B0754, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        const Saved saved(game.rt, game.ctx, frame, {{18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}, {31u, 0xCu}});
        const u32 base = self + 8u;
        func_08B34888(game, self + 0x20u);
        func_08B9355C(game, base, word(game, base + 8u));
        put(game, base + 0x10u, self + 0xCu);
        put(game, base + 0x14u, 0u);
        put(game, base + 0xCu, self + 0xCu);
        put(game, base + 8u, 0u);
    }
    func_08B34B24(game, self + 0x20u);
}

// Replaces the shared text of the object a0 with the shared empty text, or builds it from a1 (0x088B04F4 / 0x08B957D8, releasing the
// temporary block) and normalizes it: refreshes the text while its header says shared, skips the '~' rewrite when it starts with '/', trims
// trailing '/' and ' ' with 0x08B99E48 until the last character is neither; returns the object in v0.
GT_FUNCTION(0x088B0AA0u, func_088B0AA0, Void, (Game &game, u32 self, u32 source)) {
    Frame frame(game, 0x20u);
    const Saved saved(game.rt, game.ctx, frame, {{18u, 0x18u}, {17u, 0x14u}, {31u, 0x1Cu}, {16u, 0x10u}});
    constexpr u32 kEmptyText = 0x08D75298u;
    put(game, self, kEmptyText + 0xCu);
    if (source == 0u) {
        return;
    }
    func_088B04F4(game, frame.at(4u), source);
    func_08B957D8(game, self, frame.at(4u));
    const u32 block = word(game, frame.at(4u));
    const u32 header = block - 0xCu;
    if (header != kEmptyText) {
        if (signed_of(func_08B60804(game, block - 4u, 0xFFFFFFFFu)) <= 0) func_08B93554(game, header);
    }
    u32 text = word(game, self);
    if (signed_of(word(game, text - 4u)) >= 0) {
        func_08BAFF30(game, self);
        text = word(game, self);
    }
    if (s8_at(game, text) != '/') {
        if (signed_of(word(game, text - 4u)) >= 0) {
            func_08BAFF30(game, self);
            text = word(game, self);
        }
        if (s8_at(game, text) != '~') {
            func_08BAFD74(game, self, 0u, 0x08CA0A24u, 0xAu);
            text = word(game, self);
        }
    }
    u32 last = word(game, text - 0xCu) - 1u;
    if (signed_of(word(game, text - 4u)) >= 0) {
        func_08BAFF30(game, self);
        text = word(game, self);
    }
    for (;;) {
        const s32 character = s8_at(game, text + last);
        if (character != '/' && character != ' ') {
            return;
        }
        func_08B99E48(game, self, word(game, text - 0xCu) - 1u, 0u);
        text = word(game, self);
        last = word(game, text - 0xCu) - 1u;
        if (signed_of(word(game, text - 4u)) >= 0) {
            func_08BAFF30(game, self);
            text = word(game, self);
        }
    }
}

// Calls the virtual slot +0x30 of the object at word(self) with (object, word(self + 4), &{0x08CC3040, 6, value}) and also leaves self in
// t0.
GT_FUNCTION(0x088B1658u, func_088B1658, Word, (Game &game, u32 self, u32 value)) {
    Frame frame(game, 0x20u);
    put(game, frame.at(0u), 0x08CC3040u);
    put(game, frame.at(4u), 6u);
    put(game, frame.at(8u), value);
    const u32 object = word(game, self);
    const u32 holder = word(game, self + 4u);
    const u32 method = word(game, word(game, object) + 0x30u);
    return call_pointer(game, method, {object, holder, frame.at(0u), object, self}).v0;
}

// Sets the vtable of the object a0 to 0x08CC30D0, calls the virtual +4 of the member at +4 when set, clears +4, sets the vtable 0x08CC3138
// and tail-calls 0x08B64654(self) with v0 = 0x08CC3138.
GT_FUNCTION(0x088B1938u, func_088B1938, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        const Saved saved(game.rt, game.ctx, frame, {{31u, 0x4u}, {16u, 0x0u}});
        put(game, self, 0x08CC30D0u);
        const u32 member = word(game, self + 4u);
        if (member != 0u) call_virtual(game, member, 4u, {member});
        put(game, self + 4u, 0u);
        put(game, self, 0x08CC3138u);
    }
    func_08B64654(game, self);
}

} // namespace gt::game

GT_DECOMP_NESTED(0x088AF1D0u, gt::game::st_088AB1F0::func_088AF1D0, gt::ReturnKind::Word);
