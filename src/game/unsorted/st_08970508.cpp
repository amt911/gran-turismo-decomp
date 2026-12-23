// Structured rewrites of functions from 08970508 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08970508 {

using namespace gt::game::structured;

namespace {

// When bit 2 of object+0x60 is set: formats `value` as text and hands it to the object's virtual +0xCC.
static void show_value_text_055(Runtime &rt, AllegrexContext &ctx, u32 format) {
    const u32 object = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    GuestFrame frame(ctx, 0x40u);
    const u32 enabled = word(rt, object + 0x60u) & 4u;
    give(ctx, enabled);
    if (enabled == 0u) return;
    const u32 name = frame.at(0xCu);
    const u32 pattern = frame.at(0x8u);
    call(rt, ctx, 0x08A76AA0u, {name});
    call(rt, ctx, 0x08A69B3Cu, {pattern, format});
    call(rt, ctx, 0x08A7BFD0u, {object, name, pattern});
    call(rt, ctx, 0x08A69D68u, {pattern});
    const u32 found = word(rt, name);
    give(ctx, found);
    if (found != 0u) {
        const u32 label = frame.at(0x10u);
        const u32 text = frame.at(0x14u);
        const u32 formatted = frame.at(0x4u);
        const u32 number = frame.at(0x0u);
        call(rt, ctx, 0x08A76AA0u, {label});
        call(rt, ctx, 0x08A76AA0u, {text});
        put(rt, number, value);
        call(rt, ctx, 0x08A76AACu, {formatted, number});
        call(rt, ctx, guest::holder_reset, {text, word(rt, formatted)});
        call(rt, ctx, guest::holder_destroy, {formatted});
        const u32 target = word(rt, name);
        if (target == 0u) call(rt, ctx, guest::null_object_check, {0x08CA2878u});
        call_virtual(rt, ctx, target, 0xCCu, {target, label, 1u, text});
        call(rt, ctx, guest::holder_destroy, {text});
        call(rt, ctx, guest::holder_destroy, {label});
    }
    call(rt, ctx, guest::holder_destroy, {name});
}

// Builds the descriptor a stream's virtual +8 reads through: its type, a name (the static empty string), no limit and
// where the value goes.
static void make_reader_055(Runtime &rt, u32 reader, u32 type, u32 destination) {
    put(rt, reader + 4u, 0x08D74FDCu);
    put(rt, reader + 8u, 0xFFFFFFFFu);
    put(rt, reader + 0xCu, destination);
    put(rt, reader, type);
}

// Destroys such a descriptor: drops its reference to the name, freeing it unless it is the static empty string.
static void destroy_reader_055(Runtime &rt, AllegrexContext &ctx, u32 reader, u32 scratch) {
    const u32 name = word(rt, reader + 4u);
    const u32 header = name - 0xCu;
    put(rt, reader, 0x08CCD990u);
    give(ctx, 0x08CCD990u);
    if (header == 0x08D74FD0u) return;
    const s32 uses = signed_of(call(rt, ctx, 0x08B60804u, {name - 4u, 0xFFFFFFFFu}));
    if (uses <= 0) call(rt, ctx, 0x08B8542Cu, {header, scratch});
}

// Puts a 0x30-byte record into the vector at self+0xA8 (end at +4, capacity at +8): below the count virtual +0x1C8
// reports, 0x08BED6FC works at slot `index`; otherwise a new record is appended.
static void add_record_055(Runtime &rt, AllegrexContext &ctx, u32 source_offset) {
    const u32 self = argument(ctx, 0);
    const s32 index = signed_of(argument(ctx, 1));
    GuestFrame frame(ctx, 0x40u);
    const u32 records = self + 0xA8u;
    if (index >= 0 && index < signed_of(call_virtual(rt, ctx, self, 0x1C8u, {self}))) {
        const u32 element = word(rt, records) + static_cast<u32>(index) * 0x30u;
        call(rt, ctx, 0x08BED6FCu, {records, element + source_offset, element});
        return;
    }
    const u32 record = frame.at(0u);
    call(rt, ctx, 0x089D76A8u, {record});
    const u32 end = word(rt, records + 4u);
    const u32 capacity = word(rt, records + 8u);
    put(rt, record, 0x08CCDE00u);
    for (u32 offset = 0x20u; offset <= 0x2Cu; offset += 4u) put(rt, record + offset, 0u);
    if (end != capacity) {
        if (end != 0u) {
            for (u32 offset = 0u; offset <= 0x2Cu; offset += 4u) put(rt, end + offset, word(rt, record + offset));
        }
        put(rt, records + 4u, (end != 0u ? word(rt, records + 4u) : 0u) + 0x30u);
    } else {
        call(rt, ctx, 0x08BED390u, {records, end, record});
    }
    put(rt, record, 0x08CCDE00u);
    give(ctx, 0x08CCDE00u);
    call(rt, ctx, 0x089D6684u, {record});
}

} // namespace

// Shows the value (a1) as text on the object (a0) when its flag 4 is set, using the format at 0x08CA2B74.
void func_08970508(Runtime &rt, AllegrexContext &ctx) {
    show_value_text_055(rt, ctx, 0x08CA2B74u);
}

