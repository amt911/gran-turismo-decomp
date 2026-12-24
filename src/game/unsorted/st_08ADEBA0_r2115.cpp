// Structured rewrites of functions from 08ADEBA0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08ADEBA0_r2115 {

using namespace gt::game::structured;

namespace {

// Unlinks the node from its intrusive list (node+0 prev, +4 next); a node that is its own neighbour (not linked) is left alone.
static void unlink_node_r2115(Runtime &rt, u32 node) {
    const u32 prev = word(rt, node);
    if (prev == node) return;
    const u32 next = word(rt, node + 4u);
    put(rt, prev + 4u, next);
    put(rt, next, prev);
    put(rt, node + 4u, node);
    put(rt, node, node);
}

// The list node itself when its +8 word (the block size) is not negative, or 0 (the sentinel that ends a list).
static u32 live_node_r2115(Runtime &rt, u32 node) { return s32_at(rt, node + 8u) >= 0 ? node : 0u; }

} // namespace

// Creates a pool object from (kind, id, key, owner, flags, node): resolves its node record (func_08ADC348 when none is
// given), the size index and selector, checks the duplicate limit, takes a free node from the pool family, fills it
// in, links it into 0x08D40678 and returns the node's block size; -1 when the pool has none, -2 for an invalid kind
// (func_08ADC1CC says so) and -3 over the duplicate limit.
void func_08ADEBA0(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 kPool = 0x08D40674u;
    const u32 kind = argument(ctx, 0);
    const u32 id = argument(ctx, 1);
    const u32 key = argument(ctx, 2);
    const u32 owner = argument(ctx, 3);
    u32 flags = argument(ctx, 4);
    u32 node_arg = argument(ctx, 5);
    GuestFrame frame(ctx, 0x60u);
    put(rt, frame.at(0x20u), owner);
    if ((kind - 3u) >= 2u) {
        if (call(rt, ctx, 0x08ADC1CCu, {id}) == 0u) {
            if ((word(rt, 0x08CDFB3Cu) & 1u) != 0u) {
                call(rt, ctx, 0x08AD83B8u, {word(rt, 0x08CDFB40u), 0x08C90FE4u, 0x316u, 0x08C9106Cu, id});
            }
            give(ctx, 0xFFFFFFFEu);
            return;
        }
    }
    if (node_arg == 0u) node_arg = call(rt, ctx, 0x08ADC348u, {id, kind, key, owner});
    call(rt, ctx, 0x08ADD8D8u, {id, node_arg, frame.at(0u), word(rt, frame.at(0x20u))});
    const u32 info = word(rt, frame.at(0u));
    s32 index = signed_of((flags >> 16) & 0xFFu) - 1;
    if (index < 0) {
        bool resolved = false;
        if (signed_of(id) >= 0) {
            index = signed_of(call(rt, ctx, 0x08ADCD54u, {id}));
            resolved = index >= 0;
        }
        if (!resolved && (info & 2u) != 0u) index = signed_of(word(rt, frame.at(8u)));
    }
    const u32 index_value = index >= 0 ? static_cast<u32>(index < 31 ? index : 31) : 0u;
    if ((info & 0x20u) != 0u) {
        flags = word(rt, frame.at(0x18u)) == 0u ? (flags & ~0x40u) : (flags | 0x40u);
    }
    const u32 selector = (info & 8u) != 0u ? word(rt, frame.at(0x10u)) : 0u;
    if ((info & 4u) != 0u) {
        call(rt, ctx, 0x08AEB808u);
        u32 count = 0u;
        if (signed_of(selector) >= 0x80) {
            for (u32 walk = live_node_r2115(rt, word(rt, 0x08D4067Cu)); walk != 0u;
                 walk = live_node_r2115(rt, word(rt, walk + 4u)))
                if (u8_at(rt, walk + 0x1Cu) == selector) ++count;
        } else if (signed_of(selector) > 0) {
            for (u32 walk = live_node_r2115(rt, word(rt, 0x08D4067Cu)); walk != 0u;
                 walk = live_node_r2115(rt, word(rt, walk + 4u))) {
                if (static_cast<u32>(s16_at(rt, walk + 0x12u)) == id && u8_at(rt, walk + 0x1Cu) == selector) ++count;
            }
        } else {
            for (u32 walk = live_node_r2115(rt, word(rt, 0x08D4067Cu)); walk != 0u;
                 walk = live_node_r2115(rt, word(rt, walk + 4u))) {
                if (static_cast<u32>(s16_at(rt, walk + 0x12u)) == id && word(rt, walk + 0x14u) == key &&
                    word(rt, walk + 0x18u) == owner)
                    ++count;
            }
        }
        call(rt, ctx, 0x08AEB82Cu);
        put(rt, frame.at(0x24u), 0xFFFFFFFDu);
        if (signed_of(count) >= s32_at(rt, frame.at(0xCu))) {
            if (signed_of(id) >= 0) call(rt, ctx, 0x08ADC230u, {id});
            give(ctx, word(rt, frame.at(0x24u)));
            return;
        }
    }
    call(rt, ctx, 0x08AEB808u);
    const u32 limits = kPool + 0x134u + index_value * 8u;
    const u32 low = word(rt, limits);
    const u32 high = word(rt, limits + 4u);
    u32 found = 0u;
    if (low == 0u && high == word(rt, kPool + 0x28u) - 1u) {
        found = live_node_r2115(rt, word(rt, kPool + 0x18u));
        if (found != 0u) unlink_node_r2115(rt, found);
    } else {
        for (u32 walk = live_node_r2115(rt, word(rt, kPool + 0x18u)); walk != 0u;
             walk = live_node_r2115(rt, word(rt, walk + 4u))) {
            const s32 size = signed_of(word(rt, walk + 8u));
            if (size >= signed_of(low) && signed_of(high) >= size) {
                found = walk;
                break;
            }
        }
    }
    call(rt, ctx, 0x08AEB82Cu);
    if (found == 0u) {
        if ((word(rt, 0x08CDFB3Cu) & 2u) != 0u) {
            call(rt, ctx, 0x08AD83B8u, {word(rt, 0x08CDFB44u), 0x08C90FE4u, 0x39Du, 0x08C9104Cu, id, key, owner});
        }
        put(rt, frame.at(0x24u), 0xFFFFFFFFu);
        if (signed_of(id) >= 0) call(rt, ctx, 0x08ADC230u, {id});
        give(ctx, word(rt, frame.at(0x24u)));
        return;
    }
    put(rt, found + 0x0Cu, 1u);
    put8(rt, found + 0x11u, flags);
    put(rt, found + 0x14u, key);
    put8(rt, found + 0x1Cu, selector);
    put(rt, found + 0x18u, owner);
    put8(rt, found + 0x1Du, 0xFFu);
    put16(rt, found + 0x20u, index_value);
    put16(rt, found + 0x2Cu, 0x1000u);
    put8(rt, found + 0x10u, kind);
    put16(rt, found + 0x12u, id);
    put16(rt, found + 0x24u, 0x1000u);
    put16(rt, found + 0x26u, 0x1000u);
    put(rt, found + 0x38u, 0u);
    put16(rt, found + 0x2Au, 0x1000u);
    put16(rt, found + 0x2Eu, 0x1000u);
    put(rt, found + 0x30u, 0u);
    put(rt, found + 0x34u, 0u);
    put8(rt, found + 0xE9u, 0u);
    put(rt, found + 0x94u, node_arg);
    put(rt, found + 0x90u, word(rt, 0x08CDFBB4u + kind * 4u));
    for (u32 i = 0u; i != 3u; ++i) {
        put16(rt, found + 0x3Cu + i * 0x1Au, 0u);
        put16(rt, found + 0x3Eu + i * 0x1Au, 0u);
        put8(rt, found + 0x8Au + i * 2u, 0u);
        put8(rt, found + 0x8Bu + i * 2u, 0u);
    }
    const u32 ids = signed_of(id) >= 0 ? call(rt, ctx, 0x08ADBD58u, {id}) : 0u;
    for (u32 i = 0u; i != 4u; ++i) {
        put16(rt, found + 0xA8u + i * 2u, ids != 0u ? u16_at(rt, ids + i * 2u) : 0xFFFFu);
    }
    put16(rt, found + 0x22u, 0xFFFFu);
    put(rt, found + 0x98u, 0u);
    put(rt, found + 0x9Cu, 0u);
    put(rt, found + 0xA0u, 0u);
    put(rt, found + 0xA4u, 0u);
    for (u32 at = 0xB0u; at <= 0xD0u; at += 4u) put(rt, found + at, 0u);
    call(rt, ctx, 0x08B36018u, {found + 0xD4u, 0x80u, 0x10u});
    put16(rt, found + 0xEAu, 0xFFFFu);
    put8(rt, found + 0xE4u, 0u);
    put8(rt, found + 0xE5u, 0u);
    put8(rt, found + 0xE6u, 0xFFu);
    put8(rt, found + 0xE7u, 0xFFu);
    put8(rt, found + 0xE8u, 0u);
    put(rt, found + 0xECu, 0u);
    put(rt, found + 0xF0u, 0u);
    if ((u8_at(rt, found + 0x8Bu) & 1u) != 1u) {
        call(rt, ctx, 0x08AEB808u);
        put8(rt, found + 0x8Au, u8_at(rt, found + 0x8Au) | 1u);
        put8(rt, found + 0x8Bu, u8_at(rt, found + 0x8Bu) | 1u);
        call(rt, ctx, 0x08AEB82Cu);
    }
    if (word(rt, kPool + 0x2B4u) != 0u && signed_of(id) >= 0) {
        const u32 sub = word(rt, found + 0x94u);
        if (sub == 0u || s8_at(rt, sub) == 0) {
            put16(rt, found + 0x28u, 0x80u);
        } else {
            put16(rt, found + 0x28u, call(rt, ctx, 0x08ADD800u, {id, sub}));
        }
    } else {
        put16(rt, found + 0x28u, 0x80u);
    }
    call(rt, ctx, 0x08ADDF88u, {found, 1u});
    call(rt, ctx, 0x08AEB808u);
    unlink_node_r2115(rt, found);
    // link at the front of the list at 0x08D40678
    {
        const u32 head = word(rt, 0x08D40678u);
        put(rt, found + 4u, 0x08D40678u);
        put(rt, head + 4u, found);
        put(rt, found, head);
        put(rt, word(rt, found + 4u), found);
    }
    call(rt, ctx, 0x08AEB82Cu);
    give(ctx, word(rt, found + 8u));
}

} // namespace st_08ADEBA0_r2115
} // namespace gt::game

GT_DECOMP(0x08ADEBA0u, gt::game::st_08ADEBA0_r2115::func_08ADEBA0, gt::ReturnKind::Word);
