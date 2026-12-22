// shape_batch_13: one function per code shape that had no decompiled sibling (tools.function_list added them on 2026-12-22). Written from the asm;
// the siblings that differ only in constants are written by tools.family_clone from these bodies.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace shape_batch_13 {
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

void func_08BC3704(Runtime &rt, AllegrexContext &ctx) {
    // Allocates a holder object, fills it from the source and puts it in the slot; the previous one is released.
    const u32 slot = ctx.gpr[5];
    const u32 source = ctx.gpr[6];
    GuestFrame frame(ctx, 0x10);
    const u32 object = call(rt, ctx, 0x08B62344u, {8});
    put(rt, object, 0x08CC50B8u);
    rt.memory().store16(object + 0x4, rt.memory().load16(source));
    const u32 previous = word(rt, slot);
    put(rt, slot, object);
    if (previous != 0) {
        const u32 table = word(rt, previous);
        ctx.gpr[2] = table;
        tail_call(ctx, word(rt, table + 0x4), {previous});
    }
}
// func_08BC3704 with other constants:
void func_08BC3798(Runtime &rt, AllegrexContext &ctx) {
    // Allocates a holder object, fills it from the source and puts it in the slot; the previous one is released.
    const u32 slot = ctx.gpr[5];
    const u32 source = ctx.gpr[6];
    GuestFrame frame(ctx, 0x10);
    const u32 object = call(rt, ctx, 0x08B62344u, {8});
    put(rt, object, 0x08CC5070u);
    rt.memory().store16(object + 0x4, rt.memory().load16(source));
    const u32 previous = word(rt, slot);
    put(rt, slot, object);
    if (previous != 0) {
        const u32 table = word(rt, previous);
        ctx.gpr[2] = table;
        tail_call(ctx, word(rt, table + 0x4), {previous});
    }
}

void func_08C2DEF4(Runtime &rt, AllegrexContext &ctx) {
    // Empties the vector at +0x14 and releases its old storage.
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20);
    const u32 end = word(rt, self + 0x18);
    const u32 first = word(rt, self + 0x14);
    const u32 capacity = word(rt, self + 0x1C);
    put(rt, self + 0x1C, 0);
    put(rt, self + 0x14, 0);
    put(rt, self + 0x18, 0);
    put(rt, frame.at(0xC), capacity);
    put(rt, frame.at(0x4), first);
    put(rt, frame.at(0x8), end);
    ctx.gpr[2] = self;
    call(rt, ctx, 0x08B856B0u, {first, end, frame.at(0), end, capacity});
    const u32 storage = word(rt, frame.at(0x4));
    const u32 bytes = static_cast<u32>(static_cast<s32>(word(rt, frame.at(0xC)) - storage) >> 2) << 2;
    ctx.gpr[2] = storage;
    if (storage != 0) call(rt, ctx, 0x08A5BC54u, {storage, bytes, 4});
}

void func_08C4F0A8(Runtime &rt, AllegrexContext &ctx) {
    // Tests the record by the kind at +0x8.
    const u32 kind = rt.memory().load16(ctx.gpr[4] + 0x8);
    const u32 record = ctx.gpr[5];
    u32 result = 0;
    if (kind == 10) {
        if (word(rt, record + 0x14) == word(rt, record)) {
            put(rt, record + 0x10, word(rt, record + 0x4));
            result = 1;
        }
    } else if (kind == 11) {
        result = word(rt, record + 0x14) == word(rt, record + 0x4) ? 1 : 0;
    } else if (kind == 2 || kind == 3) {
        result = 1;
    }
    ctx.gpr[2] = result;
}

void func_088AF350(Runtime &rt, AllegrexContext &ctx) {
    // Advances one particle's position (+0x0) and one more value (+0x20) by their rates times the step.
    const u32 self = ctx.gpr[4];
    const u32 index = ctx.gpr[5];
    const u32 flags = word(rt, self + 0x8);
    if (flags == 0) return;
    const u32 entries = word(rt, self + 0xC);
    ctx.gpr[2] = index << 2;
    if (entries == 0) return;
    const u32 active = word(rt, (index << 2) + flags);
    ctx.gpr[2] = index << 6;
    if (active == 0) return;
    const u32 entry = entries + (index << 6);
    ctx.gpr[2] = entry;
    const float step = float_at(rt, entry + 0x38);
    for (u32 axis = 0; axis < 3; ++axis) {
        const u32 value = entry + axis * 4;
        const float rate = float_at(rt, value + 0xC);
        const float current = float_at(rt, value);
        put_float(rt, value, current + psp_mul(step, rate));
    }
    const float rate = float_at(rt, entry + 0x2C);
    const float current = float_at(rt, entry + 0x20);
    put_float(rt, entry + 0x20, current + psp_mul(step, rate));
}

void func_08995CB8(Runtime &rt, AllegrexContext &ctx) {
    // Moves the value at +0x134 by the float argument, stopping at the bound (+0x144 going down, 0 going up).
    const u32 self = ctx.gpr[4];
    const float delta = ctx.fpr[12];
    u32 moved = 0;
    if (delta < 0.0f) {
        const float current = float_at(rt, self + 0x134);
        const float bound = float_at(rt, self + 0x144);
        if (bound < current) {
            const float next = delta + current;
            moved = 1;
            put_float(rt, self + 0x134, next);
            if (next < bound) put_float(rt, self + 0x134, bound);
        }
    } else {
        const float current = float_at(rt, self + 0x134);
        if (current < 0.0f) {
            const float next = delta + current;
            moved = 1;
            put_float(rt, self + 0x134, next);
            if (0.0f < next) put_float(rt, self + 0x134, 0.0f);
        }
    }
    ctx.gpr[2] = moved;
}
// func_08995CB8 with other constants:
void func_08995D30(Runtime &rt, AllegrexContext &ctx) {
    // Moves the value at +0x134 by the float argument, stopping at the bound (+0x144 going down, 0 going up).
    const u32 self = ctx.gpr[4];
    const float delta = ctx.fpr[12];
    u32 moved = 0;
    if (delta < 0.0f) {
        const float current = float_at(rt, self + 0x138);
        const float bound = float_at(rt, self + 0x148);
        if (bound < current) {
            const float next = delta + current;
            moved = 1;
            put_float(rt, self + 0x138, next);
            if (next < bound) put_float(rt, self + 0x138, bound);
        }
    } else {
        const float current = float_at(rt, self + 0x138);
        if (current < 0.0f) {
            const float next = delta + current;
            moved = 1;
            put_float(rt, self + 0x138, next);
            if (0.0f < next) put_float(rt, self + 0x138, 0.0f);
        }
    }
    ctx.gpr[2] = moved;
}

void func_089D6D14(Runtime &rt, AllegrexContext &ctx) {
    // Exponential ease-out from f13 by f14 at time f12.
    const float time = ctx.fpr[12];
    const float start = ctx.fpr[13];
    const float change = ctx.fpr[14];
    GuestFrame frame(ctx, 0x20);
    if (time == 1.0f) {
        ctx.fpr[0] = change + start;
    } else {
        const float power = call_guest(rt, ctx, 0x08B67720u, {}, {2.0f, psp_mul(time, -10.0f)}).f0;
        ctx.fpr[0] = psp_mul(1.0f - power, change) + start;
    }
}

