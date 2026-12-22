// shape_batch_40: one function per code shape that had no decompiled sibling (tools.function_list added them on 2026-12-22). Written from the asm;
// the siblings that differ only in constants are written by tools.family_clone from these bodies.
#include "gt/fpu.hpp"
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace shape_batch_40 {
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
// A sign-extended halfword, as `lh` reads it.
[[maybe_unused]] s32 half_at(Runtime &rt, u32 address) { return static_cast<std::int16_t>(rt.memory().load16(address)); }
} // namespace

// Sets a three-float vector under the object's lock.
void func_089162F0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    const u32 lock = self + 0x38u;
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08B344E0u, {lock});
        put(rt, self + 0x1Cu, word(rt, source));
        put(rt, self + 0x1Cu + 0x4u, word(rt, source + 0x4u));
        put(rt, self + 0x1Cu + 0x8u, word(rt, source + 0x8u));
    }
    ctx.gpr[2] = self + 0x1Cu;
    gt::tail_call(ctx, 0x08B3457Cu, {lock});
}

// Pushes a 6-byte node on the list at +0x88 and returns the new count.
void func_08B0208C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 node = ctx.gpr[5];
    const u32 list = self + 0x88u;
    rt.memory().store16(node + 0x4u, rt.memory().load16(self + 0x88u));
    s32 index = -1;
    if (node != 0u) {
        const u32 base = word(rt, word(rt, self + 0x90u));
        const u32 halves = static_cast<u32>(static_cast<s32>(node - base) >> 1);
        index = static_cast<std::int16_t>(halves * 0xAAAAAAABu);
    }
    const s32 head = half_at(rt, list);
    const u32 index16 = static_cast<u32>(index);
    if (head == -1) rt.memory().store16(list + 0x2u, static_cast<std::uint16_t>(index16));
    const u32 count = word(rt, list + 0x4u);
    rt.memory().store16(list, static_cast<std::uint16_t>(index16));
    put(rt, list + 0x4u, count + 1u);
    ctx.gpr[2] = count + 1u;
}

// A row of the rotation matrix of a quaternion, fourth element given.
void func_08B4B590(Runtime &rt, AllegrexContext &ctx) {
    const u32 quat = ctx.gpr[4];
    const u32 out = ctx.gpr[5];
    const float last = ctx.fpr[12];
    const float y = float_at(rt, quat + 0x4u);
    const float z = float_at(rt, quat + 0x8u);
    const float w = float_at(rt, quat + 0xCu);
    const float x = float_at(rt, quat);
    const float a = (0.5f - psp_mul(y, y)) - psp_mul(z, z);
    const float b = psp_mul(y, x) + psp_mul(z, w);
    const float c = psp_mul(z, x) - psp_mul(y, w);
    put_float(rt, out + 0xCu, last);
    put_float(rt, out + 0x8u, c + c);
    put_float(rt, out, a + a);
    put_float(rt, out + 0x4u, b + b);
}

// A row of the rotation matrix of a quaternion, fourth element given.
void func_08B4B5F0(Runtime &rt, AllegrexContext &ctx) {
    const u32 quat = ctx.gpr[4];
    const u32 out = ctx.gpr[5];
    const float last = ctx.fpr[12];
    const float z = float_at(rt, quat + 0x8u);
    const float x = float_at(rt, quat);
    const float w = float_at(rt, quat + 0xCu);
    const float y = float_at(rt, quat + 0x4u);
    const float a = psp_mul(x, y) - psp_mul(z, w);
    const float b = (0.5f - psp_mul(z, z)) - psp_mul(x, x);
    const float c = psp_mul(y, z) + psp_mul(x, w);
    put_float(rt, out + 0xCu, last);
    put_float(rt, out + 0x8u, c + c);
    put_float(rt, out, a + a);
    put_float(rt, out + 0x4u, b + b);
}

// A row of the rotation matrix of a quaternion, fourth element given.
void func_08B4B650(Runtime &rt, AllegrexContext &ctx) {
    const u32 quat = ctx.gpr[4];
    const u32 out = ctx.gpr[5];
    const float last = ctx.fpr[12];
    const float x = float_at(rt, quat);
    const float y = float_at(rt, quat + 0x4u);
    const float w = float_at(rt, quat + 0xCu);
    const float z = float_at(rt, quat + 0x8u);
    const float a = psp_mul(x, z) + psp_mul(y, w);
    const float b = psp_mul(z, y) - psp_mul(x, w);
    const float c = (0.5f - psp_mul(x, x)) - psp_mul(y, y);
    put_float(rt, out + 0xCu, last);
    put_float(rt, out + 0x4u, b + b);
    put_float(rt, out, a + a);
    put_float(rt, out + 0x8u, c + c);
}

// Scales one column of a 4x4 matrix.
void func_08B4E188(Runtime &rt, AllegrexContext &ctx) {
    const u32 matrix = ctx.gpr[4];
    const u32 column = ctx.gpr[5];
    const float scale = ctx.fpr[12];
    const u32 first = (column << 2) + matrix;
    put_float(rt, first, psp_mul(float_at(rt, first), scale));
    const u32 second = ((column + 0x4u) << 2) + matrix;
    put_float(rt, second, psp_mul(scale, float_at(rt, second)));
    const u32 third = ((column + 0x8u) << 2) + matrix;
    put_float(rt, third, psp_mul(scale, float_at(rt, third)));
    const u32 fourth = ((column + 0xCu) << 2) + matrix;
    put_float(rt, fourth, psp_mul(scale, float_at(rt, fourth)));
}

// Releases one of the eight slots once, signalling the shared semaphore.
void func_08B83124(Runtime &rt, AllegrexContext &ctx) {
    const u32 index = ctx.gpr[4];
    const u32 entry = (index << 6) + 0x08D73CD4u;
    GuestFrame frame(ctx, 0x10u);
    if (!(index < 0x8u)) {
        ctx.gpr[2] = 0x80440005u;
        return;
    }
    if (word(rt, entry + 0x1Cu) == 0u) {
        const u32 semaphore = word(rt, 0x08D740E8u);
        ctx.gpr[2] = 1u;
        put(rt, entry + 0x1Cu, 1u);
        call(rt, ctx, 0x08C7A9A0u, {semaphore, 1u});
    }
    ctx.gpr[2] = 0u;
}

// Under the lock, whether the 128-entry ring is not full.
void func_0886A288(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    const u32 owner = word(rt, self + 0x4u);
    const u32 lock = owner + 0x4210u;
    call(rt, ctx, 0x08B344E0u, {lock});
    const u32 ring = owner + 0xCu;
    const u32 next = (rt.memory().load16(ring + 0x4200u) + 1u) & 0x7Fu;
    const u32 pending = rt.memory().load16(ring + 0x4202u) ^ next;
    call(rt, ctx, 0x08B3457Cu, {lock});
    ctx.gpr[2] = pending != 0u ? 1u : 0u;
}

