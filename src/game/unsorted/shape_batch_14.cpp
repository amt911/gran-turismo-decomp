// shape_batch_14: one function per code shape that had no decompiled sibling (tools.function_list added them on 2026-12-22). Written from the asm;
// the siblings that differ only in constants are written by tools.family_clone from these bodies.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace shape_batch_14 {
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
[[maybe_unused]] s32 trunc_w_s(float value) {
    if (value < -2147483648.0f) return static_cast<std::int32_t>(0x80000000u);  // Allegrex saturates both ways
    if (!(value < 2147483648.0f)) return 0x7FFFFFFF;
    return static_cast<s32>(value);
}
} // namespace

void func_08AE3A64(Runtime &rt, AllegrexContext &ctx) {
    // Visits the chain of nodes from self+0x18, handing each an {8, value} record and marking it.
    const u32 head = word(rt, ctx.gpr[4] + 0x18u);
    u32 flag = static_cast<u32>(static_cast<s32>(word(rt, head + 8u)) < 0);
    u32 node = flag == 0u ? head : 0u;
    const u32 value = word(rt, ctx.gpr[5] + 4u);
    ctx.gpr[2] = flag;
    if (node == 0u) return;
    GuestFrame frame(ctx, 0x60u);
    while (node != 0u) {
        put(rt, frame.at(0u), 8u);
        put(rt, frame.at(4u), value);
        call(rt, ctx, 0x08AE85E8u, {static_cast<u32>(static_cast<std::int16_t>(rt.memory().load16(node + 0x1Au))), frame.at(0u)});
        u32 next = word(rt, node + 4u);
        rt.memory().store8(node + 0x55u, 1u);
        flag = static_cast<u32>(static_cast<s32>(word(rt, next + 8u)) < 0);
        if (flag != 0u) next = 0u;
        ctx.gpr[2] = flag;
        node = next;
    }
}

void func_08B0AB24(Runtime &rt, AllegrexContext &ctx) {
    // Under the queue's lock, pops bytes from the 16-entry ring until the top byte of the word is filled or it is empty.
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08B344E0u, {self + 0x48u});
    u32 value = 0u;
    u32 index = word(rt, self + 4u);
    const u32 end = word(rt, self);
    if (index != end) {
        do {
            const u32 byte = rt.memory().load8(self + (index << 2) + 8u);
            value = (value << 8) | byte;
            index = (index + 1u) & 0xFu;
        } while (index != end && (value & 0xFF000000u) == 0u);
    }
    call(rt, ctx, 0x08B3457Cu, {self + 0x48u});
    ctx.gpr[2] = value;
}

void func_0880B0F8(Runtime &rt, AllegrexContext &ctx) {
    // Builds a string from the object in *a3 and, if it is not the shared empty one, drops its reference.
    const u32 count = ctx.gpr[6];
    const u32 holder = ctx.gpr[7];
    GuestFrame frame(ctx, 0x20u);
    if (static_cast<s32>(count) <= 0) return;
    const u32 object = word(rt, holder);
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9832Cu});
    call_indirect(rt, ctx, word(rt, word(rt, object) + 0xCu), {frame.at(4u), object});
    call(rt, ctx, 0x088171E4u, {word(rt, frame.at(4u))});
    const u32 text = word(rt, frame.at(4u));
    const u32 rep = text - 0xCu;
    ctx.gpr[2] = 0x08D74FD0u;
    if (rep != 0x08D74FD0u) {
        const u32 left = call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu});
        if (static_cast<s32>(left) <= 0) call(rt, ctx, 0x08B8542Cu, {rep, frame.at(0u)});
    }
}

void func_088928FC(Runtime &rt, AllegrexContext &ctx) {
    // Hands each entry of a byte-swapped table to the object's handler.
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    const u32 table = call(rt, ctx, 0x0888F548u, {self + 8u});
    for (u32 index = 0u; static_cast<s32>(index) < static_cast<s32>(__builtin_bswap32(word(rt, table + 0xD8u))); ++index) {
        const u32 offset = __builtin_bswap32(word(rt, table + 0xDCu));
        const u32 first = word(rt, self + 0x8Cu);
        const u32 second = word(rt, self + 0x94u);
        const u32 entry = (index << 5) + offset;
        call(rt, ctx, 0x088921E0u, {self, table, index, __builtin_bswap32(word(rt, entry)), first, second, 1u});
    }
    ctx.gpr[2] = 0u;
}

void func_089058D8(Runtime &rt, AllegrexContext &ctx) {
    // Builds a scaled and translated 3x3 matrix (rows of three floats at a2) from a0 and a1.
    const u32 source = ctx.gpr[4];
    const u32 offsets = ctx.gpr[5];
    const u32 out = ctx.gpr[6];
    const u32 width_bits = word(rt, source + 0x28u);
    float scale_x = float_at(rt, offsets + 8u);
    const u32 height_bits = word(rt, source + 0x2Cu);
    const float width = static_cast<float>(static_cast<s32>(width_bits));
    float scale_y = float_at(rt, offsets + 0xCu);
    const float height = static_cast<float>(static_cast<s32>(height_bits));
    const float first = float_at(rt, source + 4u);
    scale_x = scale_x / width;
    scale_y = scale_y / height;
    put_float(rt, out, psp_mul(scale_x, first));
    put_float(rt, out + 0xCu, psp_mul(scale_x, float_at(rt, source + 0x10u)));
    const float move_x = float_at(rt, offsets);
    put_float(rt, out + 0x18u, float_at(rt, source + 0x1Cu) + move_x);
    put_float(rt, out + 4u, psp_mul(scale_y, float_at(rt, source + 8u)));
    put_float(rt, out + 0x10u, psp_mul(scale_y, float_at(rt, source + 0x14u)));
    const float base_y = float_at(rt, source + 0x20u);
    const float move_y = float_at(rt, offsets + 4u);
    put_float(rt, out + 0x20u, 1.0f);
    const float total = base_y + move_y;
    put_float(rt, out + 8u, 1.0f);
    put_float(rt, out + 0x1Cu, total);
    put_float(rt, out + 0x14u, 1.0f);
    ctx.fpr[0] = total;
}

void func_0892946C(Runtime &rt, AllegrexContext &ctx) {
    // Merges a flag word from the object's source with two device checks into one button-like mask.
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    const u32 flags = call(rt, ctx, 0x0892795Cu, {word(rt, self + 8u)});
    const u32 device = word(rt, self + 8u);
    const u32 high = (flags & 0x400u) != 0u ? 0x1000u : 0u;
    const u32 enabled = rt.memory().load8(device + 0x1FCEu);
    const u32 low = flags & 0x3FFu;
    const u32 extra = flags & 0x800u;
    const u32 extra_bit = extra != 0u ? 0x2000u : 0u;
    const u32 mask = (enabled != 0u ? 0x800u : 0u) | extra_bit | high | low;
    const u32 blocked = call(rt, ctx, 0x089277BCu, {device, low, extra, enabled});
    const u32 ready = blocked != 0u ? 0u : 0x400u;
    const u32 top = (flags & 0x1000u) != 0u ? 0x4000u : 0u;
    ctx.gpr[3] = ready | mask;
    ctx.gpr[2] = top | ready | mask;
}

void func_089BA928(Runtime &rt, AllegrexContext &ctx) {
    // Notifies the listener, then calls every child of every group of this object with it.
    const u32 self = ctx.gpr[4];
    const u32 listener = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    const u32 vtable = word(rt, listener);
    ctx.gpr[2] = vtable;
    const u32 notify = word(rt, vtable + 8u);
    ctx.gpr[3] = notify;
    call(rt, ctx, notify, {listener, self});
    u32 group = word(rt, self + 0x44u);
    while (group != 0u) {
        u32 child = word(rt, group + 0xCu);
        while (child != 0u) {
            call_indirect(rt, ctx, word(rt, word(rt, child) + 0x134u), {child, listener});
            child = word(rt, child + 0x54u);
        }
        group = word(rt, group + 0x18u);
    }
}

