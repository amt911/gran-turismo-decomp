// Main session batch 989: functions from the 608/612/616-byte band of main23's list that were never drafted.
// Written from `tools.disasm` one function at a time. Role words in the comments describe access shapes; none is a game name.
//
// Written 6: func_08BB0860 (destructor of a six-member record), func_089112C8 (global table init/deinit switch),
// func_088C2E20 and func_088C6EB4 (state-machine steps of one family), func_088DC974 (selection sort over an index list),
// func_08B6AB30 (a float kernel: range reduction + polynomial, no guest call at all).
//
// Left out on purpose, with the reason:
//  - func_08B758A4: a C++ exception landing pad. It hands its own frame (sp, ra and s0-s7) to 0x08B7470C, a setjmp-shaped
//    call, and its result depends on which landing pad runs; the harness cannot compare a saved continuation.
//  - func_088EC7D8: `subu sp, sp, v0` allocates a buffer whose size comes from a global and a caller field, and then indexes
//    a struct as `field + sp` (a stack-relative address this draft cannot reproduce faithfully); the six-argument indirect
//    calls read that frame.
//  - func_0883FB1C: left for a later pass (twenty calls over four stack objects and a container erase; nothing here is
//    certain enough to sign).
//
// The delay slot of a `jal` / `jalr` runs BEFORE the call, a `bnel` / `beql` / `bgtzl` / `bc1fl` / `bc1tl` delay slot only
// when the branch is taken, and the delay slot of a non-likely branch on both paths. v0 (and f0 where the return is a float)
// is set as the original leaves it on every path; the callee-saved registers are never written here, so there is no SavedRegs.
#include "gt/fpu.hpp"
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_989 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call as the asm issues it: v0 / v1 / f0 of the callee are what the next instruction sees, and a callee that leaves
// v0 alone hands the previous one on (call_guest starts it from the caller's context).
GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                      std::initializer_list<float> float_arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, float_arguments);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    return call_keep(rt, ctx, target, arguments).v0;
}
// `lw v1, 0(object); lw v0, slot(v1); jalr v0` — v1 = the table and v0 = the slot before the call, as the compiler sets them.
GuestResult virtual_call(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments,
                         std::initializer_list<float> float_arguments = {}) {
    const u32 table = word(rt, object);
    const u32 target = word(rt, table + slot);
    ctx.gpr[3] = table;
    ctx.gpr[2] = target;
    return call_keep(rt, ctx, target, arguments, float_arguments);
}
u32 vcall(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments) {
    return virtual_call(rt, ctx, object, slot, arguments).v0;
}
s32 sext16(u32 value) { return static_cast<std::int16_t>(value); }
s32 sext8(u32 value) { return static_cast<std::int8_t>(value); }
u32 store16(Runtime &rt, u32 address, u32 value) {
    rt.memory().store16(address, static_cast<std::uint16_t>(value));
    return value;
}
u32 load16(Runtime &rt, u32 address) { return rt.memory().load16(address); }
u32 load8(Runtime &rt, u32 address) { return rt.memory().load8(address); }
// MIPS32 `wsbh`: the two bytes of each halfword swapped.
u32 wsbh(u32 value) { return ((value & 0x00FF00FFu) << 8) | ((value & 0xFF00FF00u) >> 8); }

// ---------------------------------------------------------------------------------------------------------------
// 0x08BB0860 (a0 = object): a destructor. The vtable is set three times as the bases are destroyed; +0x58 is a
// reference-counted block whose "empty" value is 0x08D75298 (its -0xC word), +0x54 / +0x4C / +0x3C / +0x2C are objects
// with a counter at +4 that releases a counter at +8 (virtual slots 8, then 0xC only when each count was 1), +0x24 one
// with only the +8 counter (slot 0xC). Ends in 0x08B64654(this); v0 is that call's.
void release_pair(Runtime &rt, AllegrexContext &ctx, u32 object) {
    if (object == 0u) return;
    const u32 first = word(rt, object + 4u);
    put(rt, object + 4u, first - 1u);
    if (first != 1u) return;
    (void)vcall(rt, ctx, object, 8u, {object});
    const u32 second = word(rt, object + 8u);
    put(rt, object + 8u, second - 1u);
    if (second != 1u) return;
    (void)vcall(rt, ctx, object, 0xCu, {object});
}