// Looks a method up by name and calls it by its id.
void func_08AE1B8C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 first = ctx.gpr[5];
    const u32 second = ctx.gpr[6];
    GuestFrame frame(ctx, 0x10u);
    const u32 found = call(rt, ctx, 0x08ADDCD4u, {self, 0x08C9136Cu, second});
    u32 result = 0u;
    if (found != 0u) {
        const s32 id = half_at(rt, found + 0x22u);
        if (id >= 0) result = call(rt, ctx, 0x08ADABE0u, {static_cast<u32>(id), first, second});
    }
    ctx.gpr[2] = result;
}

// Value of a key in the object's {value, key} table, 0 when absent.
void func_08AF82C4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 key = ctx.gpr[5];
    const u32 table = word(rt, self + 0x34u);
    u32 value = 0u;
    if (table != 0u) {
        const u32 count = rt.memory().load16(self + 0x12u);
        if (count != 0u) {
            if (key == word(rt, table + 0x4u)) {
                value = word(rt, table);
            } else {
                for (u32 i = 1u; i != count; ++i) {
                    if (key == word(rt, table + i * 8u + 0x4u)) {
                        value = word(rt, table + i * 8u);
                        break;
                    }
                }
            }
        }
    }
    ctx.gpr[2] = value;
}

// Constructor.
void func_08B2008C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    put(rt, self, 0xFFFFFFFFu);
    put(rt, self + 0x234u, 0x14u);
    put(rt, self + 0x238u, 0x5u);
    put(rt, self + 0x4u, 0u);
    put(rt, self + 0x8u, 0u);
    put(rt, self + 0xCu, 0u);
    put(rt, self + 0x110u, 0u);
    ctx.gpr[2] = 0x5u;
    call(rt, ctx, 0x08B36018u, {self + 0x214u, 0u, 0x20u});
    put(rt, self + 0x24Cu, 0u);
    put(rt, self + 0x23Cu, 0u);
    put(rt, self + 0x248u, 0u);
}

// Scales one row of a 4x4 matrix.
void func_08B4E1E8(Runtime &rt, AllegrexContext &ctx) {
    const u32 matrix = ctx.gpr[4];
    const u32 row = ctx.gpr[5];
    const float scale = ctx.fpr[12];
    const u32 first = (row << 4) + matrix;
    put_float(rt, first, psp_mul(float_at(rt, first), scale));
    const u32 base = row << 2;
    const u32 second = ((base + 0x1u) << 2) + matrix;
    put_float(rt, second, psp_mul(scale, float_at(rt, second)));
    const u32 third = ((base + 0x2u) << 2) + matrix;
    put_float(rt, third, psp_mul(scale, float_at(rt, third)));
    const u32 fourth = ((base + 0x3u) << 2) + matrix;
    put_float(rt, fourth, psp_mul(scale, float_at(rt, fourth)));
}

// 2x2 matrix product in place.
void func_08B4EA70(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 other = ctx.gpr[5];
    const float b3 = float_at(rt, other + 0xCu);
    const float b0 = float_at(rt, other);
    const float b1 = float_at(rt, other + 0x4u);
    const float b2 = float_at(rt, other + 0x8u);
    const float a0 = float_at(rt, self);
    const float a2 = float_at(rt, self + 0x8u);
    const float a1 = float_at(rt, self + 0x4u);
    const float a3 = float_at(rt, self + 0xCu);
    const float out2 = psp_mul(a0, b2) + psp_mul(a2, b3);
    const float out1 = psp_mul(b0, a1) + psp_mul(b1, a3);
    const float out3 = psp_mul(b2, a1) + psp_mul(b3, a3);
    const float out0 = psp_mul(a0, b0) + psp_mul(a2, b1);
    put_float(rt, self + 0x8u, out2);
    put_float(rt, self + 0xCu, out3);
    put_float(rt, self, out0);
    put_float(rt, self + 0x4u, out1);
}

// Spreads a nine-float matrix into the nine-pointer setter.
void func_08B50C20(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    const float f0 = float_at(rt, source);
    const float f1 = float_at(rt, source + 0x4u);
    const float f2 = float_at(rt, source + 0x8u);
    const float f3 = float_at(rt, source + 0xCu);
    const float f4 = float_at(rt, source + 0x10u);
    const float f5 = float_at(rt, source + 0x14u);
    const float f6 = float_at(rt, source + 0x18u);
    const float f7 = float_at(rt, source + 0x1Cu);
    const u32 ninth = word(rt, source + 0x20u);
    put(rt, frame.at(0x0u), self + 0x20u);
    put(rt, frame.at(0x4u), ninth);
    ctx.gpr[2] = self + 0x20u;
    ctx.fpr[0] = std::bit_cast<float>(ninth);
    const GuestResult result = call_guest(rt, ctx, 0x08B50DD4u,
        {self, self + 0x4u, self + 0x8u, self + 0xCu, self + 0x10u, self + 0x14u, self + 0x18u, self + 0x1Cu},
        {f0, f1, f2, f3, f4, f5, f6, f7});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}

// Whether no used entry is within one step of the current position.
void func_08B54C80(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const s32 count = static_cast<s32>(word(rt, self + 0x10u));
    u32 result = 1u;
    if (count >= 2 && word(rt, word(rt, self + 0x14u) + 0x8u) != word(rt, self + 0x4u)) {
        u32 entry = self + 0x10u;
        s32 i = 0;
        do {
            const u32 used = word(rt, entry + 0xCu);
            ++i;
            if (used != 0u && word(rt, self + 0x8u) - word(rt, entry + 0x18u) < 2u) {
                result = 0u;
                break;
            }
            entry += 0x1Cu;
        } while (count != i);
    }
    ctx.gpr[2] = result;
}

// Bytes a slot has consumed.
void func_08B82AC4(Runtime &rt, AllegrexContext &ctx) {
    const u32 index = ctx.gpr[4];
    const u32 out = ctx.gpr[5];
    u32 status = 0x80440005u;
    if (index < 0x8u) {
        const u32 entry = (index << 6) + 0x08D73CD4u;
        status = 0x8044000Cu;
        if (out != 0u) {
            if (word(rt, entry + 0x1Cu) == 0u || (word(rt, entry + 0x18u) & 0x400u) != 0u) {
                put(rt, out, 0u);
            } else {
                const u32 start = word(rt, entry + 0x20u);
                const u32 end = word(rt, entry + 0x4u);
                put(rt, out, end - start);
            }
            status = 0u;
        }
    }
    ctx.gpr[2] = status;
}

// Function-local static: cleared on first use.
void func_08B96E8C(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    if (rt.memory().load8(0x08D75008u) == 0u && call(rt, ctx, 0x08B6441Cu, {0x08D75008u}) != 0u) {
        put(rt, 0x08D753A0u + 0x8u, 0u);
        put(rt, 0x08D753A0u + 0x4u, 0u);
        put(rt, 0x08D753A0u, 0u);
        ctx.gpr[2] = 0x08D753A0u;
        call(rt, ctx, 0x08B64494u, {0x08D75008u});
    }
    ctx.gpr[2] = 0x08D753A0u;
}

