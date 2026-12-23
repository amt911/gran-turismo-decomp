// Hot batch 320: functions no route reaches (arbitrary control flow: several exits, tail calls, loops and FPU arithmetic),
// drafted from `tools.disasm` with a register-level emitter (pipeline/bodyg.py: labels and gotos over the same register-level operations as bodyx), read against the asm and verified
// by synthetic cases.
// No names: none has evidence.
// Two of them (0x08B31000, 0x08B40DD8) are rewritten as structured C from the disassembly (structured rewrites, batch 89), the ones the synthetic gate compares;
// the other emitter bodies were never compared by it (registrations commented out or not comparable) and stay as they are.
// 0x08C72194 are rewritten as structured C from the disassembly (structured rewrites, batch 90) and registered: the synthetic gate compares them in the garage / challenge / dirt / manual / challenge2 scenes.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <algorithm>
#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>
#include <utility>

namespace gt::game {
namespace hot_batch_320 {
namespace {

using namespace gt::game::hot;

std::uint32_t sext(std::uint32_t value, unsigned bits) {
    const unsigned shift = 32u - bits;
    return static_cast<std::uint32_t>(static_cast<std::int32_t>(value << shift) >> shift);
}
std::uint32_t sra(std::uint32_t value, unsigned bits) { return static_cast<std::uint32_t>(static_cast<std::int32_t>(value) >> bits); }
// `ins value, source, position, 1`: the bit at `position` replaced by source's lowest bit.
constexpr std::uint32_t ins(std::uint32_t value, std::uint32_t source, unsigned position) {
    return (value & ~(1u << position)) | ((source & 1u) << position);
}
// `trunc.w.s` as the recompiled baseline does it: NaN and +inf give 0x7FFFFFFF, -inf 0x80000000, finite values
// truncate toward zero and clamp to the int32 range.
std::uint32_t trunc_to_word(float value) {
    if (std::isnan(value)) return 0x7FFFFFFFu;
    const double t = std::trunc(static_cast<double>(value));
    if (t >= 2147483647.0) return 0x7FFFFFFFu;
    if (t <= -2147483648.0) return 0x80000000u;
    return static_cast<std::uint32_t>(static_cast<std::int32_t>(t));
}
void jump(psprecomp::AllegrexContext &ctx, std::uint32_t target) { ctx.pc = target; }
// A `jal` with the registers as they stand (the caller's frame already open); v0 / v1 / f0 back as the callee left them.
void call_here(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t target) {
    const GuestResult result = call_guest(rt, ctx, target, {}, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}

using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call with the argument registers set like the original sets them before the jal (a0-a3, t0-t3 in order): what the callee
// does not take stays as the caller had it; v0 / v1 / f0 afterwards are the callee's.
u32 call_set(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

// Where the prologue of a function stores a callee-saved register: `reg` 0-31 is a general register, 32-63 a floating one (32 + its number).
struct SavedSlot {
    unsigned reg;
    u32 offset;
};

// The callee-saved registers (s0-s7, fp, f20-f31) a function keeps values in, and the stores of its prologue: the rewrite stores them where the asm
// does (a callee can read the stack below its caller's frame), sets the registers as the asm does because callees can read them too, and gives
// the caller's values back when it returns.
class SavedRegisters {
public:
    SavedRegisters(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, GuestFrame &frame, std::initializer_list<SavedSlot> slots) : ctx_(ctx) {
        for (unsigned i = 0; i < 8; ++i) gpr_[i] = ctx.gpr[16 + i];
        fp_ = ctx.gpr[30];
        for (unsigned i = 0; i < 12; ++i) fpr_[i] = ctx.fpr[20 + i];
        for (const SavedSlot &slot : slots) {
            if (slot.reg < 32u) put(rt, frame.at(slot.offset), ctx.gpr[slot.reg]);
            else put_float(rt, frame.at(slot.offset), ctx.fpr[slot.reg - 32u]);
        }
    }
    ~SavedRegisters() {
        for (unsigned i = 0; i < 8; ++i) ctx_.gpr[16 + i] = gpr_[i];
        ctx_.gpr[30] = fp_;
        for (unsigned i = 0; i < 12; ++i) ctx_.fpr[20 + i] = fpr_[i];
    }
    SavedRegisters(const SavedRegisters &) = delete;
    SavedRegisters &operator=(const SavedRegisters &) = delete;

private:
    psprecomp::AllegrexContext &ctx_;
    u32 gpr_[8];
    u32 fp_;
    float fpr_[12];
};

u32 signed_half(psprecomp::Runtime &rt, u32 address) {
    return static_cast<u32>(static_cast<s32>(static_cast<std::int16_t>(rt.memory().load16(address))));
}

// A guest call with integer arguments (a0-a3, t0-t3) and float ones ($f12, $f13, ...), and a float result in $f0.
float call_float(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments, std::initializer_list<float> floats) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    reg = 12u;
    for (const float value : floats) ctx.fpr[reg++] = value;
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.f0;
}



// A `lw v0, slot(vtable); jalr v0` call with the argument registers set as the original sets them: the callee starts with v0 = its own address.
u32 call_virtual(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_indirect(rt, ctx, target, arguments);
}

} // namespace

#define G ctx.gpr
#define load8(address) rt.memory().load8(address)
#define load16(address) rt.memory().load16(address)
#define store8(address, value) rt.memory().store8((address), static_cast<std::uint8_t>(value))
#define store16(address, value) rt.memory().store16((address), static_cast<std::uint16_t>(value))

// 0x08978D3C (a0 = self, a1 = an argument passed to the calls): 0x08B344E0 with self+0x20, 0x08BEDF34 with self+0x18, the
// argument and the frame's first word as the list head, then 0x08B3457C with self+0x20. The frame's first word is a list head that
// points to itself; the walk over the nodes (word +0) ends when a node is the head again. A node is skipped when the words at
// self+0x74 and self+0x78 match the ones at self+0x7C and self+0x80 (the pair test); otherwise bit (self+0x80 - 1) of the bitmap at
// word(self+0x7C) decides: when it is set, the node's word +8 (0x08A5BB7C with 0x08CA2F7C first when it is 0) gets the vtable call
// at +0x108. The walk ends with 0x08BEDD64(head).
void func_08978D3C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { std::uint32_t tail = 0u; { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x24u), G[31]); put(rt, frame.at(0x20u), G[20]); put(rt, frame.at(0x1Cu), G[19]); G[17] = G[4] + 0x20u; G[18] = G[4]; G[4] = G[17]; G[16] = G[5]; put(rt, frame.at(0x0u), frame.at(0u)); put(rt, frame.at(0x4u), frame.at(0u)); call_here(rt, ctx, 0x08B344E0u); G[5] = G[16]; G[6] = frame.at(0u); G[4] = G[18] + 0x18u; call_here(rt, ctx, 0x08BEDF34u); G[4] = G[17]; call_here(rt, ctx, 0x08B3457Cu); G[17] = word(rt, frame.at(0x0u)); { const bool tk = frame.at(0u) == G[17]; G[20] = G[18] + 0x74u; if (tk) goto L_08978E10; } G[19] = G[18] + 0x7Cu; G[6] = word(rt, G[18] + 0x7Cu); L_08978DA0: ; G[2] = word(rt, G[18] + 0x74u); G[4] = word(rt, G[20] + 0x4u); { const bool tk = G[2] != G[6]; G[3] = word(rt, G[19] + 0x4u); if (tk) goto L_08978E38; } { const bool tk = G[4] != G[3]; G[2] = G[3] + 0xFFFFFFFFu; if (tk) goto L_08978E3C; } G[17] = word(rt, G[17] + 0x0u); goto L_08978E08; L_08978DC0: ; G[3] = G[3] + 0xFFFFFFFCu; L_08978DC4: ; G[3] = word(rt, G[3] + 0x0u); G[2] = 0x1u; G[2] = G[2] << (G[4] & 31u); G[2] = G[2] & G[3]; if (G[2] == 0u) { G[17] = word(rt, G[17] + 0x0u); goto L_08978E08; } G[16] = word(rt, G[17] + 0x8u); if (G[16] != 0u) { G[3] = word(rt, G[16] + 0x0u); goto L_08978DF8; } G[4] = 0x08CA0000u; G[4] = 0x08CA2F7Cu; call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16] + 0x0u); L_08978DF8: ; G[2] = word(rt, G[3] + 0x108u); { const std::uint32_t tg = G[2]; G[4] = G[16]; call_here(rt, ctx, tg); } G[17] = word(rt, G[17] + 0x0u); L_08978E08: ; if (frame.at(0u) != G[17]) { G[6] = word(rt, G[18] + 0x7Cu); goto L_08978DA0; } L_08978E10: ; G[4] = frame.at(0u); call_here(rt, ctx, 0x08BEDD64u); goto exit_; L_08978E38: ; G[2] = G[3] + 0xFFFFFFFFu; L_08978E3C: ; G[5] = sra(G[2], 31); G[4] = static_cast<std::int32_t>(G[2]) < 0 ? 1u : 0u; G[5] = G[5] >> 27; G[3] = G[3] + 0x1Eu; if (G[4] == 0u) G[3] = G[2]; G[2] = G[2] + G[5]; G[3] = sra(G[3], 5); G[2] = G[2] & 0x1Fu; G[2] = G[2] - G[5]; G[3] = G[3] << 2; G[3] = G[6] + G[3]; { const bool tk = static_cast<std::int32_t>(G[2]) >= 0; G[4] = G[2]; if (tk) goto L_08978DC4; } G[4] = G[2] + 0x20u; goto L_08978DC0;  exit_: ; G[17] = word(rt, frame.at(0x14u)); G[18] = word(rt, frame.at(0x18u)); G[16] = word(rt, frame.at(0x10u)); G[20] = word(rt, frame.at(0x20u)); G[19] = word(rt, frame.at(0x1Cu)); } } if (tail != 0u) jump(ctx, tail); } }
// 0x08C35920 (a0 = the slot to fill (12-byte element: word +0, string pointer +4, byte +8), a1 = the element being inserted; v0 = byte(a1 + 8)): the unguarded linear insert of a sort. The previous element
// (slot - 0xC) is shifted up (word, string assigned with 0x08A5BAD8, byte) while the inserted one sorts before it: by the signed word at (string pointer + 0x14), and on a tie by
// 0x08B35FD8(word +0 of the inserted, word +0 of the previous) < 0. A null string pointer reports 0x08A5BB7C(0x08CB39CC) first (each comparison reads the pointers again, as the asm does).
// The inserted element is then stored at the slot.
void func_08C35920(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    constexpr u32 kError = 0x08CB39CCu;
    u32 slot = ctx.gpr[4];
    const u32 value = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{21u, 0x14u}, {20u, 0x10u}, {19u, 0xCu}, {18u, 0x8u}, {31u, 0x18u}, {17u, 0x4u}, {16u, 0x0u}});
    ctx.gpr[21] = 0x08CB0000u;
    ctx.gpr[20] = value;
    ctx.gpr[19] = slot;
    u32 previous = slot - 0xCu;
    ctx.gpr[18] = previous;
    // the two strings' lengths, with the null-pointer reports in the asm's order; returns {value's, previous's}
    const auto keys = [&](s32 &value_key, s32 &previous_key, u32 &previous_string) {
        u32 value_string = word(rt, value + 4u);
        ctx.gpr[17] = value_string;
        if (value_string == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {kError});
        previous_string = word(rt, previous + 4u);
        ctx.gpr[16] = previous_string;
        if (previous_string == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {kError});
        value_key = static_cast<s32>(word(rt, value_string + 0x14u));
        previous_key = static_cast<s32>(word(rt, previous_string + 0x14u));
    };
    for (;;) {
        s32 value_key, previous_key;
        u32 previous_string;
        keys(value_key, previous_key, previous_string);
        bool shift = value_key < previous_key;
        if (!shift) {
            keys(value_key, previous_key, previous_string);
            if (!(previous_key < value_key)) {
                const u32 first = word(rt, value);
                const u32 second = word(rt, previous);
                ctx.gpr[17] = first;
                ctx.gpr[16] = second;
                shift = static_cast<s32>(call_set(rt, ctx, 0x08B35FD8u, {first, second})) < 0;
            }
        }
        if (!shift) break;
        put(rt, slot, word(rt, previous));
        ctx.gpr[16] = word(rt, previous);
        if (slot + 4u != previous + 4u) call_set(rt, ctx, 0x08A5BAD8u, {slot + 4u, word(rt, previous + 4u)});
        ctx.gpr[2] = load8(previous + 8u);
        store8(slot + 8u, ctx.gpr[2]);
        slot = previous;
        ctx.gpr[19] = slot;
        previous -= 0xCu;
        ctx.gpr[18] = previous;
    }
    put(rt, slot, word(rt, value));
    ctx.gpr[17] = word(rt, value);
    if (slot + 4u != value + 4u) call_set(rt, ctx, 0x08A5BAD8u, {slot + 4u, word(rt, value + 4u)});
    ctx.gpr[2] = load8(value + 8u);
    store8(slot + 8u, ctx.gpr[2]);
}

