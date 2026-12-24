// Structured rewrites of functions from 08BE241C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BE241C {

using namespace gt::game::structured;

namespace {

// Words +4 to +0x1C of a record: all are read before any is written. Returns the word read at +4.
static u32 copy_record_head_661(Runtime &rt, u32 destination, u32 source) {
    u32 fields[7];
    for (u32 i = 0u; i < 7u; ++i) fields[i] = word(rt, source + 4u + i * 4u);
    for (u32 i = 0u; i < 7u; ++i) put(rt, destination + 4u + i * 4u, fields[i]);
    return fields[0];
}

} // namespace

// Deleting destructor of the object: releases its shared blocks and its string, moving the vtable down the class chain,
// drops one weak use of the block at +0x24 and frees the object with 0x08B64654.
void func_08BE241C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    put(rt, object, 0x08CC6868u);
    give(ctx, 0x08CC6868u);
    release_block(rt, ctx, word(rt, object + 0x84u));
    release_block(rt, ctx, word(rt, object + 0x7Cu));
    release_block(rt, ctx, word(rt, object + 0x74u));
    const u32 text = word(rt, object + 0x50u);
    const u32 header = text - 0xCu;
    give(ctx, 0x08D75298u);  // the header of the shared empty string, which is never released
    if (header != 0x08D75298u && signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) {
        call(rt, ctx, 0x08B93554u, {header, frame.at(0u)});
    }
    release_block(rt, ctx, word(rt, object + 0x4Cu));
    release_block(rt, ctx, word(rt, object + 0x44u));
    release_block(rt, ctx, word(rt, object + 0x3Cu));
    put(rt, object, 0x08CC6888u);
    give(ctx, 0x08CC6888u);
    release_block(rt, ctx, word(rt, object + 0x2Cu));
    const u32 weak_block = word(rt, object + 0x24u);
    if (weak_block != 0u && count_down(rt, ctx, weak_block + 8u)) call_virtual(rt, ctx, weak_block, 0xCu, {weak_block});
    put(rt, object, 0x08CC3000u);
    give(ctx, 0x08CC3000u);
    call(rt, ctx, 0x08B64654u, {object});
}

// Takes a node of at least `size` bytes (rounded up to `alignment`) with an aligned start from the list at list+4,
// splitting it with 0x08BE3BD0 as needed, and moves it to the list at list+8. Returns the node, or 0.
void func_08BE3C80(Runtime &rt, AllegrexContext &ctx) {
    const u32 list = argument(ctx, 0);
    const u32 alignment_mask = argument(ctx, 2) - 1u;
    const u32 size = (alignment_mask + argument(ctx, 1)) & ~alignment_mask;
    GuestFrame frame(ctx, 0x20u);
    for (u32 node = word(rt, list + 4u); node != 0u; node = word(rt, node + 8u)) {
        u32 capacity = word(rt, node + 0x18u);
        if (capacity < size) continue;
        const u32 start = word(rt, node + 0x14u);
        const u32 padding = ((alignment_mask + start) & ~alignment_mask) - start;
        if (capacity < size + padding) continue;
        if (padding != 0u) {
            if (call(rt, ctx, 0x08BE3BD0u, {list, node, padding}) == 0u) break;
            capacity = word(rt, node + 0x18u);
        }
        if (size != capacity) {
            node = call(rt, ctx, 0x08BE3BD0u, {list, node, size});
            if (node == 0u) break;
        }
        const u32 previous = word(rt, node + 4u);
        if (previous != 0u) {
            put(rt, previous + 8u, word(rt, node + 8u));
        } else {
            const u32 head_slot = word(rt, node);
            put(rt, head_slot, word(rt, node + 8u));
        }
        const u32 next = word(rt, node + 8u);
        if (next != 0u) put(rt, next + 4u, word(rt, node + 4u));
        put(rt, node, list + 8u);
        put(rt, node + 4u, 0u);
        put(rt, node + 8u, word(rt, list + 8u));
        const u32 used_head = word(rt, list + 8u);
        if (used_head != 0u) put(rt, used_head + 4u, node);
        put(rt, list + 8u, node);
        give(ctx, node);
        return;
    }
    give(ctx, 0u);
}

// Destroys and frees the record at object+0xC, if any: its three members, then the shared block at record+4.
void func_08BE46A8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    u32 record;
    {
        GuestFrame frame(ctx, 0x10u);
        record = word(rt, object + 0xCu);
        if (record == 0u) return;
        call(rt, ctx, 0x08BE427Cu, {record + 0x98u});
        call(rt, ctx, 0x08B28BE0u, {record + 0x6Cu});
        call(rt, ctx, 0x08B2C3BCu, {record + 8u});
        release_block(rt, ctx, word(rt, record + 4u));
    }
    tail_call(ctx, 0x08B64654u, {record});
}

// Fills `count` 0x30-byte records at `destination` with copies of the one record at `source`, with vtable 0x08CCDE00.
void func_08BE6674(Runtime &rt, AllegrexContext &ctx) {
    u32 destination = argument(ctx, 0);
    const u32 count = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    give(ctx, 0x08CD0000u);  // the high half of the vtable address
    if (count == 0u) return;
    u32 done = 0u;
    do {
        ++done;
        if (destination != 0u) {
            const u32 first_field = copy_record_head_661(rt, destination, source);
            put(rt, destination, 0x08CCDE00u);
            for (u32 offset = 0x20u; offset < 0x30u; offset += 4u) put(rt, destination + offset, word(rt, source + offset));
            give(ctx, first_field);
        }
        destination += 0x30u;
    } while (count != done);
}

