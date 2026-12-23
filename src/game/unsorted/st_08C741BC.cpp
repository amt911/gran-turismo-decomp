// Structured rewrites of functions from 08C741BC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C741BC {

using namespace gt::game::structured;

namespace {

// A string representation keeps its length at data-0xC, its capacity at data-8, a shared flag at data-4, and the
// terminator byte at 0x08CDBE28.
static u32 string_length_212(Runtime &rt, u32 data) { return word(rt, data - 0xCu); }

} // namespace

// Appends the text of the string a1 onto the string a0: the text length sits at data-0xC, the buffer's used length at
// block-0xC, its capacity at block-8 and the shared flag at block-4 (above zero means grow); 0x08C75840 grows, then a byte
// or guest::memcpy copies, the length and flag are stored and the terminator written. Returns a0.
void func_08C75D90(Runtime &rt, AllegrexContext &ctx) {
    const u32 string = argument(ctx, 0);
    const u32 other = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const Saved callers(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {31u, 0x10u}});
    u32 text = word(rt, other);
    const u32 length = string_length_212(rt, text);
    if (length != 0u) {
        u32 block = word(rt, string);
        const u32 used = string_length_212(rt, block);
        const u32 needed = length + used;
        bool grow = word(rt, block - 8u) < needed;
        if (!grow) grow = signed_of(word(rt, block - 4u)) > 0;
        u32 base = used;
        if (grow) {
            call(rt, ctx, 0x08C75840u, {string, needed});
            text = word(rt, other);
            block = word(rt, string);
            base = string_length_212(rt, block);
        }
        const u32 target = block + base;
        if (length == 1u) {
            put8(rt, target, u8_at(rt, text));
        } else {
            call(rt, ctx, guest::memcpy, {target, text, length});
        }
        const u32 placed = word(rt, string);
        put(rt, placed - 4u, 0u);
        put(rt, placed - 0xCu, needed);
        put8(rt, placed + needed, u8_at(rt, 0x08CDBE28u));
    }
    give(ctx, string);
}

} // namespace st_08C741BC
} // namespace gt::game

GT_DECOMP(0x08C75D90u, gt::game::st_08C741BC::func_08C75D90, gt::ReturnKind::Word);
