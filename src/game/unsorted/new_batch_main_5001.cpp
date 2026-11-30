
// ===== merged from draft batch 39 (mergedrafts.sh) =====
// New batch 39 (main session): ten hand-written functions from `tools.disasm`, structured C, unverified (the gate runs
// afterwards). Two families: the orientation/vector pass at 0x08924268 (a sibling of func_08923E0C in hot_batch_98) and
// the reference-counted shared-pointer machinery (the libstdc++ control block: +0 vtable, +4 use count, +8 weak count;
// the last use runs virtual slot 2, the last weak count virtual slot 3 — see src/core/refcount.cpp for the same shape).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_39 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call; afterwards `v0` holds its result, as after the original's `jal`.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// The same for a callee that reads float arguments from $f12 on.
u32 callf(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
          std::initializer_list<float> floats) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments, floats).v0;
    return ctx.gpr[2];
}

// A virtual call through the object's vtable word: v1 = the vtable and v0 = the slot, as before the original's `jalr`.
u32 call_virtual(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments) {
    ctx.gpr[3] = word(rt, object);
    ctx.gpr[2] = word(rt, ctx.gpr[3] + slot);
    return call(rt, ctx, ctx.gpr[2], arguments);
}

// The `ll/sc` increment of a reference count (single-threaded here, so one read-modify-write): v1 = the address and
// v0 = 1 (the successful `sc`), as the original leaves them.
void count_up(Runtime &rt, AllegrexContext &ctx, u32 address) {
    put(rt, address, word(rt, address) + 1u);
    ctx.gpr[3] = address;
    ctx.gpr[2] = 1u;
}

// The `ll/sc` decrement: true when the old value was 1 (this was the last reference).
bool count_down(Runtime &rt, AllegrexContext &ctx, u32 address) {
    const u32 old = word(rt, address);
    ctx.gpr[3] = address;
    ctx.gpr[4] = old;
    ctx.gpr[2] = 1u;
    put(rt, address, old - 1u);
    return old == 1u;
}

// One use of a shared object released: use count (+4) down; the last use runs virtual slot 2, then weak count (+8)
// down and the last weak reference runs virtual slot 3 (a0 = the object for both).
void release_shared(Runtime &rt, AllegrexContext &ctx, u32 object) {
    if (object == 0u) return;
    if (!count_down(rt, ctx, object + 4u)) return;
    (void)call_virtual(rt, ctx, object, 8u, {object});
    if (count_down(rt, ctx, object + 8u)) (void)call_virtual(rt, ctx, object, 0xCu, {object});
}

// The shared-pointer pair assignment {pointer at `slot`, control block at `slot + 4`} = {value, block}: the block's use
// count goes up, the old one is released, the block stored (nothing when it is the same block).
void assign_block(Runtime &rt, AllegrexContext &ctx, u32 slot, u32 block) {
    const u32 previous = word(rt, slot + 4u);
    if (block == previous) return;
    if (block != 0u) count_up(rt, ctx, block + 4u);
    release_shared(rt, ctx, previous);
    put(rt, slot + 4u, block);
}

constexpr float kPi = 3.14159274101257324f;      // 0x40490FDB
constexpr float kTwoPi = 6.28318548202514648f;   // 0x40C90FDB

// 0x08924268 (self = a0, src = a1): the orientation pass of func_08923E0C with its own coefficient tables
// (0x08CF2850 / 0x08CF2840) and without that function's 0x08CF3668 preamble. (src[0x50], src[0x54]) go to sp+0x60..;
// sp+0x68 / sp+0x6C are read without ever being written by this function (stack garbage the original reads too: both
// runs see the same RAM at the same address). self[0x2C] == 1 copies the pair and those two words to self+0xC..+0x18 and
// clears the flag. Then func_08B4A8D4 / the [-pi, pi] wrap / func_08B4A918 / func_08B4A8D4 / func_08B4A6A0
// (f12 = D_08CDDD68) / func_08B4A890 update the vector at self+0x1C and then the one at self+0xC, self[0xC] and
// self[0x10] are wrapped again, and the matrix at src+0xC0 is built from sp+0x80 (identity with the position
// src[0x40..0x48] in its last column) and turned by func_08B4F3B0 (f12 = self[0x10]) and func_08B4F2E4 (f12 = self[0xC]).
// v0 is the last callee's.
void func_08924268(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 src = ctx.gpr[5];
    GuestFrame frame(ctx, 0xE0u);
    const auto at = [&](u32 offset) { return frame.at(offset); };
    const float x_in = float_at(rt, src + 0x50u);
    const float y_in = float_at(rt, src + 0x54u);
    const float z_extra = float_at(rt, at(0x68u));
    const float w_extra = float_at(rt, at(0x6Cu));
    put_float(rt, at(0x60u), x_in);
    put_float(rt, at(0x64u), y_in);
    const u32 vector = self + 0xCu;
    if (rt.memory().load8(self + 0x2Cu) == 1u) {
        put_float(rt, self + 0x0Cu, x_in);
        put_float(rt, vector + 0x4u, y_in);
        put_float(rt, vector + 0x8u, z_extra);
        put_float(rt, vector + 0xCu, w_extra);
        rt.memory().store8(self + 0x2Cu, 0u);
    }
    put_float(rt, at(0x50u), x_in);
    put_float(rt, at(0x54u), y_in);
    put_float(rt, at(0x58u), z_extra);
    put_float(rt, at(0x5Cu), w_extra);
    (void)call(rt, ctx, 0x08B4A8D4u, {at(0x50u), at(0x50u), vector});
    // The four components wrapped into [-pi, pi], one by one (the branch targets skip the pair partner's reload).
    float x = float_at(rt, at(0x50u));
    float y = float_at(rt, at(0x54u));
    put_float(rt, at(0x74u), y);
    const float z = float_at(rt, at(0x58u));
    const float w = float_at(rt, at(0x5Cu));
    put_float(rt, at(0x70u), x);
    put_float(rt, at(0x78u), z);
    put_float(rt, at(0x7Cu), w);
    if (kPi < x) {
        put_float(rt, at(0x70u), x - kTwoPi);
    } else if (x < -kPi) {
        put_float(rt, at(0x70u), x + kTwoPi);
    }
    y = float_at(rt, at(0x74u));
    if (kPi < y) {
        y = y - kTwoPi;
        put_float(rt, at(0x74u), y);
    } else if (y < -kPi) {
        y = y + kTwoPi;
        put_float(rt, at(0x74u), y);
    }
    const float wrapped_x = float_at(rt, at(0x70u));
    put_float(rt, at(0x34u), y);
    const float wrapped_w = float_at(rt, at(0x7Cu));
    put_float(rt, at(0x30u), wrapped_x);
    const u32 rotation = self + 0x1Cu;
    const float wrapped_z = float_at(rt, at(0x78u));
    put_float(rt, at(0x3Cu), wrapped_w);
    put_float(rt, at(0x38u), wrapped_z);
    (void)call(rt, ctx, 0x08B4A918u, {at(0x30u), at(0x30u), 0x08CF2850u});
    // The vector at self+0x1C through the second table, then the product of the two turns.
    put_float(rt, at(0x28u), float_at(rt, rotation + 8u));
    put_float(rt, at(0x2Cu), float_at(rt, rotation + 0xCu));
    put_float(rt, at(0x20u), float_at(rt, rotation));
    put_float(rt, at(0x24u), float_at(rt, rotation + 4u));
    (void)call(rt, ctx, 0x08B4A918u, {at(0x20u), at(0x20u), 0x08CF2840u});
    put_float(rt, at(0x40u), float_at(rt, at(0x30u)));
    put_float(rt, at(0x44u), float_at(rt, at(0x34u)));
    put_float(rt, at(0x48u), float_at(rt, at(0x38u)));
    put_float(rt, at(0x4Cu), float_at(rt, at(0x3Cu)));
    (void)call(rt, ctx, 0x08B4A8D4u, {at(0x40u), at(0x40u), at(0x20u)});
    put_float(rt, at(0x10u), float_at(rt, at(0x40u)));
    put_float(rt, at(0x14u), float_at(rt, at(0x44u)));
    put_float(rt, at(0x18u), float_at(rt, at(0x48u)));
    put_float(rt, at(0x1Cu), float_at(rt, at(0x4Cu)));
    // The same four floats go back to sp+0x70..0x7C, where nothing reads them again.
    put_float(rt, at(0x70u), float_at(rt, at(0x40u)));
    put_float(rt, at(0x74u), float_at(rt, at(0x44u)));
    put_float(rt, at(0x78u), float_at(rt, at(0x48u)));
    put_float(rt, at(0x7Cu), float_at(rt, at(0x4Cu)));
    (void)callf(rt, ctx, 0x08B4A6A0u, {at(0x10u)}, {float_at(rt, 0x08CDDD68u)});
    (void)call(rt, ctx, 0x08B4A890u, {rotation, rotation, at(0x10u)});
    put_float(rt, at(0x4u), float_at(rt, rotation + 4u));
    put_float(rt, at(0x8u), float_at(rt, rotation + 8u));
    put_float(rt, at(0x0u), float_at(rt, rotation));
    put_float(rt, at(0xCu), float_at(rt, rotation + 0xCu));
    (void)callf(rt, ctx, 0x08B4A6A0u, {at(0x0u)}, {float_at(rt, 0x08CDDD68u)});
    (void)call(rt, ctx, 0x08B4A890u, {vector, vector, at(0x0u)});
    float angle_x = float_at(rt, vector);
    if (kPi < angle_x) {
        put_float(rt, vector, angle_x - kTwoPi);
    } else if (angle_x < -kPi) {
        put_float(rt, vector, angle_x + kTwoPi);
    }
    float angle_y = float_at(rt, vector + 4u);
    const u32 second = vector + 4u;
    if (kPi < angle_y) {
        put_float(rt, second, angle_y - kTwoPi);
    } else if (angle_y < -kPi) {
        put_float(rt, second, angle_y + kTwoPi);
    }
    // The translation matrix from the position at src+0x40..0x48 (identity, the position in the last column).
    const u32 matrix = src + 0xC0u;
    put_float(rt, at(0xB0u), float_at(rt, src + 0x40u));
    put_float(rt, at(0xB4u), float_at(rt, src + 0x44u));
    put_float(rt, at(0xB8u), float_at(rt, src + 0x48u));
    put_float(rt, at(0xBCu), 1.0f);
    put_float(rt, at(0x80u), 1.0f);
    put_float(rt, at(0x94u), 1.0f);
    put_float(rt, at(0xA8u), 1.0f);
    put(rt, at(0x90u), 0u);
    put(rt, at(0xA0u), 0u);
    put(rt, at(0x84u), 0u);
    put(rt, at(0xA4u), 0u);
    put(rt, at(0x88u), 0u);
    put(rt, at(0x98u), 0u);
    put(rt, at(0x8Cu), 0u);
    put(rt, at(0x9Cu), 0u);
    put(rt, at(0xACu), 0u);
    (void)call(rt, ctx, 0x08B4E9D4u, {matrix, at(0x80u)});
    (void)callf(rt, ctx, 0x08B4F3B0u, {matrix}, {float_at(rt, second)});
    (void)callf(rt, ctx, 0x08B4F2E4u, {matrix}, {float_at(rt, vector)});
}

