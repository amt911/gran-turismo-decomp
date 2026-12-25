// Structured rewrites of functions from 08B50DD4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B50DD4 {

using namespace gt::game::structured;

// phase (a0), priority (a1): with priority 0xFFFF, tail-calls 0x08B5BB0C (phase 1) or 0x08B5B714 (phase 0) with 0x08D695B0.
// Otherwise returns 0xFFFF.
void func_08B5209C(Runtime &rt, AllegrexContext &ctx) {
    const u32 phase = argument(ctx, 0);
    const u32 priority = argument(ctx, 1);
    give(ctx, 0xFFFFu);
    if (priority != 0xFFFFu) return;
    if (phase == 1u) {
        tail_call(ctx, 0x08B5BB0Cu, {0x08D695B0u});
    } else if (phase == 0u) {
        tail_call(ctx, 0x08B5B714u, {0x08D695B0u});
    }
}

// Records 0x08C7A888's answer at 0x08D6E12C and handles slot a2 of the list at owner (a0) + 0xC: an empty slot calls
// 0x08B6085C(a1 + 4, 1) and stores a1, a filled slot with a non-null a1 calls the vtable slot +4 of a1; then
// 0x08C7A8A8(stored answer).
void func_08B5C2F8(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0), handle = argument(ctx, 1);
    const u32 index = argument(ctx, 2) * 4u;
    GuestFrame frame(ctx, 0x20u);
    const Saved callers(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {31u, 0x10u}});
    put(rt, 0x08D6E12Cu, call(rt, ctx, 0x08C7A888u));
    const u32 slot = word(rt, owner + 0xCu) + index;
    if (word(rt, slot) == 0u) {
        call(rt, ctx, 0x08B6085Cu, {handle + 4u, 1u});
        const u32 target = word(rt, owner + 0xCu) + index;
        put(rt, target, handle);
        give(ctx, target);
    } else if (handle != 0u) {
        call_virtual(rt, ctx, handle, 4u, {handle});
    }
    call(rt, ctx, 0x08C7A8A8u, {word(rt, 0x08D6E12Cu)});
}

// Inserts element a2 into the container a0 at the slot index 0x08B5C2B0(a1) gives: grows the two arrays when the index is
// past count, retains element, releases the old slot entry, stores element and releases and clears the second array.
void func_08B5D3DC(Runtime &rt, AllegrexContext &ctx) {
    const u32 container = argument(ctx, 0), temporary = argument(ctx, 1), element = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    const Saved callers(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {20u, 0x10u}, {21u, 0x14u}, {22u, 0x18u}, {31u, 0x1Cu}});
    if (element == 0u) return;
    const u32 index = call(rt, ctx, 0x08B5C2B0u, {temporary});
    if (word(rt, container + 8u) - 1u < index) {
        const u32 new_count = index + 4u;
        const u32 old_first = word(rt, container + 4u);
        const u32 first = call(rt, ctx, 0x08B6461Cu, {new_count * 4u});
        u32 old_count = word(rt, container + 8u);
        if (old_count != 0u) {
            const u32 source = word(rt, container + 4u);
            for (u32 i = 0u; i < old_count; ++i) put(rt, first + i * 4u, word(rt, source + i * 4u));
        }
        for (u32 i = old_count; i < new_count; ++i) put(rt, first + i * 4u, 0u);
        const u32 old_second = word(rt, container + 0xCu);
        const u32 second = call(rt, ctx, 0x08B6461Cu, {new_count * 4u});
        old_count = word(rt, container + 8u);
        if (old_count != 0u) {
            const u32 source = word(rt, container + 0xCu);
            for (u32 i = 0u; i < old_count; ++i) put(rt, second + i * 4u, word(rt, source + i * 4u));
        }
        for (u32 i = old_count; i < new_count; ++i) put(rt, second + i * 4u, 0u);
        put(rt, container + 8u, new_count);
        put(rt, container + 4u, first);
        put(rt, container + 0xCu, second);
        if (old_first != 0u) call(rt, ctx, 0x08B61FC0u, {old_first});
        if (old_second != 0u) call(rt, ctx, 0x08B61FC0u, {old_second});
    }
    call(rt, ctx, 0x08B6085Cu, {element + 4u, 1u});
    const u32 slot = word(rt, container + 4u) + index * 4u;
    const u32 previous = word(rt, slot);
    give(ctx, index * 4u);
    if (previous != 0u && call(rt, ctx, 0x08B60804u, {previous + 4u, 0xFFFFFFFFu}) == 1u) {
        call_virtual(rt, ctx, previous, 4u, {previous});
    }
    u32 count = word(rt, container + 8u);
    put(rt, slot, element);
    if (count == 0u) return;
    u32 items = word(rt, container + 0xCu);
    u32 position = 0u;
    do {
        const u32 item = word(rt, items + position * 4u);
        if (item == 0u) continue;
        give(ctx, items + position * 4u);
        if (call(rt, ctx, 0x08B60804u, {item + 4u, 0xFFFFFFFFu}) == 1u) {
            call_virtual(rt, ctx, item, 4u, {item});
        }
        items = word(rt, container + 0xCu);
        count = word(rt, container + 8u);
        put(rt, items + position * 4u, 0u);
    } while (++position < count);
    give(ctx, 0u);
}

// Unless bit 2 of the control word (a2) is set: sets up the per-thread search state, calls 0x08B7DC58(object, frame) and
// either marks the control word (same object, or the probe's node is 0x22) or writes the float result to destination (a1).
void func_08B61BD8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 destination = argument(ctx, 1);
    const u32 control = argument(ctx, 2);
    GuestFrame frame(ctx, 0x40u);
    const u32 done = word(rt, control) & 0x4u;
    give(ctx, done);
    if (done != 0u) return;
    const u32 handle = call(rt, ctx, 0x08B79794u, {0u, 0u});
    const u32 list = call(rt, ctx, 0x08B7BBF4u, {handle});
    call(rt, ctx, 0x08B79794u, {0u, 0x08CB5B14u});
    const u32 probe = call(rt, ctx, 0x08B77D40u);
    put(rt, probe, 0u);
    const float previous = call_float(rt, ctx, 0x08B7DC58u, {object, frame.at(0u)});
    const u32 stored = word(rt, frame.at(0u));
    give(ctx, stored);
    bool mark = object == stored;
    if (!mark) {
        const u32 node = call(rt, ctx, 0x08B77D40u);
        mark = word(rt, node) == 0x22u;
        give(ctx, 0x22u);
    }
    if (mark) {
        const u32 flags = word(rt, control) | 0x4u;
        put(rt, control, flags);
        give(ctx, flags);
    } else {
        put_float(rt, destination, previous);
    }
    call(rt, ctx, 0x08B79794u, {0u, list});
    call(rt, ctx, 0x08B35254u, {list});
}

} // namespace st_08B50DD4
} // namespace gt::game

GT_DECOMP(0x08B5209Cu, gt::game::st_08B50DD4::func_08B5209C, gt::ReturnKind::Word);
GT_DECOMP(0x08B5C2F8u, gt::game::st_08B50DD4::func_08B5C2F8, gt::ReturnKind::Word);
GT_DECOMP(0x08B5D3DCu, gt::game::st_08B50DD4::func_08B5D3DC, gt::ReturnKind::Word);
GT_DECOMP(0x08B61BD8u, gt::game::st_08B50DD4::func_08B61BD8, gt::ReturnKind::Word);
