// shape_batch_11: one function per code shape that had no decompiled sibling (tools.function_list added them on 2026-12-22). Written from the asm;
// the siblings that differ only in constants are written by tools.family_clone from these bodies.
#include "gt/fpu.hpp"
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace shape_batch_11 {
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

// Virtual dispatch: to the object at a1+0xC when the flag is set and it exists, else to a0.
void func_08B109F0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 other = ctx.gpr[5];
    const u32 extra = ctx.gpr[6];
    const u32 flag = ctx.gpr[7] & 0xFFu;
    const u32 child = flag != 0u ? word(rt, other + 0xCu) : 0u;
    if (child != 0u) {
        const u32 table = word(rt, child);
        const u32 target = word(rt, table + 0x10u);
        ctx.gpr[2] = target;
        ctx.gpr[3] = table;
        gt::tail_call(ctx, target, {child, other, extra, flag});
        return;
    }
    const u32 table = word(rt, self);
    const u32 target = word(rt, table + 0x80u);
    ctx.gpr[2] = target;
    ctx.gpr[3] = table;
    gt::tail_call(ctx, target, {self, other, extra, flag});
}

// Atomically clears bit a1 of *a0 (returns 1); a negative bit stores 0 and returns 0.
void func_08B1C03C(Runtime &rt, AllegrexContext &ctx) {
    const u32 address = ctx.gpr[4];
    const s32 bit = static_cast<s32>(ctx.gpr[5]);
    if (bit < 0) {
        put(rt, address, 0u);
        ctx.gpr[2] = 0u;
        return;
    }
    const u32 value = word(rt, address) & ~(1u << (bit & 31));
    put(rt, address, value);
    ctx.gpr[2] = 1u;
    ctx.gpr[3] = value;
}
// func_08B1C03C with other constants:
void func_08B1C264(Runtime &rt, AllegrexContext &ctx) {
    const u32 address = ctx.gpr[4];
    const s32 bit = static_cast<s32>(ctx.gpr[5]);
    if (bit < 0) {
        put(rt, address, 0u);
        ctx.gpr[2] = 0u;
        return;
    }
    const u32 value = word(rt, address) & ~(1u << (bit & 31));
    put(rt, address, value);
    ctx.gpr[2] = 1u;
    ctx.gpr[3] = value;
}

// Virtual 64-bit result of the object at +0xB0, plus the 64-bit value at +0x920.
void func_08B400F0(Runtime &rt, AllegrexContext &ctx) {
    const gt::GuestFrame original_frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    const u32 object = word(rt, self + 0xB0u);
    const u32 table = word(rt, object);
    ctx.gpr[3] = table;  // a callee that leaves v1 alone returns it
    const u32 low = call(rt, ctx, word(rt, table + 0x1Cu), {object});
    const u32 high = ctx.gpr[3];
    const u32 add_low = word(rt, self + 0x920u);
    const u32 add_high = word(rt, self + 0x924u);
    const u32 sum = low + add_low;
    ctx.gpr[2] = sum;
    ctx.gpr[3] = high + add_high + (sum < low ? 1u : 0u);
}

// A float polynomial of f12..f19 and the float on the stack.
void func_08B513B0(Runtime &rt, AllegrexContext &ctx) {
    const float a = ctx.fpr[12];
    const float b = ctx.fpr[13];
    const float c = ctx.fpr[14];
    const float d = ctx.fpr[15];
    const float e = ctx.fpr[16];
    const float f = ctx.fpr[17];
    const float g = ctx.fpr[18];
    const float h = ctx.fpr[19];
    const float stacked = float_at(rt, ctx.gpr[29]);
    float sum = psp_mul(psp_mul(-c, e), g);
    sum = sum + psp_mul(g, psp_mul(b, f));
    sum = sum + psp_mul(psp_mul(c, d), h);
    sum = sum - psp_mul(h, psp_mul(f, a));
    sum = sum - psp_mul(psp_mul(b, d), stacked);
    ctx.fpr[0] = sum + psp_mul(stacked, psp_mul(e, a));
}

// Reads the old value of the member at +0x20, then stores a1 into it.
void func_08B52C8C(Runtime &rt, AllegrexContext &ctx) {
    const u32 member = ctx.gpr[4] + 0x20u;
    const u32 value = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    const u32 old = call(rt, ctx, 0x08B54728u, {member});
    call(rt, ctx, 0x08B54720u, {member, value});
    ctx.gpr[2] = old;
}

// Copies the 0x3FC-byte block at a2 to a1.
void func_08B9B064(Runtime &rt, AllegrexContext &ctx) {
    u32 destination = ctx.gpr[5];
    u32 source = ctx.gpr[6];
    const u32 end = source + 0x3F0u;
    for (; source != end; source += 0x10u, destination += 0x10u) {
        const u32 first = word(rt, source);
        const u32 second = word(rt, source + 4u);
        const u32 third = word(rt, source + 8u);
        const u32 fourth = word(rt, source + 0xCu);
        put(rt, destination, first);
        put(rt, destination + 4u, second);
        put(rt, destination + 8u, third);
        put(rt, destination + 0xCu, fourth);
    }
    const u32 last = word(rt, source + 8u);
    const u32 head = word(rt, source);
    const u32 next = word(rt, source + 4u);
    put(rt, destination + 8u, last);
    put(rt, destination, head);
    put(rt, destination + 4u, next);
    ctx.gpr[2] = last;
    ctx.gpr[3] = head;
}
// func_08B9B064 with other constants:
void func_08B9B298(Runtime &rt, AllegrexContext &ctx) {
    u32 destination = ctx.gpr[5];
    u32 source = ctx.gpr[6];
    const u32 end = source + 0x3E0u;
    for (; source != end; source += 0x10u, destination += 0x10u) {
        const u32 first = word(rt, source);
        const u32 second = word(rt, source + 4u);
        const u32 third = word(rt, source + 8u);
        const u32 fourth = word(rt, source + 0xCu);
        put(rt, destination, first);
        put(rt, destination + 4u, second);
        put(rt, destination + 8u, third);
        put(rt, destination + 0xCu, fourth);
    }
    const u32 last = word(rt, source + 8u);
    const u32 head = word(rt, source);
    const u32 next = word(rt, source + 4u);
    put(rt, destination + 8u, last);
    put(rt, destination, head);
    put(rt, destination + 4u, next);
    ctx.gpr[2] = last;
    ctx.gpr[3] = head;
}
void func_08BBC3AC(Runtime &rt, AllegrexContext &ctx) {
    u32 destination = ctx.gpr[5];
    u32 source = ctx.gpr[6];
    const u32 end = source + 0x4A0u;
    for (; source != end; source += 0x10u, destination += 0x10u) {
        const u32 first = word(rt, source);
        const u32 second = word(rt, source + 4u);
        const u32 third = word(rt, source + 8u);
        const u32 fourth = word(rt, source + 0xCu);
        put(rt, destination, first);
        put(rt, destination + 4u, second);
        put(rt, destination + 8u, third);
        put(rt, destination + 0xCu, fourth);
    }
    const u32 last = word(rt, source + 8u);
    const u32 head = word(rt, source);
    const u32 next = word(rt, source + 4u);
    put(rt, destination + 8u, last);
    put(rt, destination, head);
    put(rt, destination + 4u, next);
    ctx.gpr[2] = last;
    ctx.gpr[3] = head;
}

