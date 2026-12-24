// Structured rewrites of functions from 08C752BC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C752BC {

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
            // The reports are not expected to return, but the code falls through into a copy. The second report's argument is built on
            // whatever the first one left in a0.
            call(rt, ctx, 0x08B5AEDCu, {0x08CB58F0u});
            const GuestResult report = call_full(rt, ctx, 0x08B5ADDCu, {argument(ctx, 0) + 0x18F0u});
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

// String member (a0 = string, a1 = position, a2 = pointer to the string data, a3 = count, t0 = limit): tail-calls
// 0x08C752BC(a0, a1, data + count, min(limit, size - count), limit, count). A count past the size is reported, then runs into 0x08C75504.
void func_08C754BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 string = argument(ctx, 0);
    const u32 position = argument(ctx, 1);
    const u32 data = word(rt, argument(ctx, 2));
    const u32 count = argument(ctx, 3);
    const u32 limit = argument(ctx, 4);
    u32 taken = limit;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 size = word(rt, data - 0xCu);
        if (size < count) {
            give(ctx, 1u);
            call(rt, ctx, 0x08B5AEDCu, {0x08CB58F0u, position, data, limit, limit, count});
            call(rt, ctx, 0x08C75504u);  // no epilogue: runs into the next function
            frame.release();
            return;
        }
        const u32 rest = size - count;
        if (!(limit < rest)) taken = rest;
    }
    tail_call(ctx, 0x08C752BCu, {string, position, data + count, taken, limit, count});
}

// String resize (a0 = string, a1 = new length, a2 = a signed byte filler): longer tail-calls 0x08C7598C(a0, new - length, filler),
// shorter tail-calls 0x08C74B68(a0, new, length - new, 0), equal returns 0. Above 0x3FFFFFFC reports the errors and runs into 0x08C75AF0.
void func_08C75A68(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 new_length = argument(ctx, 1);
    const u32 filler = static_cast<u32>(static_cast<s32>(static_cast<s8>(argument(ctx, 2))));
    u32 length = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 data = word(rt, self);
        length = word(rt, data - 0xCu);
        if (0x3FFFFFFCu < new_length) {
            give(ctx, 1u);
            call(rt, ctx, 0x08B5ADDCu, {0x08CB5934u, new_length, length, argument(ctx, 3), filler});
            call(rt, ctx, 0x08B5AEDCu, {0x08CB5908u});
            call(rt, ctx, 0x08C75AF0u);  // no epilogue: runs into the next function
            frame.release();
            return;
        }
    }
    give(ctx, 0u);
    if (length < new_length) {
        tail_call(ctx, 0x08C7598Cu, {self, new_length - length, filler});
    } else if (new_length < length) {
        tail_call(ctx, 0x08C74B68u, {self, new_length, length - new_length, 0u});
    }
}

} // namespace st_08C752BC
} // namespace gt::game

GT_DECOMP(0x08C752BCu, gt::game::st_08C752BC::func_08C752BC, gt::ReturnKind::Word);
GT_DECOMP(0x08C754BCu, gt::game::st_08C752BC::func_08C754BC, gt::ReturnKind::Word);
GT_DECOMP(0x08C75A68u, gt::game::st_08C752BC::func_08C75A68, gt::ReturnKind::Word);