// Shows the value (a1) as text on the object (a0) when its flag 4 is set, using the format at 0x08CA2B84.
void func_08970630(Runtime &rt, AllegrexContext &ctx) {
    show_value_text_055(rt, ctx, 0x08CA2B84u);
}

// Reads one field from the stream (a1) through its virtual +8; the value stays in the frame and is not used.
void func_08970938(Runtime &rt, AllegrexContext &ctx) {
    const u32 stream = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 table = word(rt, stream);
    const u32 reader = frame.at(0x8u);
    make_reader_055(rt, reader, 0x08CCD978u, frame.at(0x4u));
    call_pointer(rt, ctx, word(rt, table + 8u), {stream, reader, table});
    destroy_reader_055(rt, ctx, reader, frame.at(0u));
}

// Loads a word from the stream (a1) and gives it to 0x08965DF8(object, 2, word); marks flag 0x20 of object+0xE4, and
// the first time sets bits 4-7 of object+0xE0.
void func_08970B80(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 stream = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    if ((word(rt, object + 0xE4u) & 0x20u) == 0u) {
        put(rt, object + 0xE0u, with_bit_field(word(rt, object + 0xE0u), 0xFu, 4u, 4u));
    }
    const u32 table = word(rt, stream);
    const u32 reader = frame.at(0x8u);
    make_reader_055(rt, reader, 0x08CCD978u, frame.at(0x4u));
    call_pointer(rt, ctx, word(rt, table + 8u), {stream, reader, table, 0x08D74FDCu});
    destroy_reader_055(rt, ctx, reader, frame.at(0u));
    call(rt, ctx, 0x08965DF8u, {object, 2u, word(rt, frame.at(0x4u))});
    const u32 flags = word(rt, object + 0xE4u) | 0x20u;
    put(rt, object + 0xE4u, flags);
    give(ctx, flags);
}

// Loads a word from the stream (a1) and calls 0x089664D4(self, word).
void func_08971294(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 stream = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 table = word(rt, stream);
    const u32 reader = frame.at(0x8u);
    make_reader_055(rt, reader, 0x08CCD978u, frame.at(0x4u));
    call_pointer(rt, ctx, word(rt, table + 8u), {stream, reader, table});
    destroy_reader_055(rt, ctx, reader, frame.at(0u));
    call(rt, ctx, 0x089664D4u, {self, word(rt, frame.at(0x4u))});
}

// Loads a byte from the stream (a1) and calls 0x089666F8(self, 3), or (self, 0) when the byte is zero.
void func_08971F10(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 stream = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 table = word(rt, stream);
    const u32 reader = frame.at(0x4u);
    make_reader_055(rt, reader, 0x08CCD9C0u, frame.at(0x1u));
    call_pointer(rt, ctx, word(rt, table + 8u), {stream, reader, table});
    destroy_reader_055(rt, ctx, reader, frame.at(0u));
    const u32 enabled = u8_at(rt, frame.at(0x1u));
    give(ctx, enabled);
    call(rt, ctx, 0x089666F8u, {self, enabled != 0u ? 3u : 0u});
}

// Loads a string from the stream (a1) and calls 0x08966E24(self, string, 0).
void func_08972E2C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 stream = argument(ctx, 1);
    GuestFrame frame(ctx, 0x40u);
    const u32 text = frame.at(0x4u);
    const u32 reader = frame.at(0x8u);
    make_reader_055(rt, reader, 0x08CCD9F0u, text);
    call_virtual(rt, ctx, stream, 8u, {stream, reader});
    destroy_reader_055(rt, ctx, reader, frame.at(0u));
    call(rt, ctx, 0x08966E24u, {self, text, 0u});
}

// Loads a string from the stream (a1) and calls 0x08966E24(self, 0, string).
void func_08972EF0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 stream = argument(ctx, 1);
    GuestFrame frame(ctx, 0x40u);
    const u32 text = frame.at(0x4u);
    const u32 reader = frame.at(0x8u);
    make_reader_055(rt, reader, 0x08CCD9F0u, text);
    call_virtual(rt, ctx, stream, 8u, {stream, reader});
    destroy_reader_055(rt, ctx, reader, frame.at(0u));
    call(rt, ctx, 0x08966E24u, {self, 0u, text});
}

// Puts a record into the vector of self (a0) at position a1, or appends one when a1 is out of range.
void func_08975C10(Runtime &rt, AllegrexContext &ctx) {
    add_record_055(rt, ctx, 0u);
}

// As 0x08975C10, but in range 0x08BED6FC gets the following element (slot + 0x30) as its second argument.
void func_08975D44(Runtime &rt, AllegrexContext &ctx) {
    add_record_055(rt, ctx, 0x30u);
}

