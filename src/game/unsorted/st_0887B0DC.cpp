// Structured rewrites of functions from 0887B0DC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0887.hpp"
#include "gt/functions/0888.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0887B0DC {

using namespace gt::game::structured;

namespace {

// Gives up one use of a shared block as release_block does, but leaves the destroy step to the caller (a tail call):
// true when that step is due.
static bool release_until_destroy_313(Runtime &rt, AllegrexContext &ctx, u32 block) {
    if (block == 0u || !count_down(rt, ctx, block + 4u)) return false;
    call_virtual(rt, ctx, block, 8u, {block});
    return count_down(rt, ctx, block + 8u);
}

// The destroy step (virtual +0xC) as a tail call; v0 holds the table of the block when it starts.
static void tail_destroy_313(Runtime &rt, AllegrexContext &ctx, u32 block) {
    const u32 table = word(rt, block);
    give(ctx, table);
    tail_call(ctx, word(rt, table + 0xCu), {block});
}

} // namespace

// Releases the shared block at +0x54 of `self` (clearing +0x50 / +0x54), then the block held by the entry of the table at
// +0x58 that the byte at +0x25 of the table picks.
void func_0887D3BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    u32 held = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 block = word(rt, self + 0x54u);
        put(rt, self + 0x50u, 0u);
        put(rt, self + 0x54u, 0u);
        release_block(rt, ctx, block);
        const u32 table = word(rt, self + 0x58u);
        const u32 offset = u8_at(rt, table + 0x25u) * 8u + 0x10u;
        const u32 entry = table + offset;
        held = word(rt, entry + 8u);
        put(rt, entry + 4u, 0u);
        put(rt, entry + 8u, 0u);
        give(ctx, offset);
        if (!release_until_destroy_313(rt, ctx, held)) return;
    }
    tail_destroy_313(rt, ctx, held);
}

// Runs 0x0887D3BC on `self`, then releases the shared blocks at +0x5C and +0x54.
void func_0887D4EC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    u32 second = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x0887D3BCu, {self});
        release_block(rt, ctx, word(rt, self + 0x5Cu));
        second = word(rt, self + 0x54u);
        if (!release_until_destroy_313(rt, ctx, second)) return;
    }
    tail_destroy_313(rt, ctx, second);
}

// Destructor of `self`: the owned objects at +4 / +8 (virtual +0x2C), 0x08880874, then the shared blocks at +0x34, +0x18
// and +0x10.
void func_088809E8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    u32 last = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        for (u32 offset = 4u; offset <= 8u; offset += 4u) {
            const u32 owned = word(rt, self + offset);
            if (owned == 0u) continue;
            call_virtual(rt, ctx, owned, 0x2Cu, {owned});
            put(rt, self + offset, 0u);
        }
        call(rt, ctx, 0x08880874u, {self});
        release_block(rt, ctx, word(rt, self + 0x34u));
        const u32 block = word(rt, self + 0x18u);
        give(ctx, 0x08CBF368u);
        put(rt, self + 0x20u, 0x08CBF368u);
        release_block(rt, ctx, block);
        last = word(rt, self + 0x10u);
        if (!release_until_destroy_313(rt, ctx, last)) return;
    }
    tail_destroy_313(rt, ctx, last);
}

} // namespace st_0887B0DC
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_0887B0DC;

// Lets go of the helper at +4 and the object at +0 of `self`. With bit 30 of +0x24 set, also releases the +0xC entries
// (stride 0x38 from +0x2C), clears the count, +0x10, +0x14 and the bit.
GT_FUNCTION(0x0887B0DCu, func_0887B0DC, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 helper = word(game, self + 4u);
    if (helper != 0u) {
        call_virtual(game, helper, 0x18u, {helper});
        const u32 remaining = word(game, self + 4u);
        if (remaining != 0u) call_virtual(game, remaining, 4u, {remaining});
        put(game, self + 4u, 0u);
    }
    const u32 object = word(game, self);
    if (object != 0u) {
        call_virtual(game, object, 0x6Cu, {object});
        const u32 remaining = word(game, self);
        if (remaining != 0u) call_virtual(game, remaining, 4u, {remaining});
        put(game, self, 0u);
    }
    if (bit_field(word(game, self + 0x24u), 30u, 1u) == 0u) {
        return 0u;
    }
    if (s32_at(game, self + 0xCu) > 0) {
        s32 index = 0;
        u32 entry = self + 0x2Cu;
        do {
            func_0887B060(game, entry);
            ++index;
            entry += 0x38u;
        } while (index < s32_at(game, self + 0xCu));
    }
    put(game, self + 0x14u, 0u);
    put(game, self + 0x10u, 0u);
    const u32 flags = word(game, self + 0x24u);
    put(game, self + 0xCu, 0u);
    const u32 cleared = with_bit_field(flags, 0u, 30u, 1u);
    put(game, self + 0x24u, cleared);
    return cleared;
}

