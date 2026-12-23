// shape_batch_39: one function per code shape that had no decompiled sibling (tools.function_list added them on 2026-12-22). Written from the asm;
// the siblings that differ only in constants are written by tools.family_clone from these bodies.
#include "gt/fpu.hpp"
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace shape_batch_39 {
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
} // namespace

// Scales three floats of a column (stride 3 words) by f12.
void func_08B4D5B8(Runtime &rt, AllegrexContext &ctx) {
    const u32 base = ctx.gpr[4];
    const u32 index = ctx.gpr[5];
    const float scale = ctx.fpr[12];
    const u32 first = base + index * 4u;
    const u32 second = base + (index + 3u) * 4u;
    const u32 third = base + (index + 6u) * 4u;
    put_float(rt, first, psp_mul(float_at(rt, first), scale));
    put_float(rt, second, psp_mul(scale, float_at(rt, second)));
    put_float(rt, third, psp_mul(scale, float_at(rt, third)));
    ctx.gpr[2] = second;
}

// Returns the pair at a0 (v0, v1); the original has a special case for one sentinel that yields the same values.
void func_08B8C5DC(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    u32 first = word(rt, ctx.gpr[4]);
    u32 second = word(rt, ctx.gpr[4] + 4u);
    if (first == 0x08B867ACu && second == 0u) {
        first = 0x08B867ACu;
        second = 0u;
    }
    ctx.gpr[2] = first;
    ctx.gpr[3] = second;
}
// func_08B8C5DC with other constants:
void func_08BE92AC(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    u32 first = word(rt, ctx.gpr[4]);
    u32 second = word(rt, ctx.gpr[4] + 4u);
    if (first == 0x08B867ACu && second == 0u) {
        first = 0x08B867ACu;
        second = 0u;
    }
    ctx.gpr[2] = first;
    ctx.gpr[3] = second;
}
void func_08BECBFC(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    u32 first = word(rt, ctx.gpr[4]);
    u32 second = word(rt, ctx.gpr[4] + 4u);
    if (first == 0x08B867ACu && second == 0u) {
        first = 0x08B867ACu;
        second = 0u;
    }
    ctx.gpr[2] = first;
    ctx.gpr[3] = second;
}
void func_08BEE014(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    u32 first = word(rt, ctx.gpr[4]);
    u32 second = word(rt, ctx.gpr[4] + 4u);
    if (first == 0x08B867ACu && second == 0u) {
        first = 0x08B867ACu;
        second = 0u;
    }
    ctx.gpr[2] = first;
    ctx.gpr[3] = second;
}
void func_08BEFEB0(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    u32 first = word(rt, ctx.gpr[4]);
    u32 second = word(rt, ctx.gpr[4] + 4u);
    if (first == 0x08B867ACu && second == 0u) {
        first = 0x08B867ACu;
        second = 0u;
    }
    ctx.gpr[2] = first;
    ctx.gpr[3] = second;
}
void func_08BF1250(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    u32 first = word(rt, ctx.gpr[4]);
    u32 second = word(rt, ctx.gpr[4] + 4u);
    if (first == 0x08B867ACu && second == 0u) {
        first = 0x08B867ACu;
        second = 0u;
    }
    ctx.gpr[2] = first;
    ctx.gpr[3] = second;
}
void func_08BF3558(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    u32 first = word(rt, ctx.gpr[4]);
    u32 second = word(rt, ctx.gpr[4] + 4u);
    if (first == 0x08B867ACu && second == 0u) {
        first = 0x08B867ACu;
        second = 0u;
    }
    ctx.gpr[2] = first;
    ctx.gpr[3] = second;
}
void func_08BF3C00(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    u32 first = word(rt, ctx.gpr[4]);
    u32 second = word(rt, ctx.gpr[4] + 4u);
    if (first == 0x08B867ACu && second == 0u) {
        first = 0x08B867ACu;
        second = 0u;
    }
    ctx.gpr[2] = first;
    ctx.gpr[3] = second;
}
void func_08BF4188(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    u32 first = word(rt, ctx.gpr[4]);
    u32 second = word(rt, ctx.gpr[4] + 4u);
    if (first == 0x08B867ACu && second == 0u) {
        first = 0x08B867ACu;
        second = 0u;
    }
    ctx.gpr[2] = first;
    ctx.gpr[3] = second;
}
void func_08BF49C0(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    u32 first = word(rt, ctx.gpr[4]);
    u32 second = word(rt, ctx.gpr[4] + 4u);
    if (first == 0x08B867ACu && second == 0u) {
        first = 0x08B867ACu;
        second = 0u;
    }
    ctx.gpr[2] = first;
    ctx.gpr[3] = second;
}
void func_08BF5C88(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    u32 first = word(rt, ctx.gpr[4]);
    u32 second = word(rt, ctx.gpr[4] + 4u);
    if (first == 0x08B867ACu && second == 0u) {
        first = 0x08B867ACu;
        second = 0u;
    }
    ctx.gpr[2] = first;
    ctx.gpr[3] = second;
}
void func_08BF7CE0(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    u32 first = word(rt, ctx.gpr[4]);
    u32 second = word(rt, ctx.gpr[4] + 4u);
    if (first == 0x08B867ACu && second == 0u) {
        first = 0x08B867ACu;
        second = 0u;
    }
    ctx.gpr[2] = first;
    ctx.gpr[3] = second;
}
void func_08BF9BEC(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    u32 first = word(rt, ctx.gpr[4]);
    u32 second = word(rt, ctx.gpr[4] + 4u);
    if (first == 0x08B867ACu && second == 0u) {
        first = 0x08B867ACu;
        second = 0u;
    }
    ctx.gpr[2] = first;
    ctx.gpr[3] = second;
}
void func_08BFD4F8(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    u32 first = word(rt, ctx.gpr[4]);
    u32 second = word(rt, ctx.gpr[4] + 4u);
    if (first == 0x08B867ACu && second == 0u) {
        first = 0x08B867ACu;
        second = 0u;
    }
    ctx.gpr[2] = first;
    ctx.gpr[3] = second;
}
void func_08BFDFD0(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    u32 first = word(rt, ctx.gpr[4]);
    u32 second = word(rt, ctx.gpr[4] + 4u);
    if (first == 0x08B867ACu && second == 0u) {
        first = 0x08B867ACu;
        second = 0u;
    }
    ctx.gpr[2] = first;
    ctx.gpr[3] = second;
}
void func_08BFED5C(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    u32 first = word(rt, ctx.gpr[4]);
    u32 second = word(rt, ctx.gpr[4] + 4u);
    if (first == 0x08B867ACu && second == 0u) {
        first = 0x08B867ACu;
        second = 0u;
    }
    ctx.gpr[2] = first;
    ctx.gpr[3] = second;
}
void func_08BFFEC0(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    u32 first = word(rt, ctx.gpr[4]);
    u32 second = word(rt, ctx.gpr[4] + 4u);
    if (first == 0x08B867ACu && second == 0u) {
        first = 0x08B867ACu;
        second = 0u;
    }
    ctx.gpr[2] = first;
    ctx.gpr[3] = second;
}
void func_08C029B8(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    u32 first = word(rt, ctx.gpr[4]);
    u32 second = word(rt, ctx.gpr[4] + 4u);
    if (first == 0x08B867ACu && second == 0u) {
        first = 0x08B867ACu;
        second = 0u;
    }
    ctx.gpr[2] = first;
    ctx.gpr[3] = second;
}
void func_08C046E8(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    u32 first = word(rt, ctx.gpr[4]);
    u32 second = word(rt, ctx.gpr[4] + 4u);
    if (first == 0x08B867ACu && second == 0u) {
        first = 0x08B867ACu;
        second = 0u;
    }
    ctx.gpr[2] = first;
    ctx.gpr[3] = second;
}
void func_08C06928(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    u32 first = word(rt, ctx.gpr[4]);
    u32 second = word(rt, ctx.gpr[4] + 4u);
    if (first == 0x08B867ACu && second == 0u) {
        first = 0x08B867ACu;
        second = 0u;
    }
    ctx.gpr[2] = first;
    ctx.gpr[3] = second;
}
void func_08C08150(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    u32 first = word(rt, ctx.gpr[4]);
    u32 second = word(rt, ctx.gpr[4] + 4u);
    if (first == 0x08B867ACu && second == 0u) {
        first = 0x08B867ACu;
        second = 0u;
    }
    ctx.gpr[2] = first;
    ctx.gpr[3] = second;
}
void func_08C09864(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    u32 first = word(rt, ctx.gpr[4]);
    u32 second = word(rt, ctx.gpr[4] + 4u);
    if (first == 0x08B867ACu && second == 0u) {
        first = 0x08B867ACu;
        second = 0u;
    }
    ctx.gpr[2] = first;
    ctx.gpr[3] = second;
}
void func_08C0B674(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    u32 first = word(rt, ctx.gpr[4]);
    u32 second = word(rt, ctx.gpr[4] + 4u);
    if (first == 0x08B867ACu && second == 0u) {
        first = 0x08B867ACu;
        second = 0u;
    }
    ctx.gpr[2] = first;
    ctx.gpr[3] = second;
}
void func_08C0C5F8(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    u32 first = word(rt, ctx.gpr[4]);
    u32 second = word(rt, ctx.gpr[4] + 4u);
    if (first == 0x08B867ACu && second == 0u) {
        first = 0x08B867ACu;
        second = 0u;
    }
    ctx.gpr[2] = first;
    ctx.gpr[3] = second;
}
void func_08C0F02C(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    u32 first = word(rt, ctx.gpr[4]);
    u32 second = word(rt, ctx.gpr[4] + 4u);
    if (first == 0x08B867ACu && second == 0u) {
        first = 0x08B867ACu;
        second = 0u;
    }
    ctx.gpr[2] = first;
    ctx.gpr[3] = second;
}
void func_08C0F6D0(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    u32 first = word(rt, ctx.gpr[4]);
    u32 second = word(rt, ctx.gpr[4] + 4u);
    if (first == 0x08B867ACu && second == 0u) {
        first = 0x08B867ACu;
        second = 0u;
    }
    ctx.gpr[2] = first;
    ctx.gpr[3] = second;
}
void func_08C10260(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    u32 first = word(rt, ctx.gpr[4]);
    u32 second = word(rt, ctx.gpr[4] + 4u);
    if (first == 0x08B867ACu && second == 0u) {
        first = 0x08B867ACu;
        second = 0u;
    }
    ctx.gpr[2] = first;
    ctx.gpr[3] = second;
}
void func_08C10C38(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    u32 first = word(rt, ctx.gpr[4]);
    u32 second = word(rt, ctx.gpr[4] + 4u);
    if (first == 0x08B867ACu && second == 0u) {
        first = 0x08B867ACu;
        second = 0u;
    }
    ctx.gpr[2] = first;
    ctx.gpr[3] = second;
}
void func_08C125E0(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    u32 first = word(rt, ctx.gpr[4]);
    u32 second = word(rt, ctx.gpr[4] + 4u);
    if (first == 0x08B867ACu && second == 0u) {
        first = 0x08B867ACu;
        second = 0u;
    }
    ctx.gpr[2] = first;
    ctx.gpr[3] = second;
}
void func_08C13E78(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    u32 first = word(rt, ctx.gpr[4]);
    u32 second = word(rt, ctx.gpr[4] + 4u);
    if (first == 0x08B867ACu && second == 0u) {
        first = 0x08B867ACu;
        second = 0u;
    }
    ctx.gpr[2] = first;
    ctx.gpr[3] = second;
}
void func_08C14964(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    u32 first = word(rt, ctx.gpr[4]);
    u32 second = word(rt, ctx.gpr[4] + 4u);
    if (first == 0x08B867ACu && second == 0u) {
        first = 0x08B867ACu;
        second = 0u;
    }
    ctx.gpr[2] = first;
    ctx.gpr[3] = second;
}
void func_08C1D6E0(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    u32 first = word(rt, ctx.gpr[4]);
    u32 second = word(rt, ctx.gpr[4] + 4u);
    if (first == 0x08B867ACu && second == 0u) {
        first = 0x08B867ACu;
        second = 0u;
    }
    ctx.gpr[2] = first;
    ctx.gpr[3] = second;
}
void func_08C1E108(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    u32 first = word(rt, ctx.gpr[4]);
    u32 second = word(rt, ctx.gpr[4] + 4u);
    if (first == 0x08B867ACu && second == 0u) {
        first = 0x08B867ACu;
        second = 0u;
    }
    ctx.gpr[2] = first;
    ctx.gpr[3] = second;
}
void func_08C1E5EC(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    u32 first = word(rt, ctx.gpr[4]);
    u32 second = word(rt, ctx.gpr[4] + 4u);
    if (first == 0x08B867ACu && second == 0u) {
        first = 0x08B867ACu;
        second = 0u;
    }
    ctx.gpr[2] = first;
    ctx.gpr[3] = second;
}
void func_08C26014(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    u32 first = word(rt, ctx.gpr[4]);
    u32 second = word(rt, ctx.gpr[4] + 4u);
    if (first == 0x08B867ACu && second == 0u) {
        first = 0x08B867ACu;
        second = 0u;
    }
    ctx.gpr[2] = first;
    ctx.gpr[3] = second;
}
void func_08C28268(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    u32 first = word(rt, ctx.gpr[4]);
    u32 second = word(rt, ctx.gpr[4] + 4u);
    if (first == 0x08B867ACu && second == 0u) {
        first = 0x08B867ACu;
        second = 0u;
    }
    ctx.gpr[2] = first;
    ctx.gpr[3] = second;
}
void func_08C29C24(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    u32 first = word(rt, ctx.gpr[4]);
    u32 second = word(rt, ctx.gpr[4] + 4u);
    if (first == 0x08B867ACu && second == 0u) {
        first = 0x08B867ACu;
        second = 0u;
    }
    ctx.gpr[2] = first;
    ctx.gpr[3] = second;
}
void func_08C2A3FC(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    u32 first = word(rt, ctx.gpr[4]);
    u32 second = word(rt, ctx.gpr[4] + 4u);
    if (first == 0x08B867ACu && second == 0u) {
        first = 0x08B867ACu;
        second = 0u;
    }
    ctx.gpr[2] = first;
    ctx.gpr[3] = second;
}
void func_08C2CA00(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    u32 first = word(rt, ctx.gpr[4]);
    u32 second = word(rt, ctx.gpr[4] + 4u);
    if (first == 0x08B867ACu && second == 0u) {
        first = 0x08B867ACu;
        second = 0u;
    }
    ctx.gpr[2] = first;
    ctx.gpr[3] = second;
}
void func_08C2DCB0(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    u32 first = word(rt, ctx.gpr[4]);
    u32 second = word(rt, ctx.gpr[4] + 4u);
    if (first == 0x08B867ACu && second == 0u) {
        first = 0x08B867ACu;
        second = 0u;
    }
    ctx.gpr[2] = first;
    ctx.gpr[3] = second;
}
void func_08C36C98(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    u32 first = word(rt, ctx.gpr[4]);
    u32 second = word(rt, ctx.gpr[4] + 4u);
    if (first == 0x08B867ACu && second == 0u) {
        first = 0x08B867ACu;
        second = 0u;
    }
    ctx.gpr[2] = first;
    ctx.gpr[3] = second;
}
void func_08C37F44(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    u32 first = word(rt, ctx.gpr[4]);
    u32 second = word(rt, ctx.gpr[4] + 4u);
    if (first == 0x08B867ACu && second == 0u) {
        first = 0x08B867ACu;
        second = 0u;
    }
    ctx.gpr[2] = first;
    ctx.gpr[3] = second;
}
void func_08C3A060(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    u32 first = word(rt, ctx.gpr[4]);
    u32 second = word(rt, ctx.gpr[4] + 4u);
    if (first == 0x08B867ACu && second == 0u) {
        first = 0x08B867ACu;
        second = 0u;
    }
    ctx.gpr[2] = first;
    ctx.gpr[3] = second;
}

