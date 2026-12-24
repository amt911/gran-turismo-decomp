// Structured rewrites of functions from 08B38DF0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B38DF0 {

using namespace gt::game::structured;

namespace {

// The first active node in the slots after `index` of a four-slot map (values at +0, flags at +0x20), or 0.
static u32 first_active_after_639(Runtime &rt, u32 map, u32 index, u32 count) {
    for (u32 next = index + 1u; next < 4u; ++next) {
        if (signed_of(next) < signed_of(count) && signed_of(next) >= 0 && u8_at(rt, map + 0x20u + next) != 0u) {
            const u32 node = word(rt, map + next * 4u);
            if (node != 0u) return node;
        }
    }
    return 0u;
}

} // namespace

// Destructor of `object`: releases the members at +0x1C and +0x14 and the counted buffer at +0x10, then runs
// 0x08B64654 on the object.
void func_08B38DF0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, object, 0x08CDA928u);
        call(rt, ctx, 0x08C50CCCu, {object + 0x1Cu});
        call(rt, ctx, 0x08C50CCCu, {object + 0x14u});
        const u32 buffer = word(rt, object + 0x10u);
        put(rt, object + 0xCu, 0x08CDA8F8u);
        if (buffer != 0u) {
            const u32 references = word(rt, buffer + 4u) - 1u;
            put(rt, buffer + 4u, references);
            if (references == 0u) call_pointer(rt, ctx, word(rt, word(rt, buffer) + 4u), {buffer});
        }
        put(rt, object, 0x08CD9428u);
        give(ctx, 0x08CD9428u);
    }
    tail_call(ctx, 0x08B64654u, {object});
}

// Builds `object` from `source` with 0x08B3DF80(object, source, 2, 1), then runs the hook at 0x08D694F0, if set, with
// (object, source, 1).
void func_08B3A584(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08B3DF80u, {object, source, 2u, 1u});
    }
    const u32 hook = word(rt, 0x08D694F0u);
    give(ctx, 0x08D70000u);  // the high half of the hook's address
    if (hook != 0u) tail_call(ctx, hook, {object, source, 1u});
}

// Initialises `object`: field +0x10 = 1000, the half at +0x28 = -1, the 0x20 bytes at +0x34 and the other fields zeroed.
void func_08B3E280(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    put(rt, object + 0x10u, 1000u);
    put(rt, object + 0x18u, 0u);
    put(rt, object + 0x20u, 0u);
    put(rt, object + 0x1Cu, 0u);
    put(rt, object + 0x24u, 0u);
    put16(rt, object + 0x28u, 0xFFFFu);
    put16(rt, object, 0u);
    put(rt, object + 4u, 0u);
    put8(rt, object + 8u, 0u);
    put(rt, object + 0xCu, 0u);
    put8(rt, object + 0x14u, 0u);
    put8(rt, object + 0x15u, 0u);
    put(rt, object + 0x2Cu, 0u);
    put(rt, object + 0x30u, 0u);
    call(rt, ctx, guest::memset, {object + 0x34u, 0u, 0x20u});
    put(rt, object + 0x5Cu, 0u);
    put(rt, object + 0x54u, 0u);
    put(rt, object + 0x58u, 0u);
}

// Resets `object`: the words at +8 and +0xC become -1, 0x08B3F838 clears the member at +0x12, the rest is zeroed.
void func_08B3E788(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    put(rt, object + 0xCu, 0xFFFFFFFFu);
    put(rt, object + 8u, 0xFFFFFFFFu);
    put16(rt, object, 0u);
    put16(rt, object + 2u, 0u);
    put8(rt, object + 4u, 0u);
    put8(rt, object + 5u, 0u);
    put16(rt, object + 0x10u, 0u);
    call(rt, ctx, 0x08B3F838u, {object + 0x12u});
    put(rt, object + 0x48u, 0u);
    put(rt, object + 0x4Cu, 0u);
    put(rt, object + 0x28u, 0u);
    for (u32 offset = 0x30u; offset <= 0x44u; offset += 4u) put(rt, object + offset, 0u);
    give(ctx, 0u);
}

