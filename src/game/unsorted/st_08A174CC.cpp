// Structured rewrites of functions from 08A174CC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A174CC {

using namespace gt::game::structured;

namespace {

// The callee-saved registers $s0-$s2 as the original holds them across its calls (callees spill them); restored on exit.
struct KeptRegisters_r19 {
    AllegrexContext &ctx;
    const u32 before[3];
    explicit KeptRegisters_r19(AllegrexContext &context) : ctx(context), before{context.gpr[16], context.gpr[17], context.gpr[18]} {}
    ~KeptRegisters_r19() {
        for (unsigned i = 0u; i < 3u; ++i) ctx.gpr[16u + i] = before[i];
    }
    KeptRegisters_r19(const KeptRegisters_r19 &) = delete;
    KeptRegisters_r19 &operator=(const KeptRegisters_r19 &) = delete;
    void hold(unsigned n, u32 value) { ctx.gpr[16u + n] = value; }  // $s0 + n
    u32 link() const { return ctx.gpr[31]; }
};

} // namespace

// (command, value): on 1 with 0xFFFF resets the global slot 0x08CF6244 to the empty body 0x08D74FD0 + 0xC and registers
// 0x08CF6250 through 0x08B28DCC; on 0 with 0xFFFF unregisters 0x08CF6250, releases the slot and its body; returns 0xFFFF
// for any other argument, else what the last step leaves in v0.
void func_08A174CC(Runtime &rt, AllegrexContext &ctx) {
    const u32 command = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    constexpr u32 kSlot = 0x08CF6244u;
    constexpr u32 kTable = 0x08D74FD0u;
    GuestFrame frame(ctx, 0x20u);
    if (command == 1u) {
        if (value != 0xFFFFu) {
            give(ctx, 0xFFFFu);
            return;
        }
        put(rt, kSlot + 4u, 0u);
        put(rt, kSlot, kTable + 0xCu);
        give(ctx, kTable + 0xCu);
        call(rt, ctx, 0x08B28DCCu, {0x08CF6250u, kSlot});
        return;
    }
    if (command != 0u || value != 0xFFFFu) {
        give(ctx, 0xFFFFu);
        return;
    }
    give(ctx, 0xFFFFu);
    call(rt, ctx, 0x08B28DC4u, {0x08CF6250u});
    const u32 pending = word(rt, kSlot + 4u);
    if (pending != 0u) {
        give(ctx, kSlot);
        call(rt, ctx, guest::object_release_weak, {pending});
    }
    const u32 inner = word(rt, kSlot);
    const u32 owner = inner - 0xCu;
    give(ctx, kTable);
    if (owner != kTable) {
        const s32 uses_left = signed_of(call(rt, ctx, 0x08B60804u, {inner - 4u, 0xFFFFFFFFu}));
        if (uses_left <= 0) call(rt, ctx, 0x08B8542Cu, {owner, frame.at(0u)});
    }
}

// (object, a1, a2, a3): tail-calls 0x0896A35C with a1, 0, 0 and then a2, a3, a3 when the flag behind the object's word is
// clear, else a3, a2, a3; t2 also carries a1. v0 holds a2 on the way in.
void func_08A18088(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    const u32 third = argument(ctx, 3);
    const u32 flag = word(rt, word(rt, object));
    give(ctx, second);
    if (flag == 0u) {
        tail_call(ctx, 0x0896A35Cu, {first, 0u, 0u, second, third, third, first});
    } else {
        tail_call(ctx, 0x0896A35Cu, {first, 0u, 0u, third, second, third, first});
    }
}

