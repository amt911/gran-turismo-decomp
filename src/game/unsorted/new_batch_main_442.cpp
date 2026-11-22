// Main-session batch 442: functions an earlier draft mismatched in the gate (fix_info), rewritten by hand from
// `tools.disasm`. Three shapes:
//  - the "register every name of a list" tail (seven instances that differ only in their two getters), where the earlier
//    draft dropped the pair's second member (the node stored at sp + 0x14, i.e. in the `jal`'s delay slot) and so its
//    inserts wrote none of the map nodes the original writes;
//  - the `movz`-heavy scaling loops (0x08C4FD6C, 0x088D4014), where the earlier draft read `movz rd, rs, rt` backwards
//    ("move if rt != 0"): `movz` writes rd only when rt is ZERO, so the clamp arms were swapped;
//  - the singletons whose last register is a leftover (0x08B34748's `lw v0, 0x24(s0)` before the resume, 0x08B03CE4's
//    12 * next index) and the float one (0x08B6C020), whose negative arm divides 0/0 and must leave the host's NaN.
// Delay slots are read as "before the branch / call"; v0 (and f0 for the float function) ends exactly as the asm leaves
// it on every exit. Callee-saved registers the body writes are restored at the end. No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_442 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// Callee-saved registers: the body writes them where the original does (a callee may read them) and the caller's values
// come back at the end, as the original's prologue/epilogue pair does.
class SavedRegisters {
public:
    SavedRegisters(AllegrexContext &ctx, std::initializer_list<unsigned> registers) : ctx_(ctx), count_(registers.size()) {
        unsigned index = 0u;
        for (const unsigned reg : registers) {
            registers_[index] = reg;
            saved_[index] = ctx.gpr[reg];
            ++index;
        }
    }
    ~SavedRegisters() {
        for (unsigned index = 0u; index < count_; ++index) ctx_.gpr[registers_[index]] = saved_[index];
    }
    SavedRegisters(const SavedRegisters &) = delete;
    SavedRegisters &operator=(const SavedRegisters &) = delete;

private:
    AllegrexContext &ctx_;
    unsigned count_;
    unsigned registers_[10]{};
    u32 saved_[10]{};
};

// $f20-$f31 are callee-saved and compared.
class SavedFloats {
public:
    SavedFloats(AllegrexContext &ctx, std::initializer_list<unsigned> registers) : ctx_(ctx), count_(registers.size()) {
        unsigned index = 0u;
        for (const unsigned reg : registers) {
            registers_[index] = reg;
            saved_[index] = ctx.fpr[reg];
            ++index;
        }
    }
    ~SavedFloats() {
        for (unsigned index = 0u; index < count_; ++index) ctx_.fpr[registers_[index]] = saved_[index];
    }
    SavedFloats(const SavedFloats &) = delete;
    SavedFloats &operator=(const SavedFloats &) = delete;

private:
    AllegrexContext &ctx_;
    unsigned count_;
    unsigned registers_[4]{};
    float saved_[4]{};
};