// Thunk from the second base: resets both vtables, runs the base clean-up and frees the object.
void func_08C446B0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CD78F8u);
        put(rt, self + 0xD4u, 0x08CBF428u);
        call(rt, ctx, 0x08AFB12Cu, {self});
    }
    gt::tail_call(ctx, 0x08B64654u, {self});
}

// The entry of a secondary base: `this` moved to the whole object, then the function itself.
void func_08C446A8(Runtime &, AllegrexContext &ctx) {
    gt::tail_call(ctx, 0x08C446B0u, {ctx.gpr[4] - 0xD4u});
}

// Pops the last element if it equals the byte; otherwise tail-calls the virtual at +0x2C.
void func_08C7309C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 end = word(rt, self + 8u);
    const u32 begin = word(rt, self + 4u);
    const s32 wanted = static_cast<std::int8_t>(ctx.gpr[5]);
    const u32 byte = static_cast<u32>(wanted) & 0xFFu;
    if (begin < end) {
        ctx.gpr[8] = end - 1u;
        if (static_cast<std::int8_t>(rt.memory().load8(end - 1u)) == wanted) {
            put(rt, self + 8u, end - 1u);
            ctx.gpr[2] = rt.memory().load8(end - 1u);
            return;
        }
    }
    const u32 table = word(rt, self);
    const u32 method = word(rt, table + 0x2Cu);
    ctx.gpr[2] = method;
    ctx.gpr[3] = table;
    gt::tail_call(ctx, method, {self, byte, end, static_cast<u32>(wanted)});
}