// Clears the two 0x320-byte blocks of `object` and the two words at +0x640 and +0x644.
void func_08B3E8B4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, guest::memset, {object, 0u, 0x320u});
    call(rt, ctx, guest::memset, {object + 0x320u, 0u, 0x320u});
    put(rt, object + 0x644u, 0u);
    put(rt, object + 0x640u, 0u);
}

// Copies the first 0x320 bytes of `object` to +0x320, then selection-sorts the 8-byte entries there (count at +0x644,
// all but the last position) so that the largest sign-extended low word comes first.
void func_08B3E908(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 entries = object + 0x320u;
    for (u32 offset = 0u; offset != 0x320u; offset += 4u) put(rt, entries + offset, word(rt, object + offset));
    const u32 count = word(rt, object + 0x644u);
    const s32 last = signed_of(count - 1u);
    if (last <= 0) {
        give(ctx, count - 1u);
        return;
    }
    u32 index = 0u;
    do {
        const u32 slot = entries + index * 8u;
        const u32 low = word(rt, slot);
        const u32 high = word(rt, slot + 4u);
        u32 position = index;
        u32 best_low = low;
        s32 best_high = signed_of(low) >> 31;
        if (signed_of(index + 1u) < signed_of(count)) {
            for (u32 scan = index + 1u; scan != count; ++scan) {
                const s32 other_high = s32_at(rt, entries + scan * 8u + 4u);
                const u32 other_low = word(rt, entries + scan * 8u);
                if (best_high < other_high || (best_high == other_high && best_low < other_low)) {
                    best_low = other_low;
                    best_high = signed_of(other_low) >> 31;
                    position = scan;
                }
            }
        }
        const u32 target = entries + position * 8u;
        put(rt, target, low);
        put(rt, target + 4u, high);
        put(rt, slot, best_low);
        put(rt, slot + 4u, static_cast<u32>(best_high));
        give(ctx, object + position * 8u);
        ++index;
    } while (signed_of(index) < last);
}

// Forwards to the handler at object+0xC, if any, with (a1, a2, word at object+0x14); returns the object otherwise.
void func_08B3ED00(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 handler = word(rt, object + 0xCu);
    give(ctx, object);
    if (handler != 0u) {
        tail_call(ctx, handler, {argument(ctx, 1), argument(ctx, 2), word(rt, object + 0x14u)});
    }
}

// Forwards to the handler at object+0x10, if any, with (a1, a2, word at object+0x14); returns the object otherwise.
void func_08B3ED24(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 handler = word(rt, object + 0x10u);
    give(ctx, object);
    if (handler != 0u) {
        tail_call(ctx, handler, {argument(ctx, 1), argument(ctx, 2), word(rt, object + 0x14u)});
    }
}

// Removes `key` from a four-slot map (nodes at +0, keys at +0x10, active bytes at +0x20, count +0x24, used +0x28,
// owner +0x2C): unlinks the node from its neighbours and hands node[0] and then the node to 0x08B2CE7C.
void func_08B3F4D0(Runtime &rt, AllegrexContext &ctx) {
    const u32 map = argument(ctx, 0);
    const u32 key = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 count = word(rt, map + 0x24u);
    if (count == 0u) return;
    u32 index = 0u;
    for (;;) {
        const u32 active = u8_at(rt, map + 0x20u + index);
        u32 seen = active;
        if (active != 0u) {
            seen = word(rt, map + 0x10u + index * 4u);
            if (key == seen) break;
        }
        ++index;
        if (index == count) {
            give(ctx, seen);
            return;
        }
    }
    const u32 slot = map + index * 4u;
    give(ctx, slot);
    const u32 node = word(rt, slot);
    if (node == 0u) return;
    const u32 payload = word(rt, node);
    if (payload == 0u) return;

    const u32 used = word(rt, map + 0x28u);
    put(rt, slot, 0u);
    put8(rt, map + 0x20u + index, 0u);
    put(rt, map + 0x28u, used - 1u);

    // The nearest active node before the removed one.
    u32 before = 0u;
    for (u32 step = 0u; step != index && before == 0u; ++step) {
        const u32 previous = index - 1u - step;
        if (signed_of(previous) < signed_of(count) && u8_at(rt, map + 0x20u + previous) != 0u) {
            before = word(rt, map + previous * 4u);
        }
    }
    const u32 after = first_active_after_639(rt, map, index, count);
    if (before != 0u) {
        if (after != 0u) put(rt, after + 4u, before);
        put(rt, before + 8u, after);
    } else if (after != 0u) {
        put(rt, after + 4u, 0u);
    }
    give(ctx, after);
    call(rt, ctx, 0x08B2CE7Cu, {word(rt, map + 0x2Cu), payload});
    const u32 owner = word(rt, map + 0x2Cu);
    tail_call(ctx, 0x08B2CE7Cu, {owner, node});
}