// 0x08959B58 (a0 = the object; v0 = the last record address): for i = 0, 1, 2: a target value (i = 0: 0x089564E4(object); 1: 0x089564D8(object); 2: the float at
// word(object + 8) + 0x6E0) and the record 0x08959180(word(object), byte [word(object + 8)]) + i * 4 whose floats +0x7C (position) and +0x8C (rate) are advanced: with
// the gains g1 = [0x08CF3570 + i * 4] and g2 = [0x08CF3588 + i * 4], d = (g1 * (target - position) - g2 * rate) * k (k = the constant 0x3C88AB7C): rate += d, position += rate * k.
void func_08959B58(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    GuestFrame frame(ctx, 0x40u);
    SavedRegisters saved(rt, ctx, frame, {{30u, 0x20u}, {23u, 0x1Cu}, {20u, 0x10u}, {17u, 0x4u}, {31u, 0x24u}, {22u, 0x18u}, {21u, 0x14u}, {19u, 0xCu}, {18u, 0x8u}, {16u, 0x0u}, {52u, 0x30u}});
    const float k = std::bit_cast<float>(0x3C88AB7Cu);
    const u32 state = word(rt, object + 8u);
    const u32 state_byte = load8(state);
    for (u32 i = 0; i < 3u; ++i) {
        float target = 0.0f;
        if (i == 0u) {
            call_float(rt, ctx, 0x089564E4u, {object}, {});
            target = ctx.fpr[0];
        } else if (i == 1u) {
            call_float(rt, ctx, 0x089564D8u, {object}, {});
            target = ctx.fpr[0];
        } else {
            target = float_at(rt, state + 0x6E0u);
        }
        const u32 record = call_set(rt, ctx, 0x08959180u, {word(rt, object), state_byte}) + 4u * i;
        const float position = float_at(rt, record + 0x7Cu);
        const float gain_position = float_at(rt, 0x08CF3570u + 4u * i);
        const float gain_rate = float_at(rt, 0x08CF3588u + 4u * i);
        const float rate = float_at(rt, record + 0x8Cu);
        float delta = psp_mul(gain_position, target - position) - psp_mul(gain_rate, rate);
        delta = psp_mul(delta, k);
        const float new_rate = rate + delta;
        put_float(rt, record + 0x8Cu, new_rate);
        put_float(rt, record + 0x7Cu, position + psp_mul(new_rate, k));
        ctx.gpr[2] = record;
    }
}
// The siblings 0x08C696CC (finisher 0x08B61CDC) and 0x08C69864 (finisher 0x08B61A80), same builder 0x08C684A4 (a0, a1 / a2 = pointers to two word pairs, a3, t0 / t1 = three more arguments; v0 / v1 = the pair kept at frame + 0xC): the same shape as 0x08C64BB4 with different
// finishers: copies the pairs to frame + 0x1C and frame + 0x14, sets the word at frame + 8 to 0x08D77498 + 0xC and runs 0x08C75840(frame + 8, 0x20) and
// builder(a0, frame + 0x1C, frame + 0x14, a3, t0, frame + 8), whose result pair is stored at frame + 0x1C / +0x20 and +0x30 / +0x34. Then 0x08B5C230() (answer at frame + 4) and
// finisher(word(frame + 8), t1, t0, frame + 4); the pair at frame + 0x1C is copied to frame + 0xC. When word(frame + 8) - 0xC is not 0x08D77498, 0x08B60804(word(frame + 8) - 4, -1) is asked
// and, if it is not above 0, 0x08C74884(word(frame + 8) - 0xC, frame) runs. Result: the pair at frame + 0xC.
static void build_pair(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 builder, u32 finisher) {
    constexpr u32 kShared = 0x08D77498u;
    const u32 first_argument = ctx.gpr[4];
    const u32 first_pair = ctx.gpr[5];
    const u32 second_pair = ctx.gpr[6];
    const u32 fourth = ctx.gpr[7];
    const u32 fifth = ctx.gpr[8];
    const u32 sixth = ctx.gpr[9];
    GuestFrame frame(ctx, 0x70u);
    SavedRegisters saved(rt, ctx, frame, {{23u, 0x5Cu}, {22u, 0x58u}, {21u, 0x54u}, {20u, 0x50u}, {17u, 0x44u}, {16u, 0x40u}, {31u, 0x60u}, {19u, 0x4Cu}, {18u, 0x48u}});
    ctx.gpr[23] = kShared;
    ctx.gpr[22] = sixth;
    ctx.gpr[21] = frame.at(8u);
    ctx.gpr[20] = fifth;
    ctx.gpr[17] = fourth;
    ctx.gpr[16] = first_argument;
    const u32 second_low = word(rt, second_pair);
    const u32 first_high = word(rt, first_pair + 4u);
    const u32 first_low = word(rt, first_pair);
    const u32 second_high = word(rt, second_pair + 4u);
    put(rt, frame.at(0x20u), first_high);
    put(rt, frame.at(0x18u), second_high);
    put(rt, frame.at(0x1Cu), first_low);
    put(rt, frame.at(0x14u), second_low);
    put(rt, frame.at(8u), kShared + 0xCu);
    call_set(rt, ctx, 0x08C75840u, {frame.at(8u), 0x20u});
    call_set(rt, ctx, builder, {first_argument, frame.at(0x1Cu), frame.at(0x14u), fourth, fifth, frame.at(8u)});
    put(rt, frame.at(0x1Cu), ctx.gpr[2]);
    put(rt, frame.at(0x20u), ctx.gpr[3]);
    put(rt, frame.at(0x30u), ctx.gpr[2]);
    put(rt, frame.at(0x34u), ctx.gpr[3]);
    const u32 record = word(rt, frame.at(8u));
    ctx.gpr[16] = record;
    put(rt, frame.at(4u), call_set(rt, ctx, 0x08B5C230u, {}));
    call_set(rt, ctx, finisher, {record, sixth, fifth, frame.at(4u)});
    const u32 current = word(rt, frame.at(8u));
    const u32 result_low = word(rt, frame.at(0x1Cu));
    const u32 result_high = word(rt, frame.at(0x20u));
    const u32 base = current - 0xCu;
    ctx.gpr[16] = base;
    put(rt, frame.at(0xCu), result_low);
    put(rt, frame.at(0x10u), result_high);
    if (base != kShared) {
        if (static_cast<s32>(call_set(rt, ctx, 0x08B60804u, {current - 4u, 0xFFFFFFFFu})) <= 0) call_set(rt, ctx, 0x08C74884u, {base, frame.at(0u)});
    }
    ctx.gpr[18] = word(rt, frame.at(0xCu));
    ctx.gpr[19] = word(rt, frame.at(0x10u));
    ctx.gpr[2] = ctx.gpr[18];
    ctx.gpr[3] = ctx.gpr[19];
}

