// Structured rewrites of functions from 088AB1F0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088AB1F0 {

using namespace gt::game::structured;

// Resets the object `a0`: clears its words +0..+0x1C and +0x4C..+0x58, runs 0x08B28DCC on the sub-object at +0x20, sets +0x48 to -1 and
// byte +0x2DC to 0. v0 ends as -1.
void func_088AB1F0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const Saved saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    put(rt, object, 0u);
    for (u32 offset = 0x4u; offset <= 0x1Cu; offset += 4u) put(rt, object + offset, 0u);
    call(rt, ctx, 0x08B28DCCu, {object + 0x20u});
    give(ctx, 0xFFFFFFFFu);
    put(rt, object + 0x48u, 0xFFFFFFFFu);
    put8(rt, object + 0x2DCu, 0u);
    for (u32 offset = 0x4Cu; offset <= 0x58u; offset += 4u) put(rt, object + offset, 0u);
}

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

// Walks the node list starting at word(object + 0x14) with sentinel object + 0xC: stops at the first node whose next node (+0x18) is null
// or whose next node's word +4 is null, or when 0x08B5F100(node, node) returns the sentinel; returns that node (or the sentinel) in v0 and
// v1.
void func_088AFB3C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const Saved saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    const u32 sentinel = object + 0xCu;
    u32 node = word(rt, object + 0x14u);
    u32 result = sentinel;
    if (node != sentinel) {
        for (;;) {
            const u32 next = word(rt, node + 0x18u);
            if (next == 0u) {
                result = node;
                break;
            }
            if (word(rt, next + 0x4u) == 0u) {
                result = node;
                break;
            }
            node = call(rt, ctx, 0x08B5F100u, {node, node});
            if (node == sentinel) break;
        }
    }
    give_pair(ctx, result, result);
}

// Constructs the object at a0 with 0x08AC0640(self, a1, a2), sets the vtables +0x30 and +0, clears +0x20..+0x2C and +0x34, stores a1's
// words +0/+4 at +0x38/+0x3C and a2's at +0x48/+0x4C (retaining each non-null block at +4), and stores 0x08D752A4 at +0x58 with
// +0x5C/+0x50/+0x54 cleared; v0 = 0x08D752A4.
void func_088B0418(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    const Saved saved(rt, ctx, frame, {{18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}, {31u, 0xCu}});
    call(rt, ctx, 0x08AC0640u, {self, first, second});
    put(rt, self + 0x30u, 0x088B0C18u);
    put(rt, self, 0x08CC2FC0u);
    put(rt, self + 0x20u, 0u);
    put(rt, self + 0x24u, 0u);
    put(rt, self + 0x28u, 0u);
    put(rt, self + 0x2Cu, 0u);
    put(rt, self + 0x34u, 0u);
    put(rt, self + 0x38u, word(rt, first));
    const u32 first_block = word(rt, first + 0x4u);
    put(rt, self + 0x3Cu, first_block);
    if (first_block != 0u) count_up(rt, ctx, first_block + 4u);
    put(rt, self + 0x48u, word(rt, second));
    const u32 second_block = word(rt, second + 0x4u);
    put(rt, self + 0x4Cu, second_block);
    if (second_block != 0u) count_up(rt, ctx, second_block + 4u);
    put(rt, self + 0x58u, 0x08D752A4u);
    put(rt, self + 0x5Cu, 0u);
    put(rt, self + 0x50u, 0u);
    put(rt, self + 0x54u, 0u);
    give(ctx, 0x08D752A4u);
}

// Sets up the object at a0: 0x08B34888 on the sub-object at +0x20, 0x08B9355C on self + 8 with its word +8, the four words at self +
// 0x14..+0x20 make an empty buffer pointing at self + 0xC, then 0x08B34B24(self + 0x20) is tail-called.
void func_088B0754(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        const Saved saved(rt, ctx, frame, {{18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}, {31u, 0xCu}});
        const u32 base = self + 8u;
        call(rt, ctx, 0x08B34888u, {self + 0x20u});
        call(rt, ctx, 0x08B9355Cu, {base, word(rt, base + 8u)});
        put(rt, base + 0x10u, self + 0xCu);
        put(rt, base + 0x14u, 0u);
        put(rt, base + 0xCu, self + 0xCu);
        put(rt, base + 8u, 0u);
    }
    tail_call(ctx, 0x08B34B24u, {self + 0x20u});
}

