// Structured rewrites of functions from 0880BF70 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0880BF70 {

using namespace gt::game::structured;

namespace {

// The callee-saved registers as the original holds them across its calls (some callees store them); restored on exit.
struct KeptRegisters_r17 {
    AllegrexContext &ctx;
    u32 before[10];
    explicit KeptRegisters_r17(AllegrexContext &context) : ctx(context) {
        for (unsigned i = 0u; i < 8u; ++i) before[i] = ctx.gpr[16u + i];
        before[8] = ctx.gpr[30];
        before[9] = ctx.gpr[31];
    }
    ~KeptRegisters_r17() {
        for (unsigned i = 0u; i < 8u; ++i) ctx.gpr[16u + i] = before[i];
        ctx.gpr[30] = before[8];
        ctx.gpr[31] = before[9];
    }
    KeptRegisters_r17(const KeptRegisters_r17 &) = delete;
    KeptRegisters_r17 &operator=(const KeptRegisters_r17 &) = delete;
    void saved(unsigned n, u32 value) { ctx.gpr[16u + n] = value; }  // $s0 + n
    void frame_pointer(u32 value) { ctx.gpr[30] = value; }
    void link(u32 return_address) { ctx.gpr[31] = return_address; }
};

// $s0-$s5 and $ra stored from `at` upwards, as a prologue does.
static void spill_registers_r17(Runtime &rt, const AllegrexContext &ctx, u32 at) {
    for (u32 i = 0u; i < 6u; ++i) put(rt, at + i * 4u, ctx.gpr[16u + i]);
    put(rt, at + 0x18u, ctx.gpr[31]);
}

} // namespace

// Binds `self` to `source`: sets up the members at +0x28 and +0x30, records the source at +0x204 and resets +0x200.
void func_0880BF70(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    {
        GuestFrame frame(ctx, 0x10u);
        // A callee stores the caller's saved registers ($s0 = self, $s1 = source), so they hold what the original keeps there.
        KeptRegisters_r17 kept(ctx);
        kept.saved(0, self);
        kept.saved(1, source);
        call(rt, ctx, 0x08B28DCCu, {self, source});
        const u32 value = call(rt, ctx, 0x089BD4DCu, {source});
        call(rt, ctx, 0x0880BEC4u, {self + 0x28u, value});
        call(rt, ctx, 0x08869988u, {self + 0x30u});
        put(rt, self + 0x204u, source);
        put(rt, self + 0x200u, 0u);
    }
    tail_call(ctx, 0x08A76AA0u, {self + 0x208u});
}

// Fills the container `self` (a0) from the input `source` (a1) and `count` (a2, looked up from the source when <= 0):
// 0x089304D0 splits the source into count 8-byte pairs and 4-byte values, each pair is turned into an element of the
// container's table (+0x14) and released. Returns `self`.
void func_0883F508(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    u32 count = argument(ctx, 2);
    KeptRegisters_r17 kept(ctx);  // callees store the caller's saved registers, so they hold the original's values
    gt::GuestVarFrame frame(ctx, 0x50u);
    kept.frame_pointer(frame.base());
    kept.saved(5, self);
    kept.saved(3, source);
    kept.saved(2, count);
    if (static_cast<s32>(count) <= 0) count = call(rt, ctx, 0x08931784u, {source});
    kept.saved(2, count);
    call(rt, ctx, 0x08A98C1Cu, {self, count});
    if (count == 0u) {
        give(ctx, self);
        return;
    }
    // Both arrays are stack allocations below the frame, sized by the count.
    const u32 pairs = frame.alloca_bytes(count * 8u, 0x1Eu, 4u);
    const u32 values = frame.alloca_bytes(count * 4u, 0x1Eu, 4u);
    kept.saved(1, pairs);
    if (call(rt, ctx, 0x089304D0u, {source, pairs, values, count, 0u}) == 0u || static_cast<s32>(count) <= 0) {
        give(ctx, self);
        return;
    }
    const u32 temporary = frame.at(0u);
    u32 index = 0u;
    u32 pair = pairs;
    u32 value = values;
    kept.saved(6, temporary);
    for (;;) {
        const u32 first = word(rt, pair);
        const u32 second = word(rt, pair + 4u);
        const u32 slot = word(rt, word(rt, self) + 0x14u) + index * 4u;
        kept.saved(0, slot);
        kept.saved(1, index);
        kept.saved(4, pair);
        kept.saved(3, value);
        call(rt, ctx, 0x0884CC18u, {temporary, pair, first, second, word(rt, value)});
        kept.saved(1, ++index);
        if (slot != temporary) call(rt, ctx, 0x08A5BAD8u, {slot, word(rt, temporary)});
        pair += 8u;
        value += 4u;
        kept.saved(4, pair);
        kept.saved(3, value);
        call(rt, ctx, 0x08A5B9ECu, {temporary});
        if (count == index) break;
    }
    give(ctx, self);
}

