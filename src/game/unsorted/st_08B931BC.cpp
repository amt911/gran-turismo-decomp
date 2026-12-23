// Structured rewrites of functions from 08B931BC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B931BC {

using namespace gt::game::structured;

namespace {

// Takes one off the count at object + offset; when it drops below zero the object goes to 0x08B64654. v0 is the new count.
static void drop_reference_875(Runtime &rt, AllegrexContext &ctx, u32 object, u32 offset) {
    const u32 count = word(rt, object + offset) - 1u;
    put(rt, object + offset, count);
    give(ctx, count);
    if (count == 0xFFFFFFFFu) tail_call(ctx, 0x08B64654u, {object});
}

} // namespace

// Inserts `count` copies of the 8-byte value at `value` before `position` of the vector (begin, end, end of storage at +0, +4, +8).
// The tail moves up in place when there is room; otherwise everything goes to a new block and the old one is freed.
void func_08B931BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 vector = argument(ctx, 0);
    const u32 position = argument(ctx, 1);
    const u32 count = argument(ctx, 2);
    const u32 value = argument(ctx, 3);
    GuestFrame frame(ctx, 0x50u);
    const u32 count_slot = frame.at(0x20u);
    put(rt, count_slot, count);
    if (count == 0u) return;
    const u32 finish = word(rt, vector + 4u);
    const u32 room = static_cast<u32>(signed_of(word(rt, vector + 8u) - finish) >> 3);
    if (room >= count) {
        const u32 value_copy = frame.at(0xCu);
        const u32 value_low = word(rt, value);
        const u32 value_high = word(rt, value + 4u);
        const u32 after = static_cast<u32>(signed_of(finish - position) >> 3);
        put(rt, value_copy, value_low);
        put(rt, value_copy + 4u, value_high);
        if (count < after) {
            call(rt, ctx, 0x08B8E770u, {finish - count * 8u, finish, finish, frame.at(6u)});
            const u32 tail_start = finish - word(rt, count_slot) * 8u;
            const u32 new_finish = word(rt, vector + 4u) + word(rt, count_slot) * 8u;
            const s32 moved = signed_of(tail_start - position) >> 3;
            put(rt, vector + 4u, new_finish);
            give(ctx, new_finish);
            u32 from = tail_start;
            u32 to = finish;
            for (s32 i = 0; i < moved; ++i) {
                from -= 8u;
                const u32 low = word(rt, from);
                const u32 high = word(rt, from + 4u);
                to -= 8u;
                put(rt, to, low);
                put(rt, to + 4u, high);
                give(ctx, low);
            }
            call(rt, ctx, 0x08B92974u, {position, position + word(rt, count_slot) * 8u, value_copy});
        } else {
            call(rt, ctx, 0x08B92BF8u, {finish, count - after, value_copy, frame.at(5u)});
            const u32 added = (word(rt, count_slot) - after) * 8u;
            const u32 new_finish = word(rt, vector + 4u) + added;
            put(rt, vector + 4u, new_finish);
            give(ctx, added);
            call(rt, ctx, 0x08B92BC0u, {position, finish, new_finish, frame.at(4u)});
            put(rt, vector + 4u, word(rt, vector + 4u) + after * 8u);
            give(ctx, after * 8u);
            call(rt, ctx, 0x08B92974u, {position, finish, value_copy});
        }
        return;
    }
    const u32 start = word(rt, vector);
    const u32 size = static_cast<u32>(signed_of(finish - start) >> 3);
    const u32 size_slot = frame.at(8u);
    put(rt, size_slot, size);
    if (0x1FFFFFFFu - size < count) call(rt, ctx, 0x08B5ADDCu, {0x08C9F600u});
    // Grow by the larger of the current size and the count.
    const u32 length = size + word(rt, size < count ? count_slot : size_slot);
    u32 bytes = 0u;
    u32 block = 0u;
    u32 old_start = start;
    if (length < size || length != 0u) {
        bytes = length < size ? 0xFFFFFFF8u : length * 8u;
        block = call(rt, ctx, guest::malloc, {bytes});
        old_start = word(rt, vector);
    }
    give(ctx, block);
    const u32 copied = call(rt, ctx, 0x08B92B58u, {old_start, position, block, frame.at(3u)});
    call(rt, ctx, 0x08B92B90u, {copied, word(rt, count_slot), value, frame.at(2u)});
    const u32 inserted_end = word(rt, count_slot) * 8u + copied;
    const u32 new_finish = call(rt, ctx, 0x08B92B58u, {position, word(rt, vector + 4u), inserted_end, frame.at(1u)});
    call(rt, ctx, 0x08B8E584u, {word(rt, vector), word(rt, vector + 4u), frame.at(0u)});
    const u32 old_block = word(rt, vector);
    const u32 storage_end = block + bytes;
    give(ctx, storage_end);
    if (old_block != 0u) {
        call(rt, ctx, guest::free, {old_block});
        give(ctx, storage_end);
    }
    put(rt, vector + 8u, storage_end);
    put(rt, vector + 4u, new_finish);
    put(rt, vector, block);
}

