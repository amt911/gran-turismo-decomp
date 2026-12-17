// Big function 0x088C2A9C (a0 = the player's driving-state object): one step of a small state machine kept in the byte
// at state+0xA5 (state = *(a0+0x24), flags halfword at state+2). Depending on the state (jump table at 0x08C89E24,
// states 0-9) and on the car object's virtuals (slot 0x14 the lane height, 0x48 the count, 0x4C the lateral position)
// it posts events through 0x088BF978 and closes by clearing flag bits 0x50 and storing the next state.
// Drafted by the equivalence fuzzer's batch (new batch 243); verified with hand-built corpus cases.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_088C2A9C {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call; afterwards v0 holds its result, as after the original's `jal`.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// A guest call that leaves v0 / v1 / f0 as the callee left them (a callee that never sets v0 hands the
// previous one on to the code after it).
GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
// The same with float arguments ($f12-f$f15).
u32 byte_u(Runtime &rt, u32 address) { return rt.memory().load8(address); }
void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
u32 load16(Runtime &rt, u32 address) { return rt.memory().load16(address); }
void put16(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }
s32 signed_byte_at(Runtime &rt, u32 address) { return static_cast<std::int8_t>(rt.memory().load8(address)); }

// The compiler's virtual calls; the register that holds the function pointer differs between them and a
// callee that never writes v0 hands the caller whatever the original left there.
GuestResult call_slot_fn(Runtime &rt, AllegrexContext &ctx, u32 object, u32 offset, std::initializer_list<u32> arguments) {
    const u32 table = word(rt, object);
    const u32 function = word(rt, table + offset);
    ctx.gpr[3] = table;
    ctx.gpr[2] = function;
    return call_keep(rt, ctx, function, arguments);
}
GuestResult call_slot_table(Runtime &rt, AllegrexContext &ctx, u32 object, u32 offset, std::initializer_list<u32> arguments) {
    const u32 table = word(rt, object);
    const u32 function = word(rt, table + offset);
    ctx.gpr[2] = table;  // `lw v0, 0(object); lw v1, off(v0); jalr v1`
    ctx.gpr[3] = function;
    return call_keep(rt, ctx, function, arguments);
}