// Function-local static: cleared on first use.
void func_08BBC7A0(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    if (rt.memory().load8(0x08D762D8u) == 0u && call(rt, ctx, 0x08B6441Cu, {0x08D762D8u}) != 0u) {
        put(rt, 0x08D76388u + 0x8u, 0u);
        put(rt, 0x08D76388u + 0x4u, 0u);
        put(rt, 0x08D76388u, 0u);
        ctx.gpr[2] = 0x08D76388u;
        call(rt, ctx, 0x08B64494u, {0x08D762D8u});
    }
    ctx.gpr[2] = 0x08D76388u;
}

// Function-local static: cleared on first use.
void func_08BBD9D4(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    if (rt.memory().load8(0x08D76380u) == 0u && call(rt, ctx, 0x08B6441Cu, {0x08D76380u}) != 0u) {
        put(rt, 0x08D76394u + 0x8u, 0u);
        put(rt, 0x08D76394u + 0x4u, 0u);
        put(rt, 0x08D76394u, 0u);
        ctx.gpr[2] = 0x08D76394u;
        call(rt, ctx, 0x08B64494u, {0x08D76380u});
    }
    ctx.gpr[2] = 0x08D76394u;
}

// Reflects a vector about a normal.
void func_088F6758(Runtime &rt, AllegrexContext &ctx) {
    const u32 normal = ctx.gpr[4];
    const u32 out = ctx.gpr[5];
    const u32 v = ctx.gpr[6];
    const float v0 = float_at(rt, v);
    const float n0 = float_at(rt, normal);
    const float v1 = float_at(rt, v + 0x4u);
    const float n1 = float_at(rt, normal + 0x4u);
    const float v2 = float_at(rt, v + 0x8u);
    const float n2 = float_at(rt, normal + 0x8u);
    const float half = (psp_mul(v0, n0) + psp_mul(v1, n1)) + psp_mul(v2, n2);
    const float twice = half + half;
    put_float(rt, out, psp_mul(n0, twice) - v0);
    const float y = float_at(rt, normal + 0x4u);
    const float vy = float_at(rt, v + 0x4u);
    put_float(rt, out + 0x4u, psp_mul(twice, y) - vy);
    const float z = float_at(rt, normal + 0x8u);
    const float vz = float_at(rt, v + 0x8u);
    put_float(rt, out + 0x8u, psp_mul(twice, z) - vz);
}

// Scales a colour down so that no channel exceeds 1.
void func_088F6A0C(Runtime &rt, AllegrexContext &ctx) {
    const u32 colour = ctx.gpr[4];
    const float x = float_at(rt, colour);
    const float y = float_at(rt, colour + 0x4u);
    float largest = x < y ? y : x;
    const float z = float_at(rt, colour + 0x8u);
    if (largest < z) largest = z;
    if (1.0f < largest) {
        const float nz = z / largest;
        const float nx = x / largest;
        const float ny = y / largest;
        put_float(rt, colour + 0x8u, nz);
        put_float(rt, colour, nx);
        put_float(rt, colour + 0x4u, ny);
    }
}

// Finds an entry and applies the operation to it, -1 when absent.
void func_08ADD0AC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 name = ctx.gpr[5];
    const u32 first = ctx.gpr[6];
    const u32 second = ctx.gpr[7];
    const u32 third = ctx.gpr[8];
    GuestFrame frame(ctx, 0x10u);
    const GuestResult found = call_guest(rt, ctx, 0x08ADBE98u, {self, name, 0u}, {});
    ctx.gpr[2] = found.v0;
    ctx.gpr[3] = found.v1;
    u32 result = 0xFFFFFFFFu;
    if (found.v0 != 0u) result = call(rt, ctx, 0x08ADCF48u, {found.v0, found.a1, first, second, third});
    ctx.gpr[2] = result;
}

// Index of the active entry with the given id.
void func_08AEFAD8(Runtime &rt, AllegrexContext &ctx) {
    const u32 id = ctx.gpr[4];
    const u32 manager = 0x08D41AD0u;
    const s32 count = static_cast<s32>(word(rt, manager + 0x47Cu));
    s32 found = -1;
    for (s32 i = 0; i < count; ++i) {
        const u32 entry = static_cast<u32>(i) * 0x60B0u + word(rt, manager + 0x478u);
        if (rt.memory().load8(entry + 0x38u) != 0u && word(rt, entry + 0x8u) == id) {
            found = i;
            break;
        }
    }
    ctx.gpr[2] = static_cast<u32>(found);
}

// Whether the calling thread holds it.
void func_08B19DC8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    const u32 owner = word(rt, self);
    u32 result = 0u;
    if (owner == call(rt, ctx, 0x08B9DDB0u, {self}) && word(rt, self + 0x4u) != 0u) {
        result = 1u;
    } else {
        const u32 again = word(rt, self);
        if (again == call(rt, ctx, 0x08C4D18Cu) && word(rt, self + 0x4u) != 0u) result = 1u;
    }
    ctx.gpr[2] = result;
}

// Destructor: releases the held object through its vtable.
void func_08B5168C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 held = word(rt, self + 0xC20u);
    put(rt, self, 0x08CDAC58u);
    ctx.gpr[3] = self;
    ctx.gpr[5] = held;
    if (held == 0u) {
        ctx.gpr[2] = 0x08CDAC58u;
        ctx.gpr[4] = 0u;
        return;
    }
    const u32 vtable = word(rt, held);
    const u32 target = word(rt, vtable + 0x4u);
    ctx.gpr[2] = vtable;
    ctx.gpr[25] = target;
    gt::tail_call(ctx, target, {held});
}

// Clears the graphics library's pending bits and re-sends three commands.
void func_08B594A0(Runtime &rt, AllegrexContext &ctx) {
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 state = 0x08D6CE00u;
        const u32 dirty = rt.memory().load16(state + 0xFF8u) & ~0x7u;
        const u32 flags = word(rt, state + 0x6Cu) & ~0x2u;
        const u32 first = word(rt, state + 0xFE0u);
        rt.memory().store16(state + 0xFF8u, static_cast<std::uint16_t>(dirty));
        put(rt, state + 0x6Cu, flags);
        ctx.gpr[2] = dirty;
        ctx.gpr[3] = flags;
        call(rt, ctx, 0x08B59210u, {state, 0x3Au, first});
        call(rt, ctx, 0x08B59194u, {state, 0x3Eu, word(rt, state + 0xFE4u)});
    }
    gt::tail_call(ctx, 0x08B59210u, {0x08D6CE00u, 0x40u, word(rt, 0x08D6CE00u + 0xFE8u)});
}

