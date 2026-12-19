// Big function 0x08B3EE94 (a0 = the table, a1 = a pointer to the 16-bit key to insert): the insertion into a small
// table of at most four ordered slots. The table holds slot pointers at +0x00..+0x0C (one node pointer each), the
// keys at +0x10..+0x1C (words), the "in use" flags at +0x20..+0x23 (bytes), the number of slots in play at +0x24,
// a running count at +0x28 and the node pool at +0x2C.
//   * a 12-byte node {key pointer, previous, next} is taken from the pool (0x08B2CB18(pool, 0xC, 0x10)) and
//     filled with the key pointer and two nulls;
//   * a slot already used with this key and holding a node ends the function; otherwise the first free slot
//     (flag clear) takes the key and the node, its flag is set and the running count goes up (-1 when every slot
//     is used: the stores then land just below the table, as the original's do);
//   * the node is linked into the chain of the used slots: the nearest used slot below becomes its previous
//     (that node's next is the new node), the nearest used one above its next (that node's previous is the new
//     node). The limit is re-read after the stores, as the original does.
// No result (v0 is whatever the last instruction left).

#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08B3EE94 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

u32 byte_u(Runtime &rt, u32 address) { return rt.memory().load8(address); }
u32 half_u(Runtime &rt, u32 address) { return rt.memory().load16(address); }
s32 signed_byte(Runtime &rt, u32 address) { return static_cast<std::int8_t>(rt.memory().load8(address)); }
void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
void put16(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }

constexpr u32 kPoolAllocate = 0x08B2CB18u;

// A guest `jal` with its argument registers set as the original sets them before the `jal`.
u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, address, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

void func_08B3EE94(Runtime &rt, AllegrexContext &ctx) {
    const u32 table = ctx.gpr[4];
    const u32 key_pointer = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    const auto slot = [&](s32 index) { return table + static_cast<u32>(index) * 4u; };
    const auto flag = [&](s32 index) { return table + 0x20u + static_cast<u32>(index); };

    const u32 key = half_u(rt, key_pointer);  // read in the `jal`'s delay slot, before the call
    const u32 node = call_set(rt, ctx, kPoolAllocate, {word(rt, table + 0x2Cu), 0xCu, 0x10u});
    if (node != 0u) {
        put(rt, node, key_pointer);
        put(rt, node + 4u, 0u);
        put(rt, node + 8u, 0u);
    }

    // The slot to take: the first free one, unless a slot with this key already holds a node.
    s32 chosen = -1;
    const s32 limit = static_cast<s32>(word(rt, table + 0x24u));
    if (limit != 0) {
        for (s32 index = 0; index != limit; ++index) {
            if (byte_u(rt, flag(index)) == 0u) continue;
            if (word(rt, slot(index) + 0x10u) != key) continue;
            if (word(rt, slot(index)) != 0u) return;
            break;  // a matching key without a node: the free-slot scan below
        }
        for (s32 index = 0; index != limit; ++index) {
            if (byte_u(rt, flag(index)) == 0u) {
                chosen = index;
                put8(rt, flag(index), 1u);
                break;
            }
        }
    }

    const u32 count = word(rt, table + 0x28u) + 1u;
    put(rt, slot(chosen) + 0x10u, key);
    put(rt, table + 0x28u, count);
    put(rt, slot(chosen), node);
    put(rt, node + 4u, 0u);

    // The nearest used slot below becomes the previous node.
    if (chosen > 0) {
        const s32 limit_now = static_cast<s32>(word(rt, table + 0x24u));
        for (s32 step = 0; step != chosen; ++step) {
            const s32 index = chosen - 1 - step;
            if (index >= limit_now) continue;
            if (byte_u(rt, flag(index)) == 0u) continue;
            const u32 previous = word(rt, slot(index));
            if (previous == 0u) continue;
            put(rt, previous + 8u, node);
            put(rt, node + 4u, previous);
            break;
        }
    }
    put(rt, node + 8u, 0u);

    // The nearest used slot above becomes the next node.
    if (static_cast<u32>(chosen + 1) < 4u) {
        const s32 limit_now = static_cast<s32>(word(rt, table + 0x24u));
        for (s32 index = chosen + 1; index != 4; ++index) {
            if (index >= limit_now || index < 0) continue;
            if (byte_u(rt, flag(index)) == 0u) continue;
            const u32 next = word(rt, slot(index));
            if (next == 0u) continue;
            put(rt, next + 4u, node);
            put(rt, node + 8u, next);
            break;
        }
    }
}

} // namespace
} // namespace big_08B3EE94
} // namespace gt::game

GT_DECOMP(0x08B3EE94u, gt::game::big_08B3EE94::func_08B3EE94, gt::ReturnKind::Void);
