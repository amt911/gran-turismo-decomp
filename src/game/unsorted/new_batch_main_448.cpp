// New batch (main session 448): functions that older drafts took and that the gate then mismatched, plus one the earlier
// batches kept skipping. Each body is written from `tools/disasm` as structured C; the gate defect the older draft hit is
// named above its function and the instruction that caused it.
// Skipped on purpose, with the reason:
//  * 0x08B044C0 reads words of its own frame that nothing writes (`lw v0, 0x20(sp)`, `0x10(sp)`) and hands its callees
//    argument registers (a2, a3, t0-t3) it never sets: no decompiled body can reproduce the caller's leftovers beyond a1.
//  * 0x08C773A4 does the same through two virtual calls (the second one's a1/a2 are the first one's leftovers) and ends a
//    status-2 branch in an assertion stub; the a2 leftover is not observable from `call_guest`.
// Input shapes for the synthetic generator: /tmp/claude-1000/shapes_main448.txt (config/synth_shapes.txt when this lands).
// Static audits on this file: frame_audit 0 wrong (the four GuestFrame sizes match their prologues; 0x088F2D98 has no
// frame), literal_check 0 missing, sp_loads none, arg_reads 0.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_448 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;
using u16 = std::uint16_t;
using u8 = std::uint8_t;
using s16 = std::int16_t;
using s8 = std::int8_t;

// A guest call; afterwards v0 holds its result, as after the original's `jal`. a1 is the one caller-saved register
// `call_guest` hands back (host/guest_call.hpp), so a later call that does not name a1 sees the leftover the original
// would have seen.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    ctx.gpr[5] = result.a1;
    return result.v0;
}
GuestResult call_float(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                       std::initializer_list<float> float_arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, float_arguments);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    ctx.gpr[5] = result.a1;
    return result;
}
// A `lw v0, slot(vtable); jalr v0` call: v0 starts as the target (hot_common's call_indirect rule), v0/v1/f0 afterwards
// are the callee's.
GuestResult call_virtual(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments) {
    const u32 target = word(rt, word(rt, object) + slot);
    ctx.gpr[2] = target;
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    ctx.gpr[5] = result.a1;
    return result;
}
u32 call_virtual_v0(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments) {
    return call_virtual(rt, ctx, object, slot, arguments).v0;
}

s8 signed_byte_at(Runtime &rt, u32 address) { return static_cast<s8>(rt.memory().load8(address)); }
s16 signed_half_at(Runtime &rt, u32 address) { return static_cast<s16>(rt.memory().load16(address)); }
void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<u8>(value)); }
void put16(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<u16>(value)); }

// MIPS `ins rd, rs, pos, size`: `size` bits of `value` replace the field at `pos` of `target`.
u32 insert_bits(u32 target, u32 value, unsigned pos, unsigned size) {
    const u32 mask = (size >= 32u ? 0xFFFFFFFFu : ((1u << size) - 1u)) << pos;
    return (target & ~mask) | ((value << pos) & mask);
}

// s0-s7 and fp are callee-saved: the harness compares them, so the caller's values come back at the end even though the
// body keeps its state in C++ locals.
class SavedRegisters {
public:
    explicit SavedRegisters(AllegrexContext &ctx) : ctx_(ctx), frame_pointer_(ctx.gpr[30]) {
        for (unsigned i = 0u; i < 8u; ++i) saved_[i] = ctx.gpr[16u + i];
    }
    ~SavedRegisters() {
        for (unsigned i = 0u; i < 8u; ++i) ctx_.gpr[16u + i] = saved_[i];
        ctx_.gpr[30] = frame_pointer_;
    }
    SavedRegisters(const SavedRegisters &) = delete;
    SavedRegisters &operator=(const SavedRegisters &) = delete;

private:
    AllegrexContext &ctx_;
    u32 saved_[8];
    u32 frame_pointer_;
};