void func_08A26DB0(Runtime &rt, AllegrexContext &ctx) {
    // Starts the object's worker: clears its state and creates it from a parameter block on the stack.
    const u32 self = ctx.gpr[4];
    const u32 argument = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20);
    put(rt, self + 0x30, argument);
    rt.memory().store8(self + 0x2C, 0);
    rt.memory().store8(self + 0x2D, 0);
    put(rt, self + 0x34, 0);
    put(rt, frame.at(0x4), 0x10000u);
    put(rt, frame.at(0xC), self);
    put(rt, frame.at(0x8), 0x08A270A4u);
    put(rt, frame.at(0x0), 0);
    const u32 first = call(rt, ctx, 0x08B2E314u, {1, 0});
    const u32 second = call(rt, ctx, 0x08B2E134u, {first});
    put(rt, self + 0x28, call(rt, ctx, 0x08B1B92Cu, {frame.at(0x8), frame.at(0), second, 0}));
}

void func_08A55AD0(Runtime &rt, AllegrexContext &ctx) {
    // Builds the formatted text of the field's value and assigns it to the output string.
    const u32 output = ctx.gpr[4];
    const u32 field = ctx.gpr[6];
    GuestFrame frame(ctx, 0x20);
    u32 value = word(rt, field + 0x1C);
    if (value == 0) {
        const u32 node = word(rt, field + 0x18);
        if (node == 0) call(rt, ctx, 0x08A5BB7Cu, {0x08CAF6F4u});
        value = word(rt, node + 0xC);
    }
    call(rt, ctx, 0x08A7334Cu, {frame.at(0), static_cast<u32>(static_cast<std::int16_t>(rt.memory().load16(value))), value});
    call(rt, ctx, 0x08A76ABCu, {output, frame.at(0)});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0)});
    ctx.gpr[2] = output;
}

void func_08A59D4C(Runtime &rt, AllegrexContext &ctx) {
    // Builds the formatted text of the field's value and assigns it to the output string.
    const u32 output = ctx.gpr[4];
    const u32 field = ctx.gpr[6];
    GuestFrame frame(ctx, 0x20);
    u32 value = word(rt, field + 0x1C);
    if (value == 0) {
        const u32 node = word(rt, field + 0x18);
        if (node == 0) call(rt, ctx, 0x08A5BB7Cu, {0x08CAFA24u});
        value = word(rt, node + 0xC);
    }
    call_guest(rt, ctx, 0x08A87EECu, {frame.at(0), ctx.gpr[5], value}, {float_at(rt, value)});
    call(rt, ctx, 0x08A76ABCu, {output, frame.at(0)});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0)});
    ctx.gpr[2] = output;
}

void func_08A5A214(Runtime &rt, AllegrexContext &ctx) {
    // Builds the formatted text of the field's value and assigns it to the output string.
    const u32 output = ctx.gpr[4];
    const u32 field = ctx.gpr[6];
    GuestFrame frame(ctx, 0x20);
    u32 value = word(rt, field + 0x1C);
    if (value == 0) {
        const u32 node = word(rt, field + 0x18);
        if (node == 0) call(rt, ctx, 0x08A5BB7Cu, {0x08CAFA9Cu});
        value = word(rt, node + 0xC);
    }
    call(rt, ctx, 0x08A960C0u, {frame.at(0), static_cast<u32>(static_cast<std::int8_t>(rt.memory().load8(value))), value});
    call(rt, ctx, 0x08A76ABCu, {output, frame.at(0)});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0)});
    ctx.gpr[2] = output;
}

void func_08AABD2C(Runtime &rt, AllegrexContext &ctx) {
    // Builds the formatted text of the field's value and assigns it to the output string.
    const u32 output = ctx.gpr[4];
    const u32 field = ctx.gpr[6];
    GuestFrame frame(ctx, 0x20);
    u32 value = word(rt, field + 0x1C);
    if (value == 0) {
        const u32 node = word(rt, field + 0x18);
        if (node == 0) call(rt, ctx, 0x08A5BB7Cu, {0x08CB31E0u});
        value = word(rt, node + 0xC);
    }
    call(rt, ctx, 0x08AB022Cu, {frame.at(0), rt.memory().load16(value), value});
    call(rt, ctx, 0x08A76ABCu, {output, frame.at(0)});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0)});
    ctx.gpr[2] = output;
}

void func_08AAC1F4(Runtime &rt, AllegrexContext &ctx) {
    // Builds the formatted text of the field's value and assigns it to the output string.
    const u32 output = ctx.gpr[4];
    const u32 field = ctx.gpr[6];
    GuestFrame frame(ctx, 0x20);
    u32 value = word(rt, field + 0x1C);
    if (value == 0) {
        const u32 node = word(rt, field + 0x18);
        if (node == 0) call(rt, ctx, 0x08A5BB7Cu, {0x08CB325Cu});
        value = word(rt, node + 0xC);
    }
    call(rt, ctx, 0x08AB19B0u, {frame.at(0), rt.memory().load8(value), value});
    call(rt, ctx, 0x08A76ABCu, {output, frame.at(0)});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0)});
    ctx.gpr[2] = output;
}

void func_08AB500C(Runtime &rt, AllegrexContext &ctx) {
    // Calls virtual +0xC on every element of the vector at +0x1C, then tail-calls its range routine.
    const u32 self = ctx.gpr[4];
    const u32 begin_field = self + 0x1C;
    const u32 end_field = self + 0x20;
    GuestFrame frame(ctx, 0x10);
    const u32 end = word(rt, self + 0x20);
    u32 element = word(rt, self + 0x1C);
    ctx.gpr[2] = end;
    ctx.gpr[3] = element;
    if (element != end) {
        do {
            const u32 object = word(rt, element);
            const u32 table = word(rt, object);
            call_indirect(rt, ctx, word(rt, table + 0xC), {object});
            element += 4;
            ctx.gpr[3] = element;
        } while (word(rt, end_field) != element);
    }
    const u32 last = word(rt, end_field);
    const u32 first = word(rt, begin_field);
    tail_call(ctx, 0x08C37A54u, {begin_field, first, last});
}

void func_08AC9158(Runtime &rt, AllegrexContext &ctx) {
    // Takes a block from the pool under its lock and records the owner in it.
    const u32 owner = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10);
    call(rt, ctx, 0x08B344E0u, {0x08CFFFA0u});
    const u32 found = call(rt, ctx, 0x08B2B7D8u, {0x08CFFFC8u, 0});
    u32 block = 0;
    if (found != 0) {
        block = found;
        call(rt, ctx, 0x08AC8BACu, {found});
    }
    call(rt, ctx, 0x08B3457Cu, {0x08CFFFA0u});
    u32 result = 0;
    if (block != 0) {
        put(rt, block, owner);
        result = block;
    }
    ctx.gpr[2] = result;
}

void func_08B17374(Runtime &rt, AllegrexContext &ctx) {
    // Restarts the buffer window; with nothing pending, flags the stream and signals it.
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10);
    const u32 begin = word(rt, self + 0x14);
    const u32 end = word(rt, self + 0x1C);
    put(rt, self + 0x19F4, end - begin);
    call(rt, ctx, 0x08B28C74u, {self + 0x19B0});
    call(rt, ctx, 0x08B28C44u, {self + 0x1984});
    const u32 base = word(rt, self + 0x19EC);
    const u32 size = word(rt, self + 0x19F0);
    put(rt, self + 0x14, base);
    ctx.gpr[2] = base + size;
    put(rt, self + 0x1C, base + size);
    put(rt, self + 0x18, base);
    if (size == 0) {
        const u32 stream = word(rt, self + 0x19E0);
        ctx.gpr[2] = 1;
        rt.memory().store8(stream + 0x15, 1);
        call(rt, ctx, 0x08B7B34Cu, {self + 0x1878, 1});
    }
}

