// Structured rewrites of functions from 0886BFC0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0886.hpp"
#include "gt/functions/0887.hpp"
#include "gt/functions/0890.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0886BFC0 {

using namespace gt::game::structured;

// (object, key): when the key's tag is 0x52455346, reads the record through 0x08AC2730/0x08AC2900/0x08AC26DC/0x08B7B8C4;
// when that is zero, copies the record named by the key into object and passes it to 0x0886DF08, then frees it if its
// header is not 0x08D75298 and its count went to zero.
void func_0886E4D8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 key = argument(ctx, 1);
    GuestFrame frame(ctx, 0x40u);
    call(rt, ctx, 0x08AC26D4u, {frame.at(0x10u), 0u});
    const u32 tag = call(rt, ctx, 0x08AC2690u, {key});
    if (tag == 0x52455346u) {
        call(rt, ctx, 0x08AC2730u, {frame.at(0xCu), key, 0u});
        call(rt, ctx, 0x08AC2900u, {frame.at(0xCu)});
        const u32 cell = call(rt, ctx, 0x08AC26DCu, {frame.at(0xCu)});
        if (call(rt, ctx, 0x08B7B8C4u, {cell, 0x08C9F788u}) == 0u) {
            call(rt, ctx, 0x08AC2730u, {frame.at(8u), key, 2u});
            call(rt, ctx, 0x08AC2A8Cu, {frame.at(8u), frame.at(0x14u), 0u});
            call(rt, ctx, 0x08AC26DCu, {frame.at(8u)});
            const u32 length = word(rt, frame.at(0x14u));
            if (length != 0u) {
                call(rt, ctx, 0x0886C798u, {frame.at(0x18u), word(rt, object + 0x1Cu), length, argument(ctx, 3),
                                            argument(ctx, 4)});
                const u32 record = word(rt, frame.at(0x18u));
                call(rt, ctx, 0x08AC2730u, {frame.at(4u), key, 1u});
                const u32 value = call(rt, ctx, 0x08AC28B8u, {frame.at(4u)});
                call(rt, ctx, 0x0886DF08u, {object, record, value});
                call(rt, ctx, 0x08AC26DCu, {frame.at(4u)});
                const u32 held = word(rt, frame.at(0x18u));
                const u32 header = held - 0xCu;
                if (header != 0x08D75298u) {
                    const u32 count = call(rt, ctx, 0x08B60804u, {held - 4u, 0xFFFFFFFFu});
                    if (signed_of(count) <= 0) call(rt, ctx, 0x08B93554u, {header, frame.at(0u)});
                }
            }
        }
    }
    call(rt, ctx, 0x08AC26DCu, {frame.at(0x10u)});
}

} // namespace st_0886BFC0
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_0886BFC0;

// (self): runs the setup at member(+4)+0x88, looks up and releases the two named pieces (0x08C9F6C0 / 0x08C9F6BC),
// registers six more names through 0x0886BF44, initialises the member if needed and sets its state word +0x158 to 5.
GT_FUNCTION(0x0886BFC0u, func_0886BFC0, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_0887D4E4(game, word(game, self + 4u) + 0x88u);
    const u32 first = func_0886B9A4(game, self, 0x08C9F6C0u, 0x08C9F6B4u);
    if (first != 0u) func_0886E088(game, first);
    const u32 second = func_0886B9A4(game, self, 0x08C9F6BCu, 0x08C9F6B4u);
    if (second != 0u) func_0886EBD0(game, second);
    func_0886BF44(game, self, 0x08C9F6C4u);
    func_0886BF44(game, self, 0x08C9F6C8u);
    func_0886BF44(game, self, 0x08C9F6CCu);
    func_0886BF44(game, self, 0x08C9F6D0u);
    func_0886BF44(game, self, 0x08C9F6D4u);
    func_0886BF44(game, self, 0x08C9F6D8u);
    u32 member = word(game, self + 4u);
    if (word(game, member + 0x158u) == 0u) {
        func_0886BC14(game, self);
        member = word(game, self + 4u);
    }
    put(game, member + 0x158u, 5u);
}

// (object): resets the list at member(+4)+0x1F4 around the node at +0x1F8 and leaves 0x08B95120's result in v0.
GT_FUNCTION(0x0886C74Cu, func_0886C74C, Void, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    const u32 base = word(game, a0 + 4u);
    const u32 block = base + 0x1F4u;
    const u32 node = base + 0x1F8u;
    func_08B95120(game, block, word(game, block + 8u));
    put(game, block + 0x10u, node);
    put(game, block + 0x14u, 0u);
    put(game, block + 0x0Cu, node);
    put(game, block + 8u, 0u);
}