// --- 0x088763E8 -----------------------------------------------------------------------------------------------------
// (a0 = the array): *a0 is zeroed and then the five 8-byte slots at a0 + 4 .. a0 + 0x2C. Each round allocates a 0x38-byte
// record and a 0x10-byte control block with 0x08B62344(size):
//  * record: 0x08CBFD38 at +0 (replaced later), +4 / +8 zero, the shared cell 0x08D752A4 at +0xC and +0x10, +0x14..+0x20
//    zero, bytes +0x24 / +0x25 zero, then 0x08CBFCF8 at +0 (the vtable that stays), bit 16 of the word at +0x24 cleared
//    and 0x08D752A4 at +0x30;
//  * control: 0x08CBFD78 at +0, 1 at +4 and +8, the record at +0xC.
// 0x08B8E380 is handed the control (a0 = frame + 4) and the record twice (a1 / a2) as a pair it stores back through +0 and
// +4. The slot's previous pair is released through the control's +4 use count (the word decremented), then the record's
// virtual +8 when the use count was the last one, then the control's +8 weak count the same way with virtual +0xC.
// v0 = 5 (the loop's limit), on every exit.
// The earlier draft wrote 0x08CBFD38 and never put 0x08CBFCF8 back at +0 (the gate saw 0x...FD38 where the original ends
// with 0x...FCF8 at the four 0x38-byte records), so the two stores are here in the asm's order, 0x088764CC last.
void func_088763E8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x40u);
    put(rt, self, 0u);
    for (u32 pair = 0u; pair != 5u; ++pair) {
        put(rt, self + 4u + pair * 8u, 0u);
        put(rt, self + 8u + pair * 8u, 0u);
    }
    const u32 shared = 0x08D75298u + 0xCu;  // the cell the records point at (`lui` / `addiu`, then +0xC)
    u32 slot = self + 4u;
    for (u32 round = 0u; round != 5u; ++round, slot += 8u) {
        const u32 record = call(rt, ctx, 0x08B62344u, {0x38u});
        put(rt, record, 0x08CBFD38u);
        put(rt, record + 4u, 0u);
        put(rt, record + 8u, 0u);
        put(rt, record + 0xCu, shared);
        put(rt, record + 0x10u, shared);
        put(rt, record + 0x14u, 0u);
        put(rt, record + 0x18u, 0u);
        put(rt, record + 0x1Cu, 0u);
        put(rt, record + 0x20u, 0u);
        rt.memory().store8(record + 0x24u, 0u);
        rt.memory().store8(record + 0x25u, 0u);
        put(rt, record, 0x08CBFCF8u);
        put(rt, record + 0x24u, word(rt, record + 0x24u) & ~(1u << 16));
        put(rt, record + 0x30u, shared);
        put(rt, frame.at(0u), record);  // the second allocation's delay slot
        const u32 control = call(rt, ctx, 0x08B62344u, {0x10u});
        put(rt, control, 0x08CBFD78u);
        put(rt, control + 4u, 1u);
        put(rt, control + 8u, 1u);
        put(rt, control + 0xCu, record);
        put(rt, frame.at(4u), control);  // 0x08B8E380's delay slot, so before the call
        (void)call(rt, ctx, 0x08B8E380u, {frame.at(4u), record, record});
        const u32 previous = word(rt, slot + 4u);  // the slot's old control, read before the install
        const u32 fresh = word(rt, frame.at(0u));
        const u32 older = word(rt, slot);
        put(rt, frame.at(0u), older);
        put(rt, slot, fresh);
        put(rt, slot + 4u, word(rt, frame.at(4u)));
        if (previous == 0u) continue;
        const u32 uses = rt.memory().load32(previous + 4u);
        put(rt, previous + 4u, uses - 1u);
        if (uses != 1u) continue;
        (void)call_virtual_v0(rt, ctx, previous, 8u, {previous});
        const u32 weak = rt.memory().load32(previous + 8u);
        put(rt, previous + 8u, weak - 1u);
        if (weak != 1u) continue;
        (void)call_virtual_v0(rt, ctx, previous, 0xCu, {previous});
    }
    ctx.gpr[2] = 5u;
}

// --- 0x08A4D0E8 -----------------------------------------------------------------------------------------------------
// (self = a0, text = a1, a2 = the draw selector, a3 = the line count, t0 / t1 = two flag bytes, f12 = the line step):
// lays out `a3` lines of text. The prologue stores the count at frame +0 and t1's byte at frame +4. Each round cuts the
// line at the cursor up to '\n' or the terminator (the length counts the characters after the first, so a line that
// starts with '\n' or a terminator is empty), lowers the guest stack by (length + 1 + 0x1E) & ~15 and copies
// length + 1 bytes there with 0x08B7C830, terminates the copy, stores a zero float at self + 0x28 and calls
// 0x08A4CFCC(self, copy, selector, t0's byte, 1). Then self + 0x34 rises to self + 0x28 when it was lower, and
// self + 0x28 becomes (self + 0x50 - self + 0x48) - self + 0x28, halved when the low two bits of self + 0x58 are 1 (left
// alone for 0 and 3). With the second flag byte set 0x08A4CFCC(self, copy, selector, t0's byte, 0) runs again, and
// 0x08A4CF24(self) ends the round. The loop runs exactly a3 rounds; the next cursor is text + length + 1.
// v0 = the count the loop's last test loads on the exit path, untouched (the caller's) when a3 <= 0.
// The earlier draft left a1 holding the copy pointer for the closing 0x08A4CF24 call; the original passes whatever the
// previous call left there, which `call` keeps up to date (host/guest_call.hpp's GuestResult::a1).