// A guest call; afterwards `v0` holds its answer, as after the original's `jal`.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// The same with the argument registers set as the original sets them right before the `jal`; the ones the call leaves
// out keep the caller's value (EABI: a0-a3, t0-t3).
GuestResult call_set(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
u32 call_set_value(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    return call_set(rt, ctx, target, arguments).v0;
}
// A `jalr` through a register: v1 = the vtable the slot was read from, v0 = the slot (a callee that never writes v0
// hands its own address back).
GuestResult call_indirect(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                          std::initializer_list<float> floats = {}) {
    ctx.gpr[2] = target;
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
u32 half_u(Runtime &rt, u32 address) { return rt.memory().load16(address); }
u32 byte_u(Runtime &rt, u32 address) { return rt.memory().load8(address); }
s32 sext16(u32 value) { return static_cast<std::int16_t>(value & 0xFFFFu); }
s32 sext8(u32 value) { return static_cast<std::int8_t>(value & 0xFFu); }

// --- the "register every name of a list" tail (seven instances) ------------------------------------------------------
// a0 = self. base(self) prepares the object and head(0) answers the first node of a singly linked list (next at +0x0C).
// For every node: its word at +0 goes through two string temporaries on the stack (0x08B85EB8(&text, node[0], &flag),
// then 0x08B88F44(&pair.name, &text)), the node itself is stored next to the name (the pair's second member at
// sp + 0x14, in the insert's delay slot) and 0x08BE9D90(self, &pair) inserts the pair into self's map. Both temporaries
// are then released: a temporary that is not the shared empty cell 0x08D74FD0 has 0x08B60804(&temporary - 4, -1) drop a
// reference and, when that answers not-positive, 0x08B8542C(&temporary - 0xC, scratch) frees it. v0 is whatever the last
// call left (the first getter's answer, 0, when the list is empty).
inline void release_temporary(Runtime &rt, AllegrexContext &ctx, u32 data, u32 scratch) {
    constexpr u32 kEmptyCell = 0x08D74FD0u;
    if (data - 0xCu == kEmptyCell) return;
    const u32 references = call_set_value(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu});
    if (static_cast<s32>(references) <= 0) (void)call_set(rt, ctx, 0x08B8542Cu, {data - 0xCu, scratch});
}
inline void register_names(Runtime &rt, AllegrexContext &ctx, u32 base, u32 head) {
    constexpr u32 kEmptyCell = 0x08D74FD0u;
    const u32 self = ctx.gpr[4];
    SavedRegisters saved(ctx, {16u, 17u, 18u, 19u, 20u, 21u, 22u});
    GuestFrame frame(ctx, 0x50u);
    const u32 text = frame.at(4u);
    const u32 flag = frame.at(2u);
    const u32 pair = frame.at(0x10u);
    ctx.gpr[21] = self;  // s5
    ctx.gpr[19] = text;  // s3
    ctx.gpr[22] = flag;  // s6
    ctx.gpr[20] = kEmptyCell;
    ctx.gpr[18] = pair;
    (void)call_set(rt, ctx, base, {self});
    u32 node = call_set_value(rt, ctx, head, {0u});
    ctx.gpr[17] = node;
    if (node == 0u) return;
    for (;;) {
        (void)call_set(rt, ctx, 0x08B85EB8u, {text, word(rt, node), flag});
        (void)call_set(rt, ctx, 0x08B88F44u, {pair, text});
        put(rt, frame.at(0x14u), node);  // the pair's second member, in the insert's delay slot
        (void)call_set(rt, ctx, 0x08BE9D90u, {self, pair});
        release_temporary(rt, ctx, word(rt, pair), frame.at(1u));
        ctx.gpr[2] = word(rt, text);
        release_temporary(rt, ctx, word(rt, text), frame.at(0u));
        node = word(rt, node + 0xCu);
        if (node == 0u) return;
        ctx.gpr[17] = node;
    }
}
void func_089A4AE4(Runtime &rt, AllegrexContext &ctx) { register_names(rt, ctx, 0x08A0DF1Cu, 0x08BF5A9Cu); }
void func_089B8580(Runtime &rt, AllegrexContext &ctx) { register_names(rt, ctx, 0x08A0DF1Cu, 0x08BFDEDCu); }
void func_089B9B48(Runtime &rt, AllegrexContext &ctx) { register_names(rt, ctx, 0x089BCCDCu, 0x08BFE5A4u); }
void func_089D0A5C(Runtime &rt, AllegrexContext &ctx) { register_names(rt, ctx, 0x089958A0u, 0x08C02400u); }
void func_089F88A0(Runtime &rt, AllegrexContext &ctx) { register_names(rt, ctx, 0x089D7BE0u, 0x08C0C34Cu); }
void func_089FFE38(Runtime &rt, AllegrexContext &ctx) { register_names(rt, ctx, 0x08A10020u, 0x08C0EF40u); }

// --- 0x088D4014 -----------------------------------------------------------------------------------------------------
// (a0 = the output record, a1 = a holder, a2 = an index; a3 is only passed on) 0x088D2F9C(sp, a1, a2, a3) prepares a
// projection block, 0x088DB5C4(holder[0]) answers a count and 0x088D9F80(holder[0]) a total. With the count zero
// 0x088D3E98(a0, a1, a2, a3) runs and a0 comes back. Otherwise the total (1.0f when it is not positive) scales the two
// clamps and 0x088FB028(holder[0])'s answer: ratio = its float / scale, the index clamped to at most total - 1 gives
// ratio * index, which is spilled at sp + 0x18 and handed as $f12 (with $f13 = 0) to
// 0x088D390C(holder[0][0x61C], sp, sp + 0xC, 6), whose block the record copies: floats at +0..+0x14 from sp + 0..0x14,
// the spilled float at +0x18, the word at +0x1C, byte +0x20 = 1. v0 = the record.

// --- 0x089EC820 -----------------------------------------------------------------------------------------------------
// (a0 = self, a1 = the destination buffer, a2..t3 = the variadic arguments, spilled into the frame at sp + 0x238) The
// byte at self + 0x24 picks the first half: when it is set and the count at self + 0x20 is positive, each round takes
// the stream at self + 0x10 (asserting when it is null, 0x08A5BB7C(0x08CA7CD0)), passes it to 0x08A71AB8(stream, 9) and
// bumps self + 0x28 by one. 0x08B375C8(buffer, 0x200, a1, &arguments) then formats the text (its length is s2), the
// stream's virtual slot 0x10C receives (stream, buffer, length), self + 0x28 grows by the length and
// 0x08B35F60(buffer) answers the number of bytes to skip: the byte at self + 0x24 becomes (buffer[used - 1] == '\n').
// v0 = buffer + used.
void func_089EC820(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 buffer = ctx.gpr[5];
    SavedRegisters saved(ctx, {16u, 17u, 18u, 19u, 20u});
    GuestFrame frame(ctx, 0x250u);
    ctx.gpr[19] = buffer;  // s3
    ctx.gpr[17] = self;    // s1
    const u32 finished = byte_u(rt, self + 0x24u);
    put(rt, frame.at(0x238u), ctx.gpr[6]);
    put(rt, frame.at(0x23Cu), ctx.gpr[7]);
    put(rt, frame.at(0x240u), ctx.gpr[8]);
    put(rt, frame.at(0x244u), ctx.gpr[9]);
    put(rt, frame.at(0x248u), ctx.gpr[10]);
    put(rt, frame.at(0x24Cu), ctx.gpr[11]);
    u32 rounds = 0u;  // s2
    if (finished != 0u && static_cast<s32>(word(rt, self + 0x20u)) > 0) {
        for (;;) {
            const u32 stream = word(rt, self + 0x10u);
            ++rounds;
            ctx.gpr[16] = stream;  // s0
            if (stream == 0u) {
                ctx.gpr[4] = 0x08CA7CD0u;
                (void)call_set(rt, ctx, 0x08A5BB7Cu, {0x08CA7CD0u});
            }
            (void)call_set(rt, ctx, 0x08A71AB8u, {stream, 9u});
            put(rt, self + 0x28u, word(rt, self + 0x28u) + 1u);
            if (!(static_cast<s32>(rounds) < static_cast<s32>(word(rt, self + 0x20u)))) break;
        }
    }
    ctx.gpr[20] = frame.at(4u);  // s4
    ctx.gpr[6] = buffer;         // a2 = s3, in the format call's delay slot
    put(rt, frame.at(0u), frame.at(0x238u));
    const u32 length = call_set_value(rt, ctx, 0x08B375C8u,
                                      {frame.at(4u), 0x200u, buffer, frame.at(0x238u)});
    ctx.gpr[18] = length;  // s2
    const u32 stream = word(rt, self + 0x10u);
    ctx.gpr[16] = stream;  // s0
    if (stream == 0u) {
        ctx.gpr[4] = 0x08CA7CD0u;
        (void)call_set(rt, ctx, 0x08A5BB7Cu, {0x08CA7CD0u});
    }
    const u32 table = word(rt, stream);
    ctx.gpr[3] = table;
    (void)call_indirect(rt, ctx, word(rt, table + 0x10Cu), {stream, frame.at(4u), length});
    const u32 advanced = length + word(rt, self + 0x28u);
    put(rt, self + 0x28u, advanced);
    const u32 used = call_set_value(rt, ctx, 0x08B35F60u, {buffer});
    const u32 end = buffer + used;
    const s32 last = sext8(byte_u(rt, end - 1u));
    rt.memory().store8(self + 0x24u, static_cast<std::uint8_t>(last == 0xA ? 1u : 0u));
    ctx.gpr[2] = end;
}

// --- 0x08B03CE4 -----------------------------------------------------------------------------------------------------
// (a0 = the object (its table at +0x60, its base at +0), a1 = an index into a 240-byte stride, a2 = an argument passed
// on, a3 = a record whose signed halfword at +4 is an index, t0 = an object with a vtable) A negative index ends the
// function with v0 = that index. Otherwise the record at object[0x60] + 84 * index is walked: while it exists, when its
// byte +0x50 is below 3 the virtual slot at vtable + 8 runs with (t0, object[0] + 240 * a1, a2, record + 0x18,
// record + 0xC, record) and $f12/$f13/$f14 = its floats at +0x34 / +0x24 / +0x2C; then the signed halfword at +0x52 is
// the next index, and a negative one ends the function with v0 = 12 * it.
void func_08B03CE4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const u32 table_index = ctx.gpr[5];
    const u32 argument = ctx.gpr[6];
    const u32 record = ctx.gpr[7];
    const u32 source = ctx.gpr[8];
    SavedRegisters saved(ctx, {16u, 17u, 18u, 19u, 20u});
    GuestFrame frame(ctx, 0x60u);
    ctx.gpr[19] = source;    // s3
    ctx.gpr[20] = argument;  // s4
    const s32 index = sext16(half_u(rt, record + 4u));
    if (index < 0) {
        ctx.gpr[2] = static_cast<u32>(index);
        return;
    }
    const u32 base = word(rt, object);
    const u32 secondary = base + ((table_index << 8) - (table_index << 4));
    const u32 first = 84u * static_cast<u32>(index);
    u32 current = word(rt, object + 0x60u) + first;
    if (current == 0u) {
        ctx.gpr[2] = first;
        return;
    }
    for (;;) {
        ctx.gpr[6] = argument;
        s32 next;
        if (byte_u(rt, current + 0x50u) < 3u) {
            const u32 table = word(rt, source);
            ctx.gpr[3] = table;
            ctx.fpr[12] = float_at(rt, current + 0x34u);
            ctx.fpr[13] = float_at(rt, current + 0x24u);
            ctx.fpr[14] = float_at(rt, current + 0x2Cu);
            (void)call_indirect(rt, ctx, word(rt, table + 8u),
                                {source, secondary, argument, current + 0x18u, current + 0xCu, current});
            next = sext16(half_u(rt, current + 0x52u));
        } else {
            next = sext16(half_u(rt, current + 0x52u));
        }
        if (next < 0) {
            ctx.gpr[2] = static_cast<u32>(next) * 12u;
            return;
        }
        current = word(rt, object + 0x60u) + static_cast<u32>(next) * 84u;
        if (current == 0u) {
            ctx.gpr[2] = static_cast<u32>(next) * 12u;
            return;
        }
    }
}