// Commits the pending position, if the pending flag is set.
void func_08C76DB0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 pending = rt.memory().load8(self + 0x8Cu);
    u32 result = pending;
    if (pending != 0u) {
        const u32 current = word(rt, self + 8u);
        const u32 start = word(rt, self + 4u);
        const u32 base = word(rt, self + 0x84u);
        const u32 limit = word(rt, self + 0x88u);
        const u32 source = word(rt, self + 0x78u);
        result = ((current ^ start) != 0u ? 1u : 0u) + base;
        put(rt, self + 4u, source);
        put(rt, self + 8u, result);
        put(rt, self + 0xCu, limit);
        rt.memory().store8(self + 0x8Cu, 0u);
        put(rt, self + 0x84u, result);
    }
    ctx.gpr[2] = result;
}

// Sets or clears flag bit 7 of the owned object; when set, also resets two factors to 1.
void func_08881DC4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 enable = ctx.gpr[5] & 0xFFu;
    u32 target = word(rt, self + 0xCu);
    put(rt, target + 0x16E0u, word(rt, target + 0x16E0u) & ~0x80u);
    if (enable != 0u) {
        const u32 again = word(rt, self + 0xCu);
        put(rt, again + 0x16E0u, word(rt, again + 0x16E0u) | 0x80u);
        put_float(rt, word(rt, self + 0xCu) + 0xC6Cu, 1.0f);
        target = word(rt, self + 0xCu);
        put_float(rt, target + 0xC70u, 1.0f);
    }
    ctx.gpr[2] = target;
}

// Classifies the state at +0x1FC through the original's jump table.
void func_0891FFCC(Runtime &rt, AllegrexContext &ctx) {
    const u32 state = word(rt, ctx.gpr[4] + 0x1FCu);
    u32 result = 2u;
    if (state < 0x22u) {
        const u32 target = word(rt, 0x08C8A648u + state * 4u);
        if (target == 0x0891FFF8u) result = 1u;
        else if (target == 0x08920008u) result = 0u;
        else if (target == 0x08920010u) result = 3u;
    }
    ctx.gpr[2] = result;
}

// 1.4235551 - |a - b| of two floats of the owned object, clamped at zero.
void func_08955830(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 8u);
    const float other = float_at(rt, object + 0x70Cu);
    float difference = float_at(rt, object + 0x700u) - other;
    if (difference < 0.0f) difference = -difference;
    float result = std::bit_cast<float>(0x3FB5C9FEu) - difference;
    if (result < 0.0f) result = 0.0f;
    ctx.fpr[0] = result;
}

// Copies the vector a1 points at through +0xD0, or writes (0, 0, 0, 1).
void func_08968F44(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    const u32 source = word(rt, ctx.gpr[5] + 0xD0u);
    if (source != 0u) {
        const u32 w = word(rt, source + 0xCu);
        const u32 x = word(rt, source);
        const u32 y = word(rt, source + 4u);
        const u32 z = word(rt, source + 8u);
        put(rt, out, x);
        put(rt, out + 4u, y);
        put(rt, out + 8u, z);
        put(rt, out + 0xCu, w);
    } else {
        put_float(rt, out + 0xCu, 1.0f);
        put(rt, out, 0u);
        put(rt, out + 4u, 0u);
        put_float(rt, out + 8u, 1.0f);
    }
    ctx.gpr[2] = out;
}

// Walks `index` links from the list head (+0xC, next at +0x54) and tail-calls with the node found.
void func_089B8EE4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const s32 index = static_cast<s32>(ctx.gpr[5]);
    const u32 value = ctx.gpr[6];
    u32 node = 0u;
    u32 position = 0u;
    if (index >= 0) {
        node = word(rt, self + 0xCu);
        if (node != 0u) {
            if (index == 0) position = 0u;
            else {
                do {
                    node = word(rt, node + 0x54u);
                    ++position;
                } while (node != 0u && position != static_cast<u32>(index));
            }
        }
    }
    ctx.gpr[2] = position;  // the walk's counter is what v0 holds when the tail call is made
    ctx.gpr[3] = value;
    gt::tail_call(ctx, 0x089B8C6Cu, {self, value, node});
}

// Allocates and constructs a 0x110-byte object with its callback.
void func_08AC1078(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 object = call(rt, ctx, 0x08B62344u, {0x110u});
    call(rt, ctx, 0x08AC0E64u, {object});
    put(rt, object + 0x30u, 0x08AC0EE8u);
    rt.memory().store8(object + 0x68u, 1u);
    put(rt, object + 0x34u, 0u);
    ctx.gpr[2] = object;
    ctx.gpr[3] = 1u;
}

// Index of the entry whose s16 key equals the wanted one, or -1.
void func_08AF8668(Runtime &rt, AllegrexContext &ctx) {
    const u32 table = ctx.gpr[4];
    const u32 count = rt.memory().load16(table + 0x98u);
    u32 result = 0xFFFFFFFFu;
    if (count != 0u) {
        const u32 entries = word(rt, table + 0x9Cu);
        const u32 key = word(rt, ctx.gpr[5] + 4u);
        for (u32 index = 0u; index != count; ++index) {
            const auto entry_key = static_cast<std::int16_t>(rt.memory().load16(entries + 0xAu + index * 0x80u));
            if (static_cast<u32>(static_cast<s32>(entry_key)) == key) {
                result = index;
                break;
            }
        }
    }
    ctx.gpr[2] = result;
    ctx.gpr[3] = result;
}

// UTF-8 length of the UCS-2 range [begin, end).
void func_08B1AB64(Runtime &rt, AllegrexContext &ctx) {
    const u32 text = ctx.gpr[4];
    const s32 begin = static_cast<s32>(ctx.gpr[5]);
    const s32 end = static_cast<s32>(ctx.gpr[6]);
    u32 total = 0u;
    if (begin < end) {
        u32 at = text + static_cast<u32>(begin) * 2u;
        const u32 count = static_cast<u32>(end) - static_cast<u32>(begin);
        u32 done = 0u;
        do {
            const u32 unit = rt.memory().load16(at);
            ++done;
            at += 2u;
            total += 3u - (unit < 0x800u ? 1u : 0u) - (unit < 0x80u ? 1u : 0u);
        } while (done != count);
    }
    ctx.gpr[2] = total;
}

// Leap-year test of a signed year.
void func_08B1B2A8(Runtime &, AllegrexContext &ctx) {
    const s32 year = static_cast<s32>(ctx.gpr[4]);
    const s32 century = year / 100;
    const bool by_four = (year & 3) == 0;
    bool leap = (century & 3) == 0;
    if (year - century * 100 != 0) leap = by_four;
    ctx.gpr[2] = leap ? 1u : 0u;
}

// Sets the basefield bits of the stream's flags from a numeric base (8, 10, 16; anything else clears them).
void func_08C5573C(Runtime &rt, AllegrexContext &ctx) {
    const u32 stream = ctx.gpr[4];
    const u32 base = ctx.gpr[5];
    const u32 ios = stream + word(rt, word(rt, stream) - 0xCu);
    u32 bits = 0x40u;
    if (base != 8u) {
        if (base == 0xAu) bits = 2u;
        else bits = base == 0x10u ? 8u : 0u;
    }
    put(rt, ios + 0xCu, (word(rt, ios + 0xCu) & 0xFFFFFFB5u) | bits);
    ctx.gpr[2] = stream;
}
// func_08C5573C with other constants:
void func_08C6FFE8(Runtime &rt, AllegrexContext &ctx) {
    const u32 stream = ctx.gpr[4];
    const u32 base = ctx.gpr[5];
    const u32 ios = stream + word(rt, word(rt, stream) - 0xCu);
    u32 bits = 0x40u;
    if (base != 8u) {
        if (base == 0xAu) bits = 2u;
        else bits = base == 0x10u ? 8u : 0u;
    }
    put(rt, ios + 0xCu, (word(rt, ios + 0xCu) & 0xFFFFFFB5u) | bits);
    ctx.gpr[2] = stream;
}

