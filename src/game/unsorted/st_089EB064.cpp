// Structured rewrites of functions from 089EB064 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0896.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089EB064 {

using namespace gt::game::structured;

namespace {

// Drops one reference to the counted text whose characters are at `text` (the shared empty text 0x08D74FD0 is never freed).
static void release_text_078(Runtime &rt, AllegrexContext &ctx, u32 text, u32 scratch) {
    const u32 block = text - 0xCu;
    if (block == 0x08D74FD0u) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {block, scratch});
}

// Builds a reader {table, empty text, -1, output} at `reader`, hands it to the stream's virtual +8, then releases its text.
static void read_through_078(Runtime &rt, AllegrexContext &ctx, u32 stream, u32 reader, u32 reader_table, u32 output,
                             u32 scratch) {
    const u32 table = word(rt, stream);
    put(rt, reader + 4u, 0x08D74FDCu);
    put(rt, reader + 8u, 0xFFFFFFFFu);
    put(rt, reader + 0xCu, output);
    put(rt, reader, reader_table);
    call_pointer(rt, ctx, word(rt, table + 8u), {stream, reader, table});
    const u32 text = word(rt, reader + 4u);
    put(rt, reader, 0x08CCD990u);
    give(ctx, 0x08CCD990u);
    release_text_078(rt, ctx, text, scratch);
}

// The release build's null check: calls the (empty) reporter with the class name when the pointer is null.
static void require_object_078(Runtime &rt, AllegrexContext &ctx, u32 object, u32 class_name) {
    if (object == 0u) call(rt, ctx, guest::null_object_check, {class_name});
}

} // namespace

// Indented printf of the log `self` (a0) with `format` (a1) and the variadic a2..t3: at a line start it first writes
// +0x20 tabs; +0x24 remembers whether the format ended in a newline. Returns the end of the format string.
void func_089EC820(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 format = argument(ctx, 1);
    GuestFrame frame(ctx, 0x250u);
    const u32 line_start = u8_at(rt, self + 0x24u);
    const u32 variadic = frame.at(0x238u);
    for (u32 i = 0u; i < 6u; ++i) put(rt, variadic + i * 4u, argument(ctx, 2u + i));
    if (line_start != 0u && s32_at(rt, self + 0x20u) > 0) {
        s32 tabs = 0;
        bool more = true;
        while (more) {
            const u32 stream = word(rt, self + 0x10u);
            ++tabs;
            require_object_078(rt, ctx, stream, 0x08CA7CD0u);
            call(rt, ctx, 0x08A71AB8u, {stream, 9u});
            const u32 written = word(rt, self + 0x28u) + 1u;
            more = tabs < s32_at(rt, self + 0x20u);
            put(rt, self + 0x28u, written);
        }
    }
    const u32 text = frame.at(4u);
    put(rt, frame.at(0u), variadic);
    const u32 length = call(rt, ctx, guest::vsnprintf, {text, 0x200u, format, variadic});
    const u32 stream = word(rt, self + 0x10u);
    require_object_078(rt, ctx, stream, 0x08CA7CD0u);
    call_virtual(rt, ctx, stream, 0x10Cu, {stream, text, length});
    put(rt, self + 0x28u, length + word(rt, self + 0x28u));
    const u32 end = format + call(rt, ctx, guest::strlen, {format});
    put8(rt, self + 0x24u, s8_at(rt, end - 1u) == '\n' ? 1u : 0u);
    give(ctx, end);
}

} // namespace st_089EB064
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_089EB064;

