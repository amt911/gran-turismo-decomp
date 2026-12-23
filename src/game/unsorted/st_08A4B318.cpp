// Structured rewrites of functions from 08A4B318 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A4B318 {

using namespace gt::game::structured;

namespace {

// Hands `object` back after calling the release-build null check when it is null.
static u32 checked_object_092(Runtime &rt, AllegrexContext &ctx, u32 object) {
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CAED38u});
    return object;
}

// Stores the value of the temporary holder into `out` (unless they are the same holder) and destroys the temporary.
static void move_holder_092(Runtime &rt, AllegrexContext &ctx, u32 out, u32 temporary) {
    const u32 value = word(rt, temporary);
    if (out != temporary) call(rt, ctx, guest::holder_reset, {out, value});
    call(rt, ctx, guest::holder_destroy, {temporary});
}

// Drops one use of the string whose characters are at `text` (header 0xC bytes before); the shared empty one is left alone.
static void release_text_092(Runtime &rt, AllegrexContext &ctx, u32 text, u32 scratch) {
    constexpr u32 empty_header = 0x08D74FD0u;
    const u32 header = text - 0xCu;
    give(ctx, empty_header);
    if (header == empty_header) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {header, scratch});
}

// The body of 0x08A4B318 and 0x08A4B4A8, which differ only in the function that builds the 0x3C-byte record.
static void integer_from_record_092(Runtime &rt, AllegrexContext &ctx, u32 build_record) {
    const u32 out = argument(ctx, 0);
    const s32 count = signed_of(argument(ctx, 1));
    const u32 array = argument(ctx, 2);
    GuestFrame frame(ctx, 0xB0u);
    if (count < 2) return;

    const u32 source = checked_object_092(rt, ctx, word(rt, array));
    call_virtual(rt, ctx, source, 0xCu, {frame.at(8u), source});
    const u32 text = word(rt, frame.at(8u));

    u32 object = checked_object_092(rt, ctx, word(rt, array + 4u));
    const u32 first = call_virtual(rt, ctx, object, 0xDCu, {object, 0u});
    object = checked_object_092(rt, ctx, word(rt, array + 4u));
    const u32 second = call_virtual(rt, ctx, object, 0xD8u, {object});

    call(rt, ctx, build_record, {frame.at(0x50u), text, first, second});
    for (u32 offset = 0u; offset < 0x3Cu; offset += 4u) {
        put(rt, frame.at(0x10u + offset), word(rt, frame.at(0x50u + offset)));
    }

    const u32 temporary = frame.at(4u);
    call(rt, ctx, guest::new_integer_object, {temporary, word(rt, frame.at(0x10u))});
    move_holder_092(rt, ctx, out, temporary);
    release_text_092(rt, ctx, word(rt, frame.at(8u)), frame.at(0u));
}

// The body of 0x08A4B830 and 0x08A4B940, which differ only in the function that turns the string into an integer.
static void integer_from_text_092(Runtime &rt, AllegrexContext &ctx, u32 convert) {
    const u32 out = argument(ctx, 0);
    const s32 count = signed_of(argument(ctx, 1));
    const u32 array = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    if (count <= 0) return;

    give(ctx, count < 2 ? 1u : 0u);
    u32 flag = 0u;
    if (count >= 2) {
        const u32 option = checked_object_092(rt, ctx, word(rt, array + 4u));
        flag = call_virtual(rt, ctx, option, 0x3Cu, {option}) != 0u ? 1u : 0u;
    }
    const u32 source = checked_object_092(rt, ctx, word(rt, array));
    call_virtual(rt, ctx, source, 0xCu, {frame.at(8u), source});

    const u32 value = call(rt, ctx, convert, {word(rt, frame.at(8u)), flag});
    const u32 temporary = frame.at(4u);
    call(rt, ctx, guest::new_integer_object, {temporary, value});
    move_holder_092(rt, ctx, out, temporary);
    release_text_092(rt, ctx, word(rt, frame.at(8u)), frame.at(0u));
}

} // namespace

// With two or more arguments: builds a record (0x08B0F6F0) from the string of args[0] and the data of args[1], and stores its
// first word in the holder `out` as an integer object. (out, count, args)
void func_08A4B318(Runtime &rt, AllegrexContext &ctx) {
    integer_from_record_092(rt, ctx, 0x08B0F6F0u);
}

// Same as 0x08A4B318, with the record built by 0x08B0EF1C. (out, count, args)
void func_08A4B4A8(Runtime &rt, AllegrexContext &ctx) {
    integer_from_record_092(rt, ctx, 0x08B0EF1Cu);
}