// Copy constructor: copies the fields, then tail-calls the member copy at +0x1C.
void func_08C72F14(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    const u32 last = word(rt, source + 0x14u);
    const u32 first = word(rt, source + 4u);
    const u32 second = word(rt, source + 8u);
    put(rt, self + 0x14u, last);
    const u32 third = word(rt, source + 0xCu);
    const u32 fourth = word(rt, source + 0x10u);
    const u32 fifth = word(rt, source + 0x14u);
    put(rt, self, 0x08CDBDF0u);
    put(rt, self + 4u, first);
    put(rt, self + 8u, second);
    put(rt, self + 0xCu, third);
    put(rt, self + 0x10u, fourth);
    put(rt, self + 0x18u, fifth);
    ctx.gpr[2] = 0x08CDBDF0u;
    ctx.gpr[3] = self;
    gt::tail_call(ctx, 0x08B5C450u, {self + 0x1Cu, source + 0x1Cu, second, third, fourth, fifth, first});
}
// func_08C72F14 with other constants:
void func_08C72F60(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    const u32 last = word(rt, source + 0x14u);
    const u32 first = word(rt, source + 4u);
    const u32 second = word(rt, source + 8u);
    put(rt, self + 0x14u, last);
    const u32 third = word(rt, source + 0xCu);
    const u32 fourth = word(rt, source + 0x10u);
    const u32 fifth = word(rt, source + 0x14u);
    put(rt, self, 0x08CDBDF0u);
    put(rt, self + 4u, first);
    put(rt, self + 8u, second);
    put(rt, self + 0xCu, third);
    put(rt, self + 0x10u, fourth);
    put(rt, self + 0x18u, fifth);
    ctx.gpr[2] = 0x08CDBDF0u;
    ctx.gpr[3] = self;
    gt::tail_call(ctx, 0x08B5C450u, {self + 0x1Cu, source + 0x1Cu, second, third, fourth, fifth, first});
}

// True when either of the two checks on the member at +0x4238 succeeds.
void func_08869E10(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    u32 result = 1u;
    if (call(rt, ctx, 0x0886BAECu, {word(rt, self + 4u) + 0x4238u}) == 0u)
        result = call(rt, ctx, 0x0886B120u, {word(rt, self + 4u) + 0x4238u}) != 0u ? 1u : 0u;
    ctx.gpr[2] = result;
    ctx.gpr[3] = result;
}

// Copies the second vector of a1's +0xD0 record, or writes (0, 0, 0, 1).
void func_089688BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    const u32 source = word(rt, ctx.gpr[5] + 0xD0u);
    if (source != 0u) {
        const u32 x = word(rt, source + 0x10u);
        const u32 w = word(rt, source + 0x1Cu);
        const u32 y = word(rt, source + 0x14u);
        const u32 z = word(rt, source + 0x18u);
        put(rt, out, x);
        put(rt, out + 4u, y);
        put(rt, out + 8u, z);
        put(rt, out + 0xCu, w);
    } else {
        put_float(rt, out + 0xCu, 1.0f);
        put(rt, out, 0u);
        put(rt, out + 4u, 0u);
        put_float(rt, out + 8u, 1.0f);
    }
    ctx.gpr[2] = out;
}

// Asserts the owner's record exists, then forwards its +0xC field.
void func_08A93474(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    u32 target = 0u;
    u32 argument = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 record = word(rt, word(rt, self + 4u) + 0x30u);
        target = word(rt, self + 8u);
        if (record == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB204Cu});
        argument = word(rt, record + 0xCu);
    }
    gt::tail_call(ctx, 0x08A72768u, {target, argument});
}

// Variadic wrapper: formats into a 0x100-byte buffer and passes it on.
void func_08AEAABC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 format = ctx.gpr[5];
    GuestFrame frame(ctx, 0x130u);
    for (u32 reg = 6u; reg != 12u; ++reg) put(rt, frame.at(0x118u + (reg - 6u) * 4u), ctx.gpr[reg]);
    call(rt, ctx, 0x08B373ECu, {frame.at(0u), format, frame.at(0x118u)});
    call(rt, ctx, 0x08AEAA00u, {self, frame.at(0u)});
}

// Gets a value from virtual +8 (into a local) and virtual +0x20 (a float) and combines them.
void func_08AF4C6C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x50u);
    call_indirect(rt, ctx, word(rt, word(rt, self) + 8u), {frame.at(0u), self});
    call_indirect(rt, ctx, word(rt, word(rt, self) + 0x20u), {self});
    ctx.fpr[12] = ctx.fpr[0];
    const GuestResult result = call_guest(rt, ctx, 0x08AF4918u, {frame.at(0u)}, {ctx.fpr[12]});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}

// Address of the 0x98-byte entry whose u16 id at +0x8C equals a1, or 0.
void func_08AF6F1C(Runtime &rt, AllegrexContext &ctx) {
    const u32 table = ctx.gpr[4];
    const u32 id = ctx.gpr[5];
    const u32 count = rt.memory().load16(table + 0x14u);
    u32 result = 0u;
    if (count != 0u) {
        u32 entry = word(rt, table + 0x18u);
        u32 index = 0u;
        do {
            if (rt.memory().load16(entry + 0x8Cu) == id) {
                result = entry;
                break;
            }
            ++index;
            entry += 0x98u;
        } while (index != count);
    }
    ctx.gpr[2] = result;
}

// Constructor: two vtables, a factor of 1, zeroed fields, then the member at +0x2C.
void func_08AFB844(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    put_float(rt, self + 0x24u, 1.0f);
    put(rt, self, 0x08CD7738u);
    put(rt, self + 0x28u, 0x08CD777Cu);
    for (u32 offset = 4u; offset <= 0x20u; offset += 4u) put(rt, self + offset, 0u);
    ctx.gpr[2] = 0x08CD7738u;
    ctx.gpr[3] = 0x08CD777Cu;
    gt::tail_call(ctx, 0x08B5284Cu, {self + 0x2Cu, self});
}
// func_08AFB844 with other constants:
void func_08AFB894(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    put_float(rt, self + 0x24u, 1.0f);
    put(rt, self, 0x08CD7738u);
    put(rt, self + 0x28u, 0x08CD777Cu);
    for (u32 offset = 4u; offset <= 0x20u; offset += 4u) put(rt, self + offset, 0u);
    ctx.gpr[2] = 0x08CD7738u;
    ctx.gpr[3] = 0x08CD777Cu;
    gt::tail_call(ctx, 0x08B5284Cu, {self + 0x2Cu, self});
}

// Scales the three floats of vector `index` by f12.
void func_08B4D600(Runtime &rt, AllegrexContext &ctx) {
    const u32 base = ctx.gpr[4];
    const u32 element = ctx.gpr[5] * 3u;
    const float scale = ctx.fpr[12];
    const u32 x = base + element * 4u;
    const u32 y = base + (element + 1u) * 4u;
    const u32 z = base + (element + 2u) * 4u;
    put_float(rt, x, psp_mul(float_at(rt, x), scale));
    put_float(rt, y, psp_mul(scale, float_at(rt, y)));
    put_float(rt, z, psp_mul(scale, float_at(rt, z)));
    ctx.gpr[2] = z;
}

// Value of the entry `index` when its kind byte is 4; anything else is fatal.
void func_08B7296C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const s32 index = static_cast<s32>(ctx.gpr[5]);
    GuestFrame frame(ctx, 0x10u);
    u32 first = self;
    if (index < 0x133) {
        first = rt.memory().load8(0x08D72BB4u + static_cast<u32>(index));
        const u32 entry = word(rt, self + static_cast<u32>(index) * 4u);
        if (first == 4u) {
            ctx.gpr[2] = word(rt, entry);
            return;
        }
        ctx.gpr[3] = entry;
    }
    gt::throw_call(frame, ctx, 0x08B77B04u, 0x08B729BCu, {first, static_cast<u32>(index), self});
}