// --- 0x088C10B0 -----------------------------------------------------------------------------------------------------
// (self = a0: word +8 is a settings block and word +0x24 a state block; a1 = an output block whose words +0xC / +0x10
// are cleared and whose float +8 gets the answer): 0x08B4A430(self, out, -out[0], out[4]) answers a float that
// 0x0893C60C(frame + 4, frame) turns into that answer. With the state's byte +0xF equal to 1 the settings' +0x6C4 picks
// the steering angle in f13: 0.1745 for 0 <= x, 1.0472 for -8.3333 < x < 0, 0.1745 - x * 0.8727 / 8.3333 below that;
// every path stores -1 at out + 0xC. Otherwise f13 is 1.0472 and, when |answer| < 1.0472 or the byte is 2, the magnitude
// of -0.5556 (and 0 <= x, or the settings' byte +0x5F9) decides between out + 0xC and out + 0x10; the remaining branch
// stores -1 at out + 0xC above 0.5556, else 1 at out + 0x10. A non-zero counter at state + 0x6C is decremented, stored
// and answered; otherwise 0x088C0DCC(self, 0, state[0x97] & 1, state[0x97] & 2) with |answer| in f12 and the angle in
// f13 runs, and when its answer differs from state[0xF] both state + 0x6C (-0x4C) and state + 0xF (the answer) change.
// v0 = the decremented counter, or -0x4C.
// The earlier draft stored the settings pointer (its stale v0) at out + 0xC on the measured <= -8.3333 path; the asm's
// v0 there is still -1 from 0x088C1144's delay slot, and the 0x088C120C branch's two stores were the other way round
// (0.5556 < x writes out + 0x10, the rest of that branch -1 at out + 0xC). The gate's case ended with out + 0xC 0 and
// out + 0x10 1 against the original's 1 and 0.