// Copies twelve words of the object's data out.
void func_08C59FCC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 out = ctx.gpr[5];
    const u32 source = word(rt, self + 0x8u);
    for (u32 offset = 0u; offset < 0x30u; offset += 4u) {
        const u32 value = word(rt, source + 0x64u + offset);
        ctx.gpr[(offset & 4u) != 0u ? 3 : 2] = value;
        put(rt, out + offset, value);
    }
}

// Fade level and phase for a frame of a timed display.
void func_0893C798(Runtime &rt, AllegrexContext &ctx) {
    const s32 frames = static_cast<s32>(ctx.gpr[4]);
    const u32 phase = ctx.gpr[5];
    float value = ctx.fpr[12];
    if (frames >= 0x2D0) {
        value = 0.0f;
        put(rt, phase, 0u);
        ctx.gpr[2] = 0u;
    } else {
        const float left = static_cast<float>(0x2D0 - frames);
        if (frames >= 0x294) {
            value = psp_mul(value, left) / 60.0f;
            ctx.gpr[2] = 1u;
            put(rt, phase, 1u);
        } else if (frames < 0x3C) {
            value = 0.0f;
            ctx.gpr[2] = 1u;
            put(rt, phase, 0u);
        } else {
            ctx.gpr[2] = 2u;
            put(rt, phase, 2u);
        }
    }
    ctx.fpr[12] = value;
    ctx.fpr[0] = value;
}

// The object's size as two floats.
void func_089DB230(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 first = ctx.gpr[5];
    const u32 second = ctx.gpr[6];
    GuestFrame frame(ctx, 0x10u);
    const u32 info = word(rt, self + 0x13Cu);
    if (info != 0u) {
        put_float(rt, first, static_cast<float>(half_at(rt, info + 0x12u)));
        const u32 again = word(rt, self + 0x13Cu);
        if (again == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA74F0u});
        put_float(rt, second, static_cast<float>(half_at(rt, again + 0x14u)));
    }
}

// Looks a method up by name and calls it by its id.
void func_08AE08FC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 first = ctx.gpr[5];
    const u32 second = ctx.gpr[6];
    const u32 third = ctx.gpr[7];
    GuestFrame frame(ctx, 0x10u);
    const u32 found = call(rt, ctx, 0x08ADDCD4u, {self, 0x08C911A4u, second});
    if (found != 0u) {
        const s32 id = half_at(rt, found + 0x22u);
        ctx.gpr[2] = static_cast<u32>(id);
        if (id >= 0) call(rt, ctx, 0x08ADAFACu, {static_cast<u32>(id), first, word(rt, found + 0x8u), second, third});
    }
}

// Waits under the lock until one of the two flags is set.
void func_08B1A0BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08B34888u, {self});
        for (;;) {
            u32 ready = rt.memory().load8(self + 0x2Cu);
            if (ready == 0u) ready = rt.memory().load8(self + 0x2Du);
            ctx.gpr[2] = ready;
            if (ready != 0u) break;
            call(rt, ctx, 0x08B34B2Cu, {self});
        }
    }
    gt::tail_call(ctx, 0x08B34B24u, {self});
}

// floorf.
void func_08B49B60(Runtime &rt, AllegrexContext &ctx) {
    float value = ctx.fpr[12];
    const s32 exponent = static_cast<s32>((std::bit_cast<u32>(value) >> 23) & 0xFFu) - 0x7F;
    ctx.gpr[2] = static_cast<u32>(exponent);
    if (exponent < 0) {
        value = 0.0f <= value ? 0.0f : -1.0f;
    } else if (exponent < 0x17) {
        const s32 truncated = gt::trunc_word(value);
        float whole = static_cast<float>(truncated);
        ctx.gpr[2] = static_cast<u32>(truncated - 1);
        if (value < whole) whole = static_cast<float>(truncated - 1);
        value = whole;
    }
    ctx.fpr[12] = value;
    ctx.fpr[0] = value;
}

// ceilf.
void func_08B49BCC(Runtime &rt, AllegrexContext &ctx) {
    float value = ctx.fpr[12];
    const s32 exponent = static_cast<s32>((std::bit_cast<u32>(value) >> 23) & 0xFFu) - 0x7F;
    ctx.gpr[2] = static_cast<u32>(exponent);
    if (exponent < 0) {
        value = value <= 0.0f ? 0.0f : 1.0f;
    } else if (exponent < 0x17) {
        const s32 truncated = gt::trunc_word(value);
        float whole = static_cast<float>(truncated);
        ctx.gpr[2] = static_cast<u32>(truncated + 1);
        if (whole < value) whole = static_cast<float>(truncated + 1);
        value = whole;
    }
    ctx.fpr[12] = value;
    ctx.fpr[0] = value;
}

// Adds one row of a three-wide matrix to another.
void func_08B4D54C(Runtime &rt, AllegrexContext &ctx) {
    const u32 matrices = ctx.gpr[4];
    const u32 destination = ctx.gpr[5] * 3u;
    const u32 source = ((ctx.gpr[6] * 3u) << 2) + matrices;
    const u32 first = (destination << 2) + matrices;
    const float x = float_at(rt, source);
    put_float(rt, first, float_at(rt, first) + x);
    const u32 second = ((destination + 0x1u) << 2) + matrices;
    const float y = float_at(rt, source + 0x4u);
    put_float(rt, second, float_at(rt, second) + y);
    const u32 third = ((destination + 0x2u) << 2) + matrices;
    const float z = float_at(rt, source + 0x8u);
    put_float(rt, third, float_at(rt, third) + z);
}

// Forwards to the import when the module is up.
void func_08B840F8(Runtime &rt, AllegrexContext &ctx) {
    const u32 a0 = ctx.gpr[4];
    const u32 a1 = ctx.gpr[5];
    const u32 a2 = ctx.gpr[6];
    const u32 a3 = ctx.gpr[7];
    const u32 t0 = ctx.gpr[8];
    const u32 t1 = ctx.gpr[9];
    GuestFrame frame(ctx, 0x10u);
    u32 status = 0x80420100u;
    if (word(rt, 0x08D740F8u) != 0u) {
        status = call(rt, ctx, 0x08C7B020u, {0x08D74100u, a0, a1, a2, a3, t0, t1, ctx.gpr[10]});
    }
    ctx.gpr[2] = status;
}
// func_08B840F8 with other constants:
void func_08B84164(Runtime &rt, AllegrexContext &ctx) {
    const u32 a0 = ctx.gpr[4];
    const u32 a1 = ctx.gpr[5];
    const u32 a2 = ctx.gpr[6];
    const u32 a3 = ctx.gpr[7];
    const u32 t0 = ctx.gpr[8];
    const u32 t1 = ctx.gpr[9];
    GuestFrame frame(ctx, 0x10u);
    u32 status = 0x80420100u;
    if (word(rt, 0x08D740F8u) != 0u) {
        status = call(rt, ctx, 0x08C7B090u, {0x08D74100u, a0, a1, a2, a3, t0, t1, ctx.gpr[10]});
    }
    ctx.gpr[2] = status;
}

