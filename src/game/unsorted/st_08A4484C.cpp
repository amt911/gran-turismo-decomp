// Structured rewrites of functions from 08A4484C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CAD.hpp"
#include "gt/globals/08CAE.hpp"
#include "gt/globals/08CAF.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08A5.hpp"
#include "gt/types/08A4.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A4484C {

using namespace gt::game::structured;

namespace {

// Drops one reference of the string whose characters start at `data`, freeing it with the last one; the shared empty string
// is left alone. `scratch` is a stack byte the free routine takes.
static void release_string_091(Runtime &rt, AllegrexContext &ctx, u32 data, u32 scratch) {
    const u32 header = data - 0xCu;
    if (header == &g_empty_string_sentinel) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0) {
        call(rt, ctx, 0x08B8542Cu, {header, scratch});
    }
}

// Stores the object held at `holder` into the table entry `entry`, then destroys the temporary holder.
static void move_into_entry_091(Runtime &rt, AllegrexContext &ctx, u32 entry, u32 holder) {
    if (entry != holder) call(rt, ctx, guest::holder_reset, {entry, word(rt, holder)});
    call(rt, ctx, guest::holder_destroy, {holder});
}

// table[key] = a new integer object with the value read from `source`; `holder` is the stack slot for the temporary.
static void put_integer_091(Runtime &rt, AllegrexContext &ctx, u32 table, u32 key, u32 source, u32 holder) {
    const u32 entry = call(rt, ctx, 0x08A6BBE8u, {table, key});
    call(rt, ctx, guest::new_integer_object, {holder, word(rt, source)});
    move_into_entry_091(rt, ctx, entry, holder);
}

// A virtual call that also tells what the callee left in a1, which the next call of the comparison receives.
static GuestResult call_method_091(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, u32 second_argument) {
    const u32 table = word(rt, object);
    const u32 target = word(rt, table + slot);
    give_pair(ctx, target, table);
    return call_full(rt, ctx, target, {object, second_argument});
}

// Makes a bool object in `output`: whether the two records differ (`when_different`) or are equal. They are equal when
// virtual +0xD8 gives the same size for both and the bytes at virtual +0xDC match.
static void compare_records_091(Runtime &rt, AllegrexContext &ctx, bool when_different) {
    const u32 record = argument(ctx, 0);
    const u32 output = argument(ctx, 1);
    const u32 other_slot = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    const GuestResult size = call_method_091(rt, ctx, record, 0xD8u, output);
    u32 leftover = size.a1;
    u32 other = word(rt, other_slot);
    if (other == 0u) leftover = call_full(rt, ctx, guest::null_object_check, {text_08CADDF4, leftover}).a1;
    const GuestResult other_size = call_method_091(rt, ctx, other, 0xD8u, leftover);
    leftover = other_size.a1;

    u32 holder = frame.at(0u);
    if (size.v0 != other_size.v0) {
        call(rt, ctx, guest::new_bool_object, {holder, when_different ? 1u : 0u});
    } else {
        const GuestResult bytes = call_method_091(rt, ctx, record, 0xDCu, 0u);
        leftover = bytes.a1;
        other = word(rt, other_slot);
        if (other == 0u) leftover = call_full(rt, ctx, guest::null_object_check, {text_08CADDF4, leftover}).a1;
        const GuestResult other_bytes = call_method_091(rt, ctx, other, 0xDCu, 0u);
        const GuestResult length = call_method_091(rt, ctx, record, 0xD8u, other_bytes.a1);
        const u32 order = call(rt, ctx, guest::memcmp, {bytes.v0, other_bytes.v0, length.v0});
        holder = frame.at(4u);
        const bool answer = when_different ? order != 0u : order == 0u;
        call(rt, ctx, guest::new_bool_object, {holder, answer ? 1u : 0u});
    }
    leftover = word(rt, holder);
    if (output != holder) leftover = call_full(rt, ctx, guest::holder_reset, {output, leftover}).a1;
    call(rt, ctx, guest::holder_destroy, {holder, leftover});
}

} // namespace

} // namespace st_08A4484C
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08A4484C;

// Refreshes the object's cached copy (+0x14, key at +0x18) from the owner in *owner_slot (virtual +0xD8 gives the key),
// then copies the owner's data (virtual +0xDC) into it.
GT_FUNCTION(0x08A4484Cu, mBlob_refresh_cached_data, Word, (Game &game, Ptr<mBlob> object, Ptr<Object_08A4484C_1> owner_slot)) {
    u32 result = 0u;
    u32 key = 0u;
    Ptr<u8> data = 0u;
    {
        GT_FRAME(0x20u);
        u32 owner = owner_slot->f0;
        if (owner == 0u) gt_core_null_object_check(game);
        key = call_virtual(game, owner, 0xD8u, {owner}).v0;
        if (key != object->size) {
            if (object->ownership_flag != 0u && object->buffer != 0u) {
                gt_libc_free(game, object->buffer);
            }
            object->buffer = 0u;
            if (key != 0u) {
                object->buffer = allocate_with_retry(game, key);
                object->ownership_flag = 1u;
            }
            object->size = key;
        }
        owner = owner_slot->f0;
        if (owner == 0u) gt_core_null_object_check(game);
        data = (result = call_virtual(game, owner, 0xDCu, {owner, 0u}).v0);
    }
    if (data != 0u && key != 0u) return gt_libc_memcpy(game, object->buffer, data, key);
    return result;
}