// Converts the string of args[0] with 0x08B0F06C (flag: virtual +0x3C of args[1], when given) and stores the integer object
// in the holder `out`. (out, count, args)
void func_08A4B830(Runtime &rt, AllegrexContext &ctx) {
    integer_from_text_092(rt, ctx, 0x08B0F06Cu);
}

// Same as 0x08A4B830, converting with 0x08B0F0E8. (out, count, args)
void func_08A4B940(Runtime &rt, AllegrexContext &ctx) {
    integer_from_text_092(rt, ctx, 0x08B0F0E8u);
}

// Packs the data of args[0] into a new buffer (0x08B28AA4) and stores the object made from it in the holder `out`; if packing
// fails, `out` gets args[0] itself. (out, count, args)
void func_08A4BA50(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const s32 count = signed_of(argument(ctx, 1));
    const u32 args = argument(ctx, 2);
    GuestFrame frame(ctx, 0xD0u);
    if (count <= 0) return;

    const u32 holder = frame.at(0u);
    const u32 packer = frame.at(4u);
    call(rt, ctx, 0x08B27FA8u, {packer});
    u32 object = word(rt, args);
    put(rt, frame.at(8u), 9u);
    put(rt, frame.at(0xCu), 3u);
    object = checked_object_092(rt, ctx, object);
    const u32 data = call_virtual(rt, ctx, object, 0xDCu, {object, 0u});
    object = checked_object_092(rt, ctx, word(rt, args));
    const u32 length = call_virtual(rt, ctx, object, 0xD8u, {object});

    const u32 capacity = length + (length + 0xFFFEu) / 0xFFFFu * 8u + 0x20u;
    const u32 buffer = call(rt, ctx, guest::malloc, {capacity});
    const u32 packed = call(rt, ctx, 0x08B28AA4u, {packer, data, length, buffer, capacity});
    const u32 packed_size = word(rt, frame.at(0x98u));
    if (packed != 0u) {
        call(rt, ctx, 0x08A44D9Cu, {holder, buffer, packed_size, 1u});
        move_holder_092(rt, ctx, out, holder);
    } else {
        call(rt, ctx, guest::free, {buffer});
        if (args != out) call(rt, ctx, guest::holder_reset, {out, word(rt, args)});
    }
    call(rt, ctx, 0x08B27FECu, {packer});
}

// Unpacks the data of args[0] when it starts with the tag 0xFFF7EEC5 (then the negated size) and stores the object made from
// it in the holder `out`; otherwise `out` gets args[0] itself. (out, count, args)
void func_08A4BBC0(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const s32 count = signed_of(argument(ctx, 1));
    const u32 args = argument(ctx, 2);
    GuestFrame frame(ctx, 0x1850u);
    if (count <= 0) return;

    u32 object = checked_object_092(rt, ctx, word(rt, args));
    const u32 data = call_virtual(rt, ctx, object, 0xDCu, {object, 0u});
    object = checked_object_092(rt, ctx, word(rt, args));
    call_virtual(rt, ctx, object, 0xD8u, {object});

    constexpr u32 packed_tag = 0xFFF7EEC5u;
    const u32 tag = unaligned_word(rt, data);
    give(ctx, packed_tag);
    if (tag != packed_tag) {
        if (args != out) call(rt, ctx, guest::holder_reset, {out, word(rt, args)});
        return;
    }
    const u32 size = 0u - unaligned_word(rt, data + 4u);
    const u32 buffer = call(rt, ctx, guest::malloc, {size});
    const u32 holder = frame.at(0u);
    const u32 unpacker = frame.at(4u);
    call(rt, ctx, 0x08B26B74u, {unpacker, buffer, data, 1u});
    call(rt, ctx, 0x08B24DB4u, {unpacker});
    call(rt, ctx, 0x08A44D9Cu, {holder, buffer, size, 1u});
    move_holder_092(rt, ctx, out, holder);
}

} // namespace st_08A4B318
} // namespace gt::game

GT_DECOMP(0x08A4B318u, gt::game::st_08A4B318::func_08A4B318, gt::ReturnKind::Word);
GT_DECOMP(0x08A4B4A8u, gt::game::st_08A4B318::func_08A4B4A8, gt::ReturnKind::Word);
GT_DECOMP(0x08A4B830u, gt::game::st_08A4B318::func_08A4B830, gt::ReturnKind::Word);
GT_DECOMP(0x08A4B940u, gt::game::st_08A4B318::func_08A4B940, gt::ReturnKind::Word);
GT_DECOMP(0x08A4BA50u, gt::game::st_08A4B318::func_08A4BA50, gt::ReturnKind::Word);
GT_DECOMP(0x08A4BBC0u, gt::game::st_08A4B318::func_08A4BBC0, gt::ReturnKind::Word);
