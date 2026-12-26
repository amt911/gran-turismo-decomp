// Main-session batch 1592 (drafted, unverified; structured C from tools.disasm).
// Functions: 088D2DE0 (angle wrap), 089202E4, 08A9CC80, 08AA2E28, 08BE78E8, 08998560, 08875234, 08A8C72C, 08A8C828, 08A6397C.
// Skipped this pass (not drafted): 08A7E4F0/08A7E5E8 (tree copy), 08B1C590, 089E67FC, 089DCD6C, 0881CAEC, 089841D0,
// and the seven guarded-static chains 08B9363C/08B95B58/08B95D48/08B96C44/08B980D0/08BA4064/08BA6A68.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_1592 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// A guest call with float arguments ($f12-$f15 in order) as well; keeps v1 and f0 like the call above.
GuestResult call_floats(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                        std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

// The callee-saved registers s0-s7 (the body keeps them; a nested callee sees the caller's values).
struct SavedCalleeSaved {
    AllegrexContext &ctx;
    u32 saved[8];
    explicit SavedCalleeSaved(AllegrexContext &c) : ctx(c) {
        for (unsigned i = 0u; i < 8u; ++i) saved[i] = c.gpr[16u + i];
    }
    ~SavedCalleeSaved() {
        for (unsigned i = 0u; i < 8u; ++i) ctx.gpr[16u + i] = saved[i];
    }
};

// f20 and f21 as the asm saves them (088D... 089202E4 spills both).
struct SavedFloats {
    AllegrexContext &ctx;
    float f20;
    float f21;
    explicit SavedFloats(AllegrexContext &c) : ctx(c), f20(c.fpr[20]), f21(c.fpr[21]) {}
    ~SavedFloats() {
        ctx.fpr[20] = f20;
        ctx.fpr[21] = f21;
    }
};

// The asm's `ins target, source, pos, size`: the low `size` bits of source go to [pos, pos+size) of target.
u32 insert_bits(u32 target, u32 source, unsigned pos, unsigned size) {
    const u32 mask = ((1u << size) - 1u) << pos;
    return (target & ~mask) | ((source << pos) & mask);
}

float bits_float(u32 bits) { return std::bit_cast<float>(bits); }

// 0x089202E4 (a0 = self): f21 = (first * -pi) * 0.5 when vtable[0x1C] of the object at self+8 returns non-zero (first = the
// float that vtable[0x30] returned); the flag byte at self+0x10 follows vtable[0x28]; the float at self+0xC then wins over
// f21 when that byte is set, and f21 = 0 when the global byte 0x08CF28A0 is set. f0 = f21.

// 0x08875234 (a0 = self): releases the refcounted entries of the table at base+0x830 (walking down from base+0x858): each
// entry's count at +4 drops, and on reaching zero its vtable slot +8 runs, then the count at +8 drops with slot +0xC. Then
// 0x0887BEB0, 0x08AD0574 and 0x08AD0700 run, and base goes to the tail call 0x08B64654.

// Shared body of 0x08A8C72C (holder at self+0x34) and 0x08A8C828 (holder at self+0x3C): for each element of the array between
// the table's bounds, 0x08A65A54(arg, element) and 0x08A8C5D0(self, *element, that result); then the node at the holder's
// +4 is freed with 0x08B5C094, 0x08C2AA40, 0x08A5BC54 (the range, when the begin is non-null), 0x08A69D68 and 0x08A5BC54.
void collect_members(Runtime &rt, AllegrexContext &ctx, u32 holder_offset) {
    const u32 self = ctx.gpr[4];
    const u32 arg = ctx.gpr[5];
    SavedCalleeSaved saved(ctx);
    GuestFrame frame(ctx, 0x30u);
    const u32 holder = self + holder_offset;
    const u32 table = word(rt, holder + 4u) + 0xCu;
    for (u32 i = 0;;) {
        const u32 first = word(rt, table);
        const u32 last = word(rt, table + 4u);
        const u32 count = static_cast<u32>(static_cast<s32>(last - first) >> 2);
        const bool more = i < count;
        const u32 element = first + (i << 2);
        i += 1u;
        if (!more) {
            break;
        }
        const u32 result = call(rt, ctx, 0x08A65A54u, {arg, element});
        call(rt, ctx, 0x08A8C5D0u, {self, word(rt, element), result});
    }
    const u32 node = word(rt, holder + 4u);
    call(rt, ctx, 0x08B5C094u, {node});
    call(rt, ctx, 0x08C2AA40u, {word(rt, node + 0xCu), word(rt, node + 0x10u), frame.at(0u)});
    const u32 begin = word(rt, node + 0xCu);
    if (begin != 0u) {
        const u32 end = word(rt, node + 0x14u);
        const u32 span = static_cast<u32>(static_cast<s32>(end - begin) >> 2);
        call(rt, ctx, 0x08A5BC54u, {begin, span << 2, 4u});
    }
    call(rt, ctx, 0x08A69D68u, {node + 8u});
    call(rt, ctx, 0x08A5BC54u, {node, 0x18u, 4u});
}


// 0x08A6397C (a0 = self): stores the vtable 0x08CCB980, then while the array at self+0x24 is not empty, the last element's
// vtable slots +0xC and +4 run and the end pointer steps back by 4. Then 0x08A72B94(self+0x3C-word, self), 0x08A5B9EC on
// self+0x54 and self+0x4C, 0x08C1FBC4 over the array, 0x08A5BC54 on the array (when begin is non-null), 0x08A5B930 on the
// word at +0x1C (when non-null), and 0x08A780B0(self).

} // namespace
} // namespace new_batch_main_1592
} // namespace gt::game

#define NEW1592(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_1592::name, gt::ReturnKind::kind)
