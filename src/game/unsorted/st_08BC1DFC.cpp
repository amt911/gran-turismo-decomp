// Structured rewrites of functions from 08BC1DFC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BC1DFC {

using namespace gt::game::structured;

// Drops the shared pointer held at +4 of this (a0). When that is set, the slot in the frame is filled through 0x08B93CD8 and 0x08BC1CB4,
// the pointer the slot then holds is released through 0x08B60804 (and 0x08B93554 when that count runs out), unless it is the empty string
// 0x08D75298, and +4 is cleared.
void func_08BC1DFC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 slot = frame.at(4u);
    const u32 value = word(rt, self + 4u);
    if (value == 0u) return;
    call(rt, ctx, 0x08B93CD8u, {slot, word(rt, self + 8u), frame.at(1u)});
    call(rt, ctx, 0x08BC1CB4u, {value, slot});
    const u32 handle = word(rt, slot);
    const u32 body = handle - 0xCu;
    give(ctx, 0x08D75298u);
    if (body != 0x08D75298u) {
        const u32 remaining = call(rt, ctx, 0x08B60804u, {handle - 4u, 0xFFFFFFFFu});
        if (signed_of(remaining) <= 0) call(rt, ctx, 0x08B93554u, {body, frame.at(0u)});
    }
    put(rt, self + 4u, 0u);
}

// Destroys the holder at a0: its vtable becomes 0x08CC5270, and an object held at +4 is moved into a temporary in the frame (through
// 0x08B93CD8 and 0x08BC1CB4) and released the same way as in 0x08BC1DFC. The vtable ends as 0x08CC5288, which is the answer.
void func_08BC1F40(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 moved = frame.at(4u);
    const u32 held = word(rt, self + 4u);
    put(rt, self, 0x08CC5270u);
    if (held != 0u) {
        call(rt, ctx, 0x08B93CD8u, {moved, word(rt, self + 8u), frame.at(1u)});
        call(rt, ctx, 0x08BC1CB4u, {held, moved});
        const u32 object = word(rt, moved);
        const u32 inner = object - 0xCu;
        if (inner != 0x08D75298u) {
            const u32 remaining = call(rt, ctx, 0x08B60804u, {object - 4u, 0xFFFFFFFFu});
            if (signed_of(remaining) <= 0) call(rt, ctx, 0x08B93554u, {inner, frame.at(0u)});
        }
    }
    give(ctx, 0x08CC5288u);
    put(rt, self, 0x08CC5288u);
}