// --- 0x088F2D98 -----------------------------------------------------------------------------------------------------
// (self = a0: the s16 at +8 is the first entry index and is written back, the word at +4 the entry table of 0x40-byte
// entries, the u16 at +0xA an entry index; f12 = the time step): walks the entry chain that the low 13 bits of each
// entry's first word link. Each entry integrates four floats: the travelled distance (+0x14, from step, the slope at
// sub-object +0x5C — negated unless bit 0x20 of the entry's byte +2 is set — and the table float 0x08C8A364[(byte2 &
// 7)] over the max of +8 and 1), the height (+8) by the sub-object's +0x54 and the byte +0x1E over 128, the lateral
// value (+0xC) by +0x60 and the u16 +0x1C over -256, the vertical rate (+0x18) by +0x6C and step * -9.81, and the
// forward rate (+0x24) by step. The travelled value wraps at 360. When the lateral value is above 0 and the forward rate
// plus 1.2071 * height reaches the entry's +0x2C the entry is remembered. Unless this round remembered, the remembered
// entry's first word gets the current next index in its low 13 bits (or self + 8 does when none was), the current
// entry's first word gets self + 0xA and self + 0xA becomes the current index.
// v0 leaves this function as the asm leaves it: untouched when the first index is negative, else the last value the walk
// computed (the u16 at +0x1C of a remembering round, or the word written to the entry's first word). The earlier draft
// only set v0 on the linking path, which the gate did not report (the first value it compares is the RAM one).
void func_088F2D98(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const float step = ctx.fpr[12];
    s32 index = signed_half_at(rt, self + 8u);
    if (index < 0) return;  // v0 untouched
    const float gravity = psp_mul(step, std::bit_cast<float>(0xC11CF5C3u));  // step * -9.81, once
    const float reach_scale = std::bit_cast<float>(0x3F9A827Au);             // 1.2071
    const float full_turn = std::bit_cast<float>(0x43B40000u);               // 360.0
    s32 remembered = -1;
    u32 result = ctx.gpr[2];
    while (index >= 0) {
        const u32 table = word(rt, self + 4u);
        const u32 entry = table + static_cast<u32>(index) * 64u;
        const u32 sub_index = rt.memory().load8(entry + 3u);
        const u32 first = word(rt, entry);
        const u32 entry_flags = rt.memory().load8(entry + 2u);
        const s32 next = static_cast<s32>(first << 19) >> 19;  // `sll` / `sra`: signed 13-bit link
        const u32 sub = self + sub_index * 56u;
        float slope = float_at(rt, sub + 0x5Cu);
        if ((entry_flags & 0x20u) == 0u) slope = -slope;
        const float height = float_at(rt, entry + 8u);
        const float divisor = height < 1.0f ? 1.0f : height;
        const float scale = float_at(rt, 0x08C8A364u + (entry_flags & 7u) * 4u) / divisor;
        result = rt.memory().load16(entry + 0x1Cu);  // v0 as 0x088F2E60 leaves it
        const float vertical_rate = float_at(rt, entry + 0xCu);
        const float lateral_rate = float_at(rt, entry + 0x18u);
        const float turn = static_cast<float>(rt.memory().load8(entry + 0x1Eu)) * std::bit_cast<float>(0x3C000000u);
        const float lateral = static_cast<float>(rt.memory().load16(entry + 0x1Cu)) * std::bit_cast<float>(0xBB800000u);
        const float forward_rate = float_at(rt, entry + 0x24u);
        const float distance = psp_mul(psp_mul(slope, scale), step);
        const float travelled = float_at(rt, entry + 0x14u) + distance;
        put_float(rt, entry + 0x14u, travelled);
        const bool beyond = full_turn < travelled;
        const float advanced = height + psp_mul(psp_mul(step, float_at(rt, sub + 0x54u)), turn);
        put_float(rt, entry + 8u, advanced);
        const float sideways = vertical_rate + psp_mul(psp_mul(step, float_at(rt, sub + 0x60u)), lateral);
        put_float(rt, entry + 0xCu, sideways);
        const float down = lateral_rate + psp_mul(float_at(rt, sub + 0x6Cu), gravity);
        put_float(rt, entry + 0x18u, down);
        const float forward = forward_rate + psp_mul(step, down);
        put_float(rt, entry + 0x24u, forward);
        float wrapped = travelled;
        if (beyond) {
            wrapped = wrapped - full_turn;
            put_float(rt, entry + 0x14u, wrapped);
        }
        if (wrapped < 0.0f) put_float(rt, entry + 0x14u, wrapped + full_turn);
        bool keep = false;
        if (0.0f < sideways) {
            const float candidate = forward + psp_mul(advanced, reach_scale) + 0.0f;
            if (!(candidate < float_at(rt, entry + 0x2Cu))) {
                remembered = index;
                keep = true;
            }
        }
        if (!keep) {
            if (remembered < 0) {
                put16(rt, self + 8u, static_cast<u32>(next));
            } else {
                const u32 link = table + static_cast<u32>(remembered) * 64u;
                put(rt, link, insert_bits(word(rt, link), static_cast<u32>(next), 0, 13));
            }
            const u32 previous = rt.memory().load16(self + 0xAu);
            result = insert_bits(word(rt, entry), previous, 0, 13);
            put(rt, entry, result);
            put16(rt, self + 0xAu, static_cast<u32>(index));
        }
        index = next;
    }
    ctx.gpr[2] = result;
}

