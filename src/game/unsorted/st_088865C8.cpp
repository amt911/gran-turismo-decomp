// Structured rewrites of functions from 088865C8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0888.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/088E.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088865C8 {

using namespace gt::game::structured;

namespace {

// The constructor that 0x088865C8 and 0x08886814 share word for word.
static void construct_object_315(Runtime &rt, AllegrexContext &ctx, u32 self) {
    const u32 empty_list = 0x08D752A4u;

    put(rt, self + 0x50u, 0x08CC1798u);
    put(rt, self + 0x40u, 0u);
    put(rt, self + 0x44u, 0u);
    put(rt, self + 0x48u, 0u);
    put(rt, self + 0x4Cu, 0u);
    const u32 field_64 = word(rt, self + 0x64u);
    put(rt, self + 0x60u, 0u);
    put(rt, self + 0x64u, field_64 & ~3u);

    const u32 part = call(rt, ctx, 0x08B62344u, {0xECu});
    put(rt, part, 0x08CC1800u);
    put(rt, part + 4u, 0u);
    put(rt, part + 8u, 0u);
    for (u32 offset = 0xCu; offset < 0x14u; offset += 4u) put(rt, part + offset, empty_list);
    for (u32 offset = 0x14u; offset < 0x24u; offset += 8u) {
        put(rt, part + offset, 0u);
        put(rt, part + offset + 4u, 0u);
    }
    put8(rt, part + 0x24u, 0u);
    put8(rt, part + 0x25u, 0u);
    const u32 part_flags = word(rt, part + 0x24u);
    put(rt, part, 0x08CC17C0u);
    put(rt, part + 0x24u, with_bit_field(part_flags, 0u, 16u, 1u));
    put(rt, self + 0x68u, part);

    // The control block of the shared pointer {part, node} at +0x68.
    const u32 node = call(rt, ctx, 0x08B62344u, {0x10u});
    put(rt, node, 0x08CC1840u);
    put(rt, node + 4u, 1u);
    put(rt, node + 8u, 1u);
    put(rt, node + 0xCu, part);
    put(rt, self + 0x6Cu, node);
    call(rt, ctx, 0x08B8E380u, {self + 0x6Cu, part, part, 1u});

    const u32 flags = word(rt, self + 0x78u);
    put_float(rt, self + 0x160u, 3.0f);
    put(rt, self + 0x78u, with_bit_field(with_bit_field(flags, 0u, 0u, 12u) | 0x1000u, 0u, 13u, 3u));
    put_float(rt, self + 0x168u, 1.0f / 60.0f);
    put_float(rt, self + 0x170u, 1.0f);
    put(rt, self + 0x188u, empty_list);
    put(rt, self + 0x70u, 0u);
    put(rt, self + 0x74u, 0u);
    put16(rt, self + 0x7Au, 0u);
    put16(rt, self + 0x9Au, 0u);
    put(rt, self + 0x15Cu, 0u);
    put(rt, self + 0x164u, 0u);
    put(rt, self + 0x16Cu, 0u);
    put(rt, self + 0x184u, empty_list);
    put(rt, self + 0x18Cu, 0u);
    put(rt, self + 0x190u, 0u);
    put(rt, self + 0x194u, 0u);
    for (u32 i = 0u; i < 0x20u; ++i) put(rt, self + 0x198u + i * 4u, 0u);
    for (u32 i = 0u; i < 0x10u; ++i) {
        const u32 record = self + 0x2B8u + i * 6u;
        put8(rt, record, 0u);
        put16(rt, record + 2u, 0xFFFFu);
        put16(rt, record + 4u, 0xFFFFu);
    }

    call(rt, ctx, 0x08B4E648u, {self});
    call(rt, ctx, 0x08B945C4u, {self + 0x188u, 0x08C89A48u, 0u});
    call(rt, ctx, 0x08884DA0u, {self, 1u});
    for (u32 i = 0u; i < 2u; ++i) {
        put(rt, self + 0x174u + i * 4u, 0u);
        put(rt, self + 0x17Cu + i * 4u, 0u);
    }
    give(ctx, 2u);
}

} // namespace

// Constructor of the object in a0: its 0xEC-byte shared part, default floats and flags, zeroed tables and sixteen empty
// 6-byte records.
void func_088865C8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    construct_object_315(rt, ctx, self);
}

// Constructor of the object in a0, the same code as 0x088865C8.
void func_08886814(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    construct_object_315(rt, ctx, self);
}

} // namespace st_088865C8
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_088865C8;