// Destructor: restores the vtables, destroys the base and frees the object.
void func_08BDD408(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CC5EC0u);
        put(rt, self + 0x1Cu, 0x08CC6130u);
        put(rt, self + 0xCCu, 0x08CC6130u);
        put(rt, self + 0xA0u, 0x08CC6130u);
        put(rt, self + 0x74u, 0x08CC6130u);
        put(rt, self + 0x48u, 0x08CC6130u);
        call(rt, ctx, 0x08925F98u, {self});
    }
    gt::tail_call(ctx, 0x08B64654u, {self});
}

// Thunk (this - 0x38) of a destructor: vtables, base destructor, then release of 0xA0 bytes.
void func_08BE7394(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CC7E40u);
        put(rt, self + 0x38u, 0x08CC800Cu);
        call(rt, ctx, 0x08A101F8u, {self});
    }
    gt::tail_call(ctx, 0x08A5BC54u, {self, 0xA0u, 4u});
}

// The entry of a secondary base: `this` moved to the whole object, then the function itself.
void func_08BE738C(Runtime &, AllegrexContext &ctx) {
    gt::tail_call(ctx, 0x08BE7394u, {ctx.gpr[4] - 0x38u});
}
// func_08BE738C with other constants:
void func_08BE7530(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CCA380u);
        put(rt, self + 0x38u, 0x08CCA54Cu);
        call(rt, ctx, 0x08A101F8u, {self});
    }
    gt::tail_call(ctx, 0x08A5BC54u, {self, 0xE0u, 4u});
}

// The entry of a secondary base: `this` moved to the whole object, then the function itself.
void func_08BE7528(Runtime &, AllegrexContext &ctx) {
    gt::tail_call(ctx, 0x08BE7530u, {ctx.gpr[4] - 0x38u});
}

// Address of element a1 (size rounded up to 16) if it lies inside the block, else 0.
void func_08C3CE38(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const s32 index = static_cast<s32>(ctx.gpr[5]);
    if (index < 0) {
        ctx.gpr[2] = 0u;
        ctx.gpr[3] = self;
        return;
    }
    const u32 base = word(rt, self + 4u);
    const u32 stride = word(rt, self + 0xCu);
    const u32 size = word(rt, self + 8u);
    const u32 address = ((base + 0xFu) & ~0xFu) + static_cast<u32>(index) * ((stride + 0xFu) & ~0xFu);
    ctx.gpr[2] = address < base + size ? address : 0u;
    ctx.gpr[3] = address;
}

// Destroys a tree node: its subtree, then its value, then the node itself.
void func_08C3F8EC(Runtime &rt, AllegrexContext &ctx) {
    const u32 node = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    if (node == 0u) return;
    const u32 child = word(rt, node + 0x40u);
    call(rt, ctx, 0x08C3F8BCu, {child, word(rt, node + 0x44u), frame.at(0u)});
    const u32 value = word(rt, node + 0x40u);
    ctx.gpr[2] = value;
    if (value != 0u) call(rt, ctx, 0x08B35254u, {value});
    call(rt, ctx, 0x08B64654u, {node});
}

// Address of element a1 (size rounded up to 32) if it lies inside the block, else 0.
void func_08C4CA10(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const s32 index = static_cast<s32>(ctx.gpr[5]);
    if (index < 0) {
        ctx.gpr[2] = 0u;
        ctx.gpr[3] = self;
        return;
    }
    const u32 base = word(rt, self + 4u);
    const u32 stride = word(rt, self + 0xCu);
    const u32 size = word(rt, self + 8u);
    const u32 address = ((base + 0x1Fu) & ~0x1Fu) + static_cast<u32>(index) * ((stride + 0x1Fu) & ~0x1Fu);
    ctx.gpr[2] = address < base + size ? address : 0u;
    ctx.gpr[3] = address;
}

// When the flag is clear, marks the slot picked by entry a1 as free (-1).
void func_08860C2C(Runtime &rt, AllegrexContext &ctx) {
    const u32 index = ctx.gpr[5];
    const u32 flag = ctx.gpr[6] & 0xFFu;
    const u32 base = word(rt, ctx.gpr[7]);
    const u32 entry = base + index * 0x50u + 0x4120u;
    if (flag != 0u) {
        ctx.gpr[2] = entry;
        return;
    }
    const s32 slot = static_cast<std::int16_t>(rt.memory().load16(entry + 0x1Eu));
    const u32 table = word(rt, base + 0x3F50u);
    const u32 record = static_cast<u32>(slot) * 392u + word(rt, table);
    put(rt, record + 0x2Cu, 0xFFFFFFFFu);
    ctx.gpr[2] = 0xFFFFFFFFu;
}

// Forwards the virtual result of entry a1's object, or 0 when the entry is empty.
void func_0887ADE4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 index = ctx.gpr[5];
    u32 result = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 object = word(rt, self + index * 56u + 0x60u);
        if (object == 0u) {
            ctx.gpr[2] = 0u;
            return;
        }
        const u32 table = word(rt, object);
        result = call_indirect(rt, ctx, word(rt, table + 8u), {object});
    }
    gt::tail_call(ctx, 0x08B8F080u, {result});
}

// Copies a reference-counted pair to *a0 and takes a reference.
void func_0888712C(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    const u32 self = ctx.gpr[5];
    const u32 index = ctx.gpr[6];
    const u32 bank = word(rt, self + 0x54u);
    const u32 pair = word(rt, self + bank * 12u + 0x28u) + index * 8u;
    put(rt, out, word(rt, pair));
    const u32 counter = word(rt, pair + 4u);
    put(rt, out + 4u, counter);
    if (counter != 0u) put(rt, counter + 4u, word(rt, counter + 4u) + 1u);
    ctx.gpr[2] = out;
}
// func_0888712C with other constants:
void func_08888640(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    const u32 self = ctx.gpr[5];
    const u32 index = ctx.gpr[6];
    const u32 bank = word(rt, self + 0x48u);
    const u32 pair = word(rt, self + bank * 12u + 0x1Cu) + index * 8u;
    put(rt, out, word(rt, pair));
    const u32 counter = word(rt, pair + 4u);
    put(rt, out + 4u, counter);
    if (counter != 0u) put(rt, counter + 4u, word(rt, counter + 4u) + 1u);
    ctx.gpr[2] = out;
}

// Builds a message record on the stack from the packed bytes at a2 and posts it.
void func_0888B6C8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 argument = ctx.gpr[5];
    const u32 packed = ctx.gpr[6];
    const u32 half3 = static_cast<u32>(static_cast<s32>(static_cast<std::int16_t>(rt.memory().load16(packed + 6u))));
    const u32 byte1 = static_cast<u32>(static_cast<s32>(static_cast<std::int8_t>(rt.memory().load8(packed + 1u))));
    const u32 byte2 = static_cast<u32>(static_cast<s32>(static_cast<std::int8_t>(rt.memory().load8(packed + 2u))));
    const u32 byte3 = static_cast<u32>(static_cast<s32>(static_cast<std::int8_t>(rt.memory().load8(packed + 3u))));
    const u32 half2 = static_cast<u32>(static_cast<s32>(static_cast<std::int16_t>(rt.memory().load16(packed + 4u))));
    GuestFrame frame(ctx, 0xB0u);
    put(rt, frame.at(8u), argument);
    put(rt, frame.at(0u), 0x24u);
    put(rt, frame.at(0xCu), byte1);
    put(rt, frame.at(0x10u), byte2);
    put(rt, frame.at(0x14u), byte3);
    put(rt, frame.at(0x18u), half2);
    put(rt, frame.at(0x1Cu), half3);
    ctx.gpr[2] = 0x24u;
    ctx.gpr[3] = byte1;
    call(rt, ctx, 0x088936A4u, {word(rt, self + 0x18u), frame.at(0u), packed, byte2, byte3, half2, half3});
}