// Tears down `self`: 0x0887B0DC, then its 24 entries of 0x38 bytes (from +0x2C), last first, with their buffer at +0x10.
GT_FUNCTION(0x0887B37Cu, func_0887B37C, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    func_0887B0DC(game, self);
    const u32 begin = self + 0x2Cu;
    const u32 end = self + 0x56Cu;
    if (begin == 0u || begin == end) return;
    u32 entry = end;
    for (u32 left = 0x18u; left != 0u; --left) {
        entry -= 0x38u;
        func_08B8ED98(game, entry + 0x1Cu);
        const u32 first = word(game, entry + 0x10u);
        const u32 last = word(game, entry + 0x14u);
        func_08B8FE44(game, first, last, frame.at(0u));
        const u32 buffer = word(game, entry + 0x10u);
        if (buffer != 0u) gt_libc_free(game, buffer);
        func_08B8ED98(game, entry);
    }
}

// Runs the object's virtual +0x28 with `value`; when it reports 0, tail-calls 0x0887C2F8(owner+4, object, value).
GT_FUNCTION(0x0887C4C4u, func_0887C4C4, Word, (Game &game, u32 owner, u32 object, u32 value)) {
    u32 result = 0u;
    u32 member = 0u;
    {
        Frame frame(game, 0x10u);
        if ((result = call_virtual(game, object, 0x28u, {object, value}).v0) != 0u) return result;
        member = word(game, owner + 4u);
    }
    return func_0887C2F8(game, member, object, value);
}

// Destructor of a node (vtable 0x08CBFE88, link at +4): destroys the node linked at +8, clears the link, sets the base
// vtable and tail-calls 0x08B64654.
GT_FUNCTION(0x0887C538u, func_0887C538, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        put(game, self, 0x08CBFE88u);
        const u32 next = word(game, self + 8u);
        if (next != 0u) {
            call_virtual(game, next, 0u, {next, word(game, self + 4u)});
            put(game, self + 8u, 0u);
            put(game, self + 4u, 0u);
        }
        put(game, self, 0x08CBFEB0u);
    }
    func_08B64654(game, self);
}

// Initialises `self`: a new 0x28-byte list object at +0x58, a new shared block owning it at +0x5C (bound through
// 0x08B8E380) and `value` (a1) at +0x60.
GT_FUNCTION(0x0887DE44u, func_0887DE44, Void, (Game &game, u32 self, u32 value)) {
    Frame frame(game, 0x20u);
    put(game, self + 0x50u, 0u);
    put(game, self + 0x54u, 0u);
    const u32 list = static_cast<u32>(func_08B62344(game, 0x28u));
    put(game, list, 0x08CC0F88u);
    put(game, list + 4u, 0u);
    put(game, list + 8u, 0u);
    for (u32 i = 0u; i < 2u; ++i) put(game, list + 0xCu + i * 4u, 0x08D752A4u);
    for (u32 i = 0u; i < 2u; ++i) {
        put(game, list + 0x14u + i * 8u, 0u);
        put(game, list + 0x18u + i * 8u, 0u);
    }
    put8(game, list + 0x24u, 0u);
    put8(game, list + 0x25u, 0u);
    put(game, list + 0x24u, with_bit_field(word(game, list + 0x24u), 0u, 16u, 1u));
    put(game, self + 0x58u, list);
    const u32 block = static_cast<u32>(func_08B62344(game, 0x10u));
    put(game, block + 4u, 1u);
    put(game, block + 0xCu, list);
    put(game, block, 0x08CC0FC8u);
    put(game, block + 8u, 1u);
    put(game, self + 0x5Cu, block);
    func_08B8E380(game, self + 0x5Cu, list, list, 1u);
    put(game, self + 0x60u, value);
}

