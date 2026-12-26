// Functions whose saved registers a callee lets out: it stores them in its frame, and that stack is read later as if it had been
// filled in. What the caller held in s0..s7 (or, in 0x08AF54BC, what it saved in its own frame) is then part of the result, so
// these five keep the form that works on the registers. Seen in the scenes (0x0899CB44: in the played routes): with real parameters
// each of them left other bytes.
#include "gt/game/structured.hpp"

#include <algorithm>
#include <cmath>

namespace gt::game {
namespace held_registers {

using namespace gt::game::structured;

namespace {

// Holds the callee-saved registers the original keeps across its calls: callees spill them, and later stale stack reads carry those
// values into memory. The caller's values come back at the end of the scope.
struct HeldRegisters {
    AllegrexContext &context;
    u32 saved[8];
    u32 frame_pointer;
    explicit HeldRegisters(AllegrexContext &ctx) : context(ctx), saved{}, frame_pointer(ctx.gpr[30]) {
        for (unsigned i = 0u; i < 8u; ++i) saved[i] = ctx.gpr[16u + i];
    }
    ~HeldRegisters() {
        for (unsigned i = 0u; i < 8u; ++i) context.gpr[16u + i] = saved[i];
        context.gpr[30] = frame_pointer;
    }
    void s(unsigned n, u32 value) { context.gpr[16u + n] = value; }
    void fp(u32 value) { context.gpr[30] = value; }
};

// a + b where the NaN of `a` wins over the NaN of `b`, whatever order the host compiler adds them in.
float add_in_order(float a, float b) { return std::isnan(a) ? a : a + b; }

} // namespace

// Constructor (a0 = the object): base constructor 0x08A2A154, vtable 0x08CBBBC0, a 16-byte member at +0x18, the one-time static
// record 0x08D75168 (guard 0x08D75160, vtable 0x08CBE908) at +0x1C, and the handle from 0x08860050 at +0x14.
void func_0882D838(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 kGuard = 0x08D75160u;
    constexpr u32 kRecord = 0x08D75168u;
    constexpr u32 kEmptyName = 0x08CF6ED8u;
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    HeldRegisters held(ctx);
    held.s(2u, self);
    held.s(1u, 0x08CF0000u);
    call(rt, ctx, 0x08A2A154u, {self});
    put(rt, self, 0x08CBBBC0u);
    const u32 member = call(rt, ctx, 0x08B62344u, {0x10u});
    held.s(0u, member);
    call(rt, ctx, 0x08865D1Cu, {member});
    call(rt, ctx, 0x08A21F8Cu, {member + 8u, kEmptyName});
    call(rt, ctx, 0x08835AA8u, {member + 0xCu, kEmptyName});
    put(rt, self + 0x18u, member);
    held.s(1u, kGuard);
    held.s(3u, kRecord);
    held.s(0u, self + 0x18u);
    if (u8_at(rt, kGuard) == 0u && call(rt, ctx, 0x08B6441Cu, {kGuard}) != 0u) {
        put(rt, kRecord, 0x08CBE908u);
        call(rt, ctx, 0x08B64494u, {kGuard});
    }
    const u32 owner = word(rt, self + 0x18u);
    put(rt, self + 0x1Cu, kRecord);
    put(rt, self + 0x14u, call(rt, ctx, 0x08860050u, {owner}));
}

// Lazily builds the holder's 0x1CB0-byte data block (kept at owner+0x4C8) unless the owner's byte +0x4CC is set. Argument: the holder.
// Returns that flag byte in v0 when already built, otherwise the last call's v0.
void func_088A61A4(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 owner = word(rt, holder);
    const u32 flag = u8_at(rt, owner + 0x4CCu);
    if (flag != 0u) {
        give(ctx, flag);
        return;
    }
    HeldRegisters held(ctx);
    held.s(1u, owner);
    held.s(3u, holder);
    const u32 created = call(rt, ctx, 0x08B62344u, {0x1CB0u});
    held.s(0u, created);
    call(rt, ctx, guest::memset, {created, 0u, 0x1CB0u});
    put(rt, owner + 0x4C8u, created);
    const u32 base = word(rt, holder);
    const s32 selected = s8_at(rt, base + 8u);
    const u32 block = word(rt, base + 0x4C8u);  // read again: the clear may have reached the holder
    held.s(0u, block);
    give_pair(ctx, static_cast<u32>(selected) * 128u, base);
    call(rt, ctx, 0x0892E51Cu, {base + static_cast<u32>(selected) * 384u + 0x38u, block});
    const u32 middle = block + 0x690u;
    held.s(2u, middle);
    call(rt, ctx, 0x08944100u, {middle, block, word(rt, holder) + 0xCu, 0xFFFFFFFFu});
    const u32 last = block + 0x1B30u;
    held.s(1u, last);
    call(rt, ctx, 0x08951304u, {block, block + 0x1C30u, last, word(rt, holder) + 0xCu});
    put_float(rt, block + 0x1CACu, call_float(rt, ctx, 0x08948D04u, {middle, last}));
}

// Behind a virtual guard (slot 0x10C) and a non-null object at self+0x24: builds a scratch word vector holding self+0x1C followed by the
// elements of the container at self+0x28, hands it to slot 0xCC of the object at self+0x24, then frees it. Always returns 1. What that
// slot stores of its caller's registers reaches an object in the heap.
void func_0899CB44(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 kNullContainer = 0x08CA483Cu;
    constexpr u32 kNullObject = 0x08CA47D4u;
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x50u);
    HeldRegisters held(ctx);
    held.s(5u, self);
    if (call_virtual(rt, ctx, self, 0x10Cu, {self}) == 0u || word(rt, self + 0x24u) == 0u) {
        give(ctx, 1u);
        return;
    }
    const u32 source = self + 0x28u;
    const u32 container = word(rt, source);
    held.s(7u, source);
    held.s(0u, container);
    if (container == 0u) call(rt, ctx, 0x08A5BB7Cu, {kNullContainer});
    const s32 elements = signed_of(word(rt, container + 0x18u) - word(rt, container + 0x14u)) >> 2;
    const u32 count = static_cast<u32>(elements) + 1u;
    const u32 bytes = count << 2;
    held.s(1u, frame.at(4u));
    held.s(2u, bytes);
    held.s(3u, count);
    held.s(4u, static_cast<u32>(elements));
    held.s(6u, frame.at(0xCu));
    put(rt, frame.at(0x14u), 0u);
    put(rt, frame.at(0x18u), 0u);
    put(rt, frame.at(0x1Cu), 0u);
    const u32 block = call(rt, ctx, 0x08A5BC20u, {bytes, 4u});
    held.s(0u, block);
    put(rt, frame.at(0x1Cu), block + bytes);
    put(rt, frame.at(0x14u), block);
    put(rt, frame.at(0x18u), block);
    call(rt, ctx, 0x08A76AA0u, {frame.at(4u)});
    call(rt, ctx, 0x08B85AF4u, {block, count, frame.at(4u), frame.at(1u)});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(4u)});

    const u32 begin = word(rt, frame.at(0x14u));
    held.s(0u, begin);
    held.s(2u, begin + bytes);
    put(rt, frame.at(0x18u), begin + bytes);
    put(rt, frame.at(8u), word(rt, self + 0x1Cu));
    call(rt, ctx, 0x08A76AACu, {frame.at(0xCu), frame.at(8u)});
    if (begin != frame.at(0xCu)) call(rt, ctx, 0x08A5BAD8u, {begin, word(rt, frame.at(0xCu))});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0xCu)});

    for (u32 index = 0u; index < static_cast<u32>(elements); ++index) {
        const u32 to = word(rt, frame.at(0x14u)) + (index + 1u) * 4u;
        const u32 from = word(rt, word(rt, source) + 0x14u) + index * 4u;
        held.s(1u, index + 1u);
        held.s(0u, (index + 2u) * 4u);
        if (to != from) call(rt, ctx, 0x08A5BAD8u, {to, word(rt, from)});
    }

    const u32 holder = frame.at(0x10u);
    held.s(1u, holder);
    call(rt, ctx, 0x08A76AA0u, {holder});
    const u32 object = word(rt, self + 0x24u);
    held.s(0u, object);
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {kNullObject});
    const u32 table = word(rt, object);
    const u32 first = word(rt, frame.at(0x14u));
    const u32 size = static_cast<u32>(signed_of(word(rt, frame.at(0x18u)) - first) >> 2);
    give_pair(ctx, table, first);
    call(rt, ctx, word(rt, table + 0xCCu), {object, holder, size, first});
    call(rt, ctx, 0x08A5B9ECu, {holder});
    call(rt, ctx, 0x08B856B0u, {word(rt, frame.at(0x14u)), word(rt, frame.at(0x18u)), frame.at(0u)});

    const u32 storage = word(rt, frame.at(0x14u));
    const u32 storage_bytes = static_cast<u32>(signed_of(word(rt, frame.at(0x1Cu)) - storage) >> 2) << 2;
    if (storage != 0u) call(rt, ctx, 0x08A5BC54u, {storage, storage_bytes, 4u});
    give(ctx, 1u);
}

