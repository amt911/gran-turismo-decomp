// Structured rewrites of functions from 0896E9F4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0896E9F4 {

using namespace gt::game::structured;

// Copy-assigns other into self after 0x089BD1E0(self): returns when other is null; copies the inner struct, node chain,
// floats, bit fields and the 0x32-byte blocks at +0x80. Arguments: self (a0), other (a1).
void func_0896E9F4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 other = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const Saved saved(rt, ctx, frame, {{18u, 0x18u}, {17u, 0x14u}, {31u, 0x2Cu}, {22u, 0x28u},
                                       {21u, 0x24u}, {20u, 0x20u}, {19u, 0x1Cu}, {16u, 0x10u}});
    call(rt, ctx, 0x089BD1E0u, {self});
    if (other == 0u) return;

    const u32 inner = self + 0x70u;
    const u32 other_inner = other + 0x70u;
    if (inner != other_inner) {
        const float w = float_at(rt, other_inner + 0xCu);
        const float x = float_at(rt, other_inner);
        const float y = float_at(rt, other_inner + 4u);
        const float z = float_at(rt, other_inner + 8u);
        put_float(rt, inner + 0xCu, w);
        put_float(rt, inner, x);
        put_float(rt, inner + 4u, y);
        put_float(rt, inner + 8u, z);
        give_float(ctx, w);
    }

    const u32 list = self + 0x84u;
    call(rt, ctx, 0x089B8BA0u, {list});
    u32 node = word(rt, other + 0x90u);
    if (node != 0u) {
        const u32 extra = word(rt, list + 0xCu);
        for (;;) {
            call(rt, ctx, 0x08A77444u, {frame.at(0u), node});
            call(rt, ctx, 0x08A0FD80u, {frame.at(4u), frame.at(0u)});
            call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
            call(rt, ctx, 0x089B8C6Cu, {list, word(rt, frame.at(4u)), extra});
            call(rt, ctx, 0x08A5B9ECu, {frame.at(4u)});
            const u32 next = word(rt, node + 0x54u);
            if (next == 0u) break;
            node = next;
        }
    }

    for (u32 offset = 0xA4u; offset <= 0xC0u; offset += 4u) {
        put(rt, self + offset, word(rt, other + offset));
    }
    const u32 c4 = word(rt, other + 0xC4u);
    const u32 c8 = word(rt, other + 0xC8u);
    put(rt, self + 0xC4u, c4);
    put(rt, self + 0xC8u, c8);
    give_float(ctx, float_of(c8));
    call(rt, ctx, 0x08B855E0u, {self + 0xCCu, other + 0xCCu});

    u32 flags = with_bit_field(word(rt, self + 0xE0u), word(rt, other + 0xE0u), 0u, 4u);
    put(rt, self + 0xE0u, flags);
    flags = with_bit_field(flags, bit_field(word(rt, other + 0xE0u), 4u, 4u), 4u, 4u);
    put(rt, self + 0xE0u, flags);
    flags = with_bit_field(flags, bit_field(word(rt, other + 0xE0u), 8u, 4u), 8u, 4u);
    put(rt, self + 0xE0u, flags);
    flags = with_bit_field(flags, bit_field(word(rt, other + 0xE0u), 12u, 1u), 12u, 1u);
    put(rt, self + 0xE0u, flags);
    flags = with_bit_field(flags, bit_field(word(rt, other + 0xE0u), 13u, 1u), 13u, 1u);
    put(rt, self + 0xE0u, flags);
    flags = with_bit_field(flags, bit_field(word(rt, other + 0xE0u), 14u, 1u), 14u, 1u);
    put(rt, self + 0xE0u, flags);
    flags = with_bit_field(flags, u16_at(rt, other + 0xE2u), 16u, 1u);
    put(rt, self + 0xE0u, flags);
    flags = with_bit_field(flags, bit_field(word(rt, other + 0xE0u), 17u, 1u), 17u, 1u);
    put(rt, self + 0xE0u, flags);

    if ((flags & 0x20000u) != 0u) {
        const u32 source = word(rt, other + 0xD0u);
        if (source != 0u) {
            u32 target = word(rt, self + 0xD0u);
            if (target == 0u) {
                target = call(rt, ctx, 0x08968FE4u);
                put(rt, self + 0xD0u, target);
            }
            const u32 current = word(rt, other + 0xD0u);
            if (target != current) {
                const float w = float_at(rt, current + 0xCu);
                const float x = float_at(rt, current);
                const float y = float_at(rt, current + 4u);
                const float z = float_at(rt, current + 8u);
                put_float(rt, target + 0xCu, w);
                put_float(rt, target, x);
                put_float(rt, target + 4u, y);
                put_float(rt, target + 8u, z);

                const float iw = float_at(rt, current + 0x1Cu);
                const float ix = float_at(rt, current + 0x10u);
                const float iy = float_at(rt, current + 0x14u);
                const float iz = float_at(rt, current + 0x18u);
                put_float(rt, target + 0x1Cu, iw);
                put_float(rt, target + 0x10u, ix);
                put_float(rt, target + 0x14u, iy);
                put_float(rt, target + 0x18u, iz);

                const float extra_float = float_at(rt, current + 0x20u);
                put_float(rt, target + 0x20u, extra_float);
                give_float(ctx, extra_float);
                call(rt, ctx, 0x08A5BAD8u, {target + 0x24u, word(rt, current + 0x24u)});
            }
            u32 tail = with_bit_field(word(rt, target + 0x28u), word(rt, current + 0x28u), 0u, 1u);
            put(rt, target + 0x28u, tail);
            tail = with_bit_field(tail, bit_field(word(rt, current + 0x28u), 1u, 1u), 1u, 1u);
            put(rt, target + 0x28u, tail);
            flags = word(rt, self + 0xE0u);
        }
    }

    const float d4 = float_at(rt, other + 0xD4u);
    const float d8 = float_at(rt, other + 0xD8u);
    const float dc = float_at(rt, other + 0xDCu);
    put_float(rt, self + 0xD4u, d4);
    put_float(rt, self + 0xD8u, d8);
    put_float(rt, self + 0xDCu, dc);
    give_float(ctx, d4);

    const u32 other_e0_first = word(rt, other + 0xE0u);
    u32 second = word(rt, self + 0xE4u);
    flags = with_bit_field(flags, bit_field(other_e0_first, 18u, 1u), 18u, 1u);
    put(rt, self + 0xE0u, flags);
    flags = with_bit_field(flags, bit_field(word(rt, other + 0xE0u), 19u, 1u), 19u, 1u);
    put(rt, self + 0xE0u, flags);
    flags = with_bit_field(flags, bit_field(word(rt, other + 0xE0u), 20u, 1u), 20u, 1u);
    put(rt, self + 0xE0u, flags);
    second = with_bit_field(second, word(rt, other + 0xE4u), 0u, 1u);
    put(rt, self + 0xE4u, second);
    second = with_bit_field(second, bit_field(word(rt, other + 0xE4u), 1u, 1u), 1u, 1u);
    second |= 4u;
    second = with_bit_field(second, 0u, 3u, 2u);
    put(rt, self + 0xE4u, second);
    flags = with_bit_field(flags, bit_field(word(rt, other + 0xE0u), 21u, 2u), 21u, 2u);
    put(rt, self + 0xE0u, flags);
    flags = with_bit_field(flags, bit_field(word(rt, other + 0xE0u), 23u, 1u), 23u, 1u);
    put(rt, self + 0xE0u, flags);
    flags = with_bit_field(flags, u8_at(rt, other + 0xE3u), 24u, 1u);
    put(rt, self + 0xE0u, flags);
    flags = with_bit_field(flags, bit_field(word(rt, other + 0xE0u), 25u, 1u), 25u, 1u);
    put(rt, self + 0xE0u, flags);

    call(rt, ctx, 0x0896890Cu, {self});
    const u32 target_block = word(rt, self + 0x80u);
    if (target_block == 0u) return;
    const u32 source_block = word(rt, other + 0x80u);
    if (source_block == 0u) {
        give(ctx, 0u);
        return;
    }
    for (u32 offset = 0u; offset < 0x30u; offset += 0x10u) {
        const u32 first = word(rt, source_block + offset);
        const u32 second_word = word(rt, source_block + offset + 4u);
        const u32 third = word(rt, source_block + offset + 8u);
        const u32 fourth = word(rt, source_block + offset + 12u);
        put(rt, target_block + offset, first);
        put(rt, target_block + offset + 4u, second_word);
        put(rt, target_block + offset + 8u, third);
        put(rt, target_block + offset + 12u, fourth);
    }
    const u32 last_half = u16_at(rt, source_block + 0x30u);
    put16(rt, target_block + 0x30u, last_half);
    give(ctx, last_half);
}