// Resets the state block behind the object.
void func_08AF2B9C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 first = ctx.gpr[5];
    const u32 second = ctx.gpr[6];
    const u32 state = word(rt, self);
    put_float(rt, state + 0x18u, 0.5f);
    put(rt, state, first);
    put(rt, state + 0x4u, second);
    put_float(rt, state + 0x5Cu, 1.0f);
    put_float(rt, state + 0x60u, 2000.0f);
    rt.memory().store8(state + 0x4Cu, 1u);
    put(rt, state + 0xA4u, 0u);
    put(rt, state + 0x8u, 0u);
    put(rt, state + 0xCu, 0u);
    put(rt, state + 0x10u, 0u);
    put(rt, state + 0x14u, 0u);
    put(rt, state + 0x1Cu, 0u);
    put(rt, state + 0x20u, 0u);
    put(rt, state + 0x24u, 0u);
    put(rt, state + 0x34u, 0u);
    rt.memory().store8(state + 0x55u, 1u);
    put_float(rt, state + 0x58u, 1.0f);
    put(rt, state + 0x38u, 0u);
    put(rt, state + 0x3Cu, 0u);
    ctx.gpr[2] = state;
    ctx.gpr[3] = 1u;
}

// Binary search for a name in the sorted entry table.
void func_08AF8BE4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 key = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    const u32 table = word(rt, self + 0x54u);
    put(rt, frame.at(0x0u), key);
    u32 found = 0u;
    ctx.gpr[2] = table;
    ctx.gpr[3] = self;
    if (table != 0u) {
        const u32 end = table + (static_cast<u32>(rt.memory().load16(self + 0x2Au)) << 2);
        const u32 position = call(rt, ctx, 0x08C40A80u, {table, end, frame.at(0x0u)});
        if (end != position) {
            const u32 entry = word(rt, position);
            if (call(rt, ctx, 0x08B35FD8u, {word(rt, frame.at(0x0u)), word(rt, entry)}) == 0u) found = entry;
        }
    }
    ctx.gpr[2] = found;
}

// Assigns the object's number, formatted, to a string.
void func_08AB4E18(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    const u32 holder = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    const u32 object = word(rt, holder);
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB3E0Cu});
    const u32 vtable = word(rt, object);
    call_indirect(rt, ctx, word(rt, vtable + 0x54u), {object});
    const GuestResult formatted = call_guest(rt, ctx, 0x08A87EECu, {frame.at(0x0u)}, {ctx.fpr[0]});
    ctx.gpr[2] = formatted.v0;
    ctx.gpr[3] = formatted.v1;
    if (out != frame.at(0x0u)) call(rt, ctx, 0x08A5BAD8u, {out, word(rt, frame.at(0x0u))});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0x0u)});
}

// Whether the chosen count of an entry is positive.
void func_08ADC868(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const s32 which = static_cast<s32>(ctx.gpr[5]);
    GuestFrame frame(ctx, 0x10u);
    const u32 found = call(rt, ctx, 0x08ADB278u, {self, 0x08C90F14u});
    u32 result = 0u;
    if (found != 0u) {
        if (which == 1) {
            result = 0 < static_cast<s32>(word(rt, found + 0x20u)) ? 1u : 0u;
        } else if (which == 2) {
            result = 0 < static_cast<s32>(word(rt, found + 0x38u)) ? 1u : 0u;
        } else if (which == 0) {
            result = 0 < static_cast<s32>(word(rt, found + 0x30u)) ? 1u : 0u;
        }
    }
    ctx.gpr[2] = result;
}

// Lowest non-zero value among the records' table slots.
void func_08AF6F6C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 count = rt.memory().load16(self + 0x14u);
    s32 lowest = 0;
    if (count != 0u) {
        u32 record = word(rt, self + 0x18u);
        const u32 table = word(rt, self + 0x1Cu);
        for (u32 i = 0u; i != count; ++i) {
            const u32 slot = (static_cast<u32>(half_at(rt, record + 0x8Eu)) << 5) + table;
            record += 0x98u;
            const s32 value = static_cast<s32>(word(rt, slot));
            if (lowest == 0 || value < lowest) lowest = value;
        }
    }
    ctx.gpr[2] = static_cast<u32>(lowest);
}

// Records where each zero-terminated group of 8-byte records starts.
void func_08B22B80(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 a1 = ctx.gpr[5];
    const u32 a2 = ctx.gpr[6];
    u32 out = ctx.gpr[7];
    const u32 records = ctx.gpr[8];
    put(rt, self + 0x10u, ctx.gpr[9]);
    put(rt, self, a1);
    put(rt, self + 0x4u, a2);
    put(rt, self + 0x8u, out);
    put(rt, self + 0xCu, records);
    u32 start = 0u;
    for (;;) {
        u32 record = records + (start << 3);
        u32 next = start;
        u32 used;
        do {
            used = rt.memory().load16(record) | rt.memory().load16(record + 0x2u) | rt.memory().load16(record + 0x4u) |
                   rt.memory().load16(record + 0x6u);
            ++next;
            record += 0x8u;
        } while (used != 0u);
        if (start + 1u == next) break;
        rt.memory().store16(out + 0x2u, static_cast<std::uint16_t>(start));
        out += 0x4u;
        start = next;
    }
}
// func_08B22B80 with other constants:
void func_08B22E20(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 a1 = ctx.gpr[5];
    const u32 a2 = ctx.gpr[6];
    u32 out = ctx.gpr[7];
    const u32 records = ctx.gpr[8];
    put(rt, self + 0x10u, ctx.gpr[9]);
    put(rt, self, a1);
    put(rt, self + 0x4u, a2);
    put(rt, self + 0x8u, out);
    put(rt, self + 0xCu, records);
    u32 start = 0u;
    for (;;) {
        u32 record = records + (start << 3);
        u32 next = start;
        u32 used;
        do {
            used = rt.memory().load16(record) | rt.memory().load16(record + 0x2u) | rt.memory().load16(record + 0x4u) |
                   rt.memory().load16(record + 0x6u);
            ++next;
            record += 0x8u;
        } while (used != 0u);
        if (start + 1u == next) break;
        rt.memory().store16(out + 0x2u, static_cast<std::uint16_t>(start));
        out += 0x4u;
        start = next;
    }
}

// Returns a 0x28-byte structure built by the callee.
void func_08B354AC(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    GuestFrame frame(ctx, 0x40u);
    call(rt, ctx, 0x08B35454u, {frame.at(0x0u)});
    for (u32 offset = 0u; offset < 0x20u; offset += 0x10u) {
        const u32 x = word(rt, frame.at(offset));
        const u32 y = word(rt, frame.at(offset + 0x4u));
        const u32 z = word(rt, frame.at(offset + 0x8u));
        const u32 w = word(rt, frame.at(offset + 0xCu));
        put(rt, out + offset, x);
        put(rt, out + offset + 0x4u, y);
        put(rt, out + offset + 0x8u, z);
        put(rt, out + offset + 0xCu, w);
    }
    const u32 high = word(rt, frame.at(0x24u));
    const u32 low = word(rt, frame.at(0x20u));
    put(rt, out + 0x24u, high);
    put(rt, out + 0x20u, low);
    ctx.gpr[2] = out;
    ctx.gpr[3] = high;
}