// Under the lock 0x08CF575C, walks the cells of the rectangle of columns +0x1B8..+0x1BC and rows +0x1C0..+0x1C4 of
// `self` (a0), hands each cell's object to 0x08A009CC with `target` (a1) and serves the pending request at +0x1D8.
GT_FUNCTION(0x089EB064u, func_089EB064, Word, (Game &game, u32 self, u32 target)) {
    u32 result = 0u;
    constexpr u32 lock = 0x08CF575Cu;
    {
        Frame frame(game, 0x30u);
        func_08A00AB0(game, self, target);
        if ((result = func_08968C38(game, self)) == 0u) return result;
        const s32 selected_state = s32_at(game, self + 0x19Cu);
        if (selected_state < 0) return static_cast<u32>(selected_state);
        gt_libc_page_heap_heap_lock(game, lock);
        func_089EA1C0(game, self, target);

        s32 row = s32_at(game, self + 0x1C0u);
        s32 last_row = s32_at(game, self + 0x1C4u);
        if (!(last_row < row)) {
            s32 last_column = s32_at(game, self + 0x1BCu);
            do {
                s32 column = s32_at(game, self + 0x1B8u);
                if (!(last_column < column)) {
                    do {
                        if (column < s32_at(game, self + 0x154u) && row < s32_at(game, self + 0x158u)) {
                            const u32 cell = func_089E4DE0(game, self, static_cast<u32>(column), static_cast<u32>(row));
                            const u32 object = func_089E583C(game, self, cell);
                            if (object != 0u) {
                                const u32 known = word(game, self + 0x15Cu);
                                if (known == 0u || object != known) func_08A009CC(game, self, target, object);
                            }
                            const bool active = func_08969330(game, self) != 0u;
                            if (active && cell == word(game, self + 0x19Cu)) {
                                if (word(game, self + 0x1D8u) != 0u && (word(game, self + 0xE0u) & 0x01000000u) == 0u) {
                                    const u32 preferred = word(game, self + 0x190u);
                                    const u32 subject = preferred != 0u ? preferred : object;
                                    if (subject != 0u && func_08968C84(game, subject) != 0u) {
                                        func_089AFF3C(game, target, subject);
                                    }
                                }
                                last_column = s32_at(game, self + 0x1BCu);
                                put(game, self + 0x1D8u, 0u);
                            } else {
                                last_column = s32_at(game, self + 0x1BCu);
                            }
                        }
                        ++column;
                    } while (!(last_column < column));
                    last_row = s32_at(game, self + 0x1C4u);
                }
                ++row;
            } while (!(last_row < row));
        }
    }
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, lock));
}

// Reads a flag byte from the stream (a1) and stores (byte != 0) as bit 4 of the word at +0x150 of the object (a0).
GT_FUNCTION(0x089EBE18u, func_089EBE18, Word, (Game &game, u32 self, u32 stream)) {
    Frame frame(game, 0x30u);
    const u32 value = frame.at(1u);
    read_through_078(game.rt, game.ctx, stream, frame.at(4u), 0x08CCD9C0u, value, frame.at(0u));
    const u32 flag = u8_at(game, value) != 0u ? 1u : 0u;
    put(game, self + 0x150u, with_bit_field(word(game, self + 0x150u), flag, 4u, 1u));
    return flag;
}

// Hands `value` (a1) to 0x08A71AB8 on the stream at +0x10 of the object (a0) and counts it at +0x28.
GT_FUNCTION(0x089EC7BCu, func_089EC7BC, Word, (Game &game, u32 self, u32 value)) {
    Frame frame(game, 0x10u);
    const u32 stream = word(game, self + 0x10u);
    require_object_078(game.rt, game.ctx, stream, 0x08CA7CD0u);
    func_08A71AB8(game, stream, value);
    const u32 written = word(game, self + 0x28u) + 1u;
    put(game, self + 0x28u, written);
    return written;
}

