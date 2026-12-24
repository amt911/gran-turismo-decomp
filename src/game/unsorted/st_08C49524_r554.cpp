// Structured rewrites of functions from 08C49524 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C49524_r554 {

using namespace gt::game::structured;

// Partial sort of halfword indices, smallest key first: makes a heap of [first, middle), lets each smaller element of [middle, last)
// replace its top, then sorts it with 0x08C49480. The fourth argument is the comparer {column, table}.
void func_08C49524(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0);
    const u32 middle = argument(ctx, 1);
    const u32 last = argument(ctx, 2);
    const u32 comparer = argument(ctx, 3);
    GuestFrame frame(ctx, 0x60u);
    const s32 count = signed_of(middle - first) >> 1;
    const u32 column = word(rt, comparer);
    const u32 table = word(rt, comparer + 4u);
    put(rt, frame.at(0x20u), last);
    put(rt, frame.at(0xCu), table);
    put(rt, frame.at(0x8u), column);
    if (count >= 2) {
        const s32 parent = (count - 2) / 2;
        u32 cursor = first + static_cast<u32>(parent) * 2u;
        for (s32 hole = parent; hole >= 0; --hole, cursor -= 2u) {
            const u32 value = static_cast<u32>(s16_at(rt, cursor));
            call(rt, ctx, 0x08C4935Cu, {first, static_cast<u32>(hole), static_cast<u32>(count), value, frame.at(0x8u)});
        }
    }
    // The end of the range lives in the frame and is read again on every step.
    for (u32 cursor = middle; cursor < word(rt, frame.at(0x20u)); cursor += 2u) {
        const s32 index = s16_at(rt, cursor);
        const s32 head = s16_at(rt, first);
        const u32 rows = word(rt, table);
        const float key = float_at(rt, rows + static_cast<u32>(index) * 240u + column * 4u + 0x98u);
        const float head_key = float_at(rt, rows + static_cast<u32>(head) * 240u + column * 4u + 0x98u);
        if (key < head_key) {
            const u32 value = static_cast<u32>(s16_at(rt, cursor));
            put(rt, frame.at(4u), table);
            put(rt, frame.at(0u), column);
            put16(rt, cursor, static_cast<u32>(head));
            call(rt, ctx, 0x08C4935Cu, {first, 0u, static_cast<u32>(count), value, frame.at(0u)});
        }
    }
    put(rt, frame.at(0x10u), column);
    put(rt, frame.at(0x14u), table);
    call(rt, ctx, 0x08C49480u, {first, middle, frame.at(0x10u)});
}

// (a0 = this, a1 = a signed byte): the object at +0x7C holds a 256-byte table at +0x1D and a flag at +0x1C (0 empty, 1 built,
// 2 mismatch). An empty table is filled 0..255, built by the virtual at +0x1C, compared with guest::memcmp, then the virtual
// at +0x18 is called with the byte; a built one reads the table entry. Without an object it calls 0x08B5A9FC.
void func_08C5477C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 byte = static_cast<u32>(static_cast<s32>(static_cast<s8>(argument(ctx, 1))));
    GuestFrame frame(ctx, 0x110u);
    const u32 object = word(rt, self + 0x7Cu);
    if (object == 0u) {
        call(rt, ctx, 0x08B5A9FCu, {self, byte});
        call(rt, ctx, 0x08C54880u);  // the original runs on into the next function
        return;
    }
    if (s8_at(rt, object + 0x1Cu) != 0) {
        give(ctx, static_cast<u32>(static_cast<s32>(s8_at(rt, object + 0x1Du + (byte & 0xFFu)))));
        return;
    }
    for (u32 i = 0u; i != 0x100u; ++i) put8(rt, frame.at(0u) + i, i);
    const u32 table = object + 0x1Du;
    call_pointer(rt, ctx, word(rt, word(rt, object) + 0x1Cu), {object, frame.at(0u), frame.at(0x100u), table});
    put8(rt, object + 0x1Cu, 1u);
    const u32 mismatch = call(rt, ctx, guest::memcmp, {frame.at(0u), table, 0x100u});
    if (mismatch != 0u) put8(rt, object + 0x1Cu, 2u);
    call_pointer(rt, ctx, word(rt, word(rt, object) + 0x18u), {object, byte});
    give(ctx, static_cast<u32>(static_cast<s32>(static_cast<s8>(given(ctx)))));
}