// Sets the low byte of slot a0's field +0x18 to a1 (1 or 2); returns 0 or an error code.
void func_08B83080(Runtime &rt, AllegrexContext &ctx) {
    const u32 slot = ctx.gpr[4];
    const u32 value = ctx.gpr[5];
    u32 result = 0x80440005u;
    if (slot < 8u) {
        const u32 entry = 0x08D73CD4u + (slot << 6);
        result = 0x80440008u;
        if (value - 1u < 2u) {
            const u32 flags = word(rt, entry + 0x18u);
            result = 0u;
            put(rt, entry + 0x18u, (flags & ~0xFFu) | value);
        }
    }
    ctx.gpr[2] = result;
}

// Constructor of a class with virtual bases: installs the vtable pointers from the VTT.
void func_08C55504(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 vtt = ctx.gpr[5];
    const u32 table1 = word(rt, vtt + 4u);
    const u32 table0 = word(rt, vtt);
    const u32 table3 = word(rt, vtt + 0xCu);
    const u32 offset1 = word(rt, table1 - 0xCu);
    put(rt, self + 4u, 0u);
    const u32 base1 = self + offset1;
    const u32 offset3 = word(rt, table3 - 0xCu);
    const u32 offset0 = word(rt, table0 - 0xCu);
    const u32 table6 = word(rt, vtt + 0x18u);
    const u32 table2 = word(rt, vtt + 8u);
    const u32 table4 = word(rt, vtt + 0x10u);
    const u32 table5 = word(rt, vtt + 0x14u);
    const u32 base3 = self + offset3;
    const u32 base0 = self + offset0;
    put(rt, base1, table2);
    put(rt, base3 + 8u, table4);
    put(rt, self, table0);
    put(rt, base0, table5);
    put(rt, self + 8u, table6);
    ctx.gpr[2] = base3;
}

// find_last_not_of(c, pos) over a copy-on-write string.
void func_08C7388C(Runtime &rt, AllegrexContext &ctx) {
    const u32 data = word(rt, ctx.gpr[4]);
    const u32 length = word(rt, data - 0xCu);
    const s32 wanted = static_cast<std::int8_t>(ctx.gpr[5]);
    const u32 position = ctx.gpr[6];
    u32 result = 0xFFFFFFFFu;
    if (length != 0u) {
        u32 last = length - 1u;
        if (position < last) last = position;
        u32 at = data + last;
        u32 done = 0u;
        do {
            if (static_cast<std::int8_t>(rt.memory().load8(at)) != wanted) {
                result = last - done;
                break;
            }
            --at;
            ++done;
        } while (done != last + 1u);
    }
    ctx.gpr[2] = result;
}

// Scales a matrix given as arrays of column pointers: dst[c][r * t1] = src[c][r * t0] * f12.
void func_08AB8B10(Runtime &rt, AllegrexContext &ctx) {
    u32 sources = ctx.gpr[4];
    u32 targets = ctx.gpr[5];
    const s32 columns = static_cast<s32>(ctx.gpr[6]);
    const s32 rows = static_cast<s32>(ctx.gpr[7]);
    const u32 source_step = ctx.gpr[8] << 2;
    const u32 target_step = ctx.gpr[9] << 2;
    const float scale = ctx.fpr[12];
    if (columns <= 0) return;
    s32 column = 0;
    do {
        u32 source = word(rt, sources);
        u32 target = word(rt, targets);
        if (rows > 0) {
            s32 row = 0;
            do {
                const float value = float_at(rt, source);
                ++row;
                source += source_step;
                put_float(rt, target, psp_mul(value, scale));
                target += target_step;
            } while (rows != row);
        }
        ++column;
        sources += 4u;
        targets += 4u;
    } while (columns != column);
}

// True when the s16 entry `index` (< 0x20) matches what virtual +0x90 reports.
void func_08B4080C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const s32 index = static_cast<std::int16_t>(ctx.gpr[5]);
    GuestFrame frame(ctx, 0x10u);
    u32 result = 0u;
    if (index < 0x20) {
        const u32 table = word(rt, self);
        const s32 stored = static_cast<std::int16_t>(rt.memory().load16(self + static_cast<u32>(index) * 2u + 0x948u));
        const u32 reported = call_indirect(rt, ctx, word(rt, table + 0x90u), {self, 1u});
        result = static_cast<u32>(stored) == reported ? 1u : 0u;
    }
    ctx.gpr[2] = result;
    ctx.gpr[3] = result;
}

// Outer product of two 4-vectors into a 4x4 matrix.
void func_08B4EB1C(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    u32 left = ctx.gpr[5];
    const u32 right = ctx.gpr[6];
    for (u32 row = 0u; row != 4u; ++row) {
        u32 other = right;
        for (u32 index = row; index != row + 0x10u; index += 4u) {
            const float factor = float_at(rt, other);
            put_float(rt, out + index * 4u, psp_mul(float_at(rt, left), factor));
            other += 4u;
        }
        left += 4u;
    }
}

// Stores capacity a1 and a2 into slot a0 when both are at most 0x1000.
void func_08B82A1C(Runtime &rt, AllegrexContext &ctx) {
    const u32 slot = ctx.gpr[4];
    const u32 first = ctx.gpr[5];
    const u32 second = ctx.gpr[6];
    u32 result = 0x80440005u;
    if (slot < 8u) {
        result = 0x8044000Au;
        if (first < 0x1001u && second < 0x1001u) {
            const u32 entry = 0x08D73CD4u + (slot << 6);
            put(rt, entry + 0xCu, second);
            result = 0u;
            put(rt, entry + 8u, first);
        }
    }
    ctx.gpr[2] = result;
}

// Reads back the two values of slot a0 into *a1 and *a2.
void func_08B82A70(Runtime &rt, AllegrexContext &ctx) {
    const u32 slot = ctx.gpr[4];
    const u32 first = ctx.gpr[5];
    const u32 second = ctx.gpr[6];
    u32 result = 0x80440005u;
    if (slot < 8u) {
        result = 0x8044000Au;
        if (first != 0u && second != 0u) {
            const u32 entry = 0x08D73CD4u + (slot << 6);
            result = 0u;
            put(rt, first, word(rt, entry + 8u));
            put(rt, second, word(rt, entry + 0xCu));
        }
    }
    ctx.gpr[2] = result;
}

// Deleting destructor of a1 (null is ignored).
void func_08B95540(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[5];
    {
        GuestFrame frame(ctx, 0x10u);
        if (object == 0u) return;
        call(rt, ctx, 0x088742C8u, {object + 0x28u, object});
        call(rt, ctx, 0x0886FCA4u, {object + 0x14u});
        call(rt, ctx, 0x0887172Cu, {object});
    }
    gt::tail_call(ctx, 0x08B64654u, {object});
}

// Constructor: vtable, the flag a1 != 0, everything else zero.
void func_08C5D6FC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    put(rt, self + 4u, ctx.gpr[5] != 0u ? 1u : 0u);
    put(rt, self, 0x08CDBAB8u);
    rt.memory().store8(self + 0x43u, 0u);
    put(rt, self + 8u, 0u);
    put(rt, self + 0xCu, 0u);
    rt.memory().store8(self + 0x10u, 0u);
    rt.memory().store8(self + 0x11u, 0u);
    rt.memory().store8(self + 0x12u, 0u);
    for (u32 offset = 0x14u; offset <= 0x34u; offset += 4u) put(rt, self + offset, 0u);
    ctx.gpr[2] = 0x08CDBAB8u;
}
// func_08C5D6FC with other constants:
void func_08C5D750(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    put(rt, self + 4u, ctx.gpr[5] != 0u ? 1u : 0u);
    put(rt, self, 0x08CDBAC8u);
    rt.memory().store8(self + 0x43u, 0u);
    put(rt, self + 8u, 0u);
    put(rt, self + 0xCu, 0u);
    rt.memory().store8(self + 0x10u, 0u);
    rt.memory().store8(self + 0x11u, 0u);
    rt.memory().store8(self + 0x12u, 0u);
    for (u32 offset = 0x14u; offset <= 0x34u; offset += 4u) put(rt, self + offset, 0u);
    ctx.gpr[2] = 0x08CDBAC8u;
}
void func_08C5D7A4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    put(rt, self + 4u, ctx.gpr[5] != 0u ? 1u : 0u);
    put(rt, self, 0x08CDBAC8u);
    rt.memory().store8(self + 0x43u, 0u);
    put(rt, self + 8u, 0u);
    put(rt, self + 0xCu, 0u);
    rt.memory().store8(self + 0x10u, 0u);
    rt.memory().store8(self + 0x11u, 0u);
    rt.memory().store8(self + 0x12u, 0u);
    for (u32 offset = 0x14u; offset <= 0x34u; offset += 4u) put(rt, self + offset, 0u);
    ctx.gpr[2] = 0x08CDBAC8u;
}