// Syncs the object (argument 0) with the wanted state (argument 1): writes the fields that differ from its current
// state (+0x1C) through the setters, then keeps previous and new state. Returns 0 if the flag +0x18 is set, else 1.
void func_088955D4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 wanted = argument(ctx, 1);
    GuestFrame frame(ctx, 0x40u);
    // The counted bytes at +0x16 of the stack copy run past it into the saved registers and ra (up to 127 entries) and
    // reach the setters, so the frame holds them where the original spills them.
    spill_registers_r17(rt, ctx, frame.at(0x20u));
    if (u8_at(rt, object + 0x18u) != 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 state = word(rt, object + 0x1Cu);
    const u32 current = frame.at(0u);
    call(rt, ctx, 0x0892B4B0u, {current, state});

    const s32 input = s16_at(rt, state + 4u);
    put(rt, state + 0x40u, static_cast<u32>(input));
    if (input >= 16 || input <= -16) {
        s32 predicted = input * 2 - s16_at(rt, state + 0x24u);
        if (predicted > 0x1000) predicted = 0x1000;
        else if (predicted < -0x1000) predicted = -0x1000;
        put(rt, state + 0x40u, static_cast<u32>(predicted));
    }
    const s32 position = s16_at(rt, state + 0x40u);

    const auto byte_differs = [&](u32 offset) { return u8_at(rt, current + offset) != u8_at(rt, wanted + offset); };
    const auto half_differs = [&](u32 offset) { return u16_at(rt, current + offset) != u16_at(rt, wanted + offset); };
    u32 changes = 0u;
    if (byte_differs(0u)) changes |= 0x800u;
    if (byte_differs(1u)) changes |= 0x1000u;
    if (byte_differs(2u)) changes |= 0x8u;
    if (position != s16_at(rt, wanted + 4u)) changes |= 0x2u;
    if (byte_differs(6u)) changes |= 0x10u;
    if (byte_differs(7u)) changes |= 0x20u;
    if (half_differs(8u)) changes |= 0x1u;
    if (half_differs(0xAu)) changes |= 0x4u;
    if (half_differs(0xCu)) changes |= 0x80u;
    if (half_differs(0xEu)) changes |= 0x40u;
    if (byte_differs(0x14u)) changes |= 0x2000u;
    if (half_differs(0x10u)) changes |= 0x100u;
    if (byte_differs(0x12u)) changes |= 0x200u;
    if (byte_differs(0x13u)) changes |= 0x400u;
    const s32 current_count = s8_at(rt, current + 3u);
    const s32 wanted_count = s8_at(rt, wanted + 3u);
    put16(rt, current + 4u, static_cast<u32>(position));
    if (current_count != wanted_count) {
        changes |= 0x4000u;
    } else {
        for (s32 i = 0; i < current_count; ++i) {
            if (byte_differs(0x16u + static_cast<u32>(i))) {
                changes |= 0x4000u;
                break;
            }
        }
    }

    if (word(rt, object + 8u) == 0u || changes != 0u) {
        const s32 pending = s32_at(rt, object + 0x24u);
        if (pending > 0) call(rt, ctx, 0x08894B70u, {object, static_cast<u32>(pending)});
        call(rt, ctx, 0x08894B70u, {object, changes + 1u});

        // Each setter takes (object, current value, wanted value).
        const auto set_byte = [&](u32 bit, u32 offset) {
            if ((changes & bit) == 0u) return;
            call(rt, ctx, 0x08BABC90u, {object, u8_at(rt, current + offset), u8_at(rt, wanted + offset)});
        };
        const auto set_signed = [&](u32 bit, u32 offset) {
            if ((changes & bit) == 0u) return;
            call(rt, ctx, 0x08BABCA0u, {object, static_cast<u32>(s8_at(rt, current + offset)),
                                        static_cast<u32>(s8_at(rt, wanted + offset))});
        };
        const auto set_half = [&](u32 bit, u32 offset) {
            if ((changes & bit) == 0u) return;
            call(rt, ctx, 0x08BABCB0u, {object, static_cast<u32>(s16_at(rt, current + offset)),
                                        static_cast<u32>(s16_at(rt, wanted + offset))});
        };
        set_byte(0x800u, 0u);
        set_byte(0x1000u, 1u);
        set_signed(0x8u, 2u);
        set_half(0x2u, 4u);
        set_signed(0x10u, 6u);
        set_byte(0x20u, 7u);
        set_half(0x1u, 8u);
        set_half(0x4u, 0xAu);
        set_half(0x80u, 0xCu);
        set_half(0x40u, 0xEu);
        set_byte(0x2000u, 0x14u);
        set_half(0x100u, 0x10u);
        set_signed(0x200u, 0x12u);
        set_signed(0x400u, 0x13u);
        if ((changes & 0x4000u) != 0u) {
            const s32 count = s8_at(rt, wanted + 3u);
            call(rt, ctx, 0x08894B70u, {object, static_cast<u32>(count + 1)});
            for (s32 i = 0; i < count; ++i) {
                const u32 offset = 0x16u + static_cast<u32>(i);
                call(rt, ctx, 0x08BABCA0u, {object, static_cast<u32>(s8_at(rt, current + offset)),
                                            static_cast<u32>(s8_at(rt, wanted + offset))});
            }
        }
        const u32 end = word(rt, object + 0x2Cu);
        const u32 begin = word(rt, object + 0x28u);
        put(rt, object + 0x24u, 0u);
        put(rt, object + 0xCu, end - begin + 0x21u);
    }
    put(rt, object + 8u, word(rt, object + 8u) + 1u);
    put(rt, object + 0x24u, word(rt, object + 0x24u) + 1u);

    const u32 history = word(rt, object + 0x1Cu);
    call(rt, ctx, 0x0892B4B0u, {history + 0x20u, history});
    call(rt, ctx, 0x0892B4B0u, {history, wanted});
    const u32 end = word(rt, object + 0x2Cu);
    const u32 begin = word(rt, object + 0x28u);
    if (end - begin + 0x41u >= word(rt, object + 4u)) {
        put(rt, object + 0x10u, word(rt, object + 8u));
        call(rt, ctx, 0x08894EC4u, {object, 1u});
    }
    give(ctx, 1u);
}

} // namespace st_0880BF70
} // namespace gt::game

GT_DECOMP(0x0880BF70u, gt::game::st_0880BF70::func_0880BF70, gt::ReturnKind::Word);
GT_DECOMP(0x0883F508u, gt::game::st_0880BF70::func_0883F508, gt::ReturnKind::Word);
GT_DECOMP(0x088955D4u, gt::game::st_0880BF70::func_088955D4, gt::ReturnKind::Word);