// 0x08880D70 (self = a0, arg = a1): the refcounted reset of the holder at self. self[0] is its state: 2 runs the whole
// pass (state becomes 1), 1 runs the shorter one, anything else answers 0. The short one releases and rebuilds the
// object at self[0x30] through func_088FC080 / func_088FC1B4, drops the slot at self[0x38]'s bit 0 and answers 1.
// The long one builds two {pointer, control block} pairs in the frame with func_08963418 (from {0x00800000, 0x000F0000}),
// assigns them into self+0xC..+0x18 with the shared-pointer semantics (use count up, old block released), releases the
// two temporaries, allocates a 0x18-byte object (vtable 0x08CC4200, its two members 0x08CC4250 / 0x08CC4264) and a
// 0x10-byte control block (vtable 0x08CC13A8, counts 1/1, the object at +0xC) linked by func_08B8E380, moves the pair into
// self+0x30/+0x34 (releasing the previous block) and calls func_088FD508(self[0x30], self+0xC, self+0x20); a non-zero
// answer leaves v0 = 0 and clears self[0], otherwise func_0886BAF8(arg) runs. v0 = 0 on every path but the short one's 1.

// One 16-byte element of a shared-pointer array copied: the pointer first, then the block through the assignment above.
void assign_element(Runtime &rt, AllegrexContext &ctx, u32 destination, u32 source) {
    put(rt, destination, word(rt, source));
    assign_block(rt, ctx, destination, word(rt, source + 4u));
}

// 0x08B90024 (self = a0, source = a1): the vector<{pointer, control block}> assignment, in the three shapes libstdc++
// gives it. A smaller destination buffer is replaced by a fresh one of source's size (func_08B35DA0 allocates it, the
// elements are copied with func_08B8FFA8, the old ones destroyed with func_08B8FE44 and the block freed with
// func_08B35254); otherwise the elements are assigned in place and either the destination's tail is destroyed
// (func_08B8F680) or the source's remainder is copied into the buffer (func_08B8FFA8). Every path leaves the end at
// begin + count * 0x10 and v0 = self. The flags at sp+0..3 are the callees' outputs.

// A 0x60-byte element of that vector: words +4 / +8, five floats at +0xC..+0x1C and two 32-byte parts at +0x20 / +0x40,
// each followed by its word +0x10 (a part is copied through func_089641C4 unless both sides are the same address).
void assign_element_body(Runtime &rt, AllegrexContext &ctx, u32 target, u32 source) {
    put(rt, target + 4u, word(rt, source + 4u));
    put(rt, target + 8u, word(rt, source + 8u));
    for (u32 offset = 0xCu; offset <= 0x1Cu; offset += 4u) put_float(rt, target + offset, float_at(rt, source + offset));
    if (target + 0x20u != source + 0x20u) {
        (void)call(rt, ctx, 0x089641C4u, {target + 0x20u, source + 0x20u});
        put(rt, target + 0x30u, word(rt, source + 0x30u));
    }
    if (target + 0x40u != source + 0x40u) {
        (void)call(rt, ctx, 0x089641C4u, {target + 0x40u, source + 0x40u});
        put(rt, target + 0x50u, word(rt, source + 0x50u));
    }
}

// The same element constructed (not assigned): the vtable word 0x08CCFF88 and func_0896418C for both parts.
void construct_element(Runtime &rt, AllegrexContext &ctx, u32 target, u32 source) {
    put(rt, target, 0x08CCFF88u);
    put(rt, target + 4u, word(rt, source + 4u));
    put(rt, target + 8u, word(rt, source + 8u));
    for (u32 offset = 0xCu; offset <= 0x1Cu; offset += 4u) put_float(rt, target + offset, float_at(rt, source + offset));
    (void)call(rt, ctx, 0x0896418Cu, {target + 0x20u, source + 0x20u});
    put(rt, target + 0x30u, word(rt, source + 0x30u));
    (void)call(rt, ctx, 0x0896418Cu, {target + 0x40u, source + 0x40u});
    put(rt, target + 0x50u, word(rt, source + 0x50u));
}

// An element count from a byte difference: the original's `sra 5` and multiply by 0xAAAAAAAB, whose low word is the
// quotient for the multiples of 0x60 the vector keeps (the same expansion as func_08C11318 in hot_batch_115).
s32 element_count(u32 bytes) {
    return static_cast<s32>(static_cast<u32>(static_cast<s32>(bytes) >> 5) * 0xAAAAAAABu);
}