// Runs 0x0886A804 on the object (second argument) and hands it to 0x08B64654; does nothing for a null object.
void func_08B939A8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 1);
    if (object == 0u) return;
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x0886A804u, {object});
    }
    tail_call(ctx, 0x08B64654u, {object});
}

// Copies the words (floats) of [first, last) to `to`, skipping the store while `to` is null. Returns the end of the destination.
void func_08B9A594(Runtime &rt, AllegrexContext &ctx) {
    const u32 last = argument(ctx, 1);
    u32 to = argument(ctx, 2);
    for (u32 from = argument(ctx, 0); from != last; from += 4u) {
        if (to != 0u) put(rt, to, word(rt, from));
        to += 4u;
    }
    give(ctx, to);
}

// Destructor: sets the class table, destroys the member at +4 through 0x0887C8E8, sets the base table and passes itself to 0x08B64654.
void func_08B9AE20(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, object, 0x08CBFF08u);
        call(rt, ctx, 0x0887C8E8u, {object + 4u});
        put(rt, object, 0x08CD7118u);
        give(ctx, 0x08CD7118u);
    }
    tail_call(ctx, 0x08B64654u, {object});
}

// Drops a reference of the object (second argument) counted at +0x3FC; the last one sends it to 0x08B64654.
void func_08B9B03C(Runtime &rt, AllegrexContext &ctx) {
    drop_reference_875(rt, ctx, argument(ctx, 1), 0x3FCu);
}

// Drops a reference of the object (second argument) counted at +0x10; the last one sends it to 0x08B64654.
void func_08B9B1FC(Runtime &rt, AllegrexContext &ctx) {
    drop_reference_875(rt, ctx, argument(ctx, 1), 0x10u);
}

// Drops a reference of the object (second argument) counted at +0x3EC; the last one sends it to 0x08B64654.
void func_08B9B270(Runtime &rt, AllegrexContext &ctx) {
    drop_reference_875(rt, ctx, argument(ctx, 1), 0x3ECu);
}

// Drops a reference of the object (second argument) counted at +0x10; the last one sends it to 0x08B64654.
void func_08B9B2F8(Runtime &rt, AllegrexContext &ctx) {
    drop_reference_875(rt, ctx, argument(ctx, 1), 0x10u);
}

// Drops a reference of the object (second argument) counted at +0x74; the last one sends it to 0x08B64654.
void func_08B9B354(Runtime &rt, AllegrexContext &ctx) {
    drop_reference_875(rt, ctx, argument(ctx, 1), 0x74u);
}

// Drops a reference of the object (second argument) counted at +0x1C; the last one sends it to 0x08B64654.
void func_08B9B3E4(Runtime &rt, AllegrexContext &ctx) {
    drop_reference_875(rt, ctx, argument(ctx, 1), 0x1Cu);
}

// Drops a reference of the object (second argument) counted at +0x1C; the last one sends it to 0x08B64654.
void func_08B9B458(Runtime &rt, AllegrexContext &ctx) {
    drop_reference_875(rt, ctx, argument(ctx, 1), 0x1Cu);
}

// Drops a reference of the object (second argument) counted at +0x4; the last one sends it to 0x08B64654.
void func_08B9B4CC(Runtime &rt, AllegrexContext &ctx) {
    drop_reference_875(rt, ctx, argument(ctx, 1), 0x4u);
}

} // namespace st_08B931BC
} // namespace gt::game

GT_DECOMP(0x08B931BCu, gt::game::st_08B931BC::func_08B931BC, gt::ReturnKind::Word);
GT_DECOMP(0x08B939A8u, gt::game::st_08B931BC::func_08B939A8, gt::ReturnKind::Word);
GT_DECOMP(0x08B9A594u, gt::game::st_08B931BC::func_08B9A594, gt::ReturnKind::Word);
GT_DECOMP(0x08B9AE20u, gt::game::st_08B931BC::func_08B9AE20, gt::ReturnKind::Word);
GT_DECOMP(0x08B9B03Cu, gt::game::st_08B931BC::func_08B9B03C, gt::ReturnKind::Word);
GT_DECOMP(0x08B9B1FCu, gt::game::st_08B931BC::func_08B9B1FC, gt::ReturnKind::Word);
GT_DECOMP(0x08B9B270u, gt::game::st_08B931BC::func_08B9B270, gt::ReturnKind::Word);
GT_DECOMP(0x08B9B2F8u, gt::game::st_08B931BC::func_08B9B2F8, gt::ReturnKind::Word);
GT_DECOMP(0x08B9B354u, gt::game::st_08B931BC::func_08B9B354, gt::ReturnKind::Word);
GT_DECOMP(0x08B9B3E4u, gt::game::st_08B931BC::func_08B9B3E4, gt::ReturnKind::Word);
GT_DECOMP(0x08B9B458u, gt::game::st_08B931BC::func_08B9B458, gt::ReturnKind::Word);
GT_DECOMP(0x08B9B4CCu, gt::game::st_08B931BC::func_08B9B4CC, gt::ReturnKind::Word);
