// Structured rewrites of functions from 089EB064 on, in address order (each was a register-style body before; same address, same behaviour).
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

// Under the lock 0x08CF575C, walks the cells of the rectangle of columns +0x1B8..+0x1BC and rows +0x1C0..+0x1C4 of
// `self` (a0), hands each cell's object to 0x08A009CC with `target` (a1) and serves the pending request at +0x1D8.
void func_089EB064(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 target = argument(ctx, 1);
    constexpr u32 lock = 0x08CF575Cu;
    {
        GuestFrame frame(ctx, 0x30u);
        call(rt, ctx, 0x08A00AB0u);
        if (call(rt, ctx, 0x08968C38u, {self}) == 0u) return;
        const s32 selected_state = s32_at(rt, self + 0x19Cu);
        give(ctx, static_cast<u32>(selected_state));
        if (selected_state < 0) return;
        call(rt, ctx, guest::heap_lock, {lock});
        call(rt, ctx, 0x089EA1C0u, {self, target});

        s32 row = s32_at(rt, self + 0x1C0u);
        s32 last_row = s32_at(rt, self + 0x1C4u);
        if (!(last_row < row)) {
            s32 last_column = s32_at(rt, self + 0x1BCu);
            do {
                s32 column = s32_at(rt, self + 0x1B8u);
                if (!(last_column < column)) {
                    do {
                        if (column < s32_at(rt, self + 0x154u) && row < s32_at(rt, self + 0x158u)) {
                            const u32 cell = call(rt, ctx, 0x089E4DE0u,
                                                  {self, static_cast<u32>(column), static_cast<u32>(row)});
                            const u32 object = call(rt, ctx, 0x089E583Cu, {self, cell});
                            if (object != 0u) {
                                const u32 known = word(rt, self + 0x15Cu);
                                if (known == 0u || object != known) call(rt, ctx, 0x08A009CCu, {self, target, object});
                            }
                            const bool active = call(rt, ctx, 0x08969330u, {self}) != 0u;
                            if (active && cell == word(rt, self + 0x19Cu)) {
                                if (word(rt, self + 0x1D8u) != 0u && (word(rt, self + 0xE0u) & 0x01000000u) == 0u) {
                                    const u32 preferred = word(rt, self + 0x190u);
                                    const u32 subject = preferred != 0u ? preferred : object;
                                    if (subject != 0u && call(rt, ctx, 0x08968C84u, {subject}) != 0u) {
                                        call(rt, ctx, 0x089AFF3Cu, {target, subject});
                                    }
                                }
                                last_column = s32_at(rt, self + 0x1BCu);
                                put(rt, self + 0x1D8u, 0u);
                            } else {
                                last_column = s32_at(rt, self + 0x1BCu);
                            }
                        }
                        ++column;
                    } while (!(last_column < column));
                    last_row = s32_at(rt, self + 0x1C4u);
                }
                ++row;
            } while (!(last_row < row));
        }
        give(ctx, 1u);
    }
    tail_call(ctx, guest::heap_unlock, {lock});
}

// Reads a flag byte from the stream (a1) and stores (byte != 0) as bit 4 of the word at +0x150 of the object (a0).
void func_089EBE18(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 stream = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 value = frame.at(1u);
    read_through_078(rt, ctx, stream, frame.at(4u), 0x08CCD9C0u, value, frame.at(0u));
    const u32 flag = u8_at(rt, value) != 0u ? 1u : 0u;
    put(rt, self + 0x150u, with_bit_field(word(rt, self + 0x150u), flag, 4u, 1u));
    give(ctx, flag);
}

// Hands `value` (a1) to 0x08A71AB8 on the stream at +0x10 of the object (a0) and counts it at +0x28.
void func_089EC7BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 stream = word(rt, self + 0x10u);
    require_object_078(rt, ctx, stream, 0x08CA7CD0u);
    call(rt, ctx, 0x08A71AB8u, {stream, value});
    const u32 written = word(rt, self + 0x28u) + 1u;
    put(rt, self + 0x28u, written);
    give(ctx, written);
}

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

