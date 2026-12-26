// Structured rewrites of functions from 08B9FEE4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0887.hpp"
#include "gt/functions/088B.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/game/typed.hpp"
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

// Assigns the {value, shared block} pair at a1 to the spare one of the two slots of the object in a0.
void func_08BA68F0(Runtime &rt, AllegrexContext &ctx) {
    assign_spare_slot_432(rt, ctx);
}

} // namespace st_08B9FEE4
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08B9FEE4;

// Constructor of the object in a0: allocates and builds a 0x14-byte item, hands it to 0x08B9D5B4 and marks the byte at +8. Returns the object.
GT_FUNCTION(0x08B9FEE4u, func_08B9FEE4, Word, (Game &game, u32 object)) {
    Frame frame(game, 0x10u);
    const u32 item = static_cast<u32>(func_08B62344(game, 0x14u));
    func_08B9FE44(game);
    put(game, item + 0x10u, 0u);
    put(game, object, 0u);
    put(game, object + 4u, 0u);
    put8(game, object + 8u, 0u);
    func_08B9D5B4(game, object, item, 0u);
    put8(game, object + 8u, 1u);
    return object;
}

// Constructor of the object in a0: allocates and builds an 8-byte item, hands it to 0x08B9E774 and marks the byte at +8. Returns the object.
GT_FUNCTION(0x08BA029Cu, func_08BA029C, Word, (Game &game, u32 object)) {
    Frame frame(game, 0x10u);
    const u32 item = static_cast<u32>(func_08B62344(game, 8u));
    func_08BA0210(game);
    put(game, item + 4u, 0u);
    put(game, object, 0u);
    put(game, object + 4u, 0u);
    put8(game, object + 8u, 0u);
    func_08B9E774(game, object, item, 0u);
    put8(game, object + 8u, 1u);
    return object;
}

// Constructor of the object in a0: allocates an 8-byte node, initialises it twice over, hands it to 0x08B9E548 and marks the byte at +8.
// Returns the object.
GT_FUNCTION(0x08BA0304u, func_08BA0304, Word, (Game &game, u32 object)) {
    Frame frame(game, 0x10u);
    const u32 node = static_cast<u32>(func_08B62344(game, 8u));
    func_08BA0210(game);
    func_08BA0140(game);
    put(game, node + 4u, 0u);
    put(game, object, 0u);
    put(game, object + 4u, 0u);
    put8(game, object + 8u, 0u);
    func_08B9E548(game, object, node, 0u);
    put8(game, object + 8u, 1u);
    return object;
}

// Constructor of the object in a0: allocates and builds a 0x400-byte item, hands it to 0x08B9BD70 and marks the byte at +8. Returns the object.
GT_FUNCTION(0x08BA3824u, func_08BA3824, Word, (Game &game, u32 object)) {
    Frame frame(game, 0x10u);
    const u32 item = static_cast<u32>(func_08B62344(game, 0x400u));
    func_0887CDA4(game, item);
    put(game, item + 0x3FCu, 0u);
    put(game, object, 0u);
    put(game, object + 4u, 0u);
    put8(game, object + 8u, 0u);
    func_08B9BD70(game, object, item, 0u);
    put8(game, object + 8u, 1u);
    return object;
}

// Returns the static object at 0x08D7524C, building it (table, name) the first time, under the guard at 0x08D74FF0.
GT_FUNCTION(0x08BA4F74u, func_08BA4F74, Word, (Game &game)) {
    constexpr u32 guard = 0x08D74FF0u;
    constexpr u32 object = 0x08D7524Cu;
    constexpr u32 name = 0x08D75258u;
    Frame frame(game, 0x10u);
    if (s8_at(game, guard) == 0 && static_cast<u32>(func_08B6441C(game, guard)) != 0u) {
        put(game, object + 8u, 0x08CBF5C0u);
        put(game, object + 4u, name);
        put(game, object, 0u);
        func_08B64494(game, guard);
    }
    return object;
}

// Updates the item at a0+8 with the word at a0+0x10; when 0x08AF7FEC then answers 0, releases the item and tail calls 0x08AF93DC
// with the handle at item+0x68.
GT_FUNCTION(0x08BA616Cu, func_08BA616C, Void, (Game &game, u32 object)) {
    u32 item = 0u;
    u32 handle = 0u;
    {
        Frame frame(game, 0x10u);
        item = word(game, object + 8u);
        if (item == 0u) return;
        func_08AF98F0(game, item, word(game, object + 0x10u));
        if (func_08AF7FEC(game, item) != 0u) return;
        func_08AF9010(game, item);
        handle = word(game, item + 0x68u);
    }
    func_08AF93DC(game, word(game, handle), handle, 0u, 0u);
}