// Copies the state of the object at +0x28 into the record at a1.
void func_088B480C(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = ctx.gpr[5];
    const u32 object = word(rt, ctx.gpr[4] + 0x28u);
    put(rt, out, word(rt, object + 0x28u));
    put(rt, out + 4u, word(rt, object + 0x2Cu));
    put(rt, out + 8u, word(rt, object + 0x24u));
    put(rt, out + 0xCu, word(rt, object + 0x30u));
    u32 state = 2u;
    u32 flag = rt.memory().load8(object + 0x3Au);
    if (flag == 0u) {
        flag = static_cast<u32>(static_cast<s32>(static_cast<std::int16_t>(rt.memory().load16(object + 0x38u))));
        state = flag != 0u ? 1u : 0u;
    }
    put(rt, out + 0x10u, state);
    put(rt, out + 0x14u, word(rt, object + 0xA8u));
    put(rt, out + 0x18u, word(rt, object + 0x34u));
    ctx.gpr[2] = 1u;
    ctx.gpr[3] = flag;
}

// Forwards to the listener at a2+0x134: one virtual for index -1, another otherwise.
void func_088E97B0(Runtime &rt, AllegrexContext &ctx) {
    const u32 sender = ctx.gpr[4];
    const u32 index = ctx.gpr[5];
    const u32 owner = ctx.gpr[6];
    if (owner == 0u) return;
    const u32 listener = word(rt, owner + 0x134u);
    ctx.gpr[2] = 0xFFFFFFFFu;
    ctx.gpr[3] = listener;
    if (listener == 0u) return;
    const u32 table = word(rt, listener);
    const u32 slot = index == 0xFFFFFFFFu ? 0x88u : 0x84u;
    ctx.gpr[2] = table;
    ctx.gpr[25] = word(rt, table + slot);
    gt::tail_call(ctx, ctx.gpr[25], {listener, sender, index, index});
}

// Copies the four floats at +0x5C of the object for slot a2 to a1.
void func_08917FEC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 out = ctx.gpr[5];
    const u32 slot = ctx.gpr[6] * 4u + self;
    GuestFrame frame(ctx, 0x10u);
    const u32 source = call(rt, ctx, 0x08927E44u, {word(rt, slot + 8u), out, slot}) + 0x5Cu;
    put(rt, out, word(rt, source));
    put(rt, out + 4u, word(rt, source + 4u));
    put(rt, out + 8u, word(rt, source + 8u));
    put(rt, out + 0xCu, word(rt, source + 0xCu));
    ctx.gpr[2] = source;
}

// Complement of the value the virtual at +0x158 writes (asserts the object exists).
void func_08A5629C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0u), 0u);
    const u32 object = word(rt, self + 0x14u);
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CAF798u});
    const u32 table = word(rt, object);
    const u32 target = word(rt, table + 0x158u);
    ctx.gpr[2] = table;
    ctx.gpr[3] = target;
    call(rt, ctx, target, {object, frame.at(0u)});
    ctx.gpr[2] = ~word(rt, frame.at(0u));
}

// Forwards a1 to the virtual at +0xDC of the object at +0x1C.
void func_08A939F4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 argument = ctx.gpr[5];
    u32 object = 0u;
    u32 target = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        object = word(rt, self + 0x1Cu);
        if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB208Cu});
        const u32 table = word(rt, object);
        target = word(rt, table + 0xDCu);
        ctx.gpr[2] = target;
        ctx.gpr[3] = table;
    }
    gt::tail_call(ctx, target, {object, argument});
}

// Stores the angle pi - 0.0087 * f12, clamped to [0, pi].
void func_08AD1C2C(Runtime &rt, AllegrexContext &ctx) {
    const float pi = std::bit_cast<float>(0x40490FDBu);
    float angle = psp_mul(ctx.fpr[12], std::bit_cast<float>(0xBC0EFA35u)) + pi;
    if (angle < 0.0f) {
        angle = 0.0f;
    } else if (!(angle < pi)) {
        angle = pi;
    }
    put_float(rt, ctx.gpr[4] + 0x68u, angle);
}
// func_08AD1C2C with other constants:
void func_08AD26D8(Runtime &rt, AllegrexContext &ctx) {
    const float pi = std::bit_cast<float>(0x40490FDBu);
    float angle = psp_mul(ctx.fpr[12], std::bit_cast<float>(0xBC0EFA35u)) + pi;
    if (angle < 0.0f) {
        angle = 0.0f;
    } else if (!(angle < pi)) {
        angle = pi;
    }
    put_float(rt, ctx.gpr[4] + 0x6Cu, angle);
}

// Raises the pending flag once, then updates through +0x78 while the value at +0x4C is not zero.
void func_08AD1F48(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    u32 state = rt.memory().load8(self + 0x5Au);
    if (state == 0u) {
        const u32 bits = rt.memory().load8(self + 0x59u) | 1u;
        state = 1u;
        rt.memory().store8(self + 0x5Au, 1u);
        rt.memory().store8(self + 0x59u, static_cast<std::uint8_t>(bits));
        ctx.gpr[3] = bits;
    }
    ctx.gpr[2] = state;
    if (float_at(rt, self + 0x4Cu) == 0.0f) return;
    const u32 child = word(rt, self + 0x78u);
    ctx.gpr[2] = child;
    if (child == 0u) return;
    gt::tail_call(ctx, 0x08AD1E98u, {child, self});
}