// Tears down the object at a0 and sets its vtable to 0x08CC4310 and then to its own. It releases the shared members at +0x53C, +0x38,
// +0x2C, +0x1C, +0x14 and +0xC and the pair at +0x528, and takes one use from the owner at +4. When that was the last use, the
// held block at owner+0x38 is handed on: its table's first entry is tail-called with the block and the released pointer, else
// the owner is passed to 0x08B64654.
void func_08BC26B0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    u32 owner = word(rt, self + 4u);
    u32 block = 0u;
    u32 released = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CC4310u);
        call(rt, ctx, 0x08B34888u, {owner});
        if (word(rt, owner + 0x2Cu) != 0u && u8_at(rt, owner + 0x30u) == 0u) {
            put8(rt, owner + 0x30u, 1u);
            call(rt, ctx, 0x08B34B2Cu, {owner});
            put8(rt, owner + 0x30u, 0u);
        }
        call(rt, ctx, 0x08B34B24u, {owner});
        call(rt, ctx, 0x08BBC0A0u, {self + 0x540u});
        release_block(rt, ctx, word(rt, self + 0x53Cu));
        const u32 pair = word(rt, self + 0x52Cu);
        if (pair != 0u) {
            call_virtual(rt, ctx, pair, 0u, {pair, word(rt, self + 0x528u)});
            put(rt, self + 0x52Cu, 0u);
            put(rt, self + 0x528u, 0u);
        }
        put(rt, self + 0x74u, 0x08CC5454u);
        put(rt, self + 0x70u, 0x08CC5438u);
        put(rt, self + 0x74u, 0x08CC4320u);
        put(rt, self + 0x70u, 0x08CD7118u);
        put(rt, self + 0x6Cu, 0x08CC4338u);
        put(rt, self + 0x3Cu, 0x08CC4358u);
        release_block(rt, ctx, word(rt, self + 0x38u));
        release_block(rt, ctx, word(rt, self + 0x2Cu));
        release_block(rt, ctx, word(rt, self + 0x1Cu));
        release_block(rt, ctx, word(rt, self + 0x14u));
        release_block(rt, ctx, word(rt, self + 0xCu));
        owner = word(rt, self + 4u);
        call(rt, ctx, 0x08B34888u, {owner});
        if (word(rt, owner + 0x2Cu) != 0u) {
            const u32 uses = word(rt, owner + 0x2Cu) - 1u;
            put(rt, owner + 0x2Cu, uses);
            if (uses == 0u) {
                const u32 held = word(rt, owner + 0x34u);
                if (held != 0u) {
                    block = word(rt, owner + 0x38u);
                    released = held;
                    put(rt, owner + 0x34u, 0u);
                    put(rt, owner + 0x38u, 0u);
                }
                if (u8_at(rt, owner + 0x30u) != 0u) call(rt, ctx, 0x08B34C1Cu, {owner});
            }
            call(rt, ctx, 0x08B34B24u, {owner});
            if (released != 0u) call_virtual(rt, ctx, released, 8u, {released});
            if (block == 0u) return;
        } else {
            call(rt, ctx, 0x08B34B24u, {owner});
            const u32 held = word(rt, owner + 0x38u);
            if (held != 0u) {
                call_virtual(rt, ctx, held, 0u, {held, word(rt, owner + 0x34u)});
                put(rt, owner + 0x38u, 0u);
                put(rt, owner + 0x34u, 0u);
            }
            call(rt, ctx, 0x08B28BE0u, {owner});
        }
    }
    if (block != 0u) {
        const u32 table = word(rt, block);
        give(ctx, table);
        tail_call(ctx, word(rt, table), {block, released});
        return;
    }
    tail_call(ctx, 0x08B64654u, {owner});
}

// Stores a new 8-byte object (vtable 0x08CC4F50, its second part set by 0x08C7464C from the value in a2) in the slot at a1. The old
// occupant of the slot, when there was one, is released by tail-calling its vtable's +4 entry with the occupant as a0; otherwise the
// answer is 0.
void func_08BC3AC0(Runtime &rt, AllegrexContext &ctx) {
    const u32 slot = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    u32 previous = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 object = call(rt, ctx, 0x08B62344u, {0x8u});
        put(rt, object, 0x08CC4F50u);
        call(rt, ctx, 0x08C7464Cu, {object + 4u, source});
        previous = word(rt, slot);
        put(rt, slot, object);
        give(ctx, previous);
    }
    if (previous == 0u) return;
    const u32 vtable = word(rt, previous);
    give(ctx, vtable);
    tail_call(ctx, word(rt, vtable + 4u), {previous});
}

// Stores the arguments a2 to t3 where the callee 0x08BC4D2C reads its stack arguments, calls it with (this, a1), and keeps its answer
// at +0 of this, a1 at +4 and a zero byte at +8. Answers the callee's result.
void func_08BC4DDC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    put(rt, frame.at(0x18u), argument(ctx, 2));
    put(rt, frame.at(0x1Cu), argument(ctx, 3));
    put(rt, frame.at(0x20u), argument(ctx, 4));
    put(rt, frame.at(0x24u), argument(ctx, 5));
    put(rt, frame.at(0x28u), argument(ctx, 6));
    put(rt, frame.at(0x2Cu), argument(ctx, 7));
    const u32 answer = call(rt, ctx, 0x08BC4D2Cu, {self, value});
    put(rt, self, answer);
    put(rt, self + 4u, value);
    put8(rt, self + 8u, 0u);
}

