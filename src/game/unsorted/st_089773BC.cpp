// Structured rewrites of functions from 089773BC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089773BC {

using namespace gt::game::structured;

namespace {

// Allocates an effect object of `size` bytes and constructs it (0x089D6378) from the effect source, its state, a word of the table at
// 0x08CDE768, the row and the two floats the frame holds at +0x18 / +0x1C.
static u32 build_effect_765(Runtime &rt, AllegrexContext &ctx, const GuestFrame &frame, u32 size, u32 table_index, u32 effect, u32 state, u32 row) {
    const float x = float_at(rt, frame.at(0x18u));
    const float y = float_at(rt, frame.at(0x1Cu));
    const u32 table_word = word(rt, 0x08CDE768u + table_index * 4u);
    const u32 object = call(rt, ctx, 0x08A5BC20u, {size, 4u});
    call(rt, ctx, 0x089D6378u, {object, effect, state, table_word, row | 0x210u, 0u}, {x, y});
    return object;
}

// Wraps the object stored in `slot` into `holder` (0x089D5E8C), hands the holder to the grid (0x0897783C) and releases it.
static void append_effect_765(Runtime &rt, AllegrexContext &ctx, u32 grid, u32 holder, u32 slot) {
    call(rt, ctx, 0x089D5E8Cu, {holder, slot});
    call(rt, ctx, 0x0897783Cu, {grid, holder});
    call(rt, ctx, guest::holder_destroy, {holder});
}

} // namespace

// Stores a byte in the two-wide byte grid at +0x154 of the object: (object, row, column, value).
void func_089773BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 grid = argument(ctx, 0);
    const u32 row = argument(ctx, 1);
    const u32 column = argument(ctx, 2);
    put8(rt, row * 2u + grid + column + 0x154u, argument(ctx, 3));
}

// Returns the unsigned word at +0x1B0 of the object as a float divided by 60.
void func_089775D8(Runtime &rt, AllegrexContext &ctx) {
    const u32 ticks = word(rt, argument(ctx, 0) + 0x1B0u);
    give(ctx, ticks);
    give_float(ctx, static_cast<float>(ticks) / 60.0f);
}

// Unless the byte at +0x1B4 of the object is set, takes the target from 0x08977260 and, when its byte at +0x6E is set, runs its
// virtual +0x16C with the float argument.
void func_0897767C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const float value = float_argument(ctx, 0);
    u32 target;
    u32 method;
    {
        GuestFrame frame(ctx, 0x20u);
        const u32 busy = u8_at(rt, self + 0x1B4u);
        give(ctx, busy);
        if (busy != 0u) return;
        target = call(rt, ctx, 0x08977260u, {self});
        const u32 enabled = u8_at(rt, target + 0x6Eu);
        give(ctx, enabled);
        if (enabled == 0u) return;
        const u32 table = word(rt, target);
        give(ctx, table);
        method = word(rt, table + 0x16Cu);
    }
    call(rt, ctx, method, {target}, {value});
}

// Calls 0x089776D8 with (1, 0xFFFF).
void func_08977754(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x089776D8u, {1u, 0xFFFFu});
}

// Counts the nonzero words among the four at +0x19C of the object.
void func_08977760(Runtime &rt, AllegrexContext &ctx) {
    const u32 slots = argument(ctx, 0) + 0x19Cu;
    u32 used = 0u;
    for (u32 index = 0u; index < 4u; ++index) {
        if (word(rt, slots + index * 4u) != 0u) ++used;
    }
    give(ctx, used);
}

// Unless the byte at +0x1B4 of the object is set, takes the target from 0x08977260 and, when its byte at +0x6E is set, passes it
// and the float argument to 0x089AA708.
void func_08977790(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const float value = float_argument(ctx, 0);
    u32 target;
    {
        GuestFrame frame(ctx, 0x20u);
        const u32 busy = u8_at(rt, self + 0x1B4u);
        give(ctx, busy);
        if (busy != 0u) return;
        target = call(rt, ctx, 0x08977260u, {self});
        if (u8_at(rt, target + 0x6Eu) == 0u) return;
    }
    call(rt, ctx, 0x089AA708u, {target}, {value});
}