// Builds in a0 an object from the two floats at a1: 0x08A98C1C makes a container of 2, each float is boxed and stored
// in it, and 0x08A76ABC converts it into the result. Returns a0.
void func_089762F4(Runtime &rt, AllegrexContext &ctx) {
    const u32 result = argument(ctx, 0);
    const u32 pair = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 container = frame.at(0x8u);
    const u32 first_box = frame.at(0x4u);
    const u32 second_box = frame.at(0x0u);
    call(rt, ctx, 0x08A98C1Cu, {container, 2u});

    const u32 first_slot = word(rt, word(rt, container) + 0x14u);
    call(rt, ctx, guest::new_float_object, {first_box}, {float_at(rt, pair)});
    if (first_slot != first_box) call(rt, ctx, guest::holder_reset, {first_slot, word(rt, first_box)});
    call(rt, ctx, guest::holder_destroy, {first_box});

    const u32 elements = word(rt, word(rt, container) + 0x14u);
    call(rt, ctx, guest::new_float_object, {second_box}, {float_at(rt, pair + 4u)});
    const u32 second_slot = elements + 4u;
    if (second_slot != second_box) call(rt, ctx, guest::holder_reset, {second_slot, word(rt, second_box)});
    call(rt, ctx, guest::holder_destroy, {second_box});

    call(rt, ctx, 0x08A76ABCu, {result, container});
    call(rt, ctx, guest::holder_destroy, {container});
    give(ctx, result);
}

// With `count` (a2) > 0: takes up to two numbers from the virtual +0x54 of objects[1] and objects[2] (a3; defaults
// 1.0 and 0.0) and passes them with a looked-up handle to 0x089772C0.
void func_089780E0(Runtime &rt, AllegrexContext &ctx) {
    const s32 count = signed_of(argument(ctx, 2));
    const u32 objects = argument(ctx, 3);
    GuestFrame frame(ctx, 0x40u);
    if (count <= 0) return;
    const u32 target_holder = frame.at(0x0u);
    const u32 name_holder = frame.at(0x4u);
    const u32 lookup = frame.at(0x8u);
    call(rt, ctx, 0x08978000u, {target_holder});
    call(rt, ctx, 0x08A6C410u, {name_holder, objects});
    call(rt, ctx, 0x08B20920u, {lookup, 0x08C8BDACu});
    const u32 name = word(rt, name_holder);
    if (name == 0u) call(rt, ctx, guest::null_object_check, {0x08CA2F8Cu});
    const u32 key = call(rt, ctx, 0x08A6BFFCu, {name});
    const u32 handle = call(rt, ctx, 0x08B20A54u, {lookup, key, 0u});

    float first_value = 1.0f;
    float second_value = 0.0f;
    if (count < 2) {
        give(ctx, 1u);
    } else {
        const u32 second = word(rt, objects + 4u);
        if (second == 0u) call(rt, ctx, guest::null_object_check, {0x08CA2F84u});
        first_value = call_float(rt, ctx, word(rt, word(rt, second) + 0x54u), {second});
        if (count < 3) {
            give(ctx, 1u);
        } else {
            const u32 third = word(rt, objects + 8u);
            if (third == 0u) call(rt, ctx, guest::null_object_check, {0x08CA2F84u});
            const u32 method = word(rt, word(rt, third) + 0x54u);
            give(ctx, method);
            second_value = call_float(rt, ctx, method, {third});
        }
    }

    const u32 target = word(rt, target_holder);
    if (target == 0u) call(rt, ctx, guest::null_object_check, {0x08CA2F94u});
    call(rt, ctx, 0x089772C0u, {target, handle}, {first_value, second_value});
    call(rt, ctx, guest::holder_destroy, {name_holder});
    call(rt, ctx, guest::holder_destroy, {target_holder});
}

} // namespace st_08970508
} // namespace gt::game

GT_DECOMP(0x08970508u, gt::game::st_08970508::func_08970508, gt::ReturnKind::Word);
GT_DECOMP(0x08970630u, gt::game::st_08970508::func_08970630, gt::ReturnKind::Word);
GT_DECOMP(0x08970938u, gt::game::st_08970508::func_08970938, gt::ReturnKind::Word);
GT_DECOMP(0x08970B80u, gt::game::st_08970508::func_08970B80, gt::ReturnKind::Word);
GT_DECOMP(0x08971294u, gt::game::st_08970508::func_08971294, gt::ReturnKind::Word);
GT_DECOMP(0x08971F10u, gt::game::st_08970508::func_08971F10, gt::ReturnKind::Word);
GT_DECOMP(0x08972E2Cu, gt::game::st_08970508::func_08972E2C, gt::ReturnKind::Word);
GT_DECOMP(0x08972EF0u, gt::game::st_08970508::func_08972EF0, gt::ReturnKind::Word);
GT_DECOMP(0x08975C10u, gt::game::st_08970508::func_08975C10, gt::ReturnKind::Word);
GT_DECOMP(0x08975D44u, gt::game::st_08970508::func_08975D44, gt::ReturnKind::Word);
GT_DECOMP(0x089762F4u, gt::game::st_08970508::func_089762F4, gt::ReturnKind::Word);
GT_DECOMP(0x089780E0u, gt::game::st_08970508::func_089780E0, gt::ReturnKind::Word);
