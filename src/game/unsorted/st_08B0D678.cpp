// Structured rewrites of functions from 08B0D678 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B0D678 {

using namespace gt::game::structured;

namespace {

// Copies a 0x3C-byte record (three 16-byte blocks, then three words) and returns its word at +0x34.
static u32 copy_record_119(Runtime &rt, u32 destination, u32 source) {
    for (u32 offset = 0u; offset < 0x30u; offset += 0x10u) {
        const u32 word0 = word(rt, source + offset), word1 = word(rt, source + offset + 4u);
        const u32 word2 = word(rt, source + offset + 8u), word3 = word(rt, source + offset + 0xCu);
        put(rt, destination + offset, word0);
        put(rt, destination + offset + 4u, word1);
        put(rt, destination + offset + 8u, word2);
        put(rt, destination + offset + 0xCu, word3);
    }
    const u32 last = word(rt, source + 0x38u);
    const u32 first = word(rt, source + 0x30u);
    const u32 middle = word(rt, source + 0x34u);
    put(rt, destination + 0x38u, last);
    put(rt, destination + 0x30u, first);
    put(rt, destination + 0x34u, middle);
    return middle;
}

// An unsigned 64-bit value as a float, through the signed conversion: a value the signed compare does not find positive is
// halved (keeping its low bit), converted and doubled.
static float unsigned_to_float_119(Runtime &rt, AllegrexContext &ctx, u64 value) {
    const u32 low = static_cast<u32>(value), high = static_cast<u32>(value >> 32);
    if (signed_of(call(rt, ctx, 0x08B6EE4Cu, {low, high, 0u, 0u})) > 0) return call_float(rt, ctx, 0x08B6EF68u, {low, high});
    const u64 halved = (value >> 1) | (value & 1u);
    const float half = call_float(rt, ctx, 0x08B6EF68u, {static_cast<u32>(halved), static_cast<u32>(halved >> 32)});
    return half + half;
}

} // namespace

// The ratio, as a float, of the 64-bit unsigned value of 0x08B0D580 to the one of 0x08B0D5FC (taken as 1 when that one is 0).
void func_08B0D678(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    const u64 whole = call_wide(rt, ctx, 0x08B0D5FCu);
    const u64 part = call_wide(rt, ctx, 0x08B0D580u);
    float divisor = 1.0f;
    if (whole != 0u) divisor = unsigned_to_float_119(rt, ctx, whole);
    give_float(ctx, unsigned_to_float_119(rt, ctx, part) / divisor);
}

// Under the lock at object+4, runs the pending action chosen by the mode at +0xA4 (0, 1 or 2). If one ran and the low byte of
// the second argument is set, ends in the object's virtual +0x24.
void func_08B0E358(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 notify = argument(ctx, 1) & 0xFFu;
    u32 target = 0u;
    {
        GuestFrame frame(ctx, 0x20u);
        call(rt, ctx, 0x08B34888u, {object + 4u});
        const u32 mode = word(rt, object + 0xA4u);
        put8(rt, object + 0xE9u, 1u);
        bool ran = false;
        if (mode == 1u || mode == 2u) {
            if (call(rt, ctx, 0x08B0DD88u, {object}) != 0u) {
                ran = true;
                const u32 holder = word(rt, object + 0x38u);
                call(rt, ctx, mode == 1u ? 0x08B11434u : 0x08B10CC4u, {holder, object});
                put(rt, object + 0xA8u, 1u);
                call_virtual(rt, ctx, object, 0x20u, {object});
                call(rt, ctx, 0x08B0E31Cu, {object});
            }
        } else if (mode == 0u) {
            call(rt, ctx, 0x08B0DF0Cu, {object});
            put(rt, object + 0xA8u, 1u);
            ran = true;
            call_virtual(rt, ctx, object, 0x20u, {object});
        }
        call(rt, ctx, 0x08B34B24u, {object + 4u});
        if (!ran || notify == 0u) return;
        const u32 table = word(rt, object);
        give(ctx, table);
        target = word(rt, table + 0x24u);
    }
    tail_call(ctx, target, {object});
}

