// Structured rewrites of functions from 08B2F1B4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B2F1B4 {

using namespace gt::game::structured;

// Passes the value at +0 of the object to 0x08C7A938 when it is positive, then clears it.
void func_08B2F1B4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 count = word(rt, object);
    give(ctx, count);
    if (signed_of(count) > 0) {
        call(rt, ctx, 0x08C7A938u, {count});
        put(rt, object, 0u);
    }
}

// Constructor of the object in a0: vtable, cleared fields and tables, a 0x4C00 block at +0x964C. It becomes the global at 0x08D69160.
void func_08B2F31C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 high_fields = self + 0x10000u;
    put(rt, self, 0x08CDA720u);
    put(rt, self + 0xA0u, 0u);
    put(rt, self + 0xA8u, 0u);
    put(rt, self + 0xA4u, 0u);
    put(rt, self + 0xACu, 0u);
    put8(rt, self + 6u, 1u);
    put(rt, self + 0xCu, 0xFFFFFFFFu);
    put8(rt, self + 4u, 0u);
    put8(rt, self + 5u, 0u);
    put8(rt, self + 7u, 0u);
    put8(rt, self + 8u, 0u);
    put(rt, self + 0x10u, 0u);
    put(rt, self + 0x14u, 0u);
    put(rt, self + 0x18u, 0u);
    put(rt, self + 0x8F8u, 0u);
    give(ctx, 1u);
    call(rt, ctx, 0x08B28DCCu, {self + 0x8FCu});
    put(rt, self + 0x12B0u, 0u);
    put(rt, self + 0x12B4u, 0u);
    put(rt, high_fields - 0x69C0u, 0u);
    put(rt, high_fields - 0x69BCu, 0u);
    put(rt, high_fields - 0x69C4u, 0xFFFFFFFFu);
    put(rt, self + 0x12A8u, 0xFFFFFFFFu);
    put(rt, high_fields - 0x69C8u, 0xFFFFFFFFu);
    put8(rt, high_fields - 0x69B8u, 0u);
    give(ctx, 0xFFFFFFFFu);
    const u32 block = call(rt, ctx, 0x08B2F17Cu, {0x4C00u, 0u});
    put(rt, high_fields - 0x69B4u, block);
    call(rt, ctx, guest::memset, {self + 0x1Cu, 0u, 0x80u});
    call(rt, ctx, guest::memset, {self + 0xB0u, 0u, 0x848u});
    call(rt, ctx, guest::memset, {self + 0x928u, 0u, 0x980u});
    call(rt, ctx, guest::memset, {self + 0x12B8u, 0u, 0x8300u});
    call(rt, ctx, guest::memset, {self + 0x95B8u, 0u, 0x80u});
    put(rt, 0x08D69160u, self);
}

// Resets the fields and tables of the object in a0, then calls 0x08B2F44C on it. Returns 0.
void func_08B2F468(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    put8(rt, self + 6u, 1u);
    put(rt, self + 0x12A8u, 0xFFFFFFFFu);
    put(rt, self + 0xCu, 0xFFFFFFFFu);
    put(rt, self + 0xA0u, 0u);
    put(rt, self + 0xA4u, 0u);
    put(rt, self + 0xA8u, 0u);
    put(rt, self + 0xACu, 0u);
    put(rt, self + 0x12B0u, 0u);
    put(rt, self + 0x12B4u, 0u);
    put8(rt, self + 5u, 0u);
    put8(rt, self + 7u, 0u);
    put8(rt, self + 8u, 0u);
    put(rt, self + 0x10u, 0u);
    put(rt, self + 0x8F8u, 0u);
    call(rt, ctx, guest::memset, {self + 0x1Cu, 0u, 0x80u});
    call(rt, ctx, guest::memset, {self + 0xB0u, 0u, 0x848u});
    call(rt, ctx, guest::memset, {self + 0x928u, 0u, 0x980u});
    call(rt, ctx, guest::memset, {self + 0x12B8u, 0u, 0x8300u});
    call(rt, ctx, guest::memset, {self + 0x95B8u, 0u, 0x80u});
    call(rt, ctx, 0x08B2F44Cu, {self});
    const u32 high_fields = self + 0x10000u;
    put8(rt, high_fields - 0x69B8u, 0u);
    put(rt, high_fields - 0x69C0u, 0u);
    put(rt, high_fields - 0x69BCu, 0u);
    give(ctx, 0u);
}

// Sets the entry count (a1) of the object in a0: 1 to 5 clears the table at +0xB0 and stores it. Returns 0 for 6 or more, else 1.
void func_08B2F550(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 count = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    if (signed_of(count) <= 0) {
        give(ctx, 1u);
        return;
    }
    if (signed_of(count) >= 6) {
        give(ctx, 0u);
        return;
    }
    call(rt, ctx, guest::memset, {self + 0xB0u, 0u, 0x848u});
    put(rt, self + 0x8F8u, count);
    give(ctx, 1u);
}

// Destructor of the object in a0: clears the global at 0x08D69160, releases the block at +0x964C under the heap lock and
// ends in 0x08B28DC4 on the member at +0x8FC.
void func_08B2FEB4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CDA720u);
        put(rt, 0x08D69160u, 0u);
        const u32 heap = call(rt, ctx, 0x08B35214u, {self});
        call(rt, ctx, guest::heap_lock, {heap});
        call(rt, ctx, 0x08B2F1B4u, {self + 0x964Cu});
        call(rt, ctx, 0x08B35238u, {0u});
        call(rt, ctx, guest::heap_unlock, {heap});
    }
    tail_call(ctx, 0x08B28DC4u, {self + 0x8FCu});
}

