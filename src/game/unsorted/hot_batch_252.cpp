// Hot batch 252: sixty-eight- and sixty-nine-instruction functions no route reaches, written by hand from
// `tools.disasm` and verified by synthetic cases (destructors, reference-count releases, merges of sorted pairs, a
// big-number multiply-add, handle-guarded calls and a float ratio).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace hot_batch_252 {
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

// 0x08930918 (a0 = the object): looks up a pair (v0, v1) with 0x089363FC / 0x089364AC (mode 0, then mode 0x26 when the first
// pair is (-1, -1)); a pair equal to (-1, -1) after the second lookup returns 0. Otherwise a fixed call chain (0x089368DC,
// 0x08936584, 0x089365F8) runs on the pair, and its last result is returned.
void func_08930918(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x60u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x50u}, {19u, 0x4Cu}, {18u, 0x48u}, {17u, 0x44u}, {16u, 0x40u}});
    ctx.gpr[19] = ctx.gpr[4];  // s3: the object
    ctx.gpr[18] = 0xFFFFFFFFu;  // s2: the "none" marker
    const u32 none = ctx.gpr[18];
    // one lookup: 0x089363FC gives a key, 0x089364AC takes it with the object and a mode; the pair stays in s0 / s1
    auto lookup = [&](u32 mode) {
        call_here(rt, ctx, 0x089363FCu);
        ctx.gpr[4] = ctx.gpr[2];
        ctx.gpr[5] = ctx.gpr[19];
        ctx.gpr[6] = mode;
        call_here(rt, ctx, 0x089364ACu);
        ctx.gpr[16] = ctx.gpr[2];
        ctx.gpr[17] = ctx.gpr[3];
    };
    lookup(0u);
    if (ctx.gpr[2] == none && ctx.gpr[3] == none) {
        lookup(0x26u);
        if (ctx.gpr[2] == none && ctx.gpr[3] == none) {
            ctx.gpr[2] = 0u;
            return;
        }
        call_here(rt, ctx, 0x089363FCu);
        ctx.gpr[4] = ctx.gpr[2];
        ctx.gpr[6] = ctx.gpr[16];
        ctx.gpr[7] = ctx.gpr[17];
        call_here(rt, ctx, 0x089368DCu);
        if (ctx.gpr[2] == 0u) {
            ctx.gpr[2] = 0u;
            return;
        }
        call_here(rt, ctx, 0x089363FCu);
        ctx.gpr[4] = ctx.gpr[2];
        ctx.gpr[6] = ctx.gpr[16];
        ctx.gpr[7] = ctx.gpr[17];
        ctx.gpr[8] = frame.at(0u);
        call_here(rt, ctx, 0x08936584u);
        ctx.gpr[16] = word(rt, frame.at(0u));
        ctx.gpr[17] = word(rt, frame.at(4u));
    }
    // with the pair (s0, s1) final: 0x08936584 runs with the out-pointer sp+0x18, then 0x089365F8 runs on the pair
    call_here(rt, ctx, 0x089363FCu);
    ctx.gpr[4] = ctx.gpr[2];
    ctx.gpr[6] = ctx.gpr[16];
    ctx.gpr[7] = ctx.gpr[17];
    ctx.gpr[8] = frame.at(0x18u);
    call_here(rt, ctx, 0x08936584u);
    call_here(rt, ctx, 0x089363FCu);
    ctx.gpr[4] = ctx.gpr[2];
    ctx.gpr[6] = ctx.gpr[16];
    ctx.gpr[7] = ctx.gpr[17];
    call_here(rt, ctx, 0x089365F8u);
}
// 0x08969770 (a0 = out-pointer, a1, a2 = mode, a3): fills a word pair at sp+0 by 0x08969244, then for mode 2 calls
// 0x089AB370 and 0x08A0FD80 and dispatches the object at sp+0 through its vtable (+0x1C4); for mode 1 calls 0x08A0FD80 and
// the vtable dispatch with a1 = 0. Both finish by releasing sp+8 (and sp+4 for mode 2) through 0x08A5B9EC, then sp+0.
void func_08969770(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x30u); G[4] = frame.at(0u); put(rt, frame.at(0x1Cu), G[19]); G[19] = frame.at(8u); put(rt, frame.at(0x18u), G[18]); G[18] = frame.at(4u); put(rt, frame.at(0x14u), G[17]); G[17] = G[6]; put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x20u), G[31]); G[16] = G[7]; call_here(rt, ctx, 0x08969244u); G[2] = 2u; G[4] = G[18]; G[5] = G[16]; if (G[17] == G[2]) { call_here(rt, ctx, 0x089AB370u); G[5] = G[16] + 4u; G[4] = G[19]; call_here(rt, ctx, 0x08A0FD80u); G[16] = word(rt, frame.at(0u)); G[4] = 0x08CA2880u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[5] = word(rt, frame.at(4u)); G[6] = word(rt, frame.at(8u)); G[2] = word(rt, G[3] + 0x1C4u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[4] = G[19]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); } else { G[19] = frame.at(8u); G[2] = 1u; G[4] = G[19]; if (G[17] == G[2]) { call_here(rt, ctx, 0x08A0FD80u); G[16] = word(rt, frame.at(0u)); G[4] = 0x08CA2880u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[6] = word(rt, frame.at(8u)); G[4] = G[16]; G[2] = word(rt, G[3] + 0x1C4u); G[5] = 0u; call_here(rt, ctx, G[2]); G[4] = G[19]; call_here(rt, ctx, 0x08A5B9ECu); } } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[19] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); } } }
// 0x089FF7F4 (a0 = out-pointer, a1, a2 = mode, a3): fills a word pair at sp+0 by 0x089FF65C, then for mode 2 calls
// 0x089AB370 and 0x08A0FD80 and dispatches the object at sp+0 through its vtable (+0x1C8); for mode 1 calls 0x08A0FD80 and
// the vtable dispatch with a1 = 0. Both finish by releasing sp+8 (and sp+4 for mode 2) through 0x08A5B9EC, then sp+0.
void func_089FF7F4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x20u}, {19u, 0x1Cu}, {18u, 0x18u}, {17u, 0x14u}, {16u, 0x10u}});
    ctx.gpr[17] = ctx.gpr[6];  // s1: the mode (a2)
    ctx.gpr[16] = ctx.gpr[7];  // s0: a3
    ctx.gpr[18] = frame.at(4u);
    ctx.gpr[19] = frame.at(8u);
    ctx.gpr[4] = frame.at(0u);
    call_here(rt, ctx, 0x089FF65Cu);
    const u32 mode = ctx.gpr[17];
    if (mode == 2u) {
        ctx.gpr[4] = frame.at(4u);
        ctx.gpr[5] = ctx.gpr[16];
        call_here(rt, ctx, 0x089AB370u);
        ctx.gpr[4] = frame.at(8u);
        ctx.gpr[5] = ctx.gpr[16] + 4u;
        call_here(rt, ctx, 0x08A0FD80u);
        ctx.gpr[16] = word(rt, frame.at(0u));
        ctx.gpr[4] = 0x08CA8A30u;
        if (ctx.gpr[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
        ctx.gpr[3] = word(rt, ctx.gpr[16]);
        ctx.gpr[5] = word(rt, frame.at(4u));
        ctx.gpr[6] = word(rt, frame.at(8u));
        ctx.gpr[2] = word(rt, ctx.gpr[3] + 0x1C8u);
        ctx.gpr[4] = ctx.gpr[16];
        call_here(rt, ctx, ctx.gpr[2]);
        ctx.gpr[4] = ctx.gpr[19];
        call_here(rt, ctx, 0x08A5B9ECu);
        ctx.gpr[4] = ctx.gpr[18];
        call_here(rt, ctx, 0x08A5B9ECu);
    } else if (mode == 1u) {
        ctx.gpr[4] = frame.at(8u);
        ctx.gpr[5] = ctx.gpr[16];  // the delay slot of the mode 2 test
        call_here(rt, ctx, 0x08A0FD80u);
        ctx.gpr[16] = word(rt, frame.at(0u));
        ctx.gpr[4] = 0x08CA8A30u;
        if (ctx.gpr[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
        ctx.gpr[3] = word(rt, ctx.gpr[16]);
        ctx.gpr[6] = word(rt, frame.at(8u));
        ctx.gpr[4] = ctx.gpr[16];
        ctx.gpr[2] = word(rt, ctx.gpr[3] + 0x1C8u);
        ctx.gpr[5] = 0u;
        call_here(rt, ctx, ctx.gpr[2]);
        ctx.gpr[4] = ctx.gpr[19];
        call_here(rt, ctx, 0x08A5B9ECu);
    }
    ctx.gpr[4] = frame.at(0u);
    call_here(rt, ctx, 0x08A5B9ECu);
}
// 0x08947E60 (a0 = a record whose +8 word is a sub-record): a ratio of float fields of the sub-record, with the value
// 0x08947BA4 returns (called with f0 = 1 - ratio) and a range test on two signed bytes at 0x08CDE05B-0x08CDE05D against the
// byte at +0x5F8. Returns f0: -1, 0 or the scaled difference. Float arithmetic is kept in the asm's order.
void func_08947E60(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x4u}, {16u, 0x0u}, {53u, 0x14u}, {52u, 0x10u}});
    const u32 record = word(rt, ctx.gpr[4] + 0x8u);
    ctx.gpr[16] = record;
    const float scale = static_cast<float>(static_cast<s32>(signed_half(rt, record + 0x58Eu)));
    const float unit = std::bit_cast<float>(0x38DBC304u);
    const float pad = float_at(rt, 0x08CF2EA4u);
    float sum = float_at(rt, record + 0x57Cu) + float_at(rt, record + 0x580u);
    sum = sum * scale;
    sum = sum * unit;
    const float mid = sum + pad;
    const float total = pad + mid;
    const float ratio = sum / total;
    // the limit: +0x530 for a record whose byte at +0x5F9 is 2, else +0x534
    float limit = load8(record + 0x5F9u) == 2u ? float_at(rt, record + 0x530u) : float_at(rt, record + 0x534u);
    float result;
    if (limit <= ratio) {
        result = -1.0f;
    } else {
        limit = limit - ratio;
        ctx.fpr[0] = 1.0f - ratio;
        limit = limit + limit;
        limit = limit / ctx.fpr[0];
        call_here(rt, ctx, 0x08947BA4u);
        const float scaled = limit * ctx.fpr[0];
        const s32 byte_at_5f8 = static_cast<s32>(load8(record + 0x5F8u));
        const bool in_range = static_cast<s32>(signed_byte(rt, 0x08CDE05Bu)) < byte_at_5f8;
        if (!in_range) {
            result = -1.0f;
        } else if (1.0f < scaled) {
            const bool low = byte_at_5f8 < static_cast<s32>(signed_byte(rt, 0x08CDE05Du));
            const bool high = static_cast<s32>(signed_byte(rt, 0x08CDE05Cu)) < byte_at_5f8;
            result = (low || high) ? 0.0f : scaled - 1.0f;
        } else {
            result = scaled - 1.0f;
        }
    }
    ctx.fpr[0] = result;
}
// 0x08AA8E00 (a0 = 1 and a1 = 0xFFFF; otherwise v0 is 1 or 0xFFFF and nothing is copied): copies 17 words from the table at
// 0x08CDF7D8-0x08CDF804 to 0x08CFF7D8, in the order s3, s2, s1, s0, t7..t0, a3..a0, v1, and returns 0x08CE0000.
void func_08AA8E00(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{19u, 0xCu}, {18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}});
    ctx.gpr[2] = 1u;
    if (ctx.gpr[4] != 1u) return;
    ctx.gpr[2] = 0xFFFFu;
    if (ctx.gpr[5] != 0xFFFFu) return;
    static constexpr std::uint8_t order[17] = {19, 18, 17, 16, 15, 14, 13, 12, 11, 10, 9, 8, 7, 6, 5, 4, 3};
    static constexpr std::uint32_t from[17] = {0x08CDF804u, 0x08CDF7FCu, 0x08CDF7F8u, 0x08CDF7F4u, 0x08CDF7F0u,
                                               0x08CDF7DCu, 0x08CDF7D4u, 0x08CDF7D0u, 0x08CDF7CCu, 0x08CDF7C8u,
                                               0x08CDF7C4u, 0x08CDF800u, 0x08CDF7ECu, 0x08CDF7E8u, 0x08CDF7E4u,
                                               0x08CDF7E0u, 0x08CDF7D8u};
    const u32 destination = 0x08CFF7D8u;
    ctx.gpr[24] = destination;
    ctx.gpr[25] = 0x08D00000u;
    ctx.gpr[2] = 0x08CE0000u;
    ctx.gpr[3] = 0x08CE0000u;
    for (unsigned i = 0; i < 17; ++i) ctx.gpr[order[i]] = word(rt, from[i]);
    for (unsigned i = 0; i < 17; ++i) put(rt, destination + 4u * i, ctx.gpr[order[i]]);
}
// 0x08AC14E8 (a0 = a record with a count at +0x3C and a flag bit 0 at +0x3E, a1 = an object): with the flag set, the pointer at
// +0x38 goes to 0x08AC22EC and the result is 1 (0 when the pointer is null). Otherwise the record's items (0x2C bytes each,
// from +0x38) are tried in order: the object's vtable +8 and the item tests 0x08AC242C / 0x08B7B8C4 (and vtable +0xC with
// 0x08AC2434 when the first test fails); an item that passes ends the loop through the same 0x08AC22EC finish. Returns 0.
void func_08AC14E8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x14u}, {20u, 0x10u}, {19u, 0xCu}, {18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}});
    ctx.gpr[18] = ctx.gpr[5];  // s2: the object (a1)
    ctx.gpr[17] = ctx.gpr[4];  // s1: the record (a0)
    // the finish: a0 = target; a non-null target is passed to 0x08AC22EC with the object and gives 1, a null one gives 0
    auto finish = [&](u32 target) {
        ctx.gpr[4] = target;
        if (target == 0u) {
            ctx.gpr[2] = 0u;
            return;
        }
        ctx.gpr[5] = ctx.gpr[18];
        call_here(rt, ctx, 0x08AC22ECu);
        ctx.gpr[2] = 1u;
    };
    if ((load16(ctx.gpr[17] + 0x3Eu) & 1u) != 0u) {
        finish(word(rt, ctx.gpr[17] + 0x38u));
        return;
    }
    if (load16(ctx.gpr[17] + 0x3Cu) == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    ctx.gpr[19] = 0u;  // s3: the offset of the current item
    ctx.gpr[20] = 0u;  // s4: the items tried
    for (;;) {
        const u32 object = ctx.gpr[18];
        ctx.gpr[20] += 1u;
        ctx.gpr[4] = object;
        call_here(rt, ctx, word(rt, word(rt, object) + 0x8u));
        const u32 first = ctx.gpr[2];
        ctx.gpr[4] = word(rt, ctx.gpr[17] + 0x38u) + ctx.gpr[19];
        call_here(rt, ctx, 0x08AC242Cu);
        ctx.gpr[5] = ctx.gpr[2];
        ctx.gpr[4] = first;
        call_here(rt, ctx, 0x08B7B8C4u);
        if (ctx.gpr[2] == 0u) {
            ctx.gpr[4] = ctx.gpr[18];
            call_here(rt, ctx, word(rt, word(rt, ctx.gpr[18]) + 0xCu));
            const u32 second = ctx.gpr[2];
            ctx.gpr[4] = word(rt, ctx.gpr[17] + 0x38u) + ctx.gpr[19];
            call_here(rt, ctx, 0x08AC2434u);
            ctx.gpr[5] = ctx.gpr[2];
            ctx.gpr[4] = second;
            call_here(rt, ctx, 0x08B7B8C4u);
            if (ctx.gpr[2] == 0u) {
                finish(word(rt, ctx.gpr[17] + 0x38u) + ctx.gpr[19]);
                return;
            }
        }
        ctx.gpr[19] += 0x2Cu;
        if (!(ctx.gpr[20] < load16(ctx.gpr[17] + 0x3Cu))) break;
    }
    ctx.gpr[2] = 0u;
}
// 0x08AC3A98 (a0 = a table owner, a1 = an object, a2 = a limit): when the owner's word at +0xC98 is negative, 0x08AC391C must
// pass. Then the table at +0xB68 is cleared (0x08B344E0), an entry at +0x9DC is read by 0x08AC39B0 into a 0x100-byte buffer,
// the buffer is measured (0x08B35F60, at least 5), and 0x08B7B8C4 on the end of the buffer must pass. The +0xC12 entry is
// measured too and their sum must be below the limit; then 0x08B7BB6C and 0x08B7B9AC run on the object and the buffer.
// Every other exit releases the table with 0x08B3457C. Returns 1 when the work ran, else 0.
void func_08AC3A98(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x120u); put(rt, frame.at(0x110u), G[20]); G[20] = G[5]; put(rt, frame.at(0x10Cu), G[19]); G[19] = G[6]; put(rt, frame.at(0x108u), G[18]); G[18] = G[4] + 0xB68u; put(rt, frame.at(0x104u), G[17]); G[17] = G[4] + 0x9DCu; put(rt, frame.at(0x100u), G[16]); put(rt, frame.at(0x114u), G[31]); G[2] = word(rt, G[4] + 0xC98u); G[16] = G[4]; bool run = true; if (static_cast<std::int32_t>(G[2]) < 0) { call_here(rt, ctx, 0x08AC391Cu); G[3] = 0u; run = G[2] != 0u; } if (run) { const std::uint32_t buffer = frame.at(0u); G[4] = G[18]; call_here(rt, ctx, 0x08B344E0u); G[5] = word(rt, G[16] + 0xC98u); G[4] = G[17]; G[6] = buffer; G[7] = 0x100u; call_here(rt, ctx, 0x08AC39B0u); bool ok = false; G[4] = buffer; if (G[2] != 0u) { call_here(rt, ctx, 0x08B35F60u); G[4] = buffer + G[2]; G[17] = G[2]; G[5] = 0x08CB46FCu; G[2] = static_cast<std::int32_t>(G[2]) < 5 ? 1u : 0u; G[4] -= 4u; if (G[2] == 0u) { G[16] += 0xC12u; call_here(rt, ctx, 0x08B7B8C4u); G[4] = G[16]; if (G[2] == 0u) { call_here(rt, ctx, 0x08B35F60u); G[2] = G[17] + G[2]; G[2] = static_cast<std::int32_t>(G[2]) < static_cast<std::int32_t>(G[19]) ? 1u : 0u; G[5] = G[16]; G[4] = G[20]; if (G[2] != 0u) { call_here(rt, ctx, 0x08B7BB6Cu); G[4] = G[20]; G[5] = buffer; call_here(rt, ctx, 0x08B7B9ACu); G[4] = G[18]; call_here(rt, ctx, 0x08B3457Cu); G[3] = 1u; ok = true; } } } } if (!ok) { G[4] = G[18]; call_here(rt, ctx, 0x08B3457Cu); G[3] = 0u; } } G[31] = word(rt, frame.at(0x114u)); G[20] = word(rt, frame.at(0x110u)); G[19] = word(rt, frame.at(0x10Cu)); G[18] = word(rt, frame.at(0x108u)); G[17] = word(rt, frame.at(0x104u)); G[16] = word(rt, frame.at(0x100u)); G[2] = G[3]; } } }
// 0x08ADB138: finds a record by 0x08AD9E74 (a1 = 0x08C90D30); when there is one, 0x08AEB808 runs on its range [+0x1C, +0x1C + +0x20),
// then a walk over a list from the word at 0x08D40604 (entries with a +8 sign test) looks for an entry whose range or key fits.
// A match sets the record's flag byte at +0x17 to 0 and skips the store; otherwise the flag becomes 1 and is stored. Returns the flag.
void func_08ADB138(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0xCu}, {18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}});
    ctx.gpr[5] = 0x08C90D30u;
    call_here(rt, ctx, 0x08AD9E74u);
    const u32 record = ctx.gpr[2];
    ctx.gpr[2] = 0u;
    if (record == 0u) return;
    const u32 begin = word(rt, record + 0x1Cu);
    const u32 end = begin + word(rt, record + 0x20u);
    ctx.gpr[16] = record;
    ctx.gpr[17] = begin;
    ctx.gpr[18] = end;
    call_here(rt, ctx, 0x08AEB808u);
    // the list head; its entries are skipped when their +8 word is negative (a null entry means no candidate)
    u32 a0 = word(rt, 0x08D40604u);
    u32 a1 = 0x08C90D30u;
    u32 node = static_cast<s32>(word(rt, a0 + 8u)) < 0 ? 0u : a0;
    bool store = true;
    if (node == 0u) {
        ctx.gpr[17] = 1u;
    } else {
        bool found = false;
        do {
            if (record != node && signed_half(rt, record + 0x12u) != word(rt, node + 8u)) {
                const u32 x = word(rt, node + 0x1Cu);
                const u32 length = word(rt, node + 0x20u);
                const bool inside = static_cast<s32>(x) >= static_cast<s32>(begin) && static_cast<s32>(x) < static_cast<s32>(end);
                const bool straddles = static_cast<s32>(x) <= static_cast<s32>(begin) &&
                                       static_cast<s32>(begin) < static_cast<s32>(x + length);
                a0 = inside ? 1u : 0u;
                a1 = straddles ? 1u : 0u;
                if ((inside || straddles) && load8(node + 0x17u) != 0u) {
                    found = true;
                    break;
                }
            }
            const u32 next = word(rt, node + 4u);
            node = static_cast<s32>(word(rt, next + 8u)) < 0 ? 0u : next;
        } while (node != 0u);
        if (found) {
            ctx.gpr[17] = 0u;
            store = false;
        } else {
            ctx.gpr[17] = 1u;
        }
    }
    if (store) store8(record + 0x17u, ctx.gpr[17]);
    ctx.gpr[4] = a0;
    ctx.gpr[5] = a1;
    call_here(rt, ctx, 0x08AEB82Cu);
    ctx.gpr[2] = ctx.gpr[17];
}
// 0x08AEE490: works on the state at 0x08D41AD0 when its word at +0x4DC is set (else it returns with v0 = 0x08D40000): the pair at
// +0x4EC (a 0x08C7AA08 call with a1 = 1 first, then 0x08C7A9D8 and 0x08C7AAA0; the word becomes -1), then the words at +0x4FC,
// +0x4F8, +0x4F4 and +0x4F0 (each one not negative goes to 0x08C7A9C8 or 0x08C7A9E0 and becomes -1), then +0x500 (non-zero:
// 0x08AD85C8, then zero). Finally eight words from +0x514 are zeroed and v0 = 0x08D41AD0 + 0x514.
void func_08AEE490(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x10u); G[2] = 0x08D40000u; put(rt, frame.at(0u), G[16]); G[16] = 0x08D41AD0u; G[3] = word(rt, G[16] + 0x4DCu); put(rt, frame.at(4u), G[31]); if (G[3] != 0u) { G[2] = word(rt, G[16] + 0x4ECu); G[5] = 1u; if (static_cast<std::int32_t>(G[2]) >= 0) { G[4] = word(rt, G[16] + 0x4F0u); put(rt, G[16] + 0x4E8u, 0u); call_here(rt, ctx, 0x08C7AA08u); G[5] = 0u; G[4] = word(rt, G[16] + 0x4ECu); call_here(rt, ctx, 0x08C7A9D8u); G[4] = word(rt, G[16] + 0x4ECu); call_here(rt, ctx, 0x08C7AAA0u); G[3] = 0xFFFFFFFFu; put(rt, G[16] + 0x4ECu, G[3]); } static constexpr std::uint32_t slot[4] = {0x4FCu, 0x4F8u, 0x4F4u, 0x4F0u}; static constexpr std::uint32_t next[4] = {0x4F8u, 0x4F4u, 0x4F0u, 0x500u}; G[4] = word(rt, G[16] + 0x4FCu); for (int i = 0; i < 4; ++i) { if (static_cast<std::int32_t>(G[4]) >= 0) { call_here(rt, ctx, i == 0 ? 0x08C7A9C8u : 0x08C7A9E0u); G[3] = 0xFFFFFFFFu; put(rt, G[16] + slot[i], G[3]); } G[4] = word(rt, G[16] + next[i]); } if (G[4] != 0u) { call_here(rt, ctx, 0x08AD85C8u); put(rt, G[16] + 0x500u, 0u); } G[2] = G[16] + 0x514u; for (std::uint32_t off = 0u; off < 0x20u; off += 4u) put(rt, G[2] + off, 0u); } G[31] = word(rt, frame.at(4u)); G[16] = word(rt, frame.at(0u)); } } }
// 0x08B046C0 (a0 = the owner, a2 = a record whose +4 halfword is an index n, a3 = the address of an object pointer): when n < 0 it returns n.
// Otherwise it walks the owner's table (the base pointer at +0x60, 84-byte elements) from element n: each element whose byte at +0x50 is below 3
// gets its object's vtable slot +0xC called (f12-f14 = its floats at +0x34, +0x24, +0x2C), then the next element is the base plus 84 times its
// halfword at +0x52, until that halfword is negative. Stack records are written at sp+0 / 0x20 / 0x30 (the 0x10 word is read as the asm does).
void func_08B046C0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x60u);
    SavedRegisters saved(rt, ctx, frame, {{19u, 0x4Cu}, {18u, 0x48u}, {31u, 0x50u}, {17u, 0x44u}, {16u, 0x40u}});
    const u32 owner = ctx.gpr[4];
    const u32 entryA1 = ctx.gpr[5];
    const u32 record = ctx.gpr[6];
    const u32 handle = ctx.gpr[7];
    const u32 n = sext(load16(record + 4u), 16);
    ctx.gpr[6] = owner;
    ctx.gpr[2] = n;
    if (static_cast<s32>(n) < 0) return;
    ctx.gpr[19] = entryA1;
    ctx.gpr[18] = handle;
    const u32 spare = word(rt, frame.at(0x10u));
    const u32 tableSlot = owner + 0x60u;
    const u32 base = word(rt, tableSlot);
    u32 v0 = n * 84u;
    u32 element = base + v0;
    ctx.gpr[17] = tableSlot;
    for (u32 slot : {0x20u, 0x30u, 0u}) {
        put(rt, frame.at(slot), spare);
        put(rt, frame.at(slot + 4u), tableSlot);
        put(rt, frame.at(slot + 8u), element);
        put(rt, frame.at(slot + 0xCu), 0u);
    }
    put(rt, frame.at(0x14u), tableSlot);
    put(rt, frame.at(0x18u), element);
    put(rt, frame.at(0x1Cu), 0u);
    for (;;) {
        ctx.gpr[16] = element;
        ctx.gpr[4] = handle;
        ctx.gpr[5] = entryA1;
        ctx.gpr[6] = element + 0xCu;
        ctx.gpr[7] = element;
        if (element == 0u) break;
        if (load8(element + 0x50u) < 3u) {
            ctx.gpr[3] = word(rt, handle);
            ctx.fpr[12] = float_at(rt, element + 0x34u);
            ctx.fpr[13] = float_at(rt, element + 0x24u);
            ctx.gpr[2] = word(rt, ctx.gpr[3] + 0xCu);
            ctx.fpr[14] = float_at(rt, element + 0x2Cu);
            call_here(rt, ctx, ctx.gpr[2]);
        }
        const u32 a1 = sext(load16(element + 0x52u), 16);
        ctx.gpr[5] = a1;
        v0 = a1 * 12u;
        if (static_cast<s32>(a1) < 0) break;
        v0 = word(rt, tableSlot);
        element = v0 + a1 * 84u;
    }
    ctx.gpr[2] = v0;
}
// 0x08B30000 (a0 = the object, a1 = a pool): returns 1 when the object's byte at +4 is already set. Otherwise it runs the setup calls
// (0x08B2F468, 0x08B2ED6C on +0x1C, 0x08B31C14 on +0xA0) and the pool chain (0x08B2E0B0, 0x08B35214, 0x08B344E0, 0x08B2F1B4, 0x08C7AE70 on
// pool + 0x1000). When the chain's last result is non-negative it sets the byte and returns 1; otherwise it stores that result at 0x08D69164
// and returns 0. Any failed setup step returns 0.
void func_08B30000(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{18u, 0x8u}, {16u, 0x0u}, {31u, 0x14u}, {20u, 0x10u}, {19u, 0xCu}, {17u, 0x4u}});
    const u32 object = ctx.gpr[4];
    const u32 pool = ctx.gpr[5];
    u32 result = 1u;
    if (load8(object + 4u) == 0u) {
        ctx.gpr[16] = object;
        ctx.gpr[18] = pool;
        ctx.gpr[4] = object;
        ctx.gpr[5] = pool;
        call_here(rt, ctx, 0x08B2F468u);
        ctx.gpr[5] = object + 0x1Cu;
        ctx.gpr[4] = 1u;
        ctx.gpr[6] = 0x80u;
        call_here(rt, ctx, 0x08B2ED6Cu);
        ctx.gpr[4] = 0x08D69170u;
        ctx.gpr[6] = 8u;
        ctx.gpr[5] = object + 0xA0u;
        result = 0u;
        if (ctx.gpr[2] == 0u) {
            ctx.gpr[20] = 0x08D70000u;
            call_here(rt, ctx, 0x08B31C14u);
            if (ctx.gpr[2] != 0u) {
                call_here(rt, ctx, 0x08B2E0B0u);
                const u32 first = ctx.gpr[2];
                ctx.gpr[19] = first;
                call_here(rt, ctx, 0x08B35214u);
                const u32 second = ctx.gpr[2];
                ctx.gpr[17] = second;
                ctx.gpr[4] = second;
                call_here(rt, ctx, 0x08B344E0u);
                ctx.gpr[4] = 0x08D69164u;
                call_here(rt, ctx, 0x08B2F1B4u);
                ctx.gpr[4] = pool + 0x1000u;
                call_here(rt, ctx, 0x08C7AE70u);
                ctx.gpr[5] = 1u;
                const bool ok = static_cast<s32>(ctx.gpr[2]) >= 0;
                ctx.gpr[4] = 0x1800u;
                if (!ok) {
                    call_here(rt, ctx, 0x08B2F17Cu);
                    put(rt, 0x08D69164u, ctx.gpr[2]);
                    ctx.gpr[4] = second;
                    call_here(rt, ctx, 0x08B3457Cu);
                    ctx.gpr[4] = first;
                    call_here(rt, ctx, 0x08B2E0A4u);
                    result = 0u;
                } else {
                    ctx.gpr[4] = second;
                    call_here(rt, ctx, 0x08B3457Cu);
                    ctx.gpr[4] = first;
                    call_here(rt, ctx, 0x08B2E0A4u);
                    ctx.gpr[2] = 1u;
                    result = 1u;
                    store8(object + 4u, ctx.gpr[2]);
                }
            }
        }
    }
    ctx.gpr[2] = result;
    ctx.gpr[3] = result;
}
// 0x08B61A80 (a0 = the owner, a1 = an out-record, a2 = a holder word): returns 4 when the holder's bit 2 is set. Otherwise it
// resolves a key through 0x08B79794 (twice, the second with 0x08CB5B14), clears the word 0x08B77D40 returns, and calls
// 0x08B7B5D8 with the buffer at sp+0. When that result is neither 0 nor -1 and the word it points to is not 0x22, the two
// buffer words go to the out-record; otherwise (and for 0 / -1) the holder's bit 2 is set. Ends with 0x08B79794 and 0x08B35254.
void func_08B61A80(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x20u}, {19u, 0x1Cu}, {18u, 0x18u}, {17u, 0x14u}, {16u, 0x10u}});
    const u32 owner = ctx.gpr[4];
    const u32 outRecord = ctx.gpr[5];
    const u32 holder = ctx.gpr[6];
    ctx.gpr[4] = 0u;
    ctx.gpr[5] = 0u;
    ctx.gpr[2] = word(rt, holder) & 4u;
    if (ctx.gpr[2] != 0u) return;
    ctx.gpr[16] = holder;
    ctx.gpr[17] = owner;
    ctx.gpr[19] = outRecord;
    call_here(rt, ctx, 0x08B79794u);
    ctx.gpr[4] = ctx.gpr[2];
    call_here(rt, ctx, 0x08B7BBF4u);
    const u32 scope = ctx.gpr[2];
    ctx.gpr[18] = scope;
    ctx.gpr[5] = 0x08CB5B14u;
    ctx.gpr[4] = 0u;
    call_here(rt, ctx, 0x08B79794u);
    call_here(rt, ctx, 0x08B77D40u);
    put(rt, ctx.gpr[2], 0u);
    ctx.gpr[4] = owner;
    ctx.gpr[5] = 0x08CB5B18u;
    ctx.gpr[6] = frame.at(0u);
    call_here(rt, ctx, 0x08B7B5D8u);
    bool stored = false;
    if (ctx.gpr[2] != 0u && ctx.gpr[2] != 0xFFFFFFFFu) {
        call_here(rt, ctx, 0x08B77D40u);
        ctx.gpr[3] = word(rt, ctx.gpr[2]);
        ctx.gpr[2] = 0x22u;
        if (ctx.gpr[3] != ctx.gpr[2]) {
            ctx.gpr[2] = word(rt, frame.at(0u));
            ctx.gpr[3] = word(rt, frame.at(4u));
            put(rt, outRecord, ctx.gpr[2]);
            put(rt, outRecord + 4u, ctx.gpr[3]);
            stored = true;
        }
    }
    if (!stored) {
        ctx.gpr[2] = word(rt, holder) | 4u;
        put(rt, holder, ctx.gpr[2]);
    }
    ctx.gpr[5] = scope;
    ctx.gpr[4] = 0u;
    call_here(rt, ctx, 0x08B79794u);
    ctx.gpr[4] = scope;
    call_here(rt, ctx, 0x08B35254u);
}
// 0x08B81378 (a0 = the owner, a1 = a growable word array (count at +0x10, capacity at +8, data from +0x14), a2 = a multiplier, a3 = a carry
// word): multiplies every data word by a2 with a carry through the 16-bit halves (at least one pass, madd on the hi:lo pair). A nonzero final
// carry is appended: when the array is full it grows first (0x08B82260 allocates, 0x08B79A88 copies, 0x08B82318 frees the old block).
// Returns the array (its new block after a growth).
void func_08B81378(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{20u, 0x10u}, {19u, 0xCu}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0x14u}, {16u, 0x0u}});
    const u32 owner = ctx.gpr[4];
    u32 record = ctx.gpr[5];
    const u32 multiplier = ctx.gpr[6];
    u32 carry = ctx.gpr[7];
    auto madd = [&](std::uint32_t x, std::uint32_t y) {
        std::uint64_t acc = (static_cast<std::uint64_t>(ctx.hi) << 32) | ctx.lo;
        acc += static_cast<std::uint64_t>(static_cast<std::int64_t>(static_cast<std::int32_t>(x)) * static_cast<std::int32_t>(y));
        ctx.lo = static_cast<std::uint32_t>(acc);
        ctx.hi = static_cast<std::uint32_t>(acc >> 32);
    };
    const u32 count = word(rt, record + 0x10u);
    u32 data = record + 0x14u;
    u32 i = 0u;
    bool more = false;
    do {
        const u32 element = word(rt, data);
        ctx.lo = carry;
        i += 1u;
        madd(element & 0xFFFFu, multiplier);
        const u32 high = element >> 16;
        more = static_cast<s32>(i) < static_cast<s32>(count);
        const u32 lowPart = ctx.lo;
        ctx.lo = lowPart >> 16;
        madd(high, multiplier);
        const u32 product = ctx.lo;
        put(rt, data, (product << 16) + (lowPart & 0xFFFFu));
        carry = product >> 16;
        data += 4u;
    } while (more);
    if (carry != 0u) {
        const bool room = static_cast<s32>(count) < static_cast<s32>(word(rt, record + 8u));
        if (!room) {
            ctx.gpr[20] = owner;
            ctx.gpr[19] = record;
            ctx.gpr[4] = owner;
            ctx.gpr[5] = word(rt, record + 4u) + 1u;
            call_here(rt, ctx, 0x08B82260u);
            const u32 block = ctx.gpr[2];
            ctx.gpr[16] = block;
            ctx.gpr[4] = block + 0xCu;
            ctx.gpr[5] = record + 0xCu;
            ctx.gpr[6] = (count << 2) + 8u;
            call_here(rt, ctx, 0x08B79A88u);
            ctx.gpr[5] = record;
            ctx.gpr[4] = owner;
            call_here(rt, ctx, 0x08B82318u);
            record = block;
        }
        put(rt, record + (count << 2) + 0x14u, carry);
        put(rt, record + 0x10u, count + 1u);
    }
    ctx.gpr[2] = record;
}
void func_08BAD7F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x20u); G[2] = 0x08CC2460u; put(rt, frame.at(0xCu), G[19]); G[19] = G[4]; put(rt, frame.at(0x10u), G[20]); G[20] = G[4] + 0x3698u; put(rt, frame.at(0x14u), G[31]); G[3] = 0x08CC2590u; G[4] += 0x3720u; put(rt, frame.at(8u), G[18]); put(rt, frame.at(4u), G[17]); put(rt, frame.at(0u), G[16]); put(rt, G[19], G[2]); G[2] = 0x08CC26B4u; put(rt, G[19] + 0x3698u, G[3]); put(rt, G[20] + 4u, G[2]); auto destroy = [&](std::uint32_t last, std::uint32_t end, std::uint32_t size) { G[16] = last; G[18] = 4u; G[2] = word(rt, G[16]); G[17] = end; do { G[17] -= size; G[18] -= 1u; G[3] = word(rt, G[2]); G[4] = G[17]; G[16] -= size; call_here(rt, ctx, G[3]); if (G[18] != 0u) G[2] = word(rt, G[16]); } while (G[18] != 0u); }; bool skip_first = G[4] == 0u; if (!skip_first) { G[17] = G[19] + 0x3770u; G[2] = G[20] + 0x18u; if (G[4] != G[17]) { destroy(G[19] + 0x375Cu, G[17], 0x14u); G[2] = G[20] + 0x18u; } } else G[2] = G[20] + 0x18u; G[17] = G[20] + 0x88u; if (G[2] != 0u) { G[16] = G[20] + 0x6Cu; if (G[2] != G[17]) destroy(G[16], G[17], 0x1Cu); } G[2] = 0x08CBF428u; put(rt, G[20], G[2]); G[2] = 0x08CC16A0u; put(rt, G[20] + 4u, G[2]); G[4] = G[19] + 4u; call_here(rt, ctx, 0x0889E9F4u); G[2] = 0x08CC24F0u; put(rt, G[19], G[2]); G[31] = word(rt, frame.at(0x14u)); G[20] = word(rt, frame.at(0x10u)); G[19] = word(rt, frame.at(0xCu)); G[18] = word(rt, frame.at(8u)); G[17] = word(rt, frame.at(4u)); G[16] = word(rt, frame.at(0u)); } } }
// 0x08BE0128 (a0 = the object): the object's vtable word is set to 0x08CC6838 and its +0x18 released (0x08B28DC4); the two held objects (its words
// +0x10 and +8) are read, and each one whose reference count at +4 drops to zero runs its virtual +8 and, when its count at +8 drops to zero, its
// virtual +0xC. The object then goes to 0x08B64654 as a tail call.
void func_08BE0128(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{17u, 0x4u}, {16u, 0x0u}, {31u, 0x8u}});
    ctx.gpr[17] = object;
    put(rt, object, 0x08CC6838u);
    call_set(rt, ctx, 0x08B28DC4u, {object + 0x18u});
    // a lock-free decrement of the count at `at` (the asm's ll/sc loop): true when it reached zero
    auto release = [&](u32 at) {
        const u32 count = word(rt, at);
        put(rt, at, count - 0x1u);
        return count == 0x1u;
    };
    // the second held object is read where the asm's branch delays read it: after the first one's virtual +8 call
    const u32 first_held = word(rt, object + 0x10u);
    u32 second_held;
    if (first_held == 0u || !release(first_held + 0x4u)) {
        second_held = word(rt, object + 0x8u);
    } else {
        call_set(rt, ctx, word(rt, word(rt, first_held) + 0x8u), {first_held});
        second_held = word(rt, object + 0x8u);
        if (release(first_held + 0x8u)) call_set(rt, ctx, word(rt, word(rt, first_held) + 0xCu), {first_held});
    }
    if (second_held != 0u && release(second_held + 0x4u)) {
        call_set(rt, ctx, word(rt, word(rt, second_held) + 0x8u), {second_held});
        if (release(second_held + 0x8u)) call_set(rt, ctx, word(rt, word(rt, second_held) + 0xCu), {second_held});
    }
    tail_call(ctx, 0x08B64654u, {object});
}
void func_08BEAE1C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x40u); auto &F = ctx.fpr; const std::uint32_t local = frame.at(0u); put(rt, frame.at(0x18u), G[18]); G[18] = G[4]; G[4] = G[8]; put(rt, frame.at(0x10u), G[16]); G[16] = G[8]; put(rt, frame.at(0x20u), G[31]); put(rt, frame.at(0x1Cu), G[19]); G[19] = G[5]; put(rt, frame.at(0x14u), G[17]); G[17] = G[6]; put_float(rt, frame.at(0x34u), F[21]); put_float(rt, frame.at(0x30u), F[20]); call_here(rt, ctx, 0x08AA2898u); G[4] = G[16] + 4u; F[21] = F[0]; call_here(rt, ctx, 0x08AA2898u); G[5] = word(rt, G[18] + 0x18u); G[17] = word(rt, G[17]); G[6] = word(rt, G[18] + 0x14u); G[4] = sra(G[5], 1); G[3] = G[5] & 1u; F[20] = F[0]; G[7] = G[6]; G[4] = G[17] + G[4]; if (G[3] != 0u) { G[2] = word(rt, G[4]) + G[6]; G[7] = word(rt, G[2]); } call_here(rt, ctx, G[7]); G[5] = G[2]; G[2] = word(rt, G[18] + 0x20u); G[3] = sra(G[2], 1); G[2] &= 1u; G[4] = G[5] + G[3]; if (G[2] == 0u) G[2] = word(rt, G[18] + 0x1Cu); else { G[3] = word(rt, G[18] + 0x1Cu); G[2] = word(rt, G[4]) + G[3]; G[2] = word(rt, G[2]); } F[12] = F[21]; F[13] = F[20]; call_here(rt, ctx, G[2]); G[5] = G[2]; G[4] = local; call_here(rt, ctx, 0x08B8C564u); G[4] = G[19]; if (G[19] != local) { G[5] = word(rt, local); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = local; call_here(rt, ctx, 0x08A5B9ECu); G[31] = word(rt, frame.at(0x20u)); G[19] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); F[21] = float_at(rt, frame.at(0x34u)); F[20] = float_at(rt, frame.at(0x30u)); } } }
// 0x08BF93C8 (a0..a1 = the first run of 8-byte entries, a2..a3 = the second, t0 = the output; an entry is an element pointer and a word, the
// elements ordered by the signed word at +0x134): merges the two runs into the output (on equal keys the smaller second word goes first, then
// the first run), copies what is left of each run, and returns the output's end.
void func_08BF93C8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { G[9] = G[6]; auto lt = [](std::uint32_t x, std::uint32_t y) { return static_cast<std::int32_t>(x) < static_cast<std::int32_t>(y); }; if (G[5] != G[4] && G[6] != G[7]) { G[11] = word(rt, G[9]); for (;;) { G[10] = word(rt, G[4]); G[6] = word(rt, G[11] + 0x134u); G[3] = word(rt, G[10] + 0x134u); G[2] = lt(G[6], G[3]) ? 1u : 0u; bool second; if (G[2] != 0u) { G[3] = word(rt, G[9] + 4u); second = true; } else { G[2] = lt(G[3], G[6]) ? 1u : 0u; G[6] = word(rt, G[4] + 4u); if (G[2] != 0u) second = false; else { G[3] = word(rt, G[9] + 4u); G[2] = lt(G[3], G[6]) ? 1u : 0u; second = G[2] != 0u; } } if (second) { G[9] += 8u; put(rt, G[8], G[11]); put(rt, G[8] + 4u, G[3]); } else { put(rt, G[8], G[10]); G[4] += 8u; put(rt, G[8] + 4u, G[6]); } G[8] += 8u; if (G[5] == G[4]) break; if (G[7] == G[9]) break; G[11] = word(rt, G[9]); } } G[2] = G[5] - G[4]; G[5] = sra(G[2], 3); G[6] = 0u; if (static_cast<std::int32_t>(G[5]) > 0) { do { G[2] = word(rt, G[4]); G[3] = word(rt, G[4] + 4u); G[6] += 1u; put(rt, G[8], G[2]); G[4] += 8u; put(rt, G[8] + 4u, G[3]); G[8] += 8u; } while (G[6] != G[5]); } G[2] = G[7] - G[9]; G[7] = sra(G[2], 3); G[4] = G[9]; if (static_cast<std::int32_t>(G[7]) > 0) { G[5] = 0u; do { G[2] = word(rt, G[4]); G[3] = word(rt, G[4] + 4u); G[5] += 1u; put(rt, G[8], G[2]); G[4] += 8u; put(rt, G[8] + 4u, G[3]); G[8] += 8u; } while (G[7] != G[5]); } G[2] = G[8]; } }
void func_08BF9DBC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { G[9] = G[6]; auto lt = [](std::uint32_t x, std::uint32_t y) { return static_cast<std::int32_t>(x) < static_cast<std::int32_t>(y); }; if (G[5] != G[4] && G[6] != G[7]) { G[11] = word(rt, G[9]); for (;;) { G[10] = word(rt, G[4]); G[6] = word(rt, G[11] + 0x134u); G[3] = word(rt, G[10] + 0x134u); G[2] = lt(G[6], G[3]) ? 1u : 0u; bool second; if (G[2] != 0u) { G[3] = word(rt, G[9] + 4u); second = true; } else { G[2] = lt(G[3], G[6]) ? 1u : 0u; G[6] = word(rt, G[4] + 4u); if (G[2] != 0u) second = false; else { G[3] = word(rt, G[9] + 4u); G[2] = lt(G[3], G[6]) ? 1u : 0u; second = G[2] != 0u; } } if (second) { G[9] += 8u; put(rt, G[8], G[11]); put(rt, G[8] + 4u, G[3]); } else { put(rt, G[8], G[10]); G[4] += 8u; put(rt, G[8] + 4u, G[6]); } G[8] += 8u; if (G[5] == G[4]) break; if (G[7] == G[9]) break; G[11] = word(rt, G[9]); } } G[2] = G[5] - G[4]; G[5] = sra(G[2], 3); G[6] = 0u; if (static_cast<std::int32_t>(G[5]) > 0) { do { G[2] = word(rt, G[4]); G[3] = word(rt, G[4] + 4u); G[6] += 1u; put(rt, G[8], G[2]); G[4] += 8u; put(rt, G[8] + 4u, G[3]); G[8] += 8u; } while (G[6] != G[5]); } G[2] = G[7] - G[9]; G[7] = sra(G[2], 3); G[4] = G[9]; if (static_cast<std::int32_t>(G[7]) > 0) { G[5] = 0u; do { G[2] = word(rt, G[4]); G[3] = word(rt, G[4] + 4u); G[5] += 1u; put(rt, G[8], G[2]); G[4] += 8u; put(rt, G[8] + 4u, G[3]); G[8] += 8u; } while (G[7] != G[5]); } G[2] = G[8]; } }
// 0x0880CD18 (a0 = self, a1, a2 = count, a3 = a link): when count > 0, 0x0880B8F8 fills the word at sp+0xC; a null word goes
// to 0x08A5BB7C and the link is dereferenced (its vtable +0xC runs on sp+8), then 0x0880B638 takes the key word (+0xE8) and
// the sp+8 word, and the record is released through 0x08B60804 / 0x08B8542C unless it is the 0x08D74FD0 sentinel. Then
// 0x08A85B1C runs on sp+4 (a1 = 1 when the link is set), 0x08A5BAD8 on self and sp+4 (unless they are equal), and 0x08A5B9EC on sp+4.
// Returns the last call's v0.
void func_0880CD18(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame,
                         {{31u, 0x24u}, {20u, 0x20u}, {19u, 0x1Cu}, {18u, 0x18u}, {17u, 0x14u}, {16u, 0x10u}});
    const u32 self = ctx.gpr[4];
    const u32 count = ctx.gpr[6];
    u32 link = ctx.gpr[7];
    u32 flag = 0u;
    if (static_cast<s32>(count) > 0) {
        ctx.gpr[4] = frame.at(0xCu);
        call_here(rt, ctx, 0x0880B8F8u);
        const u32 owner = word(rt, frame.at(0xCu));
        if (owner == 0u) {
            ctx.gpr[4] = 0x08C9848Cu;
            call_here(rt, ctx, 0x08A5BB7Cu);
        }
        link = word(rt, link);
        const u32 key = word(rt, owner + 0xE8u);
        if (link == 0u) {
            ctx.gpr[4] = 0x08C98418u;
            call_here(rt, ctx, 0x08A5BB7Cu);
        }
        ctx.gpr[5] = link;
        ctx.gpr[4] = frame.at(8u);
        call_here(rt, ctx, word(rt, word(rt, link) + 0xCu));
        ctx.gpr[4] = key;
        ctx.gpr[5] = frame.at(8u);
        call_here(rt, ctx, 0x0880B638u);
        link = ctx.gpr[2];
        const u32 record = word(rt, frame.at(8u));
        if (record - 0xCu != 0x08D74FD0u) {
            ctx.gpr[4] = record - 4u;
            ctx.gpr[5] = 0xFFFFFFFFu;
            call_here(rt, ctx, 0x08B60804u);
            if (static_cast<s32>(ctx.gpr[2]) <= 0) {
                ctx.gpr[4] = record - 0xCu;
                ctx.gpr[5] = frame.at(0u);
                call_here(rt, ctx, 0x08B8542Cu);
            }
        }
        ctx.gpr[4] = frame.at(0xCu);
        call_here(rt, ctx, 0x08A5B9ECu);
        flag = link != 0u ? 1u : 0u;
    }
    const u32 entry = frame.at(4u);
    ctx.gpr[4] = entry;
    ctx.gpr[5] = flag;
    call_here(rt, ctx, 0x08A85B1Cu);
    ctx.gpr[5] = word(rt, frame.at(4u));
    if (self != entry) {
        ctx.gpr[4] = self;
        call_here(rt, ctx, 0x08A5BAD8u);
    }
    ctx.gpr[4] = entry;
    call_here(rt, ctx, 0x08A5B9ECu);
}
// 0x0880CF40 (a0 = self, a1, a2 = count, a3 = a link): when count > 0, 0x0880B8F8 fills the word at sp+0xC; a null word goes
// to 0x08A5BB7C and the link is dereferenced (its vtable +0xC runs on sp+8), then 0x0880B72C takes the key word (+0xE8) and
// the sp+8 word, and the record is released through 0x08B60804 / 0x08B8542C unless it is the 0x08D74FD0 sentinel. Then
// 0x08A85B1C runs on sp+4 (a1 = 1 when the link is set), 0x08A5BAD8 on self and sp+4 (unless they are equal), and 0x08A5B9EC on sp+4.
// Returns the last call's v0.
void func_0880CF40(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame,
                         {{31u, 0x24u}, {20u, 0x20u}, {19u, 0x1Cu}, {18u, 0x18u}, {17u, 0x14u}, {16u, 0x10u}});
    const u32 self = ctx.gpr[4];
    const u32 count = ctx.gpr[6];
    u32 link = ctx.gpr[7];
    u32 flag = 0u;
    if (static_cast<s32>(count) > 0) {
        ctx.gpr[4] = frame.at(0xCu);
        call_here(rt, ctx, 0x0880B8F8u);
        const u32 owner = word(rt, frame.at(0xCu));
        if (owner == 0u) {
            ctx.gpr[4] = 0x08C9848Cu;
            call_here(rt, ctx, 0x08A5BB7Cu);
        }
        link = word(rt, link);
        const u32 key = word(rt, owner + 0xE8u);
        if (link == 0u) {
            ctx.gpr[4] = 0x08C98418u;
            call_here(rt, ctx, 0x08A5BB7Cu);
        }
        ctx.gpr[5] = link;
        ctx.gpr[4] = frame.at(8u);
        call_here(rt, ctx, word(rt, word(rt, link) + 0xCu));
        ctx.gpr[4] = key;
        ctx.gpr[5] = frame.at(8u);
        call_here(rt, ctx, 0x0880B72Cu);
        link = ctx.gpr[2];
        const u32 record = word(rt, frame.at(8u));
        if (record - 0xCu != 0x08D74FD0u) {
            ctx.gpr[4] = record - 4u;
            ctx.gpr[5] = 0xFFFFFFFFu;
            call_here(rt, ctx, 0x08B60804u);
            if (static_cast<s32>(ctx.gpr[2]) <= 0) {
                ctx.gpr[4] = record - 0xCu;
                ctx.gpr[5] = frame.at(0u);
                call_here(rt, ctx, 0x08B8542Cu);
            }
        }
        ctx.gpr[4] = frame.at(0xCu);
        call_here(rt, ctx, 0x08A5B9ECu);
        flag = link != 0u ? 1u : 0u;
    }
    const u32 entry = frame.at(4u);
    ctx.gpr[4] = entry;
    ctx.gpr[5] = flag;
    call_here(rt, ctx, 0x08A85B1Cu);
    ctx.gpr[5] = word(rt, frame.at(4u));
    if (self != entry) {
        ctx.gpr[4] = self;
        call_here(rt, ctx, 0x08A5BAD8u);
    }
    ctx.gpr[4] = entry;
    call_here(rt, ctx, 0x08A5B9ECu);
}

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_252
} // namespace gt::game

