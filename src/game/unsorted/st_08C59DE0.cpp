// Structured rewrites of functions from 08C59DE0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C59DE0 {

using namespace gt::game::structured;

// Calls virtual slot 0x24 of the object at a0 on the 8-byte record at a1 ({word at +0, byte at +4}), with a2,
// the signed byte a3, a4, a5 and a6 passed along; returns its result in v0 and a frame byte in v1.
void func_08C59DE0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 record = argument(ctx, 1);
    const u32 flag = static_cast<u32>(static_cast<s8>(argument(ctx, 3)));
    GuestFrame frame(ctx, 0x30u);
    const u32 table = word(rt, object);
    const u32 count = u8_at(rt, record + 4u);
    const u32 value = word(rt, record);
    const u32 method = word(rt, table + 0x24u);
    put(rt, frame.at(8u), value);
    put8(rt, frame.at(0xCu), count);
    const u32 result = call_pointer(rt, ctx, method, {object, frame.at(8u), argument(ctx, 2), flag, argument(ctx, 4),
                                                       argument(ctx, 5), argument(ctx, 6)});
    put(rt, frame.at(0x14u), count);
    const u32 frame_word = u8_at(rt, frame.at(0x14u));
    put8(rt, frame.at(4u), frame_word);
    give_pair(ctx, result, frame_word);
}

// Formats one field (a1 = {sink, byte}, a2 = locale holder, t0 = value, t1 / t2 = format letter and modifier) into a scratch
// buffer and writes it to the sink. Returns the sink in v0 and, in v1, the word holding the failed flag.
void func_08C5F1C8(Runtime &rt, AllegrexContext &ctx) {
    const u32 output = argument(ctx, 1);
    const u32 holder = argument(ctx, 2);
    const u32 value = argument(ctx, 4);
    const u32 letter = static_cast<u32>(static_cast<s8>(argument(ctx, 5)));
    const u32 modifier = static_cast<u32>(static_cast<s8>(argument(ctx, 6)));
    GuestFrame frame(ctx, 0x160u);
    const u32 format = frame.at(0u);
    const u32 sink = word(rt, output);
    const u32 failed_before = u8_at(rt, output + 4u);
    put(rt, format + 0x114u, value);
    put(rt, format + 0x118u, letter);
    put(rt, format + 0x11Cu, modifier);
    put(rt, format + 0x110u, failed_before);
    const u32 facet = call(rt, ctx, 0x08B64C80u, {holder + 0x6Cu});
    const u32 index = call(rt, ctx, 0x08B5C2B0u, {0x08D77478u});
    const u32 container = word(rt, holder + 0x6Cu);
    const u32 count = word(rt, container + 8u);
    const u32 items = word(rt, container + 4u);
    const u32 element = index < count ? word(rt, items + index * 4u) : 0u;
    if (element == 0u) {
        call(rt, ctx, 0x08B5A9FCu, {index});  // throws: no such element
        return;
    }
    GuestFrame scratch(ctx, 0x90u);
    const u32 buffer = scratch.at(0u);
    if (s8_at(rt, facet + 0x1Cu) != 0) {
        put8(rt, format, u8_at(rt, facet + 0x42u));
    } else {
        for (u32 i = 0u; i < 0x100u; ++i) put8(rt, format + 0xCu + i, 0u);
        const u32 identity = format + 0xCu;
        call_virtual(rt, ctx, facet, 0x1Cu, {facet, identity, format + 0x10Cu, facet + 0x1Du});
        put8(rt, facet + 0x1Cu, 1u);
        if (call(rt, ctx, 0x08B36170u, {identity, facet + 0x1Du, 0x100u}) != 0u) {
            put8(rt, facet + 0x1Cu, 2u);
            put8(rt, format, call_virtual(rt, ctx, facet, 0x18u, {facet, 0x25u}));
        } else {
            put8(rt, format, call_virtual(rt, ctx, facet, 0x18u, {facet, 0x25u}));
        }
    }
    if (modifier != 0u) {
        put8(rt, format + 3u, 0u);
        put8(rt, format + 1u, modifier);
        put8(rt, format + 2u, letter);
    } else {
        put8(rt, format + 2u, 0u);
        put8(rt, format + 1u, letter);
    }
    call(rt, ctx, 0x08B61010u, {element, buffer, 0x80u, format, word(rt, format + 0x114u)});
    const u32 length = call(rt, ctx, guest::strlen, {buffer});
    u32 failed = word(rt, format + 0x110u);
    if (failed == 0u) {
        const u32 written = call_virtual(rt, ctx, sink, 0x30u, {sink, buffer, length});
        if (length != written) failed = 1u;
    }
    put8(rt, format + 8u, failed);
    give_pair(ctx, sink, word(rt, format + 8u));
}

} // namespace st_08C59DE0
} // namespace gt::game

GT_DECOMP(0x08C59DE0u, gt::game::st_08C59DE0::func_08C59DE0, gt::ReturnKind::DoubleWord);
GT_DECOMP(0x08C5F1C8u, gt::game::st_08C59DE0::func_08C5F1C8, gt::ReturnKind::DoubleWord);
