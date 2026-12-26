// Structured rewrites of functions from 08B50DD4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// phase (a0), priority (a1): with priority 0xFFFF, tail-calls 0x08B5BB0C (phase 1) or 0x08B5B714 (phase 0) with 0x08D695B0.
// Otherwise returns 0xFFFF.
GT_FUNCTION(0x08B5209Cu, func_08B5209C, Word, (Game &game, u32 phase, u32 priority)) {
    if (priority != 0xFFFFu) return 0xFFFFu;
    if (phase == 1u) {
        return func_08B5BB0C(game);
    } else if (phase == 0u) {
        return func_08B5B714(game);
    }
    return 0xFFFFu;
}

// Records 0x08C7A888's answer at 0x08D6E12C and handles slot a2 of the list at owner (a0) + 0xC: an empty slot calls
// 0x08B6085C(a1 + 4, 1) and stores a1, a filled slot with a non-null a1 calls the vtable slot +4 of a1; then
// 0x08C7A8A8(stored answer).
GT_FUNCTION(0x08B5C2F8u, func_08B5C2F8, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    const u32 owner = a0, handle = a1;
    const u32 index = a2 * 4u;
    Frame frame(game, 0x20u);
    const Saved callers(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {31u, 0x10u}});
    put(game, 0x08D6E12Cu, call_address(game, 0x08C7A888u, {a0, a1, a2}).v0);
    const u32 slot = word(game, owner + 0xCu) + index;
    if (word(game, slot) == 0u) {
        func_08B6085C(game, handle + 4u, 1u);
        const u32 target = word(game, owner + 0xCu) + index;
        put(game, target, handle);
    } else if (handle != 0u) {
        call_virtual(game, handle, 4u, {handle});
    }
    call_address(game, 0x08C7A8A8u, {word(game, 0x08D6E12Cu)});
}

// Inserts element a2 into the container a0 at the slot index 0x08B5C2B0(a1) gives: grows the two arrays when the index is
// past count, retains element, releases the old slot entry, stores element and releases and clears the second array.
GT_FUNCTION(0x08B5D3DCu, func_08B5D3DC, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    const u32 container = a0, temporary = a1, element = a2;
    Frame frame(game, 0x20u);
    const Saved callers(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {20u, 0x10u}, {21u, 0x14u}, {22u, 0x18u}, {31u, 0x1Cu}});
    if (element == 0u) return;
    const u32 index = func_08B5C2B0(game, temporary);
    if (word(game, container + 8u) - 1u < index) {
        const u32 new_count = index + 4u;
        const u32 old_first = word(game, container + 4u);
        const u32 first = static_cast<u32>(func_08B6461C(game, new_count * 4u));
        u32 old_count = word(game, container + 8u);
        if (old_count != 0u) {
            const u32 source = word(game, container + 4u);
            for (u32 i = 0u; i < old_count; ++i) put(game, first + i * 4u, word(game, source + i * 4u));
        }
        for (u32 i = old_count; i < new_count; ++i) put(game, first + i * 4u, 0u);
        const u32 old_second = word(game, container + 0xCu);
        const u32 second = static_cast<u32>(func_08B6461C(game, new_count * 4u));
        old_count = word(game, container + 8u);
        if (old_count != 0u) {
            const u32 source = word(game, container + 0xCu);
            for (u32 i = 0u; i < old_count; ++i) put(game, second + i * 4u, word(game, source + i * 4u));
        }
        for (u32 i = old_count; i < new_count; ++i) put(game, second + i * 4u, 0u);
        put(game, container + 8u, new_count);
        put(game, container + 4u, first);
        put(game, container + 0xCu, second);
        if (old_first != 0u) func_08B61FC0(game, old_first);
        if (old_second != 0u) func_08B61FC0(game, old_second);
    }
    func_08B6085C(game, element + 4u, 1u);
    const u32 slot = word(game, container + 4u) + index * 4u;
    const u32 previous = word(game, slot);
    if (previous != 0u && func_08B60804(game, previous + 4u, 0xFFFFFFFFu) == 1u) {
        call_virtual(game, previous, 4u, {previous});
    }
    u32 count = word(game, container + 8u);
    put(game, slot, element);
    if (count == 0u) return;
    u32 items = word(game, container + 0xCu);
    u32 position = 0u;
    do {
        const u32 item = word(game, items + position * 4u);
        if (item == 0u) continue;
        if (func_08B60804(game, item + 4u, 0xFFFFFFFFu) == 1u) {
            call_virtual(game, item, 4u, {item});
        }
        items = word(game, container + 0xCu);
        count = word(game, container + 8u);
        put(game, items + position * 4u, 0u);
    } while (++position < count);
}

// Unless bit 2 of the control word (a2) is set: sets up the per-thread search state, calls 0x08B7DC58(object, frame) and
// either marks the control word (same object, or the probe's node is 0x22) or writes the float result to destination (a1).
GT_FUNCTION(0x08B61BD8u, func_08B61BD8, Void, (Game &game, u32 object, u32 destination, u32 control)) {
    Frame frame(game, 0x40u);
    const u32 done = word(game, control) & 0x4u;
    if (done != 0u) return;
    const u32 handle = func_08B79794(game, 0u, 0u);
    const u32 list = func_08B7BBF4(game, handle);
    func_08B79794(game, 0u, 0x08CB5B14u);
    const u32 probe = func_08B77D40(game);
    put(game, probe, 0u);
    const float previous = func_08B7DC58(game, object, frame.at(0u));
    const u32 stored = word(game, frame.at(0u));
    bool mark = object == stored;
    if (!mark) {
        const u32 node = func_08B77D40(game);
        mark = word(game, node) == 0x22u;
    }
    if (mark) {
        const u32 flags = word(game, control) | 0x4u;
        put(game, control, flags);
    } else {
        put_float(game, destination, previous);
    }
    func_08B79794(game, 0u, list);
    gt_libc_free(game, list);
}

} // namespace gt::game
