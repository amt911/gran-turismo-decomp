// Structured rewrites of functions from 08BC1DFC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/functions/08BC.hpp"
#include "gt/functions/08C7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BC1DFC {

using namespace gt::game::structured;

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

} // namespace st_08BC1DFC
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08BC1DFC;

// Drops the shared pointer held at +4 of this (a0). When that is set, the slot in the frame is filled through 0x08B93CD8 and 0x08BC1CB4,
// the pointer the slot then holds is released through 0x08B60804 (and 0x08B93554 when that count runs out), unless it is the empty string
// 0x08D75298, and +4 is cleared.
GT_FUNCTION(0x08BC1DFCu, func_08BC1DFC, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    const u32 slot = frame.at(4u);
    const u32 value = word(game, self + 4u);
    if (value == 0u) return;
    func_08B93CD8(game, slot, word(game, self + 8u), frame.at(1u));
    func_08BC1CB4(game, value, slot);
    const u32 handle = word(game, slot);
    const u32 body = handle - 0xCu;
    if (body != 0x08D75298u) {
        const u32 remaining = func_08B60804(game, handle - 4u, 0xFFFFFFFFu);
        if (signed_of(remaining) <= 0) func_08B93554(game, body);
    }
    put(game, self + 4u, 0u);
}

// Destroys the holder at a0: its vtable becomes 0x08CC5270, and an object held at +4 is moved into a temporary in the frame (through
// 0x08B93CD8 and 0x08BC1CB4) and released the same way as in 0x08BC1DFC. The vtable ends as 0x08CC5288, which is the answer.
GT_FUNCTION(0x08BC1F40u, func_08BC1F40, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    const u32 moved = frame.at(4u);
    const u32 held = word(game, self + 4u);
    put(game, self, 0x08CC5270u);
    if (held != 0u) {
        func_08B93CD8(game, moved, word(game, self + 8u), frame.at(1u));
        func_08BC1CB4(game, held, moved);
        const u32 object = word(game, moved);
        const u32 inner = object - 0xCu;
        if (inner != 0x08D75298u) {
            const u32 remaining = func_08B60804(game, object - 4u, 0xFFFFFFFFu);
            if (signed_of(remaining) <= 0) func_08B93554(game, inner);
        }
    }
    put(game, self, 0x08CC5288u);
    return 0x08CC5288u;
}

// Tears down the object at a0 and sets its vtable to 0x08CC4310 and then to its own. It releases the shared members at +0x53C, +0x38,
// +0x2C, +0x1C, +0x14 and +0xC and the pair at +0x528, and takes one use from the owner at +4. When that was the last use, the
// held block at owner+0x38 is handed on: its table's first entry is tail-called with the block and the released pointer, else
// the owner is passed to 0x08B64654.
GT_FUNCTION(0x08BC26B0u, func_08BC26B0, Void, (Game &game, u32 self)) {
    u32 owner = word(game, self + 4u);
    u32 block = 0u;
    u32 released = 0u;
    {
        Frame frame(game, 0x10u);
        put(game, self, 0x08CC4310u);
        func_08B34888(game, owner);
        if (word(game, owner + 0x2Cu) != 0u && u8_at(game, owner + 0x30u) == 0u) {
            put8(game, owner + 0x30u, 1u);
            func_08B34B2C(game, owner);
            put8(game, owner + 0x30u, 0u);
        }
        func_08B34B24(game, owner);
        func_08BBC0A0(game, self + 0x540u);
        release_block(game, word(game, self + 0x53Cu));
        const u32 pair = word(game, self + 0x52Cu);
        if (pair != 0u) {
            call_virtual(game, pair, 0u, {pair, word(game, self + 0x528u)});
            put(game, self + 0x52Cu, 0u);
            put(game, self + 0x528u, 0u);
        }
        put(game, self + 0x74u, 0x08CC5454u);
        put(game, self + 0x70u, 0x08CC5438u);
        put(game, self + 0x74u, 0x08CC4320u);
        put(game, self + 0x70u, 0x08CD7118u);
        put(game, self + 0x6Cu, 0x08CC4338u);
        put(game, self + 0x3Cu, 0x08CC4358u);
        release_block(game, word(game, self + 0x38u));
        release_block(game, word(game, self + 0x2Cu));
        release_block(game, word(game, self + 0x1Cu));
        release_block(game, word(game, self + 0x14u));
        release_block(game, word(game, self + 0xCu));
        owner = word(game, self + 4u);
        func_08B34888(game, owner);
        if (word(game, owner + 0x2Cu) != 0u) {
            const u32 uses = word(game, owner + 0x2Cu) - 1u;
            put(game, owner + 0x2Cu, uses);
            if (uses == 0u) {
                const u32 held = word(game, owner + 0x34u);
                if (held != 0u) {
                    block = word(game, owner + 0x38u);
                    released = held;
                    put(game, owner + 0x34u, 0u);
                    put(game, owner + 0x38u, 0u);
                }
                if (u8_at(game, owner + 0x30u) != 0u) func_08B34C1C(game, owner);
            }
            func_08B34B24(game, owner);
            if (released != 0u) call_virtual(game, released, 8u, {released});
            if (block == 0u) return;
        } else {
            func_08B34B24(game, owner);
            const u32 held = word(game, owner + 0x38u);
            if (held != 0u) {
                call_virtual(game, held, 0u, {held, word(game, owner + 0x34u)});
                put(game, owner + 0x38u, 0u);
                put(game, owner + 0x34u, 0u);
            }
            func_08B28BE0(game);
        }
    }
    if (block != 0u) {
        const u32 table = word(game, block);
        call_address(game, word(game, table), {block, released});
        return;
    }
    func_08B64654(game, owner);
}