// (owner): constructor of a large object (vtable 0x08CBF748 then 0x08CC6850): allocates a 0x338-byte body, builds its
// members, zeroes its arrays and lists, copies a 14-byte run, parks the body at owner+4 and returns body+0x330.
GT_FUNCTION(0x0886DB78u, func_0886DB78, Word, (Game &game, u32 owner)) {
    Frame frame(game, 0x20u);
    put(game, owner, 0x08CBF748u);
    const u32 body = static_cast<u32>(func_08B62344(game, 0x338u));
    func_08B93A70(game, body);
    const u32 block = body + 0x60u;
    put(game, body + 0xCu, 0u);
    put(game, body + 0x28u, 0u);
    put(game, body + 0x2Cu, 0u);
    put8(game, body + 0x30u, 0u);
    put(game, body + 0x34u, 0u);
    func_0887D080(game, body + 0x38u);
    put(game, body + 0x44u, 0u);
    func_0890B2F4(game, block);
    put8(game, body + 0x68u, 0u);
    put(game, body + 0x6Cu, 0u);
    put(game, body + 0x70u, 0u);
    put(game, body + 0x74u, 0u);
    put(game, body + 0x78u, 0u);
    put(game, body + 0x7Cu, 0u);
    put(game, body + 0x80u, 0u);
    put(game, body + 0x84u, 0u);
    func_0887DE44(game, body + 0x88u, owner);
    put(game, body + 0xF8u, 0x08CC6838u);
    put(game, body + 0xECu, 0u);
    put(game, body + 0xF0u, 0u);
    put(game, body + 0xF4u, 0u);
    put(game, body + 0xFCu, 0u);
    put(game, body + 0x100u, 0u);
    put(game, body + 0x104u, 0u);
    put(game, body + 0x108u, 0u);
    func_08B28DCC(game, body + 0x110u);
    const u32 one = bits_of(1.0f);
    put(game, body + 0x150u, 0u);
    const u32 node = body + 0x15Cu;
    const u32 array = body + 0x184u;
    put(game, body + 0xF8u, 0x08CC6850u);
    put(game, body + 0x138u, 0u);
    put(game, body + 0x13Cu, 0u);
    put(game, body + 0x144u, 0u);
    put(game, body + 0x148u, one);
    put8(game, body + 0x14Cu, 0u);
    put(game, body + 0x154u, 0u);
    put(game, body + 0x158u, 0u);
    put(game, body + 0x15Cu, 0u);
    const u32 flags = word(game, node + 0x20u) & ~7u;
    put(game, node + 8u, one);
    put(game, node + 0xCu, 0u);
    const u32 unit = word(game, node + 8u);
    const u32 zero = word(game, node + 0xCu);
    put(game, node + 0x20u, flags);
    put(game, node + 0x10u, unit);
    put(game, node + 0x14u, zero);
    put(game, node + 4u, one);
    put(game, node + 0x18u, unit);
    put(game, node + 0x1Cu, zero);
    put(game, body + 0x180u, 0u);
    for (u32 i = 0; i < 16u; ++i) put(game, array + i * 4u, 0u);
    const u32 list1 = body + 0x1C4u;
    const u32 list2 = body + 0x1DCu;
    const u32 list3 = body + 0x1F4u;
    const u32 node1 = body + 0x1C8u;
    const u32 node2 = body + 0x1E0u;
    const u32 node3 = body + 0x1F8u;
    put(game, list1 + 0x14u, 0u);
    put(game, list1 + 0x10u, node1);
    put(game, list1 + 0x0Cu, node1);
    put(game, list2 + 0x10u, node2);
    put(game, list2 + 0x0Cu, node2);
    put(game, list1 + 4u, 0u);
    put(game, list1 + 8u, 0u);
    put(game, list2 + 4u, 0u);
    put(game, list2 + 0x14u, 0u);
    put(game, list2 + 8u, 0u);
    put(game, list3 + 0x10u, node3);
    put(game, list3 + 4u, 0u);
    put(game, list3 + 0x14u, 0u);
    put(game, list3 + 8u, 0u);
    put(game, list3 + 0x0Cu, node3);
    put(game, body + 0x32Cu, 0u);
    gt_libc_memset(game, body + 0x20Cu, 0u, 0x100u);
    gt_libc_memset(game, body + 0x30Cu, 0u, 0x20u);
    const u32 tail = body + 0x30Cu;
    for (u32 i = 0; i < 14u; ++i) put8(game, tail + i, u8_at(game, 0x08C9F754u + i));
    for (u32 i = 0; i < 3u; ++i) {
        put(game, body + i * 4u + 0x10u, 0u);
        put(game, body + i * 4u + 0x1Cu, 0u);
    }
    for (u32 i = 0; i < 2u; ++i) {
        put(game, body + i * 4u + 0x48u, 0u);
        put(game, body + i * 4u + 0x50u, 0u);
        put(game, body + i * 4u + 0x58u, block);
    }
    const u32 result = body + 0x330u;
    put16(game, result, 0u);
    put16(game, result + 4u, 0u);
    put16(game, result + 2u, 0u);
    put(game, owner + 4u, body);
    return result;
}

