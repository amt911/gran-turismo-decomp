// Structured rewrites of functions from 08C6F458 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B7.hpp"
#include "gt/functions/08C6.hpp"
#include "gt/functions/08C7.hpp"
#include "gt/game/typed.hpp"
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

} // namespace st_08C6F458
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08C6F458;

// Has 0x08B78850 fill the buffer a1 (limit word at a0+0x20, a2 passed on); keeps the last byte written at a0+0x24 (-1 if none). Returns the count.
GT_FUNCTION(0x08C6F458u, func_08C6F458, Word, (Game &game, u32 self, u32 buffer, u32 a2)) {
    Frame frame(game, 0x10u);
    const u32 count = func_08B78850(game, buffer, 1u, a2, word(game, self + 0x20u));
    if (signed_of(count) > 0) {
        put(game, self + 0x24u, u8_at(game, buffer + count - 1u));
    } else {
        put(game, self + 0x24u, 0xFFFFFFFFu);
    }
    return count;
}

// Takes the next byte of the stream buffer a0: virtual +0x24 answering -1 means none. Returns the byte or -1.
GT_FUNCTION(0x08C72FC4u, func_08C72FC4, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    u32 byte = 0xFFFFFFFFu;
    if (call_virtual(game, self, 0x24u, {self}).v0 != 0xFFFFFFFFu) {
        const u32 next = word(game, self + 8u);
        byte = u8_at(game, next);
        put(game, self + 8u, next + 1u);
    }
    return byte;
}

// Skips one byte of the stream buffer a0 (cursor +8, end +0xC; virtual +0x28 when empty) and peeks the next (virtual +0x24 when empty).
GT_FUNCTION(0x08C733ECu, func_08C733EC, Word, (Game &game, u32 self)) {
    u32 underflow = 0u;
    {
        Frame frame(game, 0x10u);
        const u32 next = word(game, self + 8u);
        u32 skipped;
        if (next < word(game, self + 0xCu)) {
            skipped = u8_at(game, next);
            put(game, self + 8u, next + 1u);
        } else {
            skipped = call_virtual(game, self, 0x28u, {self, next + 1u}).v0;
        }
        if (skipped + 1u == 0u) {
            return 0xFFFFFFFFu;
        }
        const u32 peeked = word(game, self + 8u);
        if (peeked < word(game, self + 0xCu)) {
            return u8_at(game, peeked);
        }
        underflow = word(game, word(game, self) + 0x24u);
        low_word_before(game, underflow);
    }
    return call_address(game, underflow, {self}).v0;
}

} // namespace gt::game

GT_DECOMP(0x08C700E8u, gt::game::st_08C6F458::func_08C700E8, gt::ReturnKind::Word);
GT_DECOMP(0x08C70190u, gt::game::st_08C6F458::func_08C70190, gt::ReturnKind::Word);
GT_DECOMP(0x08C70314u, gt::game::st_08C6F458::func_08C70314, gt::ReturnKind::Word);
GT_DECOMP(0x08C703ACu, gt::game::st_08C6F458::func_08C703AC, gt::ReturnKind::Word);
