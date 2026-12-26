// Structured rewrites of functions from 08A45324 on, in address order (each was a register-style body before; same address, same behaviour).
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
    if (header == 0x08D74FD0u) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {header, scratch});
}

} // namespace

} // namespace st_08A45324
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08A45324;

// Tail-calls 0x08A45188 with the word at 0x08CF68B0.
GT_FUNCTION(0x08A45324u, func_08A45324, Word, (Game &game)) {
    return func_08A45188(game, word(game, 0x08CF68B0u));
}

// (owner, count, record_slot): with count > 0, asks the record at *record_slot for a text (virtual +0xC), parses it
// (0x08B1E528) and either formats it into the frame+8 holder (0x08B85EB8, 0x08A6D2D4) or fills the frame+4 holder
// with the empty text (0x08A76AA0); the holder replaces the owner's text when it is not the owner's own slot, is
// destroyed, and both texts are released.
GT_FUNCTION(0x08A46F64u, adhoc_init_242DCC_GetParameter, Void, (Game &game, u32 owner, s32 count, u32 record_slot)) {
    Frame frame(game, 0x30u);
    const Saved saved(game.rt, game.ctx, frame, {{18u, 0x28u}, {17u, 0x24u}, {16u, 0x20u}, {31u, 0x2Cu}});
    if (count <= 0) return;
    const u32 record = word(game, record_slot);
    if (record == 0u) gt_core_null_object_check(game);
    call_virtual(game, record, 0xCu, {frame.at(0x10u), record});
    const u32 result = func_08B1E528(game, word(game, frame.at(0x10u)));
    if (result != 0u) {
        const u32 dest = frame.at(0x8u);
        const u32 target = frame.at(0xCu);
        func_08B85EB8(game, dest, result, frame.at(0x2u));
        func_08A6D2D4(game, target, dest);
        const u32 value = word(game, target);
        if (owner != target) gt_core_holder_reset(game, owner, value);
        gt_core_holder_destroy(game, target);
        release_text_803(game.rt, game.ctx, word(game, dest), frame.at(0x1u));
    } else {
        const u32 target = frame.at(0x4u);
        func_08A76AA0(game, target);
        const u32 value = word(game, target);
        if (owner != target) gt_core_holder_reset(game, owner, value);
        gt_core_holder_destroy(game, target);
    }
    release_text_803(game.rt, game.ctx, word(game, frame.at(0x10u)), frame.at(0x0u));
}

// (self, count, pair): returns at once (v0 untouched) when count < 2. Otherwise asks the two records at pair and
// pair+4 for texts (virtual +0xC into frame+8 and frame+0xC), combines them (0x08B0EFAC), builds an integer object in
// frame+4 (0x08A85B1C), stores it in `self` when it is not the frame slot, destroys the holder and releases both texts.
GT_FUNCTION(0x08A4B700u, pdistd_RenameFile, Void, (Game &game, u32 self, s32 count, u32 pair)) {
    Frame frame(game, 0x20u);
    const Saved saved(game.rt, game.ctx, frame, {{18u, 0x18u}, {17u, 0x14u}, {16u, 0x10u}, {31u, 0x1Cu}});
    if (count < 2) return;

    const u32 first = word(game, pair);
    if (first == 0u) gt_core_null_object_check(game);
    call_virtual(game, first, 0xCu, {frame.at(8u), first});

    const u32 second = word(game, pair + 4u);
    if (second == 0u) gt_core_null_object_check(game);
    call_virtual(game, second, 0xCu, {frame.at(0xCu), second});

    const u32 combined = func_08B0EFAC(game, word(game, frame.at(8u)), word(game, frame.at(0xCu)));
    adhoc_new_integer_object(game, frame.at(4u), combined);
    if (self != frame.at(4u)) gt_core_holder_reset(game, self, word(game, frame.at(4u)));
    gt_core_holder_destroy(game, frame.at(4u));

    release_text_803(game.rt, game.ctx, word(game, frame.at(0xCu)), frame.at(1u));
    release_text_803(game.rt, game.ctx, word(game, frame.at(8u)), frame.at(0u));
}