// As 0x08977790, but through the target's virtual +0x168.
void func_089777E0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const float value = float_argument(ctx, 0);
    u32 target;
    u32 method;
    {
        GuestFrame frame(ctx, 0x20u);
        const u32 busy = u8_at(rt, self + 0x1B4u);
        give(ctx, busy);
        if (busy != 0u) return;
        target = call(rt, ctx, 0x08977260u, {self});
        const u32 enabled = u8_at(rt, target + 0x6Eu);
        give(ctx, enabled);
        if (enabled == 0u) return;
        const u32 table = word(rt, target);
        give(ctx, table);
        method = word(rt, table + 0x168u);
    }
    call(rt, ctx, method, {target}, {value});
}

// Builds a list of four float objects from the four floats 0x089772F4 reads off the source of the second argument, converts the
// list (0x08A983E8) and stores the result in the holder `out` (first argument).
void func_089795AC(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    GuestFrame frame(ctx, 0x50u);
    const u32 source_slot = frame.at(0x14u);
    const u32 result_slot = frame.at(0u);
    const u32 list_slot = frame.at(0x28u);
    call(rt, ctx, 0x08978000u, {source_slot, argument(ctx, 1)});
    const u32 source = word(rt, source_slot);
    if (source == 0u) call(rt, ctx, guest::null_object_check, {0x08CA2F94u});
    call(rt, ctx, 0x089772F4u, {source, frame.at(0x18u), frame.at(0x1Cu), frame.at(0x20u), frame.at(0x24u)});
    call(rt, ctx, 0x08A98C1Cu, {list_slot, 4u});

    for (u32 index = 0u; index < 4u; ++index) {
        const u32 list = word(rt, list_slot);
        const float number = float_at(rt, frame.at(0x18u + index * 4u));
        const u32 number_slot = frame.at(0x10u - index * 4u);
        const u32 element = word(rt, list + 0x14u) + index * 4u;
        call(rt, ctx, guest::new_float_object, {number_slot}, {number});
        if (element != number_slot) call(rt, ctx, guest::holder_reset, {element, word(rt, number_slot)});
        call(rt, ctx, guest::holder_destroy, {number_slot});
    }

    call(rt, ctx, 0x08A983E8u, {result_slot, list_slot});
    if (out != result_slot) call(rt, ctx, guest::holder_reset, {out, word(rt, result_slot)});
    call(rt, ctx, guest::holder_destroy, {result_slot});
    call(rt, ctx, guest::holder_destroy, {list_slot});
    call(rt, ctx, guest::holder_destroy, {source_slot});
}

// When the third argument is positive, takes the source of the second argument, reads a value from it with 0x089797C0 (fourth
// argument) and stores it as an integer object in the holder `out` (first argument).
void func_08979820(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const s32 count = signed_of(argument(ctx, 2));
    const u32 key = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    const u32 source_slot = frame.at(0u);
    const u32 number_slot = frame.at(4u);
    if (count <= 0) return;
    call(rt, ctx, 0x08978000u, {source_slot, argument(ctx, 1)});
    const u32 source = word(rt, source_slot);
    if (source == 0u) call(rt, ctx, guest::null_object_check, {0x08CA2F94u});
    const u32 number = call(rt, ctx, 0x089797C0u, {source, key});
    call(rt, ctx, guest::new_integer_object, {number_slot, number});
    if (out != number_slot) call(rt, ctx, guest::holder_reset, {out, word(rt, number_slot)});
    call(rt, ctx, guest::holder_destroy, {number_slot});
    call(rt, ctx, guest::holder_destroy, {source_slot});
}

// Calls 0x08979D50 on the object the global at 0x08CF4060 points to.
void func_0897A238(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08CF0000u);
    tail_call(ctx, 0x08979D50u, {word(rt, 0x08CF4060u)});
}

