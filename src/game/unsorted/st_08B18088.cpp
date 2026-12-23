// Structured rewrites of functions from 08B18088 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B18088 {

using namespace gt::game::structured;

// Updates the counter block of this+0x182C: when func_08B1A844() is non-zero the counter this[0x1858] is cleared and
// func_08B34CA0 runs; otherwise a non-zero counter is decremented and func_08B34C1C runs. Then tail-calls func_08B34B24(block).
void func_08B18088(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 block = self + 0x182Cu;
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08B34888u, {block});
    if (call(rt, ctx, 0x08B1A844u, {}) != 0u) {
        put(rt, self + 0x1858u, 0u);
        call(rt, ctx, 0x08B34CA0u, {block});
    } else {
        const u32 count = word(rt, self + 0x1858u);
        if (count != 0u) {
            put(rt, self + 0x1858u, count - 1u);
            call(rt, ctx, 0x08B34C1Cu, {block});
        }
    }
    tail_call(ctx, 0x08B34B24u, {block});
}

// Maps a status code (signed) to a class: 4 for 0x80020321; 0xA for 0x80020193, 0x80020320, 0x80020323 or 0x80020324;
// 2 for 0x80020325; 0x15 otherwise. a1 is left as 0x80020000, and v0 and v1 both hold the class.
void func_08B1830C(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    const u32 code = argument(ctx, 0);
    u32 result = 0x15u;
    if (code == 0x80020321u) {
        result = 4u;
    } else if (static_cast<s32>(code) > static_cast<s32>(0x80020321u)) {
        if (static_cast<s32>(code) >= static_cast<s32>(0x80020323u) && static_cast<s32>(code) <= static_cast<s32>(0x80020324u)) {
            result = 0xAu;
        } else if (code == 0x80020325u) {
            result = 2u;
        }
    } else if (code == 0x80020193u || code == 0x80020320u) {
        result = 0xAu;
    }
    give_pair(ctx, result, result);
}

// Tail-calls func_08B187E4 with (1, 0xFFFF).
void func_08B18898(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    tail_call(ctx, 0x08B187E4u, {1u, 0xFFFFu});
}

// Tail-calls func_08B187E4 with (0, 0xFFFF).
void func_08B188A4(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    tail_call(ctx, 0x08B187E4u, {0u, 0xFFFFu});
}

// Tail-calls func_08B188D4 with (1, 0xFFFF).
void func_08B18998(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    tail_call(ctx, 0x08B188D4u, {1u, 0xFFFFu});
}

// Parses the signed decimal digits in [start, end) into a number: value = value * 10 + (digit - '0') for each byte.
void func_08B18B98(Runtime &rt, AllegrexContext &ctx) {
    const u32 start = argument(ctx, 0);
    const u32 end = argument(ctx, 1);
    u32 value = 0u;
    for (u32 cursor = start; cursor != end; ++cursor) {
        value = value * 10u + static_cast<u32>(s8_at(rt, cursor)) - 0x30u;
    }
    give(ctx, value);
}

// Appends node to the list at list+0xC (head +0, tail +4, count +8, node next at +4), clearing node's next.
// v0 is node+4 (0 when node is null) and v1 the new count.
void func_08B18DC4(Runtime &rt, AllegrexContext &ctx) {
    const u32 list = argument(ctx, 0);
    const u32 node = argument(ctx, 1);
    const u32 tail = word(rt, list + 0x10u);
    put(rt, list + 0x10u, node);
    if (tail != 0u) put(rt, tail + 0x4u, node);
    else put(rt, list + 0xCu, node);
    const u32 next_field = node != 0u ? node + 0x4u : 0u;
    put(rt, next_field, 0u);
    const u32 count = word(rt, list + 0x14u) + 1u;
    put(rt, list + 0x14u, count);
    give_pair(ctx, next_field, count);
}