// Replaces the shared text of the object a0 with the shared empty text, or builds it from a1 (0x088B04F4 / 0x08B957D8, releasing the
// temporary block) and normalizes it: refreshes the text while its header says shared, skips the '~' rewrite when it starts with '/', trims
// trailing '/' and ' ' with 0x08B99E48 until the last character is neither; returns the object in v0.
void func_088B0AA0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const Saved saved(rt, ctx, frame, {{18u, 0x18u}, {17u, 0x14u}, {31u, 0x1Cu}, {16u, 0x10u}});
    constexpr u32 kEmptyText = 0x08D75298u;
    put(rt, self, kEmptyText + 0xCu);
    if (source == 0u) {
        give(ctx, self);
        return;
    }
    call(rt, ctx, 0x088B04F4u, {frame.at(4u), source});
    call(rt, ctx, 0x08B957D8u, {self, frame.at(4u)});
    const u32 block = word(rt, frame.at(4u));
    const u32 header = block - 0xCu;
    if (header != kEmptyText) {
        if (signed_of(call(rt, ctx, 0x08B60804u, {block - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B93554u, {header, frame.at(0u)});
    }
    u32 text = word(rt, self);
    if (signed_of(word(rt, text - 4u)) >= 0) {
        call(rt, ctx, 0x08BAFF30u, {self});
        text = word(rt, self);
    }
    if (s8_at(rt, text) != '/') {
        if (signed_of(word(rt, text - 4u)) >= 0) {
            call(rt, ctx, 0x08BAFF30u, {self});
            text = word(rt, self);
        }
        if (s8_at(rt, text) != '~') {
            call(rt, ctx, 0x08BAFD74u, {self, 0u, 0x08CA0A24u, 0xAu});
            text = word(rt, self);
        }
    }
    u32 last = word(rt, text - 0xCu) - 1u;
    if (signed_of(word(rt, text - 4u)) >= 0) {
        call(rt, ctx, 0x08BAFF30u, {self});
        text = word(rt, self);
    }
    for (;;) {
        const s32 character = s8_at(rt, text + last);
        if (character != '/' && character != ' ') {
            give(ctx, self);
            return;
        }
        call(rt, ctx, 0x08B99E48u, {self, word(rt, text - 0xCu) - 1u, 0u});
        text = word(rt, self);
        last = word(rt, text - 0xCu) - 1u;
        if (signed_of(word(rt, text - 4u)) >= 0) {
            call(rt, ctx, 0x08BAFF30u, {self});
            text = word(rt, self);
        }
    }
}

// Calls the virtual slot +0x30 of the object at word(self) with (object, word(self + 4), &{0x08CC3040, 6, value}) and also leaves self in
// t0.
void func_088B1658(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0u), 0x08CC3040u);
    put(rt, frame.at(4u), 6u);
    put(rt, frame.at(8u), value);
    const u32 object = word(rt, self);
    const u32 holder = word(rt, self + 4u);
    const u32 method = word(rt, word(rt, object) + 0x30u);
    call_pointer(rt, ctx, method, {object, holder, frame.at(0u), object, self});
}

// Sets the vtable of the object a0 to 0x08CC30D0, calls the virtual +4 of the member at +4 when set, clears +4, sets the vtable 0x08CC3138
// and tail-calls 0x08B64654(self) with v0 = 0x08CC3138.
void func_088B1938(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        const Saved saved(rt, ctx, frame, {{31u, 0x4u}, {16u, 0x0u}});
        put(rt, self, 0x08CC30D0u);
        const u32 member = word(rt, self + 4u);
        if (member != 0u) call_virtual(rt, ctx, member, 4u, {member});
        put(rt, self + 4u, 0u);
        put(rt, self, 0x08CC3138u);
        give(ctx, 0x08CC3138u);
    }
    tail_call(ctx, 0x08B64654u, {self});
}

} // namespace st_088AB1F0
} // namespace gt::game

GT_DECOMP(0x088AB1F0u, gt::game::st_088AB1F0::func_088AB1F0, gt::ReturnKind::Word);
GT_DECOMP_NESTED(0x088AF1D0u, gt::game::st_088AB1F0::func_088AF1D0, gt::ReturnKind::Word);
GT_DECOMP(0x088AFB3Cu, gt::game::st_088AB1F0::func_088AFB3C, gt::ReturnKind::Word);
GT_DECOMP(0x088B0418u, gt::game::st_088AB1F0::func_088B0418, gt::ReturnKind::Word);
GT_DECOMP(0x088B0754u, gt::game::st_088AB1F0::func_088B0754, gt::ReturnKind::Word);
GT_DECOMP(0x088B0AA0u, gt::game::st_088AB1F0::func_088B0AA0, gt::ReturnKind::Word);
GT_DECOMP(0x088B1658u, gt::game::st_088AB1F0::func_088B1658, gt::ReturnKind::Word);
GT_DECOMP(0x088B1938u, gt::game::st_088AB1F0::func_088B1938, gt::ReturnKind::Word);
