// Functions that share the helpers of this file.
#include "gt/globals/08D40.hpp"
#include "gt/types/0898.hpp"
#include "gt/types/08A5.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Common body of the two "fill a stack buffer, then hand it over" functions: an array of 0x08D4069C words is taken from the stack, `fill`
// writes it for `self` and returns how many entries it wrote, and set_flag_on_all_nodes takes them with `arg`.
static void fill_stack_table(Game &game, u32 self, u32 arg, u32 (*fill)(Game &, u32, u32, u32)) {
    VariableFrame frame(game, 0x20u);
    const Frame slots(game, 0u);  // the same stack pointer: the prologue's stores
    const SavedAndReloaded saved(game, slots, {{30u, 0x18u}, {31u, 0x1Cu}, {17u, 0x14u}, {16u, 0x10u}});
    VisibleRegisters visible(game);
    visible.set(8u, frame.at(0u));
    visible.set(1u, arg);
    visible.set(0u, self);
    call_enter_hook(game);
    const u32 bytes = g_entry_capacity << 2u;
    const u32 buffer = frame.alloca_bytes(bytes, 0xFu, 4u);
    const u32 count = fill(game, buffer, self, 0u);
    visible.set(0u, count);
    call_leave_hook(game);
    set_flag_on_all_nodes(game, buffer, static_cast<s32>(count), arg);
}

} // namespace

// Indented printf of the log `self` with `format` and the variadic arguments after it: at a line start it first writes +0x20 tabs;
// +0x24 remembers whether the format ended in a newline. Returns the end of the format string.
GT_FUNCTION(0x089EC820u, print_indented, Word, (Game &game, Ptr<Object_08985DD4> self, u32 format)) {
    GT_SHARED_FRAME(0x250u);
    GT_LOCAL(u32, local_0, 0u);
    const Saved saved(game, frame, {{19u, 0x21Cu}, {17u, 0x214u}, {31u, 0x224u}, {20u, 0x220u}, {18u, 0x218u}, {16u, 0x210u}});
    const u32 line_start = self->line_start;
    const u32 variadic = frame.at(0x238u);
    for (u32 n = 2u; n < 8u; ++n) put(game, variadic + 4u * (n - 2u), later_argument(game, n));
    VisibleRegisters visible(game);
    visible.set(3u, format);
    visible.set(1u, self);
    if (line_start != 0u) {
        visible.set(2u, 0u);
        if (self->f20 > 0) {
            visible.set(4u, 0x08CA0000u);
            s32 tabs = 0;
            bool more = true;
            while (more) {
                const Ptr<Object_08A71AB8> stream = self->stream;
                visible.set(0u, stream);
                ++tabs;
                visible.set(2u, static_cast<u32>(tabs));
                if (stream == 0u) gt_core_null_object_check(game);
                write_stream_byte_check_status(game, stream, 9u);
                const u32 written = self->written_count + 1u;
                more = tabs < self->f20;
                self->written_count = written;
            }
        }
    }
    const u32 text = frame.at(4u);
    visible.set(4u, text);
    local_0 = variadic;
    const u32 length = gt_libc_vsnprintf(game, text, 0x200u, format, variadic);
    const Ptr<Object_08A71AB8> stream = self->stream;
    visible.set(0u, stream);
    visible.set(2u, length);
    if (stream == 0u) gt_core_null_object_check(game);
    call_virtual(game, stream, 0x10Cu, {stream, text, length});
    self->written_count = length + self->written_count;
    const u32 end = format + gt_libc_strlen(game, format);
    self->line_start = s8_at(game, end - 1u) == '\n' ? 1u : 0u;
    return end;
}

// When the virtual +0x160 of the +0x14 object holds: self's virtual +0x88 with the result of the virtual +0x4C of the object held by `holder`,
// and `x`. Else, when the +0x14 object's virtual +0x164 holds: self's virtual +0xA0(holder, x).
GT_FUNCTION(0x08A56CD8u, stRecord_set_item, Void, (Game &game, Ptr<Object_08A54104_1> self, Ptr<Object_08A56CD8_1> holder, u32 x)) {
    GT_FRAME(0x20u);
    const Saved saved(game, frame, {{19u, 0xCu}, {18u, 0x8u}, {17u, 0x4u}, {31u, 0x10u}, {16u, 0x0u}});
    u32 target = 0u;
    Ptr<Object_08A56CD8_1> first = holder;
    {
        VisibleRegisters visible(game);
        visible.set(3u, x);
        visible.set(2u, holder);
        Ptr<Object_08A56358_result> object = self->object_ref;
        visible.set(0u, object);
        visible.set(1u, self);
        if (object == 0u) gt_core_null_object_check(game);
        if (call_virtual(game, object, 0x160u, {object}).v0 != 0u) {
            const u32 source = holder->f0;
            target = self->method_table->f88;
            visible.set(0u, source);
            visible.set(2u, target);
            if (source == 0u) gt_core_null_object_check(game);
            first = call_virtual(game, source, 0x4Cu, {source}).v0;
        } else {
            object = self->object_ref;
            visible.set(0u, object);
            if (object == 0u) gt_core_null_object_check(game);
            if (call_virtual(game, object, 0x164u, {object}).v0 == 0u) return;
            const Ptr<Object_08A56CD8_table> table = self->method_table;
            low_word_before(game, table);
            target = table->target;
        }
    }
    frame.close();
    call_address(game, target, {self, first, x});
}

// Fills a stack table for `self` with collect_matching_nodes and passes it, with `arg`, to set_flag_on_all_nodes.
GT_FUNCTION(0x08ADFE20u, set_flag_on_matching_nodes, Void, (Game &game, u32 self, u32 arg)) {
    fill_stack_table(game, self, arg, with_words<collect_matching_nodes>);
}

// Fills a stack table for `self` with collect_matching_nodes_2 and passes it, with `arg`, to set_flag_on_all_nodes.
GT_FUNCTION(0x08ADFF74u, set_flag_on_matching_nodes_2, Void, (Game &game, u32 self, u32 arg)) {
    fill_stack_table(game, self, arg, with_words<collect_matching_nodes_2>);
}

} // namespace gt::game