// Binary search of the name a1 in the table of this object; returns the found entry's value.
void func_08B48848(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 name = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    if (name == 0u || rt.memory().load8(name) == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    const u32 count = word(rt, self + 4u);
    const u32 entry = call(rt, ctx, 0x08B77C14u, {name, word(rt, self + 8u), count, 8u, 0x08B48840u});
    ctx.gpr[2] = entry != 0u ? word(rt, entry + 4u) : 0u;
}

// Runs the constructor table backwards until its -1 terminator.
void func_08B823CC(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    u32 slot = 0x08C7C268u - 4u;
    u32 function = word(rt, slot);
    ctx.gpr[2] = 0x08C7C268u;
    ctx.gpr[3] = 0xFFFFFFFFu;
    while (function != 0xFFFFFFFFu) {
        slot -= 4u;
        call(rt, ctx, function, {function});
        function = word(rt, slot);
    }
}

// Installs (a1 set) or removes the two callbacks of the object at +8.
void func_08BAEF34(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 enable = ctx.gpr[5] & 0xFFu;
    const u32 target = word(rt, self + 8u);
    if (enable != 0u) {
        put(rt, target + 0x6Cu, 0x08BAF270u);
        put(rt, target + 0x74u, 0x08BAF064u);
        put(rt, target + 0x70u, self);
        put(rt, target + 0x78u, self);
        ctx.gpr[2] = target;
        ctx.gpr[3] = 0x08BAF270u;
        return;
    }
    put(rt, target + 0x78u, self);
    put(rt, target + 0x74u, 0x08BAF064u);
    put(rt, target + 0x6Cu, 0u);
    put(rt, target + 0x70u, 0u);
    ctx.gpr[2] = 0x08BAF064u;
    ctx.gpr[3] = target;
}
// func_08BAEF34 with other constants:
void func_08BBD288(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 enable = ctx.gpr[5] & 0xFFu;
    const u32 target = word(rt, self + 8u);
    if (enable != 0u) {
        put(rt, target + 0x6Cu, 0x08BC0190u);
        put(rt, target + 0x74u, 0x08BBFF84u);
        put(rt, target + 0x70u, self);
        put(rt, target + 0x78u, self);
        ctx.gpr[2] = target;
        ctx.gpr[3] = 0x08BC0190u;
        return;
    }
    put(rt, target + 0x78u, self);
    put(rt, target + 0x74u, 0x08BBFF84u);
    put(rt, target + 0x6Cu, 0u);
    put(rt, target + 0x70u, 0u);
    ctx.gpr[2] = 0x08BBFF84u;
    ctx.gpr[3] = target;
}
void func_08BCF7D4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 enable = ctx.gpr[5] & 0xFFu;
    const u32 target = word(rt, self + 8u);
    if (enable != 0u) {
        put(rt, target + 0x6Cu, 0x08BCFFF8u);
        put(rt, target + 0x74u, 0x08BCFDECu);
        put(rt, target + 0x70u, self);
        put(rt, target + 0x78u, self);
        ctx.gpr[2] = target;
        ctx.gpr[3] = 0x08BCFFF8u;
        return;
    }
    put(rt, target + 0x78u, self);
    put(rt, target + 0x74u, 0x08BCFDECu);
    put(rt, target + 0x6Cu, 0u);
    put(rt, target + 0x70u, 0u);
    ctx.gpr[2] = 0x08BCFDECu;
    ctx.gpr[3] = target;
}
void func_08BD35B4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 enable = ctx.gpr[5] & 0xFFu;
    const u32 target = word(rt, self + 8u);
    if (enable != 0u) {
        put(rt, target + 0x6Cu, 0x08BD3924u);
        put(rt, target + 0x74u, 0x08BD3718u);
        put(rt, target + 0x70u, self);
        put(rt, target + 0x78u, self);
        ctx.gpr[2] = target;
        ctx.gpr[3] = 0x08BD3924u;
        return;
    }
    put(rt, target + 0x78u, self);
    put(rt, target + 0x74u, 0x08BD3718u);
    put(rt, target + 0x6Cu, 0u);
    put(rt, target + 0x70u, 0u);
    ctx.gpr[2] = 0x08BD3718u;
    ctx.gpr[3] = target;
}
void func_08BD5E00(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 enable = ctx.gpr[5] & 0xFFu;
    const u32 target = word(rt, self + 8u);
    if (enable != 0u) {
        put(rt, target + 0x6Cu, 0x08BD7070u);
        put(rt, target + 0x74u, 0x08BD6E64u);
        put(rt, target + 0x70u, self);
        put(rt, target + 0x78u, self);
        ctx.gpr[2] = target;
        ctx.gpr[3] = 0x08BD7070u;
        return;
    }
    put(rt, target + 0x78u, self);
    put(rt, target + 0x74u, 0x08BD6E64u);
    put(rt, target + 0x6Cu, 0u);
    put(rt, target + 0x70u, 0u);
    ctx.gpr[2] = 0x08BD6E64u;
    ctx.gpr[3] = target;
}
void func_08BD5E84(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 enable = ctx.gpr[5] & 0xFFu;
    const u32 target = word(rt, self + 8u);
    if (enable != 0u) {
        put(rt, target + 0x6Cu, 0x08BD6A6Cu);
        put(rt, target + 0x74u, 0x08BD6860u);
        put(rt, target + 0x70u, self);
        put(rt, target + 0x78u, self);
        ctx.gpr[2] = target;
        ctx.gpr[3] = 0x08BD6A6Cu;
        return;
    }
    put(rt, target + 0x78u, self);
    put(rt, target + 0x74u, 0x08BD6860u);
    put(rt, target + 0x6Cu, 0u);
    put(rt, target + 0x70u, 0u);
    ctx.gpr[2] = 0x08BD6860u;
    ctx.gpr[3] = target;
}
void func_08BE0590(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 enable = ctx.gpr[5] & 0xFFu;
    const u32 target = word(rt, self + 8u);
    if (enable != 0u) {
        put(rt, target + 0x6Cu, 0x08BE10C4u);
        put(rt, target + 0x74u, 0x08BE0EB8u);
        put(rt, target + 0x70u, self);
        put(rt, target + 0x78u, self);
        ctx.gpr[2] = target;
        ctx.gpr[3] = 0x08BE10C4u;
        return;
    }
    put(rt, target + 0x78u, self);
    put(rt, target + 0x74u, 0x08BE0EB8u);
    put(rt, target + 0x6Cu, 0u);
    put(rt, target + 0x70u, 0u);
    ctx.gpr[2] = 0x08BE0EB8u;
    ctx.gpr[3] = target;
}
void func_08BE0614(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 enable = ctx.gpr[5] & 0xFFu;
    const u32 target = word(rt, self + 8u);
    if (enable != 0u) {
        put(rt, target + 0x6Cu, 0x08BE0AC0u);
        put(rt, target + 0x74u, 0x08BE08B4u);
        put(rt, target + 0x70u, self);
        put(rt, target + 0x78u, self);
        ctx.gpr[2] = target;
        ctx.gpr[3] = 0x08BE0AC0u;
        return;
    }
    put(rt, target + 0x78u, self);
    put(rt, target + 0x74u, 0x08BE08B4u);
    put(rt, target + 0x6Cu, 0u);
    put(rt, target + 0x70u, 0u);
    ctx.gpr[2] = 0x08BE08B4u;
    ctx.gpr[3] = target;
}

// Index of the element (size rounded up to 128) that starts at address a1, or -1.
void func_08C3C418(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 address = ctx.gpr[5];
    const u32 base = word(rt, self + 4u);
    const u32 first = (base + 0x7Fu) & ~0x7Fu;
    ctx.gpr[3] = first;
    if (address < first || !(address < base + word(rt, self + 8u))) {
        if (!(address < first)) ctx.gpr[3] = address - first;
        ctx.gpr[2] = 0xFFFFFFFFu;
        return;
    }
    const u32 offset = address - first;
    const u32 stride = (word(rt, self + 0xCu) + 0x7Fu) & ~0x7Fu;
    const u32 quotient = stride == 0u ? 0xFFFFFFFFu : offset / stride;
    const u32 remainder = stride == 0u ? offset : offset % stride;
    ctx.gpr[2] = remainder == 0u ? quotient : 0xFFFFFFFFu;
    ctx.gpr[3] = remainder;
}

