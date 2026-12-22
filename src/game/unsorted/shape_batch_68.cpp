// shape_batch_68: one function per code shape that had no decompiled sibling (tools.function_list added them on 2026-12-22). Written from the asm;
// the siblings that differ only in constants are written by tools.family_clone from these bodies.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace shape_batch_68 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call that leaves v0 (and v1) as the callee did.
[[maybe_unused]] u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    return result.v0;
}

// 0x08A5AB64 (a0 = obj, a1 = frame, a2 = slot): walks the chain in obj+0x38 while slot+0 is null (index slot+0x3C);
// otherwise, when slot+0 virtual +0x78 is true, copies slot->virtual+0x7C() clamped to obj+0x3C entries via virtual +0x84.
void func_08A5AB64(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 frame = ctx.gpr[5];
    const u32 slot = ctx.gpr[6];
    GuestFrame gframe(ctx, 0x40u);
    if (word(rt, slot) == 0u) {
        if (word(rt, self + 0x3Cu) == 0u) return;
        u32 index = 0u;
        do {
            u32 entry = word(rt, self + 0x38u);
            if (entry == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CAFB04u});
            u32 vtable = word(rt, entry);
            u32 n = call_indirect(rt, ctx, word(rt, vtable + 0x120u), {entry});
            const u32 scaled = index * n;
            index = index + 1u;
            u32 ptr = word(rt, frame + 0x1Cu);
            if (ptr == 0u) {
                u32 list = word(rt, frame + 0x18u);
                if (list == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CAFB0Cu});
                ptr = word(rt, list + 0x0Cu);
            }
            const u32 a3 = ptr + scaled;
            call(rt, ctx, 0x08A57B54u, {gframe.at(4), self + 0x38u, frame + 0x18u, a3});
            u32 item = word(rt, gframe.at(4));
            if (item == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CAFBB4u});
            call(rt, ctx, 0x08A56824u, {item, slot});
            call(rt, ctx, 0x08A5B9ECu, {gframe.at(4)});
        } while (index < word(rt, self + 0x3Cu));
        return;
    }
    u32 vtable = word(rt, word(rt, slot));
    if (call_indirect(rt, ctx, word(rt, vtable + 0x78u), {word(rt, slot)}) == 0u) return;
    u32 item = word(rt, slot);
    if (item == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CAFB14u});
    vtable = word(rt, item);
    u32 count = call_indirect(rt, ctx, word(rt, vtable + 0x7Cu), {item});
    const u32 limit = word(rt, self + 0x3Cu);
    if (limit < count) count = limit;
    if (count == 0u) return;
    for (u32 i = 0u; i != count; ++i) {
        u32 src = word(rt, slot);
        if (src == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CAFB14u});
        u32 svt = word(rt, src);
        call_indirect(rt, ctx, word(rt, svt + 0x84u), {gframe.at(0), src, i});
        call(rt, ctx, 0x08A5670Cu, {frame, i, gframe.at(0)});
        call(rt, ctx, 0x08A5B9ECu, {gframe.at(0)});
    }
}

// 0x08A6E5B0 (a0 = out, a1 = a, a2 = count, a3 = b): compares two sequences obtained by virtual +0x0C into the frame;
// stores whether the shorter prefix matches into out as a string (0x08A97A6C), releasing temporaries.
void func_08A6E5B0(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    const u32 a = ctx.gpr[5];
    const s32 count = static_cast<s32>(ctx.gpr[6]);
    const u32 b = ctx.gpr[7];
    GuestFrame gframe(ctx, 0x40u);
    u32 flag = 0u;
    if (count > 0) {
        u32 x = word(rt, a);
        if (x == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB06B8u});
        call_indirect(rt, ctx, word(rt, word(rt, x) + 0x0Cu), {gframe.at(8), x});
        u32 y = word(rt, b);
        if (y == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB06B8u});
        call_indirect(rt, ctx, word(rt, word(rt, y) + 0x0Cu), {gframe.at(0x0Cu), y});
        u32 p1 = word(rt, gframe.at(0x0Cu));
        u32 n1 = word(rt, p1 - 0x0Cu);
        if (n1 == 0u) {
            flag = 1u;
        } else {
            u32 p2 = word(rt, gframe.at(8));
            u32 n2 = word(rt, p2 - 0x0Cu);
            if (n2 == 0u) {
                flag = 0u;
            } else if (static_cast<s32>(n2) < static_cast<s32>(n1)) {
                flag = (static_cast<s32>(n1) <= 0) ? 1u : 0u;
            } else {
                u32 i = 0u;
                s32 off2 = static_cast<s32>(n2) - 1;
                s32 off1 = static_cast<s32>(n1) - 1;
                for (;;) {
                    u32 w = word(rt, p2 - 4);
                    i += 1u;
                    if (static_cast<s32>(w) >= 0) {
                        call(rt, ctx, 0x08B88FF8u, {gframe.at(8)});
                        p1 = word(rt, gframe.at(0x0Cu));
                        p2 = word(rt, gframe.at(8));
                    }
                    u32 w2 = word(rt, p1 - 4);
                    const s32 ch1 = static_cast<std::int8_t>(rt.memory().load8(p2 + off2));
                    off2 -= 1;
                    if (static_cast<s32>(w2) >= 0) {
                        call(rt, ctx, 0x08B88FF8u, {gframe.at(0x0Cu)});
                        p1 = word(rt, gframe.at(0x0Cu));
                    }
                    const s32 ch2 = static_cast<std::int8_t>(rt.memory().load8(p1 + off1));
                    off1 -= 1;
                    if (ch1 != ch2) { flag = 0u; break; }
                    if (n1 == i) { flag = 1u; break; }
                    p2 = word(rt, gframe.at(8));
                }
            }
        }
        const u32 p1b = word(rt, gframe.at(0x0Cu));
        if (p1b - 0x0Cu != 0x08D74FD0u) {
            if (call(rt, ctx, 0x08B60804u, {p1b - 4, 0xFFFFFFFFu}) <= 0) call(rt, ctx, 0x08B8542Cu, {p1b - 0x0Cu, gframe.at(1)});
        }
        const u32 p2b = word(rt, gframe.at(8));
        if (p2b - 0x0Cu != 0x08D74FD0u) {
            if (call(rt, ctx, 0x08B60804u, {p2b - 4, 0xFFFFFFFFu}) <= 0) call(rt, ctx, 0x08B8542Cu, {p2b - 0x0Cu, gframe.at(0)});
        }
    }
    call(rt, ctx, 0x08A97A6Cu, {gframe.at(4), flag});
    if (out != gframe.at(4)) call(rt, ctx, 0x08A5BAD8u, {out, word(rt, gframe.at(4))});
    call(rt, ctx, 0x08A5B9ECu, {gframe.at(4)});
}

} // namespace
} // namespace shape_batch_68
} // namespace gt::game

#define SHAPE68(address, name, kind) GT_DECOMP(address, gt::game::shape_batch_68::name, gt::ReturnKind::kind)
SHAPE68(0x08A5AB64u, func_08A5AB64, Word);
SHAPE68(0x08A6E5B0u, func_08A6E5B0, Void);