// Lays out object `object` for `self`: six helpers fill position, size, margins and flags into the frame; the child at self[0]
// and the edges at self+8..+0x14 adjust them, and 0x08A1845C gets the resulting x, y, width and height.
void func_08A18494(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 object = argument(ctx, 1);
    VisibleRegisters registers(ctx);
    GuestFrame frame(ctx, 0x50u);
    registers.set(0, self);
    registers.set(1, object);
    const u32 x_slot = frame.at(4u), y_slot = frame.at(8u), width_slot = frame.at(0xCu), height_slot = frame.at(0x10u);
    call(rt, ctx, 0x08A1804Cu, {self, object, x_slot, y_slot});
    call(rt, ctx, 0x08A17CACu, {self, object, width_slot, height_slot});
    call(rt, ctx, 0x08A17CD8u, {self, object, frame.at(0x14u), frame.at(0x18u), frame.at(0x1Cu), frame.at(0x20u)});
    call(rt, ctx, 0x08A17D24u, {self, object, frame.at(0x24u), frame.at(0x28u)});
    call(rt, ctx, 0x08A17D50u, {self, object, frame.at(0u), frame.at(1u)});
    call(rt, ctx, 0x08A17E90u, {self, object, frame.at(2u), frame.at(3u)});

    const float margin_width = static_cast<float>(signed_of(word(rt, frame.at(0x14u)) + word(rt, frame.at(0x18u))));
    const float margin_height = static_cast<float>(signed_of(word(rt, frame.at(0x1Cu)) + word(rt, frame.at(0x20u))));
    const u32 child = word(rt, self);
    const bool fixed_width = u8_at(rt, child + 4u) != 0u;
    const float total_height = margin_height + float_at(rt, height_slot);
    float total_width = margin_width + float_at(rt, width_slot);
    if (fixed_width) {
        total_width = float_at(rt, child + 0x10u);
        put_float(rt, width_slot, total_width - margin_width);
    }
    if (u8_at(rt, frame.at(0u)) != 0u) total_width = add_in_order(float_at(rt, self + 4u), total_width);

    const u32 kind = call(rt, ctx, 0x08A17B38u, {self, object});
    const float left = static_cast<float>(s32_at(rt, frame.at(0x14u)));
    if (kind == 2u) {
        const float far_edge = float_at(rt, self + 0xCu);
        const u32 layout = word(rt, self);
        put_float(rt, x_slot, (far_edge - total_width) + left);
        put_float(rt, self + 0xCu, far_edge - (total_width + static_cast<float>(s32_at(rt, layout + 8u))));
    } else {
        const float near_edge = float_at(rt, self + 8u);
        const u32 layout = word(rt, self);
        put_float(rt, x_slot, near_edge + left);
        put_float(rt, self + 8u, add_in_order(total_width + static_cast<float>(s32_at(rt, layout + 8u)), near_edge));
    }

    if (u8_at(rt, frame.at(0u)) != 0u) {
        if (u8_at(rt, frame.at(2u)) != 0u) {
            put_float(rt, width_slot, add_in_order(float_at(rt, self + 4u), float_at(rt, width_slot)));
        } else {
            const float scale = float_at(rt, self + 4u);
            put_float(rt, x_slot, add_in_order(psp_mul(scale, float_at(rt, frame.at(0x24u))), float_at(rt, x_slot)));
        }
    }

    if (u8_at(rt, frame.at(1u)) != 0u) {
        const float top = float_at(rt, self + 0x10u);
        const float spare = (float_at(rt, self + 0x14u) - top) - total_height;
        const bool stretch = u8_at(rt, frame.at(3u)) != 0u;
        const float margin_top = static_cast<float>(s32_at(rt, frame.at(0x1Cu)));
        if (stretch) {
            put_float(rt, height_slot, add_in_order(float_at(rt, height_slot), spare));
            put_float(rt, y_slot, top + margin_top);
        } else {
            put_float(rt, y_slot, add_in_order(top + margin_top, psp_mul(spare, float_at(rt, frame.at(0x28u)))));
        }
    } else {
        const float bottom = float_at(rt, self + 0x14u);
        const float top = float_at(rt, self + 0x10u);
        if (0.0f < (bottom - top) - total_height) {
            const float lowest = top + static_cast<float>(s32_at(rt, frame.at(0x1Cu)));
            if (float_at(rt, y_slot) < lowest) {
                put_float(rt, y_slot, lowest);
            } else {
                const float highest =
                    (bottom - static_cast<float>(s32_at(rt, frame.at(0x20u)))) - float_at(rt, height_slot);
                if (highest < float_at(rt, y_slot)) put_float(rt, y_slot, highest);
            }
        } else {
            put_float(rt, y_slot, top + static_cast<float>(s32_at(rt, frame.at(0x1Cu))));
        }
    }
    call_full(rt, ctx, 0x08A1845Cu, {self, object},
              {float_at(rt, x_slot), float_at(rt, y_slot), float_at(rt, width_slot), float_at(rt, height_slot)});
}

