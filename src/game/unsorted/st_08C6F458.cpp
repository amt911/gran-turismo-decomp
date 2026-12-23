// Structured rewrites of functions from 08C6F458 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C6F458 {

using namespace gt::game::structured;

namespace {

// The object of a stream's virtual base: its offset is at -0xC of the vtable.
static u32 virtual_base_211(Runtime &rt, u32 object) { return object + word(rt, word(rt, object) - 0xCu); }

// The destructor of a stream sentry {u8 ok; stream at +4}: a unit-buffered stream (flag 0x2000) is flushed unless 0x08B62318 is nonzero.
// True when the buffer's virtual +0x18 answers -1. v0 is left as the last test leaves it.
static bool sentry_flush_failed_211(Runtime &rt, AllegrexContext &ctx, u32 sentry) {
    const u32 stream = word(rt, sentry + 4u);
    const u32 offset = word(rt, word(rt, stream) - 0xCu);
    const u32 unit_buffered = word(rt, stream + offset + 0xCu) & 0x2000u;
    give(ctx, unit_buffered);
    if (unit_buffered == 0u || call(rt, ctx, 0x08B62318u, {offset}) != 0u) return false;
    const u32 ios = virtual_base_211(rt, word(rt, sentry + 4u));
    const u32 buffer = word(rt, ios + 0x78u);
    give(ctx, ios);
    if (buffer == 0u) return false;
    return call_virtual(rt, ctx, buffer, 0x18u, {buffer}) == 0xFFFFFFFFu;
}

// Raises bit 1 in the state (+0x14) of the stream's virtual base through 0x08C54CFC.
static void raise_bad_211(Runtime &rt, AllegrexContext &ctx, u32 stream) {
    const u32 table = word(rt, stream);
    const u32 ios = stream + word(rt, table - 0xCu);
    give(ctx, table);
    call(rt, ctx, 0x08C54CFCu, {ios, word(rt, ios + 0x14u) | 1u});
}

// The constructor of a stream sentry {u8 ok; stream at +4}: a tied stream in a good state gets 0x08C70238 first; a good stream sets ok.
// False when the stream is not good: the caller then tail calls 0x08C54CFC(ios, state).
static bool open_sentry_211(Runtime &rt, AllegrexContext &ctx, u32 sentry, u32 stream, u32 &ios, u32 &state) {
    u32 table = word(rt, stream);
    put8(rt, sentry, 0u);
    const u32 offset = word(rt, table - 0xCu);
    put(rt, sentry + 4u, stream);
    ios = stream + offset;
    const u32 tied = word(rt, ios + 0x70u);
    if (tied != 0u && word(rt, ios + 0x14u) == 0u) {
        call(rt, ctx, 0x08C70238u, {tied, stream});
        table = word(rt, stream);
    }
    ios = stream + word(rt, table - 0xCu);
    const u32 current = word(rt, ios + 0x14u);
    state = current | 4u;
    if (current != 0u) {
        give(ctx, ios);
        return false;
    }
    give(ctx, 1u);
    put8(rt, sentry, 1u);
    return true;
}

// Writes `value` to the stream through the facet's virtual at `slot`; the frame holds the iterator at +8 and the result at +0 and +0x20.
static void put_through_facet_211(Runtime &rt, AllegrexContext &ctx, const GuestFrame &frame, u32 stream, u32 ios, u32 facet, u32 value, u32 slot) {
    const u32 buffer = word(rt, ios + 0x78u);
    const u32 no_buffer = buffer < 1u ? 1u : 0u;
    if (u8_at(rt, ios + 0x75u) == 0u) {
        put8(rt, ios + 0x74u, call(rt, ctx, 0x08C5477Cu, {ios, 0x20u}));
        put8(rt, ios + 0x75u, 1u);
    }
    const u32 fill = static_cast<u32>(s8_at(rt, ios + 0x74u));
    put8(rt, frame.at(0xCu), no_buffer);
    put(rt, frame.at(8u), buffer);
    const u32 result = call_virtual(rt, ctx, facet, slot, {facet, frame.at(8u), ios, fill, value});
    put(rt, frame.at(0x24u), given_high(ctx));
    const u32 failed = u8_at(rt, frame.at(0x24u));
    put(rt, frame.at(0u), result);
    put(rt, frame.at(0x20u), result);
    put8(rt, frame.at(4u), failed);
    if (failed != 0u) raise_bad_211(rt, ctx, stream);
}

} // namespace