// Fills the float pairs at +0x268 of the widget built from a1, from the array of number pairs in the script arguments (a3);
// a2 is the argument count, and with two or more the second argument is the first index to fill.
void func_089EEA4C(Runtime &rt, AllegrexContext &ctx) {
    const u32 reference = argument(ctx, 1);
    const s32 count = signed_of(argument(ctx, 2));
    const u32 arguments = argument(ctx, 3);
    constexpr u32 widget_name = 0x08CA7EB4u;
    constexpr u32 array_name = 0x08CA7F04u;
    constexpr u32 number_name = 0x08CA7E0Cu;
    GuestFrame frame(ctx, 0x60u);
    const u32 widget_holder = frame.at(0xCu);
    call(rt, ctx, 0x089EE140u, {widget_holder, reference});
    if (count > 0) {
        const u32 widget = word(rt, widget_holder);
        require_object_078(rt, ctx, widget, widget_name);
        const u32 array_holder = frame.at(0x10u);
        call(rt, ctx, 0x08A98674u, {array_holder, arguments});
        const u32 array = word(rt, array_holder);
        require_object_078(rt, ctx, array, array_name);
        const u32 pairs = widget + 0x268u;
        const s32 points = signed_of(word(rt, array + 0x18u) - word(rt, array + 0x14u)) >> 2;
        u32 first = 0u;
        if (count >= 2) {
            const u32 number = word(rt, arguments + 4u);
            require_object_078(rt, ctx, number, number_name);
            first = call_virtual(rt, ctx, number, 0x3Cu, {number});
        }
        const u32 current = word(rt, widget_holder);
        require_object_078(rt, ctx, current, widget_name);
        const u32 total = word(rt, current + 0x264u);
        if (points > 0 && signed_of(first) < signed_of(total)) {
            const u32 element_holder = frame.at(8u);
            const u32 pair_holder = frame.at(0x14u);
            const u32 x_holder = frame.at(4u);
            const u32 y_holder = frame.at(0u);
            u32 index = 0u;
            do {
                const u32 source = word(rt, array_holder);
                require_object_078(rt, ctx, source, array_name);
                call_virtual(rt, ctx, source, 0x84u, {element_holder, source, index});
                call(rt, ctx, 0x08A98674u, {pair_holder, element_holder});
                call(rt, ctx, guest::holder_destroy, {element_holder});

                const u32 pair = word(rt, pair_holder);
                const u32 out = pairs + (index + first) * 8u;
                require_object_078(rt, ctx, pair, array_name);
                call_virtual(rt, ctx, pair, 0x84u, {x_holder, pair, 0u});
                const u32 x_number = word(rt, x_holder);
                require_object_078(rt, ctx, x_number, number_name);
                const float x = call_float(rt, ctx, word(rt, word(rt, x_number) + 0x54u), {x_number});

                const u32 pair_again = word(rt, pair_holder);
                require_object_078(rt, ctx, pair_again, array_name);
                call_virtual(rt, ctx, pair_again, 0x84u, {y_holder, pair_again, 1u});
                const u32 y_number = word(rt, y_holder);
                require_object_078(rt, ctx, y_number, number_name);
                const float y = call_float(rt, ctx, word(rt, word(rt, y_number) + 0x54u), {y_number});
                ++index;

                put_float(rt, out + 4u, y);
                put_float(rt, out, x);
                call(rt, ctx, guest::holder_destroy, {y_holder});
                call(rt, ctx, guest::holder_destroy, {x_holder});
                call(rt, ctx, guest::holder_destroy, {pair_holder});
            } while (points != signed_of(index) && index != total - first);
        }
        call(rt, ctx, guest::holder_destroy, {array_holder});
    }

    const u32 widget = word(rt, widget_holder);
    u32 current = widget;
    if (widget == 0u) {
        require_object_078(rt, ctx, widget, widget_name);
        current = word(rt, widget_holder);
    }
    require_object_078(rt, ctx, current, widget_name);
    call(rt, ctx, 0x089EDEDCu, {widget, word(rt, current + 0x264u)});
    call(rt, ctx, guest::holder_destroy, {widget_holder});
}