#define HOT252(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_252::name, gt::ReturnKind::kind)
HOT252(0x08930918u, func_08930918, Word);
// HOT252(0x08969770u, func_08969770, Word);  // no comparable synthetic case yet
HOT252(0x089FF7F4u, func_089FF7F4, Word);
HOT252(0x08947E60u, func_08947E60, Float);
HOT252(0x08AA8E00u, func_08AA8E00, Word);
HOT252(0x08AC14E8u, func_08AC14E8, Word);
// HOT252(0x08AC3A98u, func_08AC3A98, Word);  // no comparable synthetic case yet
HOT252(0x08ADB138u, func_08ADB138, Word);
// HOT252(0x08AEE490u, func_08AEE490, Word);  // no comparable synthetic case yet
HOT252(0x08B046C0u, func_08B046C0, Word);
HOT252(0x08B30000u, func_08B30000, Word);
HOT252(0x08B61A80u, func_08B61A80, Word);
HOT252(0x08B81378u, func_08B81378, Word);
// HOT252(0x08BAD7F0u, func_08BAD7F0, Word);  // no comparable synthetic case yet
HOT252(0x08BE0128u, func_08BE0128, Word);
// HOT252(0x08BEAE1Cu, func_08BEAE1C, Word);  // no comparable synthetic case yet
HOT252(0x08BF93C8u, func_08BF93C8, Word);
// HOT252(0x08BF9DBCu, func_08BF9DBC, Word);  // no comparable synthetic case yet
HOT252(0x0880CD18u, func_0880CD18, Word);
HOT252(0x0880CF40u, func_0880CF40, Word);