// 0x08C11600 (self = a0, position = a1, value = a2): the libstdc++ vector<0x60-byte element>::insert of a copy of
// *value before `position`. With room left the last element is constructed again at the end, a temporary element is
// built from *value in the frame, the elements after `position` are moved one slot up (func_089641C4 for the parts),
// the temporary is assigned into *position and destroyed (func_089D6684). Without room the length check reports through
// func_08B5ADDC(0x08CA8F14) at the maximum size, func_08A5BC20 allocates 1 / twice the size / the overflow marker
// elements' bytes, func_08BE7BDC copies the prefix (the answer is where the new element goes, constructed from *value)
// and the suffix, func_08BE59D4 destroys the old range and func_08A5BC54 frees it. v0 is the last callee's.
void func_08C11600(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 position = ctx.gpr[5];
    const u32 value = ctx.gpr[6];
    GuestFrame frame(ctx, 0xB0u);
    const auto at = [&](u32 offset) { return frame.at(offset); };
    const u32 temporary = at(0x10u);
    if (word(rt, self + 4u) != word(rt, self + 8u)) {
        const u32 end = word(rt, self + 4u);
        if (end != 0u) construct_element(rt, ctx, end, end - 0x60u);
        put(rt, self + 4u, end + 0x60u);
        construct_element(rt, ctx, temporary, value);
        const u32 grown = word(rt, self + 4u);
        // The elements from `position` up to the one before the constructed copy move up one slot: the original's
        // (grown - 0xC0 - position) / 0x60.
        const s32 moved = element_count(grown - 0xC0u - position);
        if (moved > 0) {
            u32 to = grown - 0x60u;
            u32 from = grown - 0xC0u - 0x60u;
            for (s32 done = 0; done != moved; ++done) {
                to -= 0x60u;
                assign_element_body(rt, ctx, to, from);
                from -= 0x60u;
            }
        }
        assign_element_body(rt, ctx, position, temporary);
        (void)call(rt, ctx, 0x089D6684u, {temporary});
        return;
    }
    const u32 begin = word(rt, self);
    const u32 end = word(rt, self + 4u);
    const s32 size = element_count(end - begin);
    if (size == 0x02AAAAAA) (void)call(rt, ctx, 0x08B5ADDCu, {0x08CA8F14u});
    const u32 grown = size == 0 ? 1u : static_cast<u32>(size) << 1;
    const u32 bytes = grown < static_cast<u32>(size) ? 0xFFFFFFC0u : (grown << 7) - (grown << 5);
    const u32 block = call(rt, ctx, 0x08A5BC20u, {bytes, 4u});
    const u32 fresh = call(rt, ctx, 0x08BE7BDCu, {begin, position, block, at(2u)});
    if (fresh != 0u) construct_element(rt, ctx, fresh, value);
    (void)call(rt, ctx, 0x08BE7BDCu, {position, end, fresh + 0x60u, at(1u)});
    const u32 new_end = call(rt, ctx, 0x08BE59D4u, {begin, end, at(0u)});
    if (begin != 0u) (void)call(rt, ctx, 0x08A5BC54u, {begin, ((word(rt, self + 8u) - begin) >> 5) << 5, 4u});
    put(rt, self + 4u, new_end);
    put(rt, self + 8u, block + bytes);
    put(rt, self, block);
}

// 0x08935098 (self = a0, context = a1, first = a2, second = a3): a record loaded into self. func_089363FC (a per-thread
// reader) and func_089368DC(reader, context, first, second) gate it twice; func_08936584(reader, context, first, second,
// out) writes the record header at sp+0 and then the 0xD0-byte record at sp+0x20. A header of -1 / -1 ends it, as does a
// record whose nine pairs (self+0x18/0x1C and self+0x20..0x64) are still -1 / -1. Otherwise the record is copied into
// self (+0x18 on, with the position / block order the original's register moves show), func_08934238(self) runs,
// self+0x10 is cleared and func_0892ED70(self) decides: v1 = 1 when it answers non-zero, else 0. The function returns v1.

// 0x08ADB508 (self = a0): the constructor/registrar of one named record block. A pointer whose low four bits are set
// reports through func_08AD83B8 (line 0x12E) and answers -1; func_08ADB314(self) == 0 reports through it (line 0x136) and
// answers -1 unless the flags at 0x08CDFB3C say otherwise. Under the lock func_08AEB808 the block at
// word(0x08D40648) is taken when its word +8 is negative, unlinked from the list it sits in, and linked at the head of
// the list at 0x08D40634. It is filled with the twelve named lookups func_08ADB33C(self, tag, out) — each record in its
// own word, the record's +4 field next to it where the original copies it, and two derived pointers (the record at
// +0x18 is self + self[4], and +0x48 / +0x4C come from the 0x454D414E record's flags and word at sp+0) — then the array
// at +0x8C is cleared (func_08B36018), the four halfwords at +0x19C repeat the one at +8, +0x12 is -1, and
// func_08ADDB18(self) / func_08ADB938(self[8], answer) run before the lock is released. When self[0x70] is set
// func_08ADE088(1) runs. v0 = self[8] (or -1 on the report paths).

// A guest call whose result is the float in $f0 (the callee's v0 is kept as the original's `jal` leaves it).
float call_float(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                 std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.fpr[0] = result.f0;
    return result.f0;
}

s32 signed_byte(Runtime &rt, u32 address) { return static_cast<std::int8_t>(rt.memory().load8(address)); }

// 0x088BC574 (self = a0, from = a1, out = a2, f12 = scale): one steering step of the object at self. self[0x24] is the
// state object and must have byte +0x10 == 6 (otherwise nothing happens). func_088BB63C(state, +-0.5 / 1.0 or
// +-1.0 / 0.5, chosen by the order of self[0x2C][0x20] and [0x24]) gives the turn scaled by the argument (f25) and
// func_088BB63C(state, -30, 30) an index; self[0x9C] against self[0x98] - 5 decides whether the target object at
// self[0] is looked up (func_088B29FC) and its record's direction (+0xC, +0x10 / +0x14) dotted with the gains at
// word(self+8)+0x28 / +0x2C decides the step: +-1.5 (first byte, threshold +-0.3) or +-0.3 (second byte, +-1.0) times
// self[8][0x4F4] added to the accumulator at state+0x90. The hold path instead moves state[0x90] toward zero by
// self[0x14][0x78] / 2 times that gain. The accumulator plus f25 is clamped to +-(scale * self[4][8]) and the step is
// applied to out[0] / out[1] through the gains at self[8]+0x28 / +0x2C. v0 = word(self+8) (the entry v0 when the state
// byte is not 6).

} // namespace
} // namespace new_batch_main_39
} // namespace gt::game

#define MAIN39(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_39::name, gt::ReturnKind::kind)
MAIN39(0x08924268u, func_08924268, Word);
MAIN39(0x08C11600u, func_08C11600, Word);

// ===== merged from draft batch 40 (mergedrafts.sh) =====
// New batch, main session 40: functions nothing in `src/` defines or registers yet, written from `tools.disasm` by hand as
// structured C. No names: none of them has evidence; the comments describe only access shapes.
//
// Not written, still recompiled: 0x08867268 (global state at 0x08CE2E00 / 0x08CE2E0C / 0x08CFFAAC, a heap struct built on the
// stack and handed to 0x08AFD0EC with six float arguments, and two alternate entrances into the same block), 0x08A2BDF0 (a
// variable-length stack allocation, `subu $sp, $sp, $ins(4 * (n - 1) + 0x22)`, so its frame is not a constant and its loop
// walks the VLA), 0x089B1874 (a std::vector merge/sort sequence over three iterators, whose every step is a small helper).
//
// Conventions as in hot_batch_100: `call_set` writes the argument registers the original sets before a `jal` (a0-a3, t0-t3),
// `call_keep` leaves v0 / v1 / f0 as the callee does, `call_virtual` sets v1 = vtable and v0 = the slot's function like the
// compiler does before a `jalr`. The callee-saved registers are never written (the originals save and restore them), so there
// is no SavedRegs; the frames the callees read or write are reproduced with `GuestFrame` at the original's offsets, and the
// dead stack below the caller's sp is not. The delay slot of a `jal` / `jalr` runs BEFORE the call, and the delay slot of a
// `bnel` / `beql` only when the branch is taken.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_40 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

