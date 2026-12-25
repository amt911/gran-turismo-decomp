// Structured rewrites of functions from 0887B0DC on, in address order (each was a register-style body before; same address, same behaviour).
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

// Lets go of the helper at +4 and the object at +0 of `self`. With bit 30 of +0x24 set, also releases the +0xC entries
// (stride 0x38 from +0x2C), clears the count, +0x10, +0x14 and the bit.
void func_0887B0DC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 helper = word(rt, self + 4u);
    if (helper != 0u) {
        call_virtual(rt, ctx, helper, 0x18u, {helper});
        const u32 remaining = word(rt, self + 4u);
        if (remaining != 0u) call_virtual(rt, ctx, remaining, 4u, {remaining});
        put(rt, self + 4u, 0u);
    }
    const u32 object = word(rt, self);
    if (object != 0u) {
        call_virtual(rt, ctx, object, 0x6Cu, {object});
        const u32 remaining = word(rt, self);
        if (remaining != 0u) call_virtual(rt, ctx, remaining, 4u, {remaining});
        put(rt, self, 0u);
    }
    if (bit_field(word(rt, self + 0x24u), 30u, 1u) == 0u) {
        give(ctx, 0u);
        return;
    }
    if (s32_at(rt, self + 0xCu) > 0) {
        s32 index = 0;
        u32 entry = self + 0x2Cu;
        do {
            call(rt, ctx, 0x0887B060u, {entry});
            ++index;
            entry += 0x38u;
        } while (index < s32_at(rt, self + 0xCu));
    }
    put(rt, self + 0x14u, 0u);
    put(rt, self + 0x10u, 0u);
    const u32 flags = word(rt, self + 0x24u);
    put(rt, self + 0xCu, 0u);
    const u32 cleared = with_bit_field(flags, 0u, 30u, 1u);
    put(rt, self + 0x24u, cleared);
    give(ctx, cleared);
}

// Tears down `self`: 0x0887B0DC, then its 24 entries of 0x38 bytes (from +0x2C), last first, with their buffer at +0x10.
void func_0887B37C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x0887B0DCu, {self});
    const u32 begin = self + 0x2Cu;
    const u32 end = self + 0x56Cu;
    give(ctx, begin);
    if (begin == 0u || begin == end) return;
    u32 entry = end;
    for (u32 left = 0x18u; left != 0u; --left) {
        entry -= 0x38u;
        call(rt, ctx, 0x08B8ED98u, {entry + 0x1Cu});
        const u32 first = word(rt, entry + 0x10u);
        const u32 last = word(rt, entry + 0x14u);
        call(rt, ctx, 0x08B8FE44u, {first, last, frame.at(0u)});
        const u32 buffer = word(rt, entry + 0x10u);
        give(ctx, buffer);
        if (buffer != 0u) call(rt, ctx, guest::free, {buffer});
        call(rt, ctx, 0x08B8ED98u, {entry});
    }
}

// Runs the object's virtual +0x28 with `value`; when it reports 0, tail-calls 0x0887C2F8(owner+4, object, value).
void func_0887C4C4(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    const u32 object = argument(ctx, 1);
    const u32 value = argument(ctx, 2);
    u32 member = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        if (call_virtual(rt, ctx, object, 0x28u, {object, value}) != 0u) return;
        member = word(rt, owner + 4u);
    }
    tail_call(ctx, 0x0887C2F8u, {member, object, value});
}

// Destructor of a node (vtable 0x08CBFE88, link at +4): destroys the node linked at +8, clears the link, sets the base
// vtable and tail-calls 0x08B64654.
void func_0887C538(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CBFE88u);
        const u32 next = word(rt, self + 8u);
        if (next != 0u) {
            call_virtual(rt, ctx, next, 0u, {next, word(rt, self + 4u)});
            put(rt, self + 8u, 0u);
            put(rt, self + 4u, 0u);
        }
        give(ctx, 0x08CBFEB0u);
        put(rt, self, 0x08CBFEB0u);
    }
    tail_call(ctx, 0x08B64654u, {self});
}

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

// Initialises `self`: a new 0x28-byte list object at +0x58, a new shared block owning it at +0x5C (bound through
// 0x08B8E380) and `value` (a1) at +0x60.
void func_0887DE44(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    put(rt, self + 0x50u, 0u);
    put(rt, self + 0x54u, 0u);
    const u32 list = call(rt, ctx, 0x08B62344u, {0x28u});
    put(rt, list, 0x08CC0F88u);
    put(rt, list + 4u, 0u);
    put(rt, list + 8u, 0u);
    for (u32 i = 0u; i < 2u; ++i) put(rt, list + 0xCu + i * 4u, 0x08D752A4u);
    for (u32 i = 0u; i < 2u; ++i) {
        put(rt, list + 0x14u + i * 8u, 0u);
        put(rt, list + 0x18u + i * 8u, 0u);
    }
    put8(rt, list + 0x24u, 0u);
    put8(rt, list + 0x25u, 0u);
    put(rt, list + 0x24u, with_bit_field(word(rt, list + 0x24u), 0u, 16u, 1u));
    put(rt, self + 0x58u, list);
    const u32 block = call(rt, ctx, 0x08B62344u, {0x10u});
    put(rt, block + 4u, 1u);
    put(rt, block + 0xCu, list);
    put(rt, block, 0x08CC0FC8u);
    put(rt, block + 8u, 1u);
    put(rt, self + 0x5Cu, block);
    call(rt, ctx, 0x08B8E380u, {self + 0x5Cu, list, list, 1u});
    put(rt, self + 0x60u, value);
}