// Walks the list whose sentinel is self+0x98, comparing each node's string (word at +8, length at -0xC) with the key
// string (word at *key_holder) over the shorter length; an equal string of equal length ends the walk. Returns the node reached.
void func_08BD5D54(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 key_holder = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const Saved saved(rt, ctx, frame, {{21u, 0x24u}, {19u, 0x1Cu}, {31u, 0x28u}, {20u, 0x20u},
                                       {18u, 0x18u}, {17u, 0x14u}, {16u, 0x10u}});
    const u32 sentinel = self + 0x98u;
    u32 node = word(rt, self + 0x98u);
    if (node == sentinel) {
        give(ctx, node);
        return;
    }
    const u32 key = word(rt, key_holder);
    for (;;) {
        const u32 value = word(rt, node + 8u);
        const u32 value_length = word(rt, value - 0xCu);
        put(rt, frame.at(0u), value_length);
        const u32 key_length = word(rt, key - 0xCu);
        put(rt, frame.at(4u), key_length);
        const u32 shortest = key_length < value_length ? key_length : value_length;
        const u32 compared = call(rt, ctx, 0x08B36170u, {value, key, shortest});
        if (compared != 0u || value_length != key_length) {
            node = word(rt, node);
            if (node != sentinel) continue;
        } else {
            give(ctx, node);
            return;
        }
        give(ctx, node);
        return;
    }
}