// Ticks the signed counter at +0x74C: down while positive (0x7FFF holds), up while negative.
void func_08956E9C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 state = word(rt, self + 8u);
    const s32 counter = static_cast<std::int16_t>(rt.memory().load16(state + 0x74Cu));
    u32 result;
    if (counter > 0) {
        result = 0x7FFFu;
        if (counter != 0x7FFF) {
            const s32 next = static_cast<std::int16_t>(counter - 1);
            rt.memory().store16(state + 0x74Cu, static_cast<std::uint16_t>(next));
            if (next == 0) {
                rt.memory().store8(state + 0x74Bu, 0u);
                const u32 mode = word(rt, word(rt, self) + 8u);
                result = 0xFFFFFF4Cu;
                if (static_cast<s32>(mode) >= 2) rt.memory().store16(state + 0x74Cu, static_cast<std::uint16_t>(result));
            }
        }
    } else {
        result = static_cast<u32>(counter + 1);
        if (counter < 0) rt.memory().store16(state + 0x74Cu, static_cast<std::uint16_t>(result));
    }
    ctx.gpr[2] = result;
}

// Progress ratio: count / total when the flag is set, else 1 (0 for a negative count with the flag).
void func_08AD0608(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const s32 count = static_cast<s32>(word(rt, self));
    float result = 0.0f;
    if (count < 0) {
        if (rt.memory().load8(self + 0xCu) == 0u) result = 1.0f;
    } else {
        result = 1.0f;
        if (rt.memory().load8(self + 0xCu) != 0u)
            result = static_cast<float>(count) / static_cast<float>(static_cast<s32>(word(rt, self + 8u)));
    }
    ctx.fpr[0] = result;
}

// Looks the object up and stores the two bytes a1, a2 (both zero when either is negative).
void func_08AE0D40(Runtime &rt, AllegrexContext &ctx) {
    u32 low = ctx.gpr[5];
    u32 high = ctx.gpr[6];
    GuestFrame frame(ctx, 0x10u);
    const u32 object = call(rt, ctx, 0x08ADDCD4u, {ctx.gpr[4], 0x08C91250u, high});
    if (object != 0u) {
        if (static_cast<s32>(high | low) < 0) {
            high = 0u;
            low = 0u;
        }
        rt.memory().store8(object + 0xE5u, static_cast<std::uint8_t>(high));
        rt.memory().store8(object + 0xE4u, static_cast<std::uint8_t>(low));
    }
}

// Finds the named object and, if it accepts it, flags and starts it.
void func_08AF0DC8(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 object = call(rt, ctx, 0x08AEFD90u, {ctx.gpr[4], 0x08C92710u});
    if (object == 0u) return;
    if (call(rt, ctx, 0x08AEFCF0u, {object}) == 0u) return;
    ctx.gpr[2] = 1u;
    rt.memory().store8(object + 0x11u, 1u);
    call(rt, ctx, 0x08AEFD48u, {object});
}

// Copies a 3x3 matrix (a1 may be null).
void func_08B4CF80(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    const u32 in = ctx.gpr[5];
    if (in == 0u) return;
    const u32 m0 = word(rt, in);
    const u32 m3 = word(rt, in + 0xCu);
    const u32 m6 = word(rt, in + 0x18u);
    const u32 m1 = word(rt, in + 4u);
    const u32 m4 = word(rt, in + 0x10u);
    const u32 m7 = word(rt, in + 0x1Cu);
    const u32 m2 = word(rt, in + 8u);
    const u32 m5 = word(rt, in + 0x14u);
    const u32 m8 = word(rt, in + 0x20u);
    put(rt, out, m0);
    put(rt, out + 0x20u, m8);
    put(rt, out + 0xCu, m3);
    put(rt, out + 0x18u, m6);
    put(rt, out + 4u, m1);
    put(rt, out + 0x10u, m4);
    put(rt, out + 0x1Cu, m7);
    put(rt, out + 8u, m2);
    put(rt, out + 0x14u, m5);
}

// find_last_of(c, pos) over a copy-on-write string.
void func_08C737D0(Runtime &rt, AllegrexContext &ctx) {
    const u32 data = word(rt, ctx.gpr[4]);
    const u32 length = word(rt, data - 0xCu);
    const s32 wanted = static_cast<std::int8_t>(ctx.gpr[5]);
    const u32 position = ctx.gpr[6];
    u32 result = 0xFFFFFFFFu;
    if (length != 0u) {
        u32 last = length - 1u;
        if (position < last) last = position;
        for (u32 index = last + 1u; index != 0u; --index) {
            if (static_cast<std::int8_t>(rt.memory().load8(data + index - 1u)) == wanted) {
                result = index - 1u;
                break;
            }
        }
    }
    ctx.gpr[2] = result;
    ctx.gpr[3] = result;
}

// Three-way comparison of two copy-on-write strings.
void func_08C739D0(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 left = word(rt, ctx.gpr[4]);
    const u32 right = word(rt, ctx.gpr[5]);
    const u32 left_length = word(rt, left - 0xCu);
    const u32 right_length = word(rt, right - 0xCu);
    put(rt, frame.at(0u), left_length);
    const u32 shorter = right_length < left_length ? frame.at(4u) : frame.at(0u);
    put(rt, frame.at(4u), right_length);
    u32 result = call(rt, ctx, 0x08B36170u, {left, right, word(rt, shorter)});
    if (result == 0u) result = left_length - right_length;
    ctx.gpr[2] = result;
}

// Builds a temporary from a2, hands its text to a1's object, and destroys it.
void func_0885E194(Runtime &rt, AllegrexContext &ctx) {
    const u32 target = ctx.gpr[5];
    const u32 source = ctx.gpr[6];
    GuestFrame frame(ctx, 0x20u);
    const u32 temporary = frame.at(0u);
    call(rt, ctx, 0x08B08B1Cu, {temporary});
    call(rt, ctx, 0x08B08D30u, {temporary, source});
    const u32 text = call(rt, ctx, 0x08B08AC0u, {temporary});
    call(rt, ctx, 0x088D5108u, {target, text});
    call(rt, ctx, 0x08B088ACu, {temporary});
}

// Stops the member at +0xAC around releasing the attached resource.
void func_08A141F0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 lock = self + 0xACu;
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08B34888u, {lock});
        if (word(rt, self + 0x108u) != 0u) {
            const u32 resource = call(rt, ctx, 0x08A1AA6Cu, {self + 0x18u});
            if (resource != 0u) call(rt, ctx, 0x0897BB68u, {resource});
        }
    }
    gt::tail_call(ctx, 0x08B34B24u, {lock});
}

// Asks a1's source (virtual +0x108) to fill the result at a0, or default-constructs it.
void func_08A70CE4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    const u32 source = word(rt, ctx.gpr[5] + 0x14u);
    if (source == 0u) {
        call(rt, ctx, 0x08B85EB8u, {self, 0x08C8EE78u, frame.at(0u)});
    } else {
        call_indirect(rt, ctx, word(rt, word(rt, source) + 0x108u), {self, source, frame.at(0u)});
    }
    ctx.gpr[2] = self;
}

// Variadic wrapper with a 0x400-byte buffer.
void func_08ADF614(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 format = ctx.gpr[5];
    const u32 extra = ctx.gpr[6];
    GuestFrame frame(ctx, 0x430u);
    for (u32 reg = 7u; reg != 12u; ++reg) put(rt, frame.at(0x41Cu + (reg - 7u) * 4u), ctx.gpr[reg]);
    call(rt, ctx, 0x08B373ECu, {frame.at(0u), format, frame.at(0x41Cu)});
    call(rt, ctx, 0x08ADF54Cu, {self, frame.at(0u), extra});
}

// Takes the flag at +0x1A8 if free and releases it again (ll/sc pairs; threads here are cooperative).
void func_08B08FE4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 flag = word(rt, self) + 0x1A8u;
    if (word(rt, flag) == 0u) {
        put(rt, flag, 1u);
        const u32 again = word(rt, self) + 0x1A8u;
        if (word(rt, again) == 1u) put(rt, again, 0u);
    }
    ctx.gpr[2] = 1u;
}