void func_08B17450(Runtime &rt, AllegrexContext &ctx) {
    // Service loop: while the active flag is set, poll the stream and publish an error code.
    const u32 self = ctx.gpr[4];
    const u32 lock = self + 0x192C;
    GuestFrame frame(ctx, 0x10);
    for (;;) {
        call(rt, ctx, 0x08B28C44u, {lock});
        const u32 active = rt.memory().load8(self + 0x19DC);
        ctx.gpr[2] = active;
        if (active == 0) break;
        const u32 status = call(rt, ctx, 0x08B0C6B8u, {word(rt, self + 0x19E0), self + 0x19E4});
        if (static_cast<s32>(status) < 0) {
            const u32 handler = word(rt, self + 0x19FC);
            put(rt, self + 0x19F8, status);
            if (handler != 0) {
                const u32 stream = word(rt, self + 0x19E0);
                put(rt, word(rt, stream + 0x8) + 0xEC, handler);
            }
            call(rt, ctx, 0x08B28C74u, {self + 0x1958, handler});
        } else {
            call(rt, ctx, 0x08B28C74u, {self + 0x1958});
        }
    }
}

void func_08BAAA68(Runtime &rt, AllegrexContext &ctx) {
    // Address of a 0xAC-byte item of the current group's vector, or 0.
    const u32 self = ctx.gpr[4];
    const u32 group = word(rt, self + 0x108);
    const u32 index = ctx.gpr[5];
    const u32 record = self + (group << 4) + (group << 6) + 0x10;
    u32 item = 0;
    if (static_cast<s32>(group) >= 0 && record != 0 && static_cast<s32>(index) >= 0) {
        const u32 end = word(rt, record + 0x44);
        const u32 begin = word(rt, record + 0x40);
        const u32 count = static_cast<u32>(static_cast<s32>(end - begin) >> 2) * 0x2FA0BE83u;
        if (static_cast<s32>(index) < static_cast<s32>(count)) item = begin + index * 0xAC + 0xA4;
    }
    ctx.gpr[2] = item;
}

void func_08C3C350(Runtime &rt, AllegrexContext &ctx) {
    // Threads the pool's memory into a free list of aligned blocks.
    const u32 self = ctx.gpr[4];
    const u32 start = word(rt, self + 0x4);
    const u32 size = word(rt, self + 0xC);
    const u32 length = word(rt, self + 0x8);
    u32 block = (start + 0x7F) & ~0x7Fu;
    const u32 stride = (size + 0x7F) & ~0x7Fu;
    const u32 end = start + length;
    u32 next = stride + block;
    ctx.gpr[2] = end < next ? 1 : 0;
    put(rt, self + 0x14, 0);
    put(rt, self + 0x18, 0);
    u32 head = 0;
    if (!(end < next)) {
        u32 previous = 0;
        for (;;) {
            put(rt, block, previous);
            const u32 after = stride + next;
            const u32 count = word(rt, self + 0x18) + 1;
            previous = block;
            ctx.gpr[2] = count;
            put(rt, self + 0x18, count);
            if (end < after) break;
            block = next;
            next = after;
        }
        head = block;
    }
    put(rt, self + 0x10, head);
}

void func_08C3CDC0(Runtime &rt, AllegrexContext &ctx) {
    // Threads the pool's memory into a free list of aligned blocks.
    const u32 self = ctx.gpr[4];
    const u32 start = word(rt, self + 0x4);
    const u32 size = word(rt, self + 0xC);
    const u32 length = word(rt, self + 0x8);
    u32 block = (start + 0xF) & ~0xFu;
    const u32 stride = (size + 0xF) & ~0xFu;
    const u32 end = start + length;
    u32 next = stride + block;
    ctx.gpr[2] = end < next ? 1 : 0;
    put(rt, self + 0x14, 0);
    put(rt, self + 0x18, 0);
    u32 head = 0;
    if (!(end < next)) {
        u32 previous = 0;
        for (;;) {
            put(rt, block, previous);
            const u32 after = stride + next;
            const u32 count = word(rt, self + 0x18) + 1;
            previous = block;
            ctx.gpr[2] = count;
            put(rt, self + 0x18, count);
            if (end < after) break;
            block = next;
            next = after;
        }
        head = block;
    }
    put(rt, self + 0x10, head);
}

void func_08C3E1D4(Runtime &rt, AllegrexContext &ctx) {
    // Threads the pool's memory into a free list of aligned blocks.
    const u32 self = ctx.gpr[4];
    const u32 start = word(rt, self + 0x4);
    const u32 size = word(rt, self + 0xC);
    const u32 length = word(rt, self + 0x8);
    u32 block = (start + 0x3) & ~0x3u;
    const u32 stride = (size + 0x3) & ~0x3u;
    const u32 end = start + length;
    u32 next = stride + block;
    ctx.gpr[2] = end < next ? 1 : 0;
    put(rt, self + 0x14, 0);
    put(rt, self + 0x18, 0);
    u32 head = 0;
    if (!(end < next)) {
        u32 previous = 0;
        for (;;) {
            put(rt, block, previous);
            const u32 after = stride + next;
            const u32 count = word(rt, self + 0x18) + 1;
            previous = block;
            ctx.gpr[2] = count;
            put(rt, self + 0x18, count);
            if (end < after) break;
            block = next;
            next = after;
        }
        head = block;
    }
    put(rt, self + 0x10, head);
}

void func_08C4C964(Runtime &rt, AllegrexContext &ctx) {
    // Threads the pool's memory into a free list of aligned blocks.
    const u32 self = ctx.gpr[4];
    const u32 start = word(rt, self + 0x4);
    const u32 size = word(rt, self + 0xC);
    const u32 length = word(rt, self + 0x8);
    u32 block = (start + 0x1F) & ~0x1Fu;
    const u32 stride = (size + 0x1F) & ~0x1Fu;
    const u32 end = start + length;
    u32 next = stride + block;
    ctx.gpr[2] = end < next ? 1 : 0;
    put(rt, self + 0x14, 0);
    put(rt, self + 0x18, 0);
    u32 head = 0;
    if (!(end < next)) {
        u32 previous = 0;
        for (;;) {
            put(rt, block, previous);
            const u32 after = stride + next;
            const u32 count = word(rt, self + 0x18) + 1;
            previous = block;
            ctx.gpr[2] = count;
            put(rt, self + 0x18, count);
            if (end < after) break;
            block = next;
            next = after;
        }
        head = block;
    }
    put(rt, self + 0x10, head);
}

void func_08C4F694(Runtime &rt, AllegrexContext &ctx) {
    // True when the two vectors of word pairs are equal.
    const u32 left = ctx.gpr[4];
    const u32 right = ctx.gpr[5];
    const u32 left_end = word(rt, left + 0xC);
    const u32 right_end = word(rt, right + 0xC);
    u32 a = word(rt, left + 0x8);
    u32 b = word(rt, right + 0x8);
    const s32 count = static_cast<s32>(left_end - a) >> 3;
    u32 equal = 0;
    if (count == static_cast<s32>(right_end - b) >> 3) {
        equal = 1;
        for (s32 index = 0; index < count; ++index) {
            if (word(rt, a) != word(rt, b) || word(rt, a + 0x4) != word(rt, b + 0x4)) {
                equal = 0;
                break;
            }
            a += 8;
            b += 8;
        }
    }
    ctx.gpr[2] = equal;
}