void func_089D6944(Runtime &rt, AllegrexContext &ctx) {
    // Piecewise curve of f12 (split at 0.5) from f13 towards f14, using two helper curves.
    const float time = ctx.fpr[12];
    const float base = ctx.fpr[13];
    const float target = ctx.fpr[14];
    const float doubled = time + time;
    GuestFrame frame(ctx, 0x20u);
    if (time < 0.5f) {
        const GuestResult inner = call_guest(rt, ctx, 0x089D68FCu, {}, {doubled, 0.0f});
        ctx.gpr[2] = inner.v0;
        ctx.gpr[3] = inner.v1;
        ctx.fpr[0] = base + psp_mul(inner.f0, 0.5f);
        return;
    }
    const GuestResult inner = call_guest(rt, ctx, 0x089D6804u, {}, {doubled - 1.0f, 0.0f});
    ctx.gpr[2] = inner.v0;
    ctx.gpr[3] = inner.v1;
    const float first = psp_mul(inner.f0, 0.5f);
    const float second = psp_mul(target, 0.5f);
    ctx.fpr[0] = first + second + base;
}

void func_08A53134(Runtime &rt, AllegrexContext &ctx) {
    // Looks a key up in the set at +0x38; assigns the found string, or falls back when absent.
    const u32 self = ctx.gpr[4];
    const u32 out = ctx.gpr[5];
    const u32 key = ctx.gpr[6];
    GuestFrame frame(ctx, 0x20u);
    const u32 found = call(rt, ctx, 0x08C1D1ACu, {self + 0x38u, key, key});
    if (self + 0x3Cu == found) {
        call(rt, ctx, 0x08A7D708u, {self, out, key});
        return;
    }
    call(rt, ctx, 0x08A55E14u, {frame.at(0u), key, key});
    if (out != frame.at(0u)) call(rt, ctx, 0x08A5BAD8u, {out, word(rt, frame.at(0u))});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}

void func_08A802E0(Runtime &rt, AllegrexContext &ctx) {
    // Creates a 0x1C-byte object and returns it through a smart pointer assigned to a1.
    const u32 first = ctx.gpr[4];
    const u32 out = ctx.gpr[5];
    const u32 second = ctx.gpr[6];
    GuestFrame frame(ctx, 0x30u);
    const u32 object = call(rt, ctx, 0x08A5BC20u, {0x1Cu, 4u});
    call(rt, ctx, 0x08A80608u, {object, second, first});
    put(rt, frame.at(0u), object);
    call(rt, ctx, 0x08A80B54u, {frame.at(4u), frame.at(0u)});
    if (out != frame.at(4u)) call(rt, ctx, 0x08A5BAD8u, {out, word(rt, frame.at(4u))});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(4u)});
}

void func_08AFA7E8(Runtime &rt, AllegrexContext &ctx) {
    // True when all six slots accept the request; stops at the first refusal.
    const u32 slots = ctx.gpr[4] + 0x2Cu;
    const u32 kind = ctx.gpr[5] & 0xFFu;
    const u32 first = ctx.gpr[6];
    const u32 second = ctx.gpr[7];
    GuestFrame frame(ctx, 0x20u);
    for (u32 slot = 0u; slot != 6u; ++slot) {
        if (call(rt, ctx, 0x08B52D50u, {slots, slot, second, kind, first}) == 0u) return;
    }
    ctx.gpr[2] = 1u;
}

void func_08B59728(Runtime &rt, AllegrexContext &ctx) {
    // Encodes each pending bit of the object's state into a word of the output stream and marks it sent.
    const u32 self = ctx.gpr[4];
    u32 current = word(rt, self + 0x70u) & 0x3FFFFu;
    const u32 sent = word(rt, self + 0x40u);
    const u32 dirty = word(rt, self + 0x44u);
    const u32 mask = word(rt, self + 0x48u);
    const u32 changed = (current ^ sent) | dirty;
    u32 pending = changed & mask;
    ctx.gpr[2] = changed;
    ctx.gpr[3] = mask;
    if (pending == 0u) return;
    const u32 keep = ~pending;
    const u32 next_sent = (keep & sent) | (current & pending);
    u32 out = word(rt, self + 0x5Cu);
    const u32 next_dirty = dirty & keep;
    put(rt, self + 0x44u, next_dirty);
    put(rt, self + 0x40u, next_sent);
    u32 position = 0x37u;
    u32 packed = 0u;
    u32 last_bit = 0u;
    do {
        const u32 skip = static_cast<u32>(std::countl_zero(pending));
        current <<= (skip & 31u);
        position = position - skip - 1u;
        last_bit = current >> 31;
        const u32 shifted = pending << (skip & 31u);
        packed = (position << 24) | last_bit;
        pending = shifted << 1;
        put(rt, out, packed);
        current <<= 1;
        out += 4u;
    } while (pending != 0u);
    put(rt, self + 0x5Cu, out);
    ctx.gpr[2] = packed;
    ctx.gpr[3] = last_bit;
}

void func_08B9EFE8(Runtime &rt, AllegrexContext &ctx) {
    // Allocates a holder for the value at a2 and swaps it into *a1, destroying the old one.
    const u32 slot = ctx.gpr[5];
    const u32 source = ctx.gpr[6];
    GuestFrame frame(ctx, 0x10u);
    const u32 object = call(rt, ctx, 0x08B62344u, {0x14u, slot, source});
    put(rt, object, 0x08CC0DF8u);
    const u32 first = word(rt, source);
    const u32 second = word(rt, source + 4u);
    const u32 third = word(rt, source + 8u);
    put(rt, object + 4u, first);
    put(rt, object + 8u, second);
    put(rt, object + 0xCu, third);
    rt.memory().store8(object + 0x10u, rt.memory().load8(source + 0xCu));
    const u32 old = word(rt, slot);
    put(rt, slot, object);
    if (old == 0u) {
        ctx.gpr[2] = object;
        return;
    }
    const u32 vtable = word(rt, old);
    ctx.gpr[2] = vtable;
    const u32 destroy = word(rt, vtable + 4u);
    ctx.gpr[25] = destroy;
    gt::tail_call(ctx, destroy, {old, third});
}
// func_08B9EFE8 with other constants:
void func_08BC3CE8(Runtime &rt, AllegrexContext &ctx) {
    // Allocates a holder for the value at a2 and swaps it into *a1, destroying the old one.
    const u32 slot = ctx.gpr[5];
    const u32 source = ctx.gpr[6];
    GuestFrame frame(ctx, 0x10u);
    const u32 object = call(rt, ctx, 0x08B62344u, {0x14u, slot, source});
    put(rt, object, 0x08CC4D00u);
    const u32 first = word(rt, source);
    const u32 second = word(rt, source + 4u);
    const u32 third = word(rt, source + 8u);
    put(rt, object + 4u, first);
    put(rt, object + 8u, second);
    put(rt, object + 0xCu, third);
    rt.memory().store8(object + 0x10u, rt.memory().load8(source + 0xCu));
    const u32 old = word(rt, slot);
    put(rt, slot, object);
    if (old == 0u) {
        ctx.gpr[2] = object;
        return;
    }
    const u32 vtable = word(rt, old);
    ctx.gpr[2] = vtable;
    const u32 destroy = word(rt, vtable + 4u);
    ctx.gpr[25] = destroy;
    gt::tail_call(ctx, destroy, {old, third});
}

