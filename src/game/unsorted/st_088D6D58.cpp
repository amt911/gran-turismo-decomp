// Structured rewrites of functions from 088D6D58 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088D6D58 {

using namespace gt::game::structured;

// For the entry `index` of `object`: when 0x088DAA8C(object) is below 0x088D9F80(object, index), says whether the entry's
// words at +0x58 / +0x5C (8 bytes per entry) are not both zero; otherwise 1.
void func_088D6D58(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const s32 limit = signed_of(call(rt, ctx, 0x088D9F80u, {object, index}));
    const s32 count = signed_of(call(rt, ctx, 0x088DAA8Cu, {object}));
    if (count >= limit) {
        give(ctx, 1u);
        return;
    }
    const u32 entry = object + index * 8u;
    give(ctx, (word(rt, entry + 0x58u) | word(rt, entry + 0x5Cu)) != 0u ? 1u : 0u);
}

// Acts on the 760-byte record `index` of the object (0 when the index is out of range) and returns the record's flag byte +0x2B4.
// A flagged record whose word +4 is 1 first stores the pair from 0x088D9C24 at +0x2D0 and clears the flag.
void func_088D6ECC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    if (signed_of(index) < 0 || signed_of(index) >= signed_of(call(rt, ctx, 0x088D9F80u, {object, index}))) {
        give(ctx, 0u);
        return;
    }
    call(rt, ctx, 0x088D1FBCu, {word(rt, object + 0x618u), index, 0u});
    const u32 record = word(rt, object + 0xC0u) + index * 760u;
    call(rt, ctx, 0x088DE24Cu, {object, 1u, 0u});
    const u32 flag = u8_at(rt, record + 0x2B4u);
    if (flag != 0u && word(rt, record + 4u) == 1u) {
        put(rt, record + 0x2C8u, 0u);
        const u64 pair = call_wide(rt, ctx, 0x088D9C24u, {object, 0u, word(rt, object + 0x90u), word(rt, object + 0x94u)});
        put(rt, record + 0x2D0u, static_cast<u32>(pair));
        put(rt, record + 0x2D4u, static_cast<u32>(pair >> 32));
        put8(rt, record + 0x2B4u, 0u);
    }
    call(rt, ctx, 0x088D9BBCu, {object, 0u, 0u});
    give(ctx, flag);
}

// When the object has a listener at +0x640 and the record 0x088D9B9C(object, value) has 1 at +0x1C, passes the event on to
// 0x088E46F0(listener, argument, record +0x2E4, flag). Arguments: object, argument, value, flag (low byte).
void func_088D74DC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 forwarded = argument(ctx, 1);
    const u32 value = argument(ctx, 2);
    const u32 flag = argument(ctx, 3) & 0xFFu;
    u32 listener = 0u;
    u32 detail = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 present = word(rt, object + 0x640u);
        if (present == 0u) {
            give(ctx, 0u);
            return;
        }
        const u32 record = call(rt, ctx, 0x088D9B9Cu, {object, value});
        const u32 kind = word(rt, record + 0x1Cu);
        give(ctx, 1u);
        if (kind != 1u) return;
        listener = word(rt, object + 0x640u);
        detail = word(rt, record + 0x2E4u);
    }
    tail_call(ctx, 0x088E46F0u, {listener, forwarded, detail, flag});
}

// When the record 0x088D9B9C(object, a1, a2) has 0 at +0x1C and 0x088E85C4(record) answers 3 or 4, goes on to
// 0x088D6A50 with the same three arguments.
void func_088D7560(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 second = argument(ctx, 1);
    const u32 third = argument(ctx, 2);
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 record = call(rt, ctx, 0x088D9B9Cu, {object, second, third});
        if (word(rt, record + 0x1Cu) != 0u) return;
        const bool wanted = call(rt, ctx, 0x088E85C4u, {record}) - 3u < 2u;
        give(ctx, wanted ? 1u : 0u);
        if (!wanted) return;
    }
    tail_call(ctx, 0x088D6A50u, {object, second, third});
}