// Spawns the effects of one cell of the grid: (grid, row, column, effect source). The cell's current kind (0x08977904) and its
// next one (0x089773A8) pick the table words; returns 1 when an effect was added, else 0.
void func_0897C134(Runtime &rt, AllegrexContext &ctx) {
    const u32 grid = argument(ctx, 0);
    const u32 row = argument(ctx, 1);
    const u32 column = argument(ctx, 2);
    const u32 effect = argument(ctx, 3);
    GuestFrame frame(ctx, 0x60u);
    if (u8_at(rt, grid + 0x203u) != 0u && u8_at(rt, grid + 0x202u) != 0u && column == 1u) {
        give(ctx, 0u);
        return;
    }
    call(rt, ctx, 0x089AA95Cu, {effect, frame.at(0x18u), frame.at(0x1Cu)});
    const u32 state = call(rt, ctx, 0x089AAC8Cu, {effect});
    if (state == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 width = (word(rt, state + 0x138u) & 0x20u) != 0u ? 8u : 4u;
    const s32 current = signed_of(call(rt, ctx, 0x08977904u, {grid, row, column, width}));
    const s32 next = signed_of(call(rt, ctx, 0x089773A8u, {grid, row, column}));
    const u32 cell = row * 2u + grid + column + 0x14Au;

    if (current < 0) {
        if (u8_at(rt, cell) != 0u || next < 0) {
            give(ctx, 0u);
            return;
        }
        const u32 object = build_effect_765(rt, ctx, frame, 0x3Cu, column * 8u + static_cast<u32>(next), effect, state, row);
        put(rt, object, 0x08CC9888u);
        put(rt, frame.at(0u), object);
        append_effect_765(rt, ctx, grid, frame.at(0xCu), frame.at(0u));
    } else {
        u32 added = 0u;
        if (next >= 0 && current != next) {
            const u32 object = build_effect_765(rt, ctx, frame, 0x3Cu, column * 8u + static_cast<u32>(next), effect, state, row);
            put(rt, object, 0x08CC9888u);
            put(rt, frame.at(8u), object);
            append_effect_765(rt, ctx, grid, frame.at(0x14u), frame.at(8u));
            put8(rt, cell, 1u);
            added = 1u;
        }
        const u32 mark = u8_at(rt, cell);
        if (mark == 0u) {
            give(ctx, added);
            return;
        }
        const u32 object = build_effect_765(rt, ctx, frame, 0x40u, column * 8u + static_cast<u32>(current), effect, state, row);
        put(rt, object, 0x08CC9758u);
        put8(rt, object + 0x3Cu, mark < 2u ? 0u : 1u);
        put(rt, frame.at(4u), object);
        append_effect_765(rt, ctx, grid, frame.at(0x10u), frame.at(4u));
    }
    call(rt, ctx, 0x089773BCu, {grid, row, column, static_cast<u32>(current)});
    give(ctx, 1u);
}

// Calls 0x0897D580 with (1, 0xFFFF).
void func_0897D5C4(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x0897D580u, {1u, 0xFFFFu});
}

} // namespace st_089773BC
} // namespace gt::game

GT_DECOMP(0x089773BCu, gt::game::st_089773BC::func_089773BC, gt::ReturnKind::Word);
GT_DECOMP(0x089775D8u, gt::game::st_089773BC::func_089775D8, gt::ReturnKind::Float);
GT_DECOMP(0x0897767Cu, gt::game::st_089773BC::func_0897767C, gt::ReturnKind::Word);
GT_DECOMP(0x08977754u, gt::game::st_089773BC::func_08977754, gt::ReturnKind::Word);
GT_DECOMP(0x08977760u, gt::game::st_089773BC::func_08977760, gt::ReturnKind::Word);
GT_DECOMP(0x08977790u, gt::game::st_089773BC::func_08977790, gt::ReturnKind::Void);
GT_DECOMP(0x089777E0u, gt::game::st_089773BC::func_089777E0, gt::ReturnKind::Void);
GT_DECOMP(0x089795ACu, gt::game::st_089773BC::func_089795AC, gt::ReturnKind::Word);
GT_DECOMP(0x08979820u, gt::game::st_089773BC::func_08979820, gt::ReturnKind::Word);
GT_DECOMP(0x0897A238u, gt::game::st_089773BC::func_0897A238, gt::ReturnKind::Word);
GT_DECOMP(0x0897C134u, gt::game::st_089773BC::func_0897C134, gt::ReturnKind::Word);
GT_DECOMP(0x0897D5C4u, gt::game::st_089773BC::func_0897D5C4, gt::ReturnKind::Word);