inline void take(AllegrexContext &ctx, const GuestResult &result) {
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}
// A guest call whose results stay in the registers like the original's.
inline GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments,
                             std::initializer_list<float> float_arguments) {
    const GuestResult result = call_guest(rt, ctx, address, arguments, float_arguments);
    take(ctx, result);
    return result;
}
inline u32 call_keep(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments) {
    return call_keep(rt, ctx, address, arguments, {}).v0;
}
// The argument registers set like the original sets them before the jal; the ones it leaves alone keep the caller's value.
inline u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, address, arguments);
}
// A virtual call: v1 = the object's vtable, v0 = the slot's function, then jalr v0 (a callee that never writes v0 hands the
// function's address on, so both registers are set like the original sets them).
inline u32 call_virtual(Runtime &rt, AllegrexContext &ctx, u32 object, u32 offset, std::initializer_list<u32> arguments) {
    const u32 table = word(rt, object);
    const u32 function = word(rt, table + offset);
    ctx.gpr[3] = table;
    ctx.gpr[2] = function;
    return call_set(rt, ctx, function, arguments);
}
inline u32 byte_u(Runtime &rt, u32 address) { return rt.memory().load8(address); }
inline void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
inline void put16(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }
inline u32 half_u(Runtime &rt, u32 address) { return rt.memory().load16(address); }
inline u32 sext16(u32 value) { return static_cast<u32>(static_cast<s32>(static_cast<std::int16_t>(value))); }
inline void copy_words(Runtime &rt, u32 destination, u32 source, u32 count) {
    for (u32 index = 0u; index < count; ++index) put(rt, destination + 4u * index, word(rt, source + 4u * index));
}

// --- 0x08BC2B1C, 0x08BCD250, 0x08BCDB14: one destructor body, three instances (the three disassemblies are identical apart
// from their own branch targets). v0 = the tail-called 0x08B64654's answer. ---

// A strong/weak reference release as the originals issue it with ll/sc: the strong count at +4 goes down by one, and only when
// it reached zero does the object tear down through its virtual slots +8 and +0xC (the second one guarded by the weak count
// at +8). Single-threaded here, so the atomic pair is a load, a subtract and a store.
void release_refcounted(Runtime &rt, AllegrexContext &ctx, u32 object) {
    if (object == 0u) return;
    const u32 strong = word(rt, object + 4u);
    put(rt, object + 4u, strong - 1u);
    if (strong != 1u) return;
    call_virtual(rt, ctx, object, 8u, {object});
    const u32 weak = word(rt, object + 8u);
    put(rt, object + 8u, weak - 1u);
    if (weak == 1u) call_virtual(rt, ctx, object, 0xCu, {object});
}

void destroy_then_delete(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    put(rt, self, 0x08CC4310u);
    u32 inner = word(rt, self + 4u);
    call_set(rt, ctx, 0x08B34888u, {inner});
    if (word(rt, inner + 0x2Cu) != 0u && byte_u(rt, inner + 0x30u) == 0u) {
        put8(rt, inner + 0x30u, 1u);
        call_set(rt, ctx, 0x08B34B2Cu, {inner});
        put8(rt, inner + 0x30u, 0u);
    }
    call_set(rt, ctx, 0x08B34B24u, {inner});
    call_set(rt, ctx, 0x08BBC0A0u, {self + 0x540u});
    release_refcounted(rt, ctx, word(rt, self + 0x53Cu));
    const u32 owned = word(rt, self + 0x52Cu);
    if (owned != 0u) {
        call_virtual(rt, ctx, owned, 0u, {owned, word(rt, self + 0x528u)});
        put(rt, self + 0x52Cu, 0u);
        put(rt, self + 0x528u, 0u);
    }
    put(rt, self + 0x74u, 0x08CC4320u);
    put(rt, self + 0x70u, 0x08CD7118u);
    put(rt, self + 0x6Cu, 0x08CC4338u);
    put(rt, self + 0x3Cu, 0x08CC4358u);
    release_refcounted(rt, ctx, word(rt, self + 0x38u));
    release_refcounted(rt, ctx, word(rt, self + 0x2Cu));
    release_refcounted(rt, ctx, word(rt, self + 0x1Cu));
    release_refcounted(rt, ctx, word(rt, self + 0x14u));
    release_refcounted(rt, ctx, word(rt, self + 0x0Cu));
    release_refcounted(rt, ctx, word(rt, self + 0x04u));
    inner = word(rt, self + 4u);
    call_set(rt, ctx, 0x08B34888u, {inner});
    if (word(rt, inner + 0x2Cu) == 0u) {
        call_set(rt, ctx, 0x08B34B24u, {inner});
        const u32 owner = word(rt, inner + 0x38u);
        if (owner != 0u) {
            call_virtual(rt, ctx, owner, 0u, {owner, word(rt, inner + 0x34u)});
            put(rt, inner + 0x38u, 0u);
            put(rt, inner + 0x34u, 0u);
        }
        call_set(rt, ctx, 0x08B28BE0u, {inner});
        call_set(rt, ctx, 0x08B64654u, {inner});
    } else {
        put(rt, inner + 0x2Cu, word(rt, inner + 0x2Cu) - 1u);
        u32 first = 0u;
        u32 second = 0u;
        if (word(rt, inner + 0x2Cu) == 0u) {
            const u32 pair = word(rt, inner + 0x34u);
            if (pair != 0u) {
                second = word(rt, inner + 0x38u);
                first = pair;
                put(rt, inner + 0x34u, 0u);
                put(rt, inner + 0x38u, 0u);
            }
            if (byte_u(rt, inner + 0x30u) != 0u) call_set(rt, ctx, 0x08B34C1Cu, {inner});
        }
        call_set(rt, ctx, 0x08B34B24u, {inner});
        if (first != 0u) call_virtual(rt, ctx, first, 8u, {first});
        if (second != 0u) call_virtual(rt, ctx, second, 0u, {second, first});
    }
    tail_call(ctx, 0x08B64654u, {self});
}


// --- 0x0884B478 (a0 = a string destination, a1 = an object, a2 = a count, a3 = an argument handed to 0x08A98674 / 0x08847008)
// ---
// Count > 0: 0x08A98674(sp + 0x20, a3) builds a holder; six virtual getters (slots +0, +4, +8, +0xC, +0x10, +0x14 of the
// object's field +0x14) are read (each null one reported through 0x08A5BB7C(0x08C9CB80) and then dereferenced anyway, as the
// original), 0x08847008(sp + 0x1C, a1) / 0x08846E50 turn a1 into a handle, and the six values are handed to the setters
// 0x088D4E68 / 0x088D4EE4 / 0x088D4F48 (index 0 for the first three, 1 for the last three). Both holders are released.
// Count <= 0: the handle comes from 0x08847008(sp + 0x18, a1) / 0x08846E50, the six values from 0x088D4E4C / 0x088D4EC8 /
// 0x088D4F2C (index 0, then 1), 0x08A98C1C(sp + 0x20, 6) builds the entry table, and the six strings of its field +0x14 are
// assigned from the temporaries at sp + 0x14 down to sp (a destination equal to its temporary is skipped), each converted by
// 0x08A85B1C and released by 0x08A5B9EC; a0 then receives the table's own string.

