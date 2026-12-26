// Structured rewrites of functions from 08AE6920 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Stores the 16-bit value (a2) at index a1 of the halfword table a0: directly for a1 in [0xD, 0x25); for a1 in [2, 0xD)
// only when bit a1 of the halfword at a0+2 is clear or the value changes, then setting that bit at a0 and a0+2.
GT_FUNCTION(0x08AE6920u, func_08AE6920, Void, (Game &game, u32 table, u32 index, u32 value)) {
    const u32 slot = table + index * 2u;
    if (index - 0xDu < 0x18u) {
        put16(game, slot, value);
        return;
    }
    if (index - 2u >= 0xBu) return;
    const u32 bit = 1u << (index & 31u);
    if ((s16_at(game, table + 2u) >> (index & 31u)) & 1) {
        if (s16_at(game, slot) == signed_of(value)) return;
    }
    put16(game, slot, value);
    const u32 flags = static_cast<u32>(s16_at(game, table));
    const u32 changed = static_cast<u32>(s16_at(game, table + 2u)) | bit;
    put16(game, table + 2u, changed);
    put16(game, table, flags | bit);
}

// Releases the node 0x08AE655C(a0, 0) (nothing when null): announces it to 0x08AE85E8(a0, 0x08CDFDB8), runs
// 0x08AE6E4C on +0x28, clears its +0xC and moves it into the circular list whose sentinel is 0x08D4098C.
GT_FUNCTION(0x08AE6B34u, func_08AE6B34, Void, (Game &game, u32 object)) {
    Frame frame(game, 0x10u);
    const u32 node = func_08AE655C(game, object, 0u);
    if (node == 0u) return;
    func_08AE85E8(game, object, 0x08CDFDB8u);
    func_08AE6E4C(game, node + 0x28u);
    const u32 next = word(game, node);
    put(game, node + 0xCu, 0u);
    constexpr u32 kSentinel = 0x08D4098Cu;
    if (next != node) {
        put(game, next + 4u, word(game, node + 4u));
        const u32 previous = word(game, node + 4u);
        put(game, node + 4u, node);
        put(game, previous, next);
        put(game, node, node);
    }
    const u32 last = word(game, kSentinel);
    put(game, node + 4u, kSentinel);
    put(game, last + 4u, node);
    const u32 head = word(game, node + 4u);
    put(game, node, last);
    put(game, head, node);
}

// Stores a2 at +0x14 and a1 at +0x10 of record a0 (56 bytes each) in the array at *(0x08D40A3C).
GT_FUNCTION(0x08AE9E94u, func_08AE9E94, Void, (Game &game, u32 index, u32 a1, u32 a2)) {
    const u32 offset = (index * 8u - index) * 8u;
    const u32 record = word(game, 0x08D40A3Cu) + offset;
    put(game, record + 0x14u, a2);
    put(game, record + 0x10u, a1);
}

// Shuts down the subsystem if it is running: deletes the handle, runs 0x08B84698 and frees the pending record block.
// No arguments; state lives at 0x08D41AD0.
GT_FUNCTION(0x08AEC1A4u, func_08AEC1A4, Void, (Game &game)) {
    constexpr u32 kState = 0x08D41AD0u;
    Frame frame(game, 0x10u);
    if (word(game, kState + 0x494u) == 0u) {
          // the high half of the state address
        return;
    }
    const u32 handle = word(game, kState + 0x49Cu);
    if (signed_of(handle) >= 0) {
        call_address(game, 0x08C7A9E0u, {handle});
        put(game, kState + 0x49Cu, 0xFFFFFFFFu);
    }
    func_08B84698(game);
    const u32 pending = word(game, kState + 0x4B0u);
    if (pending == 0u) return;
    func_08AD85C8(game, pending);
    put(game, kState + 0x4B0u, 0u);
}

// (self, event, scope): event 0 lets the node at scope+0x48 produce a handle into self+0x1C and clears bits of self[4]
// (mask 0xED); events 1..6 act on that handle, when it is not negative, through the jump table at 0x08C92574.
GT_FUNCTION(0x08AEF714u, func_08AEF714, Void, (Game &game, u32 self, u32 event, u32 scope)) {
    Frame frame(game, 0x10u);
    if (event == 0u) {
        const u32 node = word(game, scope + 0x48u);
        const u32 kind = word(game, node);
        if (kind == 1u || kind == 2u) {
            const u32 amount = word(game, node + (kind == 2u ? 4u : 8u));
            const u32 base = word(game, scope + 0x2Cu);
            const u32 high = s32_at(game, scope + 0x38u) < 0 ? 0xFFFFFFFFu : word(game, scope + 0x40u);
            const u32 sum = amount + base;
            u32 handle;
            if (kind == 2u) {
                handle = func_08AED9D0(game, word(game, scope), word(game, scope + 0x24u), word(game, scope + 0x20u), word(game, node + 8u), sum, word(game, scope + 0x28u), high, word(game, scope + 0x4Cu));
            } else {
                handle = func_08AED98C(game, word(game, scope), word(game, scope + 0x24u), word(game, scope + 0x20u), sum, word(game, scope + 0x28u), high);
            }
            put(game, self + 0x1Cu, handle);
            if (signed_of(handle) < 0) return;
        }
        const u32 flags = u8_at(game, self + 4u) & 0xEDu;
        put8(game, self + 4u, flags);
        return;
    }
    const u32 handle = word(game, self + 0x1Cu);
    if (signed_of(handle) < 0 || event >= 7u) return;
    switch (event) {
    case 1u:
        return;
    case 2u:
    case 3u:
        func_08AEDAC4(game, word(game, self + 0x1Cu));
        put(game, self + 0x1Cu, 0xFFFFFFFFu);
        return;
    case 4u:
        func_08AEF1D0(game, self, scope);
        return;
    case 5u:
        put16(game, 0x08D41AD0u + 0x424u + handle * 2u, scope);
        func_08AEDBF8(game, word(game, self + 0x1Cu), scope);
        return;
    default:
        func_08AEDC44(game, word(game, self + 0x1Cu), scope);
        return;
    }
}

} // namespace gt::game