// --- 0x088C2A9C ---
// The per-frame state machine of a track/camera object: self+4 holds two words and self+0x24 the state
// object (its +2 halfword is the flag word, +0xA5 the state). The state picks one of the ten handlers,
// which run the object's virtuals (slots 0x14 / 0x48 / 0x4C) and the 088BF978 callback; everything ends
// by clearing flag bits 4 and 6, storing the state back and returning the new flags.
void func_088C2A9C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x30u);
    const u32 state = word(rt, self + 0x24u);
    const u32 holder = word(rt, self + 8u);
    const u32 entry = byte_u(rt, state + 0xA5u);
    const auto finish = [&](u32 flags, u32 value) {
        flags &= 0xFFAFu;
        put16(rt, state + 2u, flags);
        put8(rt, state + 0xA5u, value);
        ctx.gpr[2] = flags;
    };
    u32 s2;
    u32 s3 = entry;
    if (byte_u(rt, holder + 0xEu) == 0u) {
        const u32 initial = load16(rt, state + 2u);
        if ((initial & 4u) == 0u) {
            finish(initial & ~8u, 0u);
            return;
        }
        s2 = word(rt, self + 0x1Cu);
    } else {
        s2 = word(rt, self + 0x1Cu);
    }
    // 08AC2DC4: s2's virtual at +0x14 gives the height; the two 088DF13C lookups (word(a0+0xC) and
    // word(a0+0x10), since s0 = a0 + 4 in the original) give the x and the y that the wrap test may
    // push by that height.
    const u32 first = word(rt, self + 0xCu);
    const u32 second = word(rt, self + 0x10u);
    const GuestResult level = call_slot_table(rt, ctx, s2, 0x14u, {s2});
    const float height = level.f0;
    const u32 first_point = call(rt, ctx, 0x088DF13Cu, {first, second});
    const u32 second_point = call(rt, ctx, 0x088DF13Cu, {first, second});
    float f22 = float_at(rt, first_point);
    float f21 = float_at(rt, second_point + 4u);
    const float half = height * 0.5f;
    if (f22 < half) f22 += height;
    if (f21 < half) f21 += height;
    const u32 flags = load16(rt, state + 2u);
    // 08C2B24: with bit 0x40 set and bit 8 clear, bit 0x80 picks between state 6 (and 0x52 = 0x78, the
    // same code as case 6 below) and pre-setting 0x94 so case 7 closes with state 7.
    if ((flags & 0x40u) != 0u && (flags & 8u) == 0u) {
        if ((flags & 0x80u) != 0u) {
            put8(rt, state + 0x52u, 0x78u);
            finish(flags, 6u);
            return;
        }
        put8(rt, state + 0x94u, 1u);
        finish(flags, 7u);
        return;
    }
    if (s3 >= 10u) {
        finish(flags, s3);
        return;
    }
    // The jump table at 0x08C89E24 for states 0..9.
    switch (s3) {
    case 0u:
    case 1u: {
        // 08B94: the flag block, then either 088BF978(3, 1, self) or the 0xA7 flag.
        if ((flags & 0x10u) == 0u) {
            if (byte_u(rt, state + 0xA7u) == 0u) {
                finish(flags, 1u);
                return;
            }
            put8(rt, state + 0x52u, 0x78u);
            finish(flags, 5u);
            return;
        }
        u32 value = 2u;
        // movz s0, v0, v1 sits in the jal's delay slot: it runs before the callee, with v0 = 4.
        if ((flags & 0x20u) == 0u) value = 4u;
        call(rt, ctx, 0x088BF978u, {3u, 1u, self});
        finish(load16(rt, state + 2u), value);
        return;
    }
    case 2u: {
        // CBE4: with flag 0x20, the object's virtuals at +0x48 (range) and +0x4C (height) gate it.
        if ((flags & 0x20u) == 0u) {
            finish(flags, 4u);
            return;
        }
        const GuestResult range = call_slot_fn(rt, ctx, s2, 0x48u, {s2});
        if (static_cast<s32>(range.v0) <= 0) {
            finish(load16(rt, state + 2u), 4u);
            return;
        }
        const u32 level_value = word(rt, s2);
        const u32 slot = word(rt, level_value + 0x4Cu);
        ctx.gpr[2] = level_value;
        ctx.gpr[3] = slot;
        const GuestResult level_result =
            call_keep(rt, ctx, slot, {s2, static_cast<u32>(signed_byte_at(rt, state + 0xA6u))});
        const float adjusted = level_result.f0 - 25.0f;  // 0x41C8
        if (!(f21 < adjusted) || !(adjusted <= f22)) {
            finish(load16(rt, state + 2u), 2u);
            return;
        }
        const float limit = float_at(rt, word(rt, self + 8u) + 0x6C4u);
        if (std::bit_cast<float>(0x41DE38E4u) <= limit) {
            finish(load16(rt, state + 2u), 4u);
            return;
        }
        call(rt, ctx, 0x088BF978u, {4u, 1u, self});
        finish(load16(rt, state + 2u), 3u);
        return;
    }
    case 3u: {
        // C88: the height virtual at +0x4C (v0 = the slot, v1 = the table); a small result takes
        // 088BF978(3, 1, self).
        const GuestResult level_result =
            call_slot_fn(rt, ctx, s2, 0x4Cu, {s2, static_cast<u32>(signed_byte_at(rt, state + 0xA6u))});
        const float value = level_result.f0;
        if (value <= f21 || f22 < value) {  // both branches reach 08C2CCC
            if (value + 0.5f <= f22) {
                call(rt, ctx, 0x088BF978u, {3u, 1u, self});
                finish(load16(rt, state + 2u), 4u);
                return;
            }
            finish(load16(rt, state + 2u), 3u);
            return;
        }
        put8(rt, state + 0x94u, 1u);
        finish(load16(rt, state + 2u), 9u);
        return;
    }
    case 4u:
        finish(flags, 4u);
        return;
    case 5u:
        if (byte_u(rt, state + 0xA7u) != 0u) {
            finish(flags, 5u);
            return;
        }
        put8(rt, state + 0x52u, 0u);
        finish(flags, 1u);
        return;
    case 6u:
        if ((flags & 8u) == 0u) {
            finish(flags, 6u);
            return;
        }
        put8(rt, state + 0x94u, 1u);
        finish(flags, 8u);
        return;
    case 7u:
    case 8u: {
        // D28: clear bits 3 and 6 unless 0x94 is set.
        if (byte_u(rt, state + 0x94u) != 0u) {
            finish(flags, s3);
            return;
        }
        const u32 cleared = flags & ~8u & ~0x40u;
        put16(rt, state + 2u, cleared);
        finish(cleared, 1u);
        return;
    }
    case 9u: {
        // D50: clear bit 3, then the same 088BF978(3, 1, self) path as 08C2CCC.
        if (byte_u(rt, state + 0x94u) != 0u) {
            finish(flags, 9u);
            return;
        }
        const u32 cleared = flags & ~8u;
        put16(rt, state + 2u, cleared);
        call(rt, ctx, 0x088BF978u, {3u, 1u, self});
        finish(load16(rt, state + 2u), 4u);
        return;
    }
    default:
        // States >= 10 (and anything the table does not name) close the frame as they are.
        finish(load16(rt, state + 2u), s3);
        return;
    }
}

} // namespace
} // namespace big_088C2A9C
} // namespace gt::game

GT_DECOMP(0x088C2A9Cu, gt::game::big_088C2A9C::func_088C2A9C, gt::ReturnKind::Word);