// Index of the element (size rounded up to 16) that starts at address a1, or -1.
void func_08C3CE88(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 address = ctx.gpr[5];
    const u32 base = word(rt, self + 4u);
    const u32 first = (base + 0xFu) & ~0xFu;
    ctx.gpr[3] = first;
    if (address < first || !(address < base + word(rt, self + 8u))) {
        if (!(address < first)) ctx.gpr[3] = address - first;
        ctx.gpr[2] = 0xFFFFFFFFu;
        return;
    }
    const u32 offset = address - first;
    const u32 stride = (word(rt, self + 0xCu) + 0xFu) & ~0xFu;
    const u32 quotient = stride == 0u ? 0xFFFFFFFFu : offset / stride;
    const u32 remainder = stride == 0u ? offset : offset % stride;
    ctx.gpr[2] = remainder == 0u ? quotient : 0xFFFFFFFFu;
    ctx.gpr[3] = remainder;
}

// Index of the element (size rounded up to 32) that starts at address a1, or -1.
void func_08C4CA60(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 address = ctx.gpr[5];
    const u32 base = word(rt, self + 4u);
    const u32 first = (base + 0x1Fu) & ~0x1Fu;
    ctx.gpr[3] = first;
    if (address < first || !(address < base + word(rt, self + 8u))) {
        if (!(address < first)) ctx.gpr[3] = address - first;
        ctx.gpr[2] = 0xFFFFFFFFu;
        return;
    }
    const u32 offset = address - first;
    const u32 stride = (word(rt, self + 0xCu) + 0x1Fu) & ~0x1Fu;
    const u32 quotient = stride == 0u ? 0xFFFFFFFFu : offset / stride;
    const u32 remainder = stride == 0u ? offset : offset % stride;
    ctx.gpr[2] = remainder == 0u ? quotient : 0xFFFFFFFFu;
    ctx.gpr[3] = remainder;
}

// Static constructor / destructor entry (a0 = 1 builds, 0 destroys) for priority 0xFFFF.
void func_088053D4(Runtime &rt, AllegrexContext &ctx) {
    const u32 initialize = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (initialize == 1u) {
        ctx.gpr[2] = 0xFFFFu;
        if (priority == 0xFFFFu) gt::tail_call(ctx, 0x08B84E84u, {0x08CE2888u, 0x08C97B54u, 0x08C97B68u});
        return;
    }
    ctx.gpr[2] = 1u;
    if (initialize != 0u) return;
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) gt::tail_call(ctx, 0x08B84FACu, {0x08CE2888u, priority});
}
// func_088053D4 with other constants:
void func_08AD3558(Runtime &rt, AllegrexContext &ctx) {
    const u32 initialize = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (initialize == 1u) {
        ctx.gpr[2] = 0xFFFFu;
        if (priority == 0xFFFFu) gt::tail_call(ctx, 0x08C3DF88u, {0x08D404ACu, 0x08CB4A20u, 0x08CB4A30u});
        return;
    }
    ctx.gpr[2] = 1u;
    if (initialize != 0u) return;
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) gt::tail_call(ctx, 0x08C3DFCCu, {0x08D404ACu, priority});
}

// Copies the 0x3C bytes at +0xA78 of the object at +0xC to a1.
void func_088A0404(Runtime &rt, AllegrexContext &ctx) {
    u32 destination = ctx.gpr[5];
    const u32 object = word(rt, ctx.gpr[4] + 0xCu);
    u32 source = object + 0xA78u;
    const u32 end = object + 0xAA8u;
    for (; source != end; source += 0x10u, destination += 0x10u) {
        const u32 first = word(rt, source);
        const u32 second = word(rt, source + 4u);
        const u32 third = word(rt, source + 8u);
        const u32 fourth = word(rt, source + 0xCu);
        put(rt, destination, first);
        put(rt, destination + 4u, second);
        put(rt, destination + 8u, third);
        put(rt, destination + 0xCu, fourth);
    }
    const u32 last = word(rt, source + 8u);
    const u32 head = word(rt, source);
    const u32 next = word(rt, source + 4u);
    put(rt, destination + 8u, last);
    put(rt, destination, head);
    put(rt, destination + 4u, next);
    ctx.gpr[2] = last;
    ctx.gpr[3] = head;
}

// Wraps the angle f12 by whole turns.
void func_088D2D88(Runtime &rt, AllegrexContext &ctx) {
    const float angle = ctx.fpr[12];
    const float two_pi = std::bit_cast<float>(0x40C90FDBu);
    const float turns = (std::fabs(angle) + std::bit_cast<float>(0x40490FDBu)) / two_pi;
    const s32 whole = turns < 2147483648.0f ? gt::trunc_word(turns) : 0x7FFFFFFF;
    const float step = angle < 0.0f ? two_pi : std::bit_cast<float>(0xC0C90FDBu);
    ctx.fpr[0] = angle + psp_mul(step, static_cast<float>(whole));
}

// Stores the 8-byte record a1, with its first byte set to 1, in slot a0 and clears that byte again.
void func_088DC128(Runtime &rt, AllegrexContext &ctx) {
    const u32 offset = ctx.gpr[4] * 8u;
    const u32 record = ctx.gpr[5];
    const u32 owner = ctx.gpr[6];
    u32 bytes[8];
    for (u32 i = 0u; i < 8u; ++i) bytes[i] = rt.memory().load8(record + i);
    bytes[0] = 1u;
    GuestFrame frame(ctx, 0x10u);
    const u32 slot = word(rt, owner + 0x598u) + offset;
    for (u32 i = 0u; i < 8u; ++i) rt.memory().store8(slot + i, static_cast<std::uint8_t>(bytes[i]));
    const u32 table = word(rt, owner + 0x598u);
    rt.memory().store8(table + offset, 0u);
    ctx.gpr[2] = table;
    ctx.gpr[3] = bytes[0] | (bytes[1] << 8) | (bytes[2] << 16) | (bytes[3] << 24);
}

// Cubic ease in / out of 2 * f12, from f13 with amplitude f14.
void func_089D6A4C(Runtime &rt, AllegrexContext &ctx) {
    const float time = ctx.fpr[12] + ctx.fpr[12];
    const float start = ctx.fpr[13];
    const float half = psp_mul(ctx.fpr[14], 0.5f);
    const float back = time - 2.0f;
    const float square = psp_mul(back, back);
    if (time < 1.0f) {
        ctx.fpr[0] = start + psp_mul(time, psp_mul(time, psp_mul(time, half)));
        return;
    }
    ctx.fpr[0] = psp_mul(half, psp_mul(back, square) + 2.0f) + start;
}

// Sine ease: f14 - f14 * f(f12 * pi / 2) + f13.
void func_089D7154(Runtime &rt, AllegrexContext &ctx) {
    const float angle = psp_mul(ctx.fpr[12], std::bit_cast<float>(0x3FC90FDBu));
    const float start = ctx.fpr[13];
    const float amplitude = ctx.fpr[14];
    GuestFrame frame(ctx, 0x20u);
    const GuestResult result = call_guest(rt, ctx, 0x08B662C4u, {}, {angle});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = (amplitude + psp_mul(-amplitude, result.f0)) + start;
}

// The float at +0xC of element a1 (clamped to the list) of the list at +0x10C.
void func_08A0758C(Runtime &rt, AllegrexContext &ctx) {
    const u32 list = ctx.gpr[4] + 0x10Cu;
    const s32 requested = static_cast<s32>(ctx.gpr[5]);
    GuestFrame frame(ctx, 0x10u);
    const s32 count = static_cast<s32>(call(rt, ctx, 0x089FA8A0u, {list}));
    s32 index = requested > 0 ? requested : 0;
    if (!(index < count)) index = count - 1;
    const u32 element = call(rt, ctx, 0x089F9B54u, {list, static_cast<u32>(index)});
    ctx.fpr[0] = float_at(rt, element + 0xCu);
}

