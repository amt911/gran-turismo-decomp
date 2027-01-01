// Structured rewrites of functions from 08A4BCF0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CAF.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08AC.hpp"
#include "gt/types/08A4.hpp"
#include "gt/types/08C1.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A4BCF0 {

using namespace gt::game::structured;

namespace {

// Drops one reference of the counted string whose characters are at `data` (header 0xC bytes before, count at data - 4);
// the shared empty string is never counted. `allocator` is the stack byte handed to the deallocation.
static void release_string_093(Runtime &rt, AllegrexContext &ctx, u32 data, u32 allocator) {
    const u32 header = data - 0xCu;
    if (header == &g_empty_string_sentinel) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0) {
        call(rt, ctx, 0x08B8542Cu, {header, allocator});
    }
}

} // namespace

} // namespace st_08A4BCF0
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08A4BCF0;

// With count > 0, asks the source object (*holder_slot) for a string, turns the 64-bit value 0x08B0EA60 reads from it into
// a new object and stores that in `destination`.
GT_FUNCTION(0x08A4C1E0u, pdistd_GetDiskFreeSize, Void, (Game &game, u32 destination, s32 count, Ptr<Object_08A4C1E0_2> holder_slot)) {
    GT_FRAME(0x20u);
    if (count <= 0) return;

    const u32 source = holder_slot->f0;
    if (source == 0u) gt_core_null_object_check(game);
    const u32 text = frame.at(8u);
    call_virtual(game, source, 0x0Cu, {text, source});
    const u64 number = get_disk_free_size(game, word(game, text));
    GT_LOCAL(u32, made, 4u);
    new_long_holder_from_words(game, &made, 0u, static_cast<u32>(number), static_cast<u32>(number >> 32));
    if (destination != address_of(made)) gt_core_holder_reset(game, destination, made);
    gt_core_holder_destroy(game, &made);
      // the empty string it is compared with
    release_string_093(game.rt, game.ctx, word(game, text), frame.at(0u));
}

// With count > 0, asks the source object (*holder_slot) for a string, decodes it with 0x08C1CA2C into a temporary buffer
// and, if that succeeds, builds an object from a copy of the bytes and stores it in `destination`.
GT_FUNCTION(0x08A4C40Cu, pdistd_DecodeBase64, Void, (Game &game, u32 destination, s32 count, Ptr<Object_08A4C40C_2> holder_slot)) {
    GT_FRAME(0x30u);
    if (count <= 0) return;

    const u32 source = holder_slot->f0;
    if (source == 0u) gt_core_null_object_check(game);
    const u32 text = frame.at(8u);
    call_virtual(game, source, 0x0Cu, {text, source});

    const Ptr<Object_08C1CA2C_2> characters = word(game, text);
    const u32 length = word(game, characters - 0xCu);
    const Ptr<Object_08C1CA2C_1> buffer = allocate_with_retry(game, length);
    const s32 size = signed_of(decode_base64(game, frame.at(1u), buffer, characters, length));
    if (size >= 0) {
        const Ptr<Object_0880D054_2> copy = allocate_with_retry(game, static_cast<u32>(size));
        gt_libc_memcpy(game, copy, address_of(buffer->high_byte), static_cast<u32>(size));
        GT_LOCAL(u32, made, 4u);
        create_blob_holder_2(game, &made, copy, static_cast<u32>(size), 1u);
        if (destination != address_of(made)) gt_core_holder_reset(game, destination, made);
        gt_core_holder_destroy(game, &made);
    }
    gt_libc_free(game, buffer);
      // the empty string it is compared with
    release_string_093(game.rt, game.ctx, word(game, text), frame.at(0u));
}