// (output holder, argument count, arguments): parses the first argument's string into a 0x3C-byte record and stores a
// table of six of its values (five from the record and a zero).
GT_FUNCTION(0x08A4ABE4u, pdistd_GetFileStatus, Void, (Game &game, u32 output, s32 count, Ptr<Object_08A4ABE4_2> arguments)) {
    GT_FRAME(0xD0u);
    if (count <= 0) return;
    const u32 source = arguments->f0;
    if (source == 0u) gt_core_null_object_check(game);
    GT_LOCAL(u32, text, 0x20u);
    const u32 parsed = frame.at(0x70u);
    const u32 record = frame.at(0x28u);
    call_virtual(game, source, 0xCu, {address_of(text), source});
    get_file_status(game, parsed, text);
    for (u32 offset = 0u; offset < 0x3Cu; offset += 4u) put(game, record + offset, word(game, parsed + offset));
    GT_LOCAL(u32, table, 0x24u);
    func_08A6BA44(game, &table);
    put_integer_091(game.rt, game.ctx, address_of(table), text_08CAEFD8, record, frame.at(0x1Cu));
    put_integer_091(game.rt, game.ctx, address_of(table), text_08CAEFE0, record + 4u, frame.at(0x18u));
    put_integer_091(game.rt, game.ctx, address_of(table), text_08CAEFE8, record + 8u, frame.at(0x14u));
    put_integer_091(game.rt, game.ctx, address_of(table), text_08CAEFF4, record + 0x18u, frame.at(0x10u));

    const u32 long_entry = get_or_insert_value_by_text(game, &table, text_08CAF004);
    GT_LOCAL(u32, long_holder, 0xCu);
    adhoc_new_long_object(game, &long_holder, 0u, word(game, record + 0x10u), word(game, record + 0x14u));
    move_into_entry_091(game.rt, game.ctx, long_entry, address_of(long_holder));

    const u32 zero_entry = get_or_insert_value_by_text(game, &table, text_08CAF00C);
    const u32 zero_holder = frame.at(8u);
    adhoc_new_integer_object(game, zero_holder, 0u);
    move_into_entry_091(game.rt, game.ctx, zero_entry, zero_holder);

    GT_LOCAL(u32, holder, 4u);
    Holder_copy_3(game, address_of(holder), &table);
    if (output != address_of(holder)) gt_core_holder_reset(game, output, holder);
    gt_core_holder_destroy(game, &holder);
    gt_core_holder_destroy(game, &table);
    const u32 data = text;
    release_string_091(game.rt, game.ctx, data, frame.at(0u));
}

// (output holder, argument count, arguments): reads the descriptor of the path given by the first argument and stores a
// table of its fields (four integers, a string and a zero).
GT_FUNCTION(0x08A4AFB4u, pdistd_ReadFile, Void, (Game &game, u32 output, s32 count, Ptr<Object_08A4AFB4_2> arguments)) {
    GT_FRAME(0x110u);
    if (count <= 0) return;
    const u32 source = arguments->f0;
    if (source == 0u) gt_core_null_object_check(game);
    GT_LOCAL(u32, path, 0x1Cu);
    const u32 descriptor = frame.at(0x70u);
    const u32 copy = frame.at(0x30u);
    const u32 filled = frame.at(0xB0u);
    call_virtual(game, source, 0xCu, {address_of(path), source});
    const u32 characters = path;
    reset_fields_and_records(game, descriptor);
    request_file_with_zero_pair_2(game, filled, characters, 1u);
    for (u32 offset = 0u; offset < 0x3Cu; offset += 4u) put(game, copy + offset, word(game, filled + offset));
    for (u32 offset = 0u; offset < 0x3Cu; offset += 4u) put(game, descriptor + offset, word(game, copy + offset));
    GT_LOCAL(Object_08A5BAD8, name, 0x20u);
    Holder_copy_2(game, address_of(name), &g_empty_holder);
    if (word(game, descriptor) == 0u) {
        GT_LOCAL(u32, temporary, 0x28u);
        create_blob_holder_2(game, &temporary, word(game, descriptor + 0x20u), word(game, descriptor + 0x10u), 1u);
        gt_core_holder_reset(game, &name, temporary);
        gt_core_holder_destroy(game, &temporary);
    }
    GT_LOCAL(u32, table, 0x24u);
    func_08A6BA44(game, &table);
    put_integer_091(game.rt, game.ctx, address_of(table), text_08CAEFD8, descriptor, frame.at(0x18u));
    put_integer_091(game.rt, game.ctx, address_of(table), text_08CAEFE0, descriptor + 4u, frame.at(0x14u));
    put_integer_091(game.rt, game.ctx, address_of(table), text_08CAEFE8, descriptor + 8u, frame.at(0x10u));
    put_integer_091(game.rt, game.ctx, address_of(table), text_08CAEFF4, descriptor + 0x18u, frame.at(0xCu));

    const u32 name_entry = get_or_insert_value_by_text(game, &table, text_08CAF014);
    if (name_entry != address_of(name)) gt_core_holder_reset(game, name_entry, name.core);

    const u32 zero_entry = get_or_insert_value_by_text(game, &table, text_08CAF00C);
    const u32 zero_holder = frame.at(8u);
    adhoc_new_integer_object(game, zero_holder, 0u);
    move_into_entry_091(game.rt, game.ctx, zero_entry, zero_holder);

    GT_LOCAL(u32, holder, 4u);
    Holder_copy_3(game, address_of(holder), &table);
    if (output != address_of(holder)) gt_core_holder_reset(game, output, holder);
    gt_core_holder_destroy(game, &holder);
    gt_core_holder_destroy(game, &table);
    gt_core_holder_destroy(game, &name.core);
    const u32 data = path;
    release_string_091(game.rt, game.ctx, data, frame.at(0u));
}

} // namespace gt::game