// --- 0x08B34748 -----------------------------------------------------------------------------------------------------
// (a0 = the lock, a1 = a flag byte) thread = 0x08B2E6DC(lock); with the flag set an id comes from 0x08B2E0B0().
// Round: with the flag set the id is refreshed, the interrupts are masked (0x08C7A888), and with lock[0x20] == 0 the
// owner word lock[0x18] takes the thread and lock[0x20] = 1 (nothing queued); when lock[0x18] is already the thread only
// lock[0x20] goes up by one; otherwise the node {0, thread, -1, 0, -1} on the stack is queued behind lock[4] (or as
// lock[0] when there is no tail) and lock[4] = sp. With the flag set and nothing queued, a negative lock[0x24] takes
// lock[0x20] into it and the id into lock[0x1C], and v0 = lock[0x24] (the `lw v0` before the resume: the resume import
// writes nothing, so that word is the answer). 0x08C7A8A8(mask) resumes; a queued node calls 0x08B2E0A4(id) when the
// flag is set, then 0x08C7AA98() (sleep) and the round starts again; nothing queued returns.
void func_08B34748(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 kFlagMask = 0xFFu;
    const u32 lock = ctx.gpr[4];
    const u32 flag = ctx.gpr[5] & kFlagMask;
    SavedRegisters saved(ctx, {16u, 17u, 18u, 19u, 20u, 21u, 22u});
    GuestFrame frame(ctx, 0x40u);
    ctx.gpr[19] = lock;      // s0
    ctx.gpr[17] = flag;      // s1
    ctx.gpr[22] = 1u;        // s6
    ctx.gpr[21] = 0xFFFFFFFFu;  // s5
    ctx.gpr[20] = 0xFFFFFFFFu;  // s4
    const u32 thread = call_set_value(rt, ctx, 0x08B2E6DCu, {lock});
    ctx.gpr[19] = thread;  // s3
    for (;;) {
        // The prologue falls straight into the round's top (0x08B34788), so the id refresh below is the only one.
        if (flag != 0u) ctx.gpr[20] = call_set_value(rt, ctx, 0x08B2E0B0u, {});
        const u32 mask = call_set_value(rt, ctx, 0x08C7A888u, {});
        const u32 state = word(rt, lock + 0x20u);
        ctx.gpr[4] = mask;
        u32 answer;    // v0 before the resume (the resume import writes nothing)
        bool queued;   // s2
        if (state == 0u) {
            queued = false;
            answer = mask;
            put(rt, lock + 0x18u, thread);
            put(rt, lock + 0x20u, 1u);
        } else if (word(rt, lock + 0x18u) != thread) {
            const u32 tail = word(rt, lock + 4u);
            put(rt, frame.at(0u), 0u);
            put(rt, frame.at(4u), thread);
            put(rt, frame.at(8u), 0xFFFFFFFFu);
            put(rt, frame.at(0xCu), 0u);
            put(rt, frame.at(0x10u), 0xFFFFFFFFu);
            if (tail != 0u) {
                put(rt, tail, frame.at(0u));
            } else {
                put(rt, lock, frame.at(0u));
            }
            put(rt, lock + 4u, frame.at(0u));
            queued = true;
            answer = tail;
        } else {
            queued = false;
            answer = state + 1u;
            put(rt, lock + 0x20u, answer);
        }
        if (flag != 0u && !queued) {
            answer = word(rt, lock + 0x24u);
            if (static_cast<s32>(answer) < 0) {
                put(rt, lock + 0x24u, state);
                put(rt, lock + 0x1Cu, ctx.gpr[20]);
            }
        }
        ctx.gpr[2] = answer;
        (void)call_set(rt, ctx, 0x08C7A8A8u, {mask});
        if (!queued) return;
        if (flag != 0u) (void)call_set(rt, ctx, 0x08B2E0A4u, {ctx.gpr[20]});
        (void)call_set(rt, ctx, 0x08C7AA98u, {});
        ctx.gpr[20] = 0xFFFFFFFFu;
    }
}