void func_08B9F138(Runtime &rt, AllegrexContext &ctx) {
    // Allocates a holder for the four words at a2 and swaps it into *a1, destroying the old one.
    const u32 slot = ctx.gpr[5];
    const u32 source = ctx.gpr[6];
    GuestFrame frame(ctx, 0x10u);
    const u32 object = call(rt, ctx, 0x08B62344u, {0x14u, slot, source});
    put(rt, object, 0x08CC0C28u);
    const u32 first = word(rt, source);
    const u32 second = word(rt, source + 4u);
    const u32 fourth = word(rt, source + 0xCu);
    const u32 third = word(rt, source + 8u);
    put(rt, object + 8u, second);
    put(rt, object + 4u, first);
    put(rt, object + 0xCu, third);
    put(rt, object + 0x10u, fourth);
    const u32 old = word(rt, slot);
    put(rt, slot, object);
    if (old == 0u) {
        ctx.gpr[2] = object;
        return;
    }
    const u32 vtable = word(rt, old);
    ctx.gpr[2] = vtable;
    const u32 destroy = word(rt, vtable + 4u);
    ctx.gpr[25] = destroy;
    gt::tail_call(ctx, destroy, {old, third, fourth});
}
// func_08B9F138 with other constants:
void func_08BB9B04(Runtime &rt, AllegrexContext &ctx) {
    // Allocates a holder for the four words at a2 and swaps it into *a1, destroying the old one.
    const u32 slot = ctx.gpr[5];
    const u32 source = ctx.gpr[6];
    GuestFrame frame(ctx, 0x10u);
    const u32 object = call(rt, ctx, 0x08B62344u, {0x14u, slot, source});
    put(rt, object, 0x08CC3D88u);
    const u32 first = word(rt, source);
    const u32 second = word(rt, source + 4u);
    const u32 fourth = word(rt, source + 0xCu);
    const u32 third = word(rt, source + 8u);
    put(rt, object + 8u, second);
    put(rt, object + 4u, first);
    put(rt, object + 0xCu, third);
    put(rt, object + 0x10u, fourth);
    const u32 old = word(rt, slot);
    put(rt, slot, object);
    if (old == 0u) {
        ctx.gpr[2] = object;
        return;
    }
    const u32 vtable = word(rt, old);
    ctx.gpr[2] = vtable;
    const u32 destroy = word(rt, vtable + 4u);
    ctx.gpr[25] = destroy;
    gt::tail_call(ctx, destroy, {old, third, fourth});
}
void func_08BC3F18(Runtime &rt, AllegrexContext &ctx) {
    // Allocates a holder for the four words at a2 and swaps it into *a1, destroying the old one.
    const u32 slot = ctx.gpr[5];
    const u32 source = ctx.gpr[6];
    GuestFrame frame(ctx, 0x10u);
    const u32 object = call(rt, ctx, 0x08B62344u, {0x14u, slot, source});
    put(rt, object, 0x08CC4458u);
    const u32 first = word(rt, source);
    const u32 second = word(rt, source + 4u);
    const u32 fourth = word(rt, source + 0xCu);
    const u32 third = word(rt, source + 8u);
    put(rt, object + 8u, second);
    put(rt, object + 4u, first);
    put(rt, object + 0xCu, third);
    put(rt, object + 0x10u, fourth);
    const u32 old = word(rt, slot);
    put(rt, slot, object);
    if (old == 0u) {
        ctx.gpr[2] = object;
        return;
    }
    const u32 vtable = word(rt, old);
    ctx.gpr[2] = vtable;
    const u32 destroy = word(rt, vtable + 4u);
    ctx.gpr[25] = destroy;
    gt::tail_call(ctx, destroy, {old, third, fourth});
}

void func_0889AA94(Runtime &rt, AllegrexContext &ctx) {
    // Adds the duration (f12 seconds, in milliseconds) to the clock and tells the attached listeners.
    const u32 self = ctx.gpr[4];
    const u32 mode = ctx.gpr[5];
    const float seconds = ctx.fpr[12];
    const float millis = psp_mul(seconds, 1000.0f);
    const u32 clock = word(rt, self + 0xB00u);
    const u32 owner = word(rt, self + 0x20u);
    put(rt, self + 0xB04u, mode);
    put_float(rt, self + 0xAFCu, seconds);
    const u32 total = clock + static_cast<u32>(trunc_w_s(millis));
    put(rt, self + 0xB00u, total);
    {
        GuestFrame frame(ctx, 0x10u);
        if (owner != 0u) {
            const u32 listener = word(rt, owner + 8u);
            if (listener != 0u) {
                const u32 target = word(rt, listener + 0x68u);
                call(rt, ctx, 0x08AF8214u, {word(rt, target), target, self});
            }
        }
    }
    const u32 extra = word(rt, self + 0x68u);
    ctx.gpr[2] = extra;
    if (extra == 0u) return;
    const u32 target = word(rt, extra + 0x68u);
    ctx.gpr[2] = target;
    gt::tail_call(ctx, 0x08AF8214u, {word(rt, target), target, self});
}

void func_08989314(Runtime &rt, AllegrexContext &ctx) {
    // Advances the object's timers when it is active, otherwise only raises its pending flag.
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        if (call(rt, ctx, 0x08988F1Cu, {self}) == 0u) {
            if ((word(rt, self + 0xE4u) & 4u) != 0u) rt.memory().store8(self + 0x1B4u, 1u);
            ctx.gpr[2] = 1u;
            return;
        }
        call(rt, ctx, 0x08988F24u, {self, 0u});
        if (rt.memory().load8(self + 0x128u) == 0u && rt.memory().load8(self + 0x126u) != 0u) put(rt, self + 0x1ECu, 0u);
        const u32 reset = rt.memory().load8(self + 0x1E9u);
        ctx.gpr[2] = reset;
        if (reset != 0u) {
            put(rt, self + 0x1ECu, 0u);
            put(rt, self + 0x1F0u, 0u);
        }
    }
    ctx.fpr[12] = float_at(rt, self + 0x1ECu);
    ctx.fpr[13] = float_at(rt, self + 0x1F0u);
    gt::tail_call(ctx, 0x08966CF0u, {self});
}

void func_089D6730(Runtime &rt, AllegrexContext &ctx) {
    // Two-piece quartic easing of 2*f12 with overshoot f15, scaled by f14/2 and offset by f13.
    const float time = ctx.fpr[12] + ctx.fpr[12];
    const float base = ctx.fpr[13];
    const float half = psp_mul(ctx.fpr[14], 0.5f);
    const float overshoot = psp_mul(ctx.fpr[15], std::bit_cast<float>(0x3FC33333u));
    const float back = time - 2.0f;
    const float time_squared = psp_mul(time, time);
    const float back_squared = psp_mul(back, back);
    if (time < 1.0f) {
        const float inner = psp_mul(time, overshoot + 1.0f) - overshoot;
        ctx.fpr[0] = base + psp_mul(half, psp_mul(time_squared, inner));
        return;
    }
    const float inner = overshoot + psp_mul(back, overshoot + 1.0f);
    const float curve = psp_mul(back_squared, inner) + 2.0f;
    ctx.fpr[0] = psp_mul(half, curve) + base;
}

void func_08A24A54(Runtime &rt, AllegrexContext &ctx) {
    // Builds a string for a1 through two temporaries and assigns it to the string at a0.
    const u32 out = ctx.gpr[4];
    const u32 key = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x08A98A70u, {frame.at(4u), key});
    call(rt, ctx, 0x08A23C8Cu, {frame.at(0u), key});
    const u32 object = word(rt, frame.at(0u));
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CAACE0u});
    call(rt, ctx, 0x08A24A4Cu, {object, frame.at(4u)});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
    if (out != frame.at(4u)) call(rt, ctx, 0x08A5BAD8u, {out, word(rt, frame.at(4u))});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(4u)});
}
// func_08A24A54 with other constants:
void func_08A24B0C(Runtime &rt, AllegrexContext &ctx) {
    // Builds a string for a1 through two temporaries and assigns it to the string at a0.
    const u32 out = ctx.gpr[4];
    const u32 key = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x08A98A70u, {frame.at(4u), key});
    call(rt, ctx, 0x08A23C8Cu, {frame.at(0u), key});
    const u32 object = word(rt, frame.at(0u));
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CAACE0u});
    call(rt, ctx, 0x08A24B04u, {object, frame.at(4u)});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
    if (out != frame.at(4u)) call(rt, ctx, 0x08A5BAD8u, {out, word(rt, frame.at(4u))});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(4u)});
}

void func_08AC16E0(Runtime &rt, AllegrexContext &ctx) {
    // Adds f12 (as 16-bit fixed point) to the accumulator and passes the step to every entry.
    const u32 self = ctx.gpr[4];
    const float scaled = psp_mul(ctx.fpr[12], 65535.0f);
    GuestFrame frame(ctx, 0x20u);
    const u32 step = static_cast<u32>(trunc_w_s(scaled));
    ctx.fpr[12] = std::bit_cast<float>(step);
    const u32 sum = step + word(rt, self + 0x40u);
    const u32 count = rt.memory().load16(self + 0x3Cu);
    put(rt, self + 0x40u, sum);
    ctx.gpr[2] = sum;
    if (count == 0u) return;
    u32 index = 0u;
    u32 offset = 0u;
    do {
        const u32 entries = word(rt, self + 0x38u);
        ++index;
        call(rt, ctx, 0x08AC2324u, {offset + entries, step});
        offset += 0x2Cu;
    } while (index < rt.memory().load16(self + 0x3Cu));
    ctx.gpr[2] = 0u;
}