// Looks up the record of the key (a0) and, when found, sets its kind to 0xD and copies its data to a local block. Returns the
// 64-bit value at +0x10 of that block when its first word is 0, else 0.
void func_08B0EA60(Runtime &rt, AllegrexContext &ctx) {
    const u32 key = argument(ctx, 0);
    GuestFrame frame(ctx, 0x150u);
    const u32 data = frame.at(0u);
    const u32 lookup = frame.at(0x40u);
    call(rt, ctx, 0x08B0CE58u, {data});
    call(rt, ctx, 0x08B0E0CCu, {lookup});
    const u32 record = call(rt, ctx, 0x08B0EA48u, {lookup, key});
    if (record != 0u) {
        put(rt, record + 0x7Cu, 0xDu);
        call(rt, ctx, 0x08B0DE3Cu, {record});
        const u32 middle = copy_record_119(rt, data, record + 0xA8u);
        call(rt, ctx, 0x08B0EA58u, {record, middle, record + 0xD8u, data + 0x30u, record + 0xD8u});
    }
    u32 low = 0u, high = 0u;
    if (word(rt, data) == 0u) {
        low = word(rt, data + 0x10u);
        high = word(rt, data + 0x14u);
    }
    call(rt, ctx, 0x08B0DDF0u, {lookup});
    give_pair(ctx, low, high);
}

// Walks the zero-terminated list of items (a1), building a record for each with the object (a0), the flag byte (a2) and a3.
// Returns the flag pointer at the first item whose record starts with 0, else 0.
void func_08B0ED20(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 items = argument(ctx, 1);
    const u32 flag = argument(ctx, 2);
    const u32 extra = argument(ctx, 3);
    GuestFrame frame(ctx, 0xB0u);
    const u32 request = frame.at(0u);
    const u32 record = frame.at(0x10u);
    const u32 built = frame.at(0x50u);
    for (u32 cursor = items; word(rt, cursor) != 0u; cursor += 4u) {
        put8(rt, flag, 0u);
        const u32 item = word(rt, cursor);
        put(rt, request, flag);
        put(rt, request + 4u, extra);
        put(rt, request + 8u, 0u);
        call(rt, ctx, 0x08B23928u, {request, item});
        call(rt, ctx, 0x08B23A70u, {request, object});
        call(rt, ctx, 0x08B0EC60u, {built, word(rt, request)});
        copy_record_119(rt, record, built);
        if (word(rt, record) == 0u) {
            give(ctx, flag);
            return;
        }
    }
    give(ctx, 0u);
}

// Looks up the records of two keys (a0, a1); with both, sets the first's kind to 7 and links the second at +0xA0. Returns the
// first's word at +0xA8 in that case, else 4.
void func_08B0EFAC(Runtime &rt, AllegrexContext &ctx) {
    const u32 key = argument(ctx, 0);
    const u32 other_key = argument(ctx, 1);
    GuestFrame frame(ctx, 0x210u);
    const u32 lookup = frame.at(0u);
    const u32 other_lookup = frame.at(0xF8u);
    u32 result = 4u;
    call(rt, ctx, 0x08B0E0CCu, {lookup});
    call(rt, ctx, 0x08B0E0CCu, {other_lookup});
    const u32 record = call(rt, ctx, 0x08B0EA48u, {lookup, key});
    if (record != 0u) {
        const u32 other = call(rt, ctx, 0x08B0EA48u, {other_lookup, other_key});
        if (other != 0u) {
            put(rt, record + 0x7Cu, 7u);
            put(rt, record + 0xA0u, other);
            call(rt, ctx, 0x08B0DE3Cu, {record});
            result = word(rt, record + 0xA8u);
            call(rt, ctx, 0x08B0EA58u, {other});
        }
        call(rt, ctx, 0x08B0EA58u, {record});
    }
    call(rt, ctx, 0x08B0DDF0u, {other_lookup});
    call(rt, ctx, 0x08B0DDF0u, {lookup});
    give(ctx, result);
}