// Asks a1 (virtual +0x9C) for a handler and tail-calls it on self.
void func_08B47E34(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 object = ctx.gpr[5];
    u32 handler = 0u;
    u32 argument = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 table = word(rt, object);
        const u32 owner = word(rt, self + 0x10u);
        const u32 method = word(rt, table + 0x9Cu);
        const u32 key = word(rt, owner + 0x14u);
        const u32 found = call_indirect(rt, ctx, method, {object, key, owner});
        if (found == 0u) return;
        handler = word(rt, found + 4u);
        if (handler == 0u) return;
        argument = word(rt, found + 8u);
    }
    gt::tail_call(ctx, handler, {self, argument});
}

// A column of the rotation matrix of the quaternion at a0, written to a1.
void func_08B4B954(Runtime &rt, AllegrexContext &ctx) {
    const u32 q = ctx.gpr[4];
    const u32 out = ctx.gpr[5];
    const float y = float_at(rt, q + 4u);
    const float z = float_at(rt, q + 8u);
    const float w = float_at(rt, q + 0xCu);
    const float x = float_at(rt, q);
    float a = 0.5f - psp_mul(y, y);
    const float yw = psp_mul(y, w);
    float b = psp_mul(z, x) - yw;
    a = a - psp_mul(z, z);
    const float c = psp_mul(y, x) + psp_mul(z, w);
    b = b + b;
    a = a + a;
    put_float(rt, out + 8u, b);
    put_float(rt, out, a);
    put_float(rt, out + 4u, c + c);
}

// Another column of the quaternion's rotation matrix.
void func_08B4B9B0(Runtime &rt, AllegrexContext &ctx) {
    const u32 q = ctx.gpr[4];
    const u32 out = ctx.gpr[5];
    const float z = float_at(rt, q + 8u);
    const float x = float_at(rt, q);
    const float w = float_at(rt, q + 0xCu);
    const float zz = psp_mul(z, z);
    const float y = float_at(rt, q + 4u);
    const float xw = psp_mul(x, w);
    float a = psp_mul(y, z);
    float c = 0.5f - zz;
    float b = psp_mul(x, y);
    const float zw = psp_mul(z, w);
    const float xx = psp_mul(x, x);
    a = a + xw;
    b = b - zw;
    c = c - xx;
    put_float(rt, out + 8u, a + a);
    put_float(rt, out, b + b);
    put_float(rt, out + 4u, c + c);
}

// The third column of the quaternion's rotation matrix.
void func_08B4BA0C(Runtime &rt, AllegrexContext &ctx) {
    const u32 q = ctx.gpr[4];
    const u32 out = ctx.gpr[5];
    const float x = float_at(rt, q);
    const float y = float_at(rt, q + 4u);
    const float w = float_at(rt, q + 0xCu);
    const float z = float_at(rt, q + 8u);
    float a = 0.5f - psp_mul(x, x);
    const float xw = psp_mul(x, w);
    float b = psp_mul(z, y) - xw;
    a = a - psp_mul(y, y);
    const float c = psp_mul(x, z) + psp_mul(y, w);
    b = b + b;
    a = a + a;
    put_float(rt, out + 4u, b);
    put_float(rt, out + 8u, a);
    put_float(rt, out, c + c);
}

// Adds the elements vb[0], vb[3], vb[6] to va[0], va[3], va[6].
void func_08B4D4F0(Runtime &rt, AllegrexContext &ctx) {
    const u32 base = ctx.gpr[4];
    const u32 index = ctx.gpr[5];
    const u32 other = base + ctx.gpr[6] * 4u;
    const u32 first = base + index * 4u;
    const u32 second = base + (index + 3u) * 4u;
    const u32 third = base + (index + 6u) * 4u;
    const float addend = float_at(rt, other);
    put_float(rt, first, float_at(rt, first) + addend);
    const float addend2 = float_at(rt, other + 0xCu);
    put_float(rt, second, float_at(rt, second) + addend2);
    const float addend3 = float_at(rt, other + 0x18u);
    put_float(rt, third, float_at(rt, third) + addend3);
    ctx.gpr[2] = second;
}

// True when the two 16-float blocks compare equal.
void func_08B4E660(Runtime &rt, AllegrexContext &ctx) {
    const u32 left = ctx.gpr[4];
    const u32 right = ctx.gpr[5];
    u32 result = 1u;
    for (u32 index = 0u; index != 0x10u; ++index) {
        if (!(float_at(rt, right + index * 4u) == float_at(rt, left + index * 4u))) {
            result = 0u;
            break;
        }
    }
    ctx.gpr[2] = result;
}

// Inverts the 2x2 matrix (f12 f13; f14 f15) into *a0..*a3 and returns the determinant.
void func_08B50D78(Runtime &rt, AllegrexContext &ctx) {
    const float a = ctx.fpr[12];
    const float b = ctx.fpr[13];
    const float c = ctx.fpr[14];
    const float d = ctx.fpr[15];
    const float ad = psp_mul(a, d);
    const float minus_b = -b;
    const float bc = psp_mul(b, c);
    const float minus_c = -c;
    const float determinant = ad - bc;
    if (!(determinant == 0.0f)) {
        const float inverse = 1.0f / determinant;
        const float m3 = psp_mul(a, inverse);
        const float m0 = psp_mul(d, inverse);
        const float m1 = psp_mul(inverse, minus_b);
        const float m2 = psp_mul(inverse, minus_c);
        put_float(rt, ctx.gpr[4], m0);
        put_float(rt, ctx.gpr[5], m1);
        put_float(rt, ctx.gpr[6], m2);
        put_float(rt, ctx.gpr[7], m3);
    }
    ctx.fpr[0] = determinant;
}

// Forwards four arguments to the singleton's method.
void func_08B808EC(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = ctx.gpr[4];
    const u32 second = ctx.gpr[5];
    const u32 third = ctx.gpr[6];
    const u32 fourth = ctx.gpr[7];
    u32 instance = 0u;
    {
        GuestFrame frame(ctx, 0x20u);
        instance = call(rt, ctx, 0x08B796C4u, {first, second, third, fourth});
    }
    gt::tail_call(ctx, 0x08B80874u, {instance, first, second, third, fourth});
}

// True when flag bit 0 is set, or the two points at +0x60 and +0x6C are equal.
void func_0889D240(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    u32 result = 1u;
    if ((word(rt, self) & 1u) == 0u) {
        if (!(float_at(rt, self + 0x60u) == float_at(rt, self + 0x6Cu)) ||
            !(float_at(rt, self + 0x64u) == float_at(rt, self + 0x70u)) ||
            !(float_at(rt, self + 0x68u) == float_at(rt, self + 0x74u)))
            result = 0u;
    }
    ctx.gpr[2] = result;
    ctx.gpr[3] = result;
}

// Initialises the transform: zero vectors with a w of 1 in the first and last.
void func_088CDEF0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    put(rt, self, 0u);
    put(rt, self + 4u, 0u);
    put(rt, self + 8u, 0u);
    put_float(rt, self + 0xCu, 1.0f);
    put(rt, self + 0x10u, 0u);
    put(rt, self + 0x18u, 0u);
    put(rt, self + 0x14u, 0u);
    put(rt, self + 0x1Cu, 0u);
    put(rt, self + 0x24u, 0u);
    put(rt, self + 0x20u, 0u);
    put(rt, self + 0x28u, 0u);
    put(rt, self + 0x30u, 0u);
    put(rt, self + 0x2Cu, 0u);
    put(rt, self + 0x34u, 0u);
    put_float(rt, self + 0x38u, 1.0f);
    put(rt, self + 0x40u, 0u);
    put(rt, self + 0x3Cu, 0u);
    ctx.gpr[2] = self + 0x34u;
}

// Converts the big-endian s16 rate of the record into a value per the byte divisor (180 when it is zero).
void func_088D6234(Runtime &rt, AllegrexContext &ctx) {
    const u32 record = word(rt, ctx.gpr[4]);
    const u32 divisor = rt.memory().load8(record + 0x61u);
    u32 result = 0xB4u;
    if (divisor != 0u) {
        const float scale = static_cast<float>(divisor) / std::bit_cast<float>(0x40666666u);
        const u32 raw = rt.memory().load16(record + 0x66u);
        const s32 swapped = static_cast<std::int16_t>(((raw & 0xFFu) << 8) | (raw >> 8));
        const float value = static_cast<float>(-swapped) / scale;
        result = static_cast<u32>(gt::trunc_word(psp_mul(value, 60.0f)));
    }
    ctx.gpr[2] = result;
    ctx.gpr[3] = result;
}

} // namespace shape_batch_39
} // namespace gt::game

