// 0x089E8408 (a0 = self, a1 = flag, a2 = width, a3 = height), rewritten from the asm. Resizes the double-buffered
// element vectors at self + 0x160 + 12 * selector + 8 (selector = self[0x180], begin at +0, end at +4) to width *
// height elements: when the active vector already has that size v0 = the record base and nothing else happens.
// Otherwise (under the kernel mutex 0x08CF5734) the other vector is shrunk (0x08C028F0) or grown with fresh
// shared elements (0x08C02A4C), its elements are overwritten from the active vector (0x08A5BAD8) or created
// (0x08A5BC20 + 0x08A1A720 + 0x08A5BAB8), the selector flips under the second mutex 0x08CF575C, and with a flag a
// map entry is registered (0x089B9E60 key, 0x08BF9104 / 0x08BF99BC lookup / insert, a 12-byte block from 0x08B62344,
// 0x089A9314, 0x089FD82C). The old vector's surplus elements are then released (0x08969178 / 0x08969188 / 0x089BA4D8 /
// 0x089BA6CC). v0 is the last unlock's.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_089E8408 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

constexpr u32 kMutexA = 0x08CF5734u;
constexpr u32 kMutexB = 0x08CF575Cu;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

// The vector record of buffer `selector`: (self + 12 * selector + 0x160).
u32 record_of(u32 self, u32 selector) { return self + selector * 12u + 0x160u; }

