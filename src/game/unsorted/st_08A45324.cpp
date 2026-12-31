// Structured rewrites of functions from 08A45324 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08A4.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A45324 {

using namespace gt::game::structured;

namespace {

// Drops a text node: `text` is the string pointer (its header sits 0xC bytes before it); the shared empty text
// 0x08D74FD0 is left alone, otherwise 0x08B60804 drops a reference and, when none is left, 0x08B8542C frees the node
// with the caller's frame base `scratch`.
static void release_text_803(Runtime &rt, AllegrexContext &ctx, u32 text, u32 scratch) {
    const u32 header = text - 0xCu;
    if (header == &g_empty_string_sentinel) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {header, scratch});
}

} // namespace

} // namespace st_08A45324
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08A45324;

// Tail-calls 0x08A45188 with the word at 0x08CF68B0.
GT_FUNCTION(0x08A45324u, mBlob_fill_class, Word, (Game &game)) {
    return mBlob_register_members(game, g_mblob_class);
}

// (owner, count, record_slot): with count > 0, asks the record at *record_slot for a text (virtual +0xC), parses it
// (0x08B1E528) and either formats it into the frame+8 holder (0x08B85EB8, 0x08A6D2D4) or fills the frame+4 holder
// with the empty text (0x08A76AA0); the holder replaces the owner's text when it is not the owner's own slot, is
// destroyed, and both texts are released.
GT_FUNCTION(0x08A46F64u, adhoc_init_242DCC_GetParameter, Void, (Game &game, u32 owner, s32 count, Ptr<Object_08A46F64_2> record_slot)) {
    GT_FRAME(0x30u);
    const Saved saved(game.rt, game.ctx, frame, {{18u, 0x28u}, {17u, 0x24u}, {16u, 0x20u}, {31u, 0x2Cu}});
    if (count <= 0) return;
    const u32 record = record_slot->f0;
    if (record == 0u) gt_core_null_object_check(game);
    call_virtual(game, record, 0xCu, {frame.at(0x10u), record});
    const u32 result = get_value_by_name(game, word(game, frame.at(0x10u)));
    if (result != 0u) {
        GT_LOCAL(u32, dest, 8u);
        GT_LOCAL(u32, target, 0xCu);
        String_from_text(game, pointer_cast<Object_08B85EB8>(&dest), result, frame.at(0x2u));
        StringObject_make(game, &target, &dest);
        const u32 value = target;
        if (owner != address_of(target)) gt_core_holder_reset(game, owner, value);
        gt_core_holder_destroy(game, &target);
        release_text_803(game.rt, game.ctx, dest, frame.at(0x1u));
    } else {
        GT_LOCAL(u32, target, 4u);
        Holder_make_empty(game, address_of(target));
        const u32 value = target;
        if (owner != address_of(target)) gt_core_holder_reset(game, owner, value);
        gt_core_holder_destroy(game, &target);
    }
    release_text_803(game.rt, game.ctx, word(game, frame.at(0x10u)), frame.at(0x0u));
}

// (self, count, pair): returns at once (v0 untouched) when count < 2. Otherwise asks the two records at pair and
// pair+4 for texts (virtual +0xC into frame+8 and frame+0xC), combines them (0x08B0EFAC), builds an integer object in
// frame+4 (0x08A85B1C), stores it in `self` when it is not the frame slot, destroys the holder and releases both texts.
GT_FUNCTION(0x08A4B700u, pdistd_RenameFile, Void, (Game &game, u32 self, s32 count, Ptr<Object_08A4B700_2> pair)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    const Saved saved(game.rt, game.ctx, frame, {{18u, 0x18u}, {17u, 0x14u}, {16u, 0x10u}, {31u, 0x1Cu}});
    if (count < 2) return;

    const u32 first = pair->f0;
    if (first == 0u) gt_core_null_object_check(game);
    call_virtual(game, first, 0xCu, {address_of(local_8), first});

    const u32 second = pair->f4;
    if (second == 0u) gt_core_null_object_check(game);
    call_virtual(game, second, 0xCu, {address_of(local_C), second});

    const u32 combined = rename_file_3(game, local_8, local_C);
    adhoc_new_integer_object(game, address_of(local_4), combined);
    if (self != address_of(local_4)) gt_core_holder_reset(game, self, local_4);
    gt_core_holder_destroy(game, &local_4);

    release_text_803(game.rt, game.ctx, local_C, frame.at(1u));
    release_text_803(game.rt, game.ctx, local_8, frame.at(0u));
}