void func_088B21B4(Runtime &rt, AllegrexContext &ctx) {
    // If the slot's bit is set, tail-calls on the slot's 0x400-byte record.
    const u32 self = ctx.gpr[4];
    const u32 index = ctx.gpr[5];
    const u32 argument = ctx.gpr[6];
    if (static_cast<s32>(index) < 0) return;
    const u32 table = self + 0x2DC;
    const s32 count = static_cast<s32>(word(rt, table + 0x4));
    ctx.gpr[2] = ~index;
    if (!(static_cast<s32>(index) < count)) return;
    const u32 bits = word(rt, self + 0x2F0);
    const u32 flags = word(rt, bits + ((index >> 5) << 2));
    const u32 mask = 1u << (index & 0x1F);
    ctx.gpr[2] = mask;
    if ((flags & mask) == 0) return;
    tail_call(ctx, 0x088B4568u, {word(rt, table) + (index << 10), argument, argument, index & 0x1F});
}
// func_088B21B4 with other constants:
void func_088B2814(Runtime &rt, AllegrexContext &ctx) {
    // If the slot's bit is set, tail-calls on the slot's 0x400-byte record.
    const u32 self = ctx.gpr[4];
    const u32 index = ctx.gpr[5];
    const u32 argument = ctx.gpr[6];
    if (static_cast<s32>(index) < 0) return;
    const u32 table = self + 0x2DC;
    const s32 count = static_cast<s32>(word(rt, table + 0x4));
    ctx.gpr[2] = ~index;
    if (!(static_cast<s32>(index) < count)) return;
    const u32 bits = word(rt, self + 0x2F0);
    const u32 flags = word(rt, bits + ((index >> 5) << 2));
    const u32 mask = 1u << (index & 0x1F);
    ctx.gpr[2] = mask;
    if ((flags & mask) == 0) return;
    tail_call(ctx, 0x088B4514u, {word(rt, table) + (index << 10), argument, argument, index & 0x1F});
}
void func_088B2B4C(Runtime &rt, AllegrexContext &ctx) {
    // If the slot's bit is set, tail-calls on the slot's 0x400-byte record.
    const u32 self = ctx.gpr[4];
    const u32 index = ctx.gpr[5];
    const u32 argument = ctx.gpr[6];
    if (static_cast<s32>(index) < 0) return;
    const u32 table = self + 0x2DC;
    const s32 count = static_cast<s32>(word(rt, table + 0x4));
    ctx.gpr[2] = ~index;
    if (!(static_cast<s32>(index) < count)) return;
    const u32 bits = word(rt, self + 0x2F0);
    const u32 flags = word(rt, bits + ((index >> 5) << 2));
    const u32 mask = 1u << (index & 0x1F);
    ctx.gpr[2] = mask;
    if ((flags & mask) == 0) return;
    tail_call(ctx, 0x088B4A70u, {word(rt, table) + (index << 10), argument, argument, index & 0x1F});
}

void func_08929574(Runtime &rt, AllegrexContext &ctx) {
    // Copies the object's scale to a vector: the uniform one when positive, else the three components.
    const u32 self = ctx.gpr[4];
    const u32 output = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10);
    const u32 found = call(rt, ctx, 0x089277B4u, {word(rt, self + 0x8), output});
    const float uniform = float_at(rt, found + 0xA4);
    if (0.0f < uniform) {
        put_float(rt, output, uniform);
        put_float(rt, output + 0x8, uniform);
        put_float(rt, output + 0x4, uniform);
    } else {
        u32 source = word(rt, self + 0x8);
        put(rt, output, word(rt, source + 0x2108));
        source = word(rt, self + 0x8);
        put(rt, output + 0x4, word(rt, source + 0x210C));
        source = word(rt, self + 0x8);
        ctx.gpr[2] = source;
        put(rt, output + 0x8, word(rt, source + 0x2110));
    }
}

void func_08A51EE0(Runtime &rt, AllegrexContext &ctx) {
    // Builds the formatted text of the field's value and assigns it to the output string.
    const u32 output = ctx.gpr[4];
    const u32 field = ctx.gpr[6];
    GuestFrame frame(ctx, 0x20);
    u32 value = word(rt, field + 0x1C);
    if (value == 0) {
        const u32 node = word(rt, field + 0x18);
        if (node == 0) call(rt, ctx, 0x08A5BB7Cu, {0x08CAF3DCu});
        value = word(rt, node + 0xC);
    }
    const u32 second = word(rt, value + 0x4);
    const u32 first = word(rt, value);
    call(rt, ctx, 0x08A5DEE8u, {frame.at(0), ctx.gpr[5], first, second});
    call(rt, ctx, 0x08A76ABCu, {output, frame.at(0)});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0)});
    ctx.gpr[2] = output;
}
// func_08A51EE0 with other constants:
void func_08A593B8(Runtime &rt, AllegrexContext &ctx) {
    // Builds the formatted text of the field's value and assigns it to the output string.
    const u32 output = ctx.gpr[4];
    const u32 field = ctx.gpr[6];
    GuestFrame frame(ctx, 0x20);
    u32 value = word(rt, field + 0x1C);
    if (value == 0) {
        const u32 node = word(rt, field + 0x18);
        if (node == 0) call(rt, ctx, 0x08A5BB7Cu, {0x08CAF934u});
        value = word(rt, node + 0xC);
    }
    const u32 second = word(rt, value + 0x4);
    const u32 first = word(rt, value);
    call(rt, ctx, 0x08A83160u, {frame.at(0), ctx.gpr[5], first, second});
    call(rt, ctx, 0x08A76ABCu, {output, frame.at(0)});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0)});
    ctx.gpr[2] = output;
}

void func_08A58DEC(Runtime &rt, AllegrexContext &ctx) {
    // Calls the formatter object's virtual +0x10 on the field's value, writing to the output.
    const u32 output = ctx.gpr[4];
    const u32 owner = ctx.gpr[5];
    const u32 field = ctx.gpr[6];
    GuestFrame frame(ctx, 0x10);
    u32 value = word(rt, field + 0x1C);
    if (value == 0) {
        const u32 node = word(rt, field + 0x18);
        if (node == 0) call(rt, ctx, 0x08A5BB7Cu, {0x08CAF864u});
        value = word(rt, node + 0xC);
    }
    const u32 formatter = word(rt, owner + 0x38);
    const u32 content = word(rt, value);
    const u32 table = word(rt, formatter);
    call_indirect(rt, ctx, word(rt, table + 0x10), {output, formatter, content});
    ctx.gpr[2] = output;
}

void func_08ABD268(Runtime &rt, AllegrexContext &ctx) {
    // Under the lock, copies the item into the next slot of the ring and commits it.
    const u32 self = ctx.gpr[4];
    const u32 item = ctx.gpr[5];
    const u32 lock = self + 0x3C;
    const u32 ring = self + 0x20;
    GuestFrame frame(ctx, 0x10);
    call(rt, ctx, 0x08B344E0u, {lock, item});
    const u32 base = word(rt, ring + 0x10);
    const u32 position = word(rt, ring + 0x4);
    const u32 stride = word(rt, ring + 0x14);
    call(rt, ctx, 0x08B79A88u, {base + position * stride, item, stride});
    call(rt, ctx, 0x08B24A8Cu, {ring, 1});
    call(rt, ctx, 0x08B3457Cu, {lock});
    ctx.gpr[2] = 1;
}

void func_08BAA17C(Runtime &rt, AllegrexContext &ctx) {
    // Destructor.
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20);
    const u32 holder = word(rt, self + 0xC);
    const u32 item = word(rt, self + 0x10);
    put(rt, self, 0x08CC1950u);
    put(rt, self + 0x8, 0x08CC198Cu);
    call(rt, ctx, 0x08B8E594u, {holder, item, frame.at(0)});
    const u32 owned = word(rt, self + 0xC);
    if (owned != 0) call(rt, ctx, 0x08B35254u, {owned});
    put(rt, self, 0x08CBF518u);
    put(rt, self + 0x8, 0x08CBF578u);
    ctx.gpr[2] = 0x08CBF518u;
}

// The entry of a secondary base: `this` moved to the whole object, then the function itself.
void func_08BAA174(Runtime &, AllegrexContext &ctx) {
    gt::tail_call(ctx, 0x08BAA17Cu, {ctx.gpr[4] - 8u});
}