void func_089E8408(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 flag = ctx.gpr[5];
    const u32 width = ctx.gpr[6];
    const u32 height = ctx.gpr[7];
    const u32 count = width * height;
    GuestFrame frame(ctx, 0x90u);

    const u32 record = record_of(self, word(rt, self + 0x180u));
    const u32 current = record + 8u;
    put(rt, frame.at(0x48u), width);
    put(rt, frame.at(0x4Cu), height);
    put(rt, frame.at(0x44u), current);
    const u32 old_size = static_cast<u32>(static_cast<s32>(word(rt, current + 4u) - word(rt, current)) >> 2);
    put(rt, frame.at(0x40u), old_size);
    if (count == old_size) {
        ctx.gpr[2] = record;
        ctx.gpr[3] = old_size;
        return;
    }

    call(rt, ctx, 0x08B344E0u, {kMutexA});
    const u32 other = record_of(self, 1u - word(rt, self + 0x180u)) + 8u;
    const u32 fresh = call(rt, ctx, 0x08A5BC20u, {0x24u, 4u});
    call(rt, ctx, 0x08A1A720u, {fresh});
    put(rt, frame.at(8u), fresh);
    call(rt, ctx, 0x08A5BAB8u, {frame.at(0xCu), frame.at(8u)});
    const u32 other_begin = word(rt, other);
    const u32 other_end = word(rt, other + 4u);
    const u32 other_size = static_cast<u32>(static_cast<s32>(other_end - other_begin) >> 2);
    if (count < other_size) {
        put(rt, frame.at(0x50u), count << 2);
        call(rt, ctx, 0x08C028F0u, {other, other_begin + (count << 2), other_end});  // a2 = the end the asm loaded
    } else {
        call(rt, ctx, 0x08C02A4Cu, {other, other_end, count - other_size, frame.at(0xCu)});
        put(rt, frame.at(0x50u), count << 2);
    }
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0xCu)});

    if (static_cast<s32>(count) > 0) {
        u32 offset = 0u;
        for (u32 index = 0; index != count; ++index, offset += 4u) {
            if (static_cast<s32>(index) < static_cast<s32>(word(rt, frame.at(0x40u)))) {
                const u32 destination = offset + word(rt, other);
                const u32 source = offset + word(rt, word(rt, frame.at(0x44u)));
                if (destination != source) call(rt, ctx, 0x08A5BAD8u, {destination, word(rt, source)});
            } else {
                const u32 begin = word(rt, other);
                const u32 element = call(rt, ctx, 0x08A5BC20u, {0x24u, 4u});
                call(rt, ctx, 0x08A1A720u, {element});
                put(rt, frame.at(4u), element);
                const u32 destination = offset + begin;
                call(rt, ctx, 0x08A5BAB8u, {frame.at(0x14u), frame.at(4u)});
                if (destination != frame.at(0x14u)) call(rt, ctx, 0x08A5BAD8u, {destination, word(rt, frame.at(0x14u))});
                call(rt, ctx, 0x08A5B9ECu, {frame.at(0x14u)});
            }
        }
    }

    call(rt, ctx, 0x08B344E0u, {kMutexB});
    const u32 mark = word(rt, self + 0x19Cu);
    put(rt, self + 0x180u, 1u - word(rt, self + 0x180u));
    call(rt, ctx, 0x089E7C4Cu, {self, mark});
    put(rt, self + 0x1A8u, 0xFFFFFFFFu);
    if (flag != 0u) {
        put(rt, frame.at(0x20u), 0x08CCFD88u);
        put(rt, frame.at(0x38u), 0u);
        put(rt, frame.at(0x28u), 0u);
        put(rt, frame.at(0x2Cu), 0u);
        put(rt, frame.at(0x30u), frame.at(0x28u));
        put(rt, frame.at(0x34u), frame.at(0x28u));
        const u32 key = call(rt, ctx, 0x089B9E60u);
        put(rt, frame.at(0u), key);
        const u32 node = call(rt, ctx, 0x08BF9104u, {frame.at(0x24u), frame.at(0u)});
        u32 entry = node;
        if (node == frame.at(0x28u) || word(rt, frame.at(0u)) < word(rt, node + 0x10u)) {
            put(rt, frame.at(0x18u), word(rt, frame.at(0u)));
            put(rt, frame.at(0x1Cu), 0u);
            entry = call(rt, ctx, 0x08BF99BCu, {frame.at(0x24u), node, frame.at(0x18u)});
        }
        const u32 block = call(rt, ctx, 0x08B62344u, {0xCu});
        put(rt, block, 0x08CCF8F8u);
        put(rt, block + 4u, 0x08C096B0u);
        put(rt, block + 8u, 0u);
        put(rt, entry + 0x14u, block);
        put(rt, frame.at(0x20u), 0x08CCF8E8u);
        put(rt, frame.at(0x3Cu), self);
        call(rt, ctx, 0x089A9314u, {flag, frame.at(0x20u)});
        put(rt, frame.at(0x20u), 0x08CCF8E8u);
        call(rt, ctx, 0x089FD82Cu, {frame.at(0x20u)});
    }
    put(rt, self + 0x154u, word(rt, frame.at(0x48u)));
    put(rt, self + 0x158u, word(rt, frame.at(0x4Cu)));
    u32 offset = word(rt, frame.at(0x50u));
    call(rt, ctx, 0x08B3457Cu, {kMutexB});
    call(rt, ctx, 0x08B1C47Cu);

    const u32 surplus = record_of(self, 1u - word(rt, self + 0x180u)) + 8u;
    for (u32 index = count;
         index < static_cast<u32>(static_cast<s32>(word(rt, surplus + 4u) - word(rt, surplus)) >> 2);
         ++index, offset += 4u) {
        u32 element = word(rt, offset + word(rt, surplus));
        if (element == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA7A64u});
        call(rt, ctx, 0x08969178u, {frame.at(0x20u), element + 0xCu});
        element = word(rt, offset + word(rt, surplus));
        if (element == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA7A64u});
        element += 0xCu;
        call(rt, ctx, 0x08969188u, {frame.at(0x10u), 0x08CF6ED8u});
        if (element != frame.at(0x10u)) call(rt, ctx, 0x08A5BAD8u, {element, word(rt, frame.at(0x10u))});
        call(rt, ctx, 0x08A5B9ECu, {frame.at(0x10u)});
        u32 holder = word(rt, frame.at(0x20u));
        if (holder != 0u) {
            if (flag != 0u) {
                call(rt, ctx, 0x089BA4D8u, {holder, flag});
                holder = word(rt, frame.at(0x20u));
            }
            if (holder == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA7A08u});
            call(rt, ctx, 0x089BA6CCu, {holder, 0u});
        }
        call(rt, ctx, 0x08A5B9ECu, {frame.at(0x20u)});
    }
    call(rt, ctx, 0x08B3457Cu, {kMutexA});
}

} // namespace
} // namespace big_089E8408
} // namespace gt::game

GT_DECOMP(0x089E8408u, gt::game::big_089E8408::func_089E8408, gt::ReturnKind::Word);