// Pumps events while the busy flag stays set.
void func_08AC848C(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    u32 busy = rt.memory().load8(0x08CFFF99u);
    while (busy != 0u) {
        call(rt, ctx, 0x08B2E2B8u, {0x18D86u});
        const u32 result = call(rt, ctx, 0x08B34DC0u);
        call(rt, ctx, 0x08AD4F1Cu, {result});
        busy = rt.memory().load8(0x08CFFF99u);
    }
    ctx.gpr[2] = busy;
}

// Sets the two bytes at +0x52 / +0x53 of every node whose id is the one in the request.
void func_08AE840C(Runtime &rt, AllegrexContext &ctx) {
    const u32 head = word(rt, ctx.gpr[4] + 0x1Cu);
    const u32 request = ctx.gpr[5];
    const u32 second = word(rt, request + 0xCu);
    const u32 key = word(rt, head + 8u);
    const u32 id = word(rt, request + 4u);
    u32 ended = static_cast<s32>(key) < 0 ? 1u : 0u;
    u32 node = ended != 0u ? 0u : head;
    const u32 first = word(rt, request + 8u);
    while (node != 0u) {
        if (word(rt, node + 8u) == id) {
            rt.memory().store8(node + 0x52u, static_cast<std::uint8_t>(first));
            rt.memory().store8(node + 0x53u, static_cast<std::uint8_t>(second));
        }
        const u32 next = word(rt, node + 4u);
        ended = static_cast<s32>(word(rt, next + 8u)) < 0 ? 1u : 0u;
        node = ended != 0u ? 0u : next;
        ctx.gpr[3] = node;
    }
    ctx.gpr[2] = ended;
}

// Maps the result of the call on a1: busy -> 0, 0 -> 1, errors stay negative.
void func_08B46374(Runtime &rt, AllegrexContext &ctx) {
    const u32 handle = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    const u32 status = call(rt, ctx, 0x08C7AE68u, {handle, 0u, 1u});
    u32 result = 0u;
    if (status != 0x80410709u) {
        if (status == 0u) {
            result = 1u;
        } else {
            result = static_cast<s32>(status) < -1 ? status : 0xFFFFFFFFu;
        }
    }
    ctx.gpr[2] = result;
    ctx.gpr[3] = result;
}

// Runs the object's two virtuals around a setup call and counts it.
void func_08B47530(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    const u32 table = word(rt, self);
    const u32 begin = word(rt, table + 0x14u);
    ctx.gpr[2] = table;
    ctx.gpr[3] = begin;
    call(rt, ctx, begin, {self});
    call(rt, ctx, 0x08B472ACu, {self, 1u});
    const u32 again = word(rt, self);
    ctx.gpr[3] = again;
    call_indirect(rt, ctx, word(rt, again + 0x18u), {self});
    const u32 count = word(rt, 0x08D69508u) + 1u;
    put(rt, 0x08D69508u, count);
    ctx.gpr[2] = count;
}

// Appends the four buffer-setting GE commands to the display list at +0x5C.
void func_08B593B4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 second = word(rt, self + 0x128u);
    const u32 first = word(rt, self + 0x118u);
    const u32 list = word(rt, self + 0x5Cu);
    const u32 width = rt.memory().load16(self + 0xD6u);
    const u32 height = rt.memory().load16(self + 0xD8u);
    put(rt, list, (first >> 8) | 0x44000000u);
    put(rt, list + 4u, (second >> 8) | 0x47000000u);
    put(rt, list + 8u, 0xD6000000u | width);
    put(rt, list + 0xCu, 0xD7000000u | height);
    ctx.gpr[2] = list + 0x10u;
    ctx.gpr[3] = 0x47000000u;
    put(rt, self + 0x5Cu, list + 0x10u);
}

// Releases the object held by *a1 through its virtual destructor and frees the holder.
void func_08B9679C(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = ctx.gpr[5];
    {
        GuestFrame frame(ctx, 0x10u);
        if (holder == 0u) return;
        const u32 object = word(rt, holder);
        ctx.gpr[2] = object;
        if (object != 0u) {
            const u32 table = word(rt, object);
            const u32 target = word(rt, table + 0x2Cu);
            ctx.gpr[2] = table;
            ctx.gpr[3] = target;
            call(rt, ctx, target, {object});
            put(rt, holder, 0u);
        }
    }
    gt::tail_call(ctx, 0x08B64654u, {holder});
}

// Deletes a1: its member at +0x28, its base, then the memory.
void func_08BAD358(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[5];
    {
        GuestFrame frame(ctx, 0x10u);
        if (self == 0u) return;
        const u32 member = word(rt, self + 0x28u);
        ctx.gpr[2] = member;
        if (member != 0u) call(rt, ctx, 0x08B61FC0u, {member});
        put(rt, self + 0x28u, 0u);
        call(rt, ctx, 0x08B28DC4u, {self});
    }
    gt::tail_call(ctx, 0x08B64654u, {self});
}

// Allocates and constructs a 0x4D8-byte object from a0.
void func_08BAE1E8(Runtime &rt, AllegrexContext &ctx) {
    const u32 source = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    const u32 object = call(rt, ctx, 0x08B2B3ECu, {0x4D8u});
    call(rt, ctx, 0x088A73E4u, {object});
    put(rt, object, 0x08CC2BE8u);
    call(rt, ctx, 0x088A5450u, {object, source});
    ctx.gpr[2] = object;
}

// Whether the index at +0x10 is below the size the virtual of the object at +8 returns.
void func_08C1E594(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    const u32 object = word(rt, self + 8u);
    const u32 index = word(rt, self + 0x10u);
    ctx.gpr[2] = self;
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CAFB14u});
    const u32 table = word(rt, object);
    ctx.gpr[3] = table;
    const u32 size = call_indirect(rt, ctx, word(rt, table + 0x7Cu), {object});
    ctx.gpr[2] = index < size ? 1u : 0u;
}

// Terminates the text buffer and replaces its line breaks by zeros.
void func_088759BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 buffer = word(rt, self + 8u);
    if (buffer == 0u) return;
    rt.memory().store8(buffer + word(rt, self + 4u), 0u);
    const u32 end = buffer + word(rt, self + 4u);
    u32 last = word(rt, self + 4u);
    for (u32 at = buffer; at != end; ++at) {
        const s32 letter = static_cast<std::int8_t>(rt.memory().load8(at));
        if (letter == 10 || letter == 13) rt.memory().store8(at, 0u);
        last = static_cast<u32>(letter);
    }
    ctx.gpr[2] = end;
    ctx.gpr[3] = last;
}

// Allocates 16 zeroed records of a1 bytes and initialises them.
void func_08891BF8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 size = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    const u32 block = call(rt, ctx, 0x08B2B4D8u, {0x10u});
    put(rt, self, block);
    put(rt, self + 4u, size);
    call(rt, ctx, 0x08B36018u, {block, 0u, size});
    call(rt, ctx, 0x08891B40u, {self});
    rt.memory().store8(self + 0xADu, 1u);
    ctx.gpr[2] = 1u;
}

