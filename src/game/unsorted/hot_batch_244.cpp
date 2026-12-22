// Hot batch 244: sixty-two-instruction functions no route reaches, written by hand from `tools.disasm` and verified by
// synthetic cases (handler registrations, polling waits, vector negations and static initialisers).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace hot_batch_244 {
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
// The `lui` half of an address whose `lo` is added as a signed 16-bit immediate.
constexpr std::uint32_t high_half(std::uint32_t address) { return (address + 0x8000u) & 0xFFFF0000u; }
std::uint32_t bits_of(float value) { return std::bit_cast<std::uint32_t>(value); }
void jump(psprecomp::AllegrexContext &ctx, std::uint32_t target) { ctx.pc = target; }
// Allegrex `trunc.w.s`: toward zero; NaN and out of range give 0x7FFFFFFF.
std::int32_t trunc_w_s(float value) {
    if (value < -2147483648.0f) return static_cast<std::int32_t>(0x80000000u);  // Allegrex saturates both ways
    if (!(value < 2147483648.0f)) return 0x7FFFFFFF;
    return static_cast<std::int32_t>(value);
}
// `div`: lo the quotient, hi the remainder, both toward zero; INT_MIN / -1 gives INT_MIN and 0 (no host trap), and a
// zero divisor leaves hi = the dividend and lo = -1 (dividend >= 0) or 1, as Allegrex does.
void divide(psprecomp::AllegrexContext &ctx, std::uint32_t dividend, std::uint32_t divisor) {
    const auto a = static_cast<std::int32_t>(dividend);
    const auto b = static_cast<std::int32_t>(divisor);
    if (b == 0) { ctx.lo = a >= 0 ? 0xFFFFFFFFu : 1u; ctx.hi = dividend; return; }
    if (b == -1) { ctx.lo = static_cast<std::uint32_t>(0u - dividend); ctx.hi = 0u; return; }
    ctx.lo = static_cast<std::uint32_t>(a / b);
    ctx.hi = static_cast<std::uint32_t>(a % b);
}
// A `jal` with the registers as they stand (the caller's frame already open); v0 / v1 / f0 back as the callee left them.
void call_here(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t target) {
    const GuestResult result = call_guest(rt, ctx, target, {}, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}
// The same inside a frame of `bytes` (`addiu sp, sp, -bytes; sw ra; jal; ...; jr ra`).
void call_with(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t target, std::uint32_t bytes) {
    GuestFrame frame(ctx, bytes);
    call_here(rt, ctx, target);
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

u32 signed_byte(psprecomp::Runtime &rt, u32 address) {
    return static_cast<u32>(static_cast<s32>(static_cast<std::int8_t>(rt.memory().load8(address))));
}
u32 signed_half(psprecomp::Runtime &rt, u32 address) {
    return static_cast<u32>(static_cast<s32>(static_cast<std::int16_t>(rt.memory().load16(address))));
}

} // namespace

#define G ctx.gpr
#define load8(address) rt.memory().load8(address)
#define load16(address) rt.memory().load16(address)
#define store8(address, value) rt.memory().store8((address), static_cast<std::uint8_t>(value))
#define store16(address, value) rt.memory().store16((address), static_cast<std::uint16_t>(value))

// 0x088061D8 (a0 = the holder): the object at word(holder) (none: 0x08A5BB7C(0x08C97DCC), i.e. an assert) gets 0x08A85B1C(sp, 0x64)'s text formatted
// by 0x08B86E98(object, 0x08C97DF0, sp) and the text is released (0x08A5B9EC(sp)). Then three handlers, 0x08806408, 0x08806558 and 0x08806628, are
// registered with 0x08B87108(object, name, handler) under the names 0x08C97DFC, 0x08C97E08 and 0x08C97E10 — the object is reloaded from the holder for
// each, with the same assert.
void func_088061D8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 holder = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{17u, 0x14u}, {31u, 0x18u}, {16u, 0x10u}});
    ctx.gpr[17] = holder;
    const u32 object = word(rt, holder);
    ctx.gpr[16] = object;
    if (object == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08C97DCCu});
    call_set(rt, ctx, 0x08A85B1Cu, {frame.at(0u), 0x64u});
    call_set(rt, ctx, 0x08B86E98u, {object, 0x08C97DF0u, frame.at(0u)});
    call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
    struct Registration {
        u32 name, handler;
    };
    const Registration registrations[3] = {{0x08C97DFCu, 0x08806408u}, {0x08C97E08u, 0x08806558u}, {0x08C97E10u, 0x08806628u}};
    for (const Registration &entry : registrations) {
        const u32 current = word(rt, holder);
        ctx.gpr[16] = current;
        if (current == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08C97DCCu});
        call_set(rt, ctx, 0x08B87108u, {current, entry.name, entry.handler});
    }
}
// 0x0885FD54 (a0 = the object): sets the object's byte at +0x3FDB and flushes its state word (+0x5AC) through
// 0x088D7158, 0x0885EBDC, 0x08B2E2B8 (retry), 0x088D6E9C, 0x0885E9B8, 0x08B1C47C, 0x088D5ED0, 0x088DE9CC, 0x088D9FB4
// (only when 0x088DE9CC returns non-zero) and 0x088D8154. Returns 1.
void func_0885FD54(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x10u), G[20]); G[2] = 1u; G[5] = 0u; put(rt, frame.at(0xCu), G[19]); G[19] = G[7]; put(rt, frame.at(8u), G[18]); G[18] = G[6]; put(rt, frame.at(0u), G[16]); G[16] = G[4]; put(rt, frame.at(0x14u), G[31]); put(rt, frame.at(4u), G[17]); G[3] = word(rt, G[4]); G[17] = word(rt, G[3] + 0x5ACu); store8(G[3] + 0x3FDBu, 1u); G[4] = G[17]; G[20] = G[17] + 4u; call_here(rt, ctx, 0x088D7158u); for (;;) { G[4] = G[16]; call_here(rt, ctx, 0x0885EBDCu); G[4] = 0x3E80u; if (G[2] == 0u) break; call_here(rt, ctx, 0x08B2E2B8u); } G[4] = G[17]; call_here(rt, ctx, 0x088D6E9Cu); for (;;) { G[4] = G[16]; call_here(rt, ctx, 0x0885E9B8u); G[4] = 0x3E80u; if (G[2] == 0u) break; call_here(rt, ctx, 0x08B2E2B8u); } call_here(rt, ctx, 0x08B1C47Cu); G[4] = G[20]; G[6] = G[18]; G[7] = G[19]; G[8] = 0u; call_here(rt, ctx, 0x088D5ED0u); G[4] = G[17]; call_here(rt, ctx, 0x088DE9CCu); G[4] = G[17]; if (G[2] != 0u) { G[5] = G[20]; call_here(rt, ctx, 0x088D9FB4u); G[4] = G[17]; } G[5] = 1u; call_here(rt, ctx, 0x088D8154u); G[20] = word(rt, frame.at(0x10u)); G[19] = word(rt, frame.at(0xCu)); G[18] = word(rt, frame.at(8u)); G[17] = word(rt, frame.at(4u)); G[16] = word(rt, frame.at(0u)); G[2] = 1u; } } }
// 0x08876F98 (a0 = the object): calls 0x08AB85F0(sp+0x10) and 0x088755E4(a0, sp+4, sp+0x10, 3). When the word at sp+0x18
// is at least 3 the block below runs: 0x088756F0 and, when it is non-zero, 0x088757B0 on sp+4; when that is non-zero too, the
// three floats at sp+4, sp+8, sp+0xC are negated and passed to 0x088723B8. Then 0x08B60804 and, when it returns <= 0, 0x08B93554.
void func_08876F98(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x20u}, {18u, 0x28u}, {17u, 0x24u}, {31u, 0x2Cu}});
    const u32 out = frame.at(0x10u);
    const u32 scratch = frame.at(4u);
    ctx.gpr[16] = out;
    ctx.gpr[18] = scratch;
    ctx.gpr[17] = object;
    ctx.gpr[4] = out;
    call_here(rt, ctx, 0x08AB85F0u);
    ctx.gpr[6] = out;
    ctx.gpr[4] = object;
    ctx.gpr[5] = scratch;
    ctx.gpr[7] = 3u;
    call_here(rt, ctx, 0x088755E4u);
    const u32 status = word(rt, frame.at(0x18u));
    ctx.gpr[2] = static_cast<s32>(status) < 3 ? 1u : 0u;
    ctx.gpr[4] = word(rt, frame.at(0x10u));
    if (static_cast<s32>(status) >= 3) {
        ctx.gpr[16] = 0x08CA0000u;
        ctx.gpr[5] = 0x08CA0070u;
        ctx.gpr[4] = ctx.gpr[17];
        ctx.gpr[6] = 0x08CA0074u;
        call_here(rt, ctx, 0x088756F0u);
        ctx.gpr[4] = ctx.gpr[17];
        if (ctx.gpr[2] != 0u) {
            ctx.gpr[5] = 0x08CA0074u;
            call_here(rt, ctx, 0x088757B0u);
            ctx.fpr[2] = float_at(rt, frame.at(4u));
            if (ctx.gpr[2] != 0u) {
                ctx.fpr[1] = float_at(rt, frame.at(8u));
                ctx.fpr[0] = float_at(rt, frame.at(0xCu));
                ctx.fpr[2] = -ctx.fpr[2];
                ctx.fpr[1] = -ctx.fpr[1];
                ctx.fpr[0] = -ctx.fpr[0];
                ctx.gpr[4] = ctx.gpr[2];
                ctx.gpr[5] = scratch;
                put_float(rt, frame.at(4u), ctx.fpr[2]);
                put_float(rt, frame.at(8u), ctx.fpr[1]);
                put_float(rt, frame.at(0xCu), ctx.fpr[0]);
                call_here(rt, ctx, 0x088723B8u);
            }
        }
        ctx.gpr[4] = word(rt, frame.at(0x10u));
    }
    ctx.gpr[2] = 0x08D75298u;
    ctx.gpr[16] = ctx.gpr[4] - 0xCu;
    if (ctx.gpr[16] != ctx.gpr[2]) {
        ctx.gpr[4] -= 4u;
        ctx.gpr[5] = 0xFFFFFFFFu;
        call_here(rt, ctx, 0x08B60804u);
        if (static_cast<s32>(ctx.gpr[2]) <= 0) {
            ctx.gpr[4] = ctx.gpr[16];
            ctx.gpr[5] = frame.at(0u);
            call_here(rt, ctx, 0x08B93554u);
        }
    }
}
// 0x088C7C40 (a0 = 1 and a1 = 0xFFFF select the reset of the table at 0x08CE30D4: entries cleared, 0x08B28DCC
// called, then the registers set as the original leaves them; the countdowns between are delays with no other effect).
// Any other case is a tail call to 0x08B28DC4 (a0 = 0x08CE30F0 when a0 = 0 and a1 = 0xFFFF).
void func_088C7C40(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    bool tail = false;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{31u, 0x4u}, {16u, 0x0u}});
        ctx.gpr[2] = 1u;
        if (ctx.gpr[4] == 1u) {
            ctx.gpr[2] = 0xFFFFu;
            if (ctx.gpr[5] == 0xFFFFu) {
                const u32 table = 0x08CE30D4u;
                ctx.gpr[16] = 0x08CE0000u;
                ctx.gpr[2] = table;
                ctx.gpr[3] = 0xFFFFFFFFu;
                ctx.gpr[4] = 0x08CE30F0u;
                put(rt, table + 0x10u, 0xFFFFFFFFu);
                put(rt, table + 0x18u, 0u);
                put(rt, table + 0x4u, 0u);
                store8(table + 0x8u, 0u);
                put(rt, table + 0xCu, 0xFFFFFFFFu);
                put(rt, table + 0x14u, 0u);
                put(rt, 0x08CE30D4u, 0u);
                call_here(rt, ctx, 0x08B28DCCu);
                ctx.gpr[4] = 3u;
                ctx.gpr[5] = 0xFFFFFFFFu;
                ctx.gpr[3] = 2u;
                for (;;) {
                    ctx.gpr[3] -= 1u;
                    ctx.gpr[2] = 4u;
                    if (ctx.gpr[3] != 0u) continue;
                    ctx.gpr[4] -= 1u;
                    ctx.gpr[3] = 2u;
                    if (ctx.gpr[4] == ctx.gpr[5]) break;
                }
                ctx.gpr[2] = 0x08CE30D4u;
                ctx.gpr[3] = 1u;
                put(rt, ctx.gpr[2] + 0xAC8u, ctx.gpr[3]);
                put(rt, ctx.gpr[2] + 0xACCu, 0u);
                put(rt, ctx.gpr[2] + 0xAC4u, ctx.gpr[3]);
            }
        } else {
            ctx.gpr[2] = 0xFFFFu;
            if (ctx.gpr[4] == 0u && ctx.gpr[5] == ctx.gpr[2]) {
                ctx.gpr[4] = 0x08CE30F0u;
                ctx.gpr[16] = word(rt, frame.at(0u));
                tail = true;
            }
        }
    }
    if (tail) jump(ctx, 0x08B28DC4u);
}
// 0x088DE8D4 (a0 = the object, a1 = its index): takes the record at object+0xC0 + a1 * 760 and, unless its word at +4 is 3,
// calls 0x088DE24C (non-zero result: return 0), 0x088DB3CC(a0, a1), then 0x088E46BC when the object's word at +0x640 is set and
// the record's +0x1C is 0; when the record's byte at +0x2B4 is set it calls 0x088D9C24 and clears it; then 0x088D9BBC and,
// when the object's word at +0x14C is set, 0x088F8A20(a0, a1). Returns 1 unless it bailed out (returns 0).
void func_088DE8D4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 index = ctx.gpr[5];
    const u32 offset = ((index << 7) - (index << 5) - index) << 3;
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}, {31u, 0xCu}});
    ctx.gpr[18] = index;
    ctx.gpr[5] = word(rt, self + 0xC0u);
    const u32 record = ctx.gpr[5] + offset;
    ctx.gpr[17] = record;
    ctx.gpr[16] = self;
    ctx.gpr[3] = word(rt, record + 4u);
    ctx.gpr[2] = 3u;
    do {
        if (ctx.gpr[3] == 3u) {
            ctx.gpr[2] = 0u;
            break;
        }
        ctx.gpr[5] = 0u;
        ctx.gpr[6] = 0u;
        call_here(rt, ctx, 0x088DE24Cu);
        const bool nonzero = ctx.gpr[2] != 0u;
        ctx.gpr[2] = 0u;
        if (!nonzero) break;
        ctx.gpr[4] = self;
        ctx.gpr[5] = index;
        call_here(rt, ctx, 0x088DB3CCu);
        ctx.gpr[4] = word(rt, self + 0x640u);
        if (ctx.gpr[4] != 0u) {
            ctx.gpr[2] = word(rt, record + 0x1Cu);
            if (ctx.gpr[2] == 0u) {
                ctx.gpr[5] = index;
                call_here(rt, ctx, 0x088E46BCu);
            }
        }
        ctx.gpr[2] = load8(record + 0x2B4u);
        ctx.gpr[4] = self;
        if (ctx.gpr[2] != 0u) {
            ctx.gpr[2] = 3u;
            put(rt, record + 0x2C8u, ctx.gpr[2]);
            ctx.gpr[6] = word(rt, self + 0x90u);
            ctx.gpr[7] = word(rt, self + 0x94u);
            call_here(rt, ctx, 0x088D9C24u);
            put(rt, record + 0x2D0u, ctx.gpr[2]);
            put(rt, record + 0x2D4u, ctx.gpr[3]);
            store8(record + 0x2B4u, 0u);
            ctx.gpr[4] = self;
        }
        ctx.gpr[5] = 0u;
        ctx.gpr[6] = 0u;
        call_here(rt, ctx, 0x088D9BBCu);
        ctx.gpr[4] = word(rt, self + 0x14Cu);
        ctx.gpr[2] = 1u;
        if (ctx.gpr[4] != 0u) {
            ctx.gpr[5] = index;
            call_here(rt, ctx, 0x088F8A20u);
            ctx.gpr[2] = 1u;
        }
    } while (false);
}
// 0x0897E594 (a0 = 1 and a1 = 0xFFFF): registers the table at 0x08CF40D4 (0x08B28DCC, 0x08A92114 with 0x240 bytes,
// 0x0897D534) and calls 0x08BEEA60 with the word pair at 0x08C8BF18. Any other input leaves through a tail call to 0x08B28DC4
// (after a0 = 0 and a1 = 0xFFFF it sets a0 = 0x08CF4100 first).
void func_0897E594(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    bool tail = false;
    {
        GuestFrame frame(ctx, 0x20u);
        SavedRegisters saved(rt, ctx, frame, {{31u, 0x18u}, {17u, 0x14u}, {16u, 0x10u}});
        ctx.gpr[2] = 1u;
        if (ctx.gpr[4] == 1u) {
            ctx.gpr[4] = 0x08CF4100u;
            ctx.gpr[2] = 0xFFFFu;
            ctx.gpr[16] = 0x08CA0000u;
            ctx.gpr[17] = 0x08CF0000u;
            if (ctx.gpr[5] == 0xFFFFu) {
                call_here(rt, ctx, 0x08B28DCCu);
                ctx.gpr[4] = 0x08CF40D4u;
                ctx.gpr[7] = 0x0897E298u;
                ctx.gpr[8] = 0x0897F128u;
                ctx.gpr[9] = 0x0897E2BCu;
                ctx.gpr[5] = 0x08CA33B8u;
                ctx.gpr[6] = 0x240u;
                call_here(rt, ctx, 0x08A92114u);
                ctx.gpr[6] = 0x0897FCCCu;
                ctx.gpr[7] = 0x0897FC88u;
                ctx.gpr[5] = 0x08CA33B8u;
                ctx.gpr[4] = 0x08CF40C4u;
                call_here(rt, ctx, 0x0897D534u);
                ctx.gpr[3] = 0x08C90000u;
                ctx.gpr[2] = 0x08C8BF18u;
                ctx.gpr[9] = word(rt, ctx.gpr[2] + 4u);
                ctx.gpr[8] = word(rt, 0x08C8BF18u);
                ctx.gpr[4] = 0x08CF40F0u;
                ctx.gpr[5] = 0x08CA33C8u;
                ctx.gpr[7] = 0x08CF40C4u;
                ctx.gpr[6] = frame.at(0u);
                put(rt, frame.at(0u), ctx.gpr[8]);
                put(rt, frame.at(4u), ctx.gpr[9]);
                call_here(rt, ctx, 0x08BEEA60u);
            }
        } else {
            const bool zero = ctx.gpr[4] == 0u;
            ctx.gpr[4] = 0x08CF0000u;
            if (zero) {
                ctx.gpr[2] = 0xFFFFu;
                ctx.gpr[4] = 0x08CF4100u;
                if (ctx.gpr[5] == 0xFFFFu) tail = true;
            }
        }
    }
    if (tail) jump(ctx, 0x08B28DC4u);
}
// 0x089ADB38 (a0 = the slot to fill, a2 = mode, a3 = the item list): mode 0 calls 0x089AB370(frame+4), then 0x08A85B1C
// with the byte at info+0x200 as a flag, and releases the buffers through 0x08A5BAD8 and 0x08A5B9EC. Mode > 0 calls 0x089AB370,
// then the item's virtual +0x3C with the item as its argument and stores the non-zero result as a byte at info+0x200.
void func_089ADB38(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 slot_out = ctx.gpr[4];
    const u32 items = ctx.gpr[7];
    const u32 mode = ctx.gpr[6];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{17u, 0x14u}, {16u, 0x10u}, {31u, 0x1Cu}, {18u, 0x18u}});
    const u32 scratch = frame.at(4u);
    if (mode == 0u) {
        ctx.gpr[4] = scratch;
        call_here(rt, ctx, 0x089AB370u);
        const u32 item = word(rt, scratch);
        if (item == 0u) {
            ctx.gpr[4] = 0x08CA50C4u;
            call_here(rt, ctx, 0x08A5BB7Cu);
        }
        const u32 info = word(rt, item + 0x14u);
        ctx.gpr[4] = frame.at(0u);
        ctx.gpr[5] = load8(info + 0x200u) != 0u ? 1u : 0u;
        call_here(rt, ctx, 0x08A85B1Cu);
        ctx.gpr[5] = word(rt, frame.at(0u));
        if (slot_out != frame.at(0u)) {
            ctx.gpr[4] = slot_out;
            call_here(rt, ctx, 0x08A5BAD8u);
        }
        ctx.gpr[4] = frame.at(0u);
        call_here(rt, ctx, 0x08A5B9ECu);
        ctx.gpr[4] = scratch;
        call_here(rt, ctx, 0x08A5B9ECu);
    } else if (static_cast<s32>(mode) > 0) {
        ctx.gpr[4] = scratch;
        call_here(rt, ctx, 0x089AB370u);
        u32 holder = word(rt, scratch);
        if (holder == 0u) {
            ctx.gpr[4] = 0x08CA50C4u;
            call_here(rt, ctx, 0x08A5BB7Cu);
        }
        const u32 item = word(rt, items);
        holder = word(rt, holder + 0x14u);
        if (item == 0u) {
            ctx.gpr[4] = 0x08CA50BCu;
            call_here(rt, ctx, 0x08A5BB7Cu);
        }
        ctx.gpr[3] = word(rt, item);
        const u32 target = word(rt, ctx.gpr[3] + 0x3Cu);
        ctx.gpr[2] = target;
        ctx.gpr[4] = item;
        call_here(rt, ctx, target);
        ctx.gpr[2] = ctx.gpr[2] != 0u ? 1u : 0u;
        store8(holder + 0x200u, ctx.gpr[2]);
        ctx.gpr[4] = scratch;
        call_here(rt, ctx, 0x08A5B9ECu);
    }
}
// 0x089ADD40 (a0 = the slot to fill, a2 = mode, a3 = the item list): mode 0 calls 0x089AB370(frame+4), then
// 0x089775D8(info) (its float result kept in f12), 0x08A87EEC and the releases 0x08A5BAD8 and 0x08A5B9EC. Mode > 0 calls
// 0x089AB370, then the item's virtual +0x54, keeps its float result in f12, and calls 0x08977610(holder) and 0x08A5B9EC.
void func_089ADD40(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 slot_out = ctx.gpr[4];
    const u32 items = ctx.gpr[7];
    const u32 mode = ctx.gpr[6];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{17u, 0x14u}, {16u, 0x10u}, {31u, 0x1Cu}, {18u, 0x18u}});
    const u32 scratch = frame.at(4u);
    if (mode == 0u) {
        ctx.gpr[4] = scratch;
        call_here(rt, ctx, 0x089AB370u);
        const u32 item = word(rt, scratch);
        if (item == 0u) {
            ctx.gpr[4] = 0x08CA50C4u;
            call_here(rt, ctx, 0x08A5BB7Cu);
        }
        ctx.gpr[4] = word(rt, item + 0x14u);
        call_here(rt, ctx, 0x089775D8u);
        ctx.fpr[12] = ctx.fpr[0];
        ctx.gpr[4] = frame.at(0u);
        call_here(rt, ctx, 0x08A87EECu);
        ctx.gpr[5] = word(rt, frame.at(0u));
        if (slot_out != frame.at(0u)) {
            ctx.gpr[4] = slot_out;
            call_here(rt, ctx, 0x08A5BAD8u);
        }
        ctx.gpr[4] = frame.at(0u);
        call_here(rt, ctx, 0x08A5B9ECu);
        ctx.gpr[4] = scratch;
        call_here(rt, ctx, 0x08A5B9ECu);
    } else if (static_cast<s32>(mode) > 0) {
        ctx.gpr[4] = scratch;
        call_here(rt, ctx, 0x089AB370u);
        u32 holder = word(rt, scratch);
        if (holder == 0u) {
            ctx.gpr[4] = 0x08CA50C4u;
            call_here(rt, ctx, 0x08A5BB7Cu);
        }
        const u32 item = word(rt, items);
        holder = word(rt, holder + 0x14u);
        if (item == 0u) {
            ctx.gpr[4] = 0x08CA50BCu;
            call_here(rt, ctx, 0x08A5BB7Cu);
        }
        ctx.gpr[3] = word(rt, item);
        const u32 target = word(rt, ctx.gpr[3] + 0x54u);
        ctx.gpr[2] = target;
        ctx.gpr[4] = item;
        call_here(rt, ctx, target);
        ctx.fpr[12] = ctx.fpr[0];
        ctx.gpr[4] = holder;
        call_here(rt, ctx, 0x08977610u);
        ctx.gpr[4] = scratch;
        call_here(rt, ctx, 0x08A5B9ECu);
    }
}
// 0x08A7111C (a0 = the object, a1 = the destination buffer, a2 = a count): 0x08A71064(object, destination, count) is tried first and a nonzero
// answer returns 0. Otherwise the object's buffer at +0x18 is copied backwards into the destination one byte at a time, at most count bytes; when
// the buffer empties first, the object's next node at +0x14 (0x08A5BB7C(0x08CB09F4) when null) runs its virtual +0x110(node, destination +
// written, count - written) and the total written is returned.
void func_08A7111C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4], destination = ctx.gpr[5], count = ctx.gpr[6];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{19u, 0xCu}, {18u, 0x8u}, {17u, 0x4u}, {31u, 0x14u}, {20u, 0x10u}, {16u, 0x0u}});
    ctx.gpr[19] = destination;
    ctx.gpr[18] = object;
    ctx.gpr[17] = count;
    if (call_set(rt, ctx, 0x08A71064u, {object, destination, count}) != 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    if (count == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    const u32 buffer = object + 0x18u;
    u32 written = 0u;
    while (word(rt, buffer + 0x4u) != word(rt, buffer)) {
        const u32 cursor = word(rt, buffer + 0x4u);
        const u32 byte = load8(cursor - 0x1u);
        put(rt, buffer + 0x4u, cursor - 0x1u);
        store8(destination + written, byte);
        ++written;
        if (count == written) {
            ctx.gpr[2] = written;
            return;
        }
    }
    const u32 node = word(rt, object + 0x14u);
    u32 vtable;
    if (node != 0u) {
        vtable = word(rt, node);
    } else {
        call_set(rt, ctx, 0x08A5BB7Cu, {0x08CB09F4u});
        vtable = word(rt, node);
    }
    const u32 result = call_set(rt, ctx, word(rt, vtable + 0x110u), {node, destination + written, count - written});
    ctx.gpr[2] = written + result;
}
// 0x08A986F4 (a0 = a table of item pointers at +0x14, a2/a3 = the key pair, a4/a5 = the search bounds): binary search
// over [a4, a5) of the table: each probe calls the item's virtual +0x50(item) and compares its two result words (v0, v1)
// with the key pair. Returns the index found, or -1 when no probe matches.
void func_08A986F4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x1Cu), G[23]); G[23] = 0x08CB0000u; put(rt, frame.at(0x18u), G[22]); G[22] = G[4]; put(rt, frame.at(0x14u), G[21]); G[21] = G[9]; put(rt, frame.at(0x10u), G[20]); G[20] = G[8]; put(rt, frame.at(0xCu), G[19]); G[19] = G[7]; put(rt, frame.at(8u), G[18]); G[18] = G[6]; put(rt, frame.at(0x20u), G[31]); put(rt, frame.at(4u), G[17]); put(rt, frame.at(0u), G[16]); G[17] = 0xFFFFFFFFu; while (G[21] != G[20]) { G[3] = G[21] - G[20]; G[2] = G[3] >> 31; G[2] += G[3]; G[2] = sra(G[2], 1); G[3] = word(rt, G[22] + 0x14u); G[17] = G[20] + G[2]; G[4] = G[17] << 2; G[3] += G[4]; G[16] = word(rt, G[3]); G[4] = 0x08CB2328u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x50u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[4] = G[19] < G[3] ? 1u : 0u; if (G[2] == G[18] && G[3] == G[19]) { G[2] = G[17]; goto done; } if (G[4] != 0u) { G[21] = G[17]; G[17] = 0xFFFFFFFFu; continue; } G[4] = G[18] < G[2] ? 1u : 0u; if (G[19] == G[3] && G[4] != 0u) { G[21] = G[17]; G[17] = 0xFFFFFFFFu; continue; } G[20] = G[17] + 1u; G[17] = 0xFFFFFFFFu; } G[2] = G[17]; done: G[23] = word(rt, frame.at(0x1Cu)); G[22] = word(rt, frame.at(0x18u)); G[21] = word(rt, frame.at(0x14u)); G[20] = word(rt, frame.at(0x10u)); G[19] = word(rt, frame.at(0xCu)); G[18] = word(rt, frame.at(8u)); G[17] = word(rt, frame.at(4u)); G[16] = word(rt, frame.at(0u)); } } }
// 0x08AA17F8 (a1 = 1, a0 = the output, a2 = the slot holding an object): calls the object's virtual +0xC, then
// 0x08B85EB8, 0x08A5CEB8 and, for the two words at sp+4 and sp+8, 0x08B60804 and 0x08B8542C when the result is <= 0 (each
// only when the pointer differs from 0x08D74FD0).
void func_08AA17F8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{17u, 0x14u}, {31u, 0x18u}, {16u, 0x10u}});
    const u32 scratch = frame.at(4u);
    ctx.gpr[2] = 1u;
    ctx.gpr[17] = scratch;
    if (ctx.gpr[5] == 1u) {
        const u32 object = word(rt, ctx.gpr[6]);
        ctx.gpr[16] = object;
        ctx.gpr[4] = 0x08CB28D0u;
        if (object == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
        const u32 info = word(rt, object);
        ctx.gpr[3] = info;
        ctx.gpr[5] = object;
        ctx.gpr[2] = word(rt, info + 0xCu);
        ctx.gpr[4] = frame.at(8u);
        call_here(rt, ctx, ctx.gpr[2]);
        ctx.gpr[5] = word(rt, frame.at(8u));
        ctx.gpr[4] = scratch;
        ctx.gpr[6] = frame.at(2u);
        call_here(rt, ctx, 0x08B85EB8u);
        ctx.gpr[7] = 0x08C8FBDCu;
        ctx.gpr[4] = 0x08CB2A14u;
        ctx.gpr[5] = 0x08CB2A78u;
        ctx.gpr[8] = scratch;
        ctx.gpr[6] = 0xA3u;
        call_here(rt, ctx, 0x08A5CEB8u);
        const u32 first = word(rt, frame.at(4u));
        ctx.gpr[3] = first;
        const u32 first_ptr = first - 0xCu;
        ctx.gpr[5] = 0xFFFFFFFFu;
        ctx.gpr[4] = first - 4u;
        if (first_ptr != 0x08D74FD0u) {
            call_here(rt, ctx, 0x08B60804u);
            ctx.gpr[4] = first_ptr;
            ctx.gpr[5] = frame.at(1u);
            if (static_cast<s32>(ctx.gpr[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu);
        }
        const u32 second = word(rt, frame.at(8u));
        ctx.gpr[2] = second;
        const u32 second_ptr = second - 0xCu;
        ctx.gpr[5] = 0xFFFFFFFFu;
        ctx.gpr[4] = second - 4u;
        if (second_ptr != 0x08D74FD0u) {
            call_here(rt, ctx, 0x08B60804u);
            ctx.gpr[4] = second_ptr;
            ctx.gpr[5] = frame.at(0u);
            if (static_cast<s32>(ctx.gpr[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu);
        }
    }
}
// 0x08AE9630 (a0 < 0x20, a1 < 3, a3 >= a2 as signed): looks up the 0x08D40A38 table row for a1 and computes two sums of
// its words at +0xC/+0x10 with a2 and a3; when neither wraps or compares wrong, it stores the four result words at
// ((a1 << 5) + a0) * 16 + 0x08D40A38 (+0x8C..+0x98) and returns that address. Otherwise it reports through the assert
// helper 0x08AD83B8 (file 0x08C91AB4, line 0xB2, function 0x08C91ABC), when the flag word at 0x08CDFB3C is set.
void func_08AE9630(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 a0 = ctx.gpr[4], a1 = ctx.gpr[5], a2 = ctx.gpr[6], a3 = ctx.gpr[7];
    GuestFrame frame(ctx, 0x10u);
    put(rt, frame.at(0u), ctx.gpr[31]);
    ctx.gpr[5] = 0x08C91AB4u;
    ctx.gpr[6] = 0xB2u;
    ctx.gpr[7] = 0x08C91ABCu;
    bool failed = a0 >= 0x20u || a1 >= 3u;
    const u32 row = 0x08D40A38u + (a1 << 4);
    if (!failed && static_cast<s32>(a3) < static_cast<s32>(a2)) failed = true;
    if (!failed) {
        const u32 low_word = word(rt, row + 0xCu);
        const u32 high_word = word(rt, row + 0x10u);
        const u32 sum = low_word + a2;
        const u32 sum2 = low_word + a3;
        const bool overflow = static_cast<s32>(sum) < static_cast<s32>(low_word) ||
                              static_cast<s32>(high_word) < static_cast<s32>(sum) ||
                              static_cast<s32>(sum2) < static_cast<s32>(low_word) ||
                              static_cast<s32>(high_word) < static_cast<s32>(sum2);
        if (overflow) {
            failed = true;
        } else {
            const u32 base = (((a1 << 5) + a0) << 4) + 0x08D40A38u;
            put(rt, base + 0x98u, sum);
            put(rt, base + 0x90u, sum2);
            put(rt, base + 0x94u, sum2 - sum + 1u);
            put(rt, base + 0x8Cu, sum);
            ctx.gpr[2] = base;
        }
    }
    if (failed) {
        ctx.gpr[3] = 0x08CE0000u;
        ctx.gpr[2] = word(rt, 0x08CDFB3Cu) & 1u;
        if (ctx.gpr[2] != 0u) {
            ctx.gpr[2] = 0x08CE0000u;
            ctx.gpr[4] = word(rt, 0x08CDFB40u);
            call_here(rt, ctx, 0x08AD83B8u);
        }
    }
}
// Stream input of one byte: clears the object's +4 "read" flag, runs the sentry, then -- when the sentry's
// byte is set -- takes the next character either from the stream's read buffer at +0x78 (advancing its
// pointer, answering 0xFFFFFFFF at the end) or through its virtual reader at vtable + 0x28, storing a
// non-EOF character at the destination and setting +4. Finally the stream state word at the base + 0x14 is
// OR-ed with 4 when nothing was read, and with 2/4 as the read ended, and handed to 0x08C54CFC; returns this.
void func_08C57324(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4], destination = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {31u, 0x18u}});
    ctx.gpr[16] = object;
    ctx.gpr[17] = destination;
    put(rt, object + 0x4u, 0u);
    call_set(rt, ctx, 0x08C55FDCu, {frame.at(0u), object, 1u});
    u32 state = 0u;
    if (load8(frame.at(0u)) != 0u) {
        const u32 buffer = word(rt, object + word(rt, word(rt, object) - 0xCu) + 0x78u);
        const u32 current = word(rt, buffer + 0x8u);
        const u32 limit = word(rt, buffer + 0xCu);
        u32 character = 0u;
        if (current < limit) {
            character = load8(current);
            put(rt, buffer + 0x8u, current + 1u);
        } else {
            const u32 reader = word(rt, word(rt, buffer) + 0x28u);
            character = call_set(rt, ctx, reader, {buffer});
        }
        if (character == 0xFFFFFFFFu) {
            state = 2u;
        } else {
            put(rt, object + 0x4u, 1u);
            store8(destination, character);
        }
    }
    if (word(rt, object + 0x4u) == 0u) state |= 4u;
    if (state != 0u) {
        const u32 base = object + word(rt, word(rt, object) - 0xCu);
        call_set(rt, ctx, 0x08C54CFCu, {base, word(rt, base + 0x14u) | state});
    }
    ctx.gpr[2] = object;
}
// 0x08B15268 (a0 = the object, a2 = a source record with a pointer at +0x50): calls 0x08B0CE58(a0), 0x08B17A98 and
// 0x08B1837C(sp+0x40, ...), copies 0x30 bytes of frame block sp+0x40 into sp+0 and the second block back, then calls
// 0x08B17AA8 with the source pointer. Returns the object (a0).
void func_08B15268(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x90u); put(rt, frame.at(0x8Cu), G[31]); put(rt, frame.at(0x88u), G[18]); G[18] = G[4]; put(rt, frame.at(0x80u), G[16]); G[16] = frame.at(0x40u); put(rt, frame.at(0x84u), G[17]); G[17] = word(rt, G[6] + 0x50u); call_here(rt, ctx, 0x08B0CE58u); G[4] = G[17]; call_here(rt, ctx, 0x08B17A98u); G[5] = G[2]; G[4] = G[16]; call_here(rt, ctx, 0x08B1837Cu); G[8] = frame.at(0u); G[6] = frame.at(0x70u); do { G[2] = word(rt, G[16]); G[3] = word(rt, G[16] + 4u); G[4] = word(rt, G[16] + 8u); G[5] = word(rt, G[16] + 0xCu); put(rt, G[8], G[2]); G[16] += 0x10u; G[8] += 0x10u; put(rt, G[8] - 0xCu, G[3]); put(rt, G[8] - 8u, G[4]); put(rt, G[8] - 4u, G[5]); } while (G[16] != G[6]); G[2] = word(rt, G[16] + 8u); G[3] = word(rt, G[16]); G[4] = word(rt, G[16] + 4u); G[7] = frame.at(0u); put(rt, G[8] + 8u, G[2]); G[6] = G[18]; G[9] = frame.at(0x30u); put(rt, G[8], G[3]); put(rt, G[8] + 4u, G[4]); do { G[2] = word(rt, G[7]); G[3] = word(rt, G[7] + 4u); G[4] = word(rt, G[7] + 8u); G[5] = word(rt, G[7] + 0xCu); put(rt, G[6], G[2]); G[7] += 0x10u; G[6] += 0x10u; put(rt, G[6] - 0xCu, G[3]); put(rt, G[6] - 8u, G[4]); put(rt, G[6] - 4u, G[5]); } while (G[7] != G[9]); G[2] = word(rt, G[7] + 8u); G[3] = word(rt, G[7]); G[5] = word(rt, G[7] + 4u); G[4] = G[17]; put(rt, G[6] + 8u, G[2]); put(rt, G[6], G[3]); put(rt, G[6] + 4u, G[5]); call_here(rt, ctx, 0x08B17AA8u); G[2] = G[18]; G[18] = word(rt, frame.at(0x88u)); G[17] = word(rt, frame.at(0x84u)); G[16] = word(rt, frame.at(0x80u)); } } }
// 0x08B4173C (a0 = the object, a3 = a record whose +8 word is a signed selector, t0 = a mode, t2 = a selector to match, t3 = a value for a3):
// modes other than 0xC return 0xC. Otherwise the object's table at +0x454 is walked: byte +0x400 + i and word +0x200 + 4i are read for i below
// word +0x480, and the first nonzero byte whose word equals the record's halfword +8 leads to a chain of two pointers whose +0x16 halfword clears the
// frame's byte +0xA when nonzero. 0x08B3F098(object + 0x8DC, _, t2, t3) then runs and its answer, when nonzero, goes to 0x08B40950(object, answer, 0x2715,
// frame, 0xC, 1).
void func_08B4173C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4], record = ctx.gpr[7], mode = ctx.gpr[8], selector = ctx.gpr[10], replacement = ctx.gpr[11];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {31u, 0x14u}});
    ctx.gpr[16] = object;
    ctx.gpr[7] = replacement;
    if (mode != 0xCu) {
        ctx.gpr[2] = 0xCu;
        return;
    }
    const u32 table = object + 0x454u;
    const u32 key = sext(load16(record + 0x8u), 16);
    const u32 count = word(rt, table + 0x480u);
    put(rt, frame.at(0x8u), 0u);
    store8(frame.at(0xAu), 1u);
    put(rt, frame.at(0x0u), 0u);
    put(rt, frame.at(0x4u), 0u);
    store16(frame.at(0x8u), key);
    for (u32 index = 0; index != count; ++index) {
        if (load8(table + 0x400u + index) == 0u) continue;
        if (word(rt, table + 0x200u + index * 4u) != key) continue;
        const u32 slot = word(rt, table + index * 4u);
        if (slot == 0u) break;
        const u32 entry = word(rt, slot);
        if (entry == 0u) break;
        if (sext(load16(entry + 0x16u), 16) != 0u) store8(frame.at(0xAu), 0u);
        break;
    }
    const u32 found = call_set(rt, ctx, 0x08B3F098u, {object + 0x8DCu, ctx.gpr[5], selector, replacement});
    if (found == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    call_set(rt, ctx, 0x08B40950u, {object, found, 0x2715u, frame.at(0x0u), 0xCu, 0x1u});
}
// 0x08AFC360 (a0 = the buffer, a1 = the count, a2 = the table): for each pair of bit positions (the outer index runs
// from 0 to count) it walks the bits of the byte at the buffer: each bit is cleared and 0x08AFC230(count, table, outer,
// bit index) is called; when that returns zero the bit is set again.
void func_08AFC360(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 a0 = ctx.gpr[4];
    const u32 count = ctx.gpr[5];
    const u32 table = ctx.gpr[6];
    GuestFrame frame(ctx, 0x40u);
    SavedRegisters saved(rt, ctx, frame, {{30u, 0x30u}, {22u, 0x28u}, {20u, 0x20u}, {19u, 0x1Cu}, {31u, 0x34u}, {23u, 0x2Cu}, {21u, 0x24u}, {18u, 0x18u}, {17u, 0x14u}, {16u, 0x10u}});
    put(rt, frame.at(0u), a0);
    u32 done = 0u;
    u32 bit = 0u;
    if (static_cast<s32>(count) > 0) {
        u32 next = 0u;
        do {
            next = done + 1u;
            ctx.gpr[2] = static_cast<s32>(next) < static_cast<s32>(count) ? 1u : 0u;
            if (ctx.gpr[2] != 0u) {
                u32 counter = next;
                do {
                    const u32 base = word(rt, frame.at(0u));
                    const u32 byte_addr = base + sra(bit, 3);
                    const u32 mask = sext(1u << (bit & 7u), 8u);
                    const u32 current = load8(byte_addr);
                    ctx.gpr[2] = ~mask & current;
                    store8(byte_addr, ctx.gpr[2]);
                    ctx.gpr[4] = count;
                    ctx.gpr[5] = table;
                    ctx.gpr[6] = done;
                    ctx.gpr[7] = counter;
                    call_here(rt, ctx, 0x08AFC230u);
                    ++counter;
                    ++bit;
                    if (ctx.gpr[2] == 0u) {
                        ctx.gpr[2] = load8(byte_addr);
                        ctx.gpr[2] = mask | ctx.gpr[2];
                        store8(byte_addr, ctx.gpr[2]);
                    }
                } while (counter != count);
            }
            done = next;
        } while (count != next);
    }
}
// 0x08BDA784 (a0 = the array base, a1 = the count, a2 = the lower bound, a3 = a pair of head words, a4 = a byte): a
// binary-style partition of the array of 8-byte entries from the middle index down: each step calls 0x08B35FD8(head, entry)
// and moves the entry toward the lower or upper half. Ends by storing the head pair into the slot it stopped at.
void func_08BDA784(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 base = ctx.gpr[4];
    const u32 count = ctx.gpr[5];
    const u32 arr = ctx.gpr[6];
    const u32 diff = count - 1u;
    GuestFrame frame(ctx, 0x40u);
    SavedRegisters saved(rt, ctx, frame, {{19u, 0x1Cu}, {23u, 0x2Cu}, {22u, 0x28u}, {21u, 0x24u}, {18u, 0x18u}, {17u, 0x14u}, {16u, 0x10u}, {31u, 0x30u}, {20u, 0x20u}});
    ctx.gpr[2] = diff + (diff >> 31);
    store8(frame.at(0u), ctx.gpr[8]);
    const u32 head = word(rt, ctx.gpr[7]);
    const u32 tail = word(rt, ctx.gpr[7] + 4u);
    u32 slot = base + (count << 3);
    u32 lo = count;
    u32 hi = sra(diff + (diff >> 31), 1);
    if (static_cast<s32>(arr) < static_cast<s32>(count)) {
        for (;;) {
            slot = base + (hi << 3);
            const u32 item = word(rt, slot);
            ctx.gpr[5] = head;
            ctx.gpr[4] = item;
            call_here(rt, ctx, 0x08B35FD8u);
            const u32 prev = hi - 1u;
            ctx.gpr[4] = sra(prev + (prev >> 31), 1);
            ctx.gpr[5] = base + (lo << 3);
            if (static_cast<s32>(ctx.gpr[2]) >= 0) {
                ctx.gpr[2] = lo << 3;
                slot = base + ctx.gpr[2];
                break;
            }
            ctx.gpr[2] = word(rt, slot + 4u);
            ctx.gpr[3] = static_cast<s32>(arr) < static_cast<s32>(hi) ? 1u : 0u;
            lo = hi;
            put(rt, ctx.gpr[5] + 4u, ctx.gpr[2]);
            hi = ctx.gpr[4];
            put(rt, ctx.gpr[5], item);
            if (ctx.gpr[3] == 0u) break;
        }
    }
    put(rt, slot, head);
    put(rt, slot + 4u, tail);
}

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_244
} // namespace gt::game

#define HOT244(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_244::name, gt::ReturnKind::kind)
HOT244(0x088061D8u, func_088061D8, Word);
// HOT244(0x0885FD54u, func_0885FD54, Word);  // no comparable synthetic case yet
HOT244(0x08876F98u, func_08876F98, Word);
HOT244(0x088C7C40u, func_088C7C40, Word);
HOT244(0x088DE8D4u, func_088DE8D4, Word);
HOT244(0x0897E594u, func_0897E594, Word);
HOT244(0x089ADB38u, func_089ADB38, Word);
HOT244(0x089ADD40u, func_089ADD40, Word);
HOT244(0x08A7111Cu, func_08A7111C, Word);
HOT244(0x08A986F4u, func_08A986F4, Word);
HOT244(0x08AA17F8u, func_08AA17F8, Word);
HOT244(0x08AE9630u, func_08AE9630, Word);
HOT244(0x08C57324u, func_08C57324, Word);
// HOT244(0x08B15268u, func_08B15268, Word);  // no comparable synthetic case yet
HOT244(0x08B4173Cu, func_08B4173C, Word);
HOT244(0x08AFC360u, func_08AFC360, Word);
HOT244(0x08BDA784u, func_08BDA784, Word);
