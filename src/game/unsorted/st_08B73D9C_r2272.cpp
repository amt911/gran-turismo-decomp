// Structured rewrites of functions from 08B73D9C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B73D9C_r2272 {

using namespace gt::game::structured;

// (scene, holder): when holder+0x74 is set, compares the words of scene and holder through the size table 0x08D72BB4,
// passing differing non-zero pairs to 0x08B79A88 with the table byte; else aborts (0x08B77B04) unless table[0x1D] is 4,
// and copies holder+0x4CC into a stack slot linked at holder+0x74. Gives 0 if scene+0x74 is set, else the difference.
void func_08B73D9C(Runtime &rt, AllegrexContext &ctx) {
    const u32 scene = argument(ctx, 0);
    const u32 holder = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 sizes = 0x08D72BB4u;
    const u32 sizes_end = 0x08D72CE6u;
    if (word(rt, holder + 0x74u) != 0u) {
        u32 target = scene;
        u32 source = holder;
        for (u32 size = sizes; size != sizes_end; ++size) {
            const u32 from = word(rt, source);
            const u32 to = word(rt, target);
            if (from != 0u && to != 0u && to != from) call(rt, ctx, 0x08B79A88u, {to, from, u8_at(rt, size)});
            target += 4u;
            source += 4u;
        }
    } else {
        if (u8_at(rt, sizes + 0x1Du) != 4u) {
            call(rt, ctx, 0x08B77B04u, {word(rt, holder + 0x4CCu)});
            call(rt, ctx, 0x08B73ED0u);
            return;
        }
        const u32 first_word = word(rt, holder + 0x4CCu);
        put(rt, frame.at(0u), first_word);
        put(rt, holder + 0x74u, frame.at(0u));
        u32 target = scene;
        u32 source = holder;
        for (u32 size = sizes; size != sizes_end; ++size) {
            const u32 from = word(rt, source);
            const u32 to = word(rt, target);
            if (from != 0u && to != 0u && to != from) call(rt, ctx, 0x08B79A88u, {to, from, u8_at(rt, size)});
            target += 4u;
            source += 4u;
        }
    }
    if (word(rt, scene + 0x74u) != 0u) {
        give(ctx, 0u);
        return;
    }
    if (u8_at(rt, sizes + 0x1Du) != 4u) {
        give(ctx, 4u);
        call(rt, ctx, 0x08B77B04u, {word(rt, holder + 0x74u)});
        call(rt, ctx, 0x08B73ED0u);
        return;
    }
    give(ctx, word(rt, word(rt, holder + 0x74u)) - word(rt, scene + 0x4CCu) + word(rt, holder + 0x4E4u));
}

// Runs rounds of 0x08B7394C / 0x08B75204 on the target (a1) until the round's mode or the optional callback ends it.
// a0 = source. Returns 2 on failure or a callback answer other than 7 or 8 (7 is returned as is); else 0x08B77B04(target),
// then 0x08B75710.
void func_08B7564C(Runtime &rt, AllegrexContext &ctx) {
    const u32 source = argument(ctx, 0);
    const u32 target = argument(ctx, 1);
    GuestFrame frame(ctx, 0x9F0u);
    u32 mode;
    for (;;) {
        const u32 failed = call(rt, ctx, 0x08B7394Cu, {target, frame.at(0u)});
        mode = word(rt, target + 0x4D0u) != word(rt, source + 0x10u) ? 0u : 4u;
        if (failed != 0u) {
            give(ctx, 2u);
            return;
        }
        const u32 callback = word(rt, frame.at(0x9B0u));
        if (callback != 0u) {
            const u32 answer = call_pointer(rt, ctx, callback,
                                            {1u, mode | 2u, word(rt, source), word(rt, source + 4u), source, target});
            if (answer == 7u) return;
            give(ctx, 2u);
            if (answer != 8u) return;
        }
        if (mode != 0u) break;
        call(rt, ctx, 0x08B75204u, {target, frame.at(0u)});
    }
    call(rt, ctx, 0x08B77B04u, {target});
    call(rt, ctx, 0x08B75710u);
}

// Walks the list at reent+0x148 (reent from 0x08B79E68): each block has a count at +4, handlers at +8+4i, their argument
// words at +0x88+4i and a bitmask at +0x108. Handlers run from last to first, with (status, word) when their bit is set,
// else with no argument of their own. Then 0x08B77654(status), and on into 0x08B77E28 should that return.
void func_08B77D5C(Runtime &rt, AllegrexContext &ctx) {
    const u32 status = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    const u32 reent = call(rt, ctx, 0x08B79E68u);
    for (u32 block = word(rt, reent + 0x148u); block != 0u; block = word(rt, block)) {
        const u32 count = word(rt, block + 4u);
        const u32 argument_words = block + 0x88u;
        const s32 last = signed_of(count) - 1;
        if (last < 0) continue;
        u32 slot = block + 8u + static_cast<u32>(last) * 4u;
        u32 argument_slot = argument_words + static_cast<u32>(last) * 4u;
        u32 bit = 1u << (static_cast<u32>(last) & 31u);
        u32 done = 0u;
        do {
            const u32 handler = word(rt, slot);
            ++done;
            if ((word(rt, argument_words + 0x80u) & bit) != 0u) {
                call_pointer(rt, ctx, handler, {status, word(rt, argument_slot)});
            } else {
                call_pointer(rt, ctx, handler);
            }
            bit = static_cast<u32>(signed_of(bit) >> 1);
            slot -= 4u;
            argument_slot -= 4u;
        } while (done != count);
    }
    call(rt, ctx, 0x08B77654u, {status});
    call(rt, ctx, 0x08B77E28u);
}