// --- 0x08B6C020 -----------------------------------------------------------------------------------------------------
// (x = $f12) The library square root on single floats, bit by bit. |x| above 0x7F7FFFFF (infinity, NaN): f0 = f12 =
// x + x * x. +-0: f0 = x. A negative x: f0 = f12 = (x - x) / (x - x), the host's division of two zeroes (0xFFC00000).
// Otherwise the exponent (a value below 0x800000 is shifted up first, counting the shifts, and its biased exponent is
// rebuilt from them) and the 24-bit significand give 25 rounds of the restoring square root; a remainder left over
// rounds the result up when its last bit is set; the result bits are (root >> 1) + 0x3F000000 + (half exponent << 23).
void func_08B6C020(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    const float x = ctx.fpr[12];
    const u32 bits = std::bit_cast<u32>(x);
    const u32 magnitude = bits & ~(1u << 31);  // `ins v1, zero, 31, 1`: the sign bit cleared
    const auto finish = [&](float value) {
        ctx.fpr[12] = value;
        ctx.fpr[0] = value;
    };
    if (magnitude > 0x7F7FFFFFu) {
        const float square = psp_mul(x, x);
        ctx.gpr[2] = 1u;  // the sltu above the branch
        finish(x + square);
        return;
    }
    if (magnitude == 0u) {
        ctx.gpr[2] = 0u;
        ctx.fpr[0] = x;
        return;
    }
    if (static_cast<s32>(bits) < 0) {
        ctx.gpr[2] = 0u;
        const float zero = x - x;
        finish(zero / zero);
        return;
    }
    s32 exponent = static_cast<s32>(bits) >> 23;
    u32 mantissa = bits;
    if (magnitude <= 0x7FFFFFu) {
        u32 shifts = 0u;
        if ((bits & 0x800000u) == 0u) {
            do {
                mantissa <<= 1;
                ++shifts;
            } while ((mantissa & 0x800000u) == 0u);
        }
        exponent = exponent - static_cast<s32>(shifts) + 1;
    }
    const u32 significand = (mantissa & 0x7FFFFFu) | 0x800000u;
    const s32 unbiased = exponent - 0x7F;
    // `movn`: doubled only when the unbiased exponent is odd.
    const u32 scaled = (unbiased & 1) != 0 ? significand << 1 : significand;
    u32 remainder = scaled << 1;
    const s32 half = unbiased >> 1;
    u32 root = 0u, accumulated = 0u, bit = 0x1000000u;
    for (unsigned rounds = 0x19u; rounds != 0u; --rounds) {
        const u32 trial = root + bit;
        if (!(static_cast<s32>(remainder) < static_cast<s32>(trial))) {
            remainder -= trial;
            accumulated += bit;
            root = trial + bit;
        }
        remainder <<= 1;
        bit >>= 1;
    }
    if (remainder != 0u) accumulated += accumulated & 1u;
    const u32 result = (static_cast<u32>(static_cast<s32>(accumulated) >> 1)) + 0x3F000000u +
                       (static_cast<u32>(half) << 23);
    ctx.gpr[2] = result;
    finish(std::bit_cast<float>(result));
}