void func_08C225FC(Runtime &rt, AllegrexContext &ctx) {
    // Appends a1's value to the vector held by the second object, growing it when it is full.
    const u32 source = ctx.gpr[5];
    u32 value = 0u;
    u32 vector = 0u;
    u32 end = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        value = call(rt, ctx, 0x08A6158Cu, {source});
        const u32 holder = call(rt, ctx, 0x08A61594u, {source});
        vector = word(rt, holder) + 0x14u;
        end = word(rt, vector + 4u);
        const u32 capacity = word(rt, vector + 8u);
        ctx.gpr[2] = capacity;
        ctx.gpr[3] = end;
        if (end != capacity) {
            if (end != 0u) {
                call(rt, ctx, 0x08A76ABCu, {end, value, value});
                end = word(rt, vector + 4u);
            }
            end += 4u;
            put(rt, vector + 4u, end);
            ctx.gpr[3] = end;
            return;
        }
    }
    gt::tail_call(ctx, 0x08B8A03Cu, {vector, end, value});
}

void func_088BBBAC(Runtime &rt, AllegrexContext &ctx) {
    // Clamps the entry's time (kinds 3 and 4), reports in *a2 whether the clock has reached it.
    const u32 entry = word(rt, ctx.gpr[5] + 0x24u);
    const u32 context = ctx.gpr[5] + 4u;
    const u32 out = ctx.gpr[6];
    const u32 kind = rt.memory().load8(entry + 0x12u);
    float time = float_at(rt, entry + 0x1Cu);
    u32 reached = 0u;
    if (kind == 3u || kind == 4u) {
        if (kind == 4u) {
            const float limit = float_at(rt, entry + 0x18u);
            time = float_at(rt, entry + 0x1Cu);
            if (!(time < limit)) time = limit;
        }
        const float clock = float_at(rt, word(rt, context + 4u) + 0x6C4u);
        reached = time <= clock ? 1u : 0u;
    }
    if (out != 0u) put(rt, out, reached);
    ctx.gpr[2] = reached;
    ctx.fpr[0] = time;
}

void func_08AC4C24(Runtime &rt, AllegrexContext &ctx) {
    // Applies operation a1 to the 64-bit position at +0x120: set (0), advance from here (1) or from the end (2).
    const u32 self = ctx.gpr[4];
    const u32 operation = ctx.gpr[5];
    const u32 low = ctx.gpr[6];
    const u32 high = ctx.gpr[7];
    u32 result_low = 0u;
    u32 result_high = 0u;
    if (operation == 1u) {
        const u32 current_low = word(rt, self + 0x120u);
        const u32 current_high = word(rt, self + 0x124u);
        result_low = low + current_low;
        result_high = high + current_high + (result_low < low ? 1u : 0u);
        put(rt, self + 0x120u, result_low);
        put(rt, self + 0x124u, result_high);
    } else if (operation == 2u) {
        const u32 size = word(rt, self + 0x10u);
        const u32 size_low = word(rt, size + 0xB8u);
        const u32 size_high = word(rt, size + 0xBCu);
        result_low = size_low + low;
        result_high = size_high + high + (result_low < size_low ? 1u : 0u);
        put(rt, self + 0x120u, result_low);
        put(rt, self + 0x124u, result_high);
    } else if (operation == 0u) {
        result_low = low;
        result_high = high;
        put(rt, self + 0x120u, result_low);
        put(rt, self + 0x124u, result_high);
    } else {
        result_low = word(rt, self + 0x120u);
        result_high = word(rt, self + 0x124u);
    }
    ctx.gpr[2] = result_low;
    ctx.gpr[3] = result_high;
}

void func_08B595C8(Runtime &rt, AllegrexContext &ctx) {
    // Writes the two scissor/offset commands for the clamped, scaled view origin to the display list.
    const u32 self = ctx.gpr[4];
    const float e = float_at(rt, self + 0x160u);
    const float d = float_at(rt, self + 0x150u);
    const float c = float_at(rt, self + 0x14Cu);
    const float f = float_at(rt, self + 0x15Cu);
    const float x_delta = psp_mul(d, e);
    float x = float_at(rt, self + 0x158u);
    const float y_delta = psp_mul(c, f);
    float y = float_at(rt, self + 0x154u);
    x = x + x_delta;
    y = y + y_delta;
    const float scale = float_at(rt, 0x08CB6208u);
    const u32 base_y = rt.memory().load16(self + 0xAEu);
    x = psp_mul(x, scale);
    y = psp_mul(y, scale);
    const u32 base_x = rt.memory().load16(self + 0xACu);
    const u32 list = word(rt, self + 0x5Cu);
    const s32 ix = trunc_w_s(x);
    const s32 iy = trunc_w_s(y);
    const u32 second = static_cast<u32>(ix < 15 ? ix : 15) - 8u + base_y;
    const u32 first = static_cast<u32>(iy < 15 ? iy : 15) - 8u + base_x;
    put(rt, list, 0x4C000000u | (first & 0xFFFFu));
    put(rt, list + 4u, 0x4D000000u | (second & 0xFFFFu));
    put(rt, self + 0x5Cu, list + 8u);
    ctx.gpr[2] = list + 8u;
    ctx.gpr[3] = second;
}

void func_08BB8F14(Runtime &rt, AllegrexContext &ctx) {
    // Destructor: destroys the two 0x408-byte members, the list at +4, then the base.
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x20u);
        put(rt, self, 0x08CC3B30u);
        call(rt, ctx, 0x088F6284u, {self + 0x844u});
        const u32 first = self + 0x30u;
        u32 member = self + 0x840u;
        if (first != 0u && first != member) {
            u32 header = self + 0x438u;
            u32 left = 2u;
            do {
                const u32 vtable = word(rt, header);
                member -= 0x408u;
                --left;
                const u32 destroy = word(rt, vtable);
                ctx.gpr[2] = vtable;
                ctx.gpr[3] = destroy;
                header -= 0x408u;
                call(rt, ctx, destroy, {member});
            } while (left != 0u);
        }
        call(rt, ctx, 0x08B28DC4u, {self + 4u});
    }
    gt::tail_call(ctx, 0x08AF20E8u, {self});
}

void func_08BC3D94(Runtime &rt, AllegrexContext &ctx) {
    // Allocates a holder for the five words at a2 and swaps it into *a1, destroying the old one.
    const u32 slot = ctx.gpr[5];
    const u32 source = ctx.gpr[6];
    GuestFrame frame(ctx, 0x10u);
    const u32 object = call(rt, ctx, 0x08B62344u, {0x18u, slot, source});
    put(rt, object, 0x08CC4970u);
    const u32 first = word(rt, source);
    const u32 second = word(rt, source + 4u);
    const u32 fifth = word(rt, source + 0x10u);
    const u32 third = word(rt, source + 8u);
    const u32 fourth = word(rt, source + 0xCu);
    put(rt, object + 8u, second);
    put(rt, object + 4u, first);
    put(rt, object + 0xCu, third);
    put(rt, object + 0x10u, fourth);
    put(rt, object + 0x14u, fifth);
    const u32 old = word(rt, slot);
    put(rt, slot, object);
    if (old == 0u) {
        ctx.gpr[2] = object;
        return;
    }
    const u32 vtable = word(rt, old);
    ctx.gpr[2] = vtable;
    const u32 destroy = word(rt, vtable + 4u);
    ctx.gpr[25] = destroy;
    gt::tail_call(ctx, destroy, {old, third, fourth, fifth});
}

void func_08C214B4(Runtime &rt, AllegrexContext &ctx) {
    // When the found object says so, replaces the value of the entry with a fresh string.
    const u32 self = ctx.gpr[4];
    const u32 key = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    const u32 holder = call(rt, ctx, 0x08A6158Cu, {key});
    const u32 object = word(rt, holder);
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB0284u});
    if (call_indirect(rt, ctx, word(rt, word(rt, object) + 0x30u), {object}) == 0u) return;
    call(rt, ctx, 0x08A61DD4u, {key, word(rt, self + 8u)});
    call(rt, ctx, 0x08A97A6Cu, {frame.at(0u), 1u});
    call(rt, ctx, 0x08A61584u, {key, frame.at(0u)});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}