// (self, value): when 0x0886A9A0(self, 6) is zero, prepares member(+0x70)+0x28; 0x08874BE0 on that member with value answers
// 1, or 0 after 0x0886AA0C(self, 6) when it answers zero.
GT_FUNCTION(0x0886DF90u, func_0886DF90, Void, (Game &game, u32 self, u32 value)) {
    Frame frame(game, 0x10u);
    if (func_0886A9A0(game, self, 6u) == 0u)
        func_0886AAA4(game, self, word(game, self + 0x70u) + 0x28u);
    const u32 answer = func_08874BE0(game, word(game, self + 0x70u) + 0x28u, value);
    if (answer != 0u) {
        return;
    }
    func_0886AA0C(game, self, 6u);
}

// (self): destructor: vtable 0x08CBF7D8, 0x0886AA0C(self, 5), 0x0886AA0C(self, 2), calls slot 0 of the object at +0x74 with
// self[0x70], clears +0x70/+0x74, 0x0886A858(self), then tail-calls 0x08B64654(self).
GT_FUNCTION(0x0886E980u, func_0886E980, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        put(game, self, 0x08CBF7D8u);
        func_0886AA0C(game, self, 5u);
        func_0886AA0C(game, self, 2u);
        const u32 object = word(game, self + 0x74u);
        if (object != 0u) {
            call_virtual(game, object, 0u, {object, word(game, self + 0x70u)});
            put(game, self + 0x74u, 0u);
            put(game, self + 0x70u, 0u);
        }
        func_0886A858(game, self);
    }
    func_08B64654(game, self);
}

// (self): destructor: vtable 0x08CBF7D8, 0x0886AA0C(self, 5), 0x0886AA0C(self, 2), calls slot 0 of the object at +0x74 with
// self[0x70] and clears +0x70/+0x74, then tail-calls 0x0886A858(self).
GT_FUNCTION(0x0886F1F4u, func_0886F1F4, Word, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        put(game, self, 0x08CBF7D8u);
        func_0886AA0C(game, self, 5u);
        func_0886AA0C(game, self, 2u);
        const u32 object = word(game, self + 0x74u);
        if (object != 0u) {
            call_virtual(game, object, 0u, {object, word(game, self + 0x70u)});
            put(game, self + 0x74u, 0u);
            put(game, self + 0x70u, 0u);
        }
    }
    return func_0886A858(game, self);
}

// (self): destructor: vtable 0x08CBF7D8, 0x0886AA0C(self, 5), 0x0886AA0C(self, 2), calls slot 0 of the object at +0x74 with
// self[0x70] and clears +0x70/+0x74, then tail-calls 0x0886A858(self).
GT_FUNCTION(0x0886F268u, func_0886F268, Word, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        put(game, self, 0x08CBF7D8u);
        func_0886AA0C(game, self, 5u);
        func_0886AA0C(game, self, 2u);
        const u32 object = word(game, self + 0x74u);
        if (object != 0u) {
            call_virtual(game, object, 0u, {object, word(game, self + 0x70u)});
            put(game, self + 0x74u, 0u);
            put(game, self + 0x70u, 0u);
        }
    }
    return func_0886A858(game, self);
}

} // namespace gt::game

GT_DECOMP(0x0886E4D8u, gt::game::st_0886BFC0::func_0886E4D8, gt::ReturnKind::Word);