// Runs a state object fed from the source objects in `sources` (one value for count 1; Y/N option letters and a text for
// count >= 2), waits for its answer and stores the fixed string for that answer in `destination`.
GT_FUNCTION(0x08A4C9A4u, MSystemDialog_open, Word, (Game &game, u32 destination, s32 count, Ptr<Object_08A4C9A4_2> sources)) {
    GT_FRAME(0x40u);
    GT_LOCAL(Object_08ACC6B4, state, 0x14u);
    create_dialog_state(game, address_of(state));

    if (count == 1) {
        const u32 source = sources->f0;
        if (source == 0u) gt_core_null_object_check(game);
        const u32 value = call_virtual(game, source, 0x3Cu, {source}).v0;
        func_08ACC8C0(game, &state, 0u, value);
    } else if (count >= 2) {
        const u32 first = sources->f0;
        if (first == 0u) gt_core_null_object_check(game);
        GT_LOCAL(u32, letters, 0xCu);
        call_virtual(game, first, 0x0Cu, {address_of(letters), first});

        const s32 length = s32_at(game, letters - 0xCu);
        // A string whose count (data - 4) is not negative is made private before a letter is read.
        const auto letter = [&](u32 index) {
            if (s32_at(game, letters - 4u) >= 0) String_leak_hard(game, &letters);
            return s8_at(game, letters + index);
        };
        u32 flags = 0u;
        if (length > 0 && letter(0u) == 'N') flags = 1u;
        if (length >= 2 && letter(1u) == 'Y') flags |= 0x10u;
        if (length >= 3 && letter(2u) == 'N') flags |= 0x100u;

        const u32 second = sources->f4;
        if (second == 0u) gt_core_null_object_check(game);
        GT_LOCAL(u32, text, 0x10u);
        call_virtual(game, second, 0x0Cu, {address_of(text), second});
        func_08ACC8D8(game, &state, flags, text);
        release_string_093(game.rt, game.ctx, text, frame.at(2u));
        release_string_093(game.rt, game.ctx, letters, frame.at(1u));
    }

    // -1 means no answer yet.
    while (func_08ACC93C(game, &state) == 0xFFFFFFFFu) {
        sleep_microseconds(game, 0x3E8u);
        if (query_exit_game_flag(game) != 0u) {
            abort_dialog(game, pointer_cast<Object_08ACC624>(&state));
            break;
        }
    }

    u32 answer_string;
    switch (func_08ACC93C(game, &state)) {
    case 0u: answer_string = text_08CAF0EC; break;
    case 1u: answer_string = text_08CAF0F4; break;
    case 2u: answer_string = text_08CAF0F8; break;
    case 3u: answer_string = text_08CAF0DC; break;
    default: answer_string = text_08CAF0E4; break;
    }
    GT_LOCAL(u32, literal, 4u);
    String_from_text(game, pointer_cast<Object_08B85EB8>(&literal), answer_string, frame.at(3u));
    GT_LOCAL(u32, made, 8u);
    StringObject_make(game, &made, &literal);
    if (destination != address_of(made)) gt_core_holder_reset(game, destination, made);
    gt_core_holder_destroy(game, &made);
      // the empty string it is compared with
    release_string_093(game.rt, game.ctx, literal, frame.at(0u));
    return finish_and_invoke_callback(game, &state);
}

// Calls 0x08A4D79C on the object with `setting`, then copies the object's floats at +0x34 / +0x38 to *out_x / *out_y.
GT_FUNCTION(0x08A4D9ECu, get_text_end_position, Void, (Game &game, Ptr<Object_08A4D9EC> object, Ptr<float> out_x, Ptr<float> out_y, u32 setting)) {
    GT_FRAME(0x10u);
    lay_out_text(game, pointer_cast<Object_08A4CDD8>(object), setting, 0u, 0u, 1u);
    // One at a time: an output may alias the second field.
    *out_x = object->end_x;
    *out_y = object->end_y;
}

// Reloads the object's handle at +0xA4 from `source`: releases the old one (0x08A4DD4C), reads a record with 0x08B10204
// and, if its handle is not zero, opens it (0x08A4DD6C) and stores it. Returns 0.
GT_FUNCTION(0x08A4DDB8u, reload_texture_file, Void, (Game &game, Ptr<Object_08A4CD1C> object, u32 source)) {
    GT_FRAME(0x90u);
    if (object->record_table != 0u) free_record_table(game, object);

    const u32 loaded = frame.at(0x40u);
    request_file_with_zero_pair_2(game, loaded, source, 1u);
    const u32 record = frame.at(0u);
    for (u32 offset = 0u; offset < 0x3Cu; offset += 4u) put(game, record + offset, word(game, loaded + offset));

    const Ptr<Object_08A4DD6C> handle = word(game, record + 0x20u);
    if (handle != 0u) {
        relocate_and_place_textures(game, handle);
        object->record_table = handle;
    }
}

// Builds a scratch context for `object`, makes an item from the string `text` (by 0x08A4E198 when the object's flag 0x1000 is
// set, else by 0x08A4E084 with its length), hands the object to 0x08A4E6F4 and returns the item.
GT_FUNCTION(0x08A4E58Cu, print_text, Void, (Game &game, Ptr<Object_08A4CDD8> object, u32 text, u32 measure_flag)) {
    const u32 inverted = (measure_flag & 0xFFu) ^ 1u;
    GT_FRAME(0x40u);
    GT_LOCAL(Object_08A4DE78, scratch, 0u);
    Class_08CD1EF8_construct_2(game, &scratch, object, inverted);
    if ((object->flags & 0x1000u) != 0u) {
        layout_marked_up_text(game, pointer_cast<Object_08A4DFB4>(&scratch), text);
    } else {
        const u32 length = gt_libc_strlen(game, text);
        Class_08CD1EF8_layout_plain_text(game, &scratch, text, length);
    }
    update_and_draw_sprites(game, object, 0u, inverted);
    Class_08CD1EF8_destroy(game, &scratch);
}

} // namespace gt::game