// ---------------------------------------------------------------------------------------------------------------
// 0x089112C8 (a0 = phase, a1 = tag): a table-init switch. a0 == 1 and a1 == 0xFFFF builds the tables (two copies from
// .rodata, 0x08C96200 / 0x08C96208 / 0x08C96210 read later as float tables; 48 records of 0x288 bytes, each with eight
// 0x4C-byte sub-records whose +0x40 word points at themselves); a0 == 0 and a1 == 0xFFFF tears them down with two
// 0x08B84D4C calls, the second a tail call. Every other combination answers 0xFFFF and touches nothing.
void func_089112C8(Runtime &rt, AllegrexContext &ctx) {
    const u32 phase = ctx.gpr[4];
    const u32 tag = ctx.gpr[5];
    if (phase != 1u) {
        ctx.gpr[2] = 0xFFFFu;
        if (phase != 0u) return;
        if (tag != 0xFFFFu) return;
        GuestFrame frame(ctx, 0x10u);
        (void)call(rt, ctx, 0x08B84D4Cu, {0x08CF1C08u});
        tail_call(ctx, 0x08B84D4Cu, {0x08CF1C1Cu});
        return;
    }
    if (tag != 0xFFFFu) {
        ctx.gpr[2] = 0xFFFFu;
        return;
    }
    GuestFrame frame(ctx, 0x10u);
    (void)call(rt, ctx, 0x08B84C84u, {0x08CF1C1Cu, 0x08CA18ECu, 0x300u});
    (void)call(rt, ctx, 0x08B84C84u, {0x08CF1C08u, 0x08CA190Cu, 0x80u});
    const float one = 1.0f;
    const float minus_one = std::bit_cast<float>(0xBF800000u);
    const float root = std::bit_cast<float>(0x3F3504F3u);        // 0.70710677f
    const float minus_root = std::bit_cast<float>(0xBF3504F3u);
    put_float(rt, 0x08CF1BF8u, minus_root);
    put_float(rt, 0x08CF1BECu, root);
    put(rt, 0x08CF1C04u, 0u);
    put_float(rt, 0x08CF1BE0u, one);
    put_float(rt, 0x08CF1BC0u, minus_one);
    put_float(rt, 0x08CF1BCCu, one);
    put(rt, 0x08CF1BD4u, 0u);
    put(rt, 0x08CF1BFCu, 0u);
    put_float(rt, 0x08CF1C00u, one);
    put_float(rt, 0x08CF1BF4u, root);
    put_float(rt, 0x08CF1BE8u, root);
    put(rt, 0x08CF1BDCu, 0u);
    put(rt, 0x08CF1BF0u, 0u);
    put(rt, 0x08CF1BE4u, 0u);
    put(rt, 0x08CF1BD8u, 0u);
    put_float(rt, 0x08CF1BA8u, minus_one);
    put(rt, 0x08CF1BACu, 0u);
    put(rt, 0x08CF1BB0u, 0u);
    put_float(rt, 0x08CF1BB4u, one);
    put(rt, 0x08CF1BB8u, 0u);
    put(rt, 0x08CF1BBCu, 0u);
    put(rt, 0x08CF1BC4u, 0u);
    put(rt, 0x08CF1BC8u, 0u);
    put(rt, 0x08CF1BD0u, 0u);
    (void)call(rt, ctx, 0x08911214u, {0x08CF1B84u});
    (void)call(rt, ctx, 0x08911214u, {0x08CF1B68u});
    (void)call(rt, ctx, 0x08911214u, {0x08CF1B4Cu});
    (void)call(rt, ctx, 0x08911214u, {0x08CF1B30u});
    for (u32 i = 0u; i != 4u; ++i) (void)call(rt, ctx, 0x08911244u, {0x08CF1B10u + i * 8u});
    // 16 passes of three 0x288-byte records, then eight 0x4C-byte sub-records of 0x40 zero bytes each.
    u32 base = 0x08CEA190u;
    do {
        for (u32 record = 0u; record != 3u; ++record) {
            const u32 here = base + record * 0x288u;
            rt.memory().store8(here + 0xFu, 0u);
            put(rt, here + 0x10u, 0u);
            put(rt, here + 0x14u, 0u);
            put_float(rt, here + 0x18u, one);
            put_float(rt, here + 0x1Cu, one);
            rt.memory().store8(here, 0u);
            for (u32 sub_index = 0u; sub_index != 8u; ++sub_index) {
                const u32 sub = here + 0x20u + sub_index * 0x4Cu;
                for (u32 word_index = 0u; word_index != 0x40u; word_index += 4u) put(rt, sub + word_index, 0u);
                put(rt, sub + 0x40u, sub);
                rt.memory().store8(sub + 0x44u, 0u);
                rt.memory().store8(sub + 0x45u, 4u);
                rt.memory().store8(sub + 0x46u, 0u);
                rt.memory().store8(sub + 0x47u, 0u);
                rt.memory().store8(sub + 0x48u, 0u);
                rt.memory().store8(sub + 0x49u, 0u);
            }
            rt.memory().store8(here + 0x280u, 0u);
            rt.memory().store8(here + 0x281u, 0u);
        }
        base += 0x798u;
    } while (base != 0x08CF1B10u);
    ctx.gpr[2] = 0x08CF1B10u;
}