// Address of the a1-th used entry (index map of 16-bit slots), or 0.
void func_088A164C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    u32 skip = ctx.gpr[5];
    const s32 count = static_cast<s32>(word(rt, self + 0x14u));
    if (count > 0) {
        u32 map = word(rt, self + 0x10u);
        for (s32 i = 0; i != count; ++i, map += 2u) {
            const s32 slot = static_cast<std::int16_t>(rt.memory().load16(map));
            if (slot == -1) continue;
            if (skip == 0u) {
                ctx.gpr[2] = word(rt, self + 8u) + static_cast<u32>(slot) * 0x430u;
                return;
            }
            --skip;
        }
    }
    ctx.gpr[2] = 0u;
}

// Cosine ease: f13 - f14 / 2 * (f(f12 * pi) - 1).
void func_089D71F4(Runtime &rt, AllegrexContext &ctx) {
    const float angle = psp_mul(ctx.fpr[12], std::bit_cast<float>(0x40490FDBu));
    const float start = ctx.fpr[13];
    const float scale = psp_mul(ctx.fpr[14], -0.5f);
    GuestFrame frame(ctx, 0x20u);
    const GuestResult result = call_guest(rt, ctx, 0x08B662C4u, {}, {angle});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = psp_mul(scale, result.f0 - 1.0f) + start;
}

// Formats the two words at a1+0x18 and builds the string a0 from the text.
void func_08A8ACEC(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    const u32 extra = ctx.gpr[7];
    GuestFrame frame(ctx, 0x60u);
    const u32 text = frame.at(1u);
    const u32 first = word(rt, source + 0x18u);
    const u32 second = word(rt, source + 0x1Cu);
    call(rt, ctx, 0x08B3767Cu, {text, 0x40u, 0x08CB1C48u, extra, first, second});
    call(rt, ctx, 0x08B85EB8u, {out, text, frame.at(0u)});
    ctx.gpr[2] = out;
}

// Static constructor / destructor entry (a0 = 1 builds, 0 destroys) for priority 0xFFFF.
void func_08ABDF94(Runtime &rt, AllegrexContext &ctx) {
    const u32 initialize = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (initialize == 1u) {
        ctx.gpr[2] = 0xFFFFu;
        if (priority == 0xFFFFu) gt::tail_call(ctx, 0x08B1DDECu, {0x08CFFB58u, 0x08D68AACu, 0x08CB4630u, 0u});
        return;
    }
    ctx.gpr[2] = 1u;
    if (initialize != 0u) return;
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) gt::tail_call(ctx, 0x08B1DE1Cu, {0x08CFFB58u, priority});
}
// func_08ABDF94 with other constants:
void func_08B1D748(Runtime &rt, AllegrexContext &ctx) {
    const u32 initialize = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (initialize == 1u) {
        ctx.gpr[2] = 0xFFFFu;
        if (priority == 0xFFFFu) gt::tail_call(ctx, 0x08B1DDECu, {0x08D68A94u, 0x08D68AACu, 0x08CB5360u, 0u});
        return;
    }
    ctx.gpr[2] = 1u;
    if (initialize != 0u) return;
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) gt::tail_call(ctx, 0x08B1DE1Cu, {0x08D68A94u, priority});
}
void func_08B1DCB8(Runtime &rt, AllegrexContext &ctx) {
    const u32 initialize = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (initialize == 1u) {
        ctx.gpr[2] = 0xFFFFu;
        if (priority == 0xFFFFu) gt::tail_call(ctx, 0x08B1DDECu, {0x08D68AACu, 0x08D68AC4u, 0x08CB5368u, 0u});
        return;
    }
    ctx.gpr[2] = 1u;
    if (initialize != 0u) return;
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) gt::tail_call(ctx, 0x08B1DE1Cu, {0x08D68AACu, priority});
}

// Builds, once, the table of 14 pairs from the (index, a, b) triples.
void func_08B4956C(Runtime &rt, AllegrexContext &ctx) {
    if (rt.memory().load8(0x08D69598u) != 0u) return;
    u32 triple = 0x08C9550Cu;
    for (u32 i = 0u; i != 14u; ++i, triple += 0xCu) {
        const u32 index = word(rt, triple);
        const u32 first = word(rt, triple + 4u);
        const u32 second = word(rt, triple + 8u);
        const u32 pair = index * 8u + 0x08D69528u;
        put(rt, pair + 4u, second);
        put(rt, pair, first);
    }
    rt.memory().store8(0x08D69598u, 1u);
}

// The count at +0x3C times the virtual size of the object at +0x38.
void func_08B86DFC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    const u32 object = word(rt, self + 0x38u);
    const u32 count = word(rt, self + 0x3Cu);
    ctx.gpr[2] = self;
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C97DC4u});
    const u32 table = word(rt, object);
    ctx.gpr[3] = table;
    const u32 size = call_indirect(rt, ctx, word(rt, table + 0x120u), {object});
    ctx.gpr[2] = count * size;
}

// Thunk (this - 0x38) of a destructor: vtables, members, base, then release of 0x88 bytes.
void func_08B89A4C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CBDDE8u);
        put(rt, self + 0x38u, 0x08CBDFB4u);
        ctx.gpr[2] = 0x08CBDFB4u;
        call(rt, ctx, 0x08A5B9ECu, {self + 0x7Cu});
        call(rt, ctx, 0x08A101F8u, {self});
    }
    gt::tail_call(ctx, 0x08A5BC54u, {self, 0x88u, 4u});
}

// The entry of a secondary base: `this` moved to the whole object, then the function itself.
void func_08B89A44(Runtime &, AllegrexContext &ctx) {
    gt::tail_call(ctx, 0x08B89A4Cu, {ctx.gpr[4] - 0x38u});
}

// Deletes a1: its four members in reverse order, then the memory.
void func_08BA46C4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[5];
    {
        GuestFrame frame(ctx, 0x10u);
        if (self == 0u) return;
        call(rt, ctx, 0x08884B0Cu, {self + 0x3Cu});
        call(rt, ctx, 0x0887104Cu, {self + 0x28u});
        call(rt, ctx, 0x0886FCA4u, {self + 0x14u});
        call(rt, ctx, 0x08882DC0u, {self});
    }
    gt::tail_call(ctx, 0x08B64654u, {self});
}

// Deletes a1: its base and members, then the memory.
void func_08BAB7E4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[5];
    {
        GuestFrame frame(ctx, 0x10u);
        if (self == 0u) return;
        call(rt, ctx, 0x0888EA68u, {self});
        call(rt, ctx, 0x08893CC0u, {self + 0x198u});
        call(rt, ctx, 0x08894028u, {self + 0x190u});
        call(rt, ctx, 0x088D5CF0u, {self + 0x188u});
    }
    gt::tail_call(ctx, 0x08B64654u, {self});
}

// Deletes a1: clears it when in use, destroys its members, then the memory.
void func_08BAB8F8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[5];
    {
        GuestFrame frame(ctx, 0x10u);
        if (self == 0u) return;
        const u32 used = word(rt, self);
        ctx.gpr[2] = used;
        if (used != 0u) call(rt, ctx, 0x08891650u, {self});
        call(rt, ctx, 0x08891014u, {self + 0x14u});
        call(rt, ctx, 0x0888F3E0u, {self + 8u});
    }
    gt::tail_call(ctx, 0x08B64654u, {self});
}

