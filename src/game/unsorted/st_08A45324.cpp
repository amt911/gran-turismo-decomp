// Structured rewrites of functions from 08A45324 on, in address order (each was a register-style body before; same address, same behaviour).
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

// Tail-calls 0x08A45188 with the word at 0x08CF68B0.
void func_08A45324(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08CF0000u);
    tail_call(ctx, 0x08A45188u, {word(rt, 0x08CF68B0u)});
}

// (owner, count, record_slot): with count > 0, asks the record at *record_slot for a text (virtual +0xC), parses it
// (0x08B1E528) and either formats it into the frame+8 holder (0x08B85EB8, 0x08A6D2D4) or fills the frame+4 holder
// with the empty text (0x08A76AA0); the holder replaces the owner's text when it is not the owner's own slot, is
// destroyed, and both texts are released.
void func_08A46F64(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    const s32 count = signed_of(argument(ctx, 1));
    const u32 record_slot = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    const Saved saved(rt, ctx, frame, {{18u, 0x28u}, {17u, 0x24u}, {16u, 0x20u}, {31u, 0x2Cu}});
    if (count <= 0) return;
    const u32 record = word(rt, record_slot);
    if (record == 0u) call(rt, ctx, guest::null_object_check, {0x08CAEA9Cu});
    call_virtual(rt, ctx, record, 0xCu, {frame.at(0x10u), record});
    const u32 result = call(rt, ctx, 0x08B1E528u, {word(rt, frame.at(0x10u))});
    if (result != 0u) {
        const u32 dest = frame.at(0x8u);
        const u32 target = frame.at(0xCu);
        call(rt, ctx, 0x08B85EB8u, {dest, result, frame.at(0x2u)});
        call(rt, ctx, 0x08A6D2D4u, {target, dest});
        const u32 value = word(rt, target);
        if (owner != target) call(rt, ctx, 0x08A5BAD8u, {owner, value});
        call(rt, ctx, guest::holder_destroy, {target});
        release_text_803(rt, ctx, word(rt, dest), frame.at(0x1u));
    } else {
        const u32 target = frame.at(0x4u);
        call(rt, ctx, 0x08A76AA0u, {target});
        const u32 value = word(rt, target);
        if (owner != target) call(rt, ctx, 0x08A5BAD8u, {owner, value});
        call(rt, ctx, guest::holder_destroy, {target});
    }
    release_text_803(rt, ctx, word(rt, frame.at(0x10u)), frame.at(0x0u));
}

// (self, count, pair): returns at once (v0 untouched) when count < 2. Otherwise asks the two records at pair and
// pair+4 for texts (virtual +0xC into frame+8 and frame+0xC), combines them (0x08B0EFAC), builds an integer object in
// frame+4 (0x08A85B1C), stores it in `self` when it is not the frame slot, destroys the holder and releases both texts.
void func_08A4B700(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const s32 count = signed_of(argument(ctx, 1));
    const u32 pair = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    const Saved saved(rt, ctx, frame, {{18u, 0x18u}, {17u, 0x14u}, {16u, 0x10u}, {31u, 0x1Cu}});
    if (count < 2) return;

    const u32 first = word(rt, pair);
    if (first == 0u) call(rt, ctx, guest::null_object_check, {0x08CAED38u});
    call_virtual(rt, ctx, first, 0xCu, {frame.at(8u), first});

    const u32 second = word(rt, pair + 4u);
    if (second == 0u) call(rt, ctx, guest::null_object_check, {0x08CAED38u});
    call_virtual(rt, ctx, second, 0xCu, {frame.at(0xCu), second});

    const u32 combined = call(rt, ctx, 0x08B0EFACu, {word(rt, frame.at(8u)), word(rt, frame.at(0xCu))});
    call(rt, ctx, guest::new_integer_object, {frame.at(4u), combined});
    if (self != frame.at(4u)) call(rt, ctx, guest::holder_reset, {self, word(rt, frame.at(4u))});
    call(rt, ctx, guest::holder_destroy, {frame.at(4u)});

    release_text_803(rt, ctx, word(rt, frame.at(0xCu)), frame.at(1u));
    release_text_803(rt, ctx, word(rt, frame.at(8u)), frame.at(0u));
}

// Parses the run of ASCII digits at `text` into *out, returning the first non-digit; *out is cleared and the run read
// only when the first byte is a digit.
void func_08A4CD7C(Runtime &rt, AllegrexContext &ctx) {
    const auto digit = [](u32 byte) { return ((byte - 0x30u) & 0xFFu) < 0xAu; };
    u32 cursor = argument(ctx, 0);
    const u32 out = argument(ctx, 1);
    if (digit(u8_at(rt, cursor))) {
        u32 value = 0u;
        put(rt, out, 0u);
        while (digit(u8_at(rt, cursor))) {
            value = value * 10u + (u8_at(rt, cursor) - 0x30u);
            ++cursor;
            put(rt, out, value);
        }
    }
    give(ctx, cursor);
}