void func_08804578(Runtime &rt, AllegrexContext &ctx) {
    // Static constructor/destructor pair for two globals (a0: 1 construct, 0 destroy; a1: 0xFFFF priority).
    const u32 construct = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    if (construct == 1u) {
        ctx.gpr[2] = 0xFFFFu;
        if (priority != 0xFFFFu) return;
        call(rt, ctx, 0x08B84C34u, {0x08CE143Cu, 0x08C97718u, 0x08CDC508u});
        gt::tail_call(ctx, 0x08B84C84u, {0x08CE1428u, 0x08C9772Cu, 0x80u});
        return;
    }
    ctx.gpr[2] = 1u;
    if (construct != 0u) return;
    ctx.gpr[2] = 0xFFFFu;
    if (priority != 0xFFFFu) return;
    call(rt, ctx, 0x08B84D4Cu, {0x08CE1428u});
    gt::tail_call(ctx, 0x08B84D5Cu, {0x08CE143Cu});
}

void func_08880760(Runtime &rt, AllegrexContext &ctx) {
    // Starts the request once: stores the 64-bit handle and, unless it is -1, marks the object busy.
    const u32 self = ctx.gpr[4];
    const u32 owner = ctx.gpr[5];
    const u32 request = ctx.gpr[6];
    GuestFrame frame(ctx, 0x10u);
    u32 started = 0u;
    if (word(rt, self) == 0u) {
        const u32 low = call(rt, ctx, 0x08931014u, {request});
        const u32 high = ctx.gpr[3];
        put(rt, self + 0x28u, low);
        put(rt, self + 0x2Cu, high);
        const u32 stored = word(rt, self + 0x28u);
        if (stored != 0xFFFFFFFFu || word(rt, self + 0x2Cu) != stored) {
            put(rt, self, 6u);
            call(rt, ctx, 0x0886BC14u, {owner});
            put(rt, self + 0x38u, word(rt, self + 0x38u) | 2u);
            started = 1u;
        }
    }
    ctx.gpr[2] = started;
    ctx.gpr[3] = started;
}

void func_08892140(Runtime &rt, AllegrexContext &ctx) {
    // Rebuilds the object's entries from its byte-swapped table.
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x20u);
        call(rt, ctx, 0x08890068u, {self + 8u});
        const u32 table = call(rt, ctx, 0x0888F548u, {self + 8u});
        for (u32 index = 0u; static_cast<s32>(index) < static_cast<s32>(__builtin_bswap32(word(rt, table + 0xD8u))); ++index) {
            const u32 offset = __builtin_bswap32(word(rt, table + 0xDCu));
            const u32 target = word(rt, self + 0x90u);
            const u32 entry = (index << 5) + offset;
            const u32 second = __builtin_bswap32(word(rt, entry + 8u));
            const u32 first = __builtin_bswap32(word(rt, entry));
            call(rt, ctx, 0x088A13F4u, {target, first, second});
        }
    }
    ctx.gpr[2] = 0u;
    gt::tail_call(ctx, 0x08890554u, {self + 8u});
}

void func_088A0148(Runtime &rt, AllegrexContext &ctx) {
    // Blends the three floats of one of four key frames from two tracks with the weights at +0x10/+0x14.
    const u32 self = ctx.gpr[4];
    const u32 out = ctx.gpr[5];
    const u32 slot = static_cast<u32>(static_cast<s32>(ctx.gpr[6]) % 4);
    const u32 offset = (slot << 4) + 0x130u;
    const u32 track_a = word(rt, self + 8u) + offset;
    const u32 track_b = word(rt, self + 0xCu) + offset;
    const float weight_a = float_at(rt, self + 0x10u);
    const float weight_b = float_at(rt, self + 0x14u);
    const float a0 = float_at(rt, track_a + 8u);
    const float b0 = float_at(rt, track_b + 8u);
    const float x = psp_mul(a0, weight_a) + psp_mul(b0, weight_b);
    const float a1 = float_at(rt, track_a + 0xCu);
    const float b1 = float_at(rt, track_b + 0xCu);
    const float a2 = float_at(rt, track_a + 0x10u);
    const float b2 = float_at(rt, track_b + 0x10u);
    put_float(rt, out, x);
    const float y_weight_a = float_at(rt, self + 0x10u);
    const float y_weight_b = float_at(rt, self + 0x14u);
    put_float(rt, out + 4u, psp_mul(a1, y_weight_a) + psp_mul(b1, y_weight_b));
    const float z_weight_b = float_at(rt, self + 0x14u);
    const float z_weight_a = float_at(rt, self + 0x10u);
    const float z_b = psp_mul(b2, z_weight_b);
    put_float(rt, out + 8u, psp_mul(a2, z_weight_a) + z_b);
    ctx.gpr[2] = track_b + 8u;
}

void func_088B51AC(Runtime &rt, AllegrexContext &ctx) {
    // Forwards to the handler's virtual once every required member is set; otherwise answers 0.0.
    const u32 self = ctx.gpr[4];
    for (const u32 offset : {0x4u, 0x8u, 0xCu, 0x10u, 0x18u, 0x1Cu, 0x20u, 0x28u, 0x2Cu, 0x30u}) {
        if (word(rt, self + offset) == 0u) {
            ctx.gpr[2] = 0u;
            ctx.fpr[0] = 0.0f;
            return;
        }
    }
    const u32 handler = word(rt, self + 0x38u);
    const u32 vtable = word(rt, handler);
    const u32 target = word(rt, vtable + 0x24u);
    ctx.gpr[2] = target;
    ctx.gpr[3] = vtable;
    ctx.gpr[25] = target;
    gt::tail_call(ctx, target, {handler, self + 4u});
}

void func_088B52DC(Runtime &rt, AllegrexContext &ctx) {
    // Forwards to the handler's virtual once every required member is set; otherwise answers 0.0.
    const u32 self = ctx.gpr[4];
    const u32 argument = ctx.gpr[5];
    for (const u32 offset : {0x4u, 0x8u, 0xCu, 0x10u, 0x18u, 0x1Cu, 0x20u, 0x28u, 0x2Cu, 0x30u}) {
        if (word(rt, self + offset) == 0u) {
            ctx.gpr[2] = 0u;
            ctx.fpr[0] = 0.0f;
            return;
        }
    }
    const u32 handler = word(rt, self + 0x38u);
    const u32 vtable = word(rt, handler);
    const u32 target = word(rt, vtable + 0x2Cu);
    ctx.gpr[2] = target;
    ctx.gpr[3] = vtable;
    ctx.gpr[25] = target;
    gt::tail_call(ctx, target, {handler, self + 4u, argument});
}

void func_08921944(Runtime &rt, AllegrexContext &ctx) {
    // Static initialiser of five 4-float constants.
    const u32 construct = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[2] = 1u;
    if (construct != 1u) return;
    ctx.gpr[2] = 0xFFFFu;
    if (priority != 0xFFFFu) return;
    put(rt, 0x08CF287Cu, 0u);
    put_float(rt, 0x08CF2864u, 50.0f);
    put(rt, 0x08CF286Cu, 0u);
    put_float(rt, 0x08CF2854u, 100.0f);
    put(rt, 0x08CF285Cu, 0u);
    put_float(rt, 0x08CF2840u, 10.0f);
    put_float(rt, 0x08CF2844u, 20.0f);
    put(rt, 0x08CF284Cu, 0u);
    put_float(rt, 0x08CF2870u, 20.0f);
    put_float(rt, 0x08CF2874u, 100.0f);
    put(rt, 0x08CF2878u, 0u);
    put_float(rt, 0x08CF2860u, 10.0f);
    put(rt, 0x08CF2868u, 0u);
    put_float(rt, 0x08CF2850u, 20.0f);
    put(rt, 0x08CF2858u, 0u);
    put(rt, 0x08CF2848u, 0u);
}

void func_08954E80(Runtime &rt, AllegrexContext &ctx) {
    // Piecewise-linear lookup of the car's value at +0x780 in a three-segment table.
    const u32 car = word(rt, ctx.gpr[4] + 8u);
    const float input = float_at(rt, car + 0x780u);
    ctx.gpr[2] = car;
    if (float_at(rt, 0x08CF3414u) <= input) {
        ctx.fpr[0] = 1.0f;
        return;
    }
    if (input <= float_at(rt, 0x08CF3408u)) {
        ctx.fpr[0] = 0.0f;
        return;
    }
    u32 key = 0x08CF3410u;
    u32 segment = 2u;
    while (!(float_at(rt, key) <= input)) {
        key -= 4u;
        if (--segment == 0u) break;
    }
    const u32 row = (segment << 2) + 0x08CF334Cu;
    const float start = float_at(rt, row + 0xBCu);
    const float slope = float_at(rt, row + 0xD8u);
    const float value = float_at(rt, row + 0xCCu);
    ctx.gpr[2] = row;
    ctx.fpr[0] = value + psp_mul(input - start, slope);
}

