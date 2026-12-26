// Structured rewrites of functions from 0888062C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0888.hpp"
#include "gt/functions/0889.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0888062C {

using namespace gt::game::structured;

// Clears the busy bit (bit 1 of +0x38) of the object at self+0xC once 0x0886B120 and 0x0886BAEC answer 0; then, if the hook at
// its +0x30 is ready, asks `item` (virtual +0x24) and hands the result to the hook's virtual +0xC. a0 = self, a1 = item.
void func_0888062C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 item = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 object = word(rt, self + 0xCu);
    const u32 flags = word(rt, object + 0x38u);
    const u32 target = word(rt, self + 8u);
    if (bit_field(flags, 1, 1) != 0u) {
        if (call(rt, ctx, 0x0886B120u, {target}) != 0u) return;
        if (call(rt, ctx, 0x0886BAECu, {target}) != 0u) return;
        put(rt, object + 0x38u, with_bit_field(word(rt, object + 0x38u), 0u, 1, 1));
    }
    const u32 table = word(rt, self + 0xCu);
    const u32 hook = word(rt, table + 0x30u);
    give(ctx, table);
    if (hook == 0u) return;
    if (call(rt, ctx, 0x088FC080u, {hook}) == 0u) return;
    const u32 result = call_virtual(rt, ctx, item, 0x24u, {item});
    const u32 found = call(rt, ctx, 0x0886B038u, {word(rt, self + 8u), 0u});
    if (result == 0u || found == 0u) return;
    call(rt, ctx, 0x08887074u, {frame.at(0u), found});
    const u32 owner = word(rt, self + 0xCu);
    const u32 receiver = word(rt, owner + 0x30u);
    call_virtual(rt, ctx, receiver, 0xCu, {receiver, result, owner + 0x20u, frame.at(0u)});
    put(rt, frame.at(0u), 0x08CBF428u);
    give(ctx, 0x08CBF428u);
}

// Adds to the position (three floats at a0) an offset of half the float at +0x1C0 of the 184-byte row `index` (negated when
// `flag` is set), turned into a vector by 0x08B4CA94 / 0x08B4BAF8. a0 = self, a1 = table, a2 = index, a3 = flag byte.
void func_0888233C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 table = argument(ctx, 1);
    const u32 index = argument(ctx, 2);
    const u32 flag = argument(ctx, 3) & 0xFFu;
    GuestFrame frame(ctx, 0x40u);
    const u32 entry = table + index * 36u;
    call(rt, ctx, 0x08BA5174u, {self, entry + 0x46Cu});
    const u32 row = table + index * 184u;
    const float scale = flag != 0u ? -0.5f : 0.5f;
    const float half = scale * float_at(rt, row + 0x1C0u);
    const float field_45C = float_at(rt, entry + 0x45Cu);
    const float field_458 = float_at(rt, entry + 0x458u);
    const float field_460 = float_at(rt, entry + 0x460u);
    put_float(rt, frame.at(0u), half);
    put(rt, frame.at(4u), 0u);
    put(rt, frame.at(8u), 0u);
    put(rt, frame.at(0xCu), 0u);
    call(rt, ctx, 0x08B4CA94u, {frame.at(0x10u)}, {field_458, field_460, field_45C});
    call(rt, ctx, 0x08B4BAF8u, {frame.at(0x10u), frame.at(0u)});
    const float offset_x = float_at(rt, frame.at(0u));
    const float x = float_at(rt, self);
    const float offset_y = float_at(rt, frame.at(4u));
    const float y = float_at(rt, self + 4u);
    const float z = float_at(rt, self + 8u);
    const float offset_z = float_at(rt, frame.at(8u));
    put_float(rt, self, x + offset_x);
    put_float(rt, self + 8u, z + offset_z);
    put_float(rt, self + 4u, y + offset_y);
}

// Drops the shared pointer at +0x4C/+0x50 and, when the handle at +0x16F0 is not negative, returns it to the object
// 0x0886B080(context) gives (virtual +0x24) and sets it to -1. a0 = self, a1 = context.
void func_08882854(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 context = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 block = word(rt, self + 0x50u);
    put(rt, self + 0x4Cu, 0u);
    put(rt, self + 0x50u, 0u);
    release_block(rt, ctx, block);
    const s32 handle = s32_at(rt, self + 0x16F0u);
    give(ctx, static_cast<u32>(handle));
    if (handle < 0) return;
    const u32 owner = call(rt, ctx, 0x0886B080u, {context});
    call_virtual(rt, ctx, owner, 0x24u, {owner, word(rt, self + 0x16F0u)});
    put(rt, self + 0x16F0u, 0xFFFFFFFFu);
}