// --- 0x08C4FD6C -----------------------------------------------------------------------------------------------------
// (a0 = the value handed to the callback, a1 = a count, a2 = a source, a3 = the callback, t0 = a pair of bounds: the
// limit at +0, the span at +4) The count (minus the span when it is not below the limit) gives (rounds + 1); nothing
// when that is zero, and v0 = count - span then. Otherwise each round takes index from the last one down:
// 0x08B1EF70(source, rounds + 1) answers a scale, the index + 1 its factor (doubled through the halved word when the
// index + 1 is negative), the scale * factor is truncated the signed way and the integer offset by the span when it is
// not below the limit; the callback receives (a0, the index or its shifted form, 84-style wrapped index, a3). The three
// clamps are `movz`s: they act when the unsigned / signed test is FALSE.
void func_08C4FD6C(Runtime &rt, AllegrexContext &ctx) {
    constexpr float kHalf = 2147483648.0f;  // 0x4F000000
    const u32 self = ctx.gpr[4];
    const u32 count = ctx.gpr[5];
    const u32 source = ctx.gpr[6];
    const u32 callback = ctx.gpr[7];
    const u32 bounds = ctx.gpr[8];
    SavedRegisters saved(ctx, {16u, 17u, 18u, 19u, 20u, 21u, 22u, 23u, 30u});
    GuestFrame frame(ctx, 0x40u);
    const u32 limit = word(rt, bounds);
    const u32 span = word(rt, bounds + 4u);
    const u32 adjusted = count < limit ? count : count - span;
    const u32 rounds = adjusted - 1u;
    ctx.gpr[30] = source;   // fp
    ctx.gpr[23] = callback; // s7
    ctx.gpr[19] = limit;    // s3
    ctx.gpr[18] = span;     // s6
    ctx.gpr[21] = rounds;   // s5
    put(rt, frame.at(0u), self);
    if (rounds == 0u) {
        ctx.gpr[2] = count - span;
        return;
    }
    u32 index = rounds;
    u32 wrapped = rounds + span;
    u32 step = 0u;
    for (;;) {
        const u32 argument = index < limit ? index : wrapped;
        ctx.gpr[16] = argument;  // s0
        ctx.gpr[17] = index;     // s1
        ctx.gpr[18] = wrapped;   // s2
        ++step;                  // s4
        const float scale = call_set(rt, ctx, 0x08B1EF70u, {source, adjusted}).f0;
        const u32 next = index + 1u;
        float factor;
        if (static_cast<s32>(next) < 0) {
            const u32 halved = (next >> 1) | (next & 1u);
            factor = static_cast<float>(static_cast<s32>(halved)) * 2.0f;
        } else {
            factor = static_cast<float>(static_cast<s32>(next));
        }
        const float product = psp_mul(scale, factor);
        const float shifted = product - kHalf;
        const bool at_least = kHalf <= product;
        u32 converted = ctx.fpu_float_to_word_ct<1u>(product);
        ctx.fpr[0] = std::bit_cast<float>(converted);
        if (at_least) {
            const u32 upper = ctx.fpu_float_to_word_ct<1u>(shifted);
            ctx.fpr[1] = std::bit_cast<float>(upper);
            converted = upper | 0x80000000u;
        }
        const u32 target = converted < limit ? converted : converted + span;
        --index;    // before the callback, as the original's s1 / s2 decrements are
        --wrapped;
        ctx.gpr[17] = index;
        ctx.gpr[18] = wrapped;
        (void)call_indirect(rt, ctx, callback, {word(rt, frame.at(0u)), argument, target, callback});
        if (step == rounds) {
            ctx.gpr[2] = index < limit ? 1u : 0u;
            return;
        }
    }
}

} // namespace
} // namespace new_batch_main_442
} // namespace gt::game

#define MAIN442(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_442::name, gt::ReturnKind::kind)
MAIN442(0x089A4AE4u, func_089A4AE4, Word);
MAIN442(0x089B8580u, func_089B8580, Word);
MAIN442(0x089B9B48u, func_089B9B48, Word);
MAIN442(0x089D0A5Cu, func_089D0A5C, Word);
MAIN442(0x089F88A0u, func_089F88A0, Word);
MAIN442(0x089FFE38u, func_089FFE38, Word);
MAIN442(0x089EC820u, func_089EC820, Word);
MAIN442(0x08B03CE4u, func_08B03CE4, Word);
MAIN442(0x08B34748u, func_08B34748, Word);
MAIN442(0x08B6C020u, func_08B6C020, Float);
MAIN442(0x08C4FD6Cu, func_08C4FD6C, Word);
