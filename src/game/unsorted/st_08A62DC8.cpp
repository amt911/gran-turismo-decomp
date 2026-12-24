// Structured rewrites of functions from 08A62DC8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A62DC8 {

using namespace gt::game::structured;

namespace {

// Drops one reference of the string whose characters start at `data` (header 0xC bytes below, count at data - 4); the shared
// empty string 0x08D74FD0 is left alone. `scratch` is a stack byte handed to the deallocator.
static void release_string_r294(Runtime &rt, AllegrexContext &ctx, u32 data, u32 scratch) {
    const u32 header = data - 0xCu;
    if (header == 0x08D74FD0u) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {header, scratch});
}

} // namespace

// Appends to the string `out` an escaped copy of the text that `source` (virtual +0xC) hands out: bytes 7..0xD as
// two-character escapes, printable ASCII as is, anything else formatted; returns `out`.
void func_08A6A6F0(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x40u);
    call_virtual(rt, ctx, source, 0xCu, {frame.at(4u), source});
    u32 cursor = word(rt, frame.at(4u));
    // The two-character escape of each byte 7..0xD (\a \b \t \n \v \f \r): the strings are stored in the order \a \b \f \n \r \t \v.
    static constexpr u32 kEscapes[7] = {0x08CB04D0u, 0x08CB04D4u, 0x08CB04E4u, 0x08CB04DCu, 0x08CB04E8u, 0x08CB04D8u, 0x08CB04E0u};
    call(rt, ctx, 0x08B85EB8u, {out, 0x08CB04CCu, frame.at(1u)});
    for (; u8_at(rt, cursor) != 0u; ++cursor) {
        const s32 character = s8_at(rt, cursor);
        const u32 escape = static_cast<u32>(character - 7);
        if (escape < 7u) {
            call(rt, ctx, 0x08BEED1Cu, {out, kEscapes[escape], 2u});
        } else if (static_cast<u32>(character - 0x20) < 0x5Fu) {
            u32 data = word(rt, out);
            const u32 header = data - 0xCu;
            const u32 length = word(rt, data - 0xCu) + 1u;
            if (word(rt, header + 4u) < length || s32_at(rt, header + 8u) > 0) {
                call(rt, ctx, 0x08B864ECu, {out, length, header, static_cast<u32>(character)});
                data = word(rt, out);
            }
            put8(rt, data + word(rt, data - 0xCu), static_cast<u32>(character));
            data = word(rt, out);
            put(rt, data - 4u, 0u);
            put(rt, data - 0xCu, length);
            put8(rt, data + length, 0u);
        } else {
            call(rt, ctx, guest::snprintf, {frame.at(8u), 0xAu, 0x08CB04ECu, static_cast<u32>(character)});
            const u32 formatted = call(rt, ctx, guest::strlen, {frame.at(8u)});
            call(rt, ctx, 0x08BEED1Cu, {out, frame.at(8u), formatted});
        }
    }
    call(rt, ctx, 0x08BEED1Cu, {out, 0x08CB04CCu, 1u});
    release_string_r294(rt, ctx, word(rt, frame.at(4u)), frame.at(0u));
    give(ctx, out);
}

} // namespace st_08A62DC8
} // namespace gt::game

GT_DECOMP(0x08A6A6F0u, gt::game::st_08A62DC8::func_08A6A6F0, gt::ReturnKind::Word);