// Destructor body: releases the three objects at +0x40 (virtual +0x2C), destroys the two member arrays of the part at +0x54
// (in reverse, virtual +0) and drops the shared block at +0x50 (the last destroy is a tail call). a0 = self.
void func_088845A0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    u32 block = 0u;
    u32 destroy = 0u;
    {
        GuestFrame frame(ctx, 0x20u);
        for (u32 index = 0u; index != 3u; ++index) {
            const u32 slot = self + 0x40u + index * 4u;
            const u32 owned = word(rt, slot);
            give(ctx, owned);
            if (owned != 0u) {
                call_virtual(rt, ctx, owned, 0x2Cu, {owned});
                put(rt, slot, 0u);
            }
        }
        const u32 member = self + 0x54u;
        const u32 first_array = self + 0xDCu;
        put(rt, self + 0x54u, 0x08CC2590u);
        put(rt, member + 4u, 0x08CC26B4u);
        if (first_array != 0u) {
            for (u32 element = self + 0x12Cu; element != first_array;) {
                element -= 0x14u;
                call_virtual(rt, ctx, element, 0u, {element});
            }
        }
        const u32 second_array = member + 0x18u;
        if (second_array != 0u) {
            for (u32 element = member + 0x88u; element != second_array;) {
                element -= 0x1Cu;
                call_virtual(rt, ctx, element, 0u, {element});
            }
        }
        put(rt, member, 0x08CBF428u);
        put(rt, member + 4u, 0x08CC16A0u);
        give(ctx, 0x08CBF428u);
        block = word(rt, self + 0x50u);
        if (block == 0u || !count_down(rt, ctx, block + 4u)) return;
        call_virtual(rt, ctx, block, 8u, {block});
        if (!count_down(rt, ctx, block + 8u)) return;
        const u32 table = word(rt, block);
        destroy = word(rt, table + 0xCu);
        give(ctx, table);
    }
    tail_call(ctx, destroy, {block});
}

// Clears (`set` byte 0) or sets bit `index` of the bitmap at self+0x198; setting is ignored outside [0, 0x400).
// a0 = self, a1 = index, a2 = set.
void func_08884DF4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const s32 index = signed_of(argument(ctx, 1));
    const u32 set = argument(ctx, 2) & 0xFFu;
    const u32 mask = 1u << (static_cast<u32>(index) & 31u);
    const u32 bitmap = self + 0x198u;
    const u32 address = bitmap + static_cast<u32>(index >> 5) * 4u;
    if (set == 0u) {
        const u32 cleared = word(rt, address) & ~mask;
        put(rt, address, cleared);
        give(ctx, cleared);
        return;
    }
    give(ctx, bitmap);
    if (index < 0 || index >= 0x400) return;
    const u32 updated = word(rt, address) | mask;
    give(ctx, updated);
    put(rt, address, updated);
}

// Stores `source` at self+0x40; when it is not null, creates the object at +0x44 from it, wires it up, refreshes self and
// tail-calls 0x08884EF8. a0 = self, a1 = source.
void func_088853F0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self + 0x18Cu, 0u);
        put(rt, self + 0x40u, source);
        give(ctx, source);
        if (source == 0u) return;
        const u32 created = call(rt, ctx, 0x08BA6000u, {source, 0x08884EE8u});
        put(rt, self + 0x44u, created);
        call(rt, ctx, 0x08AF93DCu, {word(rt, created), created, 0x08C89A00u, 2u});
        const u32 object = word(rt, self + 0x44u);
        put(rt, object + 4u, self + 0x50u);
        give(ctx, self + 0x50u);
        const s32 field_78 = signed_of(word(rt, self + 0x78u) << 20) >> 20;  // signed 12 bits
        call(rt, ctx, 0x08AF8FF0u, {word(rt, self + 0x44u), static_cast<u32>(field_78)});
        put(rt, self + 0x16Cu, 0u);
        call(rt, ctx, 0x08884DA0u, {self, 1u});
        call(rt, ctx, 0x0888531Cu, {self});
    }
    tail_call(ctx, 0x08884EF8u, {self});
}

