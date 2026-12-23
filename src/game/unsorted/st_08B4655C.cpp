// Structured rewrites of functions from 08B4655C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B4655C {

using namespace gt::game::structured;

namespace {

// The destructor shared by 0x08B46984 and 0x08B469E0: sets the table, tears the parts down and hands the object to 0x08B486A8.
static void destroy_object_642(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CDAAB8u);
        call(rt, ctx, 0x08B46880u, {self});
        // The original leaves in v0 the end of its empty wait loop, or self + 0x494C when self + 0x489C is null.
        give(ctx, self + 0x489Cu != 0u ? 0xFFFFFFFFu : self + 0x494Cu);
        call(rt, ctx, 0x08B28DC4u, {self + 0x48u});
    }
    tail_call(ctx, 0x08B486A8u, {self});
}

} // namespace

// When 0x08B47C50 accepts self, reads 6 bytes into self + 0x70 and passes them to self's virtual +0x38.
// Returns 1 when that happened (and sets the flag at self + 0x8C), else 0.
void func_08B4655C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    if (call(rt, ctx, 0x08B47C50u, {self}) != 0u) {
        const u32 buffer = self + 0x70u;
        if (call(rt, ctx, 0x08B31AB4u, {0x08D69170u}) != 0u) {
            for (u32 i = 0u; i < 6u; ++i) put8(rt, buffer + i, 0u);
            if (call(rt, ctx, 0x08B31C14u, {0x08D69170u, buffer, 6u}) != 0u) {
                const u32 value = unaligned_word(rt, buffer);
                const u32 fifth = u8_at(rt, buffer + 4u);
                const u32 sixth = u8_at(rt, buffer + 5u);
                const u32 table = word(rt, self);
                put(rt, frame.at(4u), 0u);
                put(rt, frame.at(0u), value);
                put8(rt, frame.at(4u), fifth);
                put8(rt, frame.at(5u), sixth);
                const u32 handler = word(rt, table + 0x38u);
                call_pointer(rt, ctx, handler, {self, table, word(rt, frame.at(0u)), word(rt, frame.at(4u)), 0u, 0u});
                put8(rt, self + 0x8Cu, 1u);
                give(ctx, 1u);
                return;
            }
        }
    }
    give(ctx, 0u);
}

// Prepares self, then asks 0x08C7AED0 for a handle with 0x08B46868 as its function. A non-negative one goes to self + 0x4898
// and the answer is 1, else 0.
void func_08B468BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08B46880u, {self});
    const s32 handle = signed_of(call(rt, ctx, 0x08C7AED0u, {0x08B46868u, self}));
    if (handle < 0) {
        give(ctx, 0u);
        return;
    }
    put(rt, self + 0x4898u, static_cast<u32>(handle));
    give(ctx, 1u);
}

// Between self's virtuals +0x14 and +0x18, allocates a 0x10-byte record, builds it from `value` and adds it to the
// container at self + 0x2C.
void func_08B46904(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    u32 table;
    u32 finish;
    {
        GuestFrame frame(ctx, 0x10u);
        call_virtual(rt, ctx, self, 0x14u, {self, value});
        const u32 record = call(rt, ctx, 0x08B2CB18u, {word(rt, self + 0x28u), 0xCu, 0x10u});
        if (record != 0u) call(rt, ctx, 0x08C52354u, {record, value});
        call(rt, ctx, 0x08B1FBECu, {self + 0x2Cu, record});
        table = word(rt, self);
        finish = word(rt, table + 0x18u);
    }
    give(ctx, table);
    tail_call(ctx, finish, {self});
}

// Destructor of the object in a0.
void func_08B46984(Runtime &rt, AllegrexContext &ctx) {
    destroy_object_642(rt, ctx);
}

// Destructor of the object in a0, the same as 0x08B46984.
void func_08B469E0(Runtime &rt, AllegrexContext &ctx) {
    destroy_object_642(rt, ctx);
}

// Copies up to `wanted` bytes from offset `offset` of a counted buffer (length u16 at +0, data at +0x18) to `destination`,
// clamped to what the buffer holds.
void func_08B47B7C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 destination = argument(ctx, 1);
    const u32 offset = argument(ctx, 2);
    const u32 wanted = argument(ctx, 3);
    const u32 length = u16_at(rt, self);
    const u32 start = offset < length ? offset : length;
    const bool too_long = length < start + wanted;
    const u32 count = too_long ? length - start : wanted;
    give(ctx, too_long ? 1u : 0u);
    tail_call(ctx, guest::memcpy, {destination, self + 0x18u + start, count, count});
}

// Chain of virtuals on self: +0x84 turns `key` into an index (negative: stop), +0x80 turns the index into an item
// (null: stop), then +0x94 and +0xA8 are run on the item.
void func_08B47E9C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 key = argument(ctx, 1);
    u32 item;
    u32 finish;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 index = call_virtual(rt, ctx, self, 0x84u, {self, 0u, key, 0u});
        if (signed_of(index) < 0) return;
        item = call_virtual(rt, ctx, self, 0x80u, {self, index});
        if (item == 0u) return;
        call_virtual(rt, ctx, self, 0x94u, {self, item});
        finish = word(rt, word(rt, self) + 0xA8u);
    }
    tail_call(ctx, finish, {self, item});
}