// Calls 0x08882B20(self, source->field_74) and returns self.
GT_FUNCTION(0x0887ED1Cu, func_0887ED1C, Word, (Game &game, u32 self, u32 source, u32 a2)) {
    Frame frame(game, 0x10u);
    func_08882B20(game, self, word(game, source + 0x74u), a2);
    return self;
}

// Replaces listener `which` (0 or 1) in the block at owner+0xC by `listener` (may be 0): the old one gets virtual +0x2C;
// the new one gives the handle to store (+0x18), which is then given its kind, owner and name, and tail-called at +0x28.
GT_FUNCTION(0x08880468u, func_08880468, Word, (Game &game, u32 owner, u32 which, u32 listener)) {
    u32 result = 0u;
    u32 current = 0u;
    u32 table = 0u;
    {
        Frame frame(game, 0x10u);
        if (which != 0u && which != 1u) {
            return 1u;
        }
        const u32 slot = which == 0u ? 4u : 8u;
        const u32 kind = which == 0u ? 0x7u : 0xFu;
        const u32 name = which == 0u ? 0x08BA4D20u : 0x08BA4D28u;
        u32 block = word(game, owner + 0xCu);
        const u32 old = word(game, block + slot);
        if (old != 0u) {
            const u32 old_table = word(game, old);
            low_word_before(game, old_table);
            call_address(game, word(game, old_table + 0x2Cu), {old});
            block = word(game, owner + 0xCu);
            put(game, block + slot, 0u);
        }
        result = block;
        if (listener == 0u) return result;
        const u32 target_block = word(game, owner + 0xCu);
        const u32 handle = call_virtual(game, listener, 0x18u, {listener}).v0;
        put(game, target_block + slot, handle);
        block = word(game, owner + 0xCu);
        const u32 added = word(game, block + slot);
        if (added == 0u) {
            return block;
        }
        const u32 added_table = word(game, added);
        const u32 set_kind = word(game, added_table + 8u);
        const u32 kind_value = func_0887BD94(game, kind);
        call_address(game, set_kind, {added, kind_value});
        current = word(game, word(game, owner + 0xCu) + slot);
        call_virtual(game, current, 0x14u, {current, owner});
        block = word(game, owner + 0xCu);
        current = word(game, block + slot);
        call_virtual(game, current, 0x18u, {current, name, block});
        current = word(game, word(game, owner + 0xCu) + slot);
        table = word(game, current);
        low_word_before(game, table);
        table = word(game, table + 0x28u);
    }
    return call_address(game, table, {current}).v0;
}

// Tail-calls 0x08880760(self->field_C, self->field_8, value).
GT_FUNCTION(0x088807F8u, func_088807F8, Void, (Game &game, u32 self, u32 value)) {
    func_08880760(game, word(game, self + 0xCu), word(game, self + 8u), value);
}

// Destructor of a node (vtable 0x08CC12A0, link at +0xC): destroys the node linked at +0x10, clears the link, sets the
// base vtable and tail-calls 0x08B64654.
GT_FUNCTION(0x08880808u, func_08880808, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        put(game, self, 0x08CC12A0u);
        const u32 next = word(game, self + 0x10u);
        if (next != 0u) {
            call_virtual(game, next, 0u, {next, word(game, self + 0xCu)});
            put(game, self + 0x10u, 0u);
            put(game, self + 0xCu, 0u);
        }
        put(game, self, 0x08CBF428u);
    }
    func_08B64654(game, self);
}

} // namespace gt::game

GT_DECOMP(0x0887D3BCu, gt::game::st_0887B0DC::func_0887D3BC, gt::ReturnKind::Word);
GT_DECOMP(0x0887D4ECu, gt::game::st_0887B0DC::func_0887D4EC, gt::ReturnKind::Word);
GT_DECOMP(0x088809E8u, gt::game::st_0887B0DC::func_088809E8, gt::ReturnKind::Word);