// ---------------------------------------------------------------------------------------------------------------
// 0x088C2E20 (a0 = state): one step of a state machine. The step's mode byte (state[0x24][0x10]) picks the branch; the
// normal one asks the object at state[0x1C] to advance (slot 0x18, argument 4), reads a float through slots 0x44 (or 0x40)
// and 0x14, folds it into state[0x24][0x10]'s timer and, when the window is met, reports code 6 or 7 through
// 0x088BF978. The other one reports 4, or drives the object at state+8 (byte +3 / +0xE / +0x69E) with slots 0x18 and 0x24
// and then 0x088BF94C.
void func_088C2E20(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x40u);
    const u32 state = word(rt, self + 0x24u);  // s2
    const u32 mode = load8(rt, state + 0x10u);
    if (mode != 3u) {
        if (mode == 4u) {
            ctx.gpr[2] = 2u;  // the delay slot of the mode-4 test
            return;
        }
        const u32 step = word(rt, self + 8u);  // a0 in the second branch
        const u32 object = word(rt, self + 0x1Cu);
        if (sext8(load8(rt, step + 3u)) == 2 || load8(rt, step + 0xEu) != 0u) {
            if ((load8(rt, state + 0x97u) & 0x10u) != 0u) {
                if (load8(rt, step + 0x69Eu) != 0u) {
                    if (vcall(rt, ctx, object, 0x18u, {object, 3u}) != 0u) {
                        const u32 outcome = vcall(rt, ctx, object, 0x24u, {object, 3u});
                        (void)call(rt, ctx, 0x088BF94Cu, {outcome, self});
                    }
                    return;
                }
            }
        }
        ctx.gpr[2] = 0u;
        return;
    }
    const u32 object = word(rt, self + 0x1Cu);  // s0
    if (vcall(rt, ctx, object, 0x18u, {object, 4u}) == 0u) {
        (void)call(rt, ctx, 0x088BF978u, {6u, 0u, self});
        return;
    }
    (void)call(rt, ctx, 0x088C50B8u, {frame.at(4u), object, 4u});
    if (static_cast<s32>(word(rt, frame.at(4u))) < 6) {
        (void)call(rt, ctx, 0x088BF978u, {6u, 0u, self});
        return;
    }
    const u32 chain = self + 4u;              // s3
    const u32 child = word(rt, chain + 4u);    // word(self + 8)
    bool early_slot = false;
    if (sext8(load8(rt, child + 3u)) == 0) {
        const u32 found = call(rt, ctx, 0x088DF13Cu, {word(rt, chain + 8u), word(rt, chain + 0xCu)});
        early_slot = load8(rt, found + 0x25u) == 0u;
    }
    if (early_slot) (void)vcall(rt, ctx, object, 0x40u, {object, frame.at(0u)});
    else (void)vcall(rt, ctx, object, 0x44u, {object, frame.at(0u)});
    const float span = virtual_call(rt, ctx, object, 0x14u, {object}).f0;  // f22
    const float half = psp_mul(span, 0.5f);                                 // f21
    const float reach = span + half;                                        // f1
    const float timer = float_at(rt, frame.at(0u));                         // f2
    if (reach <= timer) put_float(rt, frame.at(0u), timer - span);
    u32 table = call(rt, ctx, 0x088DF13Cu, {word(rt, chain + 8u), word(rt, chain + 0xCu)});
    float low = float_at(rt, table);                                        // f20
    table = call(rt, ctx, 0x088DF13Cu, {word(rt, chain + 8u), word(rt, chain + 0xCu)});
    float high = float_at(rt, table + 4u);                                  // f0
    if (low < half) low = low + span;
    if (high < half) high = high + span;
    const float window = float_at(rt, frame.at(0u));
    ctx.gpr[2] = table;  // v0 is the last 0x088DF13C result on both early exits
    if (!(high < window)) return;
    ctx.gpr[2] = table;
    if (!(window <= low)) return;
    u32 code = 6u;
    if (sext8(load8(rt, word(rt, chain + 4u) + 3u)) == 0 && load8(rt, state + 0xA5u) == 0u) code = 7u;
    (void)call(rt, ctx, 0x088BF978u, {code, 0u, self});
}