// Appends node (next at +0) to the global list at 0x08D688EC and returns the new count in v0.
void func_08B18E40(Runtime &rt, AllegrexContext &ctx) {
    const u32 node = argument(ctx, 0);
    const u32 list = 0x08D688ECu;
    const u32 tail = word(rt, list + 0x4u);
    put(rt, list + 0x4u, node);
    if (tail != 0u) put(rt, tail, node);
    else put(rt, list, node);
    put(rt, node, 0u);
    const u32 count = word(rt, list + 0x8u) + 1u;
    put(rt, list + 0x8u, count);
    give(ctx, count);
}

// Walks the list at 0x08D688FC (next at +4) and returns the first node whose virtual +0x14 returns key, or 0.
void func_08B18F18(Runtime &rt, AllegrexContext &ctx) {
    const u32 key = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    for (u32 node = word(rt, 0x08D688FCu); node != 0u; node = word(rt, node + 4u)) {
        const u32 id = call_virtual(rt, ctx, node, 0x14u, {node});
        if (id == key) {
            give(ctx, node);
            return;
        }
    }
    give(ctx, 0u);
}

// Walks the list at 0x08D688FC (next at +4, payload at +8) and returns the first node whose payload compares equal to key
// (guest::strcmp returns 0), or 0 when the list ends.
void func_08B18FA8(Runtime &rt, AllegrexContext &ctx) {
    const u32 key = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    for (u32 node = word(rt, 0x08D688FCu); node != 0u; node = word(rt, node + 4u)) {
        if (call(rt, ctx, guest::strcmp, {word(rt, node + 8u), key}) == 0u) {
            give(ctx, node);
            return;
        }
    }
    give(ctx, 0u);
}

// Calls func_08B19354 on the pointer stored at *slot and returns its result when non-zero, otherwise 0.
void func_08B1935C(Runtime &rt, AllegrexContext &ctx) {
    const u32 slot = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 object = word(rt, slot);
    if (object != 0u) {
        if (call(rt, ctx, 0x08B19354u, {object}) != 0u) return;
    }
    give(ctx, 0u);
}

// Tail-calls func_08B19A8C with (1, 0xFFFF).
void func_08B19DBC(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    tail_call(ctx, 0x08B19A8Cu, {1u, 0xFFFFu});
}

} // namespace st_08B18088
} // namespace gt::game

GT_DECOMP(0x08B18088u, gt::game::st_08B18088::func_08B18088, gt::ReturnKind::Word);
GT_DECOMP(0x08B1830Cu, gt::game::st_08B18088::func_08B1830C, gt::ReturnKind::Word);
GT_DECOMP(0x08B18898u, gt::game::st_08B18088::func_08B18898, gt::ReturnKind::Word);
GT_DECOMP(0x08B188A4u, gt::game::st_08B18088::func_08B188A4, gt::ReturnKind::Word);
GT_DECOMP(0x08B18998u, gt::game::st_08B18088::func_08B18998, gt::ReturnKind::Word);
GT_DECOMP(0x08B18B98u, gt::game::st_08B18088::func_08B18B98, gt::ReturnKind::Word);
GT_DECOMP(0x08B18DC4u, gt::game::st_08B18088::func_08B18DC4, gt::ReturnKind::Word);
GT_DECOMP(0x08B18E40u, gt::game::st_08B18088::func_08B18E40, gt::ReturnKind::Word);
GT_DECOMP(0x08B18F18u, gt::game::st_08B18088::func_08B18F18, gt::ReturnKind::Word);
GT_DECOMP(0x08B18FA8u, gt::game::st_08B18088::func_08B18FA8, gt::ReturnKind::Word);
GT_DECOMP(0x08B1935Cu, gt::game::st_08B18088::func_08B1935C, gt::ReturnKind::Word);
GT_DECOMP(0x08B19DBCu, gt::game::st_08B18088::func_08B19DBC, gt::ReturnKind::Word);