// Parses the run of ASCII digits at `text` into *out, returning the first non-digit; *out is cleared and the run read
// only when the first byte is a digit.
GT_FUNCTION(0x08A4CD7Cu, func_08A4CD7C, Word, (Game &game, u32 cursor, u32 out)) {
    const auto digit = [](u32 byte) { return ((byte - 0x30u) & 0xFFu) < 0xAu; };
    if (digit(u8_at(game, cursor))) {
        u32 value = 0u;
        put(game, out, 0u);
        while (digit(u8_at(game, cursor))) {
            value = value * 10u + (u8_at(game, cursor) - 0x30u);
            ++cursor;
            put(game, out, value);
        }
    }
    return cursor;
}

// Advances the object's progress float at +0x28 by f12, stores it, and returns 1 when it is below the limit
// (float at +0x50 minus +0x48 minus 14 times the float at +0x20), else 0.
GT_FUNCTION(0x08A4CEDCu, func_08A4CEDC, Word, (Game &game, u32 object, float f0)) {
    const float scaled = psp_mul(float_at(game, object + 0x20u), 14.0f);
    const float limit = float_at(game, object + 0x50u) - float_at(game, object + 0x48u) - scaled;
    const float progress = float_at(game, object + 0x28u) + f0;
    put_float(game, object + 0x28u, progress);
    return progress < limit ? 1u : 0u;
}

// Tail-calls 0x08A4D3E0 with (1, 0xFFFF).
GT_FUNCTION(0x08A4D414u, func_08A4D414, Word, (Game &game)) {
    return func_08A4D3E0(game, 1u, 0xFFFFu);
}

// Lower-bound search over the table at self+0xC (10-byte records, signed halfword key at +0; count = the byte at +7)
// for key a1: low = 0, high = count - 1, halving while low < high. Returns the record whose key equals a1, else 0,
// with v1 = record key ^ key and a0 = table.
GT_FUNCTION(0x08A4DC8Cu, func_08A4DC8C, Word, (Game &game, u32 self, u32 key)) {
    const u32 table = word(game, self + 0xCu);
    s32 low = 0;
    s32 high = s8_at(game, self + 7u) - 1;
    while (low < high) {
        const s32 middle = (low + high) >> 1;
        if (s16_at(game, table + static_cast<u32>(middle) * 10u) < static_cast<s32>(key)) {
            low = middle + 1;
        } else {
            high = middle;
        }
    }
    const u32 record = table + static_cast<u32>(low) * 10u;
    const u32 difference = static_cast<u32>(s16_at(game, record)) ^ key;
    return difference == 0u ? record : 0u;
}

// Tail-calls 0x08AF6CE0 with (the +0x18 word of the object at self+8, 0).
GT_FUNCTION(0x08A4DD3Cu, func_08A4DD3C, Void, (Game &game, u32 a0)) {
    const u32 inner = word(game, a0 + 8u);
    func_08AF6CE0(game, word(game, inner + 0x18u));
}

// Takes the pointer at self+0xA4, clears the field, and frees it with 0x08B35254 when it is not zero; returns it.
GT_FUNCTION(0x08A4DD4Cu, func_08A4DD4C, Void, (Game &game, u32 self)) {
    const u32 pointer = word(game, self + 0xA4u);
    put(game, self + 0xA4u, 0u);
    if (pointer == 0u) return;
    gt_libc_free(game, pointer);
}

// Reads up to eight hex digits from the string at *cursor (a1), advancing *cursor after each byte, and returns their
// value (a non-hex byte contributes 0xF); v1 = the value, a3 = the cursor.
GT_FUNCTION(0x08A4DFB4u, func_08A4DFB4, Word, (Game &game, u32, u32 slot)) {
    u32 cursor = word(game, slot);
    u32 value = 0u;
    for (unsigned digits = 0; digits < 8u; ++digits) {
        const u32 byte = u8_at(game, cursor);
        ++cursor;
        put(game, slot, cursor);
        u32 nibble = 0xFu;
        if (byte - 0x30u < 10u) nibble = byte - 0x30u;
        else if (byte - 0x61u < 6u) nibble = byte - 0x57u;
        else if (byte - 0x41u < 6u) nibble = byte - 0x37u;
        value = (value << 4) | (nibble & 0xFu);
    }
    return value;
}

} // namespace gt::game
