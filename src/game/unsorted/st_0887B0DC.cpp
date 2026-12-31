// Structured rewrites of functions from 0887B0DC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CBF.hpp"
#include "gt/globals/08CC0.hpp"
#include "gt/globals/08CC1.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/0887.hpp"
#include "gt/types/0888.hpp"
#include "gt/types/08BA.hpp"
#include "gt/types/shared.hpp"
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

} // namespace st_0887B0DC
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_0887B0DC;

// Lets go of the helper at +4 and the object at +0 of `self`. With bit 30 of +0x24 set, also releases the +0xC entries
// (stride 0x38 from +0x2C), clears the count, +0x10, +0x14 and the bit.
GT_FUNCTION(0x0887B0DCu, release_objects_and_entries, Word, (Game &game, Ptr<Object_0887AA74> self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08865F04_2> helper = word(game, self + 4u);
    if (helper != 0u) {
        call_virtual(game, helper, 0x18u, {helper});
        const Ptr<Object_08865F04_2> remaining = word(game, self + 4u);
        if (remaining != 0u) call_virtual(game, remaining, 4u, {remaining});
        put(game, self + 4u, 0u);
    }
    const Ptr<Object_08891080_2> object = word(game, self);
    if (object != 0u) {
        call_virtual(game, object, 0x6Cu, {object});
        const Ptr<Object_08891080_2> remaining = word(game, self);
        if (remaining != 0u) call_virtual(game, remaining, 4u, {remaining});
        put(game, self, 0u);
    }
    if (bit_field(word(game, self + 0x24u), 30u, 1u) == 0u) {
        return 0u;
    }
    if (s32_at(game, self + 0xCu) > 0) {
        s32 index = 0;
        Ptr<Object_0887B060> entry = self + 0x2Cu;
        do {
            reset_entry(game, entry);
            ++index;
            ++entry;
        } while (index < s32_at(game, self + 0xCu));
    }
    self->fC.f8 = 0u;
    self->fC.f4 = 0u;
    const u32 flags = word(game, self + 0x24u);
    put(game, self + 0xCu, 0u);
    const u32 cleared = with_bit_field(flags, 0u, 30u, 1u);
    put(game, self + 0x24u, cleared);
    return cleared;
}

// Tears down `self`: 0x0887B0DC, then its 24 entries of 0x38 bytes (from +0x2C), last first, with their buffer at +0x10.
GT_FUNCTION(0x0887B37Cu, destroy_entry_table, Void, (Game &game, Ptr<Object_0887AA74> self)) {
    GT_FRAME(0x20u);
    release_objects_and_entries(game, self);
    const Ptr<Object_0887B060> begin = self + 0x2Cu;
    const Ptr<Object_08B8ED98> end = address_of(self->entry_table_end);
    if (begin == 0u || begin == end) return;
    u32 entry = end;
    for (u32 left = 0x18u; left != 0u; --left) {
        entry -= 0x38u;
        release_shared_blocks_2(game, entry + 0x1Cu);
        const Ptr<Object_088E884C_1> first = Ptr<Object_08B8ED98>(entry)->f10;
        const u32 last = Ptr<Object_08B8ED98>(entry)->f14;
        destroy_shared_entry_range_2(game, first, last, frame.at(0u));
        const u32 buffer = Ptr<Object_08B8ED98>(entry)->f10;
        if (buffer != 0u) gt_libc_free(game, buffer);
        release_shared_blocks_2(game, entry);
    }
}

// Runs the object's virtual +0x28 with `value`; when it reports 0, tail-calls 0x0887C2F8(owner+4, object, value).
GT_FUNCTION(0x0887C4C4u, Class_08CBFE88_push_entry_if_unhandled, Word, (Game &game, Ptr<Object_0887C4B4> owner, Ptr<Object_0887C2F8_1> object, Ptr<u32> value)) {
    u32 result = 0u;
    Ptr<Object_0887C2BC> member = 0u;
    {
        GT_FRAME(0x10u);
        if ((result = call_virtual(game, object, 0x28u, {object, value}).v0) != 0u) return result;
        member = owner->f4;
    }
    return push_object_entry(game, member, object, value);
}

// Destructor of a node (vtable 0x08CBFE88, link at +4): destroys the node linked at +8, clears the link, sets the base
// vtable and tail-calls 0x08B64654.
GT_FUNCTION(0x0887C538u, Class_08CBFE88_destroy_and_free, Void, (Game &game, Ptr<Object_0887C4B4> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_08CBFE88;
        const Ptr<u32> next = self->instance;
        if (next != 0u) {
            call_virtual(game, next, 0u, {next, self->f4});
            self->instance = 0u;
            self->f4 = 0u;
        }
        self->method_table = methods_08CBFEB0;
    }
    operator_delete(game, self);
}

// Initialises `self`: a new 0x28-byte list object at +0x58, a new shared block owning it at +0x5C (bound through
// 0x08B8E380) and `value` (a1) at +0x60.
GT_FUNCTION(0x0887DE44u, func_0887DE44, Void, (Game &game, Ptr<Object_0887D38C> self, Ptr<Object_0886AF24> value)) {
    GT_FRAME(0x20u);
    self->f50 = 0u;
    self->block = 0u;
    const Ptr<Object_08BA3B84> list = static_cast<u32>(operator_new(game, 0x28u));
    list->method_table = pointer_cast<Object_08BA3BA4_vtable>(methods_08CC0F88);
    list->f4 = 0u;
    list->f8 = 0u;
    for (u32 i = 0u; i < 2u; ++i) list->table_entries[i] = table_shared_text;
    for (u32 i = 0u; i < 2u; ++i) {
        list->slots[i].f0 = 0u;
        list->slots[i].previous = 0u;
    }
    put8(game, list + 0x24u, 0u);
    put8(game, list + 0x25u, 0u);
    list->flags = with_bit_field(list->flags, 0u, 16u, 1u);
    self->slot.target = pointer_cast<Object_0887DF4C_first_target>(list);
    const Ptr<Object_08BA3C2C> block = static_cast<u32>(operator_new(game, 0x10u));
    block->f4 = 1u;
    block->child = list;
    block->method_table = methods_08CC0FC8;
    block->f8 = 1u;
    self->slot.control = pointer_cast<Object_08BA42D0_control>(block);
    ignore_variadic_arguments(game, self + 0x5Cu, list, list, 1u);
    self->f60 = value;
}

// Calls 0x08882B20(self, source->field_74) and returns self.
GT_FUNCTION(0x0887ED1Cu, Class_08CC1130_construct_point_set_by_name, Word, (Game &game, Ptr<Object_08875418_1> self, Ptr<Object_0887ED1C_1> source, Ptr<u8> name)) {
    GT_FRAME(0x10u);
    create_point_set_by_name(game, self, source->f74, name);
    return self;
}

// Replaces listener `which` (0 or 1) in the block at owner+0xC by `listener` (may be 0): the old one gets virtual +0x2C;
// the new one gives the handle to store (+0x18), which is then given its kind, owner and name, and tail-called at +0x28.
GT_FUNCTION(0x08880468u, Class_08CC12A0_set_listener, Word, (Game &game, Ptr<Object_08880468> owner, u32 which, u32 listener)) {
    Ptr<Object_08880468_current> current = 0u;
    Ptr<Object_08880468_table> table = 0u;
    {
        GT_FRAME(0x10u);
        if (which != 0u && which != 1u) {
            return 1u;
        }
        const u32 slot = which == 0u ? 4u : 8u;
        const u32 kind = which == 0u ? 0x7u : 0xFu;
        const u32 name = which == 0u ? 0x08BA4D20u : 0x08BA4D28u;
        Ptr<Object_088811F8> block = owner->listener_handle.f0;
        const Ptr<Object_08880468_old> old = word(game, block + slot);
        if (old != 0u) {
            const Ptr<Object_08880468_old_table> old_table = old->old_table;
            low_word_before(game, old_table);
            call_address(game, old_table->f2C, {old});
            block = owner->listener_handle.f0;
            put(game, block + slot, 0u);
        }
        const Ptr<Object_088811F8> result = block;
        if (listener == 0u) return result;
        const Ptr<Object_088811F8> target_block = owner->listener_handle.f0;
        const u32 handle = call_virtual(game, listener, 0x18u, {listener}).v0;
        put(game, target_block + slot, handle);
        block = owner->listener_handle.f0;
        const Ptr<Object_08880468_added> added = word(game, block + slot);
        if (added == 0u) {
            return block;
        }
        const Ptr<Object_08880468_added_table> added_table = added->added_table;
        const u32 set_kind = added_table->set_kind;
        const u32 kind_value = get_offset_table_value(game, kind);
        call_address(game, set_kind, {added, kind_value});
        current = word(game, owner->listener_handle.f0 + slot);
        call_virtual(game, current, 0x14u, {current, owner});
        block = owner->listener_handle.f0;
        current = word(game, block + slot);
        call_virtual(game, current, 0x18u, {current, name, block});
        current = word(game, owner->listener_handle.f0 + slot);
        table = current->table;
        low_word_before(game, table);
        table = table->next;
    }
    return call_address(game, table, {current}).v0;
}

// Tail-calls 0x08880760(self->field_C, self->field_8, value).
GT_FUNCTION(0x088807F8u, func_088807F8, Void, (Game &game, Ptr<Object_0886AAA4_1> self, Ptr<Object_08838DA8_1> value)) {
    start_request_once(game, pointer_cast<Object_088737EC>(self->target), self->source, value);
}

// Destructor of a node (vtable 0x08CC12A0, link at +0xC): destroys the node linked at +0x10, clears the link, sets the
// base vtable and tail-calls 0x08B64654.
GT_FUNCTION(0x08880808u, Class_08CC12A0_destroy_and_free, Void, (Game &game, Ptr<Object_08880468> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_08CC12A0;
        const u32 next = self->listener_handle.f4;
        if (next != 0u) {
            call_virtual(game, next, 0u, {next, self->listener_handle.f0});
            self->listener_handle.f4 = 0u;
            self->listener_handle.f0 = 0u;
        }
        self->method_table = methods_08CBF428;
    }
    operator_delete(game, self);
}

} // namespace gt::game