// Copy-constructs the 0x28-byte records of [first, end) into `destination`, with vtable 0x08CCE6E0. Returns the end of
// the destination.
void func_08BE6BD4(Runtime &rt, AllegrexContext &ctx) {
    u32 source = argument(ctx, 0);
    const u32 end = argument(ctx, 1);
    u32 destination = argument(ctx, 2);
    if (source != end) {
        do {
            if (destination != 0u) {
                copy_record_head_661(rt, destination, source);
                const u32 field_20 = word(rt, source + 0x20u), field_24 = word(rt, source + 0x24u);
                put(rt, destination, 0x08CCE6E0u);
                put(rt, destination + 0x20u, field_20);
                put(rt, destination + 0x24u, field_24);
            }
            source += 0x28u;
            destination += 0x28u;
        } while (source != end);
    }
    give(ctx, destination);
}

// Fills `count` 0x28-byte records at `destination` with copies of the one record at `source`, with vtable 0x08CCE6E0.
void func_08BE6D44(Runtime &rt, AllegrexContext &ctx) {
    u32 destination = argument(ctx, 0);
    const u32 count = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    give(ctx, 0x08CD0000u);  // the high half of the vtable address
    if (count == 0u) return;
    u32 done = 0u;
    do {
        ++done;
        if (destination != 0u) {
            const u32 first_field = copy_record_head_661(rt, destination, source);
            const u32 field_20 = word(rt, source + 0x20u), field_24 = word(rt, source + 0x24u);
            put(rt, destination, 0x08CCE6E0u);
            put(rt, destination + 0x20u, field_20);
            put(rt, destination + 0x24u, field_24);
            give(ctx, first_field);
        }
        destination += 0x28u;
    } while (count != done);
}

// Sets the object's vtable, calls 0x08965A3C on it, then passes it to 0x08A5BC54 with 0x34 and 4.
void func_08BE72E0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, object, 0x08CC6CE0u);
        give(ctx, 0x08CC6CE0u);
        call(rt, ctx, 0x08965A3Cu, {object});
    }
    tail_call(ctx, 0x08A5BC54u, {object, 0x34u, 4u});
}

// Forwards to virtual slot 0x38 of the object as (object, a1, data, count - 1, data + 4), from a2 = count, a3 = data.
void func_08BE8C18(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 count = argument(ctx, 2);
    const u32 data = argument(ctx, 3);
    const u32 table = word(rt, object);
    const u32 target = word(rt, table + 0x38u);
    give(ctx, table);
    tail_call(ctx, target, {object, argument(ctx, 1), data, count - 1u, data + 4u});
}

// Passes a stack copy of the two floats at `source` to 0x089762F4 for the object. Returns the object.
void func_08BE90D8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const u32 x = word(rt, source), y = word(rt, source + 4u);
    put(rt, frame.at(4u), y);
    put(rt, frame.at(0u), x);
    call(rt, ctx, 0x089762F4u, {object, frame.at(0u)});
    give(ctx, object);
}

// Calls 0x08969D2C with pointers to stack copies of the two floats at a1 (first, then second).
void func_08BE9188(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const u32 x = word(rt, source), y = word(rt, source + 4u);
    put(rt, frame.at(4u), x);
    put(rt, frame.at(0u), y);
    call(rt, ctx, 0x08969D2Cu, {object, frame.at(4u), frame.at(0u), 0u, 0u});
}

// Calls 0x08969D2C with only its second pointer set, to a stack copy of the float argument.
void func_08BE91C0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const float value = float_argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0u), bits_of(value));
    call(rt, ctx, 0x08969D2Cu, {object, 0u, frame.at(0u), 0u, 0u}, {value});
}

// Calls 0x08969D2C with only its first pointer set, to a stack copy of the float argument.
void func_08BE91EC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const float value = float_argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0u), bits_of(value));
    call(rt, ctx, 0x08969D2Cu, {object, frame.at(0u), 0u, 0u, 0u}, {value});
}

} // namespace st_08BE241C
} // namespace gt::game

GT_DECOMP(0x08BE241Cu, gt::game::st_08BE241C::func_08BE241C, gt::ReturnKind::Word);
GT_DECOMP(0x08BE3C80u, gt::game::st_08BE241C::func_08BE3C80, gt::ReturnKind::Word);
GT_DECOMP(0x08BE46A8u, gt::game::st_08BE241C::func_08BE46A8, gt::ReturnKind::Word);
GT_DECOMP(0x08BE6674u, gt::game::st_08BE241C::func_08BE6674, gt::ReturnKind::Word);
GT_DECOMP(0x08BE6BD4u, gt::game::st_08BE241C::func_08BE6BD4, gt::ReturnKind::Word);
GT_DECOMP(0x08BE6D44u, gt::game::st_08BE241C::func_08BE6D44, gt::ReturnKind::Word);
GT_DECOMP(0x08BE72E0u, gt::game::st_08BE241C::func_08BE72E0, gt::ReturnKind::Word);
GT_DECOMP(0x08BE8C18u, gt::game::st_08BE241C::func_08BE8C18, gt::ReturnKind::Word);
GT_DECOMP(0x08BE90D8u, gt::game::st_08BE241C::func_08BE90D8, gt::ReturnKind::Word);
GT_DECOMP(0x08BE9188u, gt::game::st_08BE241C::func_08BE9188, gt::ReturnKind::Word);
GT_DECOMP(0x08BE91C0u, gt::game::st_08BE241C::func_08BE91C0, gt::ReturnKind::Word);
GT_DECOMP(0x08BE91ECu, gt::game::st_08BE241C::func_08BE91EC, gt::ReturnKind::Word);