// Four checks on the same object with the same flag (low byte of a1): 1 only when all of them agree.
void func_088D9B1C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 flag = argument(ctx, 1) & 0xFFu;
    GuestFrame frame(ctx, 0x20u);
    const u32 first = call(rt, ctx, 0x088D8918u, {object, flag});
    const u32 second = call(rt, ctx, 0x088D9178u, {object, flag});
    const u32 third = call(rt, ctx, 0x088D9588u, {object, flag});
    const u32 agreed = ((first & second) != 0u ? 1u : 0u) & third;
    const u32 fourth = call(rt, ctx, 0x088D7F94u, {object, flag});
    give(ctx, agreed & fourth);
}

// Whether the race held at object + 4 has no limit for its completion type: type 0 asks the laps limit, 1 the minute
// limit, 2 is always 1, any other 0.
void func_088D9D50(Runtime &rt, AllegrexContext &ctx) {
    const u32 handler = argument(ctx, 0) + 4u;
    GuestFrame frame(ctx, 0x10u);
    const u32 type = call(rt, ctx, guest::complete_type, {handler});
    if (type == 1u) {
        give(ctx, call(rt, ctx, guest::race_limit_minute, {handler}) == 0u ? 1u : 0u);
    } else if (type == 2u) {
        give(ctx, 1u);
    } else if (type == 0u) {
        give(ctx, call(rt, ctx, guest::race_limit_laps, {handler}) == 0u ? 1u : 0u);
    } else {
        give(ctx, 0u);
    }
}

// Goes on to 0x088E7EDC with the 760-byte record `index` of the object, a3 and a2; a2 == -1 stands for the index itself.
void func_088DA550(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    const u32 target = argument(ctx, 2);
    const u32 extra = argument(ctx, 3);
    const u32 offset = index * 760u;
    const u32 record = word(rt, object + 0xC0u) + offset;
    give(ctx, offset);
    tail_call(ctx, 0x088E7EDCu, {record, extra, target == 0xFFFFFFFFu ? index : target});
}

// When 0x088D9F80(object, index) is non-zero, updates record `index` (760 bytes each) and looks the index up in the object
// at +0x14C; what is found goes to 0x088F8924.
void func_088DA964(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    u32 found = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        if (call(rt, ctx, 0x088D9F80u, {object, index}) == 0u) return;
        call(rt, ctx, 0x088E89E4u, {word(rt, object + 0xC0u) + index * 760u});
        found = call(rt, ctx, 0x088F8D58u, {word(rt, object + 0x14Cu), index});
        if (found == 0u) return;
    }
    tail_call(ctx, 0x088F8924u, {found});
}

// Waits, in sleeps of 10000, until the 64-bit clock of 0x088D9C70 passes its value on entry plus `index` * 1000 (returns 0),
// or until the counter at +2 of the record at object + 0x130 reaches its limit at +0x10 (returns 1).
void func_088DB810(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u64 start = call_wide(rt, ctx, 0x088D9C70u, {object, index});
    const u64 deadline = start + static_cast<u64>(static_cast<s64>(signed_of(index * 1000u)));
    u32 record = word(rt, object + 0x130u);
    while (u16_at(rt, record + 2u) < u16_at(rt, record + 0x10u)) {
        if (deadline < call_wide(rt, ctx, 0x088D9C70u, {object})) {
            give(ctx, 0u);
            return;
        }
        call(rt, ctx, 0x08B2E2B8u, {10000u});
        record = word(rt, object + 0x130u);
    }
    give(ctx, 1u);
}

// Services the object at +0x640. When it has something pending: either marks the record at +0x130 and raises +0x5BF / +0x5C4,
// or hands the two words 0x088E48B0 wrote to the hook at +0x134 (virtual +0x3C); then 0x088E4910 closes it.
void func_088DBE80(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 source = word(rt, object + 0x640u);
    put(rt, object + 0xB0u, 0u);
    if (call(rt, ctx, 0x088E48DCu, {source}) == 0u) return;
    if (call(rt, ctx, 0x088E48B0u, {word(rt, object + 0x640u), frame.at(0u)}) == 0u) {
        const u32 record = word(rt, object + 0x130u);
        give(ctx, 1u);
        put8(rt, record + 0x1Au, u8_at(rt, record + 1u));
        put8(rt, object + 0x5BFu, 1u);
        put(rt, object + 0x5C4u, 1u);
    } else {
        const u32 hook = word(rt, object + 0x134u);
        if (hook != 0u) {
            call_virtual(rt, ctx, hook, 0x3Cu, {hook, frame.at(0u), word(rt, frame.at(0u)), word(rt, frame.at(4u))});
        }
    }
    call(rt, ctx, 0x088E4910u, {word(rt, object + 0x640u)});
}