// (self, obj): fills the frame from six layout helpers (float pairs, integer pairs, floats, flag bytes), adjusts the
// width and height from the child's flags and the placement kind 0x08A17B38, clamps the y pair, then hands the four
// floats to 0x08A1845C and returns its result.
void func_08A18494(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 obj = argument(ctx, 1);
    GuestFrame frame(ctx, 0x50u);
    // A callee reads the stack slot where it saved $s0 / $s1, so they hold self and obj as in the original.
    KeptRegisters_r19 kept(ctx);
    kept.hold(0u, self);
    kept.hold(1u, obj);
    call(rt, ctx, 0x08A1804Cu, {self, obj, frame.at(4u), frame.at(8u)});
    call(rt, ctx, 0x08A17CACu, {self, obj, frame.at(0xCu), frame.at(0x10u)});
    call(rt, ctx, 0x08A17CD8u, {self, obj, frame.at(0x14u), frame.at(0x18u), frame.at(0x1Cu), frame.at(0x20u)});
    call(rt, ctx, 0x08A17D24u, {self, obj, frame.at(0x24u), frame.at(0x28u)});
    call(rt, ctx, 0x08A17D50u, {self, obj, frame.at(0u), frame.at(1u)});
    call(rt, ctx, 0x08A17E90u, {self, obj, frame.at(2u), frame.at(3u)});
    const auto integer = [&](u32 offset) { return signed_of(word(rt, frame.at(offset))); };
    const auto slot = [&](u32 offset) { return float_at(rt, frame.at(offset)); };
    const s32 i14 = integer(0x14u);
    const s32 i1c = integer(0x1Cu);
    const s32 i20 = integer(0x20u);
    const float width = static_cast<float>(i14 + integer(0x18u));
    const float height = static_cast<float>(i1c + i20);
    const float f21 = height + slot(0x10u);
    float f20 = width + slot(0xCu);
    const u32 child = word(rt, self);
    if (u8_at(rt, child + 4u) != 0u) {
        f20 = float_at(rt, child + 0x10u);
        put_float(rt, frame.at(0xCu), f20 - width);
    }
    if (u8_at(rt, frame.at(0u)) != 0u) f20 = f20 + float_at(rt, self + 4u);
    const u32 kind = call(rt, ctx, 0x08A17B38u, {self, obj});
    const u32 child2 = word(rt, self);
    if (kind == 2u) {
        const float edge_far = float_at(rt, self + 0xCu);
        put_float(rt, frame.at(4u), (edge_far - f20) + static_cast<float>(i14));
        put_float(rt, self + 0xCu, edge_far - (f20 + static_cast<float>(signed_of(word(rt, child2 + 8u)))));
    } else {
        const float edge_near = float_at(rt, self + 8u);
        put_float(rt, frame.at(4u), edge_near + static_cast<float>(i14));
        put_float(rt, self + 8u, edge_near + (f20 + static_cast<float>(signed_of(word(rt, child2 + 8u)))));
    }
    if (u8_at(rt, frame.at(0u)) != 0u) {
        if (u8_at(rt, frame.at(2u)) != 0u) {
            put_float(rt, frame.at(0xCu), float_at(rt, self + 4u) + slot(0xCu));
        } else {
            put_float(rt, frame.at(4u), psp_mul(float_at(rt, self + 4u), slot(0x24u)) + slot(4u));
        }
    }
    if (u8_at(rt, frame.at(1u)) != 0u) {
        const float top = float_at(rt, self + 0x10u);
        const float g = (float_at(rt, self + 0x14u) - top) - f21;
        if (u8_at(rt, frame.at(3u)) != 0u) {
            put_float(rt, frame.at(0x10u), g + slot(0x10u));
            put_float(rt, frame.at(8u), top + static_cast<float>(i1c));
        } else {
            put_float(rt, frame.at(8u), (top + static_cast<float>(i1c)) + psp_mul(g, slot(0x28u)));
        }
    } else {
        const float bottom = float_at(rt, self + 0x14u);
        const float top = float_at(rt, self + 0x10u);
        if (0.0f < (bottom - top) - f21) {
            const float floor_y = top + static_cast<float>(i1c);
            if (slot(8u) < floor_y) {
                put_float(rt, frame.at(8u), floor_y);
            } else {
                const float ceiling_y = (bottom - static_cast<float>(i20)) - slot(0x10u);
                if (ceiling_y < slot(8u)) put_float(rt, frame.at(8u), ceiling_y);
            }
        } else {
            put_float(rt, frame.at(8u), top + static_cast<float>(i1c));
        }
    }
    const float x = slot(4u);
    const float y = slot(8u);
    const float w = slot(0xCu);
    const float h = slot(0x10u);
    give(ctx, u8_at(rt, frame.at(1u)) != 0u ? u8_at(rt, frame.at(3u)) : 0u);
    call(rt, ctx, 0x08A1845Cu, {self, obj}, {x, y, w, h});
}

// (self, a1, six words a2..t3): unless bit 0x200 of self->flags (+0x58) is set, clears +0x28, calls 0x08A4D79C on a stacked
// copy of the six words and restores +0x3C; f0 is then self +0x28. v0 is the flag bit when skipped, else the call's result.
void func_08A4DAA0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    GuestFrame frame(ctx, 0x40u);
    const u32 block = frame.at(0x28u);
    for (u32 i = 0u; i < 6u; ++i) put(rt, block + i * 4u, argument(ctx, 2u + i));
    const u32 skip = word(rt, self + 0x58u) & 0x200u;
    give(ctx, skip);
    if (skip != 0u) {
        give_float(ctx, 0.0f);
        return;
    }
    KeptRegisters_r19 kept(ctx);
    const u32 saved = word(rt, self + 0x3Cu);
    kept.hold(0u, saved);
    kept.hold(1u, self);
    put_float(rt, self + 0x28u, 0.0f);
    put(rt, frame.at(0u), block);
    call(rt, ctx, 0x08A4D79Cu, {self, first, block, 0u, 1u, argument(ctx, 5), argument(ctx, 6), argument(ctx, 7)});
    give_float(ctx, float_at(rt, self + 0x28u));
    put(rt, self + 0x3Cu, saved);
}