// Copies the `count` 28-byte records at `src` into the 24-byte entry `id` of `dst` and sets bit `id` in a 256-bit mask;
// then copies the 6 floats at +0x50 of every 128-byte block of the table at self+0x9C whose index is not in the mask
// into the next entry of `dst`. Does nothing when self+0x9C is null.
void func_08AF54BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 dst = argument(ctx, 1);
    const u32 src = argument(ctx, 2);
    const u32 count = argument(ctx, 3);
    GuestFrame frame(ctx, 0x40u);
    Saved saved(rt, ctx, frame, {{16u, 0x20u}, {17u, 0x24u}, {18u, 0x28u}, {19u, 0x2Cu}, {31u, 0x30u}});
    if (word(rt, self + 0x9Cu) == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 mask = frame.at(0u);
    call(rt, ctx, 0x08C3FBF0u, {mask, 0u});
    if (src != 0u) {
        const u32 end = src + count * 28u;
        for (u32 rec = src; rec != end; rec += 0x1Cu) {
            const u32 id = word(rt, rec);
            const u32 value_04 = unaligned_word(rt, rec + 4u);
            const u32 value_08 = unaligned_word(rt, rec + 8u);
            const u32 value_0c = unaligned_word(rt, rec + 0xCu);
            const u32 value_10 = unaligned_word(rt, rec + 0x10u);
            const u32 value_14 = unaligned_word(rt, rec + 0x14u);
            const u32 value_18 = unaligned_word(rt, rec + 0x18u);
            const u32 mask_at = mask + static_cast<u32>(signed_of(id) >> 5) * 4u;
            put(rt, mask_at, word(rt, mask_at) | (1u << (id & 31u)));
            const u32 out = dst + id * 24u;
            put(rt, out + 0x14u, value_18);
            put(rt, out, value_04);
            put(rt, out + 4u, value_08);
            put(rt, out + 8u, value_0c);
            put(rt, out + 0xCu, value_10);
            put(rt, out + 0x10u, value_14);
        }
    }
    const u32 entries = u16_at(rt, self + 0x98u);
    const u32 table = word(rt, self + 0x9Cu);
    const u32 table_end = table + entries * 128u;
    give(ctx, entries * 128u);
    if (table == table_end) return;
    u32 out = dst;
    for (u32 block = table, index = 0u; block != table_end; block += 0x80u, out += 0x18u, ++index) {
        const u32 mask_word = word(rt, mask + static_cast<u32>(signed_of(index) >> 5) * 4u);
        const u32 absent = ((mask_word >> (index & 31u)) ^ 1u) & 1u;
        give(ctx, absent);
        if (absent == 0u) continue;
        put(rt, out, word(rt, block + 0x50u));
        put(rt, out + 4u, word(rt, block + 0x54u));
        put(rt, out + 8u, word(rt, block + 0x58u));
        put(rt, out + 0xCu, word(rt, block + 0x5Cu));
        put(rt, out + 0x10u, word(rt, block + 0x60u));
        put(rt, out + 0x14u, word(rt, block + 0x64u));
    }
}

} // namespace held_registers
} // namespace gt::game

GT_DECOMP(0x0882D838u, gt::game::held_registers::func_0882D838, gt::ReturnKind::Word);
GT_DECOMP(0x088A61A4u, gt::game::held_registers::func_088A61A4, gt::ReturnKind::Word);
GT_DECOMP(0x0899CB44u, gt::game::held_registers::func_0899CB44, gt::ReturnKind::Word);
GT_DECOMP(0x08A18494u, gt::game::held_registers::func_08A18494, gt::ReturnKind::Word);
GT_DECOMP(0x08AF54BCu, gt::game::held_registers::func_08AF54BC, gt::ReturnKind::Word);