void func_08A0C424(Runtime &rt, AllegrexContext &ctx) {
    // Creates a 0x34-byte object and returns it through a smart pointer assigned to a0.
    const u32 out = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    const u32 object = call(rt, ctx, 0x08A5BC20u, {0x34u, 4u});
    call(rt, ctx, 0x08965984u, {object, 0u, 0u});
    put(rt, object, 0x08CC6F40u);
    put(rt, object + 0x24u, 0u);
    put(rt, object + 0x28u, 0u);
    put(rt, object + 0x2Cu, 0u);
    put(rt, object + 0x30u, 0u);
    put(rt, frame.at(0u), object);
    call(rt, ctx, 0x08A0CB9Cu, {frame.at(4u), frame.at(0u)});
    if (out != frame.at(4u)) call(rt, ctx, 0x08A5BAD8u, {out, word(rt, frame.at(4u))});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(4u)});
}
// func_08A0C424 with other constants:
void func_08A0C880(Runtime &rt, AllegrexContext &ctx) {
    // Creates a 0x34-byte object and returns it through a smart pointer assigned to a0.
    const u32 out = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    const u32 object = call(rt, ctx, 0x08A5BC20u, {0x34u, 4u});
    call(rt, ctx, 0x08965984u, {object, 0u, 0u});
    put(rt, object, 0x08CC6E10u);
    put(rt, object + 0x24u, 0u);
    put(rt, object + 0x28u, 0u);
    put(rt, object + 0x2Cu, 0u);
    put(rt, object + 0x30u, 0u);
    put(rt, frame.at(0u), object);
    call(rt, ctx, 0x08A0CB9Cu, {frame.at(4u), frame.at(0u)});
    if (out != frame.at(4u)) call(rt, ctx, 0x08A5BAD8u, {out, word(rt, frame.at(4u))});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(4u)});
}

void func_08A2BD58(Runtime &rt, AllegrexContext &ctx) {
    // Waits while the global state is 1 and, when it becomes 2, finishes the request for a0.
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        if (call(rt, ctx, 0x08B325E0u, {0x08D69170u}) == 0u) return;
        u32 state = word(rt, 0x08D69174u);
        while (state == 1u) {
            call(rt, ctx, 0x08B2E2B8u, {1000u});
            if (call(rt, ctx, 0x08B1A844u) != 0u) return;
            state = word(rt, 0x08D69174u);
        }
        ctx.gpr[2] = 2u;
        if (state != 2u) return;
    }
    gt::tail_call(ctx, 0x08A2BA74u, {self});
}

void func_08A7C63C(Runtime &rt, AllegrexContext &ctx) {
    // Gets the object's name and passes it with a1's second argument to the handler.
    const u32 self = ctx.gpr[4];
    const u32 holder = ctx.gpr[5];
    const u32 text = ctx.gpr[6];
    GuestFrame frame(ctx, 0x30u);
    const u32 object = word(rt, holder);
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB1350u});
    call_indirect(rt, ctx, word(rt, word(rt, object) + 0x5Cu), {frame.at(4u), object});
    call(rt, ctx, 0x08A76ABCu, {frame.at(0u), text});
    call(rt, ctx, 0x08C2045Cu, {self, frame.at(4u), frame.at(0u)});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
    call(rt, ctx, 0x08A69D68u, {frame.at(4u)});
}

void func_08AF961C(Runtime &rt, AllegrexContext &ctx) {
    // Static initialiser: two {min, max} 64-bit limits and two zeroed arrays.
    const u32 construct = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[2] = 0xFFFFu;
    if (construct != 1u || priority != 0xFFFFu) return;
    put(rt, 0x08D47260u, 0x7FFFFFFFu);
    put(rt, 0x08D4725Cu, 0x80000000u);
    put(rt, 0x08D47268u, 0x7FFFFFFFu);
    put(rt, 0x08D47264u, 0x80000000u);
    for (u32 entry = 0x08D471C4u; entry != 0x08D47204u; entry += 0x10u) {
        put(rt, entry, 0u);
        put(rt, entry + 4u, 0u);
        put(rt, entry + 8u, 0u);
        put(rt, entry + 0xCu, 0u);
    }
    for (u32 entry = 0x08D470F8u; entry != 0x08D471B8u; entry += 0xCu) {
        put(rt, entry, 0u);
        put(rt, entry + 4u, 0u);
        put(rt, entry + 8u, 0u);
    }
    ctx.gpr[2] = 0x08D471B8u;
    ctx.gpr[3] = 0x08D471B8u;
}

void func_08805184(Runtime &rt, AllegrexContext &ctx) {
    // Static constructor/destructor pair for two globals (a0: 1 construct, 0 destroy; a1: 0xFFFF priority).
    const u32 construct = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    if (construct == 1u) {
        ctx.gpr[2] = 0xFFFFu;
        if (priority != 0xFFFFu) return;
        call(rt, ctx, 0x08B84E84u, {0x08CE26D0u, 0x08C97AA4u, 0x08C97ABCu});
        gt::tail_call(ctx, 0x08B84ED4u, {0x08CE26BCu, 0x08C97AC0u, 0x08CDC5A0u});
        return;
    }
    ctx.gpr[2] = 1u;
    if (construct != 0u) return;
    ctx.gpr[2] = 0xFFFFu;
    if (priority != 0xFFFFu) return;
    call(rt, ctx, 0x08B84F9Cu, {0x08CE26BCu});
    gt::tail_call(ctx, 0x08B84FACu, {0x08CE26D0u});
}

void func_0887BDBC(Runtime &rt, AllegrexContext &ctx) {
    // Static initialiser of a 19-entry table of 16-bit ids.
    const u32 construct = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[2] = 1u;
    if (construct != 1u) return;
    ctx.gpr[2] = 0xFFFFu;
    if (priority != 0xFFFFu) return;
    const u32 table = 0x08CE2F10u;
    rt.memory().store16(table + 0x10u, 5u);
    rt.memory().store16(table + 0x18u, 6u);
    rt.memory().store16(table + 0x16u, 7u);
    rt.memory().store16(table + 0xCu, 8u);
    rt.memory().store16(table + 0x6u, 9u);
    rt.memory().store16(table + 0x1Au, 10u);
    rt.memory().store16(table + 0x8u, 11u);
    rt.memory().store16(table + 0x22u, 4u);
    rt.memory().store16(table + 0xAu, 12u);
    rt.memory().store16(table + 0x24u, 13u);
    rt.memory().store16(table + 0x1Cu, 1u);
    rt.memory().store16(table + 0x1Eu, 2u);
    rt.memory().store16(table + 0x20u, 3u);
    rt.memory().store16(table + 0x0u, 0u);
    rt.memory().store16(table + 0x4u, 1u);
    rt.memory().store16(table + 0x14u, 2u);
    rt.memory().store16(table + 0x12u, 3u);
    rt.memory().store16(table + 0xEu, 4u);
    rt.memory().store16(table + 0x2u, 0u);
    ctx.gpr[2] = 0xDu;
    ctx.gpr[3] = 0xCu;
}

void func_089B94AC(Runtime &rt, AllegrexContext &ctx) {
    // Registers the name of every child of a1's list into the set at +0x64.
    const u32 self = ctx.gpr[4];
    const u32 owner = ctx.gpr[5];
    GuestFrame frame(ctx, 0x30u);
    call(rt, ctx, 0x089BD1E0u, {self, owner});
    if (owner == 0u) return;
    u32 child = word(rt, owner + 0x70u);
    while (child != 0u) {
        call(rt, ctx, 0x08A77444u, {frame.at(0u), child});
        call(rt, ctx, 0x089BB3A8u, {frame.at(4u), frame.at(0u)});
        call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
        call(rt, ctx, 0x089B8F30u, {self + 0x64u, word(rt, frame.at(4u))});
        call(rt, ctx, 0x08A5B9ECu, {frame.at(4u)});
        child = word(rt, child + 0x54u);
    }
}