// Forwards to 0x08886B00 with the words at +0xC and +8 of the object in a0, and a1 as third argument.
GT_FUNCTION(0x08886DE0u, func_08886DE0, Void, (Game &game, u32 object, u32 value)) {
    Frame frame(game, 0x10u);
    func_08886B00(game, word(game, object + 0xCu), word(game, object + 8u), value);
}

// If the object (a0) has +0x40 set and bit 0 of its record's halfword +0x26 is clear: two updates, then 0x08886B00
// with a1 and the list at +0x184.
GT_FUNCTION(0x08886E04u, func_08886E04, Word, (Game &game, u32 self, u32 value)) {
    {
        Frame frame(game, 0x10u);
        if (word(game, self + 0x40u) == 0u) {
            return 0u;
        }
        const u32 record = word(game, self + 0x68u);
        if ((u16_at(game, record + 0x26u) & 1u) != 0u) {
            return 1u;
        }
        func_088858B0(game, self);
        func_08884B98(game, self);
    }
    return func_08886B00(game, self, value, word(game, self + 0x184u));
}

// Rebuilds the object (a0) from the source (a1): resizes the shared-pointer list of the current slot to the item count
// and copies every item's {value, block} pair into it.
GT_FUNCTION(0x08889628u, func_08889628, Void, (Game &game, u32 self, u32 source, u32 a2)) {
    Frame frame(game, 0x40u);
    func_08889244(game, self, source, a2);
    const u32 source_count = word(game, source + 0x10u);
    if (source_count == 0u) return;

    const u32 slots = self + 0x40u;
    func_08B1BEEC(game, slots, source_count);
    const u32 slot = word(game, slots + 4u);
    const u32 entry = self + slot * 12u + 0x10u;
    func_08B1C324(game, slots, slot);
    const u32 total = func_088884D4(game, self);

    const u32 list = entry + 0xCu;
    put(game, frame.at(0u), 0u);  // an empty shared pointer, the fill value
    put(game, frame.at(4u), 0u);
    const u32 end = word(game, list + 4u);
    const u32 begin = word(game, entry + 0xCu);
    const u32 size = static_cast<u32>(signed_of(end - begin) >> 3);
    if (total < size) {
        func_08BA9710(game, list, begin + total * 8u, word(game, entry + 0x10u));
    } else {
        func_08BA9DB8(game, list, word(game, entry + 0x10u), total - size, frame.at(0u));
    }
    release_block(game, word(game, frame.at(4u)));

    if (signed_of(total) <= 0) return;
    for (u32 index = 0u; index != total; ++index) {
        const u32 item = func_088884C4(game, self, index);
        const u32 block = word(game, item + 4u);
        const u32 value = word(game, item);
        retain_block(game, block);
        const u32 element = word(game, list) + index * 8u;
        const u32 old_block = word(game, element + 4u);
        put(game, element, value);
        if (block != old_block) {
            retain_block(game, block);
            release_block(game, word(game, element + 4u));
            put(game, element + 4u, block);
        }
        release_block(game, block);
    }
}

// Selects the slot for the word at +0x10 of a1, then calls virtual +0x34 (with a1) on every non-null item of that slot's
// list in the object (a0).
GT_FUNCTION(0x088898DCu, func_088898DC, Void, (Game &game, u32 self, u32 source)) {
    const u32 slots = self + 0x40u;
    Frame frame(game, 0x10u);
    func_08B1BF1C(game, slots, word(game, source + 0x10u));
    const s32 slot = s32_at(game, slots + 8u);
    if (slot < 0) {
        return;
    }
    const u32 list = self + static_cast<u32>(slot) * 12u + 0x1Cu;
    u32 begin = word(game, list);
    u32 end = word(game, list + 4u);
    for (s32 index = 0; index < (signed_of(end - begin) >> 3); ++index) {
        const u32 item = word(game, begin + static_cast<u32>(index) * 8u);
        if (item == 0u) continue;
        call_virtual(game, item, 0x34u, {item, source});
        end = word(game, list + 4u);
        begin = word(game, list);
    }
}