// Stream extraction into *out through the handler at +0x84 of the base object (virtual +0xC), OR-ing the flags it
// reports into the state word; a missing handler sets the bad bit and throws if the exception mask asks. Returns the stream.
void func_08C581D0(Runtime &rt, AllegrexContext &ctx) {
    const u32 stream = argument(ctx, 0);
    const u32 out = argument(ctx, 1);
    GuestFrame frame(ctx, 0x50u);
    call(rt, ctx, 0x08C55FDCu, {frame.at(0u), stream, 0u});
    if (u8_at(rt, frame.at(0u)) == 0u) {
        give(ctx, stream);
        return;
    }
    put(rt, frame.at(4u), 0u);  // the flags the handler reports
    const u32 base = stream + word(rt, word(rt, stream) - 0xCu);
    const u32 handler = word(rt, base + 0x84u);
    u32 flags;
    if (handler == 0u) {
        call(rt, ctx, 0x08B5A9FCu);
        call(rt, ctx, 0x08B62198u);
        const u32 failed = stream + word(rt, word(rt, stream) - 0xCu);
        const u32 state = word(rt, failed + 0x14u) | 1u;
        const u32 throws = word(rt, failed + 0x10u) & 1u;
        put(rt, failed + 0x14u, state);
        if (throws != 0u) {
            call(rt, ctx, 0x08B6250Cu, {failed});
            const u32 exception = argument(ctx, 0);  // a0 as 0x08B6250C leaves it
            call(rt, ctx, 0x08B62260u, {exception});
            call(rt, ctx, 0x08B75710u, {exception});
            call(rt, ctx, 0x08C58314u);  // the original runs on into the next function
            return;
        }
        call(rt, ctx, 0x08B62260u, {failed});
        flags = word(rt, frame.at(4u));
    } else {
        const u32 table = word(rt, handler);
        put(rt, frame.at(0x1Cu), word(rt, base + 0x78u));
        put(rt, frame.at(0x18u), 0xFFFFFFFFu);
        put(rt, frame.at(0x20u), 0xFFFFFFFFu);
        put(rt, frame.at(0x14u), 0u);
        const u32 method = word(rt, table + 0xCu);
        give_pair(ctx, method, 0xFFFFFFFFu);
        const GuestResult parsed = call_full(rt, ctx, method,
                                             {handler, frame.at(0x1Cu), frame.at(0x14u), base, frame.at(4u), frame.at(8u), table});
        put(rt, frame.at(0xCu), parsed.v0);
        put(rt, frame.at(0x10u), parsed.v1);
        put(rt, frame.at(0x30u), parsed.v0);
        put(rt, frame.at(0x34u), parsed.v1);
        flags = word(rt, frame.at(4u));
        if ((flags & 4u) == 0u) {
            put(rt, out, word(rt, frame.at(8u)));
        } else {
            flags |= 4u;
            put(rt, frame.at(4u), flags);
        }
    }
    if (flags == 0u) {
        give(ctx, stream);
        return;
    }
    const u32 object = stream + word(rt, word(rt, stream) - 0xCu);
    call(rt, ctx, 0x08C54CFCu, {object, word(rt, object + 0x14u) | flags, flags});
    give(ctx, stream);
}

// Calls virtual +0x20 of the object (a0) on a copy of the record at a1; a2, the signed byte a3, a4 and a5 go on.
// Returns the method's v0 and, in v1, the frame word whose low byte is the low byte of the method's v1.
void func_08C59D8C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 record = argument(ctx, 1);
    const u32 mode = static_cast<u32>(static_cast<s32>(static_cast<s8>(argument(ctx, 3))));
    GuestFrame frame(ctx, 0x30u);
    const u32 table = word(rt, object);
    const u32 tag = u8_at(rt, record + 4u);
    const u32 value = word(rt, record);
    const u32 method = word(rt, table + 0x20u);
    put8(rt, frame.at(0xCu), tag);
    put(rt, frame.at(8u), value);
    give_pair(ctx, method, tag);  // what a method that leaves v0 / v1 alone gives back
    const GuestResult result = call_full(rt, ctx, method,
                                         {object, frame.at(8u), argument(ctx, 2), mode, argument(ctx, 4),
                                          argument(ctx, 5), table, value});
    put(rt, frame.at(0x14u), result.v1);
    put8(rt, frame.at(4u), u8_at(rt, frame.at(0x14u)));
    give_pair(ctx, result.v0, word(rt, frame.at(4u)));
}

} // namespace st_08C49524_r554
} // namespace gt::game

GT_DECOMP(0x08C49524u, gt::game::st_08C49524_r554::func_08C49524, gt::ReturnKind::Word);
GT_DECOMP(0x08C5477Cu, gt::game::st_08C49524_r554::func_08C5477C, gt::ReturnKind::Word);
GT_DECOMP(0x08C581D0u, gt::game::st_08C49524_r554::func_08C581D0, gt::ReturnKind::Word);
GT_DECOMP(0x08C59D8Cu, gt::game::st_08C49524_r554::func_08C59D8C, gt::ReturnKind::DoubleWord);