void func_08BC3538(Runtime &rt, AllegrexContext &ctx) {
    // Allocates a holder object, fills it from the source and puts it in the slot; the previous one is released.
    const u32 slot = ctx.gpr[5];
    const u32 source = ctx.gpr[6];
    GuestFrame frame(ctx, 0x10);
    const u32 object = call(rt, ctx, 0x08B62344u, {0x10});
    put(rt, object, 0x08CC5190u);
    const u32 first = word(rt, source);
    const u32 second = word(rt, source + 0x4);
    put(rt, object + 0x8, first);
    put(rt, object + 0xC, second);
    const u32 previous = word(rt, slot);
    put(rt, slot, object);
    if (previous != 0) {
        const u32 table = word(rt, previous);
        ctx.gpr[2] = table;
        tail_call(ctx, word(rt, table + 0x4), {previous});
    }
}
// func_08BC3538 with other constants:
void func_08BC35D4(Runtime &rt, AllegrexContext &ctx) {
    // Allocates a holder object, fills it from the source and puts it in the slot; the previous one is released.
    const u32 slot = ctx.gpr[5];
    const u32 source = ctx.gpr[6];
    GuestFrame frame(ctx, 0x10);
    const u32 object = call(rt, ctx, 0x08B62344u, {0x10});
    put(rt, object, 0x08CC5148u);
    const u32 first = word(rt, source);
    const u32 second = word(rt, source + 0x4);
    put(rt, object + 0x8, first);
    put(rt, object + 0xC, second);
    const u32 previous = word(rt, slot);
    put(rt, slot, object);
    if (previous != 0) {
        const u32 table = word(rt, previous);
        ctx.gpr[2] = table;
        tail_call(ctx, word(rt, table + 0x4), {previous});
    }
}
void func_08C4D0D0(Runtime &rt, AllegrexContext &ctx) {
    // Allocates a holder object, fills it from the source and puts it in the slot; the previous one is released.
    const u32 slot = ctx.gpr[5];
    const u32 source = ctx.gpr[6];
    GuestFrame frame(ctx, 0x10);
    const u32 object = call(rt, ctx, 0x08B62344u, {0x10});
    put(rt, object, 0x08CD92C8u);
    const u32 first = word(rt, source);
    const u32 second = word(rt, source + 0x4);
    put(rt, object + 0x8, first);
    put(rt, object + 0xC, second);
    const u32 previous = word(rt, slot);
    put(rt, slot, object);
    if (previous != 0) {
        const u32 table = word(rt, previous);
        ctx.gpr[2] = table;
        tail_call(ctx, word(rt, table + 0x4), {previous});
    }
}

void func_0899D610(Runtime &rt, AllegrexContext &ctx) {
    // Assignment: the base part, then two flag bits and five floats.
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10);
    call(rt, ctx, 0x08A0D0CCu, {self, source});
    if (source == 0) return;
    const u32 first = word(rt, source + 0x13C);
    u32 flags = word(rt, self + 0x13C);
    flags = (flags & ~1u) | (first & 1u);
    put(rt, self + 0x13C, flags);
    const u32 second = (word(rt, source + 0x13C) >> 1) & 1u;
    ctx.gpr[2] = second;
    flags = (flags & ~2u) | (second << 1);
    put(rt, self + 0x13C, flags);
    const u32 f0 = word(rt, source + 0x138);
    const u32 f1 = word(rt, source + 0x120);
    const u32 f2 = word(rt, source + 0x124);
    const u32 f3 = word(rt, source + 0x128);
    const u32 f4 = word(rt, source + 0x134);
    put(rt, self + 0x138, f0);
    put(rt, self + 0x120, f1);
    put(rt, self + 0x124, f2);
    put(rt, self + 0x128, f3);
    put(rt, self + 0x134, f4);
}

void func_089DA190(Runtime &rt, AllegrexContext &ctx) {
    // Sets the float at +0x14 of the indexed item (counted from the end when flagged), then notifies.
    const u32 self = ctx.gpr[4];
    u32 index = ctx.gpr[5];
    const float value = ctx.fpr[12];
    GuestFrame frame(ctx, 0x20);
    const u32 table = word(rt, self);
    const u32 flag = rt.memory().load8(self + 0x8C);
    const u32 get_item = word(rt, table + 0x1D4);
    ctx.gpr[2] = flag;
    if (flag != 0) {
        const u32 count = call_indirect(rt, ctx, word(rt, table + 0x1C8), {self, index});
        index = count - index - 1;
    }
    const u32 item = call_indirect(rt, ctx, get_item, {self, index});
    put_float(rt, item + 0x14, value);
    const u32 current = word(rt, self);
    ctx.gpr[2] = current;
    tail_call(ctx, word(rt, current + 0x198), {self});
}

void func_089F633C(Runtime &rt, AllegrexContext &ctx) {
    // Assignment: the base part, then six floats and two bytes; clears the cache words.
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10);
    call(rt, ctx, 0x08A0F560u, {self, source});
    if (source == 0) return;
    const u32 second = rt.memory().load8(source + 0x99);
    const u32 f0 = word(rt, source + 0x80);
    const u32 f1 = word(rt, source + 0x84);
    const u32 f2 = word(rt, source + 0x88);
    const u32 f3 = word(rt, source + 0x8C);
    const u32 f4 = word(rt, source + 0x90);
    const u32 f5 = word(rt, source + 0x94);
    const u32 first = rt.memory().load8(source + 0x98);
    ctx.gpr[2] = second;
    rt.memory().store8(self + 0x99, second);
    put(rt, self + 0x80, f0);
    put(rt, self + 0x84, f1);
    put(rt, self + 0x88, f2);
    put(rt, self + 0x8C, f3);
    put(rt, self + 0x90, f4);
    put(rt, self + 0x94, f5);
    rt.memory().store8(self + 0x98, first);
    put(rt, self + 0x78, 0);
    put(rt, self + 0x7C, 0);
}

void func_08A2E0A8(Runtime &rt, AllegrexContext &ctx) {
    // With a positive count, forwards the first argument object's text to the global sink.
    const s32 count = static_cast<s32>(ctx.gpr[6]);
    const u32 argument = ctx.gpr[7];
    GuestFrame frame(ctx, 0x10);
    if (count <= 0) return;
    const u32 sink = call(rt, ctx, 0x08B0980Cu, {word(rt, 0x08CF6648u)});
    const u32 object = word(rt, argument);
    if (object == 0) call(rt, ctx, 0x08A5BB7Cu, {0x08CAC378u});
    const u32 table = word(rt, object);
    const u32 text = call_indirect(rt, ctx, word(rt, table + 0x30), {object});
    tail_call(ctx, 0x08B09040u, {sink, text});
}

void func_08A750A4(Runtime &rt, AllegrexContext &ctx) {
    // Calls the object's handler with an empty string built on the stack.
    const u32 self = ctx.gpr[4];
    const u32 holder = ctx.gpr[5];
    const u32 third = ctx.gpr[6];
    const u32 fourth = ctx.gpr[7];
    GuestFrame frame(ctx, 0x30);
    const u32 object = word(rt, holder);
    if (object == 0) call(rt, ctx, 0x08A5BB7Cu, {0x08CB0D10u});
    call(rt, ctx, 0x08A76AA0u, {frame.at(0)});
    call(rt, ctx, 0x08A62DC8u, {object, self + 0x14, frame.at(0), third, fourth});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0)});
}

