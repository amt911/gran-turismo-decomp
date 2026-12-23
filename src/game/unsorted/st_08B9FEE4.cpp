// Structured rewrites of functions from 08B9FEE4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B9FEE4 {

using namespace gt::game::structured;

namespace {

// The slot release shared by 0x08BA3EEC and 0x08BA68F0. The slot not selected by the byte at object+0x25 takes the
// {value, block} pair at `source`; the block it held loses a use, and the temporary use taken on the new one is dropped.
static void assign_spare_slot_432(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    u32 last_table = 0u;
    u32 last_block = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 slot = object + (1u - u8_at(rt, object + 0x25u)) * 8u + 0x14u;
        const u32 block = word(rt, source + 4u);
        const u32 value = word(rt, source);
        give(ctx, 1u);
        retain_block(rt, ctx, block);
        const u32 previous = word(rt, slot + 4u);
        give(ctx, previous);
        put(rt, slot, value);
        if (block != previous) {
            retain_block(rt, ctx, block);
            release_block(rt, ctx, word(rt, slot + 4u));
            put(rt, slot + 4u, block);
        }
        if (block == 0u || !count_down(rt, ctx, block + 4u)) return;
        call_virtual(rt, ctx, block, 8u, {block});
        if (!count_down(rt, ctx, block + 8u)) return;
        last_block = block;
        last_table = word(rt, block);
    }
    // The destroy function is a tail call, made with the frame already closed.
    give(ctx, last_table);
    tail_call(ctx, word(rt, last_table + 0xCu), {last_block});
}

} // namespace

// Constructor of the object in a0: allocates and builds a 0x14-byte item, hands it to 0x08B9D5B4 and marks the byte at +8. Returns the object.
void func_08B9FEE4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 item = call(rt, ctx, 0x08B62344u, {0x14u});
    call(rt, ctx, 0x08B9FE44u, {item});
    put(rt, item + 0x10u, 0u);
    put(rt, object, 0u);
    put(rt, object + 4u, 0u);
    put8(rt, object + 8u, 0u);
    call(rt, ctx, 0x08B9D5B4u, {object, item, 0u});
    put8(rt, object + 8u, 1u);
    give(ctx, object);
}

// Constructor of the object in a0: allocates and builds an 8-byte item, hands it to 0x08B9E774 and marks the byte at +8. Returns the object.
void func_08BA029C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 item = call(rt, ctx, 0x08B62344u, {8u});
    call(rt, ctx, 0x08BA0210u, {item});
    put(rt, item + 4u, 0u);
    put(rt, object, 0u);
    put(rt, object + 4u, 0u);
    put8(rt, object + 8u, 0u);
    call(rt, ctx, 0x08B9E774u, {object, item, 0u});
    put8(rt, object + 8u, 1u);
    give(ctx, object);
}

// Constructor of the object in a0: allocates an 8-byte node, initialises it twice over, hands it to 0x08B9E548 and marks the byte at +8.
// Returns the object.
void func_08BA0304(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 node = call(rt, ctx, 0x08B62344u, {8u});
    call(rt, ctx, 0x08BA0210u, {node});
    call(rt, ctx, 0x08BA0140u, {node});
    put(rt, node + 4u, 0u);
    put(rt, object, 0u);
    put(rt, object + 4u, 0u);
    put8(rt, object + 8u, 0u);
    call(rt, ctx, 0x08B9E548u, {object, node, 0u});
    put8(rt, object + 8u, 1u);
    give(ctx, object);
}

// Constructor of the object in a0: allocates and builds a 0x400-byte item, hands it to 0x08B9BD70 and marks the byte at +8. Returns the object.
void func_08BA3824(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 item = call(rt, ctx, 0x08B62344u, {0x400u});
    call(rt, ctx, 0x0887CDA4u, {item});
    put(rt, item + 0x3FCu, 0u);
    put(rt, object, 0u);
    put(rt, object + 4u, 0u);
    put8(rt, object + 8u, 0u);
    call(rt, ctx, 0x08B9BD70u, {object, item, 0u});
    put8(rt, object + 8u, 1u);
    give(ctx, object);
}

