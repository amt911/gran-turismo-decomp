// Structured rewrites of functions from 088865C8 on, in address order (each was a register-style body before; same address, same behaviour).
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

// Forwards to 0x08886B00 with the words at +0xC and +8 of the object in a0, and a1 as third argument.
void func_08886DE0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08886B00u, {word(rt, object + 0xCu), word(rt, object + 8u), value});
}

// If the object (a0) has +0x40 set and bit 0 of its record's halfword +0x26 is clear: two updates, then 0x08886B00
// with a1 and the list at +0x184.
void func_08886E04(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    {
        GuestFrame frame(ctx, 0x10u);
        if (word(rt, self + 0x40u) == 0u) {
            give(ctx, 0u);
            return;
        }
        const u32 record = word(rt, self + 0x68u);
        if ((u16_at(rt, record + 0x26u) & 1u) != 0u) {
            give(ctx, 1u);
            return;
        }
        give(ctx, 0u);
        call(rt, ctx, 0x088858B0u, {self, value});
        call(rt, ctx, 0x08884B98u, {self});
    }
    tail_call(ctx, 0x08886B00u, {self, value, word(rt, self + 0x184u)});
}

// Rebuilds the object (a0) from the source (a1): resizes the shared-pointer list of the current slot to the item count
// and copies every item's {value, block} pair into it.
void func_08889628(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x40u);
    call(rt, ctx, 0x08889244u, {self, source, argument(ctx, 2)});
    const u32 source_count = word(rt, source + 0x10u);
    if (source_count == 0u) return;

    const u32 slots = self + 0x40u;
    call(rt, ctx, 0x08B1BEECu, {slots, source_count});
    const u32 slot = word(rt, slots + 4u);
    const u32 entry = self + slot * 12u + 0x10u;
    call(rt, ctx, 0x08B1C324u, {slots, slot});
    const u32 total = call(rt, ctx, 0x088884D4u, {self});

    const u32 list = entry + 0xCu;
    put(rt, frame.at(0u), 0u);  // an empty shared pointer, the fill value
    put(rt, frame.at(4u), 0u);
    const u32 end = word(rt, list + 4u);
    const u32 begin = word(rt, entry + 0xCu);
    const u32 size = static_cast<u32>(signed_of(end - begin) >> 3);
    if (total < size) {
        call(rt, ctx, 0x08BA9710u, {list, begin + total * 8u, word(rt, entry + 0x10u)});
    } else {
        call(rt, ctx, 0x08BA9DB8u, {list, word(rt, entry + 0x10u), total - size, frame.at(0u)});
    }
    release_block(rt, ctx, word(rt, frame.at(4u)));

    if (signed_of(total) <= 0) return;
    for (u32 index = 0u; index != total; ++index) {
        const u32 item = call(rt, ctx, 0x088884C4u, {self, index});
        const u32 block = word(rt, item + 4u);
        const u32 value = word(rt, item);
        retain_block(rt, ctx, block);
        const u32 element = word(rt, list) + index * 8u;
        const u32 old_block = word(rt, element + 4u);
        put(rt, element, value);
        give(ctx, element);
        if (block != old_block) {
            retain_block(rt, ctx, block);
            release_block(rt, ctx, word(rt, element + 4u));
            put(rt, element + 4u, block);
        }
        release_block(rt, ctx, block);
    }
}

// Selects the slot for the word at +0x10 of a1, then calls virtual +0x34 (with a1) on every non-null item of that slot's
// list in the object (a0).
void func_088898DC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const u32 slots = self + 0x40u;
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08B1BF1Cu, {slots, word(rt, source + 0x10u)});
    const s32 slot = s32_at(rt, slots + 8u);
    if (slot < 0) {
        give(ctx, static_cast<u32>(slot) * 16u);
        return;
    }
    const u32 list = self + static_cast<u32>(slot) * 12u + 0x1Cu;
    u32 begin = word(rt, list);
    u32 end = word(rt, list + 4u);
    for (s32 index = 0; index < (signed_of(end - begin) >> 3); ++index) {
        const u32 item = word(rt, begin + static_cast<u32>(index) * 8u);
        if (item == 0u) continue;
        call_virtual(rt, ctx, item, 0x34u, {item, source});
        end = word(rt, list + 4u);
        begin = word(rt, list);
    }
    give(ctx, 0u);
}

// Constructor of the object in a0: two vtables, an empty container at +0xC (reserved through 0x08BA9878 with 0x10) and
// a1 at +0x18.
void func_088899D4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 owner = argument(ctx, 1);
    const u32 container = self + 0xCu;
    put(rt, self, 0x08CC1950u);
    put(rt, self + 8u, 0x08CC198Cu);
    put(rt, self + 4u, 0u);
    put(rt, self + 0xCu, 0u);
    put(rt, container + 4u, 0u);
    put(rt, container + 8u, 0u);
    put(rt, self + 0x18u, owner);
    give(ctx, 0x08CC198Cu);
    tail_call(ctx, 0x08BA9878u, {container, 0x10u, container});
}

