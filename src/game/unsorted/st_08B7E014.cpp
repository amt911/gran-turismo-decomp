// Structured rewrites of functions from 08B7E014 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B7E014 {

using namespace gt::game::structured;

// Multiplies the count words of the growable array `record` (count +0x10, capacity +8, data +0x14) by `multiplier` with a
// carry `carry` through the 16-bit halves; a nonzero final carry is appended (growing via 0x08B82260 / memcpy / 0x08B82318).
// `owner` is the allocator object. Returns the array (its new block after a growth).
void func_08B81378(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    u32 record = argument(ctx, 1);
    const u32 multiplier = argument(ctx, 2);
    u32 carry = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    const Saved saved(rt, ctx, frame, {{20u, 0x10u}, {19u, 0xCu}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0x14u}, {16u, 0x0u}});
    const u32 count = word(rt, record + 0x10u);
    u32 data = record + 0x14u;
    u32 index = 0u;
    bool more;
    do {
        const u32 element = word(rt, data);
        index += 1u;
        more = signed_of(index) < signed_of(count);
        const u64 low_product = static_cast<u64>(carry) + static_cast<u64>(element & 0xFFFFu) * multiplier;
        const u32 low_part = static_cast<u32>(low_product);
        const u64 high_product_sum = static_cast<u64>(low_part >> 16) + static_cast<u64>(element >> 16) * multiplier;
        const u32 product = static_cast<u32>(high_product_sum);
        put(rt, data, (product << 16) + (low_part & 0xFFFFu));
        carry = product >> 16;
        data += 4u;
    } while (more);
    if (carry != 0u) {
        if (!(static_cast<s32>(count) < static_cast<s32>(word(rt, record + 8u)))) {
            const u32 block = call(rt, ctx, 0x08B82260u, {owner, word(rt, record + 4u) + 1u});
            call(rt, ctx, 0x08B79A88u, {block + 0xCu, record + 0xCu, word(rt, record + 0x10u) * 4u + 8u});
            call(rt, ctx, 0x08B82318u, {owner, record});
            record = block;
        }
        put(rt, record + count * 4u + 0x14u, carry);
        put(rt, record + 0x10u, count + 1u);
    }
    give(ctx, record);
}

// In state 3: resets eight entries, frees the handle and moves to state 1; answers 0 on success, 0x80440004 otherwise.
void func_08B826A0(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    if (word(rt, 0x08D72E4Cu) != 3u) {
        give(ctx, 0x80440004u);
        return;
    }
    for (u32 index = 0u; index < 8u; ++index) call(rt, ctx, 0x08B82DD4u, {index});
    const u32 handle = word(rt, 0x08D740E8u);
    put(rt, 0x08D72E50u, 1u);
    call(rt, ctx, 0x08C7A9A0u, {handle, 1u});
    call(rt, ctx, 0x08C7A9D8u, {word(rt, 0x08D740D4u), 0u});
    call(rt, ctx, 0x08C7AAA0u, {word(rt, 0x08D740D4u)});
    const u32 last = word(rt, 0x08D740E8u);
    put(rt, 0x08D72E50u, 0u);
    put(rt, 0x08D72E4Cu, 1u);
    call(rt, ctx, 0x08C7A9C8u, {last});
    put(rt, 0x08D740E8u, 0xFFFFFFFFu);
    give(ctx, 0u);
}

// Stores an 8-entry record (index 0..7, 0x40 bytes each, table 0x08D73CD4) from two pointers (or one shared handle when
// flags & 0x400) and flags; answers a 0x8044000x status on failure, 0 after writing the record.
void func_08B82764(Runtime &rt, AllegrexContext &ctx) {
    const u32 index = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    const u32 flags = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    if (index >= 8u) {
        give(ctx, 0x80440005u);
        return;
    }
    if (second > 0x01800000u) {
        give(ctx, 0x80440007u);
        return;
    }
    give(ctx, 0x80440000u);
    // The callee gets the failed range test (0) and the status prefix left in the second and third argument registers.
    if (call(rt, ctx, 0x08B82B28u, {index, 0u, 0x80440000u, flags}) != 0u) {
        give(ctx, 0x80440009u);
        return;
    }
    const bool shared = (flags & 0x400u) != 0u;
    if (shared ? first != 0u : first == 0u) {
        give(ctx, 0x80440006u);
        return;
    }
    if (shared ? second != 0u : second == 0u) {
        give(ctx, 0x80440007u);
        return;
    }
    const u32 record = 0x08D73CD4u + index * 0x40u;
    put(rt, record + 0x00u, shared ? 0u : first);
    put(rt, record + 0x04u, shared ? 0u : second);
    put(rt, record + 0x08u, 0x1000u);
    put(rt, record + 0x0Cu, 0x1000u);
    put(rt, record + 0x10u, 0u);
    put(rt, record + 0x14u, 0u);
    put(rt, record + 0x18u, flags);
    put(rt, record + 0x1Cu, 0u);
    put(rt, record + 0x20u, 0u);
    put(rt, record + 0x24u, 0u);
    put(rt, record + 0x28u, 0u);
    put(rt, record + 0x2Cu, 0u);
    put16(rt, record + 0x30u, 0u);
    put16(rt, record + 0x32u, 0u);
    put(rt, record + 0x38u, 0x70u);
    put(rt, record + 0x3Cu, 0u);
    give(ctx, 0u);
}

} // namespace st_08B7E014
} // namespace gt::game

GT_DECOMP(0x08B81378u, gt::game::st_08B7E014::func_08B81378, gt::ReturnKind::Word);
GT_DECOMP(0x08B826A0u, gt::game::st_08B7E014::func_08B826A0, gt::ReturnKind::Word);
GT_DECOMP(0x08B82764u, gt::game::st_08B7E014::func_08B82764, gt::ReturnKind::Word);
