// Hot batch 283: seventy-two and seventy-three-instruction functions no route reaches, written by hand from `tools.disasm`
// and verified by synthetic cases (shared-count releases, a retry state machine, a quad setup, list erasure).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>
#include <utility>

namespace gt::game {
namespace hot_batch_283 {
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

// The emitter's drop of the shared count at `address`: v1 = the address, a0 = the old count, v0 = 1; returns the old count.
u32 drop_count(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 address) {
    ctx.gpr[3] = address;
    ctx.gpr[4] = word(rt, address);
    put(rt, address, ctx.gpr[4] - 1u);
    ctx.gpr[2] = 1u;
    return ctx.gpr[4];
}
// A reference at `ref`: when its count at +4 drops to 1 (last), the vtable's +8 entry runs with `ref`; when the count at +8 then drops
// to 1, the vtable's +0xC entry runs with `ref`.
void release_ref(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 ref) {
    if (drop_count(rt, ctx, ref + 4u) != 1u) return;
    ctx.gpr[3] = word(rt, ref);
    ctx.gpr[2] = word(rt, ctx.gpr[3] + 8u);
    ctx.gpr[4] = ref;
    call_here(rt, ctx, ctx.gpr[2]);
    if (drop_count(rt, ctx, ref + 8u) != 1u) return;
    ctx.gpr[3] = word(rt, ref);
    ctx.gpr[2] = word(rt, ctx.gpr[3] + 0xCu);
    ctx.gpr[4] = ref;
    call_here(rt, ctx, ctx.gpr[2]);
}

} // namespace

#define G ctx.gpr
#define load8(address) rt.memory().load8(address)
#define load16(address) rt.memory().load16(address)
#define store8(address, value) rt.memory().store8((address), static_cast<std::uint8_t>(value))
#define store16(address, value) rt.memory().store16((address), static_cast<std::uint16_t>(value))

// Releases the object at a0: the references in its slots +0x50 and +0x58 are each dropped (see release_ref), those
// slots and the byte at +0x2DC are cleared, and it tail-calls 0x08B3457C with a0 = a0 + 0x20, after 0x08B344E0(a0 + 0x20).
void func_088AAF00(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}});
    const u32 object = ctx.gpr[4];
    const u32 inner = object + 0x20u;
    ctx.gpr[4] = inner;
    call_here(rt, ctx, 0x08B344E0u);

    const u32 first = word(rt, object + 0x50u);
    put(rt, object + 0x4Cu, 0u);
    put(rt, object + 0x50u, 0u);
    if (first != 0u) release_ref(rt, ctx, first);

    const u32 second = word(rt, object + 0x58u);
    put(rt, object + 0x54u, 0u);
    put(rt, object + 0x58u, 0u);
    if (second != 0u) release_ref(rt, ctx, second);

    store8(object + 0x2DCu, 0u);
    ctx.gpr[4] = inner;
    jump(ctx, 0x08B3457Cu);
}
// Takes a0 = the object and a1 (low byte) = a flag: index = 0x08B099A4(0x08B0979C(object), 0), then the slot at index * 60 (s1) is
// tried through the table at object + 0x538 (vtable +0xA8, then +0xA0 and +0x38). Returns 0 (v0 = v1 = 0) when the slot is
// full; with a count at object + 0x560 it counts a new use (0x08B0A998 with 0x1F when the index is past the count); returns 1 when
// the query fails, 2 when a later query accepts and the count is cleared.
void func_088EBEB8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x10u); put(rt, frame.at(0xCu), G[31]); put(rt, frame.at(0x8u), G[18]); put(rt, frame.at(0x4u), G[17]); put(rt, frame.at(0x0u), G[16]); G[18] = G[5] & 0xFFu; G[16] = G[4]; call_here(rt, ctx, 0x08B0979Cu); G[4] = G[2]; G[5] = 0u; call_here(rt, ctx, 0x08B099A4u); G[4] = word(rt, G[16] + 0x538u); G[5] = G[2] << 6; G[2] <<= 2; G[3] = word(rt, G[4]); G[17] = G[5] - G[2]; G[2] = word(rt, G[3] + 0xA8u); call_here(rt, ctx, G[2]); if (G[2] == 0u) { G[2] = word(rt, G[16] + 0x560u); G[2] += 1u; G[3] = G[17] < G[2] ? 1u : 0u; put(rt, G[16] + 0x560u, G[2]); if (G[3] == 0u) G[3] = 1u; else { G[4] = 0x1Fu; call_here(rt, ctx, 0x08B0A998u); G[3] = 0u; } } else { G[4] = word(rt, G[16] + 0x538u); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0xA8u); call_here(rt, ctx, G[2]); if (static_cast<std::int32_t>(G[2]) < 0) { G[4] = 0x20u; call_here(rt, ctx, 0x08B0A998u); G[3] = 0u; } else { G[4] = word(rt, G[16] + 0x538u); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0xA8u); call_here(rt, ctx, G[2]); G[3] = 1u; if (G[2] == G[3]) { G[4] = word(rt, G[16] + 0x538u); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0xA0u); call_here(rt, ctx, G[2]); bool done = false; if (G[2] != 0u) { G[3] = 2u; done = true; } else { G[4] = word(rt, G[16] + 0x538u); G[5] = word(rt, G[16] + 0xA8u); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x38u); G[6] = G[18]; call_here(rt, ctx, G[2]); G[3] = 0u; if (G[2] != 0u) { G[3] = 2u; done = true; } } if (done) put(rt, G[16] + 0x560u, 0u); } } } G[2] = G[3]; G[18] = word(rt, frame.at(0x8u)); G[17] = word(rt, frame.at(0x4u)); G[16] = word(rt, frame.at(0x0u)); }  } }
// Builds four float vertices around the record at a0 + 0x3C: 0x08B550E0(0x60) allocates the block, which is filled with
// the scaled, offset values (centre +- the record's scale, 0.03125 / 0.96875 constants) and passed on to 0x08B555F8 and
// 0x08B556A0(0, 0, 0x103, 0, 3, 0x103); then tail-calls 0x08B55588 with a0 = a1 = 4.
void func_088F7C30(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    auto &F = ctx.fpr;
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x4u}, {16u, 0x0u}, {52u, 0x10u}, {53u, 0x14u}, {54u, 0x18u}, {55u, 0x1Cu}});

    const u32 record = ctx.gpr[4] + 0x3Cu;
    F[23] = float_at(rt, record + 8u);
    F[0] = float_at(rt, ctx.gpr[5] + 0x120u);
    F[22] = float_at(rt, ctx.gpr[4] + 0x3Cu);
    F[20] = F[23] * 3.0f;
    F[21] = float_at(rt, record + 4u);
    const u32 s0 = word(rt, record + 0xCu);
    ctx.gpr[16] = s0;
    F[20] = F[20] * F[0];
    ctx.gpr[4] = 0x60u;
    call_here(rt, ctx, 0x08B550E0u);

    const u32 block = ctx.gpr[2];
    ctx.gpr[5] = block + 0x30u;
    ctx.gpr[6] = block + 0x48u;
    const float f3 = F[21] + F[20];
    const float f2 = F[22] - F[20];
    F[21] = F[21] - F[20];
    F[22] = F[22] + F[20];
    ctx.gpr[3] = block + 0x18u;
    F[0] = std::bit_cast<float>(0x3D000000u);
    F[1] = std::bit_cast<float>(0x3F780000u);

    put_float(rt, block + 0xCu, F[22]);
    ctx.gpr[4] = block;
    put_float(rt, block + 0x10u, F[21]);
    put_float(rt, block + 0x14u, F[23]);
    put(rt, block + 8u, s0);
    put_float(rt, ctx.gpr[3] + 0x10u, F[21]);
    put_float(rt, ctx.gpr[3] + 0x14u, F[23]);
    put_float(rt, ctx.gpr[3] + 0xCu, f2);
    put_float(rt, block, F[0]);
    put_float(rt, ctx.gpr[5] + 0xCu, F[22]);
    put_float(rt, ctx.gpr[5] + 0x14u, F[23]);
    put_float(rt, ctx.gpr[5] + 0x10u, f3);
    put_float(rt, block + 4u, F[0]);
    put_float(rt, block + 0x18u, F[1]);
    put(rt, ctx.gpr[3] + 8u, s0);
    put_float(rt, ctx.gpr[3] + 4u, F[0]);
    put(rt, ctx.gpr[5] + 8u, s0);
    put_float(rt, block + 0x30u, F[0]);
    put_float(rt, ctx.gpr[6] + 0x14u, F[23]);
    put_float(rt, ctx.gpr[5] + 4u, F[1]);
    put_float(rt, ctx.gpr[6] + 0xCu, f2);
    put_float(rt, ctx.gpr[6] + 0x10u, f3);
    put(rt, ctx.gpr[6] + 8u, s0);
    put_float(rt, block + 0x48u, F[1]);
    put_float(rt, ctx.gpr[6] + 4u, F[1]);
    call_here(rt, ctx, 0x08B555F8u);

    ctx.gpr[4] = 0u;
    ctx.gpr[5] = 0u;
    ctx.gpr[6] = 0x103u;
    ctx.gpr[7] = 0u;
    ctx.gpr[8] = 3u;
    ctx.gpr[9] = 0x103u;
    call_here(rt, ctx, 0x08B556A0u);

    ctx.gpr[4] = 4u;
    ctx.gpr[5] = 4u;
    jump(ctx, 0x08B55588u);
}
// 0x088E9A6C (a0 = the object; v0 = the last call's): when 0x088D4C9C(object + 4) answers non-zero the walk starts at half of 0x088D9F80(object)'s count
// minus one (at least 0) through 0x088DA170(object, start); otherwise every index below that count is asked 0x088DB2C8(object, index) and the first non-zero
// answer gives the index to start from. With a start index not below zero the entries at object + 0xC0, 0x2F8 bytes apart, are walked while the index is
// below 0x088D9F80(object): an entry whose word +0xC is set and whose word +4 is 1 asks 0x088E85E8(entry) and, when that answers non-zero,
// 0x088E9838(object, start, index).
// 0x088E9A6C (a0 = the object; v0 = the last call's): when 0x088D4C9C(object + 4) answers non-zero the walk starts at half of 0x088D9F80(object)'s count
// minus one (at least 0) through 0x088DA170(object, start); otherwise every index below that count is asked 0x088DB2C8(object, index) and the first non-zero
// answer gives the index to start from. With a start index not below zero the entries at object + 0xC0, 0x2F8 bytes apart, are walked while the index is
// below 0x088D9F80(object): an entry whose word +0xC is set and whose word +4 is 1 asks 0x088E85E8(entry) and, when that answers non-zero,
// 0x088E9838(object, start, index).
void func_088E9A6C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x14u}, {16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {20u, 0x10u}});
    const u32 object = ctx.gpr[4];

    u32 start = 0u;
    ctx.gpr[4] = object + 4u;
    call_here(rt, ctx, 0x088D4C9Cu);
    if (ctx.gpr[2] != 0u) {
        ctx.gpr[4] = object;
        call_here(rt, ctx, 0x088D9F80u);
        const s32 half = static_cast<s32>(ctx.gpr[2]) / 2 - 1;
        const u32 first = half > 0 ? static_cast<u32>(half) : 0u;
        ctx.gpr[5] = first;
        ctx.gpr[4] = object;
        call_here(rt, ctx, 0x088DA170u);
        start = ctx.gpr[2];
    } else {
        u32 index = 0u;
        for (;;) {
            ctx.gpr[4] = object;
            call_here(rt, ctx, 0x088D9F80u);
            if (!(static_cast<s32>(index) < static_cast<s32>(ctx.gpr[2]))) {
                ctx.gpr[2] = 0u;
                return;
            }
            ctx.gpr[5] = index;
            ctx.gpr[4] = object;
            call_here(rt, ctx, 0x088DB2C8u);
            if (ctx.gpr[2] != 0u) {
                start = index;
                break;
            }
            ++index;
        }
    }
    if (static_cast<s32>(start) < 0) {
        ctx.gpr[2] = start;
        return;
    }

    u32 offset = 0u;
    u32 index = 0u;
    for (;;) {
        ctx.gpr[4] = object;
        call_here(rt, ctx, 0x088D9F80u);
        if (!(static_cast<s32>(index) < static_cast<s32>(ctx.gpr[2]))) {
            ctx.gpr[2] = 0u;
            return;
        }
        const u32 entry = word(rt, object + 0xC0u) + offset;
        offset += 0x2F8u;
        if (word(rt, entry + 0xCu) != 0u && word(rt, entry + 4u) == 1u) {
            ctx.gpr[4] = entry;
            call_here(rt, ctx, 0x088E85E8u);
            if (ctx.gpr[2] != 0u) {
                ctx.gpr[6] = index;
                ctx.gpr[4] = object;
                ctx.gpr[5] = start;
                call_here(rt, ctx, 0x088E9838u);
            }
        }
        ++index;
    }
}
// Takes a0 = the object, a1 and a2 = the arguments passed on. When the float at object + 0x20 is positive, 0x089A8E8C(a1) is
// subtracted from it (stored back; kept when it is still positive) and, when it is no longer positive and the word at
// object + 0x24 is set, a small record in the frame is filled by 0x08A98C1C and 0x08A76AAC and released by 0x08A5BAD8,
// 0x08A5B9EC, 0x0899C97C and 0x0897783C. Returns with v0 as the last call left it.
void func_0896D72C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    auto &F = ctx.fpr;
    GuestFrame frame(ctx, 0x40u);
    SavedRegisters saved(rt, ctx, frame,
                         {{31u, 0x2Cu}, {16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {19u, 0x1Cu}, {20u, 0x20u}, {21u, 0x24u}, {22u, 0x28u}, {52u, 0x30u}, {53u, 0x34u}});
    const u32 object = ctx.gpr[4];
    const u32 arg1 = ctx.gpr[5];
    const u32 arg2 = ctx.gpr[6];

    F[21] = 0.0f;
    F[20] = float_at(rt, object + 0x20u);
    const bool live = F[21] < F[20];
    ctx.gpr[4] = arg1;
    if (live) {
        call_here(rt, ctx, 0x089A8E8Cu);
        F[0] = F[20] - F[0];
        const bool wait = F[21] < F[0];
        put_float(rt, object + 0x20u, F[0]);
        if (!wait) {
            const u32 callee_word = frame.at(0x8u);
            const u32 callee_pair = frame.at(0xCu);
            const u32 record = frame.at(0x4u);
            const u32 slot = frame.at(0x0u);
            ctx.gpr[2] = word(rt, object + 0x24u);
            ctx.gpr[4] = callee_word;
            ctx.gpr[5] = 1u;
            if (ctx.gpr[2] != 0u) {
                call_here(rt, ctx, 0x08A98C1Cu);
                const u32 found = word(rt, callee_word);
                ctx.gpr[2] = found;
                ctx.gpr[4] = record;
                ctx.gpr[5] = slot;
                const u32 owner = word(rt, found + 0x14u);
                ctx.gpr[16] = owner;
                put(rt, slot, arg2);
                call_here(rt, ctx, 0x08A76AACu);
                ctx.gpr[4] = owner;
                if (owner != record) {
                    ctx.gpr[5] = word(rt, record);
                    call_here(rt, ctx, 0x08A5BAD8u);
                }
                ctx.gpr[4] = record;
                call_here(rt, ctx, 0x08A5B9ECu);
                ctx.gpr[6] = arg2;
                ctx.gpr[7] = object + 0x24u;
                ctx.gpr[8] = callee_word;
                ctx.gpr[4] = callee_pair;
                ctx.gpr[5] = arg1;
                call_here(rt, ctx, 0x0899C97Cu);
                ctx.gpr[4] = word(rt, arg1 + 0x14u);
                ctx.gpr[5] = callee_pair;
                call_here(rt, ctx, 0x0897783Cu);
                ctx.gpr[4] = callee_pair;
                call_here(rt, ctx, 0x08A5B9ECu);
                ctx.gpr[4] = callee_word;
                call_here(rt, ctx, 0x08A5B9ECu);
            }
        }
    }
}
// For a0 > 0 entries: a1 points at a word (the object) that is read again after 0x08A76F20(object, 0x08A6BF34(...)). When the 0x08A76F20 test
// does not hit, the object's vtable +0x50 entry runs and 0x08930EBC(that result, v1, a2, a3) finishes; when it hits, the vtable +0xC entry
// runs into a frame record, 0x08930E68 gets the record and the record's word is released by 0x08B60804 and 0x08B8542C.
// The string address 0x08C9BD48 is passed to 0x08A5BB7C when the object word is zero. (The 0x08A6BF34 call gets a0 = 0x08CA0000
// when the object word is set: that is the asm's `lui` in the delay slot of the bnez, which the emitter does not model.)
void func_0883B6D4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{19u, 0x1Cu}, {18u, 0x18u}, {17u, 0x14u}, {31u, 0x20u}, {16u, 0x10u}});
    if (static_cast<s32>(ctx.gpr[4]) <= 0) return;
    const u32 slot = ctx.gpr[5];
    const u32 a2 = ctx.gpr[6];
    const u32 a3 = ctx.gpr[7];

    u32 owner = word(rt, slot);
    ctx.gpr[4] = 0x08CA0000u;
    if (owner == 0u) {
        ctx.gpr[4] = 0x08C9BD48u;
        call_here(rt, ctx, 0x08A5BB7Cu);
    }
    call_here(rt, ctx, 0x08A6BF34u);
    ctx.gpr[5] = ctx.gpr[2];
    ctx.gpr[4] = owner;
    call_here(rt, ctx, 0x08A76F20u);
    const bool hit = ctx.gpr[2] != 0u;

    const u32 current = word(rt, slot);
    if (!hit) {
        if (current == 0u) {
            ctx.gpr[4] = 0x08C9BD48u;
            call_here(rt, ctx, 0x08A5BB7Cu);
        }
        ctx.gpr[3] = word(rt, current);
        ctx.gpr[2] = word(rt, ctx.gpr[3] + 0x50u);
        ctx.gpr[4] = current;
        call_here(rt, ctx, ctx.gpr[2]);
        ctx.gpr[4] = ctx.gpr[2];
        ctx.gpr[5] = ctx.gpr[3];
        ctx.gpr[6] = a2;
        ctx.gpr[7] = a3;
        call_here(rt, ctx, 0x08930EBCu);
        return;
    }

    if (current == 0u) {
        ctx.gpr[4] = 0x08C9BD48u;
        call_here(rt, ctx, 0x08A5BB7Cu);
    }
    ctx.gpr[3] = word(rt, current);
    ctx.gpr[5] = current;
    ctx.gpr[2] = word(rt, ctx.gpr[3] + 0xCu);
    ctx.gpr[4] = frame.at(0x4u);
    call_here(rt, ctx, ctx.gpr[2]);
    ctx.gpr[4] = word(rt, frame.at(0x4u));
    ctx.gpr[5] = a2;
    ctx.gpr[6] = a3;
    call_here(rt, ctx, 0x08930E68u);

    const u32 record = word(rt, frame.at(0x4u));
    const u32 base = record - 0xCu;
    ctx.gpr[2] = 0x08D74FD0u;
    if (base == ctx.gpr[2]) return;
    ctx.gpr[4] = record - 4u;
    ctx.gpr[5] = 0xFFFFFFFFu;
    call_here(rt, ctx, 0x08B60804u);
    if (static_cast<s32>(ctx.gpr[2]) <= 0) {
        ctx.gpr[4] = base;
        ctx.gpr[5] = frame.at(0x0u);
        call_here(rt, ctx, 0x08B8542Cu);
    }
}
// Takes a0 = the object, a1 = a count (returns with a1 = 1 at once when it is below 2), a2 = a slot pointer. Fills a frame buffer through
// 0x08931B74; the first word the slot holds is asked 0x08931E54 (vtable +0xC into the frame's word), and when that hits the slot's second
// word is handled (vtable +0x3C into a frame record, 0x08931990, 0x08A85B1C, and 0x08A5BAD8 / 0x08A5B9EC on the object). It ends with
// the frame word's release (0x08B60804 and 0x08B8542C) and 0x08931C38 on the buffer.
void func_0883F2E8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x50u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x40u}, {19u, 0x3Cu}, {18u, 0x38u}, {17u, 0x34u}, {16u, 0x30u}});
    const bool short_count = static_cast<s32>(ctx.gpr[5]) < 2;
    ctx.gpr[5] = short_count ? 1u : 0u;
    if (short_count) return;

    const u32 object = ctx.gpr[4];
    const u32 slot_ptr = ctx.gpr[6];
    const u32 buffer = frame.at(0x10u);
    ctx.gpr[4] = buffer;
    call_here(rt, ctx, 0x08931B74u);

    const u32 owner = word(rt, slot_ptr);
    if (owner == 0u) {
        ctx.gpr[4] = 0x08C9BD48u;
        call_here(rt, ctx, 0x08A5BB7Cu);
    }
    ctx.gpr[3] = word(rt, owner);
    ctx.gpr[5] = owner;
    ctx.gpr[2] = word(rt, ctx.gpr[3] + 0xCu);
    ctx.gpr[4] = frame.at(0x8u);
    call_here(rt, ctx, ctx.gpr[2]);
    ctx.gpr[5] = word(rt, frame.at(0x8u));
    ctx.gpr[4] = buffer;
    call_here(rt, ctx, 0x08931E54u);

    if (ctx.gpr[2] != 0u) {
        const u32 second = word(rt, slot_ptr + 4u);
        if (second == 0u) {
            ctx.gpr[4] = 0x08C9BD48u;
            call_here(rt, ctx, 0x08A5BB7Cu);
        }
        ctx.gpr[3] = word(rt, second);
        ctx.gpr[4] = second;
        ctx.gpr[2] = word(rt, ctx.gpr[3] + 0x3Cu);
        const u32 record = frame.at(0x4u);
        call_here(rt, ctx, ctx.gpr[2]);
        ctx.gpr[5] = ctx.gpr[2];
        ctx.gpr[4] = buffer;
        call_here(rt, ctx, 0x08931990u);
        ctx.gpr[5] = ctx.gpr[2];
        ctx.gpr[4] = record;
        call_here(rt, ctx, 0x08A85B1Cu);
        ctx.gpr[5] = word(rt, record);
        if (object != record) {
            ctx.gpr[4] = object;
            call_here(rt, ctx, 0x08A5BAD8u);
        }
        ctx.gpr[4] = record;
        call_here(rt, ctx, 0x08A5B9ECu);
    }

    ctx.gpr[4] = word(rt, frame.at(0x8u));
    ctx.gpr[2] = 0x08D74FD0u;
    const u32 base = ctx.gpr[4] - 0xCu;
    ctx.gpr[4] -= 4u;
    if (base != ctx.gpr[2]) {
        ctx.gpr[5] = 0xFFFFFFFFu;
        call_here(rt, ctx, 0x08B60804u);
        ctx.gpr[4] = base;
        if (static_cast<s32>(ctx.gpr[2]) <= 0) {
            ctx.gpr[5] = frame.at(0x0u);
            call_here(rt, ctx, 0x08B8542Cu);
        }
    }
    ctx.gpr[4] = buffer;
    call_here(rt, ctx, 0x08931C38u);
}
// Takes a0 = the object. Two calls on a frame record (0x08AB85F0, 0x08AB856C) give a handle; when the word at the frame's +0x10 is
// positive, 0x088756F0(object, 0x08CA0084, 0x08CA0074) gives a value that either leaves v0 = 0x08D70000 or runs 0x0886C798 and
// 0x0886DF08 on the object with the handle. The record word at +8 is then compared with 0x08D75298 (the empty value) and, when it
// differs, released by 0x08B60804 and 0x08B93554 (the second release uses the frame's +1 byte as its argument).
void func_0887A70C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x20u), G[16]); put(rt, frame.at(0x24u), G[17]); put(rt, frame.at(0x2Cu), G[31]); put(rt, frame.at(0x28u), G[18]); G[16] = frame.at(8u); G[17] = G[4]; G[4] = G[16]; call_here(rt, ctx, 0x08AB85F0u); G[4] = G[16]; call_here(rt, ctx, 0x08AB856Cu); G[18] = G[2]; G[2] = word(rt, frame.at(0x10u)); bool release = false; if (static_cast<std::int32_t>(G[2]) > 0) { G[5] = 0x08CA0084u; G[6] = 0x08CA0074u; G[4] = G[17]; call_here(rt, ctx, 0x088756F0u); G[16] = G[2]; if (G[2] == 0u) { G[2] = 0x08D70000u; G[17] = 0x08D75298u; } else { G[5] = word(rt, G[17]); G[6] = G[18]; G[4] = frame.at(4u); call_here(rt, ctx, 0x0886C798u); G[5] = word(rt, frame.at(4u)); G[4] = G[16]; G[6] = 0u; call_here(rt, ctx, 0x0886DF08u); G[4] = word(rt, frame.at(4u)); G[2] = 0x08D70000u; G[17] = 0x08D75298u; G[16] = G[4] - 0xCu; if (G[16] != G[17]) { G[4] -= 4u; G[5] = 0xFFFFFFFFu; call_here(rt, ctx, 0x08B60804u); if (static_cast<std::int32_t>(G[2]) <= 0) { G[4] = G[16]; G[5] = frame.at(1u); call_here(rt, ctx, 0x08B93554u); } } } G[4] = word(rt, frame.at(8u)); G[16] = G[4] - 0xCu; if (G[16] != G[17]) { G[4] -= 4u; release = true; } } else { G[4] = word(rt, frame.at(8u)); G[2] = 0x08D75298u; G[16] = G[4] - 0xCu; if (G[16] != G[2]) { G[4] -= 4u; release = true; } } if (release) { G[5] = 0xFFFFFFFFu; call_here(rt, ctx, 0x08B60804u); if (static_cast<std::int32_t>(G[2]) <= 0) { G[4] = G[16]; G[5] = frame.at(0u); call_here(rt, ctx, 0x08B93554u); } } G[16] = word(rt, frame.at(0x20u)); G[17] = word(rt, frame.at(0x24u)); G[18] = word(rt, frame.at(0x28u)); }  } }
// Takes a0 = the object. Two calls on a frame record (0x08AB85F0, 0x08AB856C) give a handle; when the word at the frame's +0x10 is
// positive, 0x088756F0(object, 0x08CA0070, 0x08CA0074) gives a value that either leaves v0 = 0x08D70000 or runs 0x0886C798 and
// 0x0886EB48 on the object with the handle. The record word at +8 is then compared with 0x08D75298 (the empty value) and, when it
// differs, released by 0x08B60804 and 0x08B93554 (the second release uses the frame's +1 byte as its argument).
void func_0887A950(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x20u}, {17u, 0x24u}, {18u, 0x28u}, {31u, 0x2Cu}});
    const u32 object = ctx.gpr[4];
    const u32 record = frame.at(0x8u);

    ctx.gpr[4] = record;
    call_here(rt, ctx, 0x08AB85F0u);
    ctx.gpr[4] = record;
    call_here(rt, ctx, 0x08AB856Cu);
    const u32 handle = ctx.gpr[2];

    u32 expected = 0x08D75298u;
    ctx.gpr[2] = word(rt, frame.at(0x10u));
    if (static_cast<s32>(ctx.gpr[2]) > 0) {
        ctx.gpr[5] = 0x08CA0070u;
        ctx.gpr[6] = 0x08CA0074u;
        ctx.gpr[4] = object;
        call_here(rt, ctx, 0x088756F0u);
        const u32 found = ctx.gpr[2];
        if (found == 0u) {
            ctx.gpr[2] = 0x08D70000u;
            expected = 0x08D75298u;
        } else {
            ctx.gpr[5] = word(rt, object);
            ctx.gpr[6] = handle;
            ctx.gpr[4] = frame.at(0x4u);
            call_here(rt, ctx, 0x0886C798u);
            ctx.gpr[5] = word(rt, frame.at(0x4u));
            ctx.gpr[4] = found;
            ctx.gpr[6] = 0u;
            call_here(rt, ctx, 0x0886EB48u);
            ctx.gpr[4] = word(rt, frame.at(0x4u));
            ctx.gpr[2] = 0x08D70000u;
            expected = 0x08D75298u;
            const u32 inner = ctx.gpr[4] - 0xCu;
            if (inner != expected) {
                ctx.gpr[4] -= 4u;
                ctx.gpr[5] = 0xFFFFFFFFu;
                call_here(rt, ctx, 0x08B60804u);
                if (static_cast<s32>(ctx.gpr[2]) <= 0) {
                    ctx.gpr[4] = inner;
                    ctx.gpr[5] = frame.at(0x1u);
                    call_here(rt, ctx, 0x08B93554u);
                }
            }
        }
    } else {
        ctx.gpr[2] = 0x08D75298u;
    }

    bool release = false;
    ctx.gpr[4] = word(rt, record);
    const u32 base = ctx.gpr[4] - 0xCu;
    if (base != expected) {
        ctx.gpr[4] -= 4u;
        release = true;
    }
    if (release) {
        ctx.gpr[5] = 0xFFFFFFFFu;
        call_here(rt, ctx, 0x08B60804u);
        if (static_cast<s32>(ctx.gpr[2]) <= 0) {
            ctx.gpr[4] = base;
            ctx.gpr[5] = frame.at(0x0u);
            call_here(rt, ctx, 0x08B93554u);
        }
    }
}
// Takes a0 = a list head object (its word +0xC is the first node), a1 = a node, a2 = the end node. When a1 is the first node and a2 is the
// object's own sentinel (object + 4) the list is emptied through 0x08C345A8 and its links are reset. Otherwise nodes are walked from a1 up to
// a2: each step asks 0x08B5F100 for the next node and 0x08B5F444 for the one after, releases the node's +0x10 record (0x08B60804 and
// 0x08B8542C unless it is the 0x08D74FD0 sentinel), calls 0x08A5BC54(node, 0x1C, 4) and counts the object's word +0x14 down.
// Returns v0 = 0x08D70000 when there is nothing to walk, otherwise as the last call left it (the count after the walk).
void func_08C34650(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x40u); put(rt, frame.at(0x24u), G[21]); put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x30u), G[31]); put(rt, frame.at(0x2Cu), G[23]); put(rt, frame.at(0x28u), G[22]); put(rt, frame.at(0x20u), G[20]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x10u), G[16]); G[21] = G[6]; G[19] = G[4]; G[2] = word(rt, G[4] + 0xCu); G[17] = G[5]; bool all = false; if (G[2] == G[5]) { G[22] = G[4] + 4u; all = G[6] == G[22]; } if (all) { G[5] = word(rt, G[4] + 8u); call_here(rt, ctx, 0x08C345A8u); put(rt, G[19] + 0x10u, G[22]); put(rt, G[19] + 0x14u, 0u); put(rt, G[19] + 0xCu, G[22]); put(rt, G[19] + 8u, 0u); } else { G[2] = 0x08D70000u; if (G[21] != G[5]) { G[23] = 0x08D74FD0u; G[20] = G[5]; G[22] = G[19] + 4u; do { G[4] = G[17]; call_here(rt, ctx, 0x08B5F100u); G[4] = G[20]; G[5] = G[22]; G[17] = G[2]; call_here(rt, ctx, 0x08B5F444u); G[18] = G[2]; G[2] = word(rt, G[2] + 0x10u); G[5] = 0xFFFFFFFFu; G[20] = G[17]; G[16] = G[2] - 0xCu; G[4] = G[2] - 4u; if (G[16] != G[23]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[4] = G[18]; G[5] = 0x1Cu; G[6] = 4u; call_here(rt, ctx, 0x08A5BC54u); G[2] = word(rt, G[19] + 0x14u); G[2] -= 1u; put(rt, G[19] + 0x14u, G[2]); } while (G[21] != G[17]); } } G[21] = word(rt, frame.at(0x24u)); G[19] = word(rt, frame.at(0x1Cu)); G[17] = word(rt, frame.at(0x14u)); G[23] = word(rt, frame.at(0x2Cu)); G[22] = word(rt, frame.at(0x28u)); G[20] = word(rt, frame.at(0x20u)); G[18] = word(rt, frame.at(0x18u)); G[16] = word(rt, frame.at(0x10u)); }  } }

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_283
} // namespace gt::game

#define HOT283(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_283::name, gt::ReturnKind::kind)
HOT283(0x088AAF00u, func_088AAF00, Word);
HOT283(0x088EBEB8u, func_088EBEB8, Word);
HOT283(0x088F7C30u, func_088F7C30, Word);
HOT283(0x088E9A6Cu, func_088E9A6C, Word);
HOT283(0x0896D72Cu, func_0896D72C, Word);
HOT283(0x0883B6D4u, func_0883B6D4, Word);
HOT283(0x0883F2E8u, func_0883F2E8, Word);
HOT283(0x0887A70Cu, func_0887A70C, Word);
HOT283(0x0887A950u, func_0887A950, Word);
HOT283(0x08C34650u, func_08C34650, Word);