// Assigns the {value, shared block} pair at a1 to the spare one of the two slots of the object in a0.
void func_08BA3EEC(Runtime &rt, AllegrexContext &ctx) {
    assign_spare_slot_432(rt, ctx);
}

// Returns the static object at 0x08D7524C, building it (table, name) the first time, under the guard at 0x08D74FF0.
void func_08BA4F74(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 guard = 0x08D74FF0u;
    constexpr u32 object = 0x08D7524Cu;
    constexpr u32 name = 0x08D75258u;
    GuestFrame frame(ctx, 0x10u);
    if (s8_at(rt, guard) == 0 && call(rt, ctx, 0x08B6441Cu, {guard}) != 0u) {
        put(rt, object + 8u, 0x08CBF5C0u);
        put(rt, object + 4u, name);
        put(rt, object, 0u);
        call(rt, ctx, 0x08B64494u, {guard, name});
    }
    give(ctx, object);
}

// Updates the item at a0+8 with the word at a0+0x10; when 0x08AF7FEC then answers 0, releases the item and tail calls 0x08AF93DC
// with the handle at item+0x68.
void func_08BA616C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    u32 item = 0u;
    u32 handle = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        give(ctx, object);
        item = word(rt, object + 8u);
        if (item == 0u) return;
        call(rt, ctx, 0x08AF98F0u, {item, word(rt, object + 0x10u)});
        if (call(rt, ctx, 0x08AF7FECu, {item}) != 0u) return;
        call(rt, ctx, 0x08AF9010u, {item, 0u});
        handle = word(rt, item + 0x68u);
    }
    tail_call(ctx, 0x08AF93DCu, {word(rt, handle), handle, 0u, 0u});
}

// Transforms (x, y, z, 1) of record number a0+0x1C (0x30 bytes each) through 0x08B4A774 and writes the three results to a1.
void func_08BA62F0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 out = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const u32 table = word(rt, object + 0x10u);
    const u32 offset = word(rt, object + 0x1Cu) * 0x30u;
    const u32 record = word(rt, table + 0x30u) + offset;
    const float y = float_at(rt, record + 8u);
    const float x = float_at(rt, record + 4u);
    const float z = float_at(rt, record + 0xCu);
    const u32 transform = word(rt, object + 0xCu);
    put_float(rt, frame.at(4u), y);
    put_float(rt, frame.at(0u), x);
    put_float(rt, frame.at(8u), z);
    put_float(rt, frame.at(0xCu), 1.0f);
    give(ctx, offset);
    call(rt, ctx, 0x08B4A774u, {frame.at(0u), transform, frame.at(0u)});
    const float out_y = float_at(rt, frame.at(4u));
    const float out_z = float_at(rt, frame.at(8u));
    const float out_x = float_at(rt, frame.at(0u));
    put_float(rt, out + 4u, out_y);
    put_float(rt, out, out_x);
    put_float(rt, out + 8u, out_z);
}

// Assigns the {value, shared block} pair at a1 to the spare one of the two slots of the object in a0.
void func_08BA68F0(Runtime &rt, AllegrexContext &ctx) {
    assign_spare_slot_432(rt, ctx);
}

// Allocates a 0x20-byte block for the object held at *a0, copying its words at +0x40 / +0x44 and the word at *a1. Returns the block or 0.
void func_08BA6BA4(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 block = call(rt, ctx, 0x08AF1060u, {0x20u});
    if (block == 0u) return;
    const u32 object = word(rt, holder);
    const u32 value = word(rt, source);
    put(rt, block, 0x08CC1748u);
    put(rt, block + 4u, object);
    put(rt, block + 8u, object);
    put(rt, block + 0xCu, object);
    put(rt, block + 0x10u, word(rt, object + 0x40u));
    const u32 field_44 = word(rt, object + 0x44u);
    put(rt, block + 0x18u, 1u);
    put(rt, block + 0x14u, field_44);
    put(rt, block + 0x1Cu, value);
}