// Dispatches a queue entry: a non-negative index at +0 goes to self's virtual +0xA4; otherwise 0x08B2CE7C releases the
// entry's pending value at +0x40 (if any) and then the entry itself.
void func_08B4845C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 entry = argument(ctx, 1);
    u32 index;
    u32 table = 0u;
    u32 handler = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        index = word(rt, entry);
        if (signed_of(index) >= 0) {
            table = word(rt, self);
            handler = word(rt, table + 0xA4u);
        } else {
            const u32 pending = word(rt, entry + 0x40u);
            give(ctx, pending);
            if (pending != 0u) call(rt, ctx, 0x08B2CE7Cu, {word(rt, self + 0x28u), pending});
        }
    }
    if (signed_of(index) >= 0) {
        give(ctx, table);
        tail_call(ctx, handler, {self, index});
        return;
    }
    tail_call(ctx, 0x08B2CE7Cu, {word(rt, self + 0x28u), entry});
}

// Binary search for `key` in the table that a0 points at: 0x10-byte entries from table + 0x10, their count at +0xC.
// Returns null when there is no table.
void func_08B48814(Runtime &rt, AllegrexContext &ctx) {
    const u32 table = word(rt, argument(ctx, 0));
    const u32 key = argument(ctx, 1);
    if (table == 0u) {
        give(ctx, 0u);
        return;
    }
    give(ctx, table);
    tail_call(ctx, guest::bsearch, {key, table + 0x10u, word(rt, table + 0xCu), 0x10u, 0x08B4880Cu});
}

// Linear interpolation of two 2D points: out (a0) = from (a1) * (1 - t) + to (a2) * t, with t in f12.
void func_08B4AE1C(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 from = argument(ctx, 1);
    const u32 to = argument(ctx, 2);
    const float t = float_argument(ctx, 0);
    GuestFrame frame(ctx, 0x40u);
    const u32 to_part = frame.at(0u);
    const u32 from_part = frame.at(8u);
    const u32 sum = frame.at(0x10u);
    const float from_y = float_at(rt, from + 4u);
    const float from_x = float_at(rt, from);
    put_float(rt, from_part + 4u, from_y);
    put_float(rt, from_part, from_x);
    call(rt, ctx, 0x08B4A560u, {from_part}, {1.0f - t});
    const float to_y = float_at(rt, to + 4u);
    const float to_x = float_at(rt, to);
    put_float(rt, to_part + 4u, to_y);
    put_float(rt, to_part, to_x);
    call(rt, ctx, 0x08B4A560u, {to_part}, {t});
    const float x = float_at(rt, from_part);
    const float y = float_at(rt, from_part + 4u);
    put_float(rt, sum, x);
    put_float(rt, sum + 4u, y);
    call(rt, ctx, 0x08B4AC0Cu, {sum, sum, to_part});
    const float result_y = float_at(rt, sum + 4u);
    const float result_x = float_at(rt, sum);
    put_float(rt, out + 4u, result_y);
    put_float(rt, out, result_x);
}

// Builds a temporary with 0x08B4BDB0 and passes it to 0x08B4B6B0 with self as both of the other arguments.
void func_08B4BE00(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x08B4BDB0u, {frame.at(0u)});
    call(rt, ctx, 0x08B4B6B0u, {self, self, frame.at(0u)});
}

// Builds a temporary with 0x08B4BEC8 and passes it to 0x08B4B6B0 with self as both of the other arguments.
void func_08B4BF18(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x08B4BEC8u, {frame.at(0u)});
    call(rt, ctx, 0x08B4B6B0u, {self, self, frame.at(0u)});
}

} // namespace st_08B4655C
} // namespace gt::game

GT_DECOMP(0x08B4655Cu, gt::game::st_08B4655C::func_08B4655C, gt::ReturnKind::Word);
GT_DECOMP(0x08B468BCu, gt::game::st_08B4655C::func_08B468BC, gt::ReturnKind::Word);
GT_DECOMP(0x08B46904u, gt::game::st_08B4655C::func_08B46904, gt::ReturnKind::Word);
GT_DECOMP(0x08B46984u, gt::game::st_08B4655C::func_08B46984, gt::ReturnKind::Word);
GT_DECOMP(0x08B469E0u, gt::game::st_08B4655C::func_08B469E0, gt::ReturnKind::Word);
GT_DECOMP(0x08B47B7Cu, gt::game::st_08B4655C::func_08B47B7C, gt::ReturnKind::Word);
GT_DECOMP(0x08B47E9Cu, gt::game::st_08B4655C::func_08B47E9C, gt::ReturnKind::Word);
GT_DECOMP(0x08B4845Cu, gt::game::st_08B4655C::func_08B4845C, gt::ReturnKind::Word);
GT_DECOMP(0x08B48814u, gt::game::st_08B4655C::func_08B48814, gt::ReturnKind::Word);
GT_DECOMP(0x08B4AE1Cu, gt::game::st_08B4655C::func_08B4AE1C, gt::ReturnKind::Void);
GT_DECOMP(0x08B4BE00u, gt::game::st_08B4655C::func_08B4BE00, gt::ReturnKind::Word);
GT_DECOMP(0x08B4BF18u, gt::game::st_08B4655C::func_08B4BF18, gt::ReturnKind::Word);
