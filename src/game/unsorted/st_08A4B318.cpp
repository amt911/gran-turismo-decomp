// Structured rewrites of functions from 08A4B318 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CAE.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08B2.hpp"
#include "gt/types/08A4.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A4B318 {

using namespace gt::game::structured;

namespace {

// Hands `object` back after calling the release-build null check when it is null.
static u32 checked_object_092(Runtime &rt, AllegrexContext &ctx, u32 object) {
    if (object == 0u) call(rt, ctx, guest::null_object_check, {text_08CAED38});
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
    constexpr u32 empty_header = &g_empty_string_sentinel;
    const u32 header = text - 0xCu;
    give(ctx, empty_header);
    if (header == empty_header) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {header, scratch});
}

} // namespace

} // namespace st_08A4B318
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08A4B318;

// The body of 0x08A4B318 and 0x08A4B4A8, which differ only in the function that builds the 0x3C-byte record.
static void integer_from_record_092(Game &game, u32 out, s32 count, u32 array, u32 build_record) {
    GT_FRAME(0xB0u);
    if (count < 2) return;

    const u32 source = checked_object_092(game.rt, game.ctx, word(game, array));
    call_virtual(game, source, 0xCu, {frame.at(8u), source});
    const u32 text = word(game, frame.at(8u));

    u32 object = checked_object_092(game.rt, game.ctx, word(game, array + 4u));
    const u32 first = call_virtual(game, object, 0xDCu, {object, 0u}).v0;
    object = checked_object_092(game.rt, game.ctx, word(game, array + 4u));
    const u32 second = call_virtual(game, object, 0xD8u, {object}).v0;

    call_address(game, build_record, {frame.at(0x50u), text, first, second});
    for (u32 offset = 0u; offset < 0x3Cu; offset += 4u) {
        put(game, frame.at(0x10u + offset), word(game, frame.at(0x50u + offset)));
    }

    const u32 temporary = frame.at(4u);
    adhoc_new_integer_object(game, temporary, word(game, frame.at(0x10u)));
    move_holder_092(game.rt, game.ctx, out, temporary);
    release_text_092(game.rt, game.ctx, word(game, frame.at(8u)), frame.at(0u));
}

// The body of 0x08A4B830 and 0x08A4B940, which differ only in the function that turns the string into an integer.
static void integer_from_text_092(Game &game, u32 out, s32 count, u32 array, u32 convert) {
    GT_FRAME(0x30u);
    if (count <= 0) return;

    u32 flag = 0u;
    if (count >= 2) {
        const u32 option = checked_object_092(game.rt, game.ctx, word(game, array + 4u));
        flag = call_virtual(game, option, 0x3Cu, {option}).v0 != 0u ? 1u : 0u;
    }
    const u32 source = checked_object_092(game.rt, game.ctx, word(game, array));
    call_virtual(game, source, 0xCu, {frame.at(8u), source});

    const u32 value = call_address(game, convert, {word(game, frame.at(8u)), flag}).v0;
    const u32 temporary = frame.at(4u);
    adhoc_new_integer_object(game, temporary, value);
    move_holder_092(game.rt, game.ctx, out, temporary);
    release_text_092(game.rt, game.ctx, word(game, frame.at(8u)), frame.at(0u));
}

// With two or more arguments: builds a record (0x08B0F6F0) from the string of args[0] and the data of args[1], and stores its
// first word in the holder `out` as an integer object. (out, count, args)
GT_FUNCTION(0x08A4B318u, pdistd_WriteFile, Void, (Game &game, u32 out, s32 count, u32 array)) {
    integer_from_record_092(game, out, count, array, 0x08B0F6F0u);
}

// Same as 0x08A4B318, with the record built by 0x08B0EF1C. (out, count, args)
GT_FUNCTION(0x08A4B4A8u, pdistd_AppendFile, Void, (Game &game, u32 out, s32 count, u32 array)) {
    integer_from_record_092(game, out, count, array, 0x08B0EF1Cu);
}