// --- 0x08B02938 (a0 = a container of 0xF0-byte elements, a1 = the element to copy in; v0 = the element handled, or 0) ---
// The halfword at +0xC is the selector. -1 appends: the element goes to the end pointer at +4 when it differs from the limit at
// +8 (a null end stores the literal size 0xF0 as the new end, as the original does), otherwise 0x08C48488(container, end,
// value) grows the vector. Any other value copies the element into the slot at *(*(container + 0x14)) + selector * 0xF0 (a
// negative selector leaves the slot at 0 and 0x08C48120(container + 0x0C, sp + 0x14) is given a zero slot; the two words it
// reads from sp + 0x44 and sp + 0x34 are stack garbage the original copies in, reproduced from the same offsets). The shared
// end stores the old selector at element + 0xE8, computes the element's index (the `>> 4` times 0xEEEEEEEF, 15's inverse
// modulo 2^32, that the asm's `mult`/`mflo` performs), writes it through the halfwords at container + 0x1C / + 0x1E and bumps
// the count at +0x20, and when bit 7 of the value's +0xE2 is clear pushes the index into the 2-byte vector at +0x2C
// (0x08C47EA4 grows it; a null end stores 2 as the new end without the store).

// --- 0x08837DB0 (a0 = an object, a1 = a holder, a2 = a parameter): a0's virtual slot +0x10 answers an object whose field +4
// holds a container of 0x10-byte elements; for each element, the halfword at its +0 is converted to a string (0x08A85B1C) and
// handed to the holder's virtual slot 0x9C (slot(sp + 0x2C, holder, the string), the string then released by 0x08A5B9EC), and
// the holder's answer at *(sp + 0x2C) is converted per 0x1C-byte sub-element of the element's +4 range: 0x088374A8 of the
// sub-element's word +0 goes through 0x08B85EB8 / 0x08A6D2D4 and the holder's slot 0x9C writes a holder at sp + 0x30, whose
// slot 0x3C supplies the bytes stored at +0 of the 2-byte entries of the sub-element's +4 and +0x10 ranges (the second pass
// converts the constant 0x08C9BB38 into a second string at sp + 4, the third 0x08C9BB40 into one at sp + 3). The three
// conversion temporaries (sp + 0x20, sp + 0x18, sp + 0xC) are released through 0x08B60804 / 0x08B8542C unless their buffer is
// 0x08D74FD0, and the holders (sp + 0x2C, sp + 0x38, sp + 0x34) through 0x08A5B9EC. The strided cursors live in C++ locals:
// the stack words at sp + 0x40 / 0x44 / 0x48 / 0x4C hold only this function's own cursors, which no callee sees.
void release_conversion(Runtime &rt, AllegrexContext &ctx, u32 slot, u32 flag_offset) {
    const u32 buffer = word(rt, slot);
    if (buffer - 0xCu == 0x08D74FD0u) return;
    if (static_cast<s32>(call_set(rt, ctx, 0x08B60804u, {buffer - 4u, 0xFFFFFFFFu})) > 0) return;
    call_set(rt, ctx, 0x08B8542Cu, {buffer - 0xCu, slot + flag_offset});
}

// The holder's virtual slot 0x9C (a0 = out, a1 = the holder, a2 = the string).
u32 call_holder_slot(Runtime &rt, AllegrexContext &ctx, u32 holder, u32 out, u32 first, u32 second) {
    const u32 table = word(rt, holder);
    const u32 slot = word(rt, table + 0x9Cu);
    ctx.gpr[3] = table;
    ctx.gpr[2] = slot;
    return call_set(rt, ctx, slot, {out, first, second});
}


// --- 0x08838380 (a0 = an object, a1 = a query object, a2 = a query argument; v0 = a0) ---
// a1's virtual slot 0x14 answers an object (a0 = a1, a1 = a2) whose field +4 is a container of 0x10-byte elements; a0 is first
// passed to 0x08A813F4. Per element: 0x08A813F4(sp + 0x34), then per 0x1C-byte sub-element 0x08A813F4(sp + 0x38) and
// (sp + 0x3C), the holder at sp + 0x38 reports through 0x08A5BB7C(0x08C9BB48) when null and its virtual slot 0xA0 is called as
// (holder, string, out): 0x08B85EB8 / 0x08A6D2D4 build a string from the constant 0x08C9BB38 (out sp + 0x3C), then for each
// 2-byte entry of the sub-element's +4 range the bytes at +1 and +0 become two strings handed to the same slot (out sp + 0x24,
// the second string's temporary), released by 0x08A5B9EC; then the same with the constant 0x08C9BB40 (out sp + 0x3C) over the
// +0x10 range (temporaries sp + 0x18 and sp + 0x14); then the sub-element's word +0 through 0x088374A8, whose answer becomes
// the string (out sp + 0x38) of the holder at sp + 0x34. Each conversion temporary (sp + 0x2C, sp + 0x1C, sp + 0xC) is released
// through 0x08B60804 / 0x08B8542C unless its buffer is 0x08D74FD0. The element's own halfword ends up as a string handed to the
// slot 0xA0 of the holder at *a0, out sp + 0x34, both then released by 0x08A5B9EC.
u32 call_holder_out(Runtime &rt, AllegrexContext &ctx, u32 holder, u32 string, u32 out) {
    const u32 table = word(rt, holder);
    const u32 slot = word(rt, table + 0xA0u);
    ctx.gpr[3] = table;
    ctx.gpr[2] = slot;
    return call_set(rt, ctx, slot, {holder, string, out});
}
void report_null_holder(Runtime &rt, AllegrexContext &ctx) { call_set(rt, ctx, 0x08A5BB7Cu, {0x08C9BB48u}); }
// An operand of the two 0xA0 slot calls whose string is two bytes of a 2-byte entry.
void convert_entry_pair(Runtime &rt, AllegrexContext &ctx, u32 entry, u32 holder, u32 first_slot, u32 second_slot,
                        u32 out) {
    const u32 high = byte_u(rt, entry + 1u);
    const u32 low = byte_u(rt, entry);
    if (holder == 0u) report_null_holder(rt, ctx);
    const u32 table = word(rt, holder);
    const u32 slot = word(rt, table + 0xA0u);
    ctx.gpr[3] = table;
    ctx.gpr[2] = slot;
    call_set(rt, ctx, 0x08A85B1Cu, {first_slot, high});
    call_set(rt, ctx, 0x08A85B1Cu, {second_slot, low});
    call_set(rt, ctx, slot, {holder, first_slot, out});
    call_set(rt, ctx, 0x08A5B9ECu, {second_slot});
    call_set(rt, ctx, 0x08A5B9ECu, {first_slot});
}


} // namespace
} // namespace new_batch_main_40
} // namespace gt::game

#define NEW40(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_40::name, gt::ReturnKind::kind)

// ===== merged from draft batch 46 (mergedrafts.sh) =====
// Main-session batch 46: six of the ten functions the recompiler emitted for this batch; the other four (0x0890F1C0,
// 0x08BC728C, 0x08BE476C and 0x08B07630) already have bodies in hot_batch_117.cpp, hot_batch_118.cpp and
// hot_batch_319.cpp, so they are not written again here.
// Written by hand as structured C from `tools.disasm`. No game names: the strings and tables they read are unnamed.
// Audit verdicts: `tools.sp_loads` lists 12 loads, all modelled -- the seven of func_089FA424 are the frame words a
// callee stored (the element pointers at +0x14/+0x10/+0x18/+0x8/+0x4, read back after each virtual call), the two of
// func_08A1E4B4 are the +0x14 and +0x10 slots func_08A1D50C and the string conversion fill, and the three of
// func_08AEC8C0 are the `sw v0,0x0(sp)` / `lw s0,0x0(sp)` spill of the loop's `entry` local. `tools.arg_reads` lists
// three calls (func_08AD83B8, func_08AD8464, func_08C46D74), all variadic loggers that save a0-a3 and t0-t3 to a
// register-save area; the original call sites set the same registers as the C++ (the one report that needs t1/t2, the
// 0x704 one, sets them), so the unused saved registers are harmless.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_46 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