// Passes the value at +0 of the object to 0x08C7A938 when it is positive, then clears it.
void func_08B31918(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 count = word(rt, object);
    give(ctx, count);
    if (signed_of(count) > 0) {
        call(rt, ctx, 0x08C7A938u, {count});
        put(rt, object, 0u);
    }
}

// When the virtuals +0x64 and +0x10 of the object (a0) both agree, fetches 16 bytes with 0x08C7AF20(8) and copies them to a1
// if the size in a2 is at least 16. Returns 1 when copied, else 0.
void func_08B31B3C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 destination = argument(ctx, 1);
    const u32 size = argument(ctx, 2);
    GuestFrame frame(ctx, 0x90u);
    if (call_virtual(rt, ctx, object, 0x64u, {object, destination, size}) == 0u ||
        call_virtual(rt, ctx, object, 0x10u, {object}) == 0u ||
        signed_of(call(rt, ctx, 0x08C7AF20u, {8u, frame.at(0u)})) < 0 || size < 16u) {
        give(ctx, 0u);
        return;
    }
    for (u32 offset = 0u; offset < 16u; offset += 4u) {
        put_unaligned(rt, destination + offset, word(rt, frame.at(offset)));
    }
    give(ctx, 1u);
}

// When the virtuals +0x64 and +0x10 of the object (a0) both agree, selector a1 (1 or 2) fetches block 0xB or 0xC with
// 0x08C7AF20 and copies its 16 bytes to a2. Returns 1 when copied, else 0.
void func_08B31E80(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 selector = argument(ctx, 1);
    const u32 destination = argument(ctx, 2);
    GuestFrame frame(ctx, 0x90u);
    if (call_virtual(rt, ctx, object, 0x64u, {object, selector, destination}) == 0u ||
        call_virtual(rt, ctx, object, 0x10u, {object, argument(ctx, 1), 0u}) == 0u ||
        (selector != 1u && selector != 2u)) {
        give(ctx, 0u);
        return;
    }
    const u32 block = selector == 1u ? 0xBu : 0xCu;
    if (signed_of(call(rt, ctx, 0x08C7AF20u, {block, frame.at(0u)})) < 0) {
        give(ctx, 0u);
        return;
    }
    for (u32 offset = 0u; offset < 16u; offset += 4u) {
        put_unaligned(rt, destination + offset, word(rt, frame.at(offset)));
    }
    give(ctx, 1u);
}

// Runs 0x08C7ADF8 once, remembered in the byte at 0x08D6916C. Returns 1 when done (now or before), 0 when the call failed.
void func_08B321C8(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    if (u8_at(rt, 0x08D6916Cu) == 0u) {
        if (signed_of(call(rt, ctx, 0x08C7ADF8u, {0x40000u, 0x11u, 0u, 0x11u, 0u})) < 0) {
            give(ctx, 0u);
            return;
        }
        put8(rt, 0x08D6916Cu, 1u);
    }
    give(ctx, 1u);
}

// Unless the byte at 0x08D6916C is already set, runs 0x08B321C8(a0) between calls on the globals at 0x08D69124 and
// 0x08D69110. Returns 1 when set or successful, else 0.
void func_08B32228(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    give(ctx, 1u);
    if (u8_at(rt, 0x08D6916Cu) != 0u) return;
    call(rt, ctx, 0x08B2EEB8u, {0x08D69124u});
    if (call(rt, ctx, 0x08B321C8u, {value}) != 0u) {
        call(rt, ctx, 0x08B2EEB8u, {0x08D69110u});
        give(ctx, 1u);
        return;
    }
    call(rt, ctx, 0x08B2EE2Cu, {0x08D69124u});
    give(ctx, 0u);
}

} // namespace st_08B2F1B4
} // namespace gt::game

GT_DECOMP(0x08B2F1B4u, gt::game::st_08B2F1B4::func_08B2F1B4, gt::ReturnKind::Word);
GT_DECOMP(0x08B2F31Cu, gt::game::st_08B2F1B4::func_08B2F31C, gt::ReturnKind::Word);
GT_DECOMP(0x08B2F468u, gt::game::st_08B2F1B4::func_08B2F468, gt::ReturnKind::Word);
GT_DECOMP(0x08B2F550u, gt::game::st_08B2F1B4::func_08B2F550, gt::ReturnKind::Word);
GT_DECOMP(0x08B2FEB4u, gt::game::st_08B2F1B4::func_08B2FEB4, gt::ReturnKind::Word);
GT_DECOMP(0x08B31918u, gt::game::st_08B2F1B4::func_08B31918, gt::ReturnKind::Word);
GT_DECOMP(0x08B31B3Cu, gt::game::st_08B2F1B4::func_08B31B3C, gt::ReturnKind::Word);
GT_DECOMP(0x08B31E80u, gt::game::st_08B2F1B4::func_08B31E80, gt::ReturnKind::Word);
GT_DECOMP(0x08B321C8u, gt::game::st_08B2F1B4::func_08B321C8, gt::ReturnKind::Word);
GT_DECOMP(0x08B32228u, gt::game::st_08B2F1B4::func_08B32228, gt::ReturnKind::Word);
