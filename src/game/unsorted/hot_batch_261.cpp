// Hot batch 261: small functions no route reaches, written by hand from `tools.disasm` and verified by synthetic
// cases (a float wrap into a range, clamped float setters with dirty flags, a jump table on a code, a range search over
// float pairs, a retry loop and calls through saved registers).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>
#include <utility>

namespace gt::game {
namespace hot_batch_261 {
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

// 0x089010A0: f12 is first moved by -f13; with a1's low byte set that is the result. Otherwise the float at a0+0x14
// bounds it: above the limit's half f12 drops by the limit, below the negated half it grows by it. f0 = f12.
void func_089010A0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 flag = ctx.gpr[5] & 0xFFu;
    ctx.fpr[12] = ctx.fpr[12] - ctx.fpr[13];
    if (flag == 0u) {
        const float limit = float_at(rt, ctx.gpr[4] + 0x14u);
        const float half = psp_mul(limit, 0.5f);
        // the asm's `neg.s` is an exact sign flip
        const float negative_half = std::bit_cast<float>(std::bit_cast<u32>(half) ^ 0x80000000u);
        if (half < ctx.fpr[12]) ctx.fpr[12] = ctx.fpr[12] - limit;
        else if (ctx.fpr[12] < negative_half) ctx.fpr[12] = ctx.fpr[12] + limit;
    }
    ctx.fpr[0] = ctx.fpr[12];
}
// 0x08930244: calls 0x089363FC(a0, a1), then 0x08936578 with v0 of the first call as a0, the entry a0 as a2 and the entry
// a1 as a3 (a1 as the first call left it). Returns v1 = a1 = 0x28 and v0 as 0x08936578 left it.
void func_08930244(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{17u, 0x4u}, {16u, 0x0u}, {31u, 0x8u}});
    ctx.gpr[16] = ctx.gpr[4];
    ctx.gpr[17] = ctx.gpr[5];
    call_here(rt, ctx, 0x089363FCu);
    ctx.gpr[4] = ctx.gpr[2];
    ctx.gpr[6] = ctx.gpr[16];
    ctx.gpr[7] = ctx.gpr[17];
    call_here(rt, ctx, 0x08936578u);
    ctx.gpr[5] = 0x28u;
    ctx.gpr[3] = 0x28u;
}
// 0x0894D5F0: with a1 not below a0's word at +8 the function returns 0; otherwise 0x0894CF40(a0, a1) picks an entry
// and the function returns 1 after clearing the entry's word at +8 — or 0 without clearing it when that entry's word
// at +4 is 0.
void func_0894D5F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x0u}});
    const u32 object = ctx.gpr[4];
    if (!(static_cast<s32>(ctx.gpr[5]) < static_cast<s32>(word(rt, object + 0x8u)))) {
        ctx.gpr[2] = 0u;
        return;
    }
    const u32 entry = call_set(rt, ctx, 0x0894CF40u, {object, ctx.gpr[5]});
    if (word(rt, entry + 0x4u) == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    put(rt, entry + 0x8u, 0u);
    ctx.gpr[2] = 1u;
}
// 0x0895FF70: a1 = 1 unless the object at a0 is not ready: its halfword at +0x30 is zero and the byte at 0x08CDE70D is
// zero, or the byte at +0x32 is zero and the byte at 0x08CF3650 is zero and the byte at +0x33 is zero. v0 = a1.
void func_0895FF70(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    u32 ready = 1u;
    if (load16(object + 0x30u) == 0u) {
        ctx.gpr[3] = load8(0x08CDE70Du);
        if (ctx.gpr[3] == 0u) {
            ready = 0u;
        } else if (load8(object + 0x32u) == 0u) {
            ctx.gpr[3] = load8(0x08CF3650u);
            if (ctx.gpr[3] != 0u) {
                ready = 0u;
            } else if (load8(object + 0x33u) == 0u) {
                ready = 0u;
            }
        }
    }
    ctx.gpr[5] = ready;
    ctx.gpr[2] = ready;
}
// 0x0898D854: available = word(a0+0x4A8) - word(a0+0x4BC) - word(a0+0x4AC); not positive returns 0. Otherwise the
// cursor at +0x4BC advances by a1 when a1 is below that, or to the end otherwise, the flag byte at +0x4C0 becomes 1
// and the function returns 1.
void func_0898D854(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const u32 begin = word(rt, object + 0x4BCu);
    const s32 available = static_cast<s32>(word(rt, object + 0x4A8u) - begin - word(rt, object + 0x4ACu));
    if (available <= 0) {
        ctx.gpr[2] = 0u;
        return;
    }
    const bool fits = static_cast<s32>(ctx.gpr[5]) < available;
    put(rt, object + 0x4BCu, fits ? begin + ctx.gpr[5] : begin + static_cast<u32>(available));
    store8(object + 0x4C0u, 1u);
    ctx.gpr[2] = 1u;
}
// 0x089963EC: polls 0x0899639C(a0) until it returns 2, and between polls runs 0x08B1A844() and 0x089C4558(1); the
// function returns the 2 it stopped on.
void func_089963EC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{17u, 0x4u}, {16u, 0x0u}, {31u, 0x8u}});
    const u32 object = ctx.gpr[4];
    ctx.gpr[17] = 2u;
    ctx.gpr[16] = object;
    u32 status;
    for (;;) {
        status = call_set(rt, ctx, 0x0899639Cu, {object});
        if (status == 2u) break;
        call_set(rt, ctx, 0x08B1A844u, {});
        call_set(rt, ctx, 0x089C4558u, {1u});
    }
    ctx.gpr[2] = status;
}
void func_08B1A174(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; { G[4] = G[4] + 0x10u; jump(ctx, 0x08B1A16Cu); } }
// 0x08B52320: for a0 < 11 the value comes from the jump table at 0x08C955B8 indexed by a0: the four cases give 8, 0x10,
// 0x20 and 4, every other entry gives 0. a0 >= 11 gives 0. a0 becomes the table entry; v1 is the table base (0x08C90000
// when a0 >= 11).
void func_08B52320(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    constexpr u32 kJumpTable = 0x08C955B8u;
    const u32 index = ctx.gpr[4];
    if (index >= 0xBu) {
        ctx.gpr[3] = 0x08C90000u;
        ctx.gpr[2] = 0u;
        return;
    }
    const u32 entry = word(rt, (index << 2) + kJumpTable);
    u32 value = 0u;
    switch (entry) {
    case 0x08B52344u: value = 8u; break;
    case 0x08B52354u: value = 0x10u; break;
    case 0x08B5235Cu: value = 0x20u; break;
    case 0x08B52364u: value = 4u; break;
    default: break;
    }
    ctx.gpr[4] = entry;
    ctx.gpr[3] = kJumpTable;
    ctx.gpr[2] = value;
}
// 0x08965C40: a0 = object (a1 = object). f12 below 0 becomes 0. f0 = the float at +78 before any store, v0 = 0x00100000.
// When f12 differs from that float it is stored there, and the flag words +0xE0 (| 0x00100000) and +0xE4 (| 4) are
// set; a0 and v1 then hold the new words.
void func_08965C40(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    auto &F = ctx.fpr;
    const u32 object = ctx.gpr[4];
    ctx.gpr[5] = object;
    if (F[12] < 0.0f) F[12] = 0.0f;
    F[0] = float_at(rt, object + 0x78u);
    ctx.gpr[2] = 0x00100000u;
    if (!(F[12] == F[0])) {
        const u32 low = word(rt, object + 0xE0u) | 0x00100000u;
        const u32 high = word(rt, object + 0xE4u) | 4u;
        ctx.gpr[4] = low;
        ctx.gpr[3] = high;
        put_float(rt, object + 0x78u, F[12]);
        put(rt, object + 0xE4u, high);
        put(rt, object + 0xE0u, low);
    }
}
// 0x08965C90: a0 = object (a1 = object). f12 below 0 becomes 0. f0 = the float at +7C before any store, v0 = 0x00100000.
// When f12 differs from that float it is stored there, and the flag words +0xE0 (| 0x00100000) and +0xE4 (| 4) are
// set; a0 and v1 then hold the new words.
void func_08965C90(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    auto &F = ctx.fpr;
    const u32 object = ctx.gpr[4];
    ctx.gpr[5] = object;
    if (F[12] < 0.0f) F[12] = 0.0f;
    F[0] = float_at(rt, object + 0x7Cu);
    ctx.gpr[2] = 0x00100000u;
    if (!(F[12] == F[0])) {
        const u32 low = word(rt, object + 0xE0u) | 0x00100000u;
        const u32 high = word(rt, object + 0xE4u) | 4u;
        ctx.gpr[4] = low;
        ctx.gpr[3] = high;
        put_float(rt, object + 0x7Cu, F[12]);
        put(rt, object + 0xE4u, high);
        put(rt, object + 0xE0u, low);
    }
}
// 0x0892B9DC: calls 0x08B2235C(a1, object). Then, when the word at object+0x2C is set, calls the function in slot +0xC of
// that object's vtable with a0 = that object and a1 = word(object+0x260)+0x40. Finally clears the word at the address
// stored at object+0x260.
void func_0892B9DC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x10u); put(rt, frame.at(0u), G[16]); G[16] = G[4]; G[4] = G[5]; put(rt, frame.at(4u), G[31]); G[5] = G[16]; call_here(rt, ctx, 0x08B2235Cu); G[2] = word(rt, G[16] + 0x2Cu); G[4] = G[2]; if (G[2] != 0u) { G[2] = word(rt, G[2]); G[5] = word(rt, G[16] + 0x260u); G[3] = word(rt, G[2] + 0xCu); G[5] = G[5] + 0x40u; call_here(rt, ctx, G[3]); } G[2] = word(rt, G[16] + 0x260u); put(rt, G[2], 0u); G[16] = word(rt, frame.at(0u)); } }
// 0x08A6872C: allocates 0x10 bytes with 0x08A5BC14, initialises them with 0x08A68700(block, ?, a0, a1) and returns
// the block. 0x08A68700 reads only a0, a2 and a3; a1 is whatever the allocator left behind.
void func_08A6872C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0xCu}, {18u, 0x8u}, {17u, 0x4u}});
    const u32 object = ctx.gpr[4], index = ctx.gpr[5];
    ctx.gpr[16] = object;
    ctx.gpr[17] = index;
    const u32 block = call_set(rt, ctx, 0x08A5BC14u, {0x10u});
    ctx.gpr[18] = block;
    call_set(rt, ctx, 0x08A68700u, {block, ctx.gpr[5], object, index});
    ctx.gpr[2] = block;
}
// 0x08918C84: a1 is a header: count at +0x20, the entries from +0x24 (0x7C bytes each). Scans the entries in order: when
// an entry's float at +4 is at most f12 and f12 is below its float at +8, returns that entry's address in v0. Returns 0
// when no entry qualifies (or count <= 0).
void func_08918C84(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    auto &F = ctx.fpr;
    const u32 header = ctx.gpr[5];
    const s32 count = static_cast<s32>(word(rt, header + 0x20u));
    ctx.gpr[6] = static_cast<u32>(count);
    ctx.gpr[2] = 0u;
    if (count <= 0) return;

    u32 entry = word(rt, header + 0x24u);
    s32 index = 0;
    F[0] = float_at(rt, entry + 4u);
    for (;;) {
        index += 1;
        const u32 current = entry;
        const bool low = F[0] <= F[12];
        const bool more = index < count;
        entry += 0x7Cu;
        if (low) {
            F[0] = float_at(rt, current + 8u);
            if (F[12] < F[0]) {
                ctx.gpr[2] = current;
                ctx.gpr[3] = more ? 1u : 0u;
                ctx.gpr[4] = static_cast<u32>(index);
                ctx.gpr[5] = entry;
                return;
            }
        }
        if (!more) break;
        F[0] = float_at(rt, entry + 4u);
    }
    ctx.gpr[2] = 0u;
    ctx.gpr[3] = 0u;
    ctx.gpr[4] = static_cast<u32>(index);
    ctx.gpr[5] = entry;
}
// 0x089190BC: calls 0x088DF13C(a1, a2) and takes its v0 as a pointer: word +0x18 becomes a1 and the float at +0 becomes
// f12 of 0x08918FB0(object, a1, f12). That call's f0 is stored at a3 (the caller's out-pointer), and the function
// tail-jumps to 0x08918C84 with f12 = that float, a0 = object and a1 = word(object+0x1F8).
void func_089190BC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x10u); auto &F = ctx.fpr; put(rt, frame.at(0u), G[16]); G[16] = G[4]; G[4] = G[5]; G[5] = G[6]; put(rt, frame.at(8u), G[31]); put(rt, frame.at(4u), G[17]); G[17] = G[7]; call_here(rt, ctx, 0x088DF13Cu); G[5] = word(rt, G[2] + 0x18u); F[12] = float_at(rt, G[2]); G[4] = G[16]; call_here(rt, ctx, 0x08918FB0u); put_float(rt, G[17], F[0]); F[12] = F[0]; G[4] = G[16]; G[5] = word(rt, G[16] + 0x1F8u); G[17] = word(rt, frame.at(4u)); G[16] = word(rt, frame.at(0u)); } jump(ctx, 0x08918C84u); } }

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_261
} // namespace gt::game

#define HOT261(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_261::name, gt::ReturnKind::kind)
HOT261(0x089010A0u, func_089010A0, Float);
HOT261(0x08930244u, func_08930244, Word);
HOT261(0x0894D5F0u, func_0894D5F0, Word);
HOT261(0x0895FF70u, func_0895FF70, Word);
HOT261(0x0898D854u, func_0898D854, Word);
HOT261(0x089963ECu, func_089963EC, Word);
// HOT261(0x08B1A174u, func_08B1A174, Word);  // no comparable synthetic case yet
HOT261(0x08B52320u, func_08B52320, Word);
HOT261(0x08965C40u, func_08965C40, Word);
HOT261(0x08965C90u, func_08965C90, Word);
// HOT261(0x0892B9DCu, func_0892B9DC, Word);  // no comparable synthetic case yet
HOT261(0x08A6872Cu, func_08A6872C, Word);
HOT261(0x08918C84u, func_08918C84, Word);
// HOT261(0x089190BCu, func_089190BC, Word);  // no comparable synthetic case yet
