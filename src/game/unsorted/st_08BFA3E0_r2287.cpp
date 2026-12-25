// Structured rewrites of functions from 08BFA3E0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BFA3E0_r2287 {

using namespace gt::game::structured;

// Merges the sorted 8-byte elements [first, middle) and [middle, last) (lengths len1, len2) using buffer: a half that fits is
// parked and merged (0x08BF9DBC / 0x08BF9C34), else both are cut, the middle rotated, the left side merged by recursion
// and the right side by going round again.
void func_08BFA3E0(Runtime &rt, AllegrexContext &ctx) {
    u32 first = argument(ctx, 0);
    u32 middle = argument(ctx, 1);
    u32 last = argument(ctx, 2);
    s32 len1 = signed_of(argument(ctx, 3));
    s32 len2 = signed_of(argument(ctx, 4));
    const u32 buffer = argument(ctx, 5);
    const u32 size = argument(ctx, 6);
    u32 extra = argument(ctx, 7);
    for (;;) {
        GuestFrame frame(ctx, 0x40u);
        put(rt, frame.at(4u), last);
        if (len2 < len1) {
            if (signed_of(size) >= len2) {
                u32 parked_end = buffer;
                const s32 count = signed_of(last - middle) >> 3;
                for (s32 i = 0; i < count; ++i, parked_end += 8u) {
                    const u32 low = word(rt, middle + i * 8u), high = word(rt, middle + i * 8u + 4u);
                    put(rt, parked_end, low);
                    put(rt, parked_end + 4u, high);
                }
                tail_call(ctx, 0x08BF9C34u, {first, middle, buffer, parked_end, word(rt, frame.at(4u)), buffer, size, extra});
                return;
            }
        } else if (signed_of(size) >= len1) {
            u32 parked_end = buffer;
            const s32 count = signed_of(middle - first) >> 3;
            for (s32 i = 0; i < count; ++i, parked_end += 8u) {
                const u32 low = word(rt, first + i * 8u), high = word(rt, first + i * 8u + 4u);
                put(rt, parked_end, low);
                put(rt, parked_end + 4u, high);
            }
            tail_call(ctx, 0x08BF9DBCu, {buffer, parked_end, middle, word(rt, frame.at(4u)), first, buffer, size, extra});
            return;
        }
        u32 first_cut;
        s32 left1, left2;
        if (len2 < len1) {
            left1 = len1 / 2;
            first_cut = first + left1 * 8u;
            const u32 found = call(rt, ctx, 0x08BFA370u, {middle, word(rt, frame.at(4u)), first_cut});
            put(rt, frame.at(0u), found);
            left2 = signed_of(found - middle) >> 3;
        } else {
            left2 = len2 / 2;
            const u32 cut = middle + left2 * 8u;
            put(rt, frame.at(0u), cut);
            first_cut = call(rt, ctx, 0x08BFA300u, {first, middle, cut});
            left1 = signed_of(first_cut - first) >> 3;
        }
        const u32 new_middle =
            call(rt, ctx, 0x08BFA134u,
                 {first_cut, middle, word(rt, frame.at(0u)), static_cast<u32>(len1 - left1), static_cast<u32>(left2), buffer, size});
        call(rt, ctx, 0x08BFA3E0u, {first, first_cut, new_middle, static_cast<u32>(left1), static_cast<u32>(left2), buffer, size, new_middle});
        // The right side: the original jumps back to its own entry.
        first = new_middle;
        middle = word(rt, frame.at(0u));
        last = word(rt, frame.at(4u));
        len1 -= left1;
        len2 -= left2;
        extra = new_middle;
    }
}

} // namespace st_08BFA3E0_r2287
} // namespace gt::game

GT_DECOMP(0x08BFA3E0u, gt::game::st_08BFA3E0_r2287::func_08BFA3E0, gt::ReturnKind::Word);
