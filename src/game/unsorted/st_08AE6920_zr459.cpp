// Structured rewrites of functions from 08AE6920 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AE6920_zr459 {

using namespace gt::game::structured;

// Stores the 16-bit value (a2) at index a1 of the halfword table a0: directly for a1 in [0xD, 0x25); for a1 in [2, 0xD)
// only when bit a1 of the halfword at a0+2 is clear or the value changes, then setting that bit at a0 and a0+2.
void func_08AE6920(Runtime &rt, AllegrexContext &ctx) {
    const u32 table = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    const u32 value = argument(ctx, 2);
    const u32 slot = table + index * 2u;
    give(ctx, slot);
    if (index - 0xDu < 0x18u) {
        put16(rt, slot, value);
        return;
    }
    if (index - 2u >= 0xBu) return;
    const u32 bit = 1u << (index & 31u);
    if ((s16_at(rt, table + 2u) >> (index & 31u)) & 1) {
        if (s16_at(rt, slot) == signed_of(value)) return;
    }
    put16(rt, slot, value);
    const u32 flags = static_cast<u32>(s16_at(rt, table));
    const u32 changed = static_cast<u32>(s16_at(rt, table + 2u)) | bit;
    put16(rt, table + 2u, changed);
    put16(rt, table, flags | bit);
    give(ctx, changed);
}

// Releases the node 0x08AE655C(a0, 0) (nothing when null): announces it to 0x08AE85E8(a0, 0x08CDFDB8), runs
// 0x08AE6E4C on +0x28, clears its +0xC and moves it into the circular list whose sentinel is 0x08D4098C.
void func_08AE6B34(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 node = call(rt, ctx, 0x08AE655Cu, {object, 0u});
    if (node == 0u) return;
    call(rt, ctx, 0x08AE85E8u, {object, 0x08CDFDB8u});
    call(rt, ctx, 0x08AE6E4Cu, {node + 0x28u});
    const u32 next = word(rt, node);
    put(rt, node + 0xCu, 0u);
    constexpr u32 kSentinel = 0x08D4098Cu;
    if (next != node) {
        put(rt, next + 4u, word(rt, node + 4u));
        const u32 previous = word(rt, node + 4u);
        put(rt, node + 4u, node);
        put(rt, previous, next);
        put(rt, node, node);
    }
    const u32 last = word(rt, kSentinel);
    put(rt, node + 4u, kSentinel);
    put(rt, last + 4u, node);
    const u32 head = word(rt, node + 4u);
    put(rt, node, last);
    put(rt, head, node);
    give(ctx, head);
}

// Stores a2 at +0x14 and a1 at +0x10 of record a0 (56 bytes each) in the array at *(0x08D40A3C).
void func_08AE9E94(Runtime &rt, AllegrexContext &ctx) {
    const u32 index = argument(ctx, 0);
    const u32 offset = (index * 8u - index) * 8u;
    const u32 record = word(rt, 0x08D40A3Cu) + offset;
    put(rt, record + 0x14u, argument(ctx, 2));
    put(rt, record + 0x10u, argument(ctx, 1));
    give(ctx, offset);
}

// Copies the text a0 into a1 (limit a2), skipping leading characters accepted by the set t0 and stopping at one accepted
// by t1 or a3, then trims trailing characters of set t0 from the copy. Returns the source past the next run of set t0.
void func_08AEAB24(Runtime &rt, AllegrexContext &ctx) {
    u32 source = argument(ctx, 0);
    const u32 dest = argument(ctx, 1);
    const u32 limit = argument(ctx, 2);
    const u32 end_set = argument(ctx, 3);
    const u32 skip_set = argument(ctx, 4);
    const u32 abort_set = argument(ctx, 5);
    GuestFrame frame(ctx, 0x30u);
    const auto in_set = [&](u32 set, s32 character) {
        return call(rt, ctx, 0x08B7BA50u, {set, static_cast<u32>(character)}) != 0u;
    };
    s32 c = s8_at(rt, source);
    while (c != 0 && in_set(skip_set, c)) {
        ++source;
        c = s8_at(rt, source);
    }
    u32 out = dest;
    s32 written = 0;
    if (c != 0) {
        const s32 room = signed_of(limit - 1u);
        do {
            if (in_set(abort_set, c)) {
                source = 0x08C91D1Cu;
                break;
            }
            if (in_set(end_set, s8_at(rt, source))) {
                source += 1u;
                break;
            }
            bool copy = false;
            if (out != 0u) {
                copy = written < room;
                ++written;
            }
            if (copy) {
                const u32 lead = u8_at(rt, source);
                if (static_cast<s8>(lead) < 0) {
                    put8(rt, out, lead);
                    ++out;
                    ++source;
                }
                put8(rt, out, u8_at(rt, source));
                ++out;
                ++source;
            } else {
                source += s8_at(rt, source) < 0 ? 2u : 1u;
            }
            c = s8_at(rt, source);
        } while (c != 0);
    }
    if (dest != 0u) {
        put8(rt, out, 0u);
        u32 keep = dest;
        if (s8_at(rt, dest) != 0) {
            u32 cursor = dest;
            do {
                const bool trimmed = in_set(skip_set, s8_at(rt, cursor));
                const u32 next = cursor + (s8_at(rt, cursor) < 0 ? 2u : 1u);
                if (!trimmed) keep = cursor;
                cursor = next;
            } while (s8_at(rt, cursor) != 0);
        }
        put8(rt, keep + 1u, 0u);
    }
    for (;;) {
        c = s8_at(rt, source);
        if (c == 0 || !in_set(skip_set, c)) break;
        ++source;
    }
    give(ctx, source);
}