// Fills the float pairs at +0x268 of the widget built from a1, from the array of number pairs in the script arguments (a3);
// a2 is the argument count, and with two or more the second argument is the first index to fill.
GT_FUNCTION(0x089EEA4Cu, MGraphFace_changePoints, Void, (Game &game, u32, u32 reference, s32 count, u32 arguments)) {
    constexpr u32 widget_name = 0x08CA7EB4u;
    constexpr u32 array_name = 0x08CA7F04u;
    constexpr u32 number_name = 0x08CA7E0Cu;
    Frame frame(game, 0x60u);
    const u32 widget_holder = frame.at(0xCu);
    func_089EE140(game, widget_holder, reference);
    if (count > 0) {
        const u32 widget = word(game, widget_holder);
        require_object_078(game.rt, game.ctx, widget, widget_name);
        const u32 array_holder = frame.at(0x10u);
        func_08A98674(game, array_holder, arguments);
        const u32 array = word(game, array_holder);
        require_object_078(game.rt, game.ctx, array, array_name);
        const u32 pairs = widget + 0x268u;
        const s32 points = signed_of(word(game, array + 0x18u) - word(game, array + 0x14u)) >> 2;
        u32 first = 0u;
        if (count >= 2) {
            const u32 number = word(game, arguments + 4u);
            require_object_078(game.rt, game.ctx, number, number_name);
            first = call_virtual(game, number, 0x3Cu, {number}).v0;
        }
        const u32 current = word(game, widget_holder);
        require_object_078(game.rt, game.ctx, current, widget_name);
        const u32 total = word(game, current + 0x264u);
        if (points > 0 && signed_of(first) < signed_of(total)) {
            const u32 element_holder = frame.at(8u);
            const u32 pair_holder = frame.at(0x14u);
            const u32 x_holder = frame.at(4u);
            const u32 y_holder = frame.at(0u);
            u32 index = 0u;
            do {
                const u32 source = word(game, array_holder);
                require_object_078(game.rt, game.ctx, source, array_name);
                call_virtual(game, source, 0x84u, {element_holder, source, index});
                func_08A98674(game, pair_holder, element_holder);
                gt_core_holder_destroy(game, element_holder);

                const u32 pair = word(game, pair_holder);
                const u32 out = pairs + (index + first) * 8u;
                require_object_078(game.rt, game.ctx, pair, array_name);
                call_virtual(game, pair, 0x84u, {x_holder, pair, 0u});
                const u32 x_number = word(game, x_holder);
                require_object_078(game.rt, game.ctx, x_number, number_name);
                const float x = call_pointer(game, word(game, word(game, x_number) + 0x54u), {x_number}).f0;

                const u32 pair_again = word(game, pair_holder);
                require_object_078(game.rt, game.ctx, pair_again, array_name);
                call_virtual(game, pair_again, 0x84u, {y_holder, pair_again, 1u});
                const u32 y_number = word(game, y_holder);
                require_object_078(game.rt, game.ctx, y_number, number_name);
                const float y = call_pointer(game, word(game, word(game, y_number) + 0x54u), {y_number}).f0;
                ++index;

                put_float(game, out + 4u, y);
                put_float(game, out, x);
                gt_core_holder_destroy(game, y_holder);
                gt_core_holder_destroy(game, x_holder);
                gt_core_holder_destroy(game, pair_holder);
            } while (points != signed_of(index) && index != total - first);
        }
        gt_core_holder_destroy(game, array_holder);
    }

    const u32 widget = word(game, widget_holder);
    u32 current = widget;
    if (widget == 0u) {
        require_object_078(game.rt, game.ctx, widget, widget_name);
        current = word(game, widget_holder);
    }
    require_object_078(game.rt, game.ctx, current, widget_name);
    func_089EDEDC(game, widget, word(game, current + 0x264u));
    gt_core_holder_destroy(game, widget_holder);
}

// Initialises `self` (a0): resets the holders at +0x240/+0x244, runs the base setup and, with a `source` (a1), copies its
// settings from +0x22C to +0x264.
GT_FUNCTION(0x089F01F4u, func_089F01F4, Void, (Game &game, u32 self, u32 source)) {
    Frame frame(game, 0x30u);
    const u32 first = frame.at(4u);
    func_089E4C14(game, first, 0x08CF6ED8u);
    if (self + 0x240u != first) gt_core_holder_reset(game, self + 0x240u, word(game, first));
    gt_core_holder_destroy(game, first);
    const u32 second = frame.at(0u);
    func_089E4C14(game, second, 0x08CF6ED8u);
    if (self + 0x244u != second) gt_core_holder_reset(game, self + 0x244u, word(game, second));
    gt_core_holder_destroy(game, second);
    func_089E1F4C(game, self, source);
    if (source == 0u) return;

    const u32 field_234 = word(game, source + 0x234u);
    const u32 field_230 = word(game, source + 0x230u);
    const u32 field_22C = word(game, source + 0x22Cu);
    put(game, self + 0x234u, field_234);
    put(game, self + 0x230u, field_230);
    put(game, self + 0x22Cu, field_22C);
    func_08B855E0(game, self + 0x238u, source + 0x238u);
    func_08B855E0(game, self + 0x23Cu, source + 0x23Cu);
    const u32 field_248 = word(game, source + 0x248u);
    const u32 field_24C = word(game, source + 0x24Cu);
    const u32 field_250 = word(game, source + 0x250u);
    const u32 field_254 = word(game, source + 0x254u);
    put(game, self + 0x248u, field_248);
    put(game, self + 0x24Cu, field_24C);
    put(game, self + 0x250u, field_250);
    put(game, self + 0x254u, field_254);
    func_089EDA30(game, self, source + 0x264u);
}

