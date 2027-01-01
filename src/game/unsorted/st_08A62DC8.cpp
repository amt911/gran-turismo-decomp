// Structured rewrites of functions from 08A62DC8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CB0.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08A6.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/game/typed.hpp"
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
    if (header == &g_empty_string_sentinel) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {header, scratch});
}

} // namespace

} // namespace st_08A62DC8
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08A62DC8;

// Appends to the string `out` an escaped copy of the text that `source` (virtual +0xC) hands out: bytes 7..0xD as
// two-character escapes, printable ASCII as is, anything else formatted; returns `out`.
GT_FUNCTION(0x08A6A6F0u, hSymbol_format_escaped_string, Word, (Game &game, Ptr<hSymbol> out, u32 source)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u8, local_8, 8u);
    call_virtual(game, source, 0xCu, {address_of(local_4), source});
    u32 cursor = local_4;
    // The two-character escape of each byte 7..0xD (\a \b \t \n \v \f \r): the strings are stored in the order \a \b \f \n \r \t \v.
    static constexpr u32 kEscapes[7] = {text_08CB04D0, text_08CB04D4, text_08CB04E4, text_08CB04DC, text_08CB04E8, text_08CB04D8, text_08CB04E0};
    String_from_text(game, pointer_cast<Object_08B85EB8>(out), table_symbol_escape_text, frame.at(1u));
    for (; u32(*Ptr<u8>{cursor}) != 0u; ++cursor) {
        const s32 character = s8(*Ptr<u8>{cursor});
        const u32 escape = static_cast<u32>(character - 7);
        if (escape < 7u) {
            String_append_text(game, pointer_cast<Object_08BEED1C>(out), kEscapes[escape], 2u);
        } else if (static_cast<u32>(character - 0x20) < 0x5Fu) {
            Ptr<u8> data = out->method_table;
            const Ptr<Object_08A6A6F0_header> header = data - 0xCu;
            const u32 length = word(game, data - 0xCu) + 1u;
            if (header->capacity < length || header->f8 > 0) {
                reserve_byte_string_capacity(game, pointer_cast<u32>(out), length);
                data = out->method_table;
            }
            put8(game, data + word(game, data - 0xCu), static_cast<u32>(character));
            data = out->method_table;
            put(game, data - 4u, 0u);
            put(game, data - 0xCu, length);
            data[length] = 0u;
        } else {
            gt_libc_snprintf(game, address_of(local_8), 0xAu, text_08CB04EC, static_cast<u32>(character));
            const u32 formatted = gt_libc_strlen(game, address_of(local_8));
            String_append_text(game, pointer_cast<Object_08BEED1C>(out), &local_8, formatted);
        }
    }
    String_append_text(game, pointer_cast<Object_08BEED1C>(out), table_symbol_escape_text, 1u);
    release_string_r294(game.rt, game.ctx, local_4, frame.at(0u));
    return out;
}

} // namespace gt::game
