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
namespace new_batch_main_39_f20 {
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

// 0x08880D70 (self = a0, arg = a1): the refcounted reset of the holder at self. self[0] is its state: 2 runs the whole
// pass (state becomes 1), 1 runs the shorter one, anything else answers 0. The short one releases and rebuilds the
// object at self[0x30] through func_088FC080 / func_088FC1B4, drops the slot at self[0x38]'s bit 0 and answers 1.
// The long one builds two {pointer, control block} pairs in the frame with func_08963418 (from {0x00800000, 0x000F0000}),
// assigns them into self+0xC..+0x18 with the shared-pointer semantics (use count up, old block released), releases the
// two temporaries, allocates a 0x18-byte object (vtable 0x08CC4200, its two members 0x08CC4250 / 0x08CC4264) and a
// 0x10-byte control block (vtable 0x08CC13A8, counts 1/1, the object at +0xC) linked by func_08B8E380, moves the pair into
// self+0x30/+0x34 (releasing the previous block) and calls func_088FD508(self[0x30], self+0xC, self+0x20); a non-zero
// answer leaves v0 = 0 and clears self[0], otherwise func_0886BAF8(arg) runs. v0 = 0 on every path but the short one's 1.
void func_08880D70(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 arg = ctx.gpr[5];
    GuestFrame frame(ctx, 0x40u);
    const s32 state = static_cast<s32>(word(rt, self));
    if (state <= 0) {
        ctx.gpr[2] = 0u;
        return;
    }
    if (state < 2) {
        const u32 owner = word(rt, self + 0x30u);
        if (owner == 0u) {
            ctx.gpr[2] = 0u;
            return;
        }
        if (call(rt, ctx, 0x088FC080u, {owner}) == 0u) {
            ctx.gpr[2] = 0u;
            return;
        }
        const u32 found = call(rt, ctx, 0x0886AFA8u, {arg});
        const u32 level = call(rt, ctx, 0x088FC1B4u, {word(rt, self + 0x30u)});
        (void)call(rt, ctx, 0x0887CC34u, {found, level});
        const u32 flags = word(rt, self + 0x38u) | 1u;
        put(rt, self, 0u);
        put(rt, self + 0x38u, flags);
        (void)call(rt, ctx, 0x0886BAF8u, {arg});
        ctx.gpr[2] = 1u;
        return;
    }
    // 0x08880DB4: `sw v1, 0(a0)` sits in the delay slot of the `bne`, so self[0] = state - 1 is stored on both paths.
    put(rt, self, static_cast<u32>(state - 1));
    if (state != 2) {
        ctx.gpr[2] = 0u;
        return;
    }
    put(rt, frame.at(8u), 0x00800000u);
    put(rt, frame.at(0xCu), 0x000F0000u);
    (void)call(rt, ctx, 0x08963418u, {frame.at(0x10u), frame.at(8u)});
    const u32 pair = self + 0xCu;
    const u32 first_block = word(rt, frame.at(0x14u));
    put(rt, pair, word(rt, frame.at(0x10u)));
    assign_block(rt, ctx, pair, first_block);
    const u32 second_block = word(rt, frame.at(0x1Cu));
    put(rt, pair + 8u, word(rt, frame.at(0x18u)));
    assign_block(rt, ctx, pair + 8u, second_block);
    // The two temporaries' own references go away.
    release_shared(rt, ctx, word(rt, frame.at(0x1Cu)));
    release_shared(rt, ctx, word(rt, frame.at(0x14u)));
    const u32 object = call(rt, ctx, 0x08B62344u, {0x18u});
    put(rt, object, 0x08CC4200u);
    put(rt, object + 0xCu, 0x08CC4264u);
    put(rt, object + 8u, 0x08CC4250u);
    put(rt, object + 4u, 0u);
    put(rt, object + 0x10u, 0u);
    put(rt, object + 0x14u, 0u);
    put(rt, frame.at(0u), object);
    const u32 control = call(rt, ctx, 0x08B62344u, {0x10u});
    put(rt, control, 0x08CC13A8u);
    put(rt, control + 4u, 1u);
    put(rt, control + 0xCu, object);
    put(rt, control + 8u, 1u);
    put(rt, frame.at(4u), control);
    (void)call(rt, ctx, 0x08B8E380u, {frame.at(4u), object, object, 1u});
    // Through the frame slots the callee of 0x08B8E380 filled in (0x08881064..0x08881088).
    const u32 previous_object = word(rt, self + 0x30u);
    const u32 previous_other = word(rt, self + 0x34u);
    const u32 built_object = word(rt, frame.at(0u));
    const u32 built_control = word(rt, frame.at(4u));
    put(rt, frame.at(0u), previous_object);
    put(rt, self + 0x34u, built_control);
    put(rt, self + 0x30u, built_object);
    put(rt, frame.at(4u), previous_other);
    release_shared(rt, ctx, previous_other);
    if (call(rt, ctx, 0x088FD508u, {word(rt, self + 0x30u), pair, self + 0x20u}) != 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    put(rt, self, 0u);
    (void)call(rt, ctx, 0x0886BAF8u, {arg});
    ctx.gpr[2] = 0u;
}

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
} // namespace new_batch_main_39_f20
} // namespace gt::game

#define MAIN39(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_39_f20::name, gt::ReturnKind::kind)
MAIN39(0x08880D70u, func_08880D70, Word);
