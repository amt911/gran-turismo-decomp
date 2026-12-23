// Structured rewrites of functions from 08B32460 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B32460 {

using namespace gt::game::structured;

// Resets the subsystem at self: clears self+4, ends the session at 0x08CE0C84 when it is active, queries
// 0x08C7AEF0(&flag) and ends the stream when the status and the flag are both non-zero, then tears down
// self+0x18 with 0x08B323E4 and calls 0x08C7AE40.
void func_08B32460(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    put(rt, self + 4u, 0u);
    const u32 handle = word(rt, 0x08CE0C84u);
    if (static_cast<s32>(handle) >= 0) call(rt, ctx, 0x08C7AEE8u, {handle});
    const s32 status = static_cast<s32>(call(rt, ctx, 0x08C7AEF0u, {frame.at(0u)}));
    const u32 flag = word(rt, frame.at(0u));
    give(ctx, flag);
    if (status >= 0 && flag != 0u) call(rt, ctx, 0x08C7AED8u, {});
    call(rt, ctx, 0x08B323E4u, {self + 0x18u});
    call(rt, ctx, 0x08C7AE40u, {});
}

// Constructor for the object at self: installs the vtable 0x08CDA730, clears self+4 and self+8, allocates
// 0x2C00 bytes with 0x08B318E4 into self+0x18, and clears the nine bytes at self+0xC..self+0x14.
void func_08B328E8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    give(ctx, 0x08CDA730u);
    put(rt, self, 0x08CDA730u);
    put(rt, self + 4u, 0u);
    put(rt, self + 8u, 0u);
    call(rt, ctx, 0x08B318E4u, {0x2C00u});
    put(rt, self + 0x18u, given(ctx));
    for (u32 offset = 0u; offset < 9u; ++offset) put8(rt, self + 0xCu + offset, 0u);
}

// Constructs the object at self by calling 0x08B22C74(self, second, 0x08C93B34), then installs the vtable
// 0x08CDA820 at self+0 (v0 = that vtable).
void func_08B32AD0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 second = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08B22C74u, {self, second, 0x08C93B34u});
    put(rt, self, 0x08CDA820u);
    give(ctx, 0x08CDA820u);
}

// Calls 0x08B34DA8(self), then clears self+0x14, self+8, the byte at self+0xC and self+0x10.
void func_08B331E4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08B34DA8u, {self});
    put(rt, self + 0x14u, 0u);
    put(rt, self + 8u, 0u);
    put8(rt, self + 0xCu, 0u);
    put(rt, self + 0x10u, 0u);
}

// Polls 0x08B2DE00 (a0 = 100000 on every call) and calls 0x08B2E2B8 while it answers non-zero.
void func_08B33AF4(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    u32 busy = call(rt, ctx, 0x08B2DE00u, {100000u});
    while (busy != 0u) {
        call(rt, ctx, 0x08B2E2B8u, {});
        busy = call(rt, ctx, 0x08B2DE00u, {100000u});
    }
}

// Seeks the file fd (0x08B33AF4, 0x08B33ACC, then sceIoLseek 0x08C7A880 with fd, a1, offset_low = a2,
// offset_high = a3, whence = t0). If the seek did not schedule a retry (0x08B33A7C == 0) and
// 0x08B2DE00 is non-zero, the answer becomes 0x80020321:0. A negative high word with a retry pending
// starts another round; otherwise the 64-bit answer (v0:v1) is returned.
void func_08B33B30(Runtime &rt, AllegrexContext &ctx) {
    const u32 fd = argument(ctx, 0);
    const u32 offset_low = argument(ctx, 2);
    const u32 offset_high = argument(ctx, 3);
    const u32 whence = argument(ctx, 4);
    GuestFrame frame(ctx, 0x20u);
    u32 low = 0u, high = 0u;
    for (;;) {
        call(rt, ctx, 0x08B33AF4u, {});
        call(rt, ctx, 0x08B33ACCu, {fd});
        const u64 seek = call_wide(rt, ctx, 0x08C7A880u, {fd, argument(ctx, 1), offset_low, offset_high, whence});
        low = static_cast<u32>(seek);
        high = static_cast<u32>(seek >> 32);
        const bool retry = call(rt, ctx, 0x08B33A7Cu, {fd}) != 0u;
        if (!retry && call(rt, ctx, 0x08B2DE00u, {}) != 0u) {
            low = 0x80020321u;
            high = 0u;
            break;
        }
        if (static_cast<s32>(high) < 0 && retry) {
            give(ctx, low);
            continue;
        }
        break;
    }
    give_pair(ctx, low, high);
}