// Calls 0x08882B20(self, source->field_74) and returns self.
void func_0887ED1C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08882B20u, {self, word(rt, source + 0x74u)});
    give(ctx, self);
}

// Replaces listener `which` (0 or 1) in the block at owner+0xC by `listener` (may be 0): the old one gets virtual +0x2C;
// the new one gives the handle to store (+0x18), which is then given its kind, owner and name, and tail-called at +0x28.
void func_08880468(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    const u32 which = argument(ctx, 1);
    const u32 listener = argument(ctx, 2);
    u32 current = 0u;
    u32 table = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        if (which != 0u && which != 1u) {
            give(ctx, 1u);
            return;
        }
        const u32 slot = which == 0u ? 4u : 8u;
        const u32 kind = which == 0u ? 0x7u : 0xFu;
        const u32 name = which == 0u ? 0x08BA4D20u : 0x08BA4D28u;
        u32 block = word(rt, owner + 0xCu);
        const u32 old = word(rt, block + slot);
        if (old != 0u) {
            const u32 old_table = word(rt, old);
            give(ctx, old_table);
            call(rt, ctx, word(rt, old_table + 0x2Cu), {old});
            block = word(rt, owner + 0xCu);
            put(rt, block + slot, 0u);
        }
        give(ctx, block);
        if (listener == 0u) return;
        const u32 target_block = word(rt, owner + 0xCu);
        const u32 handle = call_virtual(rt, ctx, listener, 0x18u, {listener});
        put(rt, target_block + slot, handle);
        block = word(rt, owner + 0xCu);
        const u32 added = word(rt, block + slot);
        if (added == 0u) {
            give(ctx, block);
            return;
        }
        const u32 added_table = word(rt, added);
        const u32 set_kind = word(rt, added_table + 8u);
        give(ctx, added_table);
        const u32 kind_value = call(rt, ctx, 0x0887BD94u, {kind});
        call(rt, ctx, set_kind, {added, kind_value});
        current = word(rt, word(rt, owner + 0xCu) + slot);
        call_virtual(rt, ctx, current, 0x14u, {current, owner});
        block = word(rt, owner + 0xCu);
        current = word(rt, block + slot);
        call_virtual(rt, ctx, current, 0x18u, {current, name, block});
        current = word(rt, word(rt, owner + 0xCu) + slot);
        table = word(rt, current);
        give(ctx, table);
        table = word(rt, table + 0x28u);
    }
    tail_call(ctx, table, {current});
}

// Tail-calls 0x08880760(self->field_C, self->field_8, value).
void func_088807F8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    tail_call(ctx, 0x08880760u, {word(rt, self + 0xCu), word(rt, self + 8u), value});
}

// Destructor of a node (vtable 0x08CC12A0, link at +0xC): destroys the node linked at +0x10, clears the link, sets the
// base vtable and tail-calls 0x08B64654.
void func_08880808(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CC12A0u);
        const u32 next = word(rt, self + 0x10u);
        if (next != 0u) {
            call_virtual(rt, ctx, next, 0u, {next, word(rt, self + 0xCu)});
            put(rt, self + 0x10u, 0u);
            put(rt, self + 0xCu, 0u);
        }
        give(ctx, 0x08CBF428u);
        put(rt, self, 0x08CBF428u);
    }
    tail_call(ctx, 0x08B64654u, {self});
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

GT_DECOMP(0x0887B0DCu, gt::game::st_0887B0DC::func_0887B0DC, gt::ReturnKind::Word);
GT_DECOMP(0x0887B37Cu, gt::game::st_0887B0DC::func_0887B37C, gt::ReturnKind::Word);
GT_DECOMP(0x0887C4C4u, gt::game::st_0887B0DC::func_0887C4C4, gt::ReturnKind::Word);
GT_DECOMP(0x0887C538u, gt::game::st_0887B0DC::func_0887C538, gt::ReturnKind::Word);
GT_DECOMP(0x0887D3BCu, gt::game::st_0887B0DC::func_0887D3BC, gt::ReturnKind::Word);
GT_DECOMP(0x0887D4ECu, gt::game::st_0887B0DC::func_0887D4EC, gt::ReturnKind::Word);
GT_DECOMP(0x0887DE44u, gt::game::st_0887B0DC::func_0887DE44, gt::ReturnKind::Word);
GT_DECOMP(0x0887ED1Cu, gt::game::st_0887B0DC::func_0887ED1C, gt::ReturnKind::Word);
GT_DECOMP(0x08880468u, gt::game::st_0887B0DC::func_08880468, gt::ReturnKind::Word);
GT_DECOMP(0x088807F8u, gt::game::st_0887B0DC::func_088807F8, gt::ReturnKind::Word);
GT_DECOMP(0x08880808u, gt::game::st_0887B0DC::func_08880808, gt::ReturnKind::Word);
GT_DECOMP(0x088809E8u, gt::game::st_0887B0DC::func_088809E8, gt::ReturnKind::Word);