// Fractional part of a float.
void func_08B49944(Runtime &rt, AllegrexContext &ctx) {
    float value = ctx.fpr[12];
    const s32 exponent = static_cast<s32>((std::bit_cast<u32>(value) >> 23) & 0xFFu) - 0x7F;
    ctx.gpr[2] = static_cast<u32>(exponent);
    if (exponent >= 0) {
        if (exponent < 0x17) {
            const s32 truncated = gt::trunc_word(value);
            const bool negative = value < 0.0f;
            float whole = static_cast<float>(truncated);
            if (negative) {
                ctx.gpr[2] = static_cast<u32>(truncated + 1);
                if (whole < value) whole = static_cast<float>(truncated + 1);
            } else {
                ctx.gpr[2] = static_cast<u32>(truncated - 1);
                if (value < whole) whole = static_cast<float>(truncated - 1);
            }
            value -= whole;
        } else {
            value = 0.0f;
        }
    }
    ctx.fpr[12] = value;
    ctx.fpr[0] = value;
}

// Function-local static: built on first use.
void func_08B8E510(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    if (rt.memory().load8(0x08D75200u) == 0u && call(rt, ctx, 0x08B6441Cu, {0x08D75200u}) != 0u) {
        put(rt, 0x08D75230u + 0x8u, 0x08CBF5C0u);
        put(rt, 0x08D75230u + 0x4u, 0x08D7523Cu);
        put(rt, 0x08D75230u, 0u);
        ctx.gpr[2] = 0x08D75230u;
        ctx.gpr[3] = 0x08CBF5C0u;
        call(rt, ctx, 0x08B64494u, {0x08D75200u});
    }
    ctx.gpr[2] = 0x08D75230u;
}

// Function-local static: built on first use.
void func_08B8EEBC(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    if (rt.memory().load8(0x08D75200u) == 0u && call(rt, ctx, 0x08B6441Cu, {0x08D75200u}) != 0u) {
        put(rt, 0x08D75230u + 0x8u, 0x08CBF5C0u);
        put(rt, 0x08D75230u + 0x4u, 0x08D7523Cu);
        put(rt, 0x08D75230u, 0u);
        ctx.gpr[2] = 0x08D75230u;
        ctx.gpr[3] = 0x08CBF5C0u;
        call(rt, ctx, 0x08B64494u, {0x08D75200u});
    }
    ctx.gpr[2] = 0x08D75230u;
}

// Function-local static: built on first use.
void func_08C445B8(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    if (rt.memory().load8(0x08D74FC0u) == 0u && call(rt, ctx, 0x08B6441Cu, {0x08D74FC0u}) != 0u) {
        put(rt, 0x08D7728Cu + 0x8u, 0x08CD7988u);
        put(rt, 0x08D7728Cu + 0x4u, 0x08D77298u);
        put(rt, 0x08D7728Cu, 0u);
        ctx.gpr[2] = 0x08D7728Cu;
        ctx.gpr[3] = 0x08CD7988u;
        call(rt, ctx, 0x08B64494u, {0x08D74FC0u});
    }
    ctx.gpr[2] = 0x08D7728Cu;
}

// Splits a box into two halves at a coordinate of one axis.
void func_088FB6B0(Runtime &rt, AllegrexContext &ctx) {
    const u32 source = ctx.gpr[4];
    const u32 first = ctx.gpr[5];
    const u32 second = ctx.gpr[6];
    const u32 index = ctx.gpr[7] << 2;
    const float scale = ctx.fpr[12];
    const auto copy_pair = [&](u32 from_a, u32 from_b, u32 to_a, u32 to_b) {
        const u32 a = word(rt, from_a);
        const u32 b = word(rt, from_b);
        put(rt, to_a, a);
        put(rt, to_b, b);
    };
    copy_pair(source, source + 0xCu, first, first + 0xCu);
    copy_pair(source + 0x4u, source + 0x10u, first + 0x4u, first + 0x10u);
    copy_pair(source + 0x8u, source + 0x14u, first + 0x8u, first + 0x14u);
    copy_pair(source, source + 0xCu, second, second + 0xCu);
    copy_pair(source + 0x4u, source + 0x10u, second + 0x4u, second + 0x10u);
    copy_pair(source + 0x14u, source + 0x8u, second + 0x14u, second + 0x8u);
    put_float(rt, index + first + 0xCu, scale);
    put_float(rt, index + second, scale);
}

// Adds a scaled row of a three-wide matrix to another.
void func_08B4D6B8(Runtime &rt, AllegrexContext &ctx) {
    const u32 matrices = ctx.gpr[4];
    const u32 source = ((ctx.gpr[6] * 3u) << 2) + matrices;
    const u32 destination = ctx.gpr[5] * 3u;
    const float scale = ctx.fpr[12];
    const u32 first = (destination << 2) + matrices;
    const float x = psp_mul(float_at(rt, source), scale);
    put_float(rt, first, float_at(rt, first) + x);
    const u32 second = ((destination + 0x1u) << 2) + matrices;
    const float y = float_at(rt, source + 0x4u);
    const float old_y = float_at(rt, second);
    put_float(rt, second, old_y + psp_mul(scale, y));
    const u32 third = ((destination + 0x2u) << 2) + matrices;
    const float z = float_at(rt, source + 0x8u);
    const float old_z = float_at(rt, third);
    put_float(rt, third, old_z + psp_mul(scale, z));
}

// Adds one column of a 4x4 matrix to another.
void func_08B4E094(Runtime &rt, AllegrexContext &ctx) {
    const u32 matrix = ctx.gpr[4];
    const u32 column = ctx.gpr[5];
    const u32 source = (ctx.gpr[6] << 2) + matrix;
    const u32 first = (column << 2) + matrix;
    const float x = float_at(rt, source);
    put_float(rt, first, float_at(rt, first) + x);
    const u32 second = ((column + 0x4u) << 2) + matrix;
    const float y = float_at(rt, source + 0x10u);
    put_float(rt, second, float_at(rt, second) + y);
    const u32 third = ((column + 0x8u) << 2) + matrix;
    const float z = float_at(rt, source + 0x20u);
    put_float(rt, third, float_at(rt, third) + z);
    const u32 fourth = ((column + 0xCu) << 2) + matrix;
    const float w = float_at(rt, source + 0x30u);
    put_float(rt, fourth, float_at(rt, fourth) + w);
}

