// Structured rewrites of functions from 08C70D64 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C70D64 {

using namespace gt::game::structured;

namespace {

// The object of a stream's virtual base: its offset is at -0xC of the vtable.
static u32 virtual_base_r16(Runtime &rt, u32 object) { return object + word(rt, word(rt, object) - 0xCu); }

// The destructor of a stream sentry {u8 ok; stream at +4}: a unit-buffered stream (flag 0x2000) is flushed unless 0x08B62318 is nonzero.
// True when the buffer's virtual +0x18 answers -1. v0 is left as the last test leaves it.
static bool sentry_flush_failed_r16(Runtime &rt, AllegrexContext &ctx, u32 sentry) {
    const u32 stream = word(rt, sentry + 4u);
    const u32 offset = word(rt, word(rt, stream) - 0xCu);
    const u32 unit_buffered = word(rt, stream + offset + 0xCu) & 0x2000u;
    give(ctx, unit_buffered);
    if (unit_buffered == 0u || call(rt, ctx, 0x08B62318u, {offset}) != 0u) return false;
    const u32 ios = virtual_base_r16(rt, word(rt, sentry + 4u));
    const u32 buffer = word(rt, ios + 0x78u);
    give(ctx, ios);
    if (buffer == 0u) return false;
    return call_virtual(rt, ctx, buffer, 0x18u, {buffer}) == 0xFFFFFFFFu;
}

// Raises bit 1 in the state (+0x14) of the stream's virtual base through 0x08C54CFC.
static void raise_bad_r16(Runtime &rt, AllegrexContext &ctx, u32 stream) {
    const u32 table = word(rt, stream);
    const u32 ios = stream + word(rt, table - 0xCu);
    give(ctx, table);
    call(rt, ctx, 0x08C54CFCu, {ios, word(rt, ios + 0x14u) | 1u});
}

// Writes `value` to the stream through the facet's virtual at `slot`; the frame holds the iterator at +8 and the result at +0 and +0x20.
static void put_through_facet_r16(Runtime &rt, AllegrexContext &ctx, const GuestFrame &frame, u32 stream, u32 ios, u32 facet, u32 value, u32 slot) {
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
    if (failed != 0u) raise_bad_r16(rt, ctx, stream);
}

// The prologue's saves of s0-s5 and ra: the unwinder reads them from the frame when the body throws.
// The vocabulary has no access to these registers, hence ctx.gpr here.
static void save_registers_r16(Runtime &rt, const AllegrexContext &ctx, const GuestFrame &frame) {
    for (u32 i = 0u; i < 6u; ++i) put(rt, frame.at(0x30u + i * 4u), ctx.gpr[16u + i]);
    put(rt, frame.at(0x48u), ctx.gpr[31]);
}

// Throws for a stream without the facet (0x08B5A9FC, never returns), with s0 = ios, s1 = the null facet, s2 = stream and s5 = value
// as the original holds them there.
static void throw_no_facet_r16(AllegrexContext &ctx, GuestFrame &frame, u32 return_address, u32 ios, u32 stream, u32 value) {
    ctx.gpr[16] = ios;
    ctx.gpr[17] = 0u;
    ctx.gpr[18] = stream;
    ctx.gpr[21] = value;
    gt::throw_call(frame, ctx, 0x08B5A9FCu, return_address, {});
}

} // namespace

// Stream insertion of the value a1 into the stream a0 through the facet at ios+0x80 (virtual +0x10), inside a sentry. Returns the stream.
void func_08C70D64(Runtime &rt, AllegrexContext &ctx) {
    const u32 stream = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    GuestFrame frame(ctx, 0x50u);
    save_registers_r16(rt, ctx, frame);
    const u32 sentry = frame.at(0x10u);
    call(rt, ctx, 0x08C70314u, {sentry, stream});
    if (u8_at(rt, sentry) != 0u) {
        const u32 ios = virtual_base_r16(rt, stream);
        const u32 facet = word(rt, ios + 0x80u);
        if (facet == 0u) {
            throw_no_facet_r16(ctx, frame, 0x08C70EF4u, ios, stream, value);  // does not return
            return;
        }
        put_through_facet_r16(rt, ctx, frame, stream, ios, facet, value, 0x10u);
    }
    if (sentry_flush_failed_r16(rt, ctx, sentry)) raise_bad_r16(rt, ctx, word(rt, sentry + 4u));
    give(ctx, stream);
}

} // namespace st_08C70D64
} // namespace gt::game

GT_DECOMP(0x08C70D64u, gt::game::st_08C70D64::func_08C70D64, gt::ReturnKind::Word);