// Advances the object's progress float at +0x28 by f12, stores it, and returns 1 when it is below the limit
// (float at +0x50 minus +0x48 minus 14 times the float at +0x20), else 0.
void func_08A4CEDC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const float scaled = psp_mul(float_at(rt, object + 0x20u), 14.0f);
    const float limit = float_at(rt, object + 0x50u) - float_at(rt, object + 0x48u) - scaled;
    const float progress = float_at(rt, object + 0x28u) + float_argument(ctx, 0);
    put_float(rt, object + 0x28u, progress);
    give(ctx, progress < limit ? 1u : 0u);
}

// Tail-calls 0x08A4D3E0 with (1, 0xFFFF).
void func_08A4D414(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08A4D3E0u, {1u, 0xFFFFu});
}

// Lower-bound search over the table at self+0xC (10-byte records, signed halfword key at +0; count = the byte at +7)
// for key a1: low = 0, high = count - 1, halving while low < high. Returns the record whose key equals a1, else 0,
// with v1 = record key ^ key and a0 = table.
void func_08A4DC8C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 key = argument(ctx, 1);
    const u32 table = word(rt, self + 0xCu);
    s32 low = 0;
    s32 high = s8_at(rt, self + 7u) - 1;
    while (low < high) {
        const s32 middle = (low + high) >> 1;
        if (s16_at(rt, table + static_cast<u32>(middle) * 10u) < static_cast<s32>(key)) {
            low = middle + 1;
        } else {
            high = middle;
        }
    }
    const u32 record = table + static_cast<u32>(low) * 10u;
    const u32 difference = static_cast<u32>(s16_at(rt, record)) ^ key;
    give_pair(ctx, difference == 0u ? record : 0u, difference);
}

// Tail-calls 0x08AF6CE0 with (the +0x18 word of the object at self+8, 0).
void func_08A4DD3C(Runtime &rt, AllegrexContext &ctx) {
    const u32 inner = word(rt, argument(ctx, 0) + 8u);
    give(ctx, inner);
    tail_call(ctx, 0x08AF6CE0u, {word(rt, inner + 0x18u), 0u});
}

// Takes the pointer at self+0xA4, clears the field, and frees it with 0x08B35254 when it is not zero; returns it.
void func_08A4DD4C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 pointer = word(rt, self + 0xA4u);
    put(rt, self + 0xA4u, 0u);
    give(ctx, pointer);
    if (pointer == 0u) return;
    tail_call(ctx, 0x08B35254u, {pointer});
}

// Reads up to eight hex digits from the string at *cursor (a1), advancing *cursor after each byte, and returns their
// value (a non-hex byte contributes 0xF); v1 = the value, a3 = the cursor.
void func_08A4DFB4(Runtime &rt, AllegrexContext &ctx) {
    const u32 slot = argument(ctx, 1);
    u32 cursor = word(rt, slot);
    u32 value = 0u;
    for (unsigned digits = 0; digits < 8u; ++digits) {
        const u32 byte = u8_at(rt, cursor);
        ++cursor;
        put(rt, slot, cursor);
        u32 nibble = 0xFu;
        if (byte - 0x30u < 10u) nibble = byte - 0x30u;
        else if (byte - 0x61u < 6u) nibble = byte - 0x57u;
        else if (byte - 0x41u < 6u) nibble = byte - 0x37u;
        value = (value << 4) | (nibble & 0xFu);
    }
    give_pair(ctx, value, value);
}

} // namespace st_08A45324
} // namespace gt::game

GT_DECOMP(0x08A45324u, gt::game::st_08A45324::func_08A45324, gt::ReturnKind::Word);
GT_DECOMP(0x08A46F64u, gt::game::st_08A45324::func_08A46F64, gt::ReturnKind::Word);
GT_DECOMP(0x08A4B700u, gt::game::st_08A45324::func_08A4B700, gt::ReturnKind::Word);
GT_DECOMP(0x08A4CD7Cu, gt::game::st_08A45324::func_08A4CD7C, gt::ReturnKind::Word);
GT_DECOMP(0x08A4CEDCu, gt::game::st_08A45324::func_08A4CEDC, gt::ReturnKind::Word);
GT_DECOMP(0x08A4D414u, gt::game::st_08A45324::func_08A4D414, gt::ReturnKind::Word);
GT_DECOMP(0x08A4DC8Cu, gt::game::st_08A45324::func_08A4DC8C, gt::ReturnKind::Word);
GT_DECOMP(0x08A4DD3Cu, gt::game::st_08A45324::func_08A4DD3C, gt::ReturnKind::Word);
GT_DECOMP(0x08A4DD4Cu, gt::game::st_08A45324::func_08A4DD4C, gt::ReturnKind::Word);
GT_DECOMP(0x08A4DFB4u, gt::game::st_08A45324::func_08A4DFB4, gt::ReturnKind::Word);