// Reads a 2x2 block of a 4x4 matrix.
void func_08B4EBEC(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    const u32 matrix = ctx.gpr[5];
    const u32 row = static_cast<u32>(static_cast<s32>(ctx.gpr[6]) % 4);
    const u32 block = static_cast<u32>(static_cast<s32>(ctx.gpr[7]) / 4);
    const u32 low = matrix + (row << 2);
    put(rt, out, word(rt, low + (block << 4)));
    put(rt, out + 0x8u, word(rt, low + ((block + 0x1u) << 4)));
    const u32 high = matrix + ((row + 0x1u) << 2);
    put(rt, out + 0x4u, word(rt, (block << 4) + high));
    put(rt, out + 0xCu, word(rt, ((block + 0x1u) << 4) + high));
}

// Writes a 2x2 block of a 4x4 matrix.
void func_08B4ED2C(Runtime &rt, AllegrexContext &ctx) {
    const u32 matrix = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    const u32 row = static_cast<u32>(static_cast<s32>(ctx.gpr[6]) % 4);
    const u32 block = static_cast<u32>(static_cast<s32>(ctx.gpr[7]) / 4);
    const u32 low = matrix + (row << 2);
    put(rt, low + (block << 4), word(rt, source));
    put(rt, low + ((block + 0x1u) << 4), word(rt, source + 0x8u));
    const u32 high = matrix + ((row + 0x1u) << 2);
    put(rt, (block << 4) + high, word(rt, source + 0x4u));
    put(rt, ((block + 0x1u) << 4) + high, word(rt, source + 0xCu));
}

// Passes a 4x4 matrix by value.
void func_08B50698(Runtime &rt, AllegrexContext &ctx) {
    const u32 matrix = ctx.gpr[4];
    float values[16];
    for (u32 i = 0u; i < 16u; ++i) values[i] = float_at(rt, matrix + i * 4u);
    GuestFrame frame(ctx, 0x30u);
    for (u32 i = 0u; i < 8u; ++i) put_float(rt, frame.at(i * 4u), values[8u + i]);
    const GuestResult result = call_guest(rt, ctx, 0x08B51400u, {},
        {values[0], values[1], values[2], values[3], values[4], values[5], values[6], values[7]});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}

// Last key below the time of a frame, -1 when none.
void func_08907CB4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const float step = static_cast<float>(static_cast<s32>(ctx.gpr[5]));
    const float offset = ctx.fpr[12];
    const u32 count = word(rt, self + 0x34u);
    const float limit = psp_mul(step, float_at(rt, self + 0x14u)) + offset;
    s32 index = static_cast<s32>(count - 1u);
    if (index >= 0) {
        const u32 keys = word(rt, self + 0x38u);
        while (index >= 0 && !(float_at(rt, keys + static_cast<u32>(index) * 4u) < limit)) --index;
    } else {
        index = -1;
    }
    ctx.gpr[2] = static_cast<u32>(index);
}

// Value of a linear ramp at a frame.
void func_0890983C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 frame = ctx.gpr[5];
    float value = 0.0f;
    ctx.gpr[2] = rt.memory().load8(self);
    if (ctx.gpr[2] != 0u) {
        const s32 count = static_cast<s32>(word(rt, self + 0x4u));
        const u32 last = static_cast<u32>(count) - 1u;
        const float span = static_cast<float>(static_cast<s32>(last));
        if (count < 2) {
            const u32 rising = rt.memory().load8(self + 0x1u);
            const float amplitude = float_at(rt, self + 0x8u);
            ctx.gpr[2] = rising;
            value = psp_mul(rising != 0u ? -1.0f : 1.0f, amplitude);
        } else {
            const u32 forward = rt.memory().load8(self + 0x14u);
            const float amplitude = float_at(rt, self + 0x8u);
            const u32 position = forward == 0u ? last - frame : frame;
            const u32 twice = (position << 1) - last;
            ctx.gpr[2] = twice;
            value = psp_mul(amplitude, static_cast<float>(static_cast<s32>(twice))) / span;
        }
    }
    ctx.fpr[0] = value;
}

// Advances the cursor of a sprite-sheet animation.
void func_08AD058C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 ticks = word(rt, self) + 1u;
    const bool waiting = static_cast<s32>(ticks) < static_cast<s32>(word(rt, self + 0x8u));
    put(rt, self, ticks);
    if (waiting) return;
    const u32 columns = word(rt, self + 0x420u);
    const u32 column = word(rt, self + 0x418u);
    put(rt, self, 0xFFFFFFFEu);
    if (static_cast<s32>(column) < static_cast<s32>(columns - 1u)) {
        put(rt, self + 0x418u, column + 1u);
        return;
    }
    const u32 rows = word(rt, self + 0x424u);
    const u32 row = word(rt, self + 0x41Cu);
    if (static_cast<s32>(row) < static_cast<s32>(rows - 1u)) {
        put(rt, self + 0x41Cu, row + 1u);
        put(rt, self + 0x418u, 0u);
        return;
    }
    rt.memory().store8(self + 0x4u, 0u);
    put(rt, self + 0x41Cu, 0u);
    put(rt, self + 0x418u, 0u);
}

// Allocates room for a string and copies it.
void func_08AD8FF8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 owner = ctx.gpr[5];
    const u32 text = ctx.gpr[6];
    GuestFrame frame(ctx, 0x10u);
    const u32 length = call(rt, ctx, 0x08B35F60u, {text});
    call(rt, ctx, 0x08AD8F88u, {self, owner, length + 1u});
    if (word(rt, self) != 0u && owner != 0u) {
        call(rt, ctx, 0x08B7BB6Cu, {word(rt, owner), text});
    } else {
        ctx.gpr[2] = 0u;
    }
}

// Reads a 64-bit value of an entry under the semaphore.
void func_08AF0E20(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    const u32 found = call(rt, ctx, 0x08AEFD90u, {self, 0x08C9271Cu});
    u32 low = 0xFFFFFFFFu;
    u32 high = 0xFFFFFFFFu;
    if (found != 0u) {
        ctx.gpr[2] = low;
        ctx.gpr[3] = high;
        call(rt, ctx, 0x08C7AA20u, {word(rt, 0x08D41AD0u + 0x538u), 1u, 0u});
        high = word(rt, found + 0x34u);
        low = word(rt, found + 0x30u);
        call(rt, ctx, 0x08C7AA08u, {word(rt, 0x08D41AD0u + 0x538u), 1u});
    }
    ctx.gpr[2] = low;
    ctx.gpr[3] = high;
}

// Hands a request over under both locks.
void func_08B117B4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 other = ctx.gpr[5];
    {
        GuestFrame frame(ctx, 0x20u);
        call(rt, ctx, 0x08B34888u, {self + 0x14u});
        call(rt, ctx, 0x08B34888u, {other + 0x4u});
        ctx.gpr[2] = 1u;
        put(rt, other + 0xA4u, 1u);
        call(rt, ctx, 0x08B1FBECu, {self + 0x4Cu, other + 0x3Cu});
        call(rt, ctx, 0x08B34B24u, {other + 0x4u});
        call(rt, ctx, 0x08B28C74u, {self + 0x64u});
    }
    gt::tail_call(ctx, 0x08B34B24u, {self + 0x14u});
}