// If the counter at 0x08D69274 is positive, writes it into a stack slot, runs 0x08C7A820(0x08CB54FC,
// 0x02415822, &slot, 4, 0, 0), releases the counter through 0x08C7A9C0 and clears it.
void func_08B340D0(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 kCounter = 0x08D69274u;
    GuestFrame frame(ctx, 0x20u);
    const s32 count = static_cast<s32>(word(rt, kCounter));
    give(ctx, static_cast<u32>(count));
    if (count <= 0) return;
    put(rt, frame.at(0u), static_cast<u32>(count));
    call(rt, ctx, 0x08C7A820u, {0x08CB54FCu, 0x02415822u, frame.at(0u), 4u, 0u, 0u});
    call(rt, ctx, 0x08C7A9C0u, {word(rt, kCounter)});
    put(rt, kCounter, 0u);
}

// For each index below the count at object+0x10 (re-read after every call), tests the bit `index` in the
// bitmap at *bits and calls 0x08B37C24(object, bits, index) when it is set.
void func_08B37D8C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 bits = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    s32 count = static_cast<s32>(word(rt, object + 0x10u));
    for (s32 index = 0; index < count; ++index) {
        const s32 adjust = index < 0 ? 7 : 0;
        const s32 byte_offset = (index + adjust) >> 3;
        const u32 byte = u8_at(rt, word(rt, bits) + static_cast<u32>(byte_offset));
        const s32 shift = ((index + adjust) & 7) - adjust;
        const bool set = ((static_cast<s32>(byte) >> (shift & 31)) & 1) != 0;
        if (set) {
            call(rt, ctx, 0x08B37C24u, {object, bits, static_cast<u32>(index)});
            count = static_cast<s32>(word(rt, object + 0x10u));
        }
        give(ctx, static_cast<u32>(index) + 1u < static_cast<u32>(count) ? 1u : 0u);
    }
}

// Destructor: installs the vtable 0x08CDA928 at self+0, destroys the members at self+0x1C and self+0x14 with
// 0x08C50CCC, stores 0x08CDA8F8 at self+0xC, releases the shared object at self+0x10 (virtual slot 4 when
// its count reaches zero), then installs the base vtable 0x08CD9428 at self+0 (v0 = that vtable).
void func_08B38D70(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    put(rt, self, 0x08CDA928u);
    call(rt, ctx, 0x08C50CCCu, {self + 0x1Cu});
    call(rt, ctx, 0x08C50CCCu, {self + 0x14u});
    const u32 counted = word(rt, self + 0x10u);
    put(rt, self + 0xCu, 0x08CDA8F8u);
    if (counted != 0u) {
        const u32 references = word(rt, counted + 4u) - 1u;
        put(rt, counted + 4u, references);
        if (references == 0u) call_virtual(rt, ctx, counted, 4u, {counted});
    }
    give(ctx, 0x08CD9428u);
    put(rt, self, 0x08CD9428u);
}

} // namespace st_08B32460
} // namespace gt::game

GT_DECOMP(0x08B32460u, gt::game::st_08B32460::func_08B32460, gt::ReturnKind::Word);
GT_DECOMP(0x08B328E8u, gt::game::st_08B32460::func_08B328E8, gt::ReturnKind::Word);
GT_DECOMP(0x08B32AD0u, gt::game::st_08B32460::func_08B32AD0, gt::ReturnKind::Word);
GT_DECOMP(0x08B331E4u, gt::game::st_08B32460::func_08B331E4, gt::ReturnKind::Word);
GT_DECOMP(0x08B33AF4u, gt::game::st_08B32460::func_08B33AF4, gt::ReturnKind::Word);
GT_DECOMP(0x08B33B30u, gt::game::st_08B32460::func_08B33B30, gt::ReturnKind::Word);
GT_DECOMP(0x08B340D0u, gt::game::st_08B32460::func_08B340D0, gt::ReturnKind::Word);
GT_DECOMP(0x08B37D8Cu, gt::game::st_08B32460::func_08B37D8C, gt::ReturnKind::Word);
GT_DECOMP(0x08B38D70u, gt::game::st_08B32460::func_08B38D70, gt::ReturnKind::Word);