void func_08B2A2B0(Runtime &rt, AllegrexContext &ctx) {
    // Swaps two bits of a bit array.
    const u32 base = ctx.gpr[4];
    const s32 first = static_cast<s32>(ctx.gpr[5]);
    const s32 second = static_cast<s32>(ctx.gpr[6]);
    const u32 first_mask = 1u << (first & 7);
    const u32 second_mask = 1u << (second & 7);
    const u32 first_byte = base + static_cast<u32>(first >> 3);
    const u32 second_byte = base + static_cast<u32>(second >> 3);
    ctx.gpr[2] = static_cast<u32>(second & 7);
    if (first == second) return;
    const u32 a = static_cast<u32>(static_cast<std::int8_t>(rt.memory().load8(first_byte)));
    const u32 b = static_cast<u32>(static_cast<std::int8_t>(rt.memory().load8(second_byte)));
    if ((first_mask & a) != 0) {
        rt.memory().store8(second_byte, (b | second_mask) & 0xFFu);
    } else {
        rt.memory().store8(second_byte, (b & ~second_mask) & 0xFFu);
    }
    u32 result;
    if ((second_mask & b) != 0) {
        result = first_mask | rt.memory().load8(first_byte);
    } else {
        result = ~first_mask & rt.memory().load8(first_byte);
    }
    ctx.gpr[2] = result;
    rt.memory().store8(first_byte, result & 0xFFu);
}

void func_08B3883C(Runtime &rt, AllegrexContext &ctx) {
    // Static constructor / destructor of the global holder, chosen by the first argument.
    const u32 initialize = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[2] = 1;
    if (initialize == 1) {
        ctx.gpr[2] = 0xFFFFu;
        if (priority == 0xFFFFu) {
            ctx.gpr[2] = 0x08CDA8E8u;
            put(rt, 0x08D694D4u, 0x08CDA8E8u);
            put(rt, 0x08D694D4u + 0x4, 0);
        }
        return;
    }
    if (initialize != 0) return;
    ctx.gpr[2] = 0xFFFFu;
    if (priority != 0xFFFFu) return;
    const u32 shared = word(rt, 0x08D694D4u + 0x4);
    ctx.gpr[2] = 0x08CDA8F8u;
    put(rt, 0x08D694D4u, 0x08CDA8F8u);
    if (shared == 0) return;
    const u32 references = word(rt, shared + 0x4) - 1;
    ctx.gpr[2] = references;
    put(rt, shared + 0x4, references);
    if (references != 0) return;
    const u32 table = word(rt, shared);
    ctx.gpr[2] = table;
    tail_call(ctx, word(rt, table + 0x4), {shared});
}

void func_08B82DD4(Runtime &rt, AllegrexContext &ctx) {
    // Stops one of the eight channels; returns an error code for a bad index.
    const u32 index = ctx.gpr[4];
    const u32 channel = (index << 6) + 0x08D73CD4u;
    if (!(index < 8)) {
        ctx.gpr[2] = 0x80440005u;
        return;
    }
    const u32 busy = word(rt, channel + 0x1C);
    const u32 shadow = (index << 6) + 0x08D73ED4u;
    if (busy != 0) {
        const u32 flags = word(rt, channel + 0x18);
        put(rt, shadow + 0x2C, 0);
        put(rt, shadow + 0x1C, 0);
        put(rt, channel + 0x18, flags | 0x120000u);
        put(rt, shadow + 0x20, 0);
        rt.memory().store16(shadow + 0x30, 0);
        rt.memory().store16(shadow + 0x32, 0);
        put(rt, shadow + 0x28, 0);
    } else {
        put(rt, channel + 0x2C, 0);
        put(rt, channel + 0x20, 0);
        rt.memory().store16(channel + 0x30, 0);
        rt.memory().store16(channel + 0x32, 0);
        put(rt, channel + 0x28, 0);
    }
    ctx.gpr[2] = 0;
}

void func_08C5060C(Runtime &rt, AllegrexContext &ctx) {
    // Destructor of a reference-counted holder.
    const u32 self = ctx.gpr[4];
    const u32 shared = word(rt, self + 0x4);
    ctx.gpr[2] = 0x08CDA8F8u;
    put(rt, self, 0x08CDA8F8u);
    if (shared == 0) return;
    const u32 references = word(rt, shared + 0x4) - 1;
    ctx.gpr[2] = references;
    put(rt, shared + 0x4, references);
    if (references != 0) return;
    const u32 table = word(rt, shared);
    ctx.gpr[2] = table;
    tail_call(ctx, word(rt, table + 0x4), {shared});
}

void func_08804628(Runtime &rt, AllegrexContext &ctx) {
    // Runs the exit sequence: final routines, then every registered callback.
    const u32 first = ctx.gpr[4];
    const u32 second = ctx.gpr[5];
    GuestFrame frame(ctx, 0x30);
    put(rt, frame.at(0x10), first);
    call(rt, ctx, 0x08B1C8D4u, {frame.at(0)});
    call(rt, ctx, 0x088056F8u, {frame.at(0x10), second});
    call(rt, ctx, 0x08805444u, {0x08C97744u});
    call(rt, ctx, 0x088056A4u);
    call(rt, ctx, 0x08B1C8FCu, {frame.at(0)});
    for (u32 entry = word(rt, 0x08D74F40u); entry != 0; entry = word(rt, entry)) {
        const u32 handler = word(rt, entry + 0x4);
        call_indirect(rt, ctx, word(rt, handler + 0x8), {});
    }
    ctx.gpr[2] = 0;
}

void func_088C4EB8(Runtime &rt, AllegrexContext &ctx) {
    // Copies the indexed 4-float entry out; returns whether the index was valid.
    const u32 self = ctx.gpr[4];
    const u32 index = ctx.gpr[5];
    const u32 output = ctx.gpr[6];
    GuestFrame frame(ctx, 0x10);
    const s32 count = static_cast<s32>(call(rt, ctx, 0x088FAF74u, {word(rt, self + 0x10), index, output}));
    u32 found = 0;
    if (static_cast<s32>(index) >= 0 && static_cast<s32>(index) < count) {
        const u32 entry = call(rt, ctx, 0x088FAF9Cu, {word(rt, self + 0x10), index});
        found = 1;
        put(rt, output, word(rt, entry));
        put(rt, output + 0x4, word(rt, entry + 0x4));
        put(rt, output + 0x8, word(rt, entry + 0x8));
        put(rt, output + 0xC, word(rt, entry + 0xC));
    }
    ctx.gpr[2] = found;
}

void func_089F0C90(Runtime &rt, AllegrexContext &ctx) {
    // If there is a listener, hands it the list's element count with an empty string.
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20);
    if (word(rt, self + 0x1C) != 0) {
        call(rt, ctx, 0x08A76AA0u, {frame.at(0)});
        const u32 listener = word(rt, self + 0x1C);
        if (listener == 0) call(rt, ctx, 0x08A5BB7Cu, {0x08CA800Cu});
        const u32 table = word(rt, listener);
        const u32 begin = word(rt, self + 0x20);
        const u32 end = word(rt, self + 0x24);
        const u32 count = static_cast<u32>(static_cast<s32>(end - begin) >> 2);
        call_indirect(rt, ctx, word(rt, table + 0xCC), {listener, frame.at(0), count, begin});
        call(rt, ctx, 0x08A5B9ECu, {frame.at(0)});
    }
    ctx.gpr[2] = 1;
}

void func_089F6270(Runtime &rt, AllegrexContext &ctx) {
    // When flag 0x200 is set, refreshes the object through its virtuals.
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10);
    const u32 flag = word(rt, self + 0x60) & 0x200;
    ctx.gpr[2] = flag;
    if (flag == 0) return;
    const u32 value = call(rt, ctx, 0x08A0F8C8u, {self});
    call(rt, ctx, 0x089F6218u, {self, value});
    u32 table = word(rt, self);
    call_indirect(rt, ctx, word(rt, table + 0x1A8), {self, 0});
    table = word(rt, self);
    call_indirect(rt, ctx, word(rt, table + 0x1A0), {self});
    table = word(rt, self);
    ctx.gpr[3] = table;
    tail_call(ctx, word(rt, table + 0x1A8), {self, 1});
}