// XORs another bit set into this one.
void func_08B2AC60(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 other = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    const u32 begin = word(rt, self + 0x4u);
    const u32 other_end = word(rt, other + 0x8u);
    u32 from = word(rt, other + 0x4u);
    const u32 end = word(rt, self + 0x8u);
    const u32 other_count = static_cast<u32>(static_cast<s32>(other_end - from) >> 2);
    const u32 count = static_cast<u32>(static_cast<s32>(end - begin) >> 2);
    const u32 shorter = other_count < count ? frame.at(0x0u) : frame.at(0x4u);
    put(rt, frame.at(0x4u), count);
    put(rt, frame.at(0x0u), other_count);
    const u32 stop = begin + (word(rt, shorter) << 2);
    for (u32 at = begin; at < stop; at += 0x4u) {
        const u32 value = word(rt, at);
        const u32 mask = word(rt, from);
        from += 0x4u;
        put(rt, at, value ^ mask);
    }
    ctx.gpr[2] = self;
}

// Adds one row of a 4x4 matrix to another.
void func_08B4E10C(Runtime &rt, AllegrexContext &ctx) {
    const u32 matrix = ctx.gpr[4];
    const u32 row = ctx.gpr[5];
    const u32 source = (ctx.gpr[6] << 4) + matrix;
    const u32 first = (row << 4) + matrix;
    const float x = float_at(rt, source);
    put_float(rt, first, float_at(rt, first) + x);
    const u32 base = row << 2;
    const u32 second = ((base + 0x1u) << 2) + matrix;
    const float y = float_at(rt, source + 0x4u);
    put_float(rt, second, float_at(rt, second) + y);
    const u32 third = ((base + 0x2u) << 2) + matrix;
    const float z = float_at(rt, source + 0x8u);
    put_float(rt, third, float_at(rt, third) + z);
    const u32 fourth = ((base + 0x3u) << 2) + matrix;
    const float w = float_at(rt, source + 0xCu);
    put_float(rt, fourth, float_at(rt, fourth) + w);
}

} // namespace shape_batch_40
} // namespace gt::game

#define SHAPE40(address, name, kind) GT_DECOMP(address, gt::game::shape_batch_40::name, gt::ReturnKind::kind)

SHAPE40(0x089162F0u, func_089162F0, Word);
SHAPE40(0x08B0208Cu, func_08B0208C, Word);
SHAPE40(0x08B4B590u, func_08B4B590, Void);
SHAPE40(0x08B4B5F0u, func_08B4B5F0, Void);
SHAPE40(0x08B4B650u, func_08B4B650, Void);
SHAPE40(0x08B4E188u, func_08B4E188, Void);
SHAPE40(0x08B83124u, func_08B83124, Word);
SHAPE40(0x0886A288u, func_0886A288, Word);
SHAPE40(0x08AE1B8Cu, func_08AE1B8C, Word);
SHAPE40(0x08AF82C4u, func_08AF82C4, Word);
SHAPE40(0x08B2008Cu, func_08B2008C, Word);
SHAPE40(0x08B4E1E8u, func_08B4E1E8, Void);
SHAPE40(0x08B4EA70u, func_08B4EA70, Void);
SHAPE40(0x08B50C20u, func_08B50C20, Void);
SHAPE40(0x08B54C80u, func_08B54C80, Word);
SHAPE40(0x08B82AC4u, func_08B82AC4, Word);
SHAPE40(0x08B96E8Cu, func_08B96E8C, Word);
SHAPE40(0x08BBC7A0u, func_08BBC7A0, Word);
SHAPE40(0x08BBD9D4u, func_08BBD9D4, Word);
SHAPE40(0x088F6758u, func_088F6758, Void);
SHAPE40(0x088F6A0Cu, func_088F6A0C, Void);
SHAPE40(0x08ADD0ACu, func_08ADD0AC, Word);
SHAPE40(0x08AEFAD8u, func_08AEFAD8, Word);
SHAPE40(0x08B19DC8u, func_08B19DC8, Word);
SHAPE40(0x08B5168Cu, func_08B5168C, Word);
SHAPE40(0x08B594A0u, func_08B594A0, Word);
SHAPE40(0x08C59FCCu, func_08C59FCC, Void);
SHAPE40(0x0893C798u, func_0893C798, Float);
SHAPE40(0x089DB230u, func_089DB230, Void);
SHAPE40(0x08AE08FCu, func_08AE08FC, Word);
SHAPE40(0x08B1A0BCu, func_08B1A0BC, Word);
SHAPE40(0x08B49B60u, func_08B49B60, Float);
SHAPE40(0x08B49BCCu, func_08B49BCC, Float);
SHAPE40(0x08B4D54Cu, func_08B4D54C, Void);
SHAPE40(0x08B840F8u, func_08B840F8, Word);
SHAPE40(0x08B84164u, func_08B84164, Word);
SHAPE40(0x08AF2B9Cu, func_08AF2B9C, Word);
SHAPE40(0x08AF8BE4u, func_08AF8BE4, Word);
SHAPE40(0x08AB4E18u, func_08AB4E18, Void);
SHAPE40(0x08ADC868u, func_08ADC868, Word);
SHAPE40(0x08AF6F6Cu, func_08AF6F6C, Word);
SHAPE40(0x08B22B80u, func_08B22B80, Void);
SHAPE40(0x08B22E20u, func_08B22E20, Void);
SHAPE40(0x08B354ACu, func_08B354AC, Word);
SHAPE40(0x08B49944u, func_08B49944, Float);
SHAPE40(0x08B8E510u, func_08B8E510, Word);
SHAPE40(0x08B8EEBCu, func_08B8EEBC, Word);
SHAPE40(0x08C445B8u, func_08C445B8, Word);
SHAPE40(0x088FB6B0u, func_088FB6B0, Void);
SHAPE40(0x08B4D6B8u, func_08B4D6B8, Void);
SHAPE40(0x08B4E094u, func_08B4E094, Void);
SHAPE40(0x08B4EBECu, func_08B4EBEC, Void);
SHAPE40(0x08B4ED2Cu, func_08B4ED2C, Void);
SHAPE40(0x08B50698u, func_08B50698, Float);
SHAPE40(0x08907CB4u, func_08907CB4, Word);
SHAPE40(0x0890983Cu, func_0890983C, Float);
SHAPE40(0x08AD058Cu, func_08AD058C, Void);
SHAPE40(0x08AD8FF8u, func_08AD8FF8, Word);
SHAPE40(0x08AF0E20u, func_08AF0E20, DoubleWord);
SHAPE40(0x08B117B4u, func_08B117B4, Void);
SHAPE40(0x08B2AC60u, func_08B2AC60, Word);
SHAPE40(0x08B4E10Cu, func_08B4E10C, Void);