inline void take(AllegrexContext &ctx, const GuestResult &result) {
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}
// A guest call whose result stays in the registers like the original's: v0 / v1 / f0 of the callee are what the next
// instruction sees.
inline GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments,
                             std::initializer_list<float> float_arguments) {
    const GuestResult result = call_guest(rt, ctx, address, arguments, float_arguments);
    take(ctx, result);
    return result;
}
// A guest call with the argument registers set like the original sets them before the jal (a0-a3, t0-t3 in order): what
// the callee does not take stays as the caller had it.
inline u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, address, arguments, {}).v0;
}
// The same with float arguments in f12-f15.
inline GuestResult call_setf(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments,
                             std::initializer_list<float> float_arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    unsigned freg = 12u;
    for (const float argument : float_arguments) {
        if (freg <= 15u) ctx.fpr[freg++] = argument;
    }
    return call_keep(rt, ctx, address, arguments, float_arguments);
}
// A virtual call `object->slot(...)`: `lw v1, 0(object); lw v0, slot(v1); jalr v0`, both registers set like the original
// sets them.
inline u32 call_virtual_at(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments) {
    ctx.gpr[3] = word(rt, object);
    ctx.gpr[2] = word(rt, ctx.gpr[3] + slot);
    return call_set(rt, ctx, ctx.gpr[2], arguments);
}
inline u32 byte_u(Runtime &rt, u32 address) { return rt.memory().load8(address); }
inline u32 half_u(Runtime &rt, u32 address) { return rt.memory().load16(address); }
inline void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
inline void put16(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }
inline s32 signed_of(u32 value) { return static_cast<s32>(value); }
inline s32 signed_byte(Runtime &rt, u32 address) { return static_cast<std::int8_t>(rt.memory().load8(address)); }
inline s32 signed_half(Runtime &rt, u32 address) { return static_cast<std::int16_t>(rt.memory().load16(address)); }
inline float as_float(u32 bits) { return std::bit_cast<float>(bits); }
// The low 32 bits of a 32 x 32 product (`mult` / `mflo`), the same modulo 2^32 for signed and unsigned operands.
inline u32 low_product(u32 a, u32 b) { return a * b; }
// `sra`: the arithmetic right shift the asm uses for pointer differences (gcc and clang shift a signed value so).
inline u32 sra32(u32 value, unsigned shift) { return static_cast<u32>(signed_of(value) >> shift); }

// The FPU's add / subtract / divide: the results that are NaN only because an infinity met one (inf - inf, inf / inf,
// 0 / 0) are the PSP's default NaN (0x7FC00000), not the host's (0xFFC00000, as in `psp_mul`).
inline float psp_add(float a, float b) {
    if (std::isinf(a) && std::isinf(b) && std::signbit(a) != std::signbit(b)) return std::bit_cast<float>(0x7FC00000u);
    return a + b;
}
inline float psp_sub(float a, float b) {
    if (std::isinf(a) && std::isinf(b) && std::signbit(a) == std::signbit(b)) return std::bit_cast<float>(0x7FC00000u);
    return a - b;
}
inline float psp_div(float a, float b) {
    if ((a == 0.0f && b == 0.0f) || (std::isinf(a) && std::isinf(b))) return std::bit_cast<float>(0x7FC00000u);
    return a / b;
}

// A guest function called with a float argument in f12 (and f13) and a float result.
inline float call_float(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments,
                        std::initializer_list<float> float_arguments) {
    return call_setf(rt, ctx, address, arguments, float_arguments).f0;
}

// The reference-count steps of a shared object (`ll/sc` on a word of guest memory; single-threaded here, the host never
// preempts inside one). The decrement leaves a0 = the old value, v1 = the word's address and v0 = 1 (the successful `sc`);
// it answers true when the old value was 1.
inline bool count_down(Runtime &rt, AllegrexContext &ctx, u32 address) {
    const u32 old = word(rt, address);
    ctx.gpr[3] = address;
    ctx.gpr[4] = old;
    ctx.gpr[2] = 1u;
    put(rt, address, old - 1u);
    return old == 1u;
}
inline void count_up(Runtime &rt, AllegrexContext &ctx, u32 address) {
    put(rt, address, word(rt, address) + 1u);
    ctx.gpr[3] = address;
    ctx.gpr[2] = 1u;
}
// Releases one use of a shared control block: the use count (+4) down; when that was the last use the virtual slot 8 runs,
// then the weak count (+8) down and, when that was the last one, slot 0xC (a0 = the block for both).
inline void release_shared(Runtime &rt, AllegrexContext &ctx, u32 block) {
    if (block == 0u) return;
    if (!count_down(rt, ctx, block + 4u)) return;
    call_virtual_at(rt, ctx, block, 8u, {block});
    if (count_down(rt, ctx, block + 8u)) call_virtual_at(rt, ctx, block, 0xCu, {block});
}

// The disk-table loader's globals: 0x60B0-byte entries at +0x478, their count at +0x47C, the directory descriptor at
// +0x474, the two path words at +0x46C / +0x470, the ready flag at +0x464 (evidence: func_08AEC8C0's stores).
constexpr u32 kTable = 0x08D41AD0u;
constexpr u32 kEntryStride = 0x60B0u;
// The debug-flag word and the debug context the failure paths log through.
constexpr u32 kDebugFlags = 0x08CDFB3Cu;
constexpr u32 kDebugContext = 0x08CDFB40u;
constexpr u32 kDebugFile = 0x08C91F50u;
// Descriptor close / open / ioctl helpers of the file library the loader uses.
constexpr u32 kCloseA = 0x08C7AAA0u;
constexpr u32 kCloseB = 0x08C7A9E0u;

// func_08AEC8C0(count, first, second) -> 1, or 0 when any step fails.
// Clears the directory descriptor slot of the disk table (kTable + 0x474 = -1). When neither argument is 2,
// func_08C7AB20(first, second) is checked (a negative answer is a failure; with bit 2 of the debug flags set,
// func_08AD8464(0x08C9210C, first, second) runs instead). The table then gets first (+0x480), second (+0x484),
// count (+0x47C) and count x 0x60B0 bytes from func_08AD84B4(bytes, 1) (+0x478). Every entry is opened: the first
// descriptor, func_08C7A998(0x08C92164, 0, 0, 1, 0), at +0x18; the second, 0x08C92178 with a2 = 1, at +0x1C; the device,
// func_08C7AA18(0x08C92154, 0x08AED0AC, table word +0x46C, table word +0x470, 0, 0), at +0x14, and the word at frame +0 is
// handed to func_08C7A9D0(device, 4, &word). An entry starts with +4 = its index, +0x10 = 1, +0x2C / +0x18 / +0x1C /
// +0x14 = -1 and is marked complete (+0) once all four steps worked. The directory descriptor comes from
// func_08C7A998(0x08C9213C, 0, 1, 1, 0) and goes to +0x474. Each failure logs through func_08AD83B8 when bit 0 of the
// debug flags is set (context from 0x08CDFB40, file 0x08C91F50, the site's line and expression): the three descriptors
// of the entry are closed (func_08C7AAA0 for +0x14, func_08C7A9E0 for +0x1C and +0x18) and then every complete entry is
// closed, the table freed (func_08AD85C8) and the directory descriptor closed. A table that could not be allocated
// leaves the count words zero. The ready flag kTable + 0x464 = 1 on success.