// Has 0x08B78850 fill the buffer a1 (limit word at a0+0x20, a2 passed on); keeps the last byte written at a0+0x24 (-1 if none). Returns the count.
void func_08C6F458(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 buffer = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 count = call(rt, ctx, 0x08B78850u, {buffer, 1u, argument(ctx, 2), word(rt, self + 0x20u)});
    if (signed_of(count) > 0) {
        put(rt, self + 0x24u, u8_at(rt, buffer + count - 1u));
    } else {
        put(rt, self + 0x24u, 0xFFFFFFFFu);
    }
    give(ctx, count);
}

// Destructor of the stream sentry a0: flushes a unit-buffered stream and marks it bad when the flush fails.
void func_08C700E8(Runtime &rt, AllegrexContext &ctx) {
    const u32 sentry = argument(ctx, 0);
    u32 ios = 0u;
    u32 state = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        const Saved callers(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
        if (!sentry_flush_failed_211(rt, ctx, sentry)) return;
        const u32 stream = word(rt, sentry + 4u);
        const u32 table = word(rt, stream);
        give(ctx, table);
        ios = stream + word(rt, table - 0xCu);
        state = word(rt, ios + 0x14u) | 1u;
    }
    tail_call(ctx, 0x08C54CFCu, {ios, state});
}

// Destructor of the stream sentry a0 (another copy of 0x08C700E8).
void func_08C70190(Runtime &rt, AllegrexContext &ctx) {
    const u32 sentry = argument(ctx, 0);
    u32 ios = 0u;
    u32 state = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        const Saved callers(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
        if (!sentry_flush_failed_211(rt, ctx, sentry)) return;
        const u32 stream = word(rt, sentry + 4u);
        const u32 table = word(rt, stream);
        give(ctx, table);
        ios = stream + word(rt, table - 0xCu);
        state = word(rt, ios + 0x14u) | 1u;
    }
    tail_call(ctx, 0x08C54CFCu, {ios, state});
}

// Constructor of the stream sentry a0 over the stream a1; a stream that is not good gets bit 4 raised (0x08C54CFC).
void func_08C70314(Runtime &rt, AllegrexContext &ctx) {
    u32 ios = 0u;
    u32 state = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        const Saved callers(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
        if (open_sentry_211(rt, ctx, argument(ctx, 0), argument(ctx, 1), ios, state)) return;
    }
    tail_call(ctx, 0x08C54CFCu, {ios, state});
}

// Constructor of the stream sentry a0 over the stream a1 (another copy of 0x08C70314).
void func_08C703AC(Runtime &rt, AllegrexContext &ctx) {
    u32 ios = 0u;
    u32 state = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        const Saved callers(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
        if (open_sentry_211(rt, ctx, argument(ctx, 0), argument(ctx, 1), ios, state)) return;
    }
    tail_call(ctx, 0x08C54CFCu, {ios, state});
}

// Takes the next byte of the stream buffer a0: virtual +0x24 answering -1 means none. Returns the byte or -1.
void func_08C72FC4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    u32 byte = 0xFFFFFFFFu;
    if (call_virtual(rt, ctx, self, 0x24u, {self}) != 0xFFFFFFFFu) {
        const u32 next = word(rt, self + 8u);
        byte = u8_at(rt, next);
        put(rt, self + 8u, next + 1u);
    }
    give(ctx, byte);
}

// Skips one byte of the stream buffer a0 (cursor +8, end +0xC; virtual +0x28 when empty) and peeks the next (virtual +0x24 when empty).
void func_08C733EC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    u32 underflow = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 next = word(rt, self + 8u);
        u32 skipped;
        if (next < word(rt, self + 0xCu)) {
            skipped = u8_at(rt, next);
            put(rt, self + 8u, next + 1u);
        } else {
            skipped = call_virtual(rt, ctx, self, 0x28u, {self, next + 1u});
        }
        if (skipped + 1u == 0u) {
            give(ctx, 0xFFFFFFFFu);
            return;
        }
        const u32 peeked = word(rt, self + 8u);
        if (peeked < word(rt, self + 0xCu)) {
            give(ctx, u8_at(rt, peeked));
            return;
        }
        underflow = word(rt, word(rt, self) + 0x24u);
        give(ctx, underflow);
    }
    tail_call(ctx, underflow, {self});
}