// Compares `left` with `right`: through 0x08B3F964 (16) when 0x08B3F910(left) says so, else as 16 equal bytes.
void func_08B3F9E0(Runtime &rt, AllegrexContext &ctx) {
    const u32 left = argument(ctx, 0);
    const u32 right = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    if (call(rt, ctx, 0x08B3F910u, {left}) != 0u) {
        call(rt, ctx, 0x08B3F964u, {left, right, 0x10u});
        return;
    }
    const u32 difference = call(rt, ctx, guest::memcmp, {left, right, 0x10u});
    give(ctx, difference == 0u ? 1u : 0u);
}

// When `enabled` (a1) and 0x08B3F910(object) both are nonzero, fills a stack buffer with 0x08B3FA98 and returns
// 0x08B3F964(object, buffer); otherwise returns 0.
void func_08B3FAC4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 enabled = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    give(ctx, 0u);
    if (enabled == 0u) return;
    const u32 buffer = frame.at(4u);
    if (call(rt, ctx, 0x08B3F910u, {object}) == 0u) return;
    call(rt, ctx, 0x08B3FA98u, {buffer});
    call(rt, ctx, 0x08B3F964u, {object, buffer});
}

// Clears `object` with 0x08B3F838, passes `source` to 0x08B3F7B4, then runs 0x08B3F7A8(object, 2).
void func_08B3FE20(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08B3F838u, {object});
        call(rt, ctx, 0x08B3F7B4u, {object, source});
    }
    tail_call(ctx, 0x08B3F7A8u, {object, 2u});
}

} // namespace st_08B38DF0
} // namespace gt::game

GT_DECOMP(0x08B38DF0u, gt::game::st_08B38DF0::func_08B38DF0, gt::ReturnKind::Word);
GT_DECOMP(0x08B3A584u, gt::game::st_08B38DF0::func_08B3A584, gt::ReturnKind::Word);
GT_DECOMP(0x08B3E280u, gt::game::st_08B38DF0::func_08B3E280, gt::ReturnKind::Word);
GT_DECOMP(0x08B3E788u, gt::game::st_08B38DF0::func_08B3E788, gt::ReturnKind::Word);
GT_DECOMP(0x08B3E8B4u, gt::game::st_08B38DF0::func_08B3E8B4, gt::ReturnKind::Word);
GT_DECOMP(0x08B3E908u, gt::game::st_08B38DF0::func_08B3E908, gt::ReturnKind::Word);
GT_DECOMP(0x08B3ED00u, gt::game::st_08B38DF0::func_08B3ED00, gt::ReturnKind::Word);
GT_DECOMP(0x08B3ED24u, gt::game::st_08B38DF0::func_08B3ED24, gt::ReturnKind::Word);
GT_DECOMP(0x08B3F4D0u, gt::game::st_08B38DF0::func_08B3F4D0, gt::ReturnKind::Word);
GT_DECOMP(0x08B3F9E0u, gt::game::st_08B38DF0::func_08B3F9E0, gt::ReturnKind::Word);
GT_DECOMP(0x08B3FAC4u, gt::game::st_08B38DF0::func_08B3FAC4, gt::ReturnKind::Word);
GT_DECOMP(0x08B3FE20u, gt::game::st_08B38DF0::func_08B3FE20, gt::ReturnKind::Word);
