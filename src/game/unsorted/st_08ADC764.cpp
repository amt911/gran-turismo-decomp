// Structured rewrites of functions from 08ADC764 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08ADC764 {

using namespace gt::game::structured;

namespace {

// Loads the callee-saved registers back from their frame slots, as the epilogue does (the vocabulary has no word for it).
static void restore_saved_r2164(Runtime &rt, AllegrexContext &ctx, const GuestFrame &frame,
                                const std::pair<unsigned, u32> (&slots)[10]) {
    for (const auto &[reg, offset] : slots) ctx.gpr[reg] = word(rt, frame.at(offset));
}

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

// a0..a3 and t0/t1: finds 0x08ADBE98(a0, a1, 0, a3); without one answers the pair at 0x08CB65D0. With one, optionally maps
// a2:a3 through 0x08ADCF48 (when t0), widens it with 0x08B6EE80, converts the object's word +0xC with 0x08B71CE0 and
// combines the pairs with 0x08B71720, answering that pair.
void func_08ADD1EC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 name = argument(ctx, 1);
    const u32 value_lo = argument(ctx, 2);
    const u32 value_hi = argument(ctx, 3);
    const u32 transform = argument(ctx, 4);
    const u32 flags = argument(ctx, 5);
    const u32 callee_t2 = argument(ctx, 6);
    const u32 callee_t3 = argument(ctx, 7);
    GuestFrame frame(ctx, 0x20u);
    Saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {31u, 0x10u}});
    const u32 found = call(rt, ctx, 0x08ADBE98u, {object, name, 0u, value_hi, transform, flags, callee_t2, callee_t3});
    if (found == 0u) {
        const u32 low = word(rt, 0x08CB65D0u);
        const u32 high = word(rt, 0x08CB65D4u);
        give_pair(ctx, low, high);
        give(ctx, low);  // the loaded table word, as the original leaves it in v0
        return;
    }
    const u32 field = word(rt, found + 0xCu);
    u32 lo = value_lo;
    u32 hi = value_hi;
    // a2, a3 and t0 of the widening call: still the value and the flags unless 0x08ADCF48 ran.
    u32 left_lo = value_lo;
    u32 left_hi = value_hi;
    u32 left_flags = flags;
    if (transform != 0u) {
        const u32 mapped = call(rt, ctx, 0x08ADCF48u, {found, name, value_lo, value_hi, flags, transform, callee_t2, callee_t3});
        lo = mapped;
        hi = static_cast<u32>(signed_of(mapped) >> 31);
        left_lo = left_hi = left_flags = 0u;
    }
    const u64 widened = call_wide(rt, ctx, 0x08B6EE80u, {lo, hi, left_lo, left_hi, left_flags, 0u, callee_t2, callee_t3});
    const u64 converted = call_wide(rt, ctx, 0x08B71CE0u, {field, 0u, 0u, 0u, 0u, 0u, callee_t2, callee_t3});
    call_wide(rt, ctx, 0x08B71720u,
              {static_cast<u32>(widened), static_cast<u32>(widened >> 32), static_cast<u32>(converted), static_cast<u32>(converted >> 32),
               0u, 0u, callee_t2, callee_t3});
}

} // namespace st_08ADC764
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08ADC764;