// Stores a new 8-byte object (vtable 0x08CC4F50, its second part set by 0x08C7464C from the value in a2) in the slot at a1. The old
// occupant of the slot, when there was one, is released by tail-calling its vtable's +4 entry with the occupant as a0; otherwise the
// answer is 0.
GT_FUNCTION(0x08BC3AC0u, func_08BC3AC0, Word, (Game &game, u32, u32 slot, u32 source)) {
    u32 result = 0u;
    u32 previous = 0u;
    {
        Frame frame(game, 0x10u);
        const u32 object = static_cast<u32>(func_08B62344(game, 0x8u));
        put(game, object, 0x08CC4F50u);
        func_08C7464C(game, object + 4u, source);
        previous = word(game, slot);
        put(game, slot, object);
        result = previous;
    }
    if (previous == 0u) return result;
    const u32 vtable = word(game, previous);
    low_word_before(game, vtable);
    return call_address(game, word(game, vtable + 4u), {previous}).v0;
}

// Fills the record at a0 with a new 0x14-byte block: 100.0 and 1000.0 as floats at +0 and +4 and three parts set up by 0x08BC52E0,
// 0x08BC53B0, 0x08BC5480 and 0x08BC5550. The record is then initialised by 0x08BC5178 and its flag byte at +8 set. Answers the record.
GT_FUNCTION(0x08BC55DCu, func_08BC55DC, Word, (Game &game, u32 record)) {
    Frame frame(game, 0x10u);
    const u32 object = static_cast<u32>(func_08B62344(game, 0x14u));
    func_08BC52E0(game);
    put_float(game, object, 100.0f);
    func_08BC53B0(game);
    put_float(game, object + 4u, 1000.0f);
    func_08BC5480(game);
    put(game, object + 8u, 0u);
    func_08BC5550(game);
    put8(game, object + 0xCu, 0u);
    put(game, object + 0x10u, 0u);
    put(game, record, 0u);
    put(game, record + 4u, 0u);
    put8(game, record + 8u, 0u);
    func_08BC5178(game, record, object, 0u);
    put8(game, record + 8u, 1u);
    return record;
}

// Creates a 0x18-byte block (0x08B62344) for the record at a0, sets it up through 0x08BC5B70 and 0x08BC5C54 and its floats (1.0 at +0xC
// and +0x10), clears the record and wires it with 0x08BC5A08. The record's flag byte at +8 is set. Answers the record.
GT_FUNCTION(0x08BC5CE0u, func_08BC5CE0, Word, (Game &game, u32 record)) {
    Frame frame(game, 0x10u);
    const u32 block = static_cast<u32>(func_08B62344(game, 0x18u));
    func_08BC5B70(game);
    func_08BC5C54(game);
    put_float(game, block + 0x10u, 1.0f);
    put(game, block, 0u);
    put(game, block + 4u, 0u);
    put(game, block + 8u, 0u);
    put_float(game, block + 0xCu, 1.0f);
    put(game, block + 0x14u, 0u);
    put(game, record, 0u);
    put(game, record + 4u, 0u);
    put8(game, record + 8u, 0u);
    func_08BC5A08(game, record, block, 0u);
    put8(game, record + 8u, 1u);
    return record;
}

// Creates a 0x14-byte block (0x08B62344) and sets it up through 0x08BC624C, with the floats 1.0 at +0, +4 and +8 and 0.5 at +0xC. The
// record at a0 is cleared and filled by 0x08BC60E4 from the block; its flag byte at +8 is set afterwards. Answers the record.
GT_FUNCTION(0x08BC62ECu, func_08BC62EC, Word, (Game &game, u32 record)) {
    Frame frame(game, 0x10u);
    const u32 block = static_cast<u32>(func_08B62344(game, 0x14u));
    func_08BC624C(game);
    put_float(game, block + 8u, 1.0f);
    put_float(game, block + 0xCu, 0.5f);
    put_float(game, block, 1.0f);
    put_float(game, block + 4u, 1.0f);
    put(game, block + 0x10u, 0u);
    put(game, record, 0u);
    put(game, record + 4u, 0u);
    put8(game, record + 8u, 0u);
    func_08BC60E4(game, record, block, 0u);
    put8(game, record + 8u, 1u);
    return record;
}

} // namespace gt::game

GT_DECOMP(0x08BC4DDCu, gt::game::st_08BC1DFC::func_08BC4DDC, gt::ReturnKind::Word);
