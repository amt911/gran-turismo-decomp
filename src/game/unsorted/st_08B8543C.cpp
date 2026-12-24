// Structured rewrites of functions from 08B8543C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B8543C {

using namespace gt::game::structured;

// Allocates a string block for `requested` characters over an `old` capacity: doubles old when the request exceeds it, rounds
// page-size blocks to a page, calls 0x08A5BC20(size + 0xD, 4) and stores the capacity at +4; answers the block.
void func_08B8543C(Runtime &rt, AllegrexContext &ctx) {
    const u32 requested = argument(ctx, 0);
    u32 wanted = requested;
    u32 old = argument(ctx, 1);
    u32 limit = 0x3FFFFFFCu;
    GuestFrame frame(ctx, 0x10u);
    if (requested > limit) {
        // The helper should not return; if it does, the tests below use the registers as it leaves them.
        old = call_full(rt, ctx, 0x08B5ADDCu, {0x08C97B8Cu, old, limit}).a1;
        wanted = argument(ctx, 0);
        limit = argument(ctx, 2);
    }
    u32 capacity = requested;
    if (old < wanted) {
        const u32 doubled = old * 2u;
        if (wanted < doubled) capacity = doubled;
    }
    const u32 padded = capacity + 0x1Du;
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
            size = call_full(rt, ctx, 0x08B5ADDCu, {0x08C97C18u, size, length, argument(ctx, 3), fill}).a1;
            self = argument(ctx, 0);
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

// Allocates a block for `length` characters (argument 0) over an old capacity (argument 1): grows to at least double,
// rounds large blocks up to whole pages, and stores the length at block+4. Calls 0x08B5ADDC when length exceeds the maximum.
void func_08B93B20(Runtime &rt, AllegrexContext &ctx) {
    const u32 requested = argument(ctx, 0);
    u32 wanted = requested;
    u32 capacity = argument(ctx, 1);
    u32 max_length = 0x3FFFFFFCu;
    GuestFrame frame(ctx, 0x10u);
    const Saved saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    if (max_length < requested) {
        // The helper should not return; if it does, the tests below use the registers as it leaves them.
        capacity = call_full(rt, ctx, 0x08B5ADDCu, {0x08C9F670u, capacity, max_length}).a1;
        wanted = argument(ctx, 0);
        max_length = argument(ctx, 2);
    }
    u32 length = requested;
    if (capacity < wanted) {
        const u32 doubled = capacity * 2u;
        if (wanted < doubled) length = doubled;
    }
    const u32 padded = length + 0x1Du;
    u32 size = length + 0xDu;
    bool clamped = false;
    if (padded >= 0x1001u && capacity < length) {
        length += 0x1000u - (padded & 0xFFFu);
        size = length + 0xDu;
        if (max_length < length) {
            length = max_length;
            size = 0x40000009u;
            clamped = true;
        }
    }
    u32 block = 0u;
    give(ctx, clamped ? 0x40000000u : 0u);
    if (size != 0u) block = call(rt, ctx, 0x08B35DA0u, {size});
    put(rt, block + 4u, length);
}

} // namespace st_08B8543C
} // namespace gt::game

GT_DECOMP(0x08B8543Cu, gt::game::st_08B8543C::func_08B8543C, gt::ReturnKind::Word);
GT_DECOMP(0x08B86674u, gt::game::st_08B8543C::func_08B86674, gt::ReturnKind::Word);
GT_DECOMP(0x08B93B20u, gt::game::st_08B8543C::func_08B93B20, gt::ReturnKind::Word);