// For item a1 of the object (a0): when allowed, runs virtual +0x70 with the index; otherwise counts a use in the item's
// record and posts message 0x21 with the index.
void func_0888B88C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    GuestFrame frame(ctx, 0xB0u);
    const u32 state = call(rt, ctx, 0x0889417Cu, {word(rt, self + 0xCu)});
    if ((word(rt, state) & 2u) != 0u && call(rt, ctx, 0x088DB2C8u, {word(rt, self + 4u), index}) != 0u) {
        put16(rt, frame.at(0u), index);
        put8(rt, word(rt, word(rt, self + 4u) + 0x618u), 0u);
        call_virtual(rt, ctx, self, 0x70u, {self, word(rt, self + 4u) + 4u, frame.at(0u), 1u, 0u, 0u});
        return;
    }
    const u32 uses = word(rt, self + 0x34u) + index * 432u + 0x1560u;
    put16(rt, uses, u16_at(rt, uses) + 1u);
    const u32 receiver = word(rt, self + 0x18u);
    put(rt, frame.at(8u), 0x21u);
    put(rt, frame.at(0x10u), index);
    give(ctx, 0x21u);
    call(rt, ctx, 0x088936A4u, {receiver, frame.at(8u)});
}

// Creates the 0x1D8-byte object and stores it at a0[0]; a0[1] receives the static object at 0x08D75E90, built on first use.
void func_0888ED2C(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 object = call(rt, ctx, 0x08B62344u, {0x1D8u});
    call(rt, ctx, 0x088D65DCu, {object + 0x188u});
    call(rt, ctx, 0x08894444u, {object + 0x190u});
    call(rt, ctx, 0x08893F7Cu, {object + 0x198u});
    put(rt, object, 0u);
    call(rt, ctx, guest::memset, {object + 8u, 0u, 0x178u});
    put(rt, object + 0x180u, 0u);
    put(rt, object + 0x184u, 0u);
    for (u32 i = 0u; i < 4u; ++i) put(rt, object + 0x1A0u + i * 4u, 0u);
    for (u32 offset = 0x1B0u; offset < 0x1D0u; offset += 8u) {
        put(rt, object + offset, 0u);
        put(rt, object + offset + 4u, 0u);
    }
    put(rt, object + 0x1D0u, 0xFFFFFFFFu);
    put8(rt, object + 0x1D4u, 0u);
    put(rt, out, object);

    const u32 guard = 0x08D75E88u;
    const u32 shared = 0x08D75E90u;
    if (s8_at(rt, guard) == 0 && call(rt, ctx, 0x08B6441Cu, {guard}) != 0u) {
        put(rt, shared, 0x08CC1D18u);
        give(ctx, 0x08CC1D18u);
        call(rt, ctx, 0x08B64494u, {guard});
    } else {
        give(ctx, 0x08D70000u);
    }
    put(rt, out + 4u, shared);
}

// Sum of what 0x088D9FD8 and 0x088EF80C(4) answer.
void func_0888F390(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 first = call(rt, ctx, 0x088D9FD8u);
    const u32 second = call(rt, ctx, 0x088EF80Cu, {4u});
    give(ctx, first + second);
}

// Forwards the eight register arguments to 0x0888F558 with a ninth argument of 1 on the stack.
void func_0888FBD8(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0u), 1u);
    give(ctx, 1u);
    call(rt, ctx, 0x0888F558u,
         {argument(ctx, 0), argument(ctx, 1), argument(ctx, 2), argument(ctx, 3), argument(ctx, 4), argument(ctx, 5),
          argument(ctx, 6), argument(ctx, 7)});
}

// Forwards the eight register arguments to 0x0888F558 with a ninth argument of 0 on the stack.
void func_0888FBF8(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0u), 0u);
    call(rt, ctx, 0x0888F558u,
         {argument(ctx, 0), argument(ctx, 1), argument(ctx, 2), argument(ctx, 3), argument(ctx, 4), argument(ctx, 5),
          argument(ctx, 6), argument(ctx, 7)});
}

} // namespace st_088865C8
} // namespace gt::game

GT_DECOMP(0x088865C8u, gt::game::st_088865C8::func_088865C8, gt::ReturnKind::Word);
GT_DECOMP(0x08886814u, gt::game::st_088865C8::func_08886814, gt::ReturnKind::Word);
GT_DECOMP(0x08886DE0u, gt::game::st_088865C8::func_08886DE0, gt::ReturnKind::Word);
GT_DECOMP(0x08886E04u, gt::game::st_088865C8::func_08886E04, gt::ReturnKind::Word);
GT_DECOMP(0x08889628u, gt::game::st_088865C8::func_08889628, gt::ReturnKind::Word);
GT_DECOMP(0x088898DCu, gt::game::st_088865C8::func_088898DC, gt::ReturnKind::Word);
GT_DECOMP(0x088899D4u, gt::game::st_088865C8::func_088899D4, gt::ReturnKind::Word);
GT_DECOMP(0x0888B88Cu, gt::game::st_088865C8::func_0888B88C, gt::ReturnKind::Word);
GT_DECOMP(0x0888ED2Cu, gt::game::st_088865C8::func_0888ED2C, gt::ReturnKind::Word);
GT_DECOMP(0x0888F390u, gt::game::st_088865C8::func_0888F390, gt::ReturnKind::Word);
GT_DECOMP(0x0888FBD8u, gt::game::st_088865C8::func_0888FBD8, gt::ReturnKind::Word);
GT_DECOMP(0x0888FBF8u, gt::game::st_088865C8::func_0888FBF8, gt::ReturnKind::Word);