// Initialises `self` (a0): resets the holders at +0x240/+0x244, runs the base setup and, with a `source` (a1), copies its
// settings from +0x22C to +0x264.
void func_089F01F4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 first = frame.at(4u);
    call(rt, ctx, 0x089E4C14u, {first, 0x08CF6ED8u});
    if (self + 0x240u != first) call(rt, ctx, guest::holder_reset, {self + 0x240u, word(rt, first)});
    call(rt, ctx, guest::holder_destroy, {first});
    const u32 second = frame.at(0u);
    call(rt, ctx, 0x089E4C14u, {second, 0x08CF6ED8u});
    if (self + 0x244u != second) call(rt, ctx, guest::holder_reset, {self + 0x244u, word(rt, second)});
    call(rt, ctx, guest::holder_destroy, {second});
    call(rt, ctx, 0x089E1F4Cu, {self, source});
    if (source == 0u) return;

    const u32 field_234 = word(rt, source + 0x234u);
    const u32 field_230 = word(rt, source + 0x230u);
    const u32 field_22C = word(rt, source + 0x22Cu);
    put(rt, self + 0x234u, field_234);
    put(rt, self + 0x230u, field_230);
    put(rt, self + 0x22Cu, field_22C);
    give(ctx, field_22C);
    call(rt, ctx, 0x08B855E0u, {self + 0x238u, source + 0x238u});
    call(rt, ctx, 0x08B855E0u, {self + 0x23Cu, source + 0x23Cu});
    const u32 field_248 = word(rt, source + 0x248u);
    const u32 field_24C = word(rt, source + 0x24Cu);
    const u32 field_250 = word(rt, source + 0x250u);
    const u32 field_254 = word(rt, source + 0x254u);
    put(rt, self + 0x248u, field_248);
    put(rt, self + 0x24Cu, field_24C);
    put(rt, self + 0x250u, field_250);
    put(rt, self + 0x254u, field_254);
    call(rt, ctx, 0x089EDA30u, {self, source + 0x264u});
}

// Reads a text from the stream (a1), builds a value from it with 0x089ECF44 and stores it in the object (a0) with 0x089F0054.
void func_089F0304(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 stream = argument(ctx, 1);
    GuestFrame frame(ctx, 0x40u);
    const u32 name = frame.at(8u);
    const u32 result = frame.at(4u);
    put(rt, name, 0x08D74FDCu);
    read_through_078(rt, ctx, stream, frame.at(0xCu), 0x08CCD9D8u, name, frame.at(2u));
    call(rt, ctx, 0x089ECF44u, {result, stream, name});
    call(rt, ctx, 0x089F0054u, {self, result});
    release_text_078(rt, ctx, word(rt, result), frame.at(1u));
    const u32 text = word(rt, name);
    give(ctx, text);
    release_text_078(rt, ctx, text, frame.at(0u));
}

// Reads a float from the stream (a1) into +0x250 of the object (a0).
void func_089F059C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 stream = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 value = frame.at(4u);
    read_through_078(rt, ctx, stream, frame.at(8u), 0x08CCD9F0u, value, frame.at(0u));
    put(rt, self + 0x250u, word(rt, value));
}

// Reads a float from the stream (a1) into +0x234 of the object (a0).
void func_089F07B8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 stream = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 value = frame.at(4u);
    read_through_078(rt, ctx, stream, frame.at(8u), 0x08CCD9F0u, value, frame.at(0u));
    put(rt, self + 0x234u, word(rt, value));
}