// Builds a 0x2C-byte inner object and a 0x68-byte outer one from it and the shared pointer at a0, registers them
// (0x08B97820, 0x088B0C18) and drops the three temporary shared pointers.
void func_08BA7404(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);

    const u32 inner = call(rt, ctx, 0x08B62344u, {0x2Cu});
    call(rt, ctx, 0x088B11D4u, {inner});
    put(rt, inner, 0x08CC1768u);
    put(rt, frame.at(8u), inner);

    const u32 inner_block = call(rt, ctx, 0x08B62344u, {0x10u});
    put(rt, inner_block, 0x08CC1780u);
    put(rt, inner_block + 4u, 1u);
    put(rt, inner_block + 8u, 1u);
    put(rt, inner_block + 0xCu, inner);
    put(rt, frame.at(0xCu), inner_block);
    call(rt, ctx, 0x08B8E380u, {frame.at(0xCu), inner, inner, 1u});

    const u32 held_block = word(rt, holder + 4u);
    const u32 held_value = word(rt, holder);
    put(rt, frame.at(0x14u), held_block);
    put(rt, frame.at(0x10u), held_value);
    retain_block(rt, ctx, held_block);

    const u32 outer = call(rt, ctx, 0x08B62344u, {0x68u});
    call(rt, ctx, 0x088B0418u, {outer, frame.at(0x10u), frame.at(8u)});
    put(rt, frame.at(0u), outer);

    const u32 outer_block = call(rt, ctx, 0x08B62344u, {0x10u});
    put(rt, outer_block + 4u, 1u);
    put(rt, outer_block + 0xCu, outer);
    put(rt, outer_block, 0x08CBFBF8u);
    put(rt, outer_block + 8u, 1u);
    put(rt, frame.at(4u), outer_block);
    call(rt, ctx, 0x08B97820u, {frame.at(4u), outer == 0u ? 0u : outer + 0x20u, outer, 1u});

    call(rt, ctx, 0x088B0C18u, {word(rt, frame.at(0u))});
    release_block(rt, ctx, word(rt, frame.at(4u)));
    release_block(rt, ctx, word(rt, frame.at(0x14u)));
    release_block(rt, ctx, word(rt, frame.at(0xCu)));
}

// Assigns the {value, shared block} pair at a2 to every 8-byte slot of [a0, a1), keeping the use counts.
void func_08BA9388(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0);
    const u32 end = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    for (u32 slot = first; slot != end; slot += 8u) {
        const u32 value = word(rt, source);
        const u32 previous = word(rt, slot + 4u);
        give(ctx, value);
        put(rt, slot, value);
        const u32 block = word(rt, source + 4u);
        if (block != previous) {
            retain_block(rt, ctx, block);
            release_block(rt, ctx, word(rt, slot + 4u));
            put(rt, slot + 4u, block);
        }
    }
}

} // namespace st_08B9FEE4
} // namespace gt::game

GT_DECOMP(0x08B9FEE4u, gt::game::st_08B9FEE4::func_08B9FEE4, gt::ReturnKind::Word);
GT_DECOMP(0x08BA029Cu, gt::game::st_08B9FEE4::func_08BA029C, gt::ReturnKind::Word);
GT_DECOMP(0x08BA0304u, gt::game::st_08B9FEE4::func_08BA0304, gt::ReturnKind::Word);
GT_DECOMP(0x08BA3824u, gt::game::st_08B9FEE4::func_08BA3824, gt::ReturnKind::Word);
GT_DECOMP(0x08BA3EECu, gt::game::st_08B9FEE4::func_08BA3EEC, gt::ReturnKind::Word);
GT_DECOMP(0x08BA4F74u, gt::game::st_08B9FEE4::func_08BA4F74, gt::ReturnKind::Word);
GT_DECOMP(0x08BA616Cu, gt::game::st_08B9FEE4::func_08BA616C, gt::ReturnKind::Word);
GT_DECOMP(0x08BA62F0u, gt::game::st_08B9FEE4::func_08BA62F0, gt::ReturnKind::Word);
GT_DECOMP(0x08BA68F0u, gt::game::st_08B9FEE4::func_08BA68F0, gt::ReturnKind::Word);
GT_DECOMP(0x08BA6BA4u, gt::game::st_08B9FEE4::func_08BA6BA4, gt::ReturnKind::Word);
GT_DECOMP(0x08BA7404u, gt::game::st_08B9FEE4::func_08BA7404, gt::ReturnKind::Word);
GT_DECOMP(0x08BA9388u, gt::game::st_08B9FEE4::func_08BA9388, gt::ReturnKind::Word);