void func_089D53BC(Runtime &rt, AllegrexContext &ctx) {
    // Creates a 0x3C-byte object and returns it through a smart pointer assigned to a0.
    const u32 out = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    const u32 object = call(rt, ctx, 0x08A5BC20u, {0x3Cu, 4u});
    const GuestResult made = call_guest(rt, ctx, 0x089D6378u, {object, 0u, 0u, 0u, 0u, 0u}, {0.0f, 0.0f});
    ctx.gpr[2] = made.v0;
    ctx.gpr[3] = made.v1;
    put(rt, object, 0x08CC9888u);
    put(rt, frame.at(0u), object);
    call(rt, ctx, 0x089D5E8Cu, {frame.at(4u), frame.at(0u)});
    if (out != frame.at(4u)) call(rt, ctx, 0x08A5BAD8u, {out, word(rt, frame.at(4u))});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(4u)});
}

void func_08A520BC(Runtime &rt, AllegrexContext &ctx) {
    // Creates a named 0x38-byte object and returns it through a smart pointer assigned to a0.
    const u32 out = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    const u32 object = call(rt, ctx, 0x08A5BC20u, {0x38u, 4u});
    call(rt, ctx, 0x08A69B3Cu, {frame.at(0u), 0x08CAF428u});
    call(rt, ctx, 0x08A52660u, {object, frame.at(0u)});
    call(rt, ctx, 0x08A69D68u, {frame.at(0u)});
    put(rt, object, 0x08CB7E20u);
    put(rt, frame.at(4u), object);
    call(rt, ctx, 0x08A52AB0u, {frame.at(8u), frame.at(4u)});
    if (out != frame.at(8u)) call(rt, ctx, 0x08A5BAD8u, {out, word(rt, frame.at(8u))});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(8u)});
}
// func_08A520BC with other constants:
void func_08A52580(Runtime &rt, AllegrexContext &ctx) {
    // Creates a named 0x38-byte object and returns it through a smart pointer assigned to a0.
    const u32 out = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    const u32 object = call(rt, ctx, 0x08A5BC20u, {0x38u, 4u});
    call(rt, ctx, 0x08A69B3Cu, {frame.at(0u), 0x08CAF4A0u});
    call(rt, ctx, 0x08A52660u, {object, frame.at(0u)});
    call(rt, ctx, 0x08A69D68u, {frame.at(0u)});
    put(rt, object, 0x08CB7B30u);
    put(rt, frame.at(4u), object);
    call(rt, ctx, 0x08A52AB0u, {frame.at(8u), frame.at(4u)});
    if (out != frame.at(8u)) call(rt, ctx, 0x08A5BAD8u, {out, word(rt, frame.at(8u))});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(8u)});
}
void func_08A55CA4(Runtime &rt, AllegrexContext &ctx) {
    // Creates a named 0x38-byte object and returns it through a smart pointer assigned to a0.
    const u32 out = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    const u32 object = call(rt, ctx, 0x08A5BC20u, {0x38u, 4u});
    call(rt, ctx, 0x08A69B3Cu, {frame.at(0u), 0x08CAF740u});
    call(rt, ctx, 0x08A52660u, {object, frame.at(0u)});
    call(rt, ctx, 0x08A69D68u, {frame.at(0u)});
    put(rt, object, 0x08CB7F98u);
    put(rt, frame.at(4u), object);
    call(rt, ctx, 0x08A52AB0u, {frame.at(8u), frame.at(4u)});
    if (out != frame.at(8u)) call(rt, ctx, 0x08A5BAD8u, {out, word(rt, frame.at(8u))});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(8u)});
}
void func_08A59594(Runtime &rt, AllegrexContext &ctx) {
    // Creates a named 0x38-byte object and returns it through a smart pointer assigned to a0.
    const u32 out = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    const u32 object = call(rt, ctx, 0x08A5BC20u, {0x38u, 4u});
    call(rt, ctx, 0x08A69B3Cu, {frame.at(0u), 0x08CAF980u});
    call(rt, ctx, 0x08A52660u, {object, frame.at(0u)});
    call(rt, ctx, 0x08A69D68u, {frame.at(0u)});
    put(rt, object, 0x08CB7CA8u);
    put(rt, frame.at(4u), object);
    call(rt, ctx, 0x08A52AB0u, {frame.at(8u), frame.at(4u)});
    if (out != frame.at(8u)) call(rt, ctx, 0x08A5BAD8u, {out, word(rt, frame.at(8u))});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(8u)});
}
void func_08A59A58(Runtime &rt, AllegrexContext &ctx) {
    // Creates a named 0x38-byte object and returns it through a smart pointer assigned to a0.
    const u32 out = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    const u32 object = call(rt, ctx, 0x08A5BC20u, {0x38u, 4u});
    call(rt, ctx, 0x08A69B3Cu, {frame.at(0u), 0x08CAF9F8u});
    call(rt, ctx, 0x08A52660u, {object, frame.at(0u)});
    call(rt, ctx, 0x08A69D68u, {frame.at(0u)});
    put(rt, object, 0x08CB79B8u);
    put(rt, frame.at(4u), object);
    call(rt, ctx, 0x08A52AB0u, {frame.at(8u), frame.at(4u)});
    if (out != frame.at(8u)) call(rt, ctx, 0x08A5BAD8u, {out, word(rt, frame.at(8u))});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(8u)});
}
void func_08A59F20(Runtime &rt, AllegrexContext &ctx) {
    // Creates a named 0x38-byte object and returns it through a smart pointer assigned to a0.
    const u32 out = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    const u32 object = call(rt, ctx, 0x08A5BC20u, {0x38u, 4u});
    call(rt, ctx, 0x08A69B3Cu, {frame.at(0u), 0x08CAFA70u});
    call(rt, ctx, 0x08A52660u, {object, frame.at(0u)});
    call(rt, ctx, 0x08A69D68u, {frame.at(0u)});
    put(rt, object, 0x08CB8110u);
    put(rt, frame.at(4u), object);
    call(rt, ctx, 0x08A52AB0u, {frame.at(8u), frame.at(4u)});
    if (out != frame.at(8u)) call(rt, ctx, 0x08A5BAD8u, {out, word(rt, frame.at(8u))});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(8u)});
}
void func_08A5A3E8(Runtime &rt, AllegrexContext &ctx) {
    // Creates a named 0x38-byte object and returns it through a smart pointer assigned to a0.
    const u32 out = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    const u32 object = call(rt, ctx, 0x08A5BC20u, {0x38u, 4u});
    call(rt, ctx, 0x08A69B3Cu, {frame.at(0u), 0x08CAFAE8u});
    call(rt, ctx, 0x08A52660u, {object, frame.at(0u)});
    call(rt, ctx, 0x08A69D68u, {frame.at(0u)});
    put(rt, object, 0x08CB7840u);
    put(rt, frame.at(4u), object);
    call(rt, ctx, 0x08A52AB0u, {frame.at(8u), frame.at(4u)});
    if (out != frame.at(8u)) call(rt, ctx, 0x08A5BAD8u, {out, word(rt, frame.at(8u))});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(8u)});
}
void func_08AABF00(Runtime &rt, AllegrexContext &ctx) {
    // Creates a named 0x38-byte object and returns it through a smart pointer assigned to a0.
    const u32 out = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    const u32 object = call(rt, ctx, 0x08A5BC20u, {0x38u, 4u});
    call(rt, ctx, 0x08A69B3Cu, {frame.at(0u), 0x08CB322Cu});
    call(rt, ctx, 0x08A52660u, {object, frame.at(0u)});
    call(rt, ctx, 0x08A69D68u, {frame.at(0u)});
    put(rt, object, 0x08CD4E58u);
    put(rt, frame.at(4u), object);
    call(rt, ctx, 0x08A52AB0u, {frame.at(8u), frame.at(4u)});
    if (out != frame.at(8u)) call(rt, ctx, 0x08A5BAD8u, {out, word(rt, frame.at(8u))});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(8u)});
}
void func_08AAC3C8(Runtime &rt, AllegrexContext &ctx) {
    // Creates a named 0x38-byte object and returns it through a smart pointer assigned to a0.
    const u32 out = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    const u32 object = call(rt, ctx, 0x08A5BC20u, {0x38u, 4u});
    call(rt, ctx, 0x08A69B3Cu, {frame.at(0u), 0x08CB32A8u});
    call(rt, ctx, 0x08A52660u, {object, frame.at(0u)});
    call(rt, ctx, 0x08A69D68u, {frame.at(0u)});
    put(rt, object, 0x08CD4CE0u);
    put(rt, frame.at(4u), object);
    call(rt, ctx, 0x08A52AB0u, {frame.at(8u), frame.at(4u)});
    if (out != frame.at(8u)) call(rt, ctx, 0x08A5BAD8u, {out, word(rt, frame.at(8u))});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(8u)});
}
void func_08AAC894(Runtime &rt, AllegrexContext &ctx) {
    // Creates a named 0x38-byte object and returns it through a smart pointer assigned to a0.
    const u32 out = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    const u32 object = call(rt, ctx, 0x08A5BC20u, {0x38u, 4u});
    call(rt, ctx, 0x08A69B3Cu, {frame.at(0u), 0x08CB3320u});
    call(rt, ctx, 0x08A52660u, {object, frame.at(0u)});
    call(rt, ctx, 0x08A69D68u, {frame.at(0u)});
    put(rt, object, 0x08CD4B68u);
    put(rt, frame.at(4u), object);
    call(rt, ctx, 0x08A52AB0u, {frame.at(8u), frame.at(4u)});
    if (out != frame.at(8u)) call(rt, ctx, 0x08A5BAD8u, {out, word(rt, frame.at(8u))});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(8u)});
}