// ---------------------------------------------------------------------------------------------------------------
// 0x088C6EB4 (a0 unused, a1 = object with a vtable, a2 = step state): advances one step. state[0] bits 0/1/2 select the
// bookkeeping; a1's slot 0x14 answers the step's period, state[+0x10] + state[+0x14] the elapsed time; the pair of
// 0x088C50C4 lookups (by the words at sp+4 / sp+0) select the branch, 0x088C66E4 interpolates and 0x088C64AC applies it.
// v0 = the word at sp+4 (or -1 for a step code that is not 1, 2 or 3).

// ---------------------------------------------------------------------------------------------------------------
// 0x088DC974 (a0 = owner, a1 = mode): selection sort over the index list 0x088D9F80(owner) builds in the frame. Each
// candidate's key is 0x088D4D14(owner+4, index) scaled by 1001 when positive, plus a penalty from 0x088DC90C (0xF4240,
// or 0x1E8480 when it answers 3); mode 2 / 4 sorts descending (the flag at sp+0x14), any other non-zero mode ascending.
// The sorted list goes through 0x088D4D48(owner+4, permutations); v0 is that call's (a1 == 0 leaves v0 untouched).
void func_088DC974(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = ctx.gpr[4];
    const u32 mode = ctx.gpr[5];
    if (mode == 0u) return;
    GuestFrame frame(ctx, 0x50u);
    const u32 descending = (mode == 2u || mode == 4u) ? 0u : 1u;
    put(rt, frame.at(0x14u), descending);
    const u32 count = call(rt, ctx, 0x088D9F80u, {owner});
    for (s32 i = 0; static_cast<s32>(count) > i; ++i) store16(rt, frame.at(0u) + static_cast<u32>(i) * 2u, static_cast<u32>(i));
    put(rt, frame.at(0x10u), frame.at(0u));
    u32 lowest = 0u;  // s0
    for (;;) {
        const u32 total = call(rt, ctx, 0x088D9F80u, {owner});
        if (!(static_cast<s32>(lowest) < static_cast<s32>(total - 1u))) break;
        const u32 at = word(rt, frame.at(0x10u));
        u32 current = static_cast<u32>(sext16(load16(rt, at)));  // s6
        (void)call(rt, ctx, 0x088DAA64u, {owner, current});
        u32 best = call(rt, ctx, 0x088D4D14u, {owner + 4u, current});
        if (static_cast<s32>(best) > 0) best = best + best * 1000u;
        {
            const u32 penalty = call(rt, ctx, 0x088DC90Cu, {owner, current});
            if (penalty == 0u) best += 0xF4240u;
            else if (penalty == 3u) best += 0x1E8480u;
        }
        const u32 next = lowest + 1u;
        u32 index = next;
        u32 slot = frame.at(0u) + next * 2u;
        for (;;) {
            const u32 total_now = call(rt, ctx, 0x088D9F80u, {owner});
            if (!(static_cast<s32>(index) < static_cast<s32>(total_now))) break;
            const u32 element = static_cast<u32>(sext16(load16(rt, slot)));  // s1
            (void)call(rt, ctx, 0x088DAA64u, {owner, element});
            u32 key = call(rt, ctx, 0x088D4D14u, {owner + 4u, element});
            if (static_cast<s32>(key) > 0) key = key + key * 1000u;
            const u32 penalty = call(rt, ctx, 0x088DC90Cu, {owner, element});
            if (penalty == 0u) key += 0xF4240u;
            else if (penalty == 3u) key += 0x1E8480u;
            const u32 below = static_cast<s32>(best) < static_cast<s32>(key) ? 1u : 0u;
            if (best != key && descending != below) {
                best = key;
                store16(rt, at, element);
                store16(rt, slot, current);
                current = element;
            }
            ++index;
            slot += 2u;
        }
        lowest = next;
        put(rt, frame.at(0x10u), at + 2u);
    }
    // The permutation for the list: entry [sorted[i]] = i, byte-swapped (`wsbh`), at sp+8.
    for (s32 i = 0; i < static_cast<s32>(call(rt, ctx, 0x088D9F80u, {owner})); ++i) {
        const u32 slot = static_cast<u32>(sext16(load16(rt, frame.at(0u) + static_cast<u32>(i) * 2u)));
        const u32 rank = static_cast<u32>(i);
        store16(rt, frame.at(8u) + slot * 2u, ((rank & 0x00FF00FFu) << 8u) | ((rank >> 8u) & 0x00FF00FFu));
    }
    (void)call(rt, ctx, 0x088D4D48u, {owner + 4u, frame.at(8u)});
}

