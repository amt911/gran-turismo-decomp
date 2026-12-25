// Structured rewrites of functions from 08C752BC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C752BC_r2140 {

using namespace gt::game::structured;

// String insert: puts `count` characters from `source` at `position` of the string at a0 (data pointer at +0, length at data - 0xC,
// reference count at data - 4). The source may lie inside the string's own buffer. Returns the string.
void func_08C752BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 position = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    const u32 count = argument(ctx, 3);
    {
        GuestFrame frame(ctx, 0x20u);
        const u32 data = word(rt, self);
        const u32 length = word(rt, data - 0xCu);
        const bool bad_position = length < position;
        if (bad_position) {
            // The reports are not expected to return, but the code falls through into a copy. The second report's argument is the
            // a0 left by the first one plus 0x18F0, which only the callee knows: no argument is passed.
            call(rt, ctx, 0x08B5AEDCu, {0x08CB58F0u});
            const GuestResult report = call_full(rt, ctx, 0x08B5ADDCu, {});
            call(rt, ctx, guest::memcpy, {argument(ctx, 0), report.a1, count});
            give(ctx, self);
            return;
        }
        if (0x3FFFFFFCu - length < count) {
            const GuestResult report = call_full(rt, ctx, 0x08B5ADDCu, {0x08CB58F0u});
            call(rt, ctx, guest::memcpy, {argument(ctx, 0), report.a1, count});
            give(ctx, self);
            return;
        }
        const bool before = source < data;
        const bool outside = before || data + length < source;
        const s32 references = outside ? 0 : s32_at(rt, data - 4u);
        if (!outside && references <= 0) {
            const u32 offset = source - data;
            call(rt, ctx, 0x08C74B68u, {self, position, 0u, count});
            const u32 buffer = word(rt, self);
            const u32 moved = buffer + offset;
            const u32 moved_end = moved + count;
            const u32 destination = buffer + position;
            if (destination >= moved_end) {
                // The source lies wholly before the gap.
                if (count != 1u) call(rt, ctx, guest::memcpy, {destination, moved, count});
                else put8(rt, destination, u8_at(rt, moved));
            } else if (moved < destination) {
                // The source straddles the gap: the part before it, then the part that moved past it.
                const u32 head = destination - moved;
                if (head != 1u) call(rt, ctx, guest::memcpy, {destination, moved, head});
                else put8(rt, destination, u8_at(rt, moved));
                const u32 rest = count - head;
                if (rest != 1u) call(rt, ctx, guest::memcpy, {destination + head, destination + count, rest});
                else put8(rt, destination + head, u8_at(rt, destination + count));
            } else {
                // The source moved along with the tail: it now starts at moved_end.
                if (count != 1u) call(rt, ctx, guest::memcpy, {destination, moved_end, count});
                else put8(rt, destination, u8_at(rt, moved_end));
            }
            give(ctx, self);
            return;
        }
        give(ctx, outside ? 1u : static_cast<u32>(references));
    }
    // Outside source or shared buffer.
    tail_call(ctx, 0x08C74D38u, {self, position, 0u, source, count});
}

} // namespace st_08C752BC_r2140
} // namespace gt::game

GT_DECOMP(0x08C752BCu, gt::game::st_08C752BC_r2140::func_08C752BC, gt::ReturnKind::Word);