// Creates a pool object from (kind, id, key, owner, flags, node): resolves its node record (func_08ADC348 when none is
// given), the size index and selector, checks the duplicate limit, takes a free node from the pool family, fills it
// in, links it into 0x08D40678 and returns the node's block size; -1 when the pool has none, -2 for an invalid kind
// (func_08ADC1CC says so) and -3 over the duplicate limit.
GT_FUNCTION(0x08ADEBA0u, func_08ADEBA0, Word, (Game &game, u32 kind, u32 id, u32 key, u32 a3, u32 flags, u32 node_arg)) {
    constexpr u32 kPool = 0x08D40674u;
    Frame frame(game, 0x60u);
    // The owner lives in its stack slot and is read from there each time: a callee may overwrite it.
    const u32 owner_slot = frame.at(0x20u);
    put(game, owner_slot, a3);
    if ((kind - 3u) >= 2u) {
        if (func_08ADC1CC(game, id) == 0u) {
            if ((word(game, 0x08CDFB3Cu) & 1u) != 0u) {
                func_08AD83B8(game, word(game, 0x08CDFB40u), 0x08C90FE4u, 0x316u, 0x08C9106Cu, id);
            }
            return 0xFFFFFFFEu;
        }
    }
    if (node_arg == 0u) node_arg = func_08ADC348(game, id, kind, key, word(game, owner_slot));
    func_08ADD8D8(game, id, node_arg, frame.at(0u));
    s32 index = signed_of((flags >> 16) & 0xFFu) - 1;
    if (index < 0) {
        bool resolved = false;
        if (signed_of(id) >= 0) {
            index = signed_of(func_08ADCD54(game, id));
            resolved = index >= 0;
        }
        if (!resolved && (word(game, frame.at(0u)) & 2u) != 0u) index = signed_of(word(game, frame.at(8u)));
    }
    const u32 info = word(game, frame.at(0u));
    const u32 index_value = index >= 0 ? static_cast<u32>(index < 31 ? index : 31) : 0u;
    if ((info & 0x20u) != 0u) {
        flags = word(game, frame.at(0x18u)) == 0u ? (flags & ~0x40u) : (flags | 0x40u);
    }
    const u32 selector = (info & 8u) != 0u ? word(game, frame.at(0x10u)) : 0u;
    if ((info & 4u) != 0u) {
        func_08AEB808(game);
        u32 count = 0u;
        if (signed_of(selector) >= 0x80) {
            for (u32 walk = live_node_r2115(game, word(game, 0x08D4067Cu)); walk != 0u;
                 walk = live_node_r2115(game, word(game, walk + 4u)))
                if (u8_at(game, walk + 0x1Cu) == selector) ++count;
        } else if (signed_of(selector) > 0) {
            for (u32 walk = live_node_r2115(game, word(game, 0x08D4067Cu)); walk != 0u;
                 walk = live_node_r2115(game, word(game, walk + 4u))) {
                if (static_cast<u32>(s16_at(game, walk + 0x12u)) == id && u8_at(game, walk + 0x1Cu) == selector) ++count;
            }
        } else {
            for (u32 walk = live_node_r2115(game, word(game, 0x08D4067Cu)); walk != 0u;
                 walk = live_node_r2115(game, word(game, walk + 4u))) {
                if (static_cast<u32>(s16_at(game, walk + 0x12u)) == id && word(game, walk + 0x14u) == key &&
                    word(game, walk + 0x18u) == word(game, owner_slot))
                    ++count;
            }
        }
        func_08AEB82C(game);
        put(game, frame.at(0x24u), 0xFFFFFFFDu);
        if (signed_of(count) >= s32_at(game, frame.at(0xCu))) {
            if (signed_of(id) >= 0) func_08ADC230(game, id);
            return word(game, frame.at(0x24u));
        }
    }
    func_08AEB808(game);
    const u32 limits = kPool + 0x134u + index_value * 8u;
    const u32 low = word(game, limits);
    const u32 high = word(game, limits + 4u);
    u32 found = 0u;
    if (low == 0u && high == word(game, kPool + 0x28u) - 1u) {
        found = live_node_r2115(game, word(game, kPool + 0x18u));
        if (found != 0u) unlink_node_r2115(game, found);
    } else {
        for (u32 walk = live_node_r2115(game, word(game, kPool + 0x18u)); walk != 0u;
             walk = live_node_r2115(game, word(game, walk + 4u))) {
            const s32 size = signed_of(word(game, walk + 8u));
            if (size >= signed_of(low) && signed_of(high) >= size) {
                found = walk;
                break;
            }
        }
    }
    func_08AEB82C(game);
    if (found == 0u) {
        if ((word(game, 0x08CDFB3Cu) & 2u) != 0u) {
            func_08AD83B8(game, word(game, 0x08CDFB44u), 0x08C90FE4u, 0x39Du, 0x08C9104Cu, id, key, word(game, owner_slot));
        }
        put(game, frame.at(0x24u), 0xFFFFFFFFu);
        if (signed_of(id) >= 0) func_08ADC230(game, id);
        return word(game, frame.at(0x24u));
    }
    put(game, found + 0x0Cu, 1u);
    put8(game, found + 0x11u, flags);
    put(game, found + 0x14u, key);
    put8(game, found + 0x1Cu, selector);
    put(game, found + 0x18u, word(game, owner_slot));
    put8(game, found + 0x1Du, 0xFFu);
    put16(game, found + 0x20u, index_value);
    put16(game, found + 0x2Cu, 0x1000u);
    put8(game, found + 0x10u, kind);
    put16(game, found + 0x12u, id);
    put16(game, found + 0x24u, 0x1000u);
    put16(game, found + 0x26u, 0x1000u);
    put(game, found + 0x38u, 0u);
    put16(game, found + 0x2Au, 0x1000u);
    put16(game, found + 0x2Eu, 0x1000u);
    put(game, found + 0x30u, 0u);
    put(game, found + 0x34u, 0u);
    put8(game, found + 0xE9u, 0u);
    put(game, found + 0x94u, node_arg);
    put(game, found + 0x90u, word(game, 0x08CDFBB4u + kind * 4u));
    for (u32 i = 0u; i != 3u; ++i) {
        put16(game, found + 0x3Cu + i * 0x1Au, 0u);
        put16(game, found + 0x3Eu + i * 0x1Au, 0u);
        put8(game, found + 0x8Au + i * 2u, 0u);
        put8(game, found + 0x8Bu + i * 2u, 0u);
    }
    const u32 ids = signed_of(id) >= 0 ? func_08ADBD58(game, id) : 0u;
    for (u32 i = 0u; i != 4u; ++i) {
        put16(game, found + 0xA8u + i * 2u, ids != 0u ? u16_at(game, ids + i * 2u) : 0xFFFFu);
    }
    put16(game, found + 0x22u, 0xFFFFu);
    put(game, found + 0x98u, 0u);
    put(game, found + 0x9Cu, 0u);
    put(game, found + 0xA0u, 0u);
    put(game, found + 0xA4u, 0u);
    for (u32 at = 0xB0u; at <= 0xD0u; at += 4u) put(game, found + at, 0u);
    gt_libc_memset(game, found + 0xD4u, 0x80u, 0x10u);
    put16(game, found + 0xEAu, 0xFFFFu);
    put8(game, found + 0xE4u, 0u);
    put8(game, found + 0xE5u, 0u);
    put8(game, found + 0xE6u, 0xFFu);
    put8(game, found + 0xE7u, 0xFFu);
    put8(game, found + 0xE8u, 0u);
    put(game, found + 0xECu, 0u);
    put(game, found + 0xF0u, 0u);
    if ((u8_at(game, found + 0x8Bu) & 1u) != 1u) {
        func_08AEB808(game);
        put8(game, found + 0x8Au, u8_at(game, found + 0x8Au) | 1u);
        put8(game, found + 0x8Bu, u8_at(game, found + 0x8Bu) | 1u);
        func_08AEB82C(game);
    }
    if (word(game, kPool + 0x2B4u) != 0u && signed_of(id) >= 0) {
        const u32 sub = word(game, found + 0x94u);
        if (sub == 0u || s8_at(game, sub) == 0) {
            put16(game, found + 0x28u, 0x80u);
        } else {
            put16(game, found + 0x28u, func_08ADD800(game, id, sub));
        }
    } else {
        put16(game, found + 0x28u, 0x80u);
    }
    func_08ADDF88(game, found, 1u);
    func_08AEB808(game);
    unlink_node_r2115(game, found);
    // link at the front of the list at 0x08D40678
    {
        const u32 head = word(game, 0x08D40678u);
        put(game, found + 4u, 0x08D40678u);
        put(game, head + 4u, found);
        put(game, found, head);
        put(game, word(game, found + 4u), found);
    }
    func_08AEB82C(game);
    return word(game, found + 8u);
}

} // namespace gt::game

GT_DECOMP(0x08ADD1ECu, gt::game::st_08ADC764::func_08ADD1EC, gt::ReturnKind::DoubleWord);