// Fills the container out (a1) from the source args (a2): the source's first object is asked for its kind through
// virtual slot 0x94 (recorded with 0x08C31A00), and an iterator holder is built by virtual slot 0xA8; each item of
// the holder yields a pair of objects (flag 0 in sp+4, flag 1 in sp+0) appended through 0x08C34248.
void func_08C34358(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 1), args = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    const Saved saved(rt, ctx, frame, {{18u, 0x18u}, {17u, 0x14u}, {31u, 0x2Cu}, {22u, 0x28u},
                                       {21u, 0x24u}, {20u, 0x20u}, {19u, 0x1Cu}, {16u, 0x10u}});
    const u32 flag1_slot = frame.at(0u), flag0_slot = frame.at(4u);
    const u32 iterator_slot = frame.at(8u), holder_slot = frame.at(0xCu);
    constexpr u32 kNull = 0x08CB30B8u, kIterNull = 0x08CB3150u;

    u32 source = word(rt, args);
    if (source == 0u) call(rt, ctx, 0x08A5BB7Cu, {kNull});
    const u32 kind = call_virtual(rt, ctx, source, 0x94u, {source});
    call(rt, ctx, 0x08C31A00u, {out, kind});

    source = word(rt, args);
    if (source == 0u) call(rt, ctx, 0x08A5BB7Cu, {kNull});
    call_virtual(rt, ctx, source, 0xA8u, {iterator_slot, source});

    for (;;) {
        u32 holder = word(rt, iterator_slot);
        if (holder == 0u) call(rt, ctx, 0x08A5BB7Cu, {kIterNull});
        const u32 cursor = word(rt, holder + 0x14u);
        if (call_virtual(rt, ctx, cursor, 8u, {cursor}) == 0u) break;
        const u32 next_cursor = word(rt, holder + 0x14u);
        call_virtual(rt, ctx, next_cursor, 0xCu, {next_cursor});
        holder = word(rt, iterator_slot);
        if (holder == 0u) call(rt, ctx, 0x08A5BB7Cu, {kIterNull});
        const u32 item = word(rt, holder + 0x14u);
        call(rt, ctx, 0x08A76ABCu, {holder_slot, item + 4u});

        for (u32 flag = 0u; flag < 2u; ++flag) {
            const u32 target = flag == 0u ? flag0_slot : flag1_slot;
            const u32 object = word(rt, holder_slot);
            if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {kNull});
            call_virtual(rt, ctx, object, 0x84u, {target, object, flag});
            call(rt, ctx, 0x08C34248u, {out, target});
            call(rt, ctx, 0x08A5B9ECu, {target});
        }
        call(rt, ctx, 0x08A5B9ECu, {holder_slot});
    }
    call(rt, ctx, 0x08A5B9ECu, {iterator_slot});
}

// Copies the object described by source into self: primary at source+0 points at the vtable, its sub-object at +0xC
// goes through 0x08C786B4(self + 8, sub); then the secondary at source+4 and its word at source+8 fill self. v0 = secondary.
void func_08C7978C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const Saved saved(rt, ctx, frame, {{17u, 4u}, {16u, 0u}, {31u, 8u}});
    const u32 primary = word(rt, source);
    const u32 source_sub = word(rt, source + 0xCu);
    const u32 primary_displacement = word(rt, primary - 0xCu);
    put(rt, self, primary);
    put(rt, self + primary_displacement, source_sub);
    call(rt, ctx, 0x08C786B4u, {self + 8u, source_sub});
    const u32 secondary = word(rt, source + 4u);
    const u32 last = word(rt, source + 8u);
    const u32 displacement = word(rt, secondary - 0xCu);
    put(rt, self, secondary);
    put(rt, self + 4u, 0u);
    put(rt, self + displacement, last);
    give(ctx, secondary);
}

} // namespace st_0896E9F4
} // namespace gt::game

GT_DECOMP(0x0896E9F4u, gt::game::st_0896E9F4::func_0896E9F4, gt::ReturnKind::Word);
GT_DECOMP(0x08BD5D54u, gt::game::st_0896E9F4::func_08BD5D54, gt::ReturnKind::Word);
GT_DECOMP(0x08C34358u, gt::game::st_0896E9F4::func_08C34358, gt::ReturnKind::Word);
GT_DECOMP(0x08C7978Cu, gt::game::st_0896E9F4::func_08C7978C, gt::ReturnKind::Word);
