// 0x08B26EB8: synthetic-shape verified draft (equiv drafts, fixed against the asm). See config/synth_shapes.txt for the shapes.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"
#include <cstdint>
#include <initializer_list>
#include <bit>

namespace gt::game {
namespace big_08B26EB8 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// v0 / v1 / f0 of the callee are what the next instruction sees, as after the original's `jal`.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}
s32 signed_byte(Runtime &rt, u32 a) { return static_cast<std::int8_t>(rt.memory().load8(a)); }
s32 signed_half(Runtime &rt, u32 a) { return static_cast<std::int16_t>(rt.memory().load16(a)); }
u32 half(Runtime &rt, u32 a) { return rt.memory().load16(a); }
void put_half(Runtime &rt, u32 a, u32 v) { rt.memory().store16(a, static_cast<std::uint16_t>(v)); }

// 0x08B26EB8 (a0 = pool of 16-byte nodes, a1 = order, a2 = size): takes the order's block, splits it down while the
// size needs it, then relinks the first `order` lists sorted by (log, rank) and writes each node's path bits.
// v0 = the last rank seen (-1 when nothing was built).
void func_08B26EB8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const s32 order = static_cast<s32>(ctx.gpr[5]);
    const u32 size = ctx.gpr[6];
    GuestFrame frame(ctx, 0x40u);
    put(rt, frame.at(0x0u), size);
    s32 block = static_cast<s32>(call(rt, ctx, 0x08B26D94u, {self, static_cast<u32>(order)}));
    if (block < 0) {
        put_half(rt, self + 0xEu, 1u);
        put_half(rt, self + 0xCu, 0u);
        ctx.gpr[2] = 0xFFFFFFFFu;
        return;
    }
    for (;;) {
        u32 list = self + (static_cast<u32>(block) << 4);
        s32 next = signed_half(rt, list + 6u);
        if (next >= 0) {
            u32 node = self + (static_cast<u32>(order) << 4);
            s32 level = order;
            s32 following;
            do {
                call(rt, ctx, 0x08B26C84u, {node, 0xFFFFFFFFu});
                const u32 taken = self + (static_cast<u32>(next) << 4);
                const u32 offset = word(rt, list);
                const u32 length = word(rt, taken);
                const s32 link = signed_half(rt, taken + 6u);
                put_half(rt, node + 8u, static_cast<u32>(next));
                const u32 old_level = static_cast<u32>(level);
                put_half(rt, list + 6u, 0xFFFFFFFFu);
                following = static_cast<s32>(static_cast<u32>(level) + 1u);
                put_half(rt, node + 0xAu, static_cast<u32>(block));
                level = following;
                put(rt, node, offset + length);
                node += 0x10u;
                put_half(rt, taken + 6u, 0xFFFFFFFFu);
                block = static_cast<s32>(call(rt, ctx, 0x08B26D0Cu, {self, static_cast<u32>(link), old_level}));
                list = self + (static_cast<u32>(block) << 4);
                next = signed_half(rt, list + 6u);
            } while (next >= 0);
            if (order != following) {
                const u32 needed = call(rt, ctx, 0x08B26E14u, {self, static_cast<u32>(block), 0u});
                const u32 wanted = word(rt, frame.at(0x0u));
                ctx.gpr[3] = wanted;
                if (wanted < needed) {
                    block = static_cast<s32>(call(rt, ctx, 0x08B26D94u, {self, static_cast<u32>(order)}));
                    u32 sum = word(rt, (static_cast<u32>(block) << 4) + self);
                    ctx.gpr[3] = sum;
                    if (block >= 0) {
                        s32 walk = block;
                        do {
                            const u32 entry = self + (static_cast<u32>(walk) << 4);
                            const u32 value = word(rt, entry);
                            walk = signed_half(rt, entry + 6u);
                            put(rt, entry, (sum + value) >> 1);
                            sum = value;
                        } while (walk >= 0);
                        ctx.gpr[3] = sum;
                    }
                    continue;
                }
                break;
            }
        }
        put_half(rt, list + 0xEu, 1u);
        break;
    }

    if (order <= 0) {
        ctx.gpr[2] = 0xFFFFFFFFu;
        return;
    }
    u32 leaf = self;
    s32 head = -1;
    s32 item = 0;
    do {
        const u32 weight = half(rt, leaf + 0xEu);
        if (weight != 0u) {
            s32 previous = -1;
            s32 current = head;
            if (head >= 0) {
                const s32 rank = signed_half(rt, leaf + 4u);
                while (current >= 0) {
                    const u32 entry = self + (static_cast<u32>(current) << 4);
                    const u32 other = half(rt, entry + 0xEu);
                    if (weight < other) break;
                    if (weight == other && rank < signed_half(rt, entry + 4u)) break;
                    previous = current;
                    current = signed_half(rt, entry + 6u);
                }
            }
            if (previous >= 0) {
                put_half(rt, (static_cast<u32>(previous) << 4) + self + 6u, static_cast<u32>(item));
            } else {
                head = item;
            }
            put_half(rt, leaf + 6u, static_cast<u32>(current));
        }
        ++item;
        leaf += 0x10u;
    } while (order != item);

    if (head < 0) {
        ctx.gpr[2] = 0xFFFFFFFFu;
        return;
    }
    const u32 root = self + (static_cast<u32>(head) << 4);
    const u32 root_length = half(rt, root + 0xEu);
    s32 best = signed_half(rt, root + 4u);
    s32 next = signed_half(rt, root + 6u);
    u32 bit = 1u << ((root_length - 1u) & 31u);
    ctx.gpr[3] = 0xFFFFFFFFu;
    if (best < -1) best = -1;
    put_half(rt, root + 0xCu, 0u);
    u32 code = 0u;
    while (next >= 0) {
        while ((code & bit) != 0u) {
            code ^= bit;
            bit >>= 1;
        }
        code ^= bit;
        const u32 entry = self + (static_cast<u32>(next) << 4);
        const u32 length = half(rt, entry + 0xEu);
        const s32 rank = signed_half(rt, entry + 4u);
        next = signed_half(rt, entry + 6u);
        bit = 1u << ((length - 1u) & 31u);
        if (best < rank) best = rank;
        put_half(rt, entry + 0xCu, code);
        ctx.gpr[3] = entry;
    }
    ctx.gpr[2] = static_cast<u32>(best);
}

} // namespace
} // namespace big_08B26EB8
} // namespace gt::game

GT_DECOMP(0x08B26EB8u, gt::game::big_08B26EB8::func_08B26EB8, gt::ReturnKind::Word);