// Transforms (x, y, z, 1) of record number a0+0x1C (0x30 bytes each) through 0x08B4A774 and writes the three results to a1.
GT_FUNCTION(0x08BA62F0u, func_08BA62F0, Void, (Game &game, u32 object, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 table = word(game, object + 0x10u);
    const u32 offset = word(game, object + 0x1Cu) * 0x30u;
    const u32 record = word(game, table + 0x30u) + offset;
    const float y = float_at(game, record + 8u);
    const float x = float_at(game, record + 4u);
    const float z = float_at(game, record + 0xCu);
    const u32 transform = word(game, object + 0xCu);
    put_float(game, frame.at(4u), y);
    put_float(game, frame.at(0u), x);
    put_float(game, frame.at(8u), z);
    put_float(game, frame.at(0xCu), 1.0f);
    func_08B4A774(game, frame.at(0u), transform, frame.at(0u));
    const float out_y = float_at(game, frame.at(4u));
    const float out_z = float_at(game, frame.at(8u));
    const float out_x = float_at(game, frame.at(0u));
    put_float(game, out + 4u, out_y);
    put_float(game, out, out_x);
    put_float(game, out + 8u, out_z);
}

// Allocates a 0x20-byte block for the object held at *a0, copying its words at +0x40 / +0x44 and the word at *a1. Returns the block or 0.
GT_FUNCTION(0x08BA6BA4u, func_08BA6BA4, Word, (Game &game, u32 holder, u32 source)) {
    Frame frame(game, 0x10u);
    const u32 block = func_08AF1060(game, 0x20u);
    if (block == 0u) return block;
    const u32 object = word(game, holder);
    const u32 value = word(game, source);
    put(game, block, 0x08CC1748u);
    put(game, block + 4u, object);
    put(game, block + 8u, object);
    put(game, block + 0xCu, object);
    put(game, block + 0x10u, word(game, object + 0x40u));
    const u32 field_44 = word(game, object + 0x44u);
    put(game, block + 0x18u, 1u);
    put(game, block + 0x14u, field_44);
    put(game, block + 0x1Cu, value);
    return block;
}

// Builds a 0x2C-byte inner object and a 0x68-byte outer one from it and the shared pointer at a0, registers them
// (0x08B97820, 0x088B0C18) and drops the three temporary shared pointers.
GT_FUNCTION(0x08BA7404u, func_08BA7404, Void, (Game &game, u32 holder)) {
    Frame frame(game, 0x30u);

    const u32 inner = static_cast<u32>(func_08B62344(game, 0x2Cu));
    func_088B11D4(game, inner);
    put(game, inner, 0x08CC1768u);
    put(game, frame.at(8u), inner);

    const u32 inner_block = static_cast<u32>(func_08B62344(game, 0x10u));
    put(game, inner_block, 0x08CC1780u);
    put(game, inner_block + 4u, 1u);
    put(game, inner_block + 8u, 1u);
    put(game, inner_block + 0xCu, inner);
    put(game, frame.at(0xCu), inner_block);
    func_08B8E380(game, frame.at(0xCu), inner, inner, 1u);

    const u32 held_block = word(game, holder + 4u);
    const u32 held_value = word(game, holder);
    put(game, frame.at(0x14u), held_block);
    put(game, frame.at(0x10u), held_value);
    retain_block(game, held_block);

    const u32 outer = static_cast<u32>(func_08B62344(game, 0x68u));
    func_088B0418(game, outer, frame.at(0x10u), frame.at(8u));
    put(game, frame.at(0u), outer);

    const u32 outer_block = static_cast<u32>(func_08B62344(game, 0x10u));
    put(game, outer_block + 4u, 1u);
    put(game, outer_block + 0xCu, outer);
    put(game, outer_block, 0x08CBFBF8u);
    put(game, outer_block + 8u, 1u);
    put(game, frame.at(4u), outer_block);
    func_08B97820(game, frame.at(4u), outer == 0u ? 0u : outer + 0x20u, outer);

    func_088B0C18(game, word(game, frame.at(0u)));
    release_block(game, word(game, frame.at(4u)));
    release_block(game, word(game, frame.at(0x14u)));
    release_block(game, word(game, frame.at(0xCu)));
}

// Assigns the {value, shared block} pair at a2 to every 8-byte slot of [a0, a1), keeping the use counts.
GT_FUNCTION(0x08BA9388u, func_08BA9388, Void, (Game &game, u32 first, u32 end, u32 source)) {
    Frame frame(game, 0x20u);
    for (u32 slot = first; slot != end; slot += 8u) {
        const u32 value = word(game, source);
        const u32 previous = word(game, slot + 4u);
        put(game, slot, value);
        const u32 block = word(game, source + 4u);
        if (block != previous) {
            retain_block(game, block);
            release_block(game, word(game, slot + 4u));
            put(game, slot + 4u, block);
        }
    }
}

} // namespace gt::game

GT_DECOMP(0x08BA68F0u, gt::game::st_08B9FEE4::func_08BA68F0, gt::ReturnKind::Word);