void func_08C696CC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { build_pair(rt, ctx, 0x08C684A4u, 0x08B61CDCu); }
void func_08C69864(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { build_pair(rt, ctx, 0x08C684A4u, 0x08B61A80u); }

// 0x089B7CF8 (a0 = the object, a1 = a pass-through argument, a2 = a pointer to a byte array, a3 = a limit; v0 as the registers leave it, or a tail call to 0x089B7C80(object,
// a1, 0)): with word(object + 0x124) set, walks the nodes of the list headed by word(word(object + 0x124) + 0xF4) (next node 0x08968A38) for at most min(a3, 0x08B2080C(object + 0x138))
// steps; the node whose index equals the word +0x138 and whose byte is set marks the walk. Every node whose word +0xE0 lacks bit 0x1000 is given its byte of the array through
// 0x08968850(node, byte) and counts a step. When a byte at the marked index was non-zero the walk ends with the tail call. v0 is the head word when the step count is 0 or less,
// 1 when the nodes ran out first, 0 when the steps did.
namespace {
bool walk_flagged_nodes(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 &tail_object, u32 &tail_argument) {
    const u32 object = ctx.gpr[4];
    const u32 argument = ctx.gpr[5];
    const u32 bytes = ctx.gpr[6];
    const s32 limit = static_cast<s32>(ctx.gpr[7]);
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{23u, 0x1Cu}, {21u, 0x14u}, {19u, 0xCu}, {16u, 0x0u}, {31u, 0x20u}, {22u, 0x18u}, {20u, 0x10u}, {18u, 0x8u}, {17u, 0x4u}});
    ctx.gpr[2] = word(rt, object + 0x124u);
    if (ctx.gpr[2] == 0u) return false;
    const u32 list = object + 0x138u;
    const u32 marked_index = word(rt, list);
    const s32 count = static_cast<s32>(call_set(rt, ctx, 0x08B2080Cu, {list}));
    s32 steps = limit;
    if (!(limit < count)) steps = static_cast<s32>(call_set(rt, ctx, 0x08B2080Cu, {list}));
    u32 node = word(rt, word(rt, object + 0x124u) + 0xF4u);
    ctx.gpr[2] = node;
    if (steps <= 0) return false;
    if (node == 0u) return false;
    u32 index = 0u;
    bool marked = false;
    for (;;) {
        if ((word(rt, node + 0xE0u) & 0x1000u) == 0u) {
            const u32 address = bytes + index;
            if (index == marked_index && load8(address) != 0u) marked = true;
            const u32 value = load8(address);
            ++index;
            call_set(rt, ctx, 0x08968850u, {node, value});
        }
        node = call_set(rt, ctx, 0x08968A38u, {node});
        if (!(static_cast<s32>(index) < steps)) {
            ctx.gpr[2] = 0u;
            break;
        }
        ctx.gpr[2] = 1u;
        if (node == 0u) break;
    }
    if (!marked) return false;
    tail_object = object;
    tail_argument = argument;
    return true;
}
} // namespace
void func_089B7CF8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    u32 tail_object = 0u;
    u32 tail_argument = 0u;
    if (walk_flagged_nodes(rt, ctx, tail_object, tail_argument)) call_set(rt, ctx, 0x089B7C80u, {tail_object, tail_argument, 0u});
}
// 0x08A265F8 (a0 = the destination object, a1 = a count, a2 = a pointer to a handle; v0 = the last callee's): nothing for a count of 0 or less. Otherwise the virtual +0x54 of the object word(a2)
// (the string 0x08CAAFBC reports a missing one through 0x08A5BB7C) gives a value f; with the object at 0x08D6950C in use f is replaced by 0x08B48EAC(0x08D6950C, f * the constant 0x3E8E38E4);
// 0x08B48BFC(0x08D6950C) and the text 0x08CAB284 format (0x08B37640) the text (int)(f * 10 + 0.5) into the temporary at frame + 0xC; it is copied into frame + 4 (0x08B85EB8), converted with
// 0x08A6D2D4 into frame + 8 and assigned over the destination (0x08A5BAD8) unless it is that temporary; the temporaries are released (0x08A5B9EC, and 0x08B60804 / 0x08B8542C
// unless the string is the static 0x08D74FD0).
void func_08A265F8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 destination = ctx.gpr[4];
    const s32 count = static_cast<s32>(ctx.gpr[5]);
    const u32 handle_slot = ctx.gpr[6];
    GuestFrame frame(ctx, 0xC0u);
    SavedRegisters saved(rt, ctx, frame, {{19u, 0x9Cu}, {31u, 0xA0u}, {18u, 0x98u}, {17u, 0x94u}, {16u, 0x90u}, {52u, 0xB0u}});
    if (count <= 0) return;
    const u32 object = word(rt, handle_slot);
    if (object == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CAAFBCu});
    call_virtual(rt, ctx, word(rt, word(rt, object) + 0x54u), {object});
    float value = ctx.fpr[0];
    constexpr u32 kSource = 0x08D6950Cu;
    if (word(rt, kSource) != 0u) {
        value = call_float(rt, ctx, 0x08B48EACu, {kSource}, {psp_mul(value, std::bit_cast<float>(0x3E8E38E4u))});
    }
    const u32 extra = call_set(rt, ctx, 0x08B48BFCu, {kSource});
    const u32 rounded = trunc_to_word(psp_mul(value, std::bit_cast<float>(0x41200000u)) + 0.5f);
    const u32 text = frame.at(0xCu);
    const u32 converted = frame.at(4u);
    const u32 result = frame.at(8u);
    call_set(rt, ctx, 0x08B37640u, {text, 0x08CAB284u, rounded, extra});
    call_set(rt, ctx, 0x08B85EB8u, {converted, text, frame.at(1u)});
    call_set(rt, ctx, 0x08A6D2D4u, {result, converted});
    ctx.gpr[5] = word(rt, result);
    if (destination != result) call_set(rt, ctx, 0x08A5BAD8u, {destination, ctx.gpr[5]});
    call_set(rt, ctx, 0x08A5B9ECu, {result});
    const u32 string = word(rt, converted);
    ctx.gpr[2] = 0x08D74FD0u;  // lui/addiu before the empty-string test
    if (string - 0xCu == 0x08D74FD0u) return;
    if (static_cast<s32>(call_set(rt, ctx, 0x08B60804u, {string - 4u, 0xFFFFFFFFu})) > 0) return;
    call_set(rt, ctx, 0x08B8542Cu, {string - 0xCu, frame.at(0u)});
}
// 0x08B059D0 (v0 = a byte, a1 = a record whose word +0 is a base, a2 = the address of a signed halfword x): the byte goes to the
// frame's first byte and the word there is passed as a stack value. The chain starts at word(a1) + 240 * x. For each node: 0x08BBBEC4 on
// node+0x38 (and on node+0x50 when the float at self+0x44 is above what it returns); bit 2 of the halfword at node+0xE2 is cleared when
// that float is <= the callee's float (the node+0x50 test with self+0x48 comes second), otherwise set. Then 0x08C46D74(node, frame+0x20,
// self) gives the next step: word(a1) + 240 * (its signed halfword), and 0 when that is negative. When the last clear happened the
// result is 0; otherwise the halfword at a2+2 gets 0x4000 and that value is returned.
void func_08B059D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 record = ctx.gpr[5];
    const u32 halfword = ctx.gpr[6];
    GuestFrame frame(ctx, 0x40u);
    SavedRegisters saved(rt, ctx, frame, {{18u, 0x38u}, {17u, 0x34u}, {16u, 0x30u}, {31u, 0x3Cu}});
    store8(frame.at(0u), ctx.gpr[2]);
    const u32 packed = word(rt, frame.at(0u));
    const u32 x = signed_half(rt, halfword);
    const u32 chain_start = word(rt, record) + ((x << 8) - (x << 4));
    // The original leaves these stack copies behind; the callee reads frame+0x20 and the loop reads 0x24 and 0x28.
    put(rt, frame.at(0x20u), packed);
    put(rt, frame.at(0x24u), record);
    put(rt, frame.at(0x28u), chain_start);
    put(rt, frame.at(0xCu), 0u);
    put(rt, frame.at(8u), chain_start);
    put(rt, frame.at(4u), record);
    put(rt, frame.at(0x10u), packed);
    put(rt, frame.at(0x14u), record);
    put(rt, frame.at(0x18u), chain_start);
    put(rt, frame.at(0x1Cu), 0u);
    put(rt, frame.at(0x2Cu), 0u);
    bool keep = true;
    u32 cursor = chain_start;
    while (cursor != 0u) {
        call_set(rt, ctx, 0x08BBBEC4u, {cursor + 0x38u, cursor + 0x38u});
        if (float_at(rt, self + 0x44u) <= ctx.fpr[0]) {
            keep = false;
            store16(cursor + 0xE2u, ins(load16(cursor + 0xE2u), 0u, 2u));
        } else {
            call_set(rt, ctx, 0x08BBBEC4u, {cursor + 0x50u, cursor + 0x50u});
            if (float_at(rt, self + 0x48u) <= ctx.fpr[0]) {
                keep = false;
                store16(cursor + 0xE2u, ins(load16(cursor + 0xE2u), 0u, 2u));
            } else {
                store16(cursor + 0xE2u, load16(cursor + 0xE2u) | 4u);
            }
        }
        put(rt, frame.at(0x2Cu), cursor);
        const u32 returned = call_set(rt, ctx, 0x08C46D74u, {cursor, frame.at(0x20u), self});
        const s32 step_halfword = static_cast<std::int16_t>(returned);
        cursor = step_halfword < 0 ? 0u : word(rt, record) + ((static_cast<u32>(step_halfword) << 8) - (static_cast<u32>(step_halfword) << 4));
        put(rt, frame.at(0x28u), cursor);
    }
    if (keep) {
        const u32 bits = load16(halfword + 2u) | 0x4000u;
        store16(halfword + 2u, bits);
        ctx.gpr[2] = bits;
    } else {
        ctx.gpr[2] = 0u;
    }
}
// 0x08A010D0 (a0 = the object, a1 = the target object; v0 = the last callee's): nothing without the member word(object + 0x10C). With it: the frame block {0, 0, f, 0, f, 0, g, g, 0} at
// frame + 0x10 (f = the float member +0x18, g = the float +0x1C) is built, a = 0x089A8B68(target) and b = 0x089A8B80(target) are read, the virtual +0x110 of the target runs (target, 2), the byte
// +0x118 of the target becomes 1 and its word +0x11C the member, the virtual +0x108 runs (target, frame block of ones, 0x...), then 0x089A9654(target, frame + 0x10, 0, f12 = a, f13 = b, f14 = 0),
// 0x089A8C24(target) and the virtual +0x114 (target).
void func_08A010D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const u32 target = ctx.gpr[5];
    GuestFrame frame(ctx, 0x60u);
    SavedRegisters saved(rt, ctx, frame, {{19u, 0x3Cu}, {17u, 0x34u}, {31u, 0x40u}, {18u, 0x38u}, {16u, 0x30u}, {53u, 0x54u}, {52u, 0x50u}});
    const u32 member = word(rt, object + 0x10Cu);
    if (member == 0u) return;
    ctx.gpr[2] = 0u;
    const float first = float_at(rt, member + 0x18u);
    const float second = float_at(rt, member + 0x1Cu);
    put_float(rt, frame.at(0x20u), first);
    put_float(rt, frame.at(0x18u), first);
    put_float(rt, frame.at(0x2Cu), second);
    put(rt, frame.at(0x10u), 0u);
    put(rt, frame.at(0x14u), 0u);
    put(rt, frame.at(0x1Cu), 0u);
    put_float(rt, frame.at(0x24u), second);
    put(rt, frame.at(0x28u), 0u);
    const float width = call_float(rt, ctx, 0x089A8B68u, {target}, {});
    const float height = call_float(rt, ctx, 0x089A8B80u, {target}, {});
    call_virtual(rt, ctx, word(rt, word(rt, target) + 0x110u), {target, 2u});
    store8(target + 0x118u, 1u);
    const u32 held = word(rt, object + 0x10Cu);
    const u32 slot = word(rt, target);
    put(rt, target + 0x11Cu, held);
    const u32 callback = word(rt, slot + 0x108u);
    for (u32 i = 0; i < 4u; ++i) put_float(rt, frame.at(4u * i), 1.0f);
    call_virtual(rt, ctx, callback, {target, frame.at(0u), callback});
    call_float(rt, ctx, 0x089A9654u, {target, frame.at(0x10u), 0u}, {width, height, 0.0f});
    call_set(rt, ctx, 0x089A8C24u, {target});
    call_virtual(rt, ctx, word(rt, word(rt, target) + 0x114u), {target});
}
#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_320
} // namespace gt::game

#define HOT320(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_320::name, gt::ReturnKind::kind)
// HOT320(0x08978D3Cu, func_08978D3C, Word);  // no comparable synthetic case yet
HOT320(0x08C35920u, func_08C35920, Word);
HOT320(0x08959B58u, func_08959B58, Word);
HOT320(0x08C696CCu, func_08C696CC, Word);
HOT320(0x08C69864u, func_08C69864, Word);
HOT320(0x089B7CF8u, func_089B7CF8, Word);
HOT320(0x08A265F8u, func_08A265F8, Word);
HOT320(0x08B059D0u, func_08B059D0, Word);
HOT320(0x08A010D0u, func_08A010D0, Word);
