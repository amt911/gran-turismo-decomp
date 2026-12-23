// Structured rewrites of functions from 08B2EA38 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B2EA38 {

using namespace gt::game::structured;

// Phase/priority dispatch on the table at 0x08D690C4: with priority 0xFFFF, phase 1 goes to 0x08B28D34 and phase 0 to
// 0x08B28BE0. Returns 0xFFFF.
void func_08B2EA38(Runtime &rt, AllegrexContext &ctx) {
    const u32 phase = argument(ctx, 0);
    const u32 priority = argument(ctx, 1);
    give(ctx, 0xFFFFu);
    if (phase == 1u) {
        if (priority == 0xFFFFu) tail_call(ctx, 0x08B28D34u, {0x08D690C4u});
    } else if (phase == 0u && priority == 0xFFFFu) {
        tail_call(ctx, 0x08B28BE0u, {0x08D690C4u});
    }
}

// Phase/priority dispatch on the table at 0x08D69138: with priority 0xFFFF, phase 1 goes to 0x08B1C548 and phase 0 to
// 0x08B1C7A8. Returns 0xFFFF.
void func_08B2F120(Runtime &rt, AllegrexContext &ctx) {
    const u32 phase = argument(ctx, 0);
    const u32 priority = argument(ctx, 1);
    give(ctx, 0xFFFFu);
    if (phase == 1u) {
        if (priority == 0xFFFFu) tail_call(ctx, 0x08B1C548u, {0x08D69138u});
    } else if (phase == 0u && priority == 0xFFFFu) {
        tail_call(ctx, 0x08B1C7A8u, {0x08D69138u});
    }
}

// When a2 >= 4 and the table at a1 holds 1..16 records, copies them into self+0x928 (stride 0x98) under the lock at
// self+0x8FC, taking self+0x12A8 from a record matching self+0xA0/+0xA4; goes to 0x08B2F690 if it stops being -1.
void func_08B2FAD0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 table = argument(ctx, 1);
    if (signed_of(argument(ctx, 2)) < 4) return;
    bool selected = false;
    {
        GuestFrame frame(ctx, 0x20u);
        const s32 count = s32_at(rt, table);
        if (static_cast<u32>(count) - 1u >= 0x10u) {
            give(ctx, 0u);
            return;
        }
        const u32 lock = self + 0x8FCu;
        const u32 previous = word(rt, self + 0x12A8u);
        call(rt, ctx, guest::heap_lock, {lock});
        call(rt, ctx, guest::memset, {self + 0x928u, 0u, 0x980u});
        u32 record = table + 4u;
        u32 slot = self;
        for (s32 i = 0; i < count; ++i) {
            const u32 first = word(rt, record);
            const u32 second = word(rt, record + 4u);
            const u32 third = word(rt, record + 8u);
            put(rt, slot + 0x928u, first);
            put(rt, slot + 0x92Cu, second);
            put(rt, slot + 0x930u, third);
            if (word(rt, record) == word(rt, self + 0xA0u) && word(rt, record + 4u) == word(rt, self + 0xA4u)) {
                put(rt, self + 0x12A8u, word(rt, record + 8u));
            }
            slot += 0x98u;
            record += 0x10u;
        }
        call(rt, ctx, guest::heap_unlock, {lock});
        give(ctx, 0xFFFFFFFFu);
        if (previous == 0xFFFFFFFFu) {
            const u32 current = word(rt, self + 0x12A8u);
            give(ctx, current);
            selected = signed_of(current) >= 0;
        }
    }
    if (selected) tail_call(ctx, 0x08B2F690u, {self});
}

// When the byte at self+5 is set: clears self+6, multiplies the 64-bit result of 0x08B2E05C() by 1000000, stores it at
// self+0x9638 and on the stack, and calls 0x08B308FC(self, stack, 8, 5, 1, 1).
void func_08B30F84(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 enabled = u8_at(rt, self + 5u);
    give(ctx, enabled);
    if (enabled == 0u) return;
    put8(rt, self + 6u, 0u);
    const u64 time = call_wide(rt, ctx, 0x08B2E05Cu, {self});
    const u64 scaled = call_wide(rt, ctx, 0x08B6F518u,
                                 {static_cast<u32>(time), static_cast<u32>(time >> 32), 1000000u, 0u});
    const u32 low = static_cast<u32>(scaled), high = static_cast<u32>(scaled >> 32);
    put(rt, self + 0x9638u, low);
    put(rt, self + 0x963Cu, high);
    put(rt, frame.at(0u), low);
    put(rt, frame.at(4u), high);
    call(rt, ctx, 0x08B308FCu, {self, frame.at(0u), 8u, 5u, 1u, 1u});
}

// Copies the 6-byte key at a1 to the stack and, for each of the self+0x8F8 entries from 0x08B2F948(self, index) whose
// +4 is set and whose words at +8/+0xC equal the key, calls 0x08B31000(self, entry word 0, 0, 0).
void func_08B31150(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const u32 packed = unaligned_word(rt, source);
    const u32 byte5 = u8_at(rt, source + 5u);
    const u32 byte4 = u8_at(rt, source + 4u);
    s32 count = s32_at(rt, self + 0x8F8u);
    put(rt, frame.at(4u), 0u);
    put(rt, frame.at(0u), packed);
    put8(rt, frame.at(4u), byte4);
    put8(rt, frame.at(5u), byte5);
    give(ctx, packed);
    if (count <= 0) return;
    s32 index = 0;
    do {
        const u32 entry = call(rt, ctx, 0x08B2F948u, {self, static_cast<u32>(index)});
        const u32 link = word(rt, entry + 4u);
        ++index;
        if (link != 0u && word(rt, entry + 8u) == word(rt, frame.at(0u))) {
            const u32 key_high = word(rt, frame.at(4u));
            if (word(rt, entry + 0xCu) == key_high) {
                give(ctx, key_high);
                call(rt, ctx, 0x08B31000u, {self, word(rt, entry), 0u, 0u});
                count = s32_at(rt, self + 0x8F8u);
            }
        }
        give(ctx, index < count ? 1u : 0u);
    } while (index < count);
}

// Constructor: calls 0x08B22C74(self, a1, 0x08C93B34), then sets the vtable 0x08CDA820 at self and returns it in v0.
void func_08B32A98(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08B22C74u, {self, argument(ctx, 1), 0x08C93B34u});
    put(rt, self, 0x08CDA820u);
    give(ctx, 0x08CDA820u);
}

} // namespace st_08B2EA38
} // namespace gt::game

GT_DECOMP(0x08B2EA38u, gt::game::st_08B2EA38::func_08B2EA38, gt::ReturnKind::Word);
GT_DECOMP(0x08B2F120u, gt::game::st_08B2EA38::func_08B2F120, gt::ReturnKind::Word);
GT_DECOMP(0x08B2FAD0u, gt::game::st_08B2EA38::func_08B2FAD0, gt::ReturnKind::Word);
GT_DECOMP(0x08B30F84u, gt::game::st_08B2EA38::func_08B30F84, gt::ReturnKind::Word);
GT_DECOMP(0x08B31150u, gt::game::st_08B2EA38::func_08B31150, gt::ReturnKind::Word);
GT_DECOMP(0x08B32A98u, gt::game::st_08B2EA38::func_08B32A98, gt::ReturnKind::Word);