// Forwards an event (first, second, third, fourth) of `owner` (fifth argument) to the node at owner + 0x134: second == -1 goes
// to virtual +0x1C, no third to +0x24; otherwise 0x088DC90C decides between virtual +0x20 and 0x088D74DC.
void func_088DCBD4(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0);
    const u32 second = argument(ctx, 1);
    const u32 third = argument(ctx, 2);
    const u32 fourth = argument(ctx, 3);
    const u32 owner = argument(ctx, 4);
    const u32 node = word(rt, owner + 0x134u);
    if (node == 0u) return;
    if (second == 0xFFFFFFFFu) {
        const u32 table = word(rt, node);
        give(ctx, table);
        tail_call(ctx, word(rt, table + 0x1Cu), {node, first});
        return;
    }
    const u32 flag = fourth != 0u ? 1u : 0u;
    if (third == 0u) {
        const u32 table = word(rt, node);
        give(ctx, table);
        tail_call(ctx, word(rt, table + 0x24u), {node, first, second, flag});
        return;
    }
    u32 handled = 0u;
    {
        GuestFrame frame(ctx, 0x20u);
        handled = call(rt, ctx, 0x088DC90Cu, {owner, first, second, flag});
    }
    if (handled == 0u) {
        const u32 table = word(rt, node);
        give(ctx, table);
        tail_call(ctx, word(rt, table + 0x20u), {node, first, second, third, fourth});
        return;
    }
    tail_call(ctx, 0x088D74DCu, {owner, first, second, 0u, fourth});
}

// Hands record `index` (760 bytes each, table at +0xC0), the object at +0x618 and the lookup of the key at +0x14
// to 0x088E9054 with a float argument of 0.
void func_088DCEF4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    u32 record = 0u;
    u32 target = 0u;
    u32 found = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        record = word(rt, object + 0xC0u) + index * 760u;
        const u32 key = word(rt, object + 0x14u);
        target = word(rt, object + 0x618u);
        found = call(rt, ctx, 0x088FE518u, {key});
    }
    // The last thing done, with the frame already closed: the original jumps there.
    call(rt, ctx, 0x088E9054u, {record, target, found, 0u}, {0.0f});
}

} // namespace st_088D6D58
} // namespace gt::game

GT_DECOMP(0x088D6D58u, gt::game::st_088D6D58::func_088D6D58, gt::ReturnKind::Word);
GT_DECOMP(0x088D6ECCu, gt::game::st_088D6D58::func_088D6ECC, gt::ReturnKind::Word);
GT_DECOMP(0x088D74DCu, gt::game::st_088D6D58::func_088D74DC, gt::ReturnKind::Word);
GT_DECOMP(0x088D7560u, gt::game::st_088D6D58::func_088D7560, gt::ReturnKind::Word);
GT_DECOMP(0x088D9B1Cu, gt::game::st_088D6D58::func_088D9B1C, gt::ReturnKind::Word);
GT_DECOMP(0x088D9D50u, gt::game::st_088D6D58::func_088D9D50, gt::ReturnKind::Word);
GT_DECOMP(0x088DA550u, gt::game::st_088D6D58::func_088DA550, gt::ReturnKind::Word);
GT_DECOMP(0x088DA964u, gt::game::st_088D6D58::func_088DA964, gt::ReturnKind::Word);
GT_DECOMP(0x088DB810u, gt::game::st_088D6D58::func_088DB810, gt::ReturnKind::Word);
GT_DECOMP(0x088DBE80u, gt::game::st_088D6D58::func_088DBE80, gt::ReturnKind::Word);
GT_DECOMP(0x088DCBD4u, gt::game::st_088D6D58::func_088DCBD4, gt::ReturnKind::Word);
GT_DECOMP(0x088DCEF4u, gt::game::st_088D6D58::func_088DCEF4, gt::ReturnKind::Word);