// func_08B07ACC(self, record, list) -> the last func_08B05D24 result.
// Builds the element list of self: scale = 1.0 / f12 (f21), step = scale x self+0x4C (f20), the count limit
// ((self+4 - self) >> 4) x 0xB6DB6DB7 - 6. self+0x34 / +0x38 / +0x3C are cleared and the record's first table entry,
// word(record) + (short)list[0] x 0xF0, walks the chain: while the entry is non-zero and its short at +0xEC is
// non-negative, bit 2 of the half at +0xE2 is cleared, func_08B05788(self, entry, index) gives the writer and the
// chain of children word(record+0x44) + short[entry+0xEC] x 8 is walked. A child's short at +4 indexes
// word(record+0x60) + that x 84; each element (while non-zero) takes its target from the child's short at +2: a
// non-negative one is the table entry word(record) + it x 0xF0, func_08B05788(self, entry, it) runs and then, by the
// byte at element+0x50, the element is written by func_08B06C10 (4) or func_08B07048 (5) or func_08B07630 (the rest);
// a negative one is written by func_08B063FC (byte 4) or func_08B066B8 (the rest). All of them get
// (accumulator, word(self+0xC), element, entry) plus f12 = step and f13 = self+0x54 (byte 4) or self+0x50, and t1 as the
// table entry (non-negative target) or f12's t0 as the writer (negative target). The answer goes into the half at the
// exported pointer +2 and the element's index (difference x 0x3CF3CF3D) into the half at +0, the accumulator moves
// result x 112 bytes on and the exported pointer 4 bytes; self+0x38 counts up and self+0x3C takes result. When that
// sum reaches the limit, or the count reaches self+0x30, func_08B05D24(self, record, scale) runs, the exported
// pointers are reloaded from self+0xC / self+0x18, the counters are cleared and the writer is remade. The element
// chain continues at its short +0x52 and the child chain at its short +6. An entry whose short +0xEC is negative is
// skipped. After the entry is done, func_08C46D74(entry, frame + 0x60, self) gives a short: a negative one ends the
// walk, else the next entry is word(record) + it x 0xF0. Finally func_08B05D24(self, record, scale) runs once more.

// func_089C2554(self, argument) -> 1, or the inner flag.
// Unless bit 19 of self+0x60 is set: f20 = float(self+0xCC) + func_089A8E8C(argument), f21 = 1.0, f22 = 0.0, and
// float(self+0xCC) = f20. Then while 0 < float(self+0xCC): it steps down by 1/60 (0x3C888889) and, by the byte at
// self+0xC8 being set, the direction between self+0x90 and self+0x80 (byte self+0xCA set: the four differences
// self+0x90 - self+0x80 go to frame + 0x30 and func_089C2024(self+0xB0, self+0x90, frame + 0x30) runs; otherwise
// func_089C1F00(self+0xB0, self+0x90)); then func_089C1FDC(self+0xC0, self+0xA0, f12, f13) with f13 = float(self+0xC4)
// and f12 = float(self+0xA0) - 1 (byte set; a1 = self+0xA0) or float(self+0xC4) (byte clear). When all four floats of
// self+0xB0 equal those of self+0x90 and self+0xC0 equals self+0xA0 the inner flag is set. With the byte at self+0xC8
// clear instead: the differences self+0x80 - self+0x90 go to frame + 0x20 and func_089C2024(self+0xB0, self+0x80,
// frame + 0x20) runs (otherwise func_089C1F00(self+0xB0, self+0x80)), then func_089C1FDC(self+0xC0, vector, f12, f13)
// with the vector {1.0} at frame + 4 (byte set: f12 = 1 - float(self+0xA0), f13 = float(self+0xC4)) or at frame + 0
// (f12 = float(self+0xC4)); four equal floats and self+0xC0 == 1.0 set the inner flag. After the loop
// float(self+0xCC) = 0; with the inner flag set and byte self+0xC9 clear the flag stays, byte self+0xC9 set and
// self+0xCB clear runs virtual slot 0x19C of self, otherwise func_08A0F16C(self) and the flag clears. With bit 18 of
// self+0x60 set: a vector of four floats (self+0xB0 copied when float(self+0xC0) == 1.0, else func_089B30A8(frame + 0x40,
// self+0xB0)) is compared with the four floats at self+0xD0; when they differ it is stored there and handed as four
// pointers to func_0896A9C4(self->+0x78, ...); the answer is the inner flag. Without bit 18 the answer is 1.

// func_08B79074(self, request) -> bytes not accepted (0 or -1).
// A put-area copy in the style of libstdc++'s xsputn: request word +8 is the byte count and word +0 points at an array
// of 8-byte {data, length} entries; self holds the put pointer at +0, the area's start at +8, flags (halfword) at +0xC,
// the area's end at +0x10, a word at +0x14 and a writer {+0x1C object, +0x24 function} (evidence: the code below).
// 0 for an empty request. Without flag 8, or with no area end, func_08B804B0(self) is asked first; a non-zero answer
// fails. Three paths, selected by the flags: bit 2 set walks the entries and writes each one through the writer, at most
// 0x400 bytes a call (a non-positive answer fails); bit 0 clear takes the insertion path (below); else the plain path:
// for each entry, the chunk is up to and including its first newline (func_08B79998(data, 0xA, length)) or length + 1,
// the wanted count the larger of that and the entry's length. With the put pointer past the area's end (an inverted
// area) it first copies area start + self+0x14 bytes of the entry and flushes; then, when the wanted count is under
// self+0x14, the entry's wanted bytes go to the put pointer, otherwise the writer takes them. A chunk that empties its
// run flushes the area (func_08B7807C; a non-zero answer sets flag 0x40 and returns -1). Every copy subtracts from the
// request's count (0 ends the loop, returning 0), moves the entry and, once the entry is used up, fetches the next. The
// insertion path: through the writer when put starts before the area end and the entry has more than the area holds;
// else it copies self+8 (the free run) bytes of the entry, or, when the entry is shorter, min(entry, free) bytes, after
// growing the area when flag 0x80 is set (func_08B796C4() the offset between put and the end, func_08B35EB8(buffer, end,
// offset + count) the new area; a zero answer fails) with put, end and the +0x14 word updated; otherwise, when the put
// pointer has not passed the area's start, the whole entry goes to the area when it fits under self+0x14 and through the
// writer otherwise.