// Reads a text from the stream (a1), builds a value from it with 0x089ECF44 and stores it in the object (a0) with 0x089F0054.
GT_FUNCTION(0x089F0304u, func_089F0304, Void, (Game &game, u32 self, u32 stream)) {
    Frame frame(game, 0x40u);
    const u32 name = frame.at(8u);
    const u32 result = frame.at(4u);
    put(game, name, 0x08D74FDCu);
    read_through_078(game.rt, game.ctx, stream, frame.at(0xCu), 0x08CCD9D8u, name, frame.at(2u));
    func_089ECF44(game, result, stream, name);
    func_089F0054(game, self, result);
    release_text_078(game.rt, game.ctx, word(game, result), frame.at(1u));
    const u32 text = word(game, name);
    release_text_078(game.rt, game.ctx, text, frame.at(0u));
}

// Reads a float from the stream (a1) into +0x250 of the object (a0).
GT_FUNCTION(0x089F059Cu, func_089F059C, Void, (Game &game, u32 self, u32 stream)) {
    Frame frame(game, 0x30u);
    const u32 value = frame.at(4u);
    read_through_078(game.rt, game.ctx, stream, frame.at(8u), 0x08CCD9F0u, value, frame.at(0u));
    put(game, self + 0x250u, word(game, value));
}

// Reads a float from the stream (a1) into +0x234 of the object (a0).
GT_FUNCTION(0x089F07B8u, func_089F07B8, Void, (Game &game, u32 self, u32 stream)) {
    Frame frame(game, 0x30u);
    const u32 value = frame.at(4u);
    read_through_078(game.rt, game.ctx, stream, frame.at(8u), 0x08CCD9F0u, value, frame.at(0u));
    put(game, self + 0x234u, word(game, value));
}

// Constructs the object (a0) from a1: a vector at +0x20 of `count` (a2) elements, converted from and then reset to the
// entries of the array of holders `source` (a3).
GT_FUNCTION(0x089F12C4u, func_089F12C4, Void, (Game &game, u32 self, u32 parent, u32 count, u32 source)) {
    Frame frame(game, 0x40u);
    const u32 vector = self + 0x20u;
    const u32 bytes = count * 4u;
    func_089FD978(game, self);
    put(game, self, 0x08CBA5F8u);
    func_08A76ABC(game, self + 0x1Cu, parent);
    put(game, self + 0x20u, 0u);
    put(game, vector + 4u, 0u);
    put(game, vector + 8u, 0u);
    const u32 block = func_08A5BC20(game, bytes, 4u);
    put(game, vector + 8u, block + bytes);
    put(game, self + 0x20u, block);
    put(game, vector + 4u, block);
    const u32 holder = frame.at(4u);
    func_08A76AA0(game, holder);
    func_08B85AF4(game, block, count, holder);
    gt_core_holder_destroy(game, holder);
    u32 begin = word(game, self + 0x20u);
    put(game, vector + 4u, bytes + begin);
    if (signed_of(count) > 0) {
        for (u32 index = 0u;;) {
            const u32 slot = begin + index * 4u;
            ++index;
            if (source != slot) gt_core_holder_reset(game, slot, word(game, source));
            source += 4u;
            if (count == index) break;
            begin = word(game, self + 0x20u);
        }
    }
}

// Allocates a 0x2C byte object, constructs it with 0x089F12C4(object, a1, a2, a3) and passes it, through a stack slot, to
// 0x089FDAB0 with a0.
GT_FUNCTION(0x089F14D0u, func_089F14D0, Word, (Game &game, u32 owner, u32 parent, u32 count, u32 source)) {
    Frame frame(game, 0x30u);
    const u32 object = func_08A5BC20(game, 0x2Cu, 4u);
    func_089F12C4(game, object, parent, count, source);
    const u32 slot = frame.at(0u);
    put(game, slot, object);
    return func_089FDAB0(game, owner, slot);
}

} // namespace gt::game

GT_DECOMP(0x089EC820u, gt::game::st_089EB064::func_089EC820, gt::ReturnKind::Word);
