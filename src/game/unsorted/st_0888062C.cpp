// Structured rewrites of functions from 0888062C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0886.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/functions/0888.hpp"
#include "gt/functions/0889.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0888062C {

using namespace gt::game::structured;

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

namespace gt::game {

using namespace structured;
using namespace st_0888062C;

// Clears the busy bit (bit 1 of +0x38) of the object at self+0xC once 0x0886B120 and 0x0886BAEC answer 0; then, if the hook at
// its +0x30 is ready, asks `item` (virtual +0x24) and hands the result to the hook's virtual +0xC. a0 = self, a1 = item.
GT_FUNCTION(0x0888062Cu, func_0888062C, Word, (Game &game, u32 self, u32 item)) {
    u32 returned = 0u;
    Frame frame(game, 0x30u);
    const u32 object = word(game, self + 0xCu);
    const u32 flags = word(game, object + 0x38u);
    const u32 target = word(game, self + 8u);
    if (bit_field(flags, 1, 1) != 0u) {
        if ((returned = func_0886B120(game, target)) != 0u) return returned;
        if ((returned = func_0886BAEC(game, target)) != 0u) return returned;
        put(game, object + 0x38u, with_bit_field(word(game, object + 0x38u), 0u, 1, 1));
    }
    const u32 table = word(game, self + 0xCu);
    const u32 hook = word(game, table + 0x30u);
    if (hook == 0u) return table;
    if ((returned = func_088FC080(game, hook)) == 0u) return returned;
    const u32 result = call_virtual(game, item, 0x24u, {item}).v0;
    const u32 found = func_0886B038(game, word(game, self + 8u), 0u);
    if (result == 0u || found == 0u) return found;
    func_08887074(game, frame.at(0u), found);
    const u32 owner = word(game, self + 0xCu);
    const u32 receiver = word(game, owner + 0x30u);
    call_virtual(game, receiver, 0xCu, {receiver, result, owner + 0x20u, frame.at(0u)});
    put(game, frame.at(0u), 0x08CBF428u);
    return 0x08CBF428u;
}

// Adds to the position (three floats at a0) an offset of half the float at +0x1C0 of the 184-byte row `index` (negated when
// `flag` is set), turned into a vector by 0x08B4CA94 / 0x08B4BAF8. a0 = self, a1 = table, a2 = index, a3 = flag byte.
GT_FUNCTION(0x0888233Cu, func_0888233C, Void, (Game &game, u32 self, u32 table, u32 index, u32 a3)) {
    const u32 flag = a3 & 0xFFu;
    Frame frame(game, 0x40u);
    const u32 entry = table + index * 36u;
    func_08BA5174(game, self, entry + 0x46Cu);
    const u32 row = table + index * 184u;
    const float scale = flag != 0u ? -0.5f : 0.5f;
    const float half = scale * float_at(game, row + 0x1C0u);
    const float field_45C = float_at(game, entry + 0x45Cu);
    const float field_458 = float_at(game, entry + 0x458u);
    const float field_460 = float_at(game, entry + 0x460u);
    put_float(game, frame.at(0u), half);
    put(game, frame.at(4u), 0u);
    put(game, frame.at(8u), 0u);
    put(game, frame.at(0xCu), 0u);
    func_08B4CA94(game, frame.at(0x10u), field_458, field_460, field_45C);
    func_08B4BAF8(game, frame.at(0x10u), frame.at(0u));
    const float offset_x = float_at(game, frame.at(0u));
    const float x = float_at(game, self);
    const float offset_y = float_at(game, frame.at(4u));
    const float y = float_at(game, self + 4u);
    const float z = float_at(game, self + 8u);
    const float offset_z = float_at(game, frame.at(8u));
    put_float(game, self, x + offset_x);
    put_float(game, self + 8u, z + offset_z);
    put_float(game, self + 4u, y + offset_y);
}

// Drops the shared pointer at +0x4C/+0x50 and, when the handle at +0x16F0 is not negative, returns it to the object
// 0x0886B080(context) gives (virtual +0x24) and sets it to -1. a0 = self, a1 = context.
GT_FUNCTION(0x08882854u, func_08882854, Void, (Game &game, u32 self, u32 context)) {
    Frame frame(game, 0x10u);
    const u32 block = word(game, self + 0x50u);
    put(game, self + 0x4Cu, 0u);
    put(game, self + 0x50u, 0u);
    release_block(game, block);
    const s32 handle = s32_at(game, self + 0x16F0u);
    if (handle < 0) return;
    const u32 owner = func_0886B080(game, context);
    call_virtual(game, owner, 0x24u, {owner, word(game, self + 0x16F0u)});
    put(game, self + 0x16F0u, 0xFFFFFFFFu);
}

// Clears (`set` byte 0) or sets bit `index` of the bitmap at self+0x198; setting is ignored outside [0, 0x400).
// a0 = self, a1 = index, a2 = set.
GT_FUNCTION(0x08884DF4u, func_08884DF4, Void, (Game &game, u32 self, s32 index, u32 a2)) {
    const u32 set = a2 & 0xFFu;
    const u32 mask = 1u << (static_cast<u32>(index) & 31u);
    const u32 bitmap = self + 0x198u;
    const u32 address = bitmap + static_cast<u32>(index >> 5) * 4u;
    if (set == 0u) {
        const u32 cleared = word(game, address) & ~mask;
        put(game, address, cleared);
        return;
    }
    if (index < 0 || index >= 0x400) return;
    const u32 updated = word(game, address) | mask;
    put(game, address, updated);
}

// Stores `source` at self+0x40; when it is not null, creates the object at +0x44 from it, wires it up, refreshes self and
// tail-calls 0x08884EF8. a0 = self, a1 = source.
GT_FUNCTION(0x088853F0u, func_088853F0, Void, (Game &game, u32 self, u32 source)) {
    {
        Frame frame(game, 0x10u);
        put(game, self + 0x18Cu, 0u);
        put(game, self + 0x40u, source);
        if (source == 0u) return;
        const u32 created = func_08BA6000(game, source, 0x08884EE8u);
        put(game, self + 0x44u, created);
        func_08AF93DC(game, word(game, created), created, 0x08C89A00u, 2u);
        const u32 object = word(game, self + 0x44u);
        put(game, object + 4u, self + 0x50u);
        const s32 field_78 = signed_of(word(game, self + 0x78u) << 20) >> 20;  // signed 12 bits
        func_08AF8FF0(game, word(game, self + 0x44u), static_cast<u32>(field_78));
        put(game, self + 0x16Cu, 0u);
        func_08884DA0(game, self, 1u);
        func_0888531C(game, self);
    }
    func_08884EF8(game, self);
}

// Writes to `out` the 3D point of the object: from 0x088854DC when the count at +0x7A is positive, else from the 48-byte entry
// the node at +0x48 selects (virtual +0x4C), filtered by it (virtual +0x58); zero if there is none. a0 = self, a1 = out.
GT_FUNCTION(0x08885790u, func_08885790, Void, (Game &game, u32 self, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 point = frame.at(0u);
    if (s16_at(game, self + 0x7Au) > 0) {
        func_088854DC(game, self, point, 0u);
    } else {
        const u32 node = word(game, self + 0x48u);
        u32 index = 0u;
        if (node != 0u) index = call_virtual(game, node, 0x4Cu, {node, 0u}).v0;
        const u32 owner = word(game, self + 0x40u);
        u32 entry = 0u;
        if (owner != 0u) entry = word(game, owner + 0x30u) + index * 48u;
        if (entry == 0u) {
            put(game, out, 0u);
            put(game, out + 8u, 0u);
            put(game, out + 4u, 0u);
            return;
        }
        const u32 position = entry + 4u;
        const u32 x = word(game, entry + 4u);
        const u32 z = word(game, position + 8u);
        const u32 y = word(game, position + 4u);
        const u32 filter = word(game, self + 0x48u);
        put(game, point, x);
        put(game, point + 4u, y);
        put(game, point + 8u, z);
        put_float(game, point + 0xCu, 1.0f);
        if (filter != 0u) {
            const u32 transform = call_virtual(game, filter, 0x58u, {filter, 0u}).v0;
            func_08B4A774(game, point, transform, point);
        }
    }
    func_08B4A774(game, point, self, point);
    const u32 y = word(game, point + 4u);
    const u32 z = word(game, point + 8u);
    const u32 x = word(game, point);
    put(game, out + 4u, y);
    put(game, out, x);
    put(game, out + 8u, z);
}

// Advances the double-buffered state at self+0x68 when its back slot is ready: either drops the slot's shared pointer or swaps
// the buffers and installs the new front; then clears bit 16 of +0x24 and tail-calls 0x0886BAF8. a0 = self, a1 = its argument.
GT_FUNCTION(0x08885994u, func_08885994, Void, (Game &game, u32 self, u32 next_argument)) {
    {
        Frame frame(game, 0x10u);
        u32 state = word(game, self + 0x68u);
        const u32 active = u16_at(game, state + 0x26u) & 1u;
        if (active == 0u) return;
        const u32 back = word(game, state + (1u - u8_at(game, state + 0x25u)) * 8u + 0x14u);
        if (back == 0u) return;
        const u32 ready = word(game, back + 0x18u) & 1u;
        if (ready == 0u) return;
        const u32 drop_only = bit_field(word(game, back + 0x18u), 1, 1);
        if (drop_only != 0u) {
            const u32 entry = state + (1u - u8_at(game, state + 0x25u)) * 8u + 0x10u;
            const u32 held = word(game, entry + 8u);
            put(game, entry + 4u, 0u);
            put(game, entry + 8u, 0u);
            release_block(game, held);
        } else {
            func_088858B0(game, self);
            func_08884B98(game, self);
            state = word(game, self + 0x68u);
            put8(game, state + 0x25u, 1u - u8_at(game, state + 0x25u));
            state = word(game, self + 0x68u);
            const u32 front = word(game, state + u8_at(game, state + 0x25u) * 8u + 0x14u);
            const u32 source = front != 0u ? word(game, front + 8u) : 0u;
            func_088853F0(game, self, source);
        }
        state = word(game, self + 0x68u);
        const u32 flags = with_bit_field(word(game, state + 0x24u), 0u, 16, 1);
        put(game, state + 0x24u, flags);
    }
    func_0886BAF8(game, next_argument);
}

// Asks `query` (virtual +0x24) for an object and, when it and both fields +4 and +8 of self are set, tail-calls 0x0888619C with
// (self+0xC word, object, field_8, field_4). a0 = self, a1 = query.
GT_FUNCTION(0x0888654Cu, func_0888654C, Void, (Game &game, u32 self, u32 query)) {
    u32 target = 0u, result = 0u, field_8 = 0u, field_4 = 0u;
    {
        Frame frame(game, 0x10u);
        field_8 = word(game, self + 8u);
        field_4 = word(game, self + 4u);
        result = call_virtual(game, query, 0x24u, {query}).v0;
        if (field_8 == 0u || field_4 == 0u || result == 0u) return;
        target = word(game, self + 0xCu);
    }
    func_0888619C(game, target, result, field_8, field_4);
}

// Releases a pair: calls virtual +8 of the object at a0[0], then drops the shared block at a0[1] (its last destroy is a tail call).
GT_FUNCTION(0x088875CCu, func_088875CC, Void, (Game &game, u32 self)) {
    u32 block = 0u;
    u32 destroy = 0u;
    {
        Frame frame(game, 0x10u);
        const u32 object = word(game, self);
        if (object != 0u) call_virtual(game, object, 8u, {object});
        block = word(game, self + 4u);
        if (block == 0u || !count_down(game, block + 4u)) return;
        call_virtual(game, block, 8u, {block});
        if (!count_down(game, block + 8u)) return;
        const u32 table = word(game, block);
        destroy = word(game, table + 0xCu);
    }
    call_address(game, destroy, {block});
}

// Passes the key at a1+0x10 to 0x08B1BF1C for the list at self+0x4C, then calls virtual +0x20 (with a1) on every object of the
// vector (8-byte elements) of the list's current 12-byte record. a0 = self, a1 = context.
GT_FUNCTION(0x088881C8u, func_088881C8, Void, (Game &game, u32 self, u32 context)) {
    Frame frame(game, 0x10u);
    const u32 list = self + 0x4Cu;
    func_08B1BF1C(game, list, word(game, context + 0x10u));
    const s32 current = s32_at(game, list + 8u);
    if (current < 0) return;
    const u32 record = self + 0x20u + static_cast<u32>(current) * 12u;
    const u32 elements = record + 8u;
    u32 begin = word(game, record + 8u);
    u32 end = word(game, elements + 4u);
    for (s32 index = 0; index < (signed_of(end - begin) >> 3); ++index) {
        const u32 object = word(game, begin + static_cast<u32>(index) * 8u);
        if (object != 0u) {
            call_virtual(game, object, 0x20u, {object, context});
            end = word(game, elements + 4u);
            begin = word(game, elements);
        }
    }
      // the failed `index < count` test
}

} // namespace gt::game

GT_DECOMP(0x088845A0u, gt::game::st_0888062C::func_088845A0, gt::ReturnKind::Word);