void func_08A1E430(Runtime &rt, AllegrexContext &ctx) {
    // Checks that the current object exists, then forwards the arguments with command 9.
    const u32 first = ctx.gpr[4];
    const u32 second = ctx.gpr[5];
    const u32 third = ctx.gpr[6];
    const u32 fourth = ctx.gpr[7];
    GuestFrame frame(ctx, 0x30);
    call(rt, ctx, 0x08A1D50Cu, {frame.at(0), second, third, fourth});
    if (word(rt, frame.at(0)) == 0) call(rt, ctx, 0x08A5BB7Cu, {0x08CAA370u});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0)});
    call(rt, ctx, 0x08A1E0BCu, {9, first, second, third, fourth});
}

void func_08AE2820(Runtime &rt, AllegrexContext &ctx) {
    // Allocates a voice and starts it with the object's parameters; returns whether it started.
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x50);
    put(rt, self + 0x98, 0xFFFFFFFFu);
    const u32 voice = call(rt, ctx, 0x08AE69F4u, {0, self});
    u32 started = 0;
    if (static_cast<s32>(voice) >= 0) {
        const u32 pan = static_cast<u32>(static_cast<std::int16_t>(rt.memory().load16(self + 0x12)));
        const u32 second = word(rt, self + 0x14);
        const u32 third = word(rt, self + 0x18);
        put(rt, frame.at(0x14), 0x1000);
        put(rt, frame.at(0x0), 0);
        put(rt, frame.at(0x4), 0);
        put(rt, frame.at(0x8), pan);
        put(rt, frame.at(0xC), second);
        put(rt, frame.at(0x10), third);
        ctx.gpr[2] = 0x1000;
        call(rt, ctx, 0x08AE85E8u, {voice, frame.at(0), second, third});
        started = 1;
        put(rt, self + 0x98, voice);
    }
    ctx.gpr[2] = started;
}

void func_08B181E0(Runtime &rt, AllegrexContext &ctx) {
    // Restarts the stream owner and, unless it reports state 2, shows it.
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20);
    put(rt, frame.at(0x4), self);
    put(rt, self + 0x1874, 0);
    call(rt, ctx, 0x08B24D6Cu, {self});
    const u32 object = word(rt, frame.at(0x4));
    const u32 table = word(rt, object);
    put(rt, frame.at(0x0), object);
    call_indirect(rt, ctx, word(rt, table + 0x18), {object});
    const u32 state = call(rt, ctx, 0x08B7B2E4u, {word(rt, frame.at(0x4)) + 0x1878});
    if (state == 0) call(rt, ctx, 0x08B25968u, {word(rt, frame.at(0x0))});
    const u32 target = word(rt, frame.at(0x4));
    ctx.gpr[2] = target;
    if (state != 2) {
        const u32 current = word(rt, target);
        call_indirect(rt, ctx, word(rt, current + 0x1C), {target, 1});
    }
}

void func_08B41560(Runtime &rt, AllegrexContext &ctx) {
    // Finds the used slot with this key and returns the value behind its object.
    const u32 table = ctx.gpr[4] + 0x454;
    const u32 key = ctx.gpr[5];
    const u32 count = word(rt, table + 0x480);
    u32 result = 0;
    for (u32 index = 0; index != count; ++index) {
        if (rt.memory().load8(table + index + 0x400) == 0) continue;
        if (word(rt, table + (index << 2) + 0x200) != key) continue;
        if (static_cast<s32>(index) >= 0) {
            const u32 object = word(rt, (index << 2) + table);
            if (object != 0) {
                const u32 inner = word(rt, object);
                if (inner != 0) result = word(rt, inner + 0x4);
            }
        }
        break;
    }
    ctx.gpr[2] = result;
}

void func_08B597B4(Runtime &rt, AllegrexContext &ctx) {
    // Appends the pointer of every pending enabled event (bit 4 only in states 4..7) to the output list.
    const u32 self = ctx.gpr[4];
    const u32 pending = word(rt, self + 0x27C);
    const u32 enabled = word(rt, self + 0x278);
    u32 events = pending & enabled;
    if ((events & 0x10) != 0) {
        const u32 state = rt.memory().load8(self + 0x254);
        if (!(((state - 4) & 0xFF) < 4)) events &= ~0x10u;
    }
    ctx.gpr[2] = ~events;
    if (events == 0) return;
    u32 output = word(rt, self + 0x5C);
    put(rt, self + 0x27C, pending & ~events);
    u32 remaining = 0;
    for (u32 bit = 0; bit < 32; ++bit) remaining |= ((events >> bit) & 1u) << (31 - bit);
    u32 entry = self + 0x248;
    do {
        const u32 skip = static_cast<u32>(std::countl_zero(remaining));
        const u32 slot = entry + (skip << 2);
        const u32 value = word(rt, slot);
        const u32 shifted = remaining << (skip & 31);
        ctx.gpr[2] = shifted;
        remaining = shifted << 1;
        put(rt, output, value);
        entry = slot + 0x4;
        output += 4;
    } while (remaining != 0);
    put(rt, self + 0x5C, output);
}

void func_08B9F094(Runtime &rt, AllegrexContext &ctx) {
    // Allocates a holder object, fills it from the source and puts it in the slot; the previous one is released.
    const u32 slot = ctx.gpr[5];
    const u32 source = ctx.gpr[6];
    GuestFrame frame(ctx, 0x10);
    const u32 object = call(rt, ctx, 0x08B62344u, {0x10});
    put(rt, object, 0x08CC0D38u);
    const u32 third = word(rt, source + 0x8);
    const u32 first = word(rt, source);
    const u32 second = word(rt, source + 0x4);
    put(rt, object + 0xC, third);
    put(rt, object + 0x4, first);
    put(rt, object + 0x8, second);
    const u32 previous = word(rt, slot);
    put(rt, slot, object);
    if (previous != 0) {
        const u32 table = word(rt, previous);
        ctx.gpr[2] = table;
        tail_call(ctx, word(rt, table + 0x4), {previous});
    }
}

void func_08BAA1F8(Runtime &rt, AllegrexContext &ctx) {
    // Deleting destructor.
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20);
    const u32 holder = word(rt, self + 0xC);
    const u32 item = word(rt, self + 0x10);
    put(rt, self, 0x08CC1950u);
    put(rt, self + 0x8, 0x08CC198Cu);
    call(rt, ctx, 0x08B8E594u, {holder, item, frame.at(0)});
    const u32 owned = word(rt, self + 0xC);
    if (owned != 0) call(rt, ctx, 0x08B35254u, {owned});
    put(rt, self + 0x8, 0x08CBF578u);
    put(rt, self, 0x08CBF518u);
    call(rt, ctx, 0x08B64654u, {self});
}

// The entry of a secondary base: `this` moved to the whole object, then the function itself.
void func_08BAA1F0(Runtime &, AllegrexContext &ctx) {
    gt::tail_call(ctx, 0x08BAA1F8u, {ctx.gpr[4] - 8u});
}

void func_08C1FFDC(Runtime &rt, AllegrexContext &ctx) {
    // Passes the converted value to the target object's virtual +0xE8, then tail-calls on the two.
    const u32 handle = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20);
    const u32 holder = call(rt, ctx, 0x08A6158Cu, {handle, handle});
    const u32 value = call(rt, ctx, 0x08A6158Cu, {handle});
    const u32 object = word(rt, holder);
    if (object == 0) call(rt, ctx, 0x08A5BB7Cu, {0x08CB0284u});
    const u32 table = word(rt, object);
    call_indirect(rt, ctx, word(rt, table + 0xE8), {object, value});
    tail_call(ctx, 0x08A61584u, {handle, holder});
}