void func_08A55E94(Runtime &rt, AllegrexContext &ctx) {
    // Formats the value for a0 through two temporaries and assigns the string to a1.
    const u32 self = ctx.gpr[4];
    const u32 out = ctx.gpr[5];
    const u32 key = ctx.gpr[6];
    GuestFrame frame(ctx, 0x30u);
    call(rt, ctx, 0x08A57854u, {frame.at(0u), key, key});
    const u32 object = word(rt, frame.at(0u));
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CAF750u});
    const u32 value = call(rt, ctx, 0x08A5D444u, {self});
    call(rt, ctx, 0x08A56630u, {frame.at(4u), object, value});
    if (out != frame.at(4u)) call(rt, ctx, 0x08A5BAD8u, {out, word(rt, frame.at(4u))});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(4u)});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}

void func_08A60A90(Runtime &rt, AllegrexContext &ctx) {
    // Returns in a0 a string built from a1's field, releasing the temporary.
    const u32 out = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x08AAB5DCu, {frame.at(4u), source});
    call(rt, ctx, 0x08AAB8F0u, {frame.at(4u), word(rt, source + 0x14u)});
    const u32 text = call(rt, ctx, 0x08AAB540u, {frame.at(4u)});
    call(rt, ctx, 0x08B88F44u, {out, text});
    const u32 data = word(rt, frame.at(4u));
    const u32 rep = data - 0xCu;
    if (rep != 0x08D74FD0u) {
        const u32 left = call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu});
        if (static_cast<s32>(left) <= 0) call(rt, ctx, 0x08B8542Cu, {rep, frame.at(0u)});
    }
    ctx.gpr[2] = out;
}
// func_08A60A90 with other constants:
void func_08A86ABC(Runtime &rt, AllegrexContext &ctx) {
    // Returns in a0 a string built from a1's field, releasing the temporary.
    const u32 out = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x08AAB5DCu, {frame.at(4u), source});
    call(rt, ctx, 0x08AAB8A0u, {frame.at(4u), word(rt, source + 0x14u)});
    const u32 text = call(rt, ctx, 0x08AAB540u, {frame.at(4u)});
    call(rt, ctx, 0x08B88F44u, {out, text});
    const u32 data = word(rt, frame.at(4u));
    const u32 rep = data - 0xCu;
    if (rep != 0x08D74FD0u) {
        const u32 left = call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu});
        if (static_cast<s32>(left) <= 0) call(rt, ctx, 0x08B8542Cu, {rep, frame.at(0u)});
    }
    ctx.gpr[2] = out;
}

} // namespace shape_batch_14
} // namespace gt::game

#define SHAPE14(address, name, kind) GT_DECOMP(address, gt::game::shape_batch_14::name, gt::ReturnKind::kind)

SHAPE14(0x08AE3A64u, func_08AE3A64, Word);
SHAPE14(0x08B0AB24u, func_08B0AB24, Word);
SHAPE14(0x0880B0F8u, func_0880B0F8, Word);
SHAPE14(0x088928FCu, func_088928FC, Word);
SHAPE14(0x089058D8u, func_089058D8, Void);
SHAPE14(0x0892946Cu, func_0892946C, Word);
SHAPE14(0x089BA928u, func_089BA928, Word);
SHAPE14(0x089D6944u, func_089D6944, Float);
SHAPE14(0x08A53134u, func_08A53134, Word);
SHAPE14(0x08A802E0u, func_08A802E0, Word);
SHAPE14(0x08AFA7E8u, func_08AFA7E8, Word);
SHAPE14(0x08B59728u, func_08B59728, Word);
SHAPE14(0x08B9EFE8u, func_08B9EFE8, Word);
SHAPE14(0x08BC3CE8u, func_08BC3CE8, Word);
SHAPE14(0x08B9F138u, func_08B9F138, Word);
SHAPE14(0x08BB9B04u, func_08BB9B04, Word);
SHAPE14(0x08BC3F18u, func_08BC3F18, Word);
SHAPE14(0x0889AA94u, func_0889AA94, Word);
SHAPE14(0x08989314u, func_08989314, Word);
SHAPE14(0x089D6730u, func_089D6730, Float);
SHAPE14(0x08A24A54u, func_08A24A54, Word);
SHAPE14(0x08A24B0Cu, func_08A24B0C, Word);
SHAPE14(0x08AC16E0u, func_08AC16E0, Word);
SHAPE14(0x08C225FCu, func_08C225FC, Word);
SHAPE14(0x088BBBACu, func_088BBBAC, Float);
SHAPE14(0x08AC4C24u, func_08AC4C24, DoubleWord);
SHAPE14(0x08B595C8u, func_08B595C8, Word);
SHAPE14(0x08BB8F14u, func_08BB8F14, Word);
SHAPE14(0x08BC3D94u, func_08BC3D94, Word);
SHAPE14(0x08C214B4u, func_08C214B4, Word);
SHAPE14(0x08804578u, func_08804578, Word);
SHAPE14(0x08880760u, func_08880760, Word);
SHAPE14(0x08892140u, func_08892140, Word);
SHAPE14(0x088A0148u, func_088A0148, Void);
SHAPE14(0x088B51ACu, func_088B51AC, Float);
SHAPE14(0x088B52DCu, func_088B52DC, Float);
SHAPE14(0x08921944u, func_08921944, Word);
SHAPE14(0x08954E80u, func_08954E80, Float);
SHAPE14(0x08A0C424u, func_08A0C424, Word);
SHAPE14(0x08A0C880u, func_08A0C880, Word);
SHAPE14(0x08A2BD58u, func_08A2BD58, Word);
SHAPE14(0x08A7C63Cu, func_08A7C63C, Word);
SHAPE14(0x08AF961Cu, func_08AF961C, Word);
SHAPE14(0x08805184u, func_08805184, Word);
SHAPE14(0x0887BDBCu, func_0887BDBC, Word);
SHAPE14(0x089B94ACu, func_089B94AC, Word);
SHAPE14(0x089D53BCu, func_089D53BC, Word);
SHAPE14(0x08A520BCu, func_08A520BC, Word);
SHAPE14(0x08A52580u, func_08A52580, Word);
SHAPE14(0x08A55CA4u, func_08A55CA4, Word);
SHAPE14(0x08A59594u, func_08A59594, Word);
SHAPE14(0x08A59A58u, func_08A59A58, Word);
SHAPE14(0x08A59F20u, func_08A59F20, Word);
SHAPE14(0x08A5A3E8u, func_08A5A3E8, Word);
SHAPE14(0x08AABF00u, func_08AABF00, Word);
SHAPE14(0x08AAC3C8u, func_08AAC3C8, Word);
SHAPE14(0x08AAC894u, func_08AAC894, Word);
SHAPE14(0x08A55E94u, func_08A55E94, Word);
SHAPE14(0x08A60A90u, func_08A60A90, Word);
SHAPE14(0x08A86ABCu, func_08A86ABC, Word);
