// Structured rewrites of functions from 08ABE3A4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08ABE3A4_r2218 {

using namespace gt::game::structured;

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
    call(rt, ctx, 0x08B3767Cu, {buffer, size, 0x08CB467Cu, static_cast<u32>(decimals), low, high});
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

// (self, mode, a2, a3): object = 0x08B0A5F0(self, mode ^ 2); when non-null, answers its virtual +0xF0(object, mode == 2 ? a2 : -1, a3)
// (also left in v1), else 0. The frame slots 0x0/0x4 hold the null sentinel and a3 before the call.
void func_08B0A6E0(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = argument(ctx, 0);
    const u32 mode = argument(ctx, 1) ^ 2u;
    const u32 middle = mode == 0u ? argument(ctx, 2) : 0xFFFFFFFFu;
    const u32 third = argument(ctx, 3);
    put(rt, frame.at(0x0u), 0xFFFFFFFFu);
    put(rt, frame.at(0x4u), third);
    const u32 object = call(rt, ctx, 0x08B0A5F0u, {self, mode});
    u32 answer = 0u;
    if (object != 0u) answer = call_virtual(rt, ctx, object, 0xF0u, {object, middle, third});
    give_pair(ctx, answer, answer);
}

} // namespace st_08ABE3A4_r2218
} // namespace gt::game

GT_DECOMP(0x08ABE3A4u, gt::game::st_08ABE3A4_r2218::func_08ABE3A4, gt::ReturnKind::Word);
GT_DECOMP(0x08B0A6E0u, gt::game::st_08ABE3A4_r2218::func_08B0A6E0, gt::ReturnKind::Word);