// Writes to `out` the 3D point of the object: from 0x088854DC when the count at +0x7A is positive, else from the 48-byte entry
// the node at +0x48 selects (virtual +0x4C), filtered by it (virtual +0x58); zero if there is none. a0 = self, a1 = out.
void func_08885790(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 out = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const u32 point = frame.at(0u);
    if (s16_at(rt, self + 0x7Au) > 0) {
        call(rt, ctx, 0x088854DCu, {self, point, 0u});
    } else {
        const u32 node = word(rt, self + 0x48u);
        u32 index = 0u;
        if (node != 0u) index = call_virtual(rt, ctx, node, 0x4Cu, {node, 0u});
        const u32 owner = word(rt, self + 0x40u);
        u32 entry = 0u;
        if (owner != 0u) entry = word(rt, owner + 0x30u) + index * 48u;
        if (entry == 0u) {
            put(rt, out, 0u);
            put(rt, out + 8u, 0u);
            put(rt, out + 4u, 0u);
            give(ctx, owner != 0u ? 4u : 0u);
            return;
        }
        const u32 position = entry + 4u;
        const u32 x = word(rt, entry + 4u);
        const u32 z = word(rt, position + 8u);
        const u32 y = word(rt, position + 4u);
        const u32 filter = word(rt, self + 0x48u);
        put(rt, point, x);
        put(rt, point + 4u, y);
        put(rt, point + 8u, z);
        put_float(rt, point + 0xCu, 1.0f);
        give(ctx, position);
        if (filter != 0u) {
            const u32 transform = call_virtual(rt, ctx, filter, 0x58u, {filter, 0u});
            call(rt, ctx, 0x08B4A774u, {point, transform, point});
        }
    }
    call(rt, ctx, 0x08B4A774u, {point, self, point});
    const u32 y = word(rt, point + 4u);
    const u32 z = word(rt, point + 8u);
    const u32 x = word(rt, point);
    put(rt, out + 4u, y);
    put(rt, out, x);
    put(rt, out + 8u, z);
}

// Advances the double-buffered state at self+0x68 when its back slot is ready: either drops the slot's shared pointer or swaps
// the buffers and installs the new front; then clears bit 16 of +0x24 and tail-calls 0x0886BAF8. a0 = self, a1 = its argument.
void func_08885994(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 next_argument = argument(ctx, 1);
    {
        GuestFrame frame(ctx, 0x10u);
        u32 state = word(rt, self + 0x68u);
        const u32 active = u16_at(rt, state + 0x26u) & 1u;
        give(ctx, active);
        if (active == 0u) return;
        const u32 back = word(rt, state + (1u - u8_at(rt, state + 0x25u)) * 8u + 0x14u);
        give(ctx, back);
        if (back == 0u) return;
        const u32 ready = word(rt, back + 0x18u) & 1u;
        give(ctx, ready);
        if (ready == 0u) return;
        const u32 drop_only = bit_field(word(rt, back + 0x18u), 1, 1);
        if (drop_only != 0u) {
            const u32 entry = state + (1u - u8_at(rt, state + 0x25u)) * 8u + 0x10u;
            const u32 held = word(rt, entry + 8u);
            put(rt, entry + 4u, 0u);
            put(rt, entry + 8u, 0u);
            release_block(rt, ctx, held);
        } else {
            give(ctx, 0u);
            call(rt, ctx, 0x088858B0u, {self});
            call(rt, ctx, 0x08884B98u, {self});
            state = word(rt, self + 0x68u);
            put8(rt, state + 0x25u, 1u - u8_at(rt, state + 0x25u));
            state = word(rt, self + 0x68u);
            const u32 front = word(rt, state + u8_at(rt, state + 0x25u) * 8u + 0x14u);
            const u32 source = front != 0u ? word(rt, front + 8u) : 0u;
            give(ctx, front);
            call(rt, ctx, 0x088853F0u, {self, source});
        }
        state = word(rt, self + 0x68u);
        const u32 flags = with_bit_field(word(rt, state + 0x24u), 0u, 16, 1);
        put(rt, state + 0x24u, flags);
        give(ctx, flags);
    }
    tail_call(ctx, 0x0886BAF8u, {next_argument});
}

// Asks `query` (virtual +0x24) for an object and, when it and both fields +4 and +8 of self are set, tail-calls 0x0888619C with
// (self+0xC word, object, field_8, field_4). a0 = self, a1 = query.
void func_0888654C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 query = argument(ctx, 1);
    u32 target = 0u, result = 0u, field_8 = 0u, field_4 = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        field_8 = word(rt, self + 8u);
        field_4 = word(rt, self + 4u);
        result = call_virtual(rt, ctx, query, 0x24u, {query});
        if (field_8 == 0u || field_4 == 0u || result == 0u) return;
        target = word(rt, self + 0xCu);
    }
    tail_call(ctx, 0x0888619Cu, {target, result, field_8, field_4});
}

// Releases a pair: calls virtual +8 of the object at a0[0], then drops the shared block at a0[1] (its last destroy is a tail call).
void func_088875CC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    u32 block = 0u;
    u32 destroy = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 object = word(rt, self);
        if (object != 0u) call_virtual(rt, ctx, object, 8u, {object});
        block = word(rt, self + 4u);
        if (block == 0u || !count_down(rt, ctx, block + 4u)) return;
        call_virtual(rt, ctx, block, 8u, {block});
        if (!count_down(rt, ctx, block + 8u)) return;
        const u32 table = word(rt, block);
        destroy = word(rt, table + 0xCu);
        give(ctx, table);
    }
    tail_call(ctx, destroy, {block});
}