// Looks up the record of the key (a0), sets its kind to 0xA when the low byte of a1 is 0 and to 0xB otherwise, and returns its
// word at +0xA8 (0x15 without a record).
void func_08B0F0E8(Runtime &rt, AllegrexContext &ctx) {
    const u32 key = argument(ctx, 0);
    const u32 option = argument(ctx, 1) & 0xFFu;
    GuestFrame frame(ctx, 0x110u);
    const u32 lookup = frame.at(0u);
    call(rt, ctx, 0x08B0E0CCu, {lookup});
    const u32 record = call(rt, ctx, 0x08B0EA48u, {lookup, key});
    const u32 kind = option == 0u ? 0xAu : 0xBu;
    u32 status = 0x15u;
    if (record != 0u) {
        put(rt, record + 0x7Cu, kind);
        call(rt, ctx, 0x08B0DE3Cu, {record});
        status = word(rt, record + 0xA8u);
        call(rt, ctx, 0x08B0EA58u, {record});
    }
    call(rt, ctx, 0x08B0DDF0u, {lookup});
    give(ctx, status);
}

// Looks up the record of the key (a0), sets its kind to 6 and returns its word at +0xA8 (0x15 without a record).
void func_08B0F1F4(Runtime &rt, AllegrexContext &ctx) {
    const u32 key = argument(ctx, 0);
    GuestFrame frame(ctx, 0x110u);
    const u32 lookup = frame.at(0u);
    call(rt, ctx, 0x08B0E0CCu, {lookup});
    const u32 record = call(rt, ctx, 0x08B0EA48u, {lookup, key});
    u32 status = 0x15u;
    if (record != 0u) {
        put(rt, record + 0x7Cu, 6u);
        call(rt, ctx, 0x08B0DE3Cu, {record});
        status = word(rt, record + 0xA8u);
        call(rt, ctx, 0x08B0EA58u, {record});
    }
    call(rt, ctx, 0x08B0DDF0u, {lookup});
    give(ctx, status);
}

// Fills the 0x3C bytes at a0 from the record of the key (a1), after setting it up with a2, the pair at a3, the two optional
// pairs at t0 and the byte t1. Returns a0.
void func_08B0F264(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = argument(ctx, 0);
    const u32 key = argument(ctx, 1);
    const u32 config = argument(ctx, 2);
    const u32 pair = argument(ctx, 3);
    const u32 ranges = argument(ctx, 4);
    const u32 option = argument(ctx, 5) & 0xFFu;
    GuestFrame frame(ctx, 0x150u);
    call(rt, ctx, 0x08B0CE58u, {destination, key, config, pair});
    const u32 lookup = frame.at(0u);
    call(rt, ctx, 0x08B0DC34u, {lookup});
    const u32 record = call(rt, ctx, 0x08B0EA48u, {lookup, key});
    if (record != 0u) {
        const u32 high = word(rt, pair + 4u);
        const u32 low = word(rt, pair);
        put(rt, frame.at(0x124u), high);
        put8(rt, frame.at(0x10Cu), option);
        put(rt, frame.at(0x120u), low);
        put8(rt, frame.at(0x128u), 0u);
        put(rt, record + 0x7Cu, 0u);
        call(rt, ctx, 0x08B0DE84u, {record, config});
        const u32 first = word(rt, ranges);
        if (first != 0u) {
            const u32 first_end = word(rt, ranges + 4u);
            put(rt, record + 0x6Cu, first);
            put(rt, record + 0x70u, first_end);
        }
        const u32 second = word(rt, ranges + 8u);
        if (second != 0u) {
            const u32 second_end = word(rt, ranges + 0xCu);
            put(rt, record + 0x74u, second);
            put(rt, record + 0x78u, second_end);
        }
        call(rt, ctx, 0x08B0DE3Cu, {record});
        const u32 middle = copy_record_119(rt, destination, record + 0xA8u);
        call(rt, ctx, 0x08B0EA58u, {record, middle, record + 0xD8u, destination + 0x30u, record + 0xD8u});
    }
    call(rt, ctx, 0x08B0DCA8u, {lookup});
    give(ctx, destination);
}