// Releases the shared string whose data pointer sits at `slot` (the libstdc++ copy-on-write layout: its count at -4, the
// 0xC-byte rep before it): unless the rep is `empty`, func_08B60804(&count, -1) steps the count and `release`(rep, frame)
// frees it when the old count was not positive.
inline void release_string(Runtime &rt, AllegrexContext &ctx, u32 slot, u32 empty, u32 release, u32 frame_base) {
    const u32 text = word(rt, slot);
    const u32 rep = text - 0xCu;
    ctx.gpr[4] = text - 4u;
    ctx.gpr[5] = 0xFFFFFFFFu;
    if (rep == empty) return;
    if (signed_of(call_set(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) > 0) return;
    call_set(rt, ctx, release, {rep, frame_base});
}

// func_089FA424(self, holder) -> self.
// holder's word is the source object (checked against 0x08CA8610 by func_08A5BB7C). Its virtual slot 0x84 fills the
// temporary at frame+0x14 with an element, and that element's slot 0x78 is asked for a count; the temporary is
// destroyed (func_08A5B9EC). With a count of 0 the four floats at frame+0x60 (started as 1.0, word +0x10 = -1) come
// from elements 0..3 of the same source: slot 0x84 into frame+0x10, the element's slot 0x3C gives a value, 0 below zero
// becomes 0.0, 0x100 and above 255.0, and that over 255.0 is the float; then func_089F9D80(self, frame + 0x60).
// Otherwise an 0x80-byte area from func_08B35840(0x10, 0x80) (frame+0x60 begin, +0x64 end, +0x68 capacity) is set up by
// func_08BE6028(area, 4, frame+0x20 {1.0, 1.0, 1.0, 1.0, -1}, frame+2) and four 0x20-byte records are filled from
// elements 0..3 of the source (slot 0x84, then the element's slot 0x7C decides): 1 copies the element's slot 0xC string
// (a value object built by func_08A0B0CC(frame+0x40, string), assigned by func_089641C4(record, value), record+0x10 = the
// value's word +0x10, the string released like a copy-on-write string, the element's temporary destroyed); 4 fills the
// record's four floats like the single vector above. The record loop's temporary is destroyed after each record. Then
// func_089FA398(self, frame + 0x60), func_08BE5888(area begin, area end, frame + 0), and the area freed
// (func_08B35254) when non-zero.

// func_08A1E4B4(destination, result, second, mode, container) -> the destroy's v0.
// Builds the object at frame+0x18 (func_08A98C1C(frame + 0x18, 2)) and, with mode under 4, returns a string object made
// by func_08A85B1C(frame + 4, 0xD): assigned to *result when result is not that temporary (func_08A5BAD8) and destroyed
// (func_08A5B9EC); the object at frame+0x18 is destroyed too.
// Otherwise container's words 0..2 are objects whose virtual slot 0xC gives the strings at frame+0x1C, +0x20 and +0x24,
// word 3's slot 0x3C a value (the flag at frame+0x50: non-zero), and word 4's slots 0xDC (a1 = 0) and 0xD8 the words at
// frame+0x3C and +0x40; each is checked against 0x08CAA324 (func_08A5BB7C). A record at frame+0x30 takes the three
// strings and those two words. With mode 6 and word 4 of the container non-zero: its slot 0x7C gives a count n,
// (n + 1) x 0x14 bytes come from func_08B6461C, and for each of the n elements (slot 0x84, then slot 0xC's string) the
// 0x14-byte text is copied by func_08B7C830 into the array (the string released like a copy-on-write one) and the element
// temporary destroyed; byte n x 0x14 of the array is cleared. Then func_08A1CECC(frame + 0x54, destination,
// frame + 0x30, array, frame + 0x28 = 0, the flag), the array freed (func_08B64654) and the result's two strings (the
// pair at word(frame + 0x18) + 0x14) taken from func_08A85B1C copies of the call's two answers (assigned and the
// temporaries destroyed), the object assigned to *result, the three strings released and the object destroyed.
void func_08A1E4B4(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = ctx.gpr[4];
    const u32 result = ctx.gpr[5];
    const u32 mode = ctx.gpr[7];
    const u32 container = ctx.gpr[8];
    GuestFrame frame(ctx, 0x90u);
    call_set(rt, ctx, 0x08A98C1Cu, {frame.at(0x18u), 2u});
    const auto check = [&](u32 object) {
        if (object == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CAA324u});
    };
    if (signed_of(mode) < 4) {
        const u32 simple = frame.at(4u);
        call_set(rt, ctx, 0x08A85B1Cu, {simple, 0xDu});
        if (result != simple) call_set(rt, ctx, 0x08A5BAD8u, {result, word(rt, simple)});
        call_set(rt, ctx, 0x08A5B9ECu, {simple});
        call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0x18u)});
        return;
    }
    const u32 temporary = frame.at(0x14u);
    call_set(rt, ctx, 0x08A1D50Cu, {temporary, frame.at(4u)});
    const u32 inner = word(rt, temporary);
    if (inner == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CAA370u});
    const u32 answer = call_set(rt, ctx, 0x08A1CB14u, {inner});
    call_set(rt, ctx, 0x08A5B9ECu, {temporary});
    put(rt, frame.at(0x54u), answer);
    // container's elements 0..2 give the three strings of the record at frame+0x30.
    const auto text_of = [&](u32 index, u32 slot) {
        const u32 source = word(rt, container + index * 4u);
        check(source);
        call_virtual_at(rt, ctx, source, 0xCu, {slot});
    };
    text_of(0u, frame.at(0x1Cu));
    text_of(1u, frame.at(0x20u));
    text_of(2u, frame.at(0x24u));
    const u32 third = word(rt, container + 0xCu);
    check(third);
    const u32 flag = call_virtual_at(rt, ctx, third, 0x3Cu, {third}) != 0u ? 1u : 0u;
    const u32 fourth = word(rt, container + 0x10u);
    check(fourth);
    const u32 first_word = call_virtual_at(rt, ctx, fourth, 0xDCu, {fourth, 0u});
    const u32 second_word = call_virtual_at(rt, ctx, fourth, 0xD8u, {fourth});
    put(rt, frame.at(0x30u), word(rt, frame.at(0x1Cu)));
    put(rt, frame.at(0x34u), word(rt, frame.at(0x20u)));
    put(rt, frame.at(0x38u), word(rt, frame.at(0x24u)));
    put(rt, frame.at(0x3Cu), first_word);
    put(rt, frame.at(0x40u), second_word);
    put(rt, frame.at(0x50u), flag);
    u32 array = 0u;
    if (mode == 6u) {
        const u32 list = container + 0x14u;
        const u32 source = word(rt, list);
        if (source != 0u) {
            const u32 count = call_virtual_at(rt, ctx, source, 0x7Cu, {source});
            array = call_set(rt, ctx, 0x08B6461Cu, {(count + 1u) * 0x14u});
            u32 write = array;
            for (u32 i = 0; i != count; ++i) {
                const u32 element = word(rt, list);
                check(element);
                call_virtual_at(rt, ctx, element, 0x84u, {frame.at(0x10u), element, i});
                const u32 text = word(rt, frame.at(0x10u));
                check(text);
                call_virtual_at(rt, ctx, text, 0xCu, {frame.at(0x2Cu)});
                call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0x10u)});
                call_set(rt, ctx, 0x08B7C830u, {write, word(rt, frame.at(0x2Cu)), 0x14u});
                write += 0x14u;
                release_string(rt, ctx, frame.at(0x2Cu), 0x08D74FD0u, 0x08B8542Cu, frame.at(3u));
            }
            put8(rt, array + count * 0x14u, 0u);
        }
    }
    put(rt, frame.at(0x28u), 0u);
    const u32 produced = call_set(rt, ctx, 0x08A1CECCu,
                                  {word(rt, frame.at(0x54u)), destination, frame.at(0x30u), array, frame.at(0x28u),
                                   word(rt, frame.at(0x50u))});
    call_set(rt, ctx, 0x08B64654u, {array});
    const u32 pair = word(rt, word(rt, frame.at(0x18u)) + 0x14u);
    const u32 first_temporary = frame.at(0xCu);
    call_set(rt, ctx, 0x08A85B1Cu, {first_temporary, produced});
    if (pair != first_temporary) call_set(rt, ctx, 0x08A5BAD8u, {pair, word(rt, first_temporary)});
    call_set(rt, ctx, 0x08A5B9ECu, {first_temporary});
    const u32 second = word(rt, word(rt, frame.at(0x18u)) + 0x14u) + 4u;
    const u32 second_temporary = frame.at(8u);
    call_set(rt, ctx, 0x08A85B1Cu, {second_temporary, word(rt, frame.at(0x28u))});
    if (second != second_temporary) call_set(rt, ctx, 0x08A5BAD8u, {second, word(rt, second_temporary)});
    call_set(rt, ctx, 0x08A5B9ECu, {second_temporary});
    if (result != frame.at(0x18u)) call_set(rt, ctx, 0x08A5BAD8u, {result, word(rt, frame.at(0x18u))});
    release_string(rt, ctx, frame.at(0x24u), 0x08D74FD0u, 0x08B8542Cu, frame.at(2u));
    release_string(rt, ctx, frame.at(0x20u), 0x08D74FD0u, 0x08B8542Cu, frame.at(1u));
    release_string(rt, ctx, frame.at(0x1Cu), 0x08D74FD0u, 0x08B8542Cu, frame.at(0u));
    call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0x18u)});
}

} // namespace
} // namespace new_batch_main_46
} // namespace gt::game

#define MAIN46(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_46::name, gt::ReturnKind::kind)
MAIN46(0x08A1E4B4u, func_08A1E4B4, Word);
