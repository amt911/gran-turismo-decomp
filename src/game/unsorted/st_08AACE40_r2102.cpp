// Structured rewrites of functions from 08AACE40 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AACE40_r2102 {

using namespace gt::game::structured;

// Initialiser for the object at self: formats 0x08CB3E70 into a text, passes it to the object's virtual +0x108, releases the
// text, stores a fresh handle at +0x38 (retaining it, releasing the old one), then registers two callbacks (0x08B87108).
// Returns what the last 0x08B87108 call returns.
void func_08AB4EE8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 text = frame.at(4u);
    call(rt, ctx, 0x08B85EB8u, {text, 0x08CB3E70u, frame.at(1u)});
    const u32 method = word(rt, word(rt, self) + 0x108u);
    call_pointer(rt, ctx, method, {self, text});
    const u32 data = word(rt, frame.at(4u));
    if (data - 0xCu != 0x08D74FD0u && signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0) {
        call(rt, ctx, 0x08B8542Cu, {data - 0xCu, frame.at(0u)});
    }
    const u32 handle = call(rt, ctx, 0x08A76A94u);
    if (handle != 0u) call(rt, ctx, 0x08A5BA08u, {handle});
    const u32 old = word(rt, self + 0x38u);
    if (old != 0u) call(rt, ctx, 0x08A5B930u, {old});
    put(rt, self + 0x38u, handle);
    call(rt, ctx, 0x08B87108u, {self, 0x08CB3E78u, 0x08AB4E18u});
    call(rt, ctx, 0x08B87108u, {self, 0x08CB3E80u, 0x08AB4CECu});
}

// Formats a number (a0, a1 = its two words; a3 = decimals) into the buffer (t0, size t1), then rewrites it with a '.' before the
// decimals and, when a group size (a2) is given, a ',' between groups; the text is built backwards on the stack and copied back.
void func_08ABE3A4(Runtime &rt, AllegrexContext &ctx) {
    const u32 low = argument(ctx, 0);
    const u32 high = argument(ctx, 1);
    const s32 group = signed_of(argument(ctx, 2));
    const s32 decimals = signed_of(argument(ctx, 3));
    const u32 buffer = argument(ctx, 4);
    const u32 size = argument(ctx, 5);
    GuestFrame frame(ctx, 0xA0u);
    call(rt, ctx, 0x08B3767Cu, {frame.at(0x80u), size, 0x08CB467Cu, static_cast<u32>(decimals), low, high});
    const s32 length = signed_of(call(rt, ctx, 0x08B35F60u, {buffer}));
    put8(rt, frame.at(0x7Fu), 0u);
    s32 position = 0x7E;
    if (length > 0) {
        u32 source = buffer + static_cast<u32>(length) - 1u;
        s32 index = 1 - decimals;
        s32 copied = 0;
        do {
            put8(rt, frame.at(static_cast<u32>(position)), u8_at(rt, source));
            ++copied;
            s32 next = position - 1;
            if (copied < length && s8_at(rt, source - 1u) != '-') {
                if (decimals != 0 && decimals == copied) {
                    put8(rt, frame.at(static_cast<u32>(next)), '.');
                    next = position - 2;
                } else if (group != 0 && remainder(index, group) == 0) {
                    put8(rt, frame.at(static_cast<u32>(next)), ',');
                    next = position - 2;
                }
            }
            position = next;
            --source;
            ++index;
        } while (length != copied);
    }
    // Not more digits than decimals: pad with zeros and put "0." in front.
    if (decimals >= length) {
        for (s32 zeros = decimals - length; zeros > 0; --zeros) {
            put8(rt, frame.at(static_cast<u32>(position)), '0');
            --position;
        }
        put8(rt, frame.at(static_cast<u32>(position - 1)), '0');
        put8(rt, frame.at(static_cast<u32>(position)), '.');
        position -= 2;
    }
    call(rt, ctx, 0x08B7C830u, {buffer, frame.at(static_cast<u32>(position + 1)), size});
}

} // namespace st_08AACE40_r2102
} // namespace gt::game

GT_DECOMP(0x08AB4EE8u, gt::game::st_08AACE40_r2102::func_08AB4EE8, gt::ReturnKind::Word);
GT_DECOMP(0x08ABE3A4u, gt::game::st_08AACE40_r2102::func_08ABE3A4, gt::ReturnKind::Word);