// Parses the run of ASCII digits at `text` into *out, returning the first non-digit; *out is cleared and the run read
// only when the first byte is a digit.
GT_FUNCTION(0x08A4CD7Cu, parse_decimal_number, Word, (Game &game, u32 cursor, Ptr<Object_08A4CD7C_1> out)) {
    const auto digit = [](u32 byte) { return ((byte - 0x30u) & 0xFFu) < 0xAu; };
    if (digit(*Ptr<u8>{cursor})) {
        u32 value = 0u;
        out->f0 = 0u;
        while (digit(*Ptr<u8>{cursor})) {
            value = value * 10u + (*Ptr<u8>{cursor} - 0x30u);
            ++cursor;
            out->f0 = value;
        }
    }
    return cursor;
}

// Advances the object's progress float at +0x28 by f12, stores it, and returns 1 when it is below the limit
// (float at +0x50 minus +0x48 minus 14 times the float at +0x20), else 0.
GT_FUNCTION(0x08A4CEDCu, advance_x_and_check_fit, Word, (Game &game, Ptr<Object_08A4CEDC> object, float step)) {
    const float scaled = psp_mul(object->f20, 14.0f);
    const float limit = object->width - object->offset_x - scaled;
    const float progress = object->progress + step;
    object->progress = progress;
    return progress < limit ? 1u : 0u;
}

// Tail-calls 0x08A4D3E0 with (1, 0xFFFF).
GT_FUNCTION(0x08A4D414u, func_08A4D414, Word, (Game &game)) {
    return initialize_static_module(game, 1u, 0xFFFFu);
}

// Lower-bound search over the table at self+0xC (10-byte records, signed halfword key at +0; count = the byte at +7)
// for key a1: low = 0, high = count - 1, halving while low < high. Returns the record whose key equals a1, else 0,
// with v1 = record key ^ key and a0 = table.
GT_FUNCTION(0x08A4DC8Cu, find_record_by_key, Word, (Game &game, Ptr<Object_08A4DC8C> self, u32 key)) {
    const Ptr<Object_08A4DC8C_record> table = self->record_table;
    s32 low = 0;
    s32 high = self->record_count - 1;
    while (low < high) {
        const s32 middle = (low + high) >> 1;
        if (table[middle].key < static_cast<s32>(key)) {
            low = middle + 1;
        } else {
            high = middle;
        }
    }
    const Ptr<Object_08A4DC8C_record> record = table + static_cast<u32>(low) * 10u;
    const u32 difference = static_cast<u32>(record->key) ^ key;
    return difference == 0u ? record.address : 0u;
}

// Tail-calls 0x08AF6CE0 with (the +0x18 word of the object at self+8, 0).
GT_FUNCTION(0x08A4DD3Cu, func_08A4DD3C, Void, (Game &game, Ptr<Object_08A4DC8C> texture)) {
    const Ptr<Object_08A4DD0C_answer> inner = texture->answer;
    func_08AF6CE0(game, inner->f18);
}

// Takes the pointer at self+0xA4, clears the field, and frees it with 0x08B35254 when it is not zero; returns it.
GT_FUNCTION(0x08A4DD4Cu, free_record_table, Void, (Game &game, Ptr<Object_08A4CD1C> self)) {
    const Ptr<Object_08A4DD6C> pointer = self->record_table;
    self->record_table = 0u;
    if (pointer == 0u) return;
    gt_libc_free(game, pointer);
}

// Reads up to eight hex digits from the string at *cursor (a1), advancing *cursor after each byte, and returns their
// value (a non-hex byte contributes 0xF); v1 = the value, a3 = the cursor.
GT_FUNCTION(0x08A4DFB4u, parse_hex_word, Word, (Game &game, Ptr<Object_08A4DFB4>, Ptr<Object_08A4DFB4_1> slot)) {
    u32 cursor = slot->cursor;
    u32 value = 0u;
    for (unsigned digits = 0; digits < 8u; ++digits) {
        const u32 byte = *Ptr<u8>{cursor};
        ++cursor;
        slot->cursor = cursor;
        u32 nibble = 0xFu;
        if (byte - 0x30u < 10u) nibble = byte - 0x30u;
        else if (byte - 0x61u < 6u) nibble = byte - 0x57u;
        else if (byte - 0x41u < 6u) nibble = byte - 0x37u;
        value = (value << 4) | (nibble & 0xFu);
    }
    return value;
}

} // namespace gt::game