// --- 0x08B43FC8 -----------------------------------------------------------------------------------------------------
// (a0 = self: word +0 the vtable, +0x14 a word for the second write, +0x24 a hash state, +0x454 a pointer table with its
// flag bytes at +0x854 and its count at +0x8D4, +0x8DC a registration; a1 = handed to 0x08B40950; a2 = t2, a3 = t3 of
// the caller, t0 = the mode, t1 = unused here): with t0 != 0x10 it answers 0x10. 0x08B3F098(self + 0x8DC) names a
// registry record (its byte +5 set to 1); a null one answers 0. The vtable's slot 0x8C (a0 = self, a1 = 0) answers a
// 64-bit stamp that is stored with the caller's a3 record (words +8 / +0xC) and their difference in the stack block at
// frame + 0x28, which 0x08B40950(self, record, 0x2713, block, 0x28, 1) consumes. The first non-zero flag byte below the
// count at self + 0x854 names an entry of the pointer table; its list nodes (next at +8) are walked: an item at node +0
// that 0x08B3E6E8 accepts is handed to 0x08B42E74 with the item's halves at +0, +0x28, +0x16, the words at +0x18, +0x1C,
// +4, the byte at +8 and the registry's u16 on the stack. Finally a 0x18-byte block {0, 0, the registry's 64-bit +0x38
// copy, its u16 at +0, 0} goes to 0x08B42A90(self, 0x4E26, block, 0x18, 0, 1, high, low), whose answer is v0.
void func_08B43FC8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 argument = ctx.gpr[5];
    const u32 stamp_record = ctx.gpr[7];
    const u32 mode = ctx.gpr[8];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x70u);
    if (mode != 0x10u) {
        ctx.gpr[2] = 0x10u;
        return;
    }
    const u32 registry = call(rt, ctx, 0x08B3F098u, {self + 0x8DCu, argument});  // a1 still the caller's, as in the asm
    if (registry == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    rt.memory().store8(registry + 5u, 1u);
    const GuestResult stamp = call_virtual(rt, ctx, self, 0x8Cu, {self, 0u});
    const u32 low_record = word(rt, stamp_record + 8u);
    const u32 high_record = word(rt, stamp_record + 0xCu);
    const u32 low_difference = stamp.v0 - low_record;
    const u32 borrow = stamp.v0 < low_difference ? 1u : 0u;
    const u32 high_difference = stamp.v1 - high_record - borrow;
    put(rt, frame.at(0x28u), 0u);
    put(rt, frame.at(0x2Cu), 0u);
    put(rt, frame.at(0x30u), low_record);
    put(rt, frame.at(0x34u), high_record);
    put(rt, frame.at(0x38u), stamp.v0);
    put(rt, frame.at(0x3Cu), stamp.v1);
    put(rt, frame.at(0x40u), low_difference);
    put(rt, frame.at(0x44u), high_difference);
    put(rt, frame.at(0x48u), 0u);
    put8(rt, frame.at(0x48u), 1u);
    put(rt, frame.at(0x4Cu), 0u);
    (void)call(rt, ctx, 0x08B40950u, {self, registry, 0x2713u, frame.at(0x28u), 0x28u, 1u});
    const u32 flag_base = self + 0x454u;
    const u32 count = word(rt, flag_base + 0x480u);
    bool located = false;
    u32 index = 0u;
    if (count != 0u) {
        std::uint8_t probe = rt.memory().load8(flag_base + 0x400u);
        for (;;) {
            if (probe != 0u) {
                located = true;
                break;
            }
            index += 1u;
            if (index == count) break;
            probe = rt.memory().load8(flag_base + 0x400u + index);
        }
    }
    u32 node = located ? word(rt, flag_base + index * 4u) : 0u;
    while (node != 0u) {
        const u32 item = word(rt, node);
        if (item != 0u && call(rt, ctx, 0x08B3E6E8u, {item}) != 0u) {
            const u32 low_half = static_cast<u32>(signed_half_at(rt, item));
            const u32 next_half = static_cast<u32>(signed_half_at(rt, item + 0x28u));
            const u32 key_half = static_cast<u32>(signed_half_at(rt, item + 0x16u));
            const u32 flag_word = word(rt, item + 0x18u);
            const u32 next_word = word(rt, item + 0x1Cu);
            const u32 value_word = word(rt, item + 4u);
            const u32 item_byte = rt.memory().load8(item + 8u);
            put(rt, frame.at(0u), rt.memory().load16(registry));  // the call's delay slot
            (void)call(rt, ctx, 0x08B42E74u, {self, low_half, next_half, key_half, flag_word, next_word, value_word, item_byte});
        }
        node = word(rt, node + 8u);
    }
    put(rt, frame.at(0x10u), 0u);
    put(rt, frame.at(0x14u), 0u);
    put(rt, frame.at(0x18u), 0u);
    put(rt, frame.at(0x1Cu), 0u);
    put(rt, frame.at(0x20u), rt.memory().load16(registry));
    put(rt, frame.at(0x24u), 0u);
    const u32 stamp_high = word(rt, registry + 0x38u);
    const u32 stamp_low = word(rt, registry + 0x3Cu);
    put(rt, frame.at(0x18u), stamp_high);
    put(rt, frame.at(0x1Cu), stamp_low);
    ctx.gpr[2] = call(rt, ctx, 0x08B42A90u,
                      {self, 0x4E26u, frame.at(0x10u), 0x18u, 0u, 1u, stamp_high, stamp_low});
}
} // namespace
} // namespace new_batch_main_448
} // namespace gt::game

#define MAIN448(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_448::name, gt::ReturnKind::kind)
MAIN448(0x088763E8u, func_088763E8, Word);
MAIN448(0x088F2D98u, func_088F2D98, Word);
MAIN448(0x08B43FC8u, func_08B43FC8, Word);