// Converts the string of args[0] with 0x08B0F06C (flag: virtual +0x3C of args[1], when given) and stores the integer object
// in the holder `out`. (out, count, args)
GT_FUNCTION(0x08A4B830u, pdistd_MakeDirectory, Void, (Game &game, u32 out, s32 count, u32 array)) {
    integer_from_text_092(game, out, count, array, 0x08B0F06Cu);
}

// Same as 0x08A4B830, converting with 0x08B0F0E8. (out, count, args)
GT_FUNCTION(0x08A4B940u, pdistd_RemoveDirectory, Void, (Game &game, u32 out, s32 count, u32 array)) {
    integer_from_text_092(game, out, count, array, 0x08B0F0E8u);
}

// Packs the data of args[0] into a new buffer (0x08B28AA4) and stores the object made from it in the holder `out`; if packing
// fails, `out` gets args[0] itself. (out, count, args)
GT_FUNCTION(0x08A4BA50u, pdistd_Deflate, Void, (Game &game, u32 out, s32 count, Ptr<Object_08A4BA50_2> args)) {
    GT_FRAME(0xD0u);
    if (count <= 0) return;

    GT_LOCAL(u32, holder, 0u);
    GT_LOCAL(Object_08B272A0, packer, 4u);
    Class_08CD9678_construct_2(game, &packer);
    u32 object = args->f0;
    packer.compression_mode = 9u;
    packer.compression_state = 3u;
    object = checked_object_092(game.rt, game.ctx, object);
    const Ptr<u8> data = call_virtual(game, object, 0xDCu, {object, 0u}).v0;
    object = checked_object_092(game.rt, game.ctx, args->f0);
    const u32 length = call_virtual(game, object, 0xD8u, {object}).v0;

    const u32 capacity = length + (length + 0xFFFEu) / 0xFFFFu * 8u + 0x20u;
    const Ptr<Object_0880D054_2> buffer = static_cast<u32>(gt_libc_malloc(game, capacity));
    const u32 packed = set_buffers_and_compress(game, &packer, data, length, address_of(buffer->buffer[0u]), capacity);
    const u32 packed_size = packer.compressed_size;
    if (packed != 0u) {
        create_blob_holder_2(game, &holder, buffer, packed_size, 1u);
        move_holder_092(game.rt, game.ctx, out, address_of(holder));
    } else {
        gt_libc_free(game, buffer);
        if (args != out) gt_core_holder_reset(game, out, args->f0);
    }
    Class_08CD9678_destroy(game, &packer);
}

// Unpacks the data of args[0] when it starts with the tag 0xFFF7EEC5 (then the negated size) and stores the object made from
// it in the holder `out`; otherwise `out` gets args[0] itself. (out, count, args)
GT_FUNCTION(0x08A4BBC0u, pdistd_Inflate, Void, (Game &game, u32 out, s32 count, Ptr<Object_08A4BBC0_2> args)) {
    GT_FRAME(0x1850u);
    if (count <= 0) return;

    u32 object = checked_object_092(game.rt, game.ctx, args->f0);
    const u32 data = call_virtual(game, object, 0xDCu, {object, 0u}).v0;
    object = checked_object_092(game.rt, game.ctx, args->f0);
    call_virtual(game, object, 0xD8u, {object});

    constexpr u32 packed_tag = 0xFFF7EEC5u;
    const u32 tag = unaligned_word(game, data);
    if (tag != packed_tag) {
        if (args != out) gt_core_holder_reset(game, out, args->f0);
        return;
    }
    const u32 size = 0u - unaligned_word(game, data + 4u);
    const Ptr<Object_0880D054_2> buffer = static_cast<u32>(gt_libc_malloc(game, size));
    GT_LOCAL(u32, holder, 0u);
    GT_LOCAL(Object_08B24DA4, unpacker, 4u);
    Class_08CD9648_construct_3(game, &unpacker, buffer, data, 1u);
    Class_08CD9648_destroy(game, &unpacker);
    create_blob_holder_2(game, &holder, buffer, size, 1u);
    move_holder_092(game.rt, game.ctx, out, address_of(holder));
}

} // namespace gt::game