// Walks the 6-byte records at 0x08CDF574 (count at 0x08CDF56C): stores the running sum at each record's +0 and adds
// (halfword at +2 - halfword at +0) to it.
void func_08A4F4D8(Runtime &rt, AllegrexContext &ctx) {
    const u32 count = word(rt, 0x08CDF56Cu);
    if (signed_of(count) <= 0) {
        give(ctx, 0x08CE0000u);  // the upper half of the table's address, loaded in the branch's delay slot
        return;
    }
    u32 entry = 0x08CDF574u;
    u32 sum = 0u;
    for (u32 done = 0u; done != count; ++done) {
        const u32 next = u16_at(rt, entry - 2u);
        const u32 previous = u16_at(rt, entry - 4u);
        put16(rt, entry, sum);
        sum += next - previous;
        give(ctx, next - previous);
        entry += 6u;
    }
}

// Hash table lookup (a0 = table, a1 = value record): probes the 16-bit keys at word(a0 + 0x10) from word(a0 + 0x20) (the
// count), wrapping from capacity - 1 (lhu +0x1C) to 0, stopping at an empty slot or back at count - 1. A match answers
// word(a0 + 0xC) + index * lhu(a0 + 0x1E); otherwise it inserts at the decremented count (wrapped), clears the record,
// copies the key and the flags, sets byte +0x5D and answers the record.
void func_08A510B4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    KeptRegisters_r19 kept(ctx);
    // The prologue's spills: a garbage index can make the probe read them.
    put(rt, frame.at(8u), kept.before[2]);
    put(rt, frame.at(4u), kept.before[1]);
    put(rt, frame.at(0u), kept.before[0]);
    put(rt, frame.at(0xCu), kept.link());
    kept.hold(2u, source);
    kept.hold(1u, self);
    const u32 capacity = u16_at(rt, self + 0x1Cu);
    const u32 count = word(rt, self + 0x20u);
    const u32 keys = word(rt, self + 0x10u);
    const u32 key = u16_at(rt, source);
    const u32 stop = count + capacity - 1u;
    const u32 previous = signed_of(stop) < signed_of(capacity) ? stop : count - 1u;
    const u32 last = capacity - 1u;
    u32 index = count;
    for (;;) {
        const u32 candidate = u16_at(rt, keys + index * 2u);
        if (candidate == key) {
            give(ctx, word(rt, self + 0xCu) + index * u16_at(rt, self + 0x1Eu));
            return;
        }
        if (candidate == 0u || previous == index) break;
        index = index == last ? 0u : index + 1u;
    }
    const u32 next_count = count != 0u ? count - 1u : capacity - 1u;
    put(rt, self + 0x20u, next_count);
    const u32 size = u16_at(rt, self + 0x1Eu);
    const u32 block = word(rt, self + 0xCu) + next_count * size;
    kept.hold(0u, block);
    call(rt, ctx, guest::memset, {block, 0u, size, capacity, count});
    put16(rt, word(rt, self + 0x10u) + word(rt, self + 0x20u) * 2u, u16_at(rt, source));
    put8(rt, word(rt, self + 0x28u) + word(rt, self + 0x20u), u8_at(rt, source + 4u) * 2u);
    put8(rt, self + 0x5Du, 1u);
    give(ctx, block);
}

} // namespace st_08A174CC
} // namespace gt::game

GT_DECOMP(0x08A174CCu, gt::game::st_08A174CC::func_08A174CC, gt::ReturnKind::Word);
GT_DECOMP(0x08A18088u, gt::game::st_08A174CC::func_08A18088, gt::ReturnKind::Word);
GT_DECOMP(0x08A18494u, gt::game::st_08A174CC::func_08A18494, gt::ReturnKind::Word);
GT_DECOMP(0x08A4DAA0u, gt::game::st_08A174CC::func_08A4DAA0, gt::ReturnKind::Word);
GT_DECOMP(0x08A4F4D8u, gt::game::st_08A174CC::func_08A4F4D8, gt::ReturnKind::Word);
GT_DECOMP(0x08A510B4u, gt::game::st_08A174CC::func_08A510B4, gt::ReturnKind::Word);