// Allocates a string block for `wanted` characters over an `old` capacity: doubles old when wanted exceeds it, rounds
// page-size blocks to a page, calls 0x08A5BC20(size + 0xD, 4) and stores the capacity at +4; answers the block.
void func_08B8543C(Runtime &rt, AllegrexContext &ctx) {
    u32 wanted = argument(ctx, 0);
    const u32 old = argument(ctx, 1);
    const u32 limit = 0x3FFFFFFCu;
    GuestFrame frame(ctx, 0x10u);
    if (wanted > limit) {
        call_full(rt, ctx, 0x08B5ADDCu, {0x08C97B8Cu, old, limit});
        wanted = argument(ctx, 0);
    }
    u32 capacity = wanted;
    u32 padded = capacity + 0x1Du;
    if (old < wanted) {
        const u32 doubled = old << 1;
        if (wanted < doubled) capacity = doubled;
        padded = capacity + 0x1Du;
    }
    u32 size = capacity + 0xDu;
    if (padded >= 0x1001u && old < capacity) {
        capacity += 0x1000u - (padded & 0xFFFu);
        size = capacity + 0xDu;
        if (limit < capacity) {
            capacity = limit;
            size = 0x40000009u;
        }
    }
    const u32 block = call(rt, ctx, 0x08A5BC20u, {size, 4u});
    put(rt, block + 4u, capacity);
}

// basic_string::resize(self, size, fill): tail-calls 0x08B86598(self, size - length, fill) to grow,
// 0x08B8634C(self, size, length - size, 0) to cut, and does nothing when the length already is size.
void func_08B86674(Runtime &rt, AllegrexContext &ctx) {
    u32 self = argument(ctx, 0);
    u32 size = argument(ctx, 1);
    u32 fill = static_cast<u32>(static_cast<s32>(static_cast<s8>(argument(ctx, 2))));
    u32 length;
    {
        GuestFrame frame(ctx, 0x10u);
        length = word(rt, word(rt, self) - 0xCu);
        if (size > 0x3FFFFFFCu) {
            call_full(rt, ctx, 0x08B5ADDCu, {0x08C97C18u, size, length, argument(ctx, 3), fill});
            self = argument(ctx, 0);
            size = argument(ctx, 1);
            length = argument(ctx, 2);
            fill = argument(ctx, 4);
        }
    }
    if (length < size) {
        tail_call(ctx, 0x08B86598u, {self, size - length, fill});
    } else if (size < length) {
        if (size > length) call(rt, ctx, 0x08B5AEDCu, {0x08C97C30u, size, length});
        tail_call(ctx, 0x08B8634Cu, {self, size, length - size, 0u});
    } else {
        give(ctx, length < size ? 1u : 0u);
    }
}

// Allocates a block for `length` characters (argument 0) with room for `capacity` (argument 1): grows to at least double,
// rounds large blocks up to whole pages, and stores the length at block+4. Calls 0x08B5ADDC when length exceeds the maximum.
void func_08B93B20(Runtime &rt, AllegrexContext &ctx) {
    u32 length = argument(ctx, 0);
    u32 capacity = argument(ctx, 1);
    const u32 max_length = 0x3FFFFFFCu;
    GuestFrame frame(ctx, 0x10u);
    const Saved saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    bool threw = false;
    if (max_length < length) {
        // The call throws. Should it return, only the a1 it leaves is known: the capacity from here on.
        capacity = call_full(rt, ctx, 0x08B5ADDCu, {0x08C9F670u, capacity, max_length}).a1;
        threw = true;
    }
    if (!threw && capacity < length && length < capacity * 2u) length = capacity * 2u;
    const u32 size = length + 0x1Du;
    u32 request = length + 0xDu;
    bool clamped = false;
    if (size >= 0x1001u && capacity < length) {
        length += 0x1000u - (size & 0xFFFu);
        request = length + 0xDu;
        if (!threw && max_length < length) {
            length = max_length;
            request = 0x40000009u;
            clamped = true;
        }
    }
    u32 block = 0u;
    give(ctx, clamped ? 0x40000000u : 0u);
    if (request != 0u) {
        // After the throwing call the argument registers are left as they stand.
        block = threw ? call(rt, ctx, 0x08B35DA0u) : call(rt, ctx, 0x08B35DA0u, {request});
    }
    put(rt, block + 4u, length);
}

} // namespace st_08B73D9C_r2272
} // namespace gt::game

GT_DECOMP(0x08B73D9Cu, gt::game::st_08B73D9C_r2272::func_08B73D9C, gt::ReturnKind::Word);
GT_DECOMP(0x08B7564Cu, gt::game::st_08B73D9C_r2272::func_08B7564C, gt::ReturnKind::Word);
GT_DECOMP(0x08B77D5Cu, gt::game::st_08B73D9C_r2272::func_08B77D5C, gt::ReturnKind::Void);
GT_DECOMP(0x08B8543Cu, gt::game::st_08B73D9C_r2272::func_08B8543C, gt::ReturnKind::Word);
GT_DECOMP(0x08B86674u, gt::game::st_08B73D9C_r2272::func_08B86674, gt::ReturnKind::Word);
GT_DECOMP(0x08B93B20u, gt::game::st_08B73D9C_r2272::func_08B93B20, gt::ReturnKind::Word);