void func_08989264(Runtime &rt, AllegrexContext &ctx) {
    // Assignment: the base part, a sub-object, the owned object's contents and two fields.
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10);
    call(rt, ctx, 0x0896E9F4u, {self, source});
    if (source == 0) return;
    call(rt, ctx, 0x0898449Cu, {self + 0xF0, source + 0xF0});
    const u32 owned = word(rt, self + 0x1E0);
    if (owned == 0) call(rt, ctx, 0x08A5BB7Cu, {0x08CA39B4u});
    const u32 table = word(rt, owned);
    const u32 other = word(rt, source + 0x1E0);
    call_indirect(rt, ctx, word(rt, table + 0x18), {owned, other});
    const u32 flag = rt.memory().load8(source + 0x1E9);
    const u32 value = word(rt, source + 0x1E4);
    ctx.gpr[2] = value;
    rt.memory().store8(self + 0x1E9, flag);
    put(rt, self + 0x1E4, value);
}

void func_08A55398(Runtime &rt, AllegrexContext &ctx) {
    // With exactly one argument, stores its virtual +0x3C value in the current object.
    const u32 count = ctx.gpr[6];
    const u32 argument = ctx.gpr[7];
    GuestFrame frame(ctx, 0x20);
    ctx.gpr[2] = 1;
    if (count != 1) return;
    call(rt, ctx, 0x08A552F8u, {frame.at(0)});
    const u32 current = word(rt, frame.at(0));
    if (current == 0) call(rt, ctx, 0x08A5BB7Cu, {0x08CAF654u});
    const u32 object = word(rt, argument);
    if (object == 0) call(rt, ctx, 0x08A5BB7Cu, {0x08CAF60Cu});
    const u32 table = word(rt, object);
    put(rt, current + 0x38, call_indirect(rt, ctx, word(rt, table + 0x3C), {object}));
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0)});
}

void func_08AC8AF4(Runtime &rt, AllegrexContext &ctx) {
    // Records the request, picks the handler by its command, and tail-calls the dispatcher.
    const u32 request = ctx.gpr[5];
    const u32 command = request & 0x3FF;
    const u32 mode = (request >> 10) & 0x3F;
    u32 flag = 1;
    put(rt, 0x08CFFF94u, request);
    ctx.gpr[2] = 2;
    if (command == 1) {
        ctx.gpr[2] = 0x08AC8898u;
        put(rt, 0x08CDFA84u, 0x08AC8898u);
        flag = 0;
    } else if (command == 2) {
        ctx.gpr[2] = 0x08AD0000u;
        if (mode == 0) {
            ctx.gpr[2] = 0x08AC88A0u;
            put(rt, 0x08CDFA84u, 0x08AC88A0u);
        } else if (mode == 1) {
            ctx.gpr[2] = 0x08AC88F4u;
            put(rt, 0x08CDFA84u, 0x08AC88F4u);
        }
    }
    tail_call(ctx, 0x08AD97D8u, {flag, mode});
}

} // namespace shape_batch_13
} // namespace gt::game

#define SHAPE13(address, name, kind) GT_DECOMP(address, gt::game::shape_batch_13::name, gt::ReturnKind::kind)

SHAPE13(0x08BC3704u, func_08BC3704, Word);
SHAPE13(0x08BC3798u, func_08BC3798, Word);
SHAPE13(0x08C2DEF4u, func_08C2DEF4, Void);
SHAPE13(0x08C4F0A8u, func_08C4F0A8, Word);
SHAPE13(0x088AF350u, func_088AF350, Void);
SHAPE13(0x08995CB8u, func_08995CB8, Word);
SHAPE13(0x08995D30u, func_08995D30, Word);
SHAPE13(0x089D6D14u, func_089D6D14, Float);
SHAPE13(0x08A26DB0u, func_08A26DB0, Word);
SHAPE13(0x08A55AD0u, func_08A55AD0, Word);
SHAPE13(0x08A59D4Cu, func_08A59D4C, Word);
SHAPE13(0x08A5A214u, func_08A5A214, Word);
SHAPE13(0x08AABD2Cu, func_08AABD2C, Word);
SHAPE13(0x08AAC1F4u, func_08AAC1F4, Word);
SHAPE13(0x08AB500Cu, func_08AB500C, Word);
SHAPE13(0x08AC9158u, func_08AC9158, Word);
SHAPE13(0x08B17374u, func_08B17374, Void);
SHAPE13(0x08B17450u, func_08B17450, Void);
SHAPE13(0x08BAAA68u, func_08BAAA68, Word);
SHAPE13(0x08C3C350u, func_08C3C350, Void);
SHAPE13(0x08C3CDC0u, func_08C3CDC0, Void);
SHAPE13(0x08C3E1D4u, func_08C3E1D4, Void);
SHAPE13(0x08C4C964u, func_08C4C964, Void);
SHAPE13(0x08C4F694u, func_08C4F694, Word);
SHAPE13(0x088B21B4u, func_088B21B4, Word);
SHAPE13(0x088B2814u, func_088B2814, Word);
SHAPE13(0x088B2B4Cu, func_088B2B4C, Word);
SHAPE13(0x08929574u, func_08929574, Void);
SHAPE13(0x08A51EE0u, func_08A51EE0, Word);
SHAPE13(0x08A593B8u, func_08A593B8, Word);
SHAPE13(0x08A58DECu, func_08A58DEC, Word);
SHAPE13(0x08ABD268u, func_08ABD268, Word);
SHAPE13(0x08BAA17Cu, func_08BAA17C, Word);
SHAPE13(0x08BAA174u, func_08BAA174, Word);
SHAPE13(0x08BC3538u, func_08BC3538, Word);
SHAPE13(0x08BC35D4u, func_08BC35D4, Word);
SHAPE13(0x08C4D0D0u, func_08C4D0D0, Word);
SHAPE13(0x0899D610u, func_0899D610, Void);
SHAPE13(0x089DA190u, func_089DA190, Word);
SHAPE13(0x089F633Cu, func_089F633C, Void);
SHAPE13(0x08A2E0A8u, func_08A2E0A8, Word);
SHAPE13(0x08A750A4u, func_08A750A4, Void);
SHAPE13(0x08B2A2B0u, func_08B2A2B0, Void);
SHAPE13(0x08B3883Cu, func_08B3883C, Word);
SHAPE13(0x08B82DD4u, func_08B82DD4, Word);
SHAPE13(0x08C5060Cu, func_08C5060C, Word);
SHAPE13(0x08804628u, func_08804628, Word);
SHAPE13(0x088C4EB8u, func_088C4EB8, Word);
SHAPE13(0x089F0C90u, func_089F0C90, Word);
SHAPE13(0x089F6270u, func_089F6270, Word);
SHAPE13(0x08A1E430u, func_08A1E430, Word);
SHAPE13(0x08AE2820u, func_08AE2820, Word);
SHAPE13(0x08B181E0u, func_08B181E0, Void);
SHAPE13(0x08B41560u, func_08B41560, Word);
SHAPE13(0x08B597B4u, func_08B597B4, Void);
SHAPE13(0x08B9F094u, func_08B9F094, Word);
SHAPE13(0x08BAA1F8u, func_08BAA1F8, Void);
SHAPE13(0x08BAA1F0u, func_08BAA1F0, Void);
SHAPE13(0x08C1FFDCu, func_08C1FFDC, Word);
SHAPE13(0x08989264u, func_08989264, Void);
SHAPE13(0x08A55398u, func_08A55398, Void);
SHAPE13(0x08AC8AF4u, func_08AC8AF4, Word);