// Deletes a1: its two members, then the memory.
void func_08C3CB2C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[5];
    {
        GuestFrame frame(ctx, 0x10u);
        if (self == 0u) return;
        call(rt, ctx, 0x08B28DC4u, {self + 0xB68u});
        call(rt, ctx, 0x08AC2D08u, {self + 0x9DCu});
    }
    gt::tail_call(ctx, 0x08B64654u, {self});
}

// Calls the same method on every element of the array at +8.
void func_088A1324(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    const s32 count = static_cast<s32>(word(rt, self + 0x14u));
    ctx.gpr[2] = static_cast<u32>(count);
    if (count <= 0) return;
    s32 index = 0;
    u32 offset = 0u;
    bool more = true;
    while (more) {
        const u32 array = word(rt, self + 8u);
        ++index;
        call(rt, ctx, 0x088A3F90u, {array + offset});
        more = index < static_cast<s32>(word(rt, self + 0x14u));
        offset += 0x430u;
    }
    ctx.gpr[2] = 0u;
}

// The float of element a1 of the list at +0x10, or 0 when the index is out of range.
void func_088C4F9C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const s32 index = static_cast<s32>(ctx.gpr[5]);
    bool inside = false;
    {
        GuestFrame frame(ctx, 0x10u);
        const s32 count = static_cast<s32>(call(rt, ctx, 0x088FAED4u, {word(rt, self + 0x10u)}));
        ctx.gpr[2] = index < count ? 1u : 0u;
        inside = index >= 0 && index < count;
    }
    if (!inside) {
        ctx.fpr[0] = 0.0f;
        return;
    }
    gt::tail_call(ctx, 0x088FAEFCu, {word(rt, self + 0x10u), static_cast<u32>(index)});
}

} // namespace shape_batch_11
} // namespace gt::game

#define SHAPE11(address, name, kind) GT_DECOMP(address, gt::game::shape_batch_11::name, gt::ReturnKind::kind)

SHAPE11(0x08B109F0u, func_08B109F0, Word);
SHAPE11(0x08B1C03Cu, func_08B1C03C, Word);
SHAPE11(0x08B1C264u, func_08B1C264, Word);
SHAPE11(0x08B400F0u, func_08B400F0, DoubleWord);
SHAPE11(0x08B513B0u, func_08B513B0, Float);
SHAPE11(0x08B52C8Cu, func_08B52C8C, Word);
SHAPE11(0x08B9B064u, func_08B9B064, Word);
SHAPE11(0x08B9B298u, func_08B9B298, Word);
SHAPE11(0x08BBC3ACu, func_08BBC3AC, Word);
SHAPE11(0x08BDD408u, func_08BDD408, Word);
SHAPE11(0x08BE7394u, func_08BE7394, Word);
SHAPE11(0x08BE738Cu, func_08BE738C, Word);
SHAPE11(0x08BE7530u, func_08BE7530, Word);
SHAPE11(0x08BE7528u, func_08BE7528, Word);
SHAPE11(0x08C3CE38u, func_08C3CE38, Word);
SHAPE11(0x08C3F8ECu, func_08C3F8EC, Word);
SHAPE11(0x08C4CA10u, func_08C4CA10, Word);
SHAPE11(0x08860C2Cu, func_08860C2C, Word);
SHAPE11(0x0887ADE4u, func_0887ADE4, Word);
SHAPE11(0x0888712Cu, func_0888712C, Word);
SHAPE11(0x08888640u, func_08888640, Word);
SHAPE11(0x0888B6C8u, func_0888B6C8, Word);
SHAPE11(0x088B480Cu, func_088B480C, Word);
SHAPE11(0x088E97B0u, func_088E97B0, Word);
SHAPE11(0x08917FECu, func_08917FEC, Word);
SHAPE11(0x08A5629Cu, func_08A5629C, Word);
SHAPE11(0x08A939F4u, func_08A939F4, Word);
SHAPE11(0x08AD1C2Cu, func_08AD1C2C, Void);
SHAPE11(0x08AD26D8u, func_08AD26D8, Void);
SHAPE11(0x08AD1F48u, func_08AD1F48, Word);
SHAPE11(0x08B48848u, func_08B48848, Word);
SHAPE11(0x08B823CCu, func_08B823CC, Word);
SHAPE11(0x08BAEF34u, func_08BAEF34, Word);
SHAPE11(0x08BBD288u, func_08BBD288, Word);
SHAPE11(0x08BCF7D4u, func_08BCF7D4, Word);
SHAPE11(0x08BD35B4u, func_08BD35B4, Word);
SHAPE11(0x08BD5E00u, func_08BD5E00, Word);
SHAPE11(0x08BD5E84u, func_08BD5E84, Word);
SHAPE11(0x08BE0590u, func_08BE0590, Word);
SHAPE11(0x08BE0614u, func_08BE0614, Word);
SHAPE11(0x08C3C418u, func_08C3C418, Word);
SHAPE11(0x08C3CE88u, func_08C3CE88, Word);
SHAPE11(0x08C4CA60u, func_08C4CA60, Word);
SHAPE11(0x088053D4u, func_088053D4, Word);
SHAPE11(0x08AD3558u, func_08AD3558, Word);
SHAPE11(0x088A0404u, func_088A0404, Word);
SHAPE11(0x088D2D88u, func_088D2D88, Float);
SHAPE11(0x088DC128u, func_088DC128, Word);
SHAPE11(0x089D6A4Cu, func_089D6A4C, Float);
SHAPE11(0x089D7154u, func_089D7154, Float);
SHAPE11(0x08A0758Cu, func_08A0758C, Float);
SHAPE11(0x08AC848Cu, func_08AC848C, Word);
SHAPE11(0x08AE840Cu, func_08AE840C, Word);
SHAPE11(0x08B46374u, func_08B46374, Word);
SHAPE11(0x08B47530u, func_08B47530, Word);
SHAPE11(0x08B593B4u, func_08B593B4, Word);
SHAPE11(0x08B9679Cu, func_08B9679C, Word);
SHAPE11(0x08BAD358u, func_08BAD358, Word);
SHAPE11(0x08BAE1E8u, func_08BAE1E8, Word);
SHAPE11(0x08C1E594u, func_08C1E594, Word);
SHAPE11(0x088759BCu, func_088759BC, Word);
SHAPE11(0x08891BF8u, func_08891BF8, Word);
SHAPE11(0x088A164Cu, func_088A164C, Word);
SHAPE11(0x089D71F4u, func_089D71F4, Float);
SHAPE11(0x08A8ACECu, func_08A8ACEC, Word);
SHAPE11(0x08ABDF94u, func_08ABDF94, Word);
SHAPE11(0x08B1D748u, func_08B1D748, Word);
SHAPE11(0x08B1DCB8u, func_08B1DCB8, Word);
SHAPE11(0x08B4956Cu, func_08B4956C, Void);
SHAPE11(0x08B86DFCu, func_08B86DFC, Word);
SHAPE11(0x08B89A4Cu, func_08B89A4C, Word);
SHAPE11(0x08B89A44u, func_08B89A44, Word);
SHAPE11(0x08BA46C4u, func_08BA46C4, Word);
SHAPE11(0x08BAB7E4u, func_08BAB7E4, Word);
SHAPE11(0x08BAB8F8u, func_08BAB8F8, Word);
SHAPE11(0x08C3CB2Cu, func_08C3CB2C, Word);
SHAPE11(0x088A1324u, func_088A1324, Word);
SHAPE11(0x088C4F9Cu, func_088C4F9C, Float);