// Compares the string *a0 (length at -0xC) with the C string a1: memcmp of the shorter length, else the difference of the lengths.
void func_08C73E84(Runtime &rt, AllegrexContext &ctx) {
    const u32 text = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 data = word(rt, argument(ctx, 0));
    const u32 length = word(rt, data - 0xCu);
    const u32 text_length = call(rt, ctx, guest::strlen, {text});
    const u32 shorter = text_length < length ? text_length : length;
    if (call(rt, ctx, guest::memcmp, {data, text, shorter}) == 0u) give(ctx, length - text_length);
}

// Compares a2 characters from position a1 of the string *a0 with the string *a3 (lengths at -0xC); throws if a1 is past the end.
void func_08C73FE0(Runtime &rt, AllegrexContext &ctx) {
    const u32 position = argument(ctx, 1);
    const u32 count = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    const Saved callers(rt, ctx, frame, {{16u, 0x20u}, {17u, 0x24u}, {31u, 0x28u}});
    const u32 data = word(rt, argument(ctx, 0));
    const u32 length = word(rt, data - 0xCu);
    if (length < position) {
        give(ctx, 1u);
        call(rt, ctx, 0x08B5AEDCu, {0x08CB5830u});  // the out-of-range throw: does not return
        return;
    }
    const u32 other = word(rt, argument(ctx, 3));
    const u32 rest = length - position;
    const u32 other_length = word(rt, other - 0xCu);
    const u32 cut = count < rest ? count : rest;
    const u32 shorter = other_length < cut ? other_length : cut;
    if (call(rt, ctx, guest::memcmp, {data + position, other, shorter}) == 0u) give(ctx, cut - other_length);
}

// Compares a2 characters from position a1 of the string *a0 (length at -0xC) with the C string a3; throws if a1 is past the end.
void func_08C74110(Runtime &rt, AllegrexContext &ctx) {
    const u32 position = argument(ctx, 1);
    const u32 count = argument(ctx, 2);
    const u32 text = argument(ctx, 3);
    GuestFrame frame(ctx, 0x40u);
    const Saved callers(rt, ctx, frame, {{16u, 0x20u}, {17u, 0x24u}, {18u, 0x28u}, {19u, 0x2Cu}, {20u, 0x30u}, {31u, 0x34u}});
    const u32 data = word(rt, argument(ctx, 0));
    const u32 length = word(rt, data - 0xCu);
    if (length < position) {
        give(ctx, 1u);
        call(rt, ctx, 0x08B5AEDCu, {0x08CB5830u});  // the out-of-range throw: does not return
        return;
    }
    const u32 rest = length - position;
    const u32 cut = count < rest ? count : rest;
    const u32 text_length = call(rt, ctx, guest::strlen, {text});
    const u32 shorter = text_length < cut ? text_length : cut;
    if (call(rt, ctx, guest::memcmp, {data + position, text, shorter}) == 0u) give(ctx, cut - text_length);
}

} // namespace st_08C6F458
} // namespace gt::game

GT_DECOMP(0x08C6F458u, gt::game::st_08C6F458::func_08C6F458, gt::ReturnKind::Word);
GT_DECOMP(0x08C700E8u, gt::game::st_08C6F458::func_08C700E8, gt::ReturnKind::Word);
GT_DECOMP(0x08C70190u, gt::game::st_08C6F458::func_08C70190, gt::ReturnKind::Word);
GT_DECOMP(0x08C70314u, gt::game::st_08C6F458::func_08C70314, gt::ReturnKind::Word);
GT_DECOMP(0x08C703ACu, gt::game::st_08C6F458::func_08C703AC, gt::ReturnKind::Word);
GT_DECOMP(0x08C72FC4u, gt::game::st_08C6F458::func_08C72FC4, gt::ReturnKind::Word);
GT_DECOMP(0x08C733ECu, gt::game::st_08C6F458::func_08C733EC, gt::ReturnKind::Word);
GT_DECOMP(0x08C73E84u, gt::game::st_08C6F458::func_08C73E84, gt::ReturnKind::Word);
GT_DECOMP(0x08C73FE0u, gt::game::st_08C6F458::func_08C73FE0, gt::ReturnKind::Word);
GT_DECOMP(0x08C74110u, gt::game::st_08C6F458::func_08C74110, gt::ReturnKind::Word);