// Constructor of the object in a0: two vtables, an empty container at +0xC (reserved through 0x08BA9878 with 0x10) and
// a1 at +0x18.
GT_FUNCTION(0x088899D4u, func_088899D4, Void, (Game &game, u32 self, u32 owner)) {
    const u32 container = self + 0xCu;
    put(game, self, 0x08CC1950u);
    put(game, self + 8u, 0x08CC198Cu);
    put(game, self + 4u, 0u);
    put(game, self + 0xCu, 0u);
    put(game, container + 4u, 0u);
    put(game, container + 8u, 0u);
    put(game, self + 0x18u, owner);
    func_08BA9878(game, container, 0x10u);
}

// For item a1 of the object (a0): when allowed, runs virtual +0x70 with the index; otherwise counts a use in the item's
// record and posts message 0x21 with the index.
GT_FUNCTION(0x0888B88Cu, func_0888B88C, Word, (Game &game, u32 self, u32 index)) {
    Frame frame(game, 0xB0u);
    const u32 state = func_0889417C(game, word(game, self + 0xCu));
    if ((word(game, state) & 2u) != 0u && func_088DB2C8(game, word(game, self + 4u), index) != 0u) {
        put16(game, frame.at(0u), index);
        put8(game, word(game, word(game, self + 4u) + 0x618u), 0u);
        return call_virtual(game, self, 0x70u, {self, word(game, self + 4u) + 4u, frame.at(0u), 1u, 0u, 0u}).v0;
    }
    const u32 uses = word(game, self + 0x34u) + index * 432u + 0x1560u;
    put16(game, uses, u16_at(game, uses) + 1u);
    const u32 receiver = word(game, self + 0x18u);
    put(game, frame.at(8u), 0x21u);
    put(game, frame.at(0x10u), index);
    return func_088936A4(game, receiver, frame.at(8u));
}

// Creates the 0x1D8-byte object and stores it at a0[0]; a0[1] receives the static object at 0x08D75E90, built on first use.
GT_FUNCTION(0x0888ED2Cu, func_0888ED2C, Word, (Game &game, u32 out)) {
    u32 result = 0u;
    Frame frame(game, 0x10u);
    const u32 object = static_cast<u32>(func_08B62344(game, 0x1D8u));
    func_088D65DC(game, object + 0x188u);
    func_08894444(game, object + 0x190u);
    func_08893F7C(game, object + 0x198u);
    put(game, object, 0u);
    gt_libc_memset(game, object + 8u, 0u, 0x178u);
    put(game, object + 0x180u, 0u);
    put(game, object + 0x184u, 0u);
    for (u32 i = 0u; i < 4u; ++i) put(game, object + 0x1A0u + i * 4u, 0u);
    for (u32 offset = 0x1B0u; offset < 0x1D0u; offset += 8u) {
        put(game, object + offset, 0u);
        put(game, object + offset + 4u, 0u);
    }
    put(game, object + 0x1D0u, 0xFFFFFFFFu);
    put8(game, object + 0x1D4u, 0u);
    put(game, out, object);

    const u32 guard = 0x08D75E88u;
    const u32 shared = 0x08D75E90u;
    if (s8_at(game, guard) == 0 && static_cast<u32>(func_08B6441C(game, guard)) != 0u) {
        put(game, shared, 0x08CC1D18u);
        result = static_cast<u32>(func_08B64494(game, guard));
    } else {
        result = 0x08D70000u;
    }
    put(game, out + 4u, shared);
    return result;
}

// Sum of what 0x088D9FD8 and 0x088EF80C(4) answer.
GT_FUNCTION(0x0888F390u, func_0888F390, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    const u32 first = func_088D9FD8(game);
    const u32 second = func_088EF80C(game);
    return first + second;
}

// Forwards the eight register arguments to 0x0888F558 with a ninth argument of 1 on the stack.
GT_FUNCTION(0x0888FBD8u, func_0888FBD8, Void, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7)) {
    Frame frame(game, 0x20u);
    put(game, frame.at(0u), 1u);
    func_0888F558(game, a0, a1, a2, a3, a4, a5, a6, a7);
}

// Forwards the eight register arguments to 0x0888F558 with a ninth argument of 0 on the stack.
GT_FUNCTION(0x0888FBF8u, func_0888FBF8, Void, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7)) {
    Frame frame(game, 0x20u);
    put(game, frame.at(0u), 0u);
    func_0888F558(game, a0, a1, a2, a3, a4, a5, a6, a7);
}

} // namespace gt::game

GT_DECOMP(0x088865C8u, gt::game::st_088865C8::func_088865C8, gt::ReturnKind::Word);
GT_DECOMP(0x08886814u, gt::game::st_088865C8::func_08886814, gt::ReturnKind::Word);