// Runs 0x08B0F264 into a local record, with an empty pair and a1, a2, a3 and the byte t0 passed on, then copies the record to
// a0. Returns a0.
void func_08B0F448(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = argument(ctx, 0);
    const u32 key = argument(ctx, 1);
    const u32 config = argument(ctx, 2);
    const u32 ranges = argument(ctx, 3);
    const u32 option = argument(ctx, 4) & 0xFFu;
    GuestFrame frame(ctx, 0x60u);
    const u32 pair = frame.at(0u);
    const u32 record = frame.at(0x10u);
    put(rt, pair, 0u);
    put(rt, pair + 4u, 0u);
    call(rt, ctx, 0x08B0F264u, {record, key, config, pair, ranges, option});
    copy_record_119(rt, destination, record);
    give(ctx, destination);
}

// Runs 0x08B0F264 into a local record, with 0 as its a2 and a2, a3 and the byte t0 moved up one place, then copies the record
// to a0. Returns a0.
void func_08B0F4E0(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = argument(ctx, 0);
    const u32 key = argument(ctx, 1);
    const u32 pair = argument(ctx, 2);
    const u32 ranges = argument(ctx, 3);
    const u32 option = argument(ctx, 4) & 0xFFu;
    GuestFrame frame(ctx, 0x50u);
    const u32 record = frame.at(0u);
    call(rt, ctx, 0x08B0F264u, {record, key, 0u, pair, ranges, option});
    copy_record_119(rt, destination, record);
    give(ctx, destination);
}

// Runs 0x08B0F4E0 into a local record, with an empty pair and a1, a2 and the byte a3 passed on, then copies the record to a0.
// Returns a0.
void func_08B0F570(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = argument(ctx, 0);
    const u32 key = argument(ctx, 1);
    const u32 ranges = argument(ctx, 2);
    const u32 option = argument(ctx, 3) & 0xFFu;
    GuestFrame frame(ctx, 0x60u);
    const u32 pair = frame.at(0u);
    const u32 record = frame.at(0x10u);
    put(rt, pair, 0u);
    put(rt, pair + 4u, 0u);
    call(rt, ctx, 0x08B0F4E0u, {record, key, pair, ranges, option});
    copy_record_119(rt, destination, record);
    give(ctx, destination);
}

} // namespace st_08B0D678
} // namespace gt::game

GT_DECOMP(0x08B0D678u, gt::game::st_08B0D678::func_08B0D678, gt::ReturnKind::Float);
GT_DECOMP(0x08B0E358u, gt::game::st_08B0D678::func_08B0E358, gt::ReturnKind::Word);
GT_DECOMP(0x08B0EA60u, gt::game::st_08B0D678::func_08B0EA60, gt::ReturnKind::DoubleWord);
GT_DECOMP(0x08B0ED20u, gt::game::st_08B0D678::func_08B0ED20, gt::ReturnKind::Word);
GT_DECOMP(0x08B0EFACu, gt::game::st_08B0D678::func_08B0EFAC, gt::ReturnKind::Word);
GT_DECOMP(0x08B0F0E8u, gt::game::st_08B0D678::func_08B0F0E8, gt::ReturnKind::Word);
GT_DECOMP(0x08B0F1F4u, gt::game::st_08B0D678::func_08B0F1F4, gt::ReturnKind::Word);
GT_DECOMP(0x08B0F264u, gt::game::st_08B0D678::func_08B0F264, gt::ReturnKind::Word);
GT_DECOMP(0x08B0F448u, gt::game::st_08B0D678::func_08B0F448, gt::ReturnKind::Word);
GT_DECOMP(0x08B0F4E0u, gt::game::st_08B0D678::func_08B0F4E0, gt::ReturnKind::Word);
GT_DECOMP(0x08B0F570u, gt::game::st_08B0D678::func_08B0F570, gt::ReturnKind::Word);