// Fills the record at a0 with a new 0x14-byte block: 100.0 and 1000.0 as floats at +0 and +4 and three parts set up by 0x08BC52E0,
// 0x08BC53B0, 0x08BC5480 and 0x08BC5550. The record is then initialised by 0x08BC5178 and its flag byte at +8 set. Answers the record.
void func_08BC55DC(Runtime &rt, AllegrexContext &ctx) {
    const u32 record = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 object = call(rt, ctx, 0x08B62344u, {0x14u});
    call(rt, ctx, 0x08BC52E0u, {object});
    put_float(rt, object, 100.0f);
    call(rt, ctx, 0x08BC53B0u, {object + 4u});
    put_float(rt, object + 4u, 1000.0f);
    call(rt, ctx, 0x08BC5480u, {object + 8u});
    put(rt, object + 8u, 0u);
    call(rt, ctx, 0x08BC5550u, {object + 0xCu});
    put8(rt, object + 0xCu, 0u);
    put(rt, object + 0x10u, 0u);
    put(rt, record, 0u);
    put(rt, record + 4u, 0u);
    put8(rt, record + 8u, 0u);
    call(rt, ctx, 0x08BC5178u, {record, object, 0u});
    put8(rt, record + 8u, 1u);
    give(ctx, record);
}

// Creates a 0x18-byte block (0x08B62344) for the record at a0, sets it up through 0x08BC5B70 and 0x08BC5C54 and its floats (1.0 at +0xC
// and +0x10), clears the record and wires it with 0x08BC5A08. The record's flag byte at +8 is set. Answers the record.
void func_08BC5CE0(Runtime &rt, AllegrexContext &ctx) {
    const u32 record = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 block = call(rt, ctx, 0x08B62344u, {0x18u});
    call(rt, ctx, 0x08BC5B70u, {block});
    call(rt, ctx, 0x08BC5C54u, {block + 0x10u});
    put_float(rt, block + 0x10u, 1.0f);
    put(rt, block, 0u);
    put(rt, block + 4u, 0u);
    put(rt, block + 8u, 0u);
    put_float(rt, block + 0xCu, 1.0f);
    put(rt, block + 0x14u, 0u);
    put(rt, record, 0u);
    put(rt, record + 4u, 0u);
    put8(rt, record + 8u, 0u);
    call(rt, ctx, 0x08BC5A08u, {record, block, 0u});
    put8(rt, record + 8u, 1u);
    give(ctx, record);
}

// Creates a 0x14-byte block (0x08B62344) and sets it up through 0x08BC624C, with the floats 1.0 at +0, +4 and +8 and 0.5 at +0xC. The
// record at a0 is cleared and filled by 0x08BC60E4 from the block; its flag byte at +8 is set afterwards. Answers the record.
void func_08BC62EC(Runtime &rt, AllegrexContext &ctx) {
    const u32 record = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 block = call(rt, ctx, 0x08B62344u, {0x14u});
    call(rt, ctx, 0x08BC624Cu, {block});
    put_float(rt, block + 8u, 1.0f);
    put_float(rt, block + 0xCu, 0.5f);
    put_float(rt, block, 1.0f);
    put_float(rt, block + 4u, 1.0f);
    put(rt, block + 0x10u, 0u);
    put(rt, record, 0u);
    put(rt, record + 4u, 0u);
    put8(rt, record + 8u, 0u);
    call(rt, ctx, 0x08BC60E4u, {record, block, 0u});
    put8(rt, record + 8u, 1u);
    give(ctx, record);
}

} // namespace st_08BC1DFC
} // namespace gt::game

GT_DECOMP(0x08BC1DFCu, gt::game::st_08BC1DFC::func_08BC1DFC, gt::ReturnKind::Word);
GT_DECOMP(0x08BC1F40u, gt::game::st_08BC1DFC::func_08BC1F40, gt::ReturnKind::Word);
GT_DECOMP(0x08BC26B0u, gt::game::st_08BC1DFC::func_08BC26B0, gt::ReturnKind::Word);
GT_DECOMP(0x08BC3AC0u, gt::game::st_08BC1DFC::func_08BC3AC0, gt::ReturnKind::Word);
GT_DECOMP(0x08BC4DDCu, gt::game::st_08BC1DFC::func_08BC4DDC, gt::ReturnKind::Word);
GT_DECOMP(0x08BC55DCu, gt::game::st_08BC1DFC::func_08BC55DC, gt::ReturnKind::Word);
GT_DECOMP(0x08BC5CE0u, gt::game::st_08BC1DFC::func_08BC5CE0, gt::ReturnKind::Word);
GT_DECOMP(0x08BC62ECu, gt::game::st_08BC1DFC::func_08BC62EC, gt::ReturnKind::Word);