// Shuts down the subsystem if it is running: deletes the handle, runs 0x08B84698 and frees the pending record block.
// No arguments; state lives at 0x08D41AD0.
void func_08AEC1A4(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 kState = 0x08D41AD0u;
    GuestFrame frame(ctx, 0x10u);
    if (word(rt, kState + 0x494u) == 0u) {
        give(ctx, 0x08D40000u);  // the high half of the state address
        return;
    }
    const u32 handle = word(rt, kState + 0x49Cu);
    give(ctx, handle);
    if (signed_of(handle) >= 0) {
        call(rt, ctx, 0x08C7A9E0u, {handle});
        put(rt, kState + 0x49Cu, 0xFFFFFFFFu);
    }
    call(rt, ctx, 0x08B84698u);
    const u32 pending = word(rt, kState + 0x4B0u);
    if (pending == 0u) return;
    call(rt, ctx, 0x08AD85C8u, {pending});
    put(rt, kState + 0x4B0u, 0u);
}

// (self, event, scope): event 0 lets the node at scope+0x48 produce a handle into self+0x1C and clears bits of self[4]
// (mask 0xED); events 1..6 act on that handle, when it is not negative, through the jump table at 0x08C92574.
void func_08AEF714(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 event = argument(ctx, 1);
    const u32 scope = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    if (event == 0u) {
        const u32 node = word(rt, scope + 0x48u);
        const u32 kind = word(rt, node);
        if (kind == 1u || kind == 2u) {
            const u32 amount = word(rt, node + (kind == 2u ? 4u : 8u));
            const u32 base = word(rt, scope + 0x2Cu);
            const u32 high = s32_at(rt, scope + 0x38u) < 0 ? 0xFFFFFFFFu : word(rt, scope + 0x40u);
            const u32 sum = amount + base;
            give(ctx, amount);
            u32 handle;
            if (kind == 2u) {
                handle = call(rt, ctx, 0x08AED9D0u,
                              {word(rt, scope), word(rt, scope + 0x24u), word(rt, scope + 0x20u), word(rt, node + 8u),
                               sum, word(rt, scope + 0x28u), high, word(rt, scope + 0x4Cu)});
            } else {
                handle = call(rt, ctx, 0x08AED98Cu,
                              {word(rt, scope), word(rt, scope + 0x24u), word(rt, scope + 0x20u), sum,
                               word(rt, scope + 0x28u), high});
            }
            put(rt, self + 0x1Cu, handle);
            if (signed_of(handle) < 0) return;
        }
        const u32 flags = u8_at(rt, self + 4u) & 0xEDu;
        put8(rt, self + 4u, flags);
        give(ctx, flags);
        return;
    }
    const u32 handle = word(rt, self + 0x1Cu);
    give(ctx, event < 7u ? 1u : 0u);
    if (signed_of(handle) < 0 || event >= 7u) return;
    give(ctx, 0x08C92574u + event * 4u);
    switch (event) {
    case 1u:
        return;
    case 2u:
    case 3u:
        call(rt, ctx, 0x08AEDAC4u, {word(rt, self + 0x1Cu), event, handle});
        put(rt, self + 0x1Cu, 0xFFFFFFFFu);
        give(ctx, 0xFFFFFFFFu);
        return;
    case 4u:
        call(rt, ctx, 0x08AEF1D0u, {self, scope, handle});
        return;
    case 5u:
        put16(rt, 0x08D41AD0u + 0x424u + handle * 2u, scope);
        give(ctx, 0x08D41AD0u);
        call(rt, ctx, 0x08AEDBF8u, {word(rt, self + 0x1Cu), scope, handle});
        return;
    default:
        call(rt, ctx, 0x08AEDC44u, {word(rt, self + 0x1Cu), scope, handle});
        return;
    }
}

} // namespace st_08AE6920_zr459
} // namespace gt::game

GT_DECOMP(0x08AE6920u, gt::game::st_08AE6920_zr459::func_08AE6920, gt::ReturnKind::Word);
GT_DECOMP(0x08AE6B34u, gt::game::st_08AE6920_zr459::func_08AE6B34, gt::ReturnKind::Word);
GT_DECOMP(0x08AE9E94u, gt::game::st_08AE6920_zr459::func_08AE9E94, gt::ReturnKind::Word);
GT_DECOMP(0x08AEAB24u, gt::game::st_08AE6920_zr459::func_08AEAB24, gt::ReturnKind::Word);
GT_DECOMP(0x08AEC1A4u, gt::game::st_08AE6920_zr459::func_08AEC1A4, gt::ReturnKind::Word);
GT_DECOMP(0x08AEF714u, gt::game::st_08AE6920_zr459::func_08AEF714, gt::ReturnKind::Word);