// Constructs the object (a0) from a1: a vector at +0x20 of `count` (a2) elements, converted from and then reset to the
// entries of the array of holders `source` (a3).
void func_089F12C4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 parent = argument(ctx, 1);
    const u32 count = argument(ctx, 2);
    u32 source = argument(ctx, 3);
    GuestFrame frame(ctx, 0x40u);
    const u32 vector = self + 0x20u;
    const u32 bytes = count * 4u;
    call(rt, ctx, 0x089FD978u, {self, parent});
    put(rt, self, 0x08CBA5F8u);
    call(rt, ctx, 0x08A76ABCu, {self + 0x1Cu, parent});
    put(rt, self + 0x20u, 0u);
    put(rt, vector + 4u, 0u);
    put(rt, vector + 8u, 0u);
    const u32 block = call(rt, ctx, 0x08A5BC20u, {bytes, 4u});
    put(rt, vector + 8u, block + bytes);
    put(rt, self + 0x20u, block);
    put(rt, vector + 4u, block);
    const u32 holder = frame.at(4u);
    call(rt, ctx, 0x08A76AA0u, {holder});
    call(rt, ctx, 0x08B85AF4u, {block, count, holder, frame.at(0u)});
    call(rt, ctx, guest::holder_destroy, {holder});
    u32 begin = word(rt, self + 0x20u);
    put(rt, vector + 4u, bytes + begin);
    if (signed_of(count) > 0) {
        for (u32 index = 0u;;) {
            const u32 slot = begin + index * 4u;
            ++index;
            give(ctx, slot);
            if (source != slot) call(rt, ctx, guest::holder_reset, {slot, word(rt, source)});
            source += 4u;
            if (count == index) break;
            begin = word(rt, self + 0x20u);
        }
    }
}

// Allocates a 0x2C byte object, constructs it with 0x089F12C4(object, a1, a2, a3) and passes it, through a stack slot, to
// 0x089FDAB0 with a0.
void func_089F14D0(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    const u32 parent = argument(ctx, 1);
    const u32 count = argument(ctx, 2);
    const u32 source = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    const u32 object = call(rt, ctx, 0x08A5BC20u, {0x2Cu, 4u});
    call(rt, ctx, 0x089F12C4u, {object, parent, count, source});
    const u32 slot = frame.at(0u);
    put(rt, slot, object);
    call(rt, ctx, 0x089FDAB0u, {owner, slot});
}

} // namespace st_089EB064
} // namespace gt::game

GT_DECOMP(0x089EB064u, gt::game::st_089EB064::func_089EB064, gt::ReturnKind::Word);
GT_DECOMP(0x089EBE18u, gt::game::st_089EB064::func_089EBE18, gt::ReturnKind::Word);
GT_DECOMP(0x089EC7BCu, gt::game::st_089EB064::func_089EC7BC, gt::ReturnKind::Word);
GT_DECOMP(0x089EC820u, gt::game::st_089EB064::func_089EC820, gt::ReturnKind::Word);
GT_DECOMP(0x089EEA4Cu, gt::game::st_089EB064::func_089EEA4C, gt::ReturnKind::Void);
GT_DECOMP(0x089F01F4u, gt::game::st_089EB064::func_089F01F4, gt::ReturnKind::Word);
GT_DECOMP(0x089F0304u, gt::game::st_089EB064::func_089F0304, gt::ReturnKind::Word);
GT_DECOMP(0x089F059Cu, gt::game::st_089EB064::func_089F059C, gt::ReturnKind::Word);
GT_DECOMP(0x089F07B8u, gt::game::st_089EB064::func_089F07B8, gt::ReturnKind::Word);
GT_DECOMP(0x089F12C4u, gt::game::st_089EB064::func_089F12C4, gt::ReturnKind::Word);
GT_DECOMP(0x089F14D0u, gt::game::st_089EB064::func_089F14D0, gt::ReturnKind::Word);