// ---------------------------------------------------------------------------------------------------------------
// 0x08B6AB30 (f12 = x, f0 = result): a float kernel, no guest call. |x| is classified on its bit pattern: NaN doubles,
// +inf passes through, -inf and x < -103.97 give 0, x > 88.87 the constant at 0x08CB6384. 0.34657 < |x| <= 1.0397
// reduces through the tables at 0x08C96200 / 08 / 10, |x| > 1.0397 through trunc(x * 0x08CB6388 + table) with the halves
// at 0x08CB638C / 0x08CB6390; the reduced value goes through the polynomial 0x08CB639C..0x08CB63AC, then a rational
// correction around 0x08CB63B0 / 0x08CB6398 and an exponent fix-up (0x08CB63B4 when the exponent underflows -125).
float kernel_polynomial(Runtime &rt, s32 exponent, float r, float upper, float lower) {
    const float square = r * r;  // f2
    float value = square * float_at(rt, 0x08CB639Cu);
    value = value - float_at(rt, 0x08CB63A0u);
    value = square * value;
    value = value + float_at(rt, 0x08CB63A4u);
    value = square * value;
    value = value - float_at(rt, 0x08CB63A8u);
    value = square * value;
    value = value + float_at(rt, 0x08CB63ACu);
    const float tail = square * value;  // f2
    const float reduced = r - tail;     // f3
    const float base = float_at(rt, 0x08CB6398u);  // c2
    if (exponent == 0) {
        const float numerator = r * reduced;
        const float denominator = reduced - float_at(rt, 0x08CB63B0u);
        return base - ((numerator / denominator) - r);
    }
    float numerator = r * reduced;
    const float denominator = float_at(rt, 0x08CB63B0u) - reduced;
    numerator = numerator / denominator;
    const float corrected = base - ((upper - numerator) - lower);
    if (exponent < -125) {
        const u32 bits = std::bit_cast<u32>(corrected) + (static_cast<u32>(exponent + 100) << 23);
        return std::bit_cast<float>(bits) * float_at(rt, 0x08CB63B4u);
    }
    return std::bit_cast<float>(std::bit_cast<u32>(corrected) + (static_cast<u32>(exponent) << 23));
}