// Passes the key at a1+0x10 to 0x08B1BF1C for the list at self+0x4C, then calls virtual +0x20 (with a1) on every object of the
// vector (8-byte elements) of the list's current 12-byte record. a0 = self, a1 = context.
void func_088881C8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 context = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 list = self + 0x4Cu;
    call(rt, ctx, 0x08B1BF1Cu, {list, word(rt, context + 0x10u)});
    const s32 current = s32_at(rt, list + 8u);
    give(ctx, static_cast<u32>(current) << 4);
    if (current < 0) return;
    const u32 record = self + 0x20u + static_cast<u32>(current) * 12u;
    const u32 elements = record + 8u;
    u32 begin = word(rt, record + 8u);
    u32 end = word(rt, elements + 4u);
    for (s32 index = 0; index < (signed_of(end - begin) >> 3); ++index) {
        const u32 object = word(rt, begin + static_cast<u32>(index) * 8u);
        if (object != 0u) {
            call_virtual(rt, ctx, object, 0x20u, {object, context});
            end = word(rt, elements + 4u);
            begin = word(rt, elements);
        }
    }
    give(ctx, 0u);  // the failed `index < count` test
}

} // namespace st_0888062C
} // namespace gt::game

namespace gt::game {

using namespace structured;

// When the holder at self+0x4C accepts (virtual +0x20), submits the 0x30-byte `source` through 0x0889A968; with `flag` set,
// submits a second, partly zeroed copy of it too. a0 = self, a1 = source, a2 = flag byte.
GT_FUNCTION(0x08881E10u, func_08881E10, Void, (Game &game, u32 self, u32 source, u32 flag)) {
    Frame frame(game, 0x50u);
    const u32 holder = word(game, self + 0x4Cu);
    if (holder == 0u) return;
    const u32 accepted = call_virtual(game, holder, 0x20u, {holder}).v0;
    const u32 target = self + 0x54u;
    if (accepted == 0u) return;
    const u32 block = word(game, self + 0x4Cu) + 0x28u;
    const u32 first_mode = bit_field(word(game, self + 0x16ECu), 1, 1);
    func_0889A968(game, block, source, target, first_mode, 1u, 0u, 1u);
    if ((flag & 0xFFu) == 0u) return;
    const u32 second_mode = bit_field(word(game, self + 0x16ECu), 1, 1);
    const u32 field_10 = word(game, source + 0x10u);
    const u32 field_00 = word(game, source);
    const u32 field_24 = word(game, source + 0x24u);
    const u32 field_18 = word(game, source + 0x18u);
    const u32 field_08 = word(game, source + 8u);
    const u32 field_0C = word(game, source + 0xCu);
    const u32 byte_28 = u8_at(game, source + 0x28u);
    put(game, frame.at(0u), field_00);
    put(game, frame.at(4u), field_10);
    put(game, frame.at(8u), field_08);
    put(game, frame.at(0xCu), field_0C);
    put(game, frame.at(0x18u), field_18);
    put(game, frame.at(0x24u), field_24);
    put8(game, frame.at(0x28u), byte_28);
    put(game, frame.at(0x10u), 0u);
    put(game, frame.at(0x14u), 0u);
    put(game, frame.at(0x1Cu), 0u);
    put(game, frame.at(0x20u), 0u);
    put(game, frame.at(0x2Cu), 0u);
    func_0889A968(game, block, frame.at(0u), target, second_mode, 1u, 0u, 1u);
}

} // namespace gt::game

GT_DECOMP(0x0888062Cu, gt::game::st_0888062C::func_0888062C, gt::ReturnKind::Word);
GT_DECOMP(0x0888233Cu, gt::game::st_0888062C::func_0888233C, gt::ReturnKind::Word);
GT_DECOMP(0x08882854u, gt::game::st_0888062C::func_08882854, gt::ReturnKind::Word);
GT_DECOMP(0x088845A0u, gt::game::st_0888062C::func_088845A0, gt::ReturnKind::Word);
GT_DECOMP(0x08884DF4u, gt::game::st_0888062C::func_08884DF4, gt::ReturnKind::Word);
GT_DECOMP(0x088853F0u, gt::game::st_0888062C::func_088853F0, gt::ReturnKind::Word);
GT_DECOMP(0x08885790u, gt::game::st_0888062C::func_08885790, gt::ReturnKind::Word);
GT_DECOMP(0x08885994u, gt::game::st_0888062C::func_08885994, gt::ReturnKind::Word);
GT_DECOMP(0x0888654Cu, gt::game::st_0888062C::func_0888654C, gt::ReturnKind::Word);
GT_DECOMP(0x088875CCu, gt::game::st_0888062C::func_088875CC, gt::ReturnKind::Word);
GT_DECOMP(0x088881C8u, gt::game::st_0888062C::func_088881C8, gt::ReturnKind::Word);