#define SHAPE39(address, name, kind) GT_DECOMP(address, gt::game::shape_batch_39::name, gt::ReturnKind::kind)
SHAPE39(0x08B4D5B8u, func_08B4D5B8, Void);
SHAPE39(0x08B8C5DCu, func_08B8C5DC, DoubleWord);
SHAPE39(0x08BE92ACu, func_08BE92AC, DoubleWord);
SHAPE39(0x08BECBFCu, func_08BECBFC, DoubleWord);
SHAPE39(0x08BEE014u, func_08BEE014, DoubleWord);
SHAPE39(0x08BEFEB0u, func_08BEFEB0, DoubleWord);
SHAPE39(0x08BF1250u, func_08BF1250, DoubleWord);
SHAPE39(0x08BF3558u, func_08BF3558, DoubleWord);
SHAPE39(0x08BF3C00u, func_08BF3C00, DoubleWord);
SHAPE39(0x08BF4188u, func_08BF4188, DoubleWord);
SHAPE39(0x08BF49C0u, func_08BF49C0, DoubleWord);
SHAPE39(0x08BF5C88u, func_08BF5C88, DoubleWord);
SHAPE39(0x08BF7CE0u, func_08BF7CE0, DoubleWord);
SHAPE39(0x08BF9BECu, func_08BF9BEC, DoubleWord);
SHAPE39(0x08BFD4F8u, func_08BFD4F8, DoubleWord);
SHAPE39(0x08BFDFD0u, func_08BFDFD0, DoubleWord);
SHAPE39(0x08BFED5Cu, func_08BFED5C, DoubleWord);
SHAPE39(0x08BFFEC0u, func_08BFFEC0, DoubleWord);
SHAPE39(0x08C029B8u, func_08C029B8, DoubleWord);
SHAPE39(0x08C046E8u, func_08C046E8, DoubleWord);
SHAPE39(0x08C06928u, func_08C06928, DoubleWord);
SHAPE39(0x08C08150u, func_08C08150, DoubleWord);
SHAPE39(0x08C09864u, func_08C09864, DoubleWord);
SHAPE39(0x08C0B674u, func_08C0B674, DoubleWord);
SHAPE39(0x08C0C5F8u, func_08C0C5F8, DoubleWord);
SHAPE39(0x08C0F02Cu, func_08C0F02C, DoubleWord);
SHAPE39(0x08C0F6D0u, func_08C0F6D0, DoubleWord);
SHAPE39(0x08C10260u, func_08C10260, DoubleWord);
SHAPE39(0x08C10C38u, func_08C10C38, DoubleWord);
SHAPE39(0x08C125E0u, func_08C125E0, DoubleWord);
SHAPE39(0x08C13E78u, func_08C13E78, DoubleWord);
SHAPE39(0x08C14964u, func_08C14964, DoubleWord);
SHAPE39(0x08C1D6E0u, func_08C1D6E0, DoubleWord);
SHAPE39(0x08C1E108u, func_08C1E108, DoubleWord);
SHAPE39(0x08C1E5ECu, func_08C1E5EC, DoubleWord);
SHAPE39(0x08C26014u, func_08C26014, DoubleWord);
SHAPE39(0x08C28268u, func_08C28268, DoubleWord);
SHAPE39(0x08C29C24u, func_08C29C24, DoubleWord);
SHAPE39(0x08C2A3FCu, func_08C2A3FC, DoubleWord);
SHAPE39(0x08C2CA00u, func_08C2CA00, DoubleWord);
SHAPE39(0x08C2DCB0u, func_08C2DCB0, DoubleWord);
SHAPE39(0x08C36C98u, func_08C36C98, DoubleWord);
SHAPE39(0x08C37F44u, func_08C37F44, DoubleWord);
SHAPE39(0x08C3A060u, func_08C3A060, DoubleWord);
SHAPE39(0x08C446B0u, func_08C446B0, Void);
SHAPE39(0x08C446A8u, func_08C446A8, Void);
SHAPE39(0x08C7309Cu, func_08C7309C, Word);
SHAPE39(0x08C76DB0u, func_08C76DB0, Word);
SHAPE39(0x08881DC4u, func_08881DC4, Void);
SHAPE39(0x0891FFCCu, func_0891FFCC, Word);
SHAPE39(0x08955830u, func_08955830, Float);
SHAPE39(0x08968F44u, func_08968F44, Word);
SHAPE39(0x089B8EE4u, func_089B8EE4, Word);
SHAPE39(0x08AC1078u, func_08AC1078, Word);
SHAPE39(0x08AF8668u, func_08AF8668, Word);
SHAPE39(0x08B1AB64u, func_08B1AB64, Word);
SHAPE39(0x08B1B2A8u, func_08B1B2A8, Word);
SHAPE39(0x08C5573Cu, func_08C5573C, Word);
SHAPE39(0x08C6FFE8u, func_08C6FFE8, Word);
SHAPE39(0x08C72F14u, func_08C72F14, Word);
SHAPE39(0x08C72F60u, func_08C72F60, Word);
SHAPE39(0x08869E10u, func_08869E10, Word);
SHAPE39(0x089688BCu, func_089688BC, Word);
SHAPE39(0x08A93474u, func_08A93474, Word);
SHAPE39(0x08AEAABCu, func_08AEAABC, Word);
SHAPE39(0x08AF4C6Cu, func_08AF4C6C, Word);
SHAPE39(0x08AF6F1Cu, func_08AF6F1C, Word);
SHAPE39(0x08AFB844u, func_08AFB844, Word);
SHAPE39(0x08AFB894u, func_08AFB894, Word);
SHAPE39(0x08B4D600u, func_08B4D600, Void);
SHAPE39(0x08B7296Cu, func_08B7296C, Word);
SHAPE39(0x08B83080u, func_08B83080, Word);
SHAPE39(0x08C55504u, func_08C55504, Void);
SHAPE39(0x08C7388Cu, func_08C7388C, Word);
SHAPE39(0x08AB8B10u, func_08AB8B10, Void);
SHAPE39(0x08B4080Cu, func_08B4080C, Word);
SHAPE39(0x08B4EB1Cu, func_08B4EB1C, Void);
SHAPE39(0x08B82A1Cu, func_08B82A1C, Word);
SHAPE39(0x08B82A70u, func_08B82A70, Word);
SHAPE39(0x08B95540u, func_08B95540, Void);
SHAPE39(0x08C5D6FCu, func_08C5D6FC, Void);
SHAPE39(0x08C5D750u, func_08C5D750, Void);
SHAPE39(0x08C5D7A4u, func_08C5D7A4, Void);
SHAPE39(0x08956E9Cu, func_08956E9C, Word);
SHAPE39(0x08AD0608u, func_08AD0608, Float);
SHAPE39(0x08AE0D40u, func_08AE0D40, Word);
SHAPE39(0x08AF0DC8u, func_08AF0DC8, Word);
SHAPE39(0x08B4CF80u, func_08B4CF80, Void);
SHAPE39(0x08C737D0u, func_08C737D0, Word);
SHAPE39(0x08C739D0u, func_08C739D0, Word);
SHAPE39(0x0885E194u, func_0885E194, Void);
SHAPE39(0x08A141F0u, func_08A141F0, Void);
SHAPE39(0x08A70CE4u, func_08A70CE4, Word);
SHAPE39(0x08ADF614u, func_08ADF614, Word);
SHAPE39(0x08B08FE4u, func_08B08FE4, Word);
SHAPE39(0x08B47E34u, func_08B47E34, Word);
SHAPE39(0x08B4B954u, func_08B4B954, Void);
SHAPE39(0x08B4B9B0u, func_08B4B9B0, Void);
SHAPE39(0x08B4BA0Cu, func_08B4BA0C, Void);
SHAPE39(0x08B4D4F0u, func_08B4D4F0, Void);
SHAPE39(0x08B4E660u, func_08B4E660, Word);
SHAPE39(0x08B50D78u, func_08B50D78, Float);
SHAPE39(0x08B808ECu, func_08B808EC, Word);
SHAPE39(0x0889D240u, func_0889D240, Word);
SHAPE39(0x088CDEF0u, func_088CDEF0, Void);
SHAPE39(0x088D6234u, func_088D6234, Word);