void func_08B6AB30(Runtime &rt, AllegrexContext &ctx) {
    const float x = ctx.fpr[12];
    const u32 bits = std::bit_cast<u32>(x);
    const u32 magnitude = bits & 0x7FFFFFFFu;
    if (magnitude > 0x7F800000u) {  // NaN: x + x, the PSP's default quiet NaN
        ctx.fpr[12] = x + x;
        ctx.fpr[0] = ctx.fpr[12];
        return;
    }
    if (magnitude == 0x7F800000u) {  // infinity: +inf passes through, -inf is 0
        if ((bits >> 31) != 0u) ctx.fpr[12] = 0.0f;
        ctx.fpr[0] = ctx.fpr[12];
        return;
    }
    if (static_cast<s32>(0x42B17217u) < static_cast<s32>(bits)) {  // x > 88.87 (the raw bits, signed)
        ctx.fpr[12] = float_at(rt, 0x08CB6384u);
        ctx.fpr[0] = ctx.fpr[12];
        return;
    }
    if ((bits >> 31) != 0u && magnitude > 0x42CFF1B5u) {  // x < -103.97
        ctx.fpr[12] = 0.0f;
        ctx.fpr[0] = ctx.fpr[12];
        return;
    }
    if (magnitude > 0x3EB17218u) {  // |x| > 0.34657
        if (magnitude > 0x3F851591u) {  // |x| > 1.0397
            const u32 sign = bits >> 31;
            float scaled = x * float_at(rt, 0x08CB6388u);
            scaled = scaled + float_at(rt, 0x08C96200u + sign * 4u);
            const s32 steps = gt::trunc_word(scaled);  // trunc.w.s
            const float count = static_cast<float>(steps);  // cvt.s.w
            const float upper = count * float_at(rt, 0x08CB6390u);
            const float lower = count * float_at(rt, 0x08CB638Cu);
            const float rest = x - lower;
            ctx.fpr[12] = kernel_polynomial(rt, steps, rest - upper, upper, rest);
        } else {
            const u32 sign = bits >> 31;
            const float first = float_at(rt, 0x08C96210u + sign * 4u);
            const float second = float_at(rt, 0x08C96208u + sign * 4u);
            const float rest = x - first;
            ctx.fpr[12] = kernel_polynomial(rt, static_cast<s32>(1u - 2u * sign), rest - second, second, rest);
        }
        ctx.fpr[0] = ctx.fpr[12];
        return;
    }
    if (magnitude > 0x317FFFFFu) {  // 1.0e-9 < |x|: no reduction
        ctx.fpr[12] = kernel_polynomial(rt, 0, x, 0.0f, 0.0f);
        ctx.fpr[0] = ctx.fpr[12];
        return;
    }
    {
        const float shifted = x + float_at(rt, 0x08CB6394u);
        const float small = float_at(rt, 0x08CB6398u);
        if (small < shifted) {
            ctx.fpr[12] = x + small;
            ctx.fpr[0] = ctx.fpr[12];
            return;
        }
        ctx.fpr[12] = kernel_polynomial(rt, 0, x, 0.0f, 0.0f);
        ctx.fpr[0] = ctx.fpr[12];
    }
}

} // namespace
} // namespace new_batch_main_989
} // namespace gt::game

#define NEW989(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_989::name, gt::ReturnKind::kind)
NEW989(0x08B6AB30u, func_08B6AB30, Float);
NEW989(0x088C2E20u, func_088C2E20, Word);
NEW989(0x088DC974u, func_088DC974, Word);
NEW989(0x089112C8u, func_089112C8, Word);
