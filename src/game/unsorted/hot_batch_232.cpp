// Hot batch 232: fifty-eight- to eighty-eight-instruction functions no route reaches, written by hand from `tools.disasm` and verified by
// synthetic cases (stream extractors through a virtual call, vector inserts, a float line split into steps,
// setters through null-checked temporary handles).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace hot_batch_232 {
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
    if (!(value >= -2327483648.0f && value < 2327483648.0f)) return 0x7FFFFFFF;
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

// The 0x08C57xxx family: after 0x08C55FDC reports success, the base of `self` (found through its vtable's -0xC entry) holds a handle
// at +0x84. A null handle calls 0x08B5A9FC. Otherwise the handle's vtable slot `slot` is called with the handle, two frame words, the
// base and `extra`; a non-zero out word then calls 0x08C54CFC. v0 is the callee's on the null path, `self` otherwise.
void call_through_handle(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, GuestFrame &frame, u32 self, u32 extra, u32 slot) {
    const u32 minus_one = 0xFFFFFFFFu;
    const u32 vtable = word(rt, self);
    const u32 displacement = word(rt, vtable - 0xCu);
    const u32 base = self + displacement;
    const u32 handle = word(rt, base + 0x84u);
    put(rt, frame.at(4u), 0u);
    ctx.gpr[3] = minus_one;
    ctx.gpr[4] = handle;
    ctx.gpr[7] = base;
    if (handle == 0u) {
        ctx.gpr[2] = displacement;
        call_here(rt, ctx, 0x08B5A9FCu);
        return;
    }
    const u32 handle_vtable = word(rt, handle);
    put(rt, frame.at(0x18u), word(rt, base + 0x78u));
    put(rt, frame.at(0x14u), minus_one);
    put(rt, frame.at(0x1Cu), minus_one);
    put(rt, frame.at(0x10u), 0u);
    const u32 method = word(rt, handle_vtable + slot);
    ctx.gpr[2] = method;
    ctx.gpr[5] = frame.at(0x18u);
    ctx.gpr[6] = frame.at(0x10u);
    ctx.gpr[8] = frame.at(4u);
    ctx.gpr[9] = extra;
    ctx.gpr[10] = handle_vtable;
    call_here(rt, ctx, method);
    put(rt, frame.at(8u), ctx.gpr[2]);
    put(rt, frame.at(0xCu), ctx.gpr[3]);
    put(rt, frame.at(0x20u), ctx.gpr[2]);
    put(rt, frame.at(0x24u), ctx.gpr[3]);
    const u32 flag = word(rt, frame.at(4u));
    ctx.gpr[2] = self;
    if (flag != 0u) {
        const u32 owner = self + word(rt, word(rt, self) - 0xCu);
        ctx.gpr[4] = owner;
        ctx.gpr[5] = word(rt, owner + 0x14u) | flag;
        call_here(rt, ctx, 0x08C54CFCu);
        ctx.gpr[2] = self;
    }
}

// Body of each 0x08C57xxx function: keeps s0/s1, tests 0x08C55FDC's out byte, then null_handle / slot call.
void null_handle_call(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, GuestFrame &frame, u32 slot) {
    put(rt, frame.at(0x30u), ctx.gpr[16]);
    put(rt, frame.at(0x34u), ctx.gpr[17]);
    put(rt, frame.at(0x38u), ctx.gpr[31]);
    const u32 self = ctx.gpr[4];
    const u32 extra = ctx.gpr[5];
    ctx.gpr[16] = self;
    ctx.gpr[17] = extra;
    ctx.gpr[6] = 0u;
    ctx.gpr[4] = frame.at(0u);
    ctx.gpr[5] = self;
    call_here(rt, ctx, 0x08C55FDCu);
    const bool ok = rt.memory().load8(frame.at(0u)) != 0u;
    ctx.gpr[2] = self;
    if (ok) call_through_handle(rt, ctx, frame, self, extra, slot);
    ctx.gpr[17] = word(rt, frame.at(0x34u));
    ctx.gpr[16] = word(rt, frame.at(0x30u));
}

// Shared by the 08BFAA94 family: when begin != end, one element is added (0x08B79BAC). Otherwise a stride is computed from the count,
// the new block comes from 0x08A5BC20, two fills run through `fill_target` and a final call through `final_target`. v0 is the callee's
// on the grow path and the new total otherwise.
void grow_range(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, GuestFrame &frame, u32 self, u32 dst, u32 src, u32 sentinel,
                u32 fill_target, u32 final_target) {
    u32 begin = word(rt, self + 4u);
    const u32 end = word(rt, self + 8u);
    if (begin != end) {
        if (begin != 0u) {
            put(rt, begin, word(rt, begin - 4u));
            begin = word(rt, self + 4u);
        }
        const u32 node = begin;
        const u32 before = node - 4u;
        put(rt, self + 4u, node + 4u);
        const u32 aligned = (before - dst) & ~3u;
        const u32 value = word(rt, src);
        ctx.gpr[4] = node - aligned;
        ctx.gpr[6] = aligned;
        call_here(rt, ctx, 0x08B79BACu);
        put(rt, dst, value);
        return;
    }
    u32 count = sra(begin - word(rt, self), 2u);
    if (count == 0x3FFFFFFFu) {
        ctx.gpr[4] = sentinel;
        call_here(rt, ctx, 0x08B5ADDCu);
        count = ctx.gpr[2];
    }
    u32 stride = 4u;
    if (count != 0u) {
        const u32 doubled = count << 1;
        stride = doubled < count ? 0xFFFFFFFCu : doubled << 2;
    }
    ctx.gpr[4] = stride;
    ctx.gpr[5] = 4u;
    call_here(rt, ctx, 0x08A5BC20u);
    const u32 block = ctx.gpr[2];
    ctx.gpr[4] = word(rt, self);
    ctx.gpr[5] = dst;
    ctx.gpr[6] = block;
    ctx.gpr[7] = frame.at(2u);
    call_here(rt, ctx, fill_target);
    const u32 cursor = ctx.gpr[2];
    if (cursor != 0u) put(rt, cursor, word(rt, src));
    ctx.gpr[4] = dst;
    ctx.gpr[5] = word(rt, self + 4u);
    ctx.gpr[6] = cursor + 4u;
    ctx.gpr[7] = frame.at(1u);
    call_here(rt, ctx, fill_target);
    const u32 new_dst = ctx.gpr[2];
    ctx.gpr[4] = word(rt, self);
    ctx.gpr[5] = word(rt, self + 4u);
    ctx.gpr[6] = frame.at(0u);
    call_here(rt, ctx, final_target);
    const u32 first = word(rt, self);
    const u32 span = sra(word(rt, self + 8u) - first, 2u);
    if (first != 0u) {
        ctx.gpr[4] = first;
        ctx.gpr[5] = span << 2;
        ctx.gpr[6] = 4u;
        call_here(rt, ctx, 0x08A5BC54u);
    }
    const u32 total = block + stride;
    put(rt, self + 8u, total);
    put(rt, self + 4u, new_dst);
    put(rt, self, block);
    ctx.gpr[2] = total;
}

// Shared by 089F5660 and its two copies: the first call (`first_target`), then the list calls and the final 0x08A5B9EC calls.
void pair_setup(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, GuestFrame &frame, u32 self, u32 first_target, u32 null_name) {
    ctx.gpr[4] = frame.at(0u);
    const u32 out_a = frame.at(4u);
    call_here(rt, ctx, first_target);
    const u32 out_b = frame.at(8u);
    ctx.gpr[4] = out_a;
    ctx.gpr[5] = self;
    call_here(rt, ctx, 0x089AB370u);
    ctx.gpr[4] = out_b;
    ctx.gpr[5] = self + 4u;
    call_here(rt, ctx, 0x08969244u);
    u32 target = word(rt, frame.at(0u));
    ctx.gpr[2] = word(rt, frame.at(4u));
    if (target == 0u) {
        ctx.gpr[4] = null_name;
        call_here(rt, ctx, 0x08A5BB7Cu);
        ctx.gpr[2] = word(rt, frame.at(4u));
    }
    put(rt, target + 0x1Cu, ctx.gpr[2]);
    target = word(rt, frame.at(0u));
    ctx.gpr[2] = word(rt, frame.at(8u));
    if (target == 0u) {
        ctx.gpr[4] = null_name;
        call_here(rt, ctx, 0x08A5BB7Cu);
        ctx.gpr[2] = word(rt, frame.at(8u));
    }
    u32 extra = 0u;
    if (ctx.gpr[2] != 0u) {
        extra = ctx.gpr[2];
        ctx.gpr[4] = extra;
        call_here(rt, ctx, 0x08A5BA08u);
    }
    ctx.gpr[4] = word(rt, target + 0x20u);
    if (ctx.gpr[4] != 0u) call_here(rt, ctx, 0x08A5B930u);
    put(rt, target + 0x20u, extra);
    ctx.gpr[4] = out_b;
    call_here(rt, ctx, 0x08A5B9ECu);
    ctx.gpr[4] = out_a;
    call_here(rt, ctx, 0x08A5B9ECu);
    ctx.gpr[4] = frame.at(0u);
    call_here(rt, ctx, 0x08A5B9ECu);
}

} // namespace

#define G ctx.gpr
#define load8(address) rt.memory().load8(address)
#define load16(address) rt.memory().load16(address)
#define store8(address, value) rt.memory().store8((address), static_cast<std::uint8_t>(value))
#define store16(address, value) rt.memory().store16((address), static_cast<std::uint16_t>(value))

void func_0890E7DC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x50u); G[1] = 0x3C800000u; ctx.fpr[0] = std::bit_cast<float>(G[1]); put_float(rt, frame.at(0x24u), ctx.fpr[21]); ctx.fpr[21] = ctx.fpr[14] - ctx.fpr[12]; ctx.fpr[1] = std::bit_cast<float>(bits_of(ctx.fpr[21]) & 0x7FFFFFFFu); put_float(rt, frame.at(0x20u), ctx.fpr[20]); ctx.fpr[1] = psp_mul(ctx.fpr[1], ctx.fpr[0]); ctx.fpr[20] = ctx.fpr[18] - ctx.fpr[16]; ctx.fpr[2] = std::bit_cast<float>(bits_of(ctx.fpr[20]) & 0x7FFFFFFFu); ctx.fpr[2] = psp_mul(ctx.fpr[2], ctx.fpr[0]); put_float(rt, frame.at(0x44u), ctx.fpr[29]); G[2] = frame.at(0u); ctx.fpr[29] = ctx.fpr[16]; const bool less = ctx.fpr[1] < ctx.fpr[2]; put_float(rt, frame.at(0x40u), ctx.fpr[28]); ctx.fpr[28] = ctx.fpr[12]; put_float(rt, frame.at(0x3Cu), ctx.fpr[27]); ctx.fpr[27] = ctx.fpr[13]; put_float(rt, frame.at(0x38u), ctx.fpr[26]); ctx.fpr[26] = ctx.fpr[15]; put_float(rt, frame.at(0x34u), ctx.fpr[25]); ctx.fpr[25] = ctx.fpr[17]; put_float(rt, frame.at(0x30u), ctx.fpr[24]); ctx.fpr[24] = ctx.fpr[19]; put(rt, frame.at(0x18u), G[31]); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x10u), G[16]); put_float(rt, frame.at(0x2Cu), ctx.fpr[23]); put_float(rt, frame.at(0x28u), ctx.fpr[22]); put_float(rt, frame.at(4u), ctx.fpr[1]); if (!less) G[2] = frame.at(4u); put_float(rt, frame.at(0u), ctx.fpr[2]); ctx.fpr[12] = float_at(rt, G[2]); call_here(rt, ctx, 0x08B661E8u); G[16] = static_cast<std::uint32_t>(trunc_w_s(ctx.fpr[0])); ctx.fpr[0] = static_cast<float>(static_cast<std::int32_t>(G[16])); ctx.fpr[23] = ctx.fpr[20] / ctx.fpr[0]; ctx.fpr[22] = ctx.fpr[21] / ctx.fpr[0]; if (static_cast<std::int32_t>(G[16]) > 0) { ctx.fpr[12] = ctx.fpr[28]; ctx.fpr[16] = ctx.fpr[29]; G[17] = 0u; do { ctx.fpr[20] = ctx.fpr[12] + ctx.fpr[22]; ctx.fpr[21] = ctx.fpr[16] + ctx.fpr[23]; ctx.fpr[13] = ctx.fpr[27]; ctx.fpr[15] = ctx.fpr[26]; ctx.fpr[14] = ctx.fpr[20]; ctx.fpr[17] = ctx.fpr[25]; ctx.fpr[18] = ctx.fpr[21]; ctx.fpr[19] = ctx.fpr[24]; G[17] += 1u; call_here(rt, ctx, 0x08B55218u); ctx.fpr[12] = ctx.fpr[20]; ctx.fpr[16] = ctx.fpr[21]; } while (G[16] != G[17]); } G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); ctx.fpr[29] = float_at(rt, frame.at(0x44u)); ctx.fpr[28] = float_at(rt, frame.at(0x40u)); ctx.fpr[27] = float_at(rt, frame.at(0x3Cu)); ctx.fpr[26] = float_at(rt, frame.at(0x38u)); ctx.fpr[25] = float_at(rt, frame.at(0x34u)); ctx.fpr[24] = float_at(rt, frame.at(0x30u)); ctx.fpr[23] = float_at(rt, frame.at(0x2Cu)); ctx.fpr[22] = float_at(rt, frame.at(0x28u)); ctx.fpr[21] = float_at(rt, frame.at(0x24u)); ctx.fpr[20] = float_at(rt, frame.at(0x20u)); } }
// 08BFAA94: range grow / block copy (see grow_range).
void func_08BFAA94(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    put(rt, frame.at(0x18u), G[18]);
    put(rt, frame.at(0x14u), G[17]);
    put(rt, frame.at(0x10u), G[16]);
    put(rt, frame.at(0x24u), G[31]);
    put(rt, frame.at(0x20u), G[20]);
    put(rt, frame.at(0x1Cu), G[19]);
    grow_range(rt, ctx, frame, G[4], G[5], G[6], 0x08CA5140u, 0x08BF90D4u, 0x08BF9044u);
    G[20] = word(rt, frame.at(0x20u));
    G[19] = word(rt, frame.at(0x1Cu));
    G[18] = word(rt, frame.at(0x18u));
    G[17] = word(rt, frame.at(0x14u));
    G[16] = word(rt, frame.at(0x10u));
}
// 08C576B4: 0x08C55FDC, then the handle call through vtable slot +0x30 (see null_handle_call).
void func_08C576B4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x40u); put(rt, frame.at(0x30u), G[16]); G[16] = G[4]; G[6] = 0u; put(rt, frame.at(0x34u), G[17]); G[4] = frame.at(0u); G[17] = G[5]; put(rt, frame.at(0x38u), G[31]); G[5] = G[16]; call_here(rt, ctx, 0x08C55FDCu); G[2] = load8(frame.at(0u)); const bool ok = G[2] != 0u; G[2] = G[16]; if (ok) { G[3] = word(rt, G[16]); put(rt, frame.at(4u), 0u); G[2] = word(rt, G[3] - 0xCu); G[7] = G[16] + G[2]; G[4] = word(rt, G[7] + 0x84u); G[3] = 0xFFFFFFFFu; if (G[4] == 0u) { call_here(rt, ctx, 0x08B5A9FCu); } else { G[2] = word(rt, G[7] + 0x78u); G[10] = word(rt, G[4]); put(rt, frame.at(0x18u), G[2]); G[9] = G[17]; G[5] = frame.at(0x18u); put(rt, frame.at(0x14u), G[3]); G[6] = frame.at(0x10u); put(rt, frame.at(0x1Cu), G[3]); put(rt, frame.at(0x10u), 0u); G[2] = word(rt, G[10] + 0x30u); G[8] = frame.at(4u); call_here(rt, ctx, G[2]); put(rt, frame.at(8u), G[2]); put(rt, frame.at(0xCu), G[3]); put(rt, frame.at(0x20u), G[2]); put(rt, frame.at(0x24u), G[3]); G[3] = word(rt, frame.at(4u)); G[2] = G[16]; if (G[3] != 0u) { G[2] = word(rt, G[16]); G[4] = word(rt, G[2] - 0xCu); G[4] = G[16] + G[4]; G[5] = word(rt, G[4] + 0x14u) | G[3]; call_here(rt, ctx, 0x08C54CFCu); G[2] = G[16]; } } } G[17] = word(rt, frame.at(0x34u)); G[16] = word(rt, frame.at(0x30u)); } }
// 089F5660: list call pair (see pair_setup).
void func_089F5660(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    G[2] = 2u;
    put(rt, frame.at(0x10u), G[16]);
    put(rt, frame.at(0x20u), G[31]);
    put(rt, frame.at(0x1Cu), G[19]);
    put(rt, frame.at(0x18u), G[18]);
    put(rt, frame.at(0x14u), G[17]);
    if (G[6] == 2u) pair_setup(rt, ctx, frame, G[7], 0x089F5620u, 0x08CA82D8u);
    G[19] = word(rt, frame.at(0x1Cu));
    G[18] = word(rt, frame.at(0x18u));
    G[17] = word(rt, frame.at(0x14u));
    G[16] = word(rt, frame.at(0x10u));
}
void func_089C5394(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x50u); G[1] = 0x3C800000u; ctx.fpr[0] = std::bit_cast<float>(G[1]); put_float(rt, frame.at(0x24u), ctx.fpr[21]); ctx.fpr[21] = ctx.fpr[14] - ctx.fpr[12]; ctx.fpr[1] = std::bit_cast<float>(bits_of(ctx.fpr[21]) & 0x7FFFFFFFu); put_float(rt, frame.at(0x20u), ctx.fpr[20]); ctx.fpr[1] = psp_mul(ctx.fpr[1], ctx.fpr[0]); ctx.fpr[20] = ctx.fpr[18] - ctx.fpr[16]; ctx.fpr[2] = std::bit_cast<float>(bits_of(ctx.fpr[20]) & 0x7FFFFFFFu); ctx.fpr[2] = psp_mul(ctx.fpr[2], ctx.fpr[0]); put_float(rt, frame.at(0x44u), ctx.fpr[29]); G[2] = frame.at(0u); ctx.fpr[29] = ctx.fpr[16]; const bool less = ctx.fpr[1] < ctx.fpr[2]; put_float(rt, frame.at(0x40u), ctx.fpr[28]); ctx.fpr[28] = ctx.fpr[12]; put_float(rt, frame.at(0x3Cu), ctx.fpr[27]); ctx.fpr[27] = ctx.fpr[13]; put_float(rt, frame.at(0x38u), ctx.fpr[26]); ctx.fpr[26] = ctx.fpr[15]; put_float(rt, frame.at(0x34u), ctx.fpr[25]); ctx.fpr[25] = ctx.fpr[17]; put_float(rt, frame.at(0x30u), ctx.fpr[24]); ctx.fpr[24] = ctx.fpr[19]; put(rt, frame.at(0x18u), G[31]); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x10u), G[16]); put_float(rt, frame.at(0x2Cu), ctx.fpr[23]); put_float(rt, frame.at(0x28u), ctx.fpr[22]); put_float(rt, frame.at(4u), ctx.fpr[1]); if (!less) G[2] = frame.at(4u); put_float(rt, frame.at(0u), ctx.fpr[2]); ctx.fpr[12] = float_at(rt, G[2]); call_here(rt, ctx, 0x08B661E8u); G[16] = static_cast<std::uint32_t>(trunc_w_s(ctx.fpr[0])); ctx.fpr[0] = static_cast<float>(static_cast<std::int32_t>(G[16])); ctx.fpr[23] = ctx.fpr[20] / ctx.fpr[0]; ctx.fpr[22] = ctx.fpr[21] / ctx.fpr[0]; if (static_cast<std::int32_t>(G[16]) > 0) { ctx.fpr[12] = ctx.fpr[28]; ctx.fpr[16] = ctx.fpr[29]; G[17] = 0u; do { ctx.fpr[20] = ctx.fpr[12] + ctx.fpr[22]; ctx.fpr[21] = ctx.fpr[16] + ctx.fpr[23]; ctx.fpr[13] = ctx.fpr[27]; ctx.fpr[15] = ctx.fpr[26]; ctx.fpr[14] = ctx.fpr[20]; ctx.fpr[17] = ctx.fpr[25]; ctx.fpr[18] = ctx.fpr[21]; ctx.fpr[19] = ctx.fpr[24]; G[17] += 1u; call_here(rt, ctx, 0x08B55218u); ctx.fpr[12] = ctx.fpr[20]; ctx.fpr[16] = ctx.fpr[21]; } while (G[16] != G[17]); } G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); ctx.fpr[29] = float_at(rt, frame.at(0x44u)); ctx.fpr[28] = float_at(rt, frame.at(0x40u)); ctx.fpr[27] = float_at(rt, frame.at(0x3Cu)); ctx.fpr[26] = float_at(rt, frame.at(0x38u)); ctx.fpr[25] = float_at(rt, frame.at(0x34u)); ctx.fpr[24] = float_at(rt, frame.at(0x30u)); ctx.fpr[23] = float_at(rt, frame.at(0x2Cu)); ctx.fpr[22] = float_at(rt, frame.at(0x28u)); ctx.fpr[21] = float_at(rt, frame.at(0x24u)); ctx.fpr[20] = float_at(rt, frame.at(0x20u)); } }
void func_08AF5040(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x50u); G[1] = 0x3C800000u; ctx.fpr[0] = std::bit_cast<float>(G[1]); put_float(rt, frame.at(0x24u), ctx.fpr[21]); ctx.fpr[21] = ctx.fpr[14] - ctx.fpr[12]; ctx.fpr[1] = std::bit_cast<float>(bits_of(ctx.fpr[21]) & 0x7FFFFFFFu); put_float(rt, frame.at(0x20u), ctx.fpr[20]); ctx.fpr[1] = psp_mul(ctx.fpr[1], ctx.fpr[0]); ctx.fpr[20] = ctx.fpr[18] - ctx.fpr[16]; ctx.fpr[2] = std::bit_cast<float>(bits_of(ctx.fpr[20]) & 0x7FFFFFFFu); ctx.fpr[2] = psp_mul(ctx.fpr[2], ctx.fpr[0]); put_float(rt, frame.at(0x44u), ctx.fpr[29]); G[2] = frame.at(0u); ctx.fpr[29] = ctx.fpr[16]; const bool less = ctx.fpr[1] < ctx.fpr[2]; put_float(rt, frame.at(0x40u), ctx.fpr[28]); ctx.fpr[28] = ctx.fpr[12]; put_float(rt, frame.at(0x3Cu), ctx.fpr[27]); ctx.fpr[27] = ctx.fpr[13]; put_float(rt, frame.at(0x38u), ctx.fpr[26]); ctx.fpr[26] = ctx.fpr[15]; put_float(rt, frame.at(0x34u), ctx.fpr[25]); ctx.fpr[25] = ctx.fpr[17]; put_float(rt, frame.at(0x30u), ctx.fpr[24]); ctx.fpr[24] = ctx.fpr[19]; put(rt, frame.at(0x18u), G[31]); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x10u), G[16]); put_float(rt, frame.at(0x2Cu), ctx.fpr[23]); put_float(rt, frame.at(0x28u), ctx.fpr[22]); put_float(rt, frame.at(4u), ctx.fpr[1]); if (!less) G[2] = frame.at(4u); put_float(rt, frame.at(0u), ctx.fpr[2]); ctx.fpr[12] = float_at(rt, G[2]); call_here(rt, ctx, 0x08B661E8u); G[16] = static_cast<std::uint32_t>(trunc_w_s(ctx.fpr[0])); ctx.fpr[0] = static_cast<float>(static_cast<std::int32_t>(G[16])); ctx.fpr[23] = ctx.fpr[20] / ctx.fpr[0]; ctx.fpr[22] = ctx.fpr[21] / ctx.fpr[0]; if (static_cast<std::int32_t>(G[16]) > 0) { ctx.fpr[12] = ctx.fpr[28]; ctx.fpr[16] = ctx.fpr[29]; G[17] = 0u; do { ctx.fpr[20] = ctx.fpr[12] + ctx.fpr[22]; ctx.fpr[21] = ctx.fpr[16] + ctx.fpr[23]; ctx.fpr[13] = ctx.fpr[27]; ctx.fpr[15] = ctx.fpr[26]; ctx.fpr[14] = ctx.fpr[20]; ctx.fpr[17] = ctx.fpr[25]; ctx.fpr[18] = ctx.fpr[21]; ctx.fpr[19] = ctx.fpr[24]; G[17] += 1u; call_here(rt, ctx, 0x08B55218u); ctx.fpr[12] = ctx.fpr[20]; ctx.fpr[16] = ctx.fpr[21]; } while (G[16] != G[17]); } G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); ctx.fpr[29] = float_at(rt, frame.at(0x44u)); ctx.fpr[28] = float_at(rt, frame.at(0x40u)); ctx.fpr[27] = float_at(rt, frame.at(0x3Cu)); ctx.fpr[26] = float_at(rt, frame.at(0x38u)); ctx.fpr[25] = float_at(rt, frame.at(0x34u)); ctx.fpr[24] = float_at(rt, frame.at(0x30u)); ctx.fpr[23] = float_at(rt, frame.at(0x2Cu)); ctx.fpr[22] = float_at(rt, frame.at(0x28u)); ctx.fpr[21] = float_at(rt, frame.at(0x24u)); ctx.fpr[20] = float_at(rt, frame.at(0x20u)); } }
// 08BFB9D8: as 08BFAA94 with the 08BF91xx calls.
void func_08BFB9D8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x18u), G[18]); G[18] = G[6]; put(rt, frame.at(0x14u), G[17]); G[17] = G[5]; put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x24u), G[31]); put(rt, frame.at(0x20u), G[20]); put(rt, frame.at(0x1Cu), G[19]); G[3] = word(rt, G[4] + 4u); G[2] = word(rt, G[4] + 8u); G[16] = G[4]; if (G[3] != G[2]) { if (G[3] != 0u) { G[2] = word(rt, G[3] - 4u); put(rt, G[3], G[2]); G[3] = word(rt, G[4] + 4u); } G[4] = G[3]; G[6] = G[4] - 4u; G[3] = G[3] + 4u; put(rt, G[16] + 4u, G[3]); G[6] = (G[6] - G[17]) & ~3u; G[16] = word(rt, G[18]); G[4] = G[4] - G[6]; call_here(rt, ctx, 0x08B79BACu); put(rt, G[17], G[16]); } else { G[2] = sra(G[3] - word(rt, G[4]), 2u); G[3] = 0x3FFFFFFFu; G[4] = 0x08CA0000u; if (G[2] == G[3]) { G[4] = 0x08CA5140u; call_here(rt, ctx, 0x08B5ADDCu); } G[3] = 1u; if (G[2] == 0u) { G[20] = G[3] << 2; } else { G[3] = G[2] << 1; G[2] = G[3] < G[2] ? 1u : 0u; G[20] = 0xFFFFFFFCu; if (G[2] == 0u) G[20] = G[3] << 2; } G[4] = G[20]; G[5] = 4u; call_here(rt, ctx, 0x08A5BC20u); G[4] = word(rt, G[16]); G[6] = G[2]; G[5] = G[17]; G[7] = frame.at(2u); G[19] = G[2]; call_here(rt, ctx, 0x08BF91E8u); G[6] = G[2]; if (G[2] != 0u) { G[2] = word(rt, G[18]); put(rt, G[6], G[2]); } G[5] = word(rt, G[16] + 4u); G[4] = G[17]; G[6] = G[6] + 4u; G[7] = frame.at(1u); call_here(rt, ctx, 0x08BF91E8u); G[4] = word(rt, G[16]); G[5] = word(rt, G[16] + 4u); G[6] = frame.at(0u); G[17] = G[2]; call_here(rt, ctx, 0x08BF91D8u); G[4] = word(rt, G[16]); G[2] = sra(word(rt, G[16] + 8u) - G[4], 2u); if (G[4] != 0u) { G[5] = G[2] << 2; G[6] = 4u; call_here(rt, ctx, 0x08A5BC54u); } G[2] = G[19] + G[20]; put(rt, G[16] + 8u, G[2]); put(rt, G[16] + 4u, G[17]); put(rt, G[16], G[19]); } G[20] = word(rt, frame.at(0x20u)); G[19] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); } }
// 08C2ABE4: as 08BFAA94 with the 08C2AAxx calls.
void func_08C2ABE4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    put(rt, frame.at(0x18u), G[18]);
    put(rt, frame.at(0x14u), G[17]);
    put(rt, frame.at(0x10u), G[16]);
    put(rt, frame.at(0x24u), G[31]);
    put(rt, frame.at(0x20u), G[20]);
    put(rt, frame.at(0x1Cu), G[19]);
    grow_range(rt, ctx, frame, G[4], G[5], G[6], 0x08CB1CA0u, 0x08C2AA90u, 0x08C2AA80u);
    G[20] = word(rt, frame.at(0x20u));
    G[19] = word(rt, frame.at(0x1Cu));
    G[18] = word(rt, frame.at(0x18u));
    G[17] = word(rt, frame.at(0x14u));
    G[16] = word(rt, frame.at(0x10u));
}
// 08C2B0D4: as 08BFAA94 with the 08C2AAxx calls.
void func_08C2B0D4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x18u), G[18]); G[18] = G[6]; put(rt, frame.at(0x14u), G[17]); G[17] = G[5]; put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x24u), G[31]); put(rt, frame.at(0x20u), G[20]); put(rt, frame.at(0x1Cu), G[19]); G[3] = word(rt, G[4] + 4u); G[2] = word(rt, G[4] + 8u); G[16] = G[4]; if (G[3] != G[2]) { if (G[3] != 0u) { G[2] = word(rt, G[3] - 4u); put(rt, G[3], G[2]); G[3] = word(rt, G[4] + 4u); } G[4] = G[3]; G[6] = G[4] - 4u; G[3] = G[3] + 4u; put(rt, G[16] + 4u, G[3]); G[6] = (G[6] - G[17]) & ~3u; G[16] = word(rt, G[18]); G[4] = G[4] - G[6]; call_here(rt, ctx, 0x08B79BACu); put(rt, G[17], G[16]); } else { G[2] = sra(G[3] - word(rt, G[4]), 2u); G[3] = 0x3FFFFFFFu; G[4] = 0x08CA0000u; if (G[2] == G[3]) { G[4] = 0x08CB1CA0u; call_here(rt, ctx, 0x08B5ADDCu); } G[3] = 1u; if (G[2] == 0u) { G[20] = G[3] << 2; } else { G[3] = G[2] << 1; G[2] = G[3] < G[2] ? 1u : 0u; G[20] = 0xFFFFFFFCu; if (G[2] == 0u) G[20] = G[3] << 2; } G[4] = G[20]; G[5] = 4u; call_here(rt, ctx, 0x08A5BC20u); G[4] = word(rt, G[16]); G[6] = G[2]; G[5] = G[17]; G[7] = frame.at(2u); G[19] = G[2]; call_here(rt, ctx, 0x08C2AAD0u); G[6] = G[2]; if (G[2] != 0u) { G[2] = word(rt, G[18]); put(rt, G[6], G[2]); } G[5] = word(rt, G[16] + 4u); G[4] = G[17]; G[6] = G[6] + 4u; G[7] = frame.at(1u); call_here(rt, ctx, 0x08C2AAD0u); G[4] = word(rt, G[16]); G[5] = word(rt, G[16] + 4u); G[6] = frame.at(0u); G[17] = G[2]; call_here(rt, ctx, 0x08C2AAC0u); G[4] = word(rt, G[16]); G[2] = sra(word(rt, G[16] + 8u) - G[4], 2u); if (G[4] != 0u) { G[5] = G[2] << 2; G[6] = 4u; call_here(rt, ctx, 0x08A5BC54u); } G[2] = G[19] + G[20]; put(rt, G[16] + 8u, G[2]); put(rt, G[16] + 4u, G[17]); put(rt, G[16], G[19]); } G[20] = word(rt, frame.at(0x20u)); G[19] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); } }
// 08C2C09C: as 08BFAA94 with the 08C2BF xx calls.
void func_08C2C09C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x18u), G[18]); G[18] = G[6]; put(rt, frame.at(0x14u), G[17]); G[17] = G[5]; put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x24u), G[31]); put(rt, frame.at(0x20u), G[20]); put(rt, frame.at(0x1Cu), G[19]); G[3] = word(rt, G[4] + 4u); G[2] = word(rt, G[4] + 8u); G[16] = G[4]; if (G[3] != G[2]) { if (G[3] != 0u) { G[2] = word(rt, G[3] - 4u); put(rt, G[3], G[2]); G[3] = word(rt, G[4] + 4u); } G[4] = G[3]; G[6] = G[4] - 4u; G[3] = G[3] + 4u; put(rt, G[16] + 4u, G[3]); G[6] = (G[6] - G[17]) & ~3u; G[16] = word(rt, G[18]); G[4] = G[4] - G[6]; call_here(rt, ctx, 0x08B79BACu); put(rt, G[17], G[16]); } else { G[2] = sra(G[3] - word(rt, G[4]), 2u); G[3] = 0x3FFFFFFFu; G[4] = 0x08CA0000u; if (G[2] == G[3]) { G[4] = 0x08CB1E6Cu; call_here(rt, ctx, 0x08B5ADDCu); } G[3] = 1u; if (G[2] == 0u) { G[20] = G[3] << 2; } else { G[3] = G[2] << 1; G[2] = G[3] < G[2] ? 1u : 0u; G[20] = 0xFFFFFFFCu; if (G[2] == 0u) G[20] = G[3] << 2; } G[4] = G[20]; G[5] = 4u; call_here(rt, ctx, 0x08A5BC20u); G[4] = word(rt, G[16]); G[6] = G[2]; G[5] = G[17]; G[7] = frame.at(2u); G[19] = G[2]; call_here(rt, ctx, 0x08C2BF70u); G[6] = G[2]; if (G[2] != 0u) { G[2] = word(rt, G[18]); put(rt, G[6], G[2]); } G[5] = word(rt, G[16] + 4u); G[4] = G[17]; G[6] = G[6] + 4u; G[7] = frame.at(1u); call_here(rt, ctx, 0x08C2BF70u); G[4] = word(rt, G[16]); G[5] = word(rt, G[16] + 4u); G[6] = frame.at(0u); G[17] = G[2]; call_here(rt, ctx, 0x08C2BF60u); G[4] = word(rt, G[16]); G[2] = sra(word(rt, G[16] + 8u) - G[4], 2u); if (G[4] != 0u) { G[5] = G[2] << 2; G[6] = 4u; call_here(rt, ctx, 0x08A5BC54u); } G[2] = G[19] + G[20]; put(rt, G[16] + 8u, G[2]); put(rt, G[16] + 4u, G[17]); put(rt, G[16], G[19]); } G[20] = word(rt, frame.at(0x20u)); G[19] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); } }
// 08A0BC44: as 089F5660, first call 0x08A0BC04.
void func_08A0BC44(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    G[2] = 2u;
    put(rt, frame.at(0x10u), G[16]);
    put(rt, frame.at(0x20u), G[31]);
    put(rt, frame.at(0x1Cu), G[19]);
    put(rt, frame.at(0x18u), G[18]);
    put(rt, frame.at(0x14u), G[17]);
    if (G[6] == 2u) pair_setup(rt, ctx, frame, G[7], 0x08A0BC04u, 0x08CA92DCu);
    G[19] = word(rt, frame.at(0x1Cu));
    G[18] = word(rt, frame.at(0x18u));
    G[17] = word(rt, frame.at(0x14u));
    G[16] = word(rt, frame.at(0x10u));
}
// 08A11A98: as 089F5660, first call 0x08A11A58.
void func_08A11A98(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    G[2] = 2u;
    put(rt, frame.at(0x10u), G[16]);
    put(rt, frame.at(0x20u), G[31]);
    put(rt, frame.at(0x1Cu), G[19]);
    put(rt, frame.at(0x18u), G[18]);
    put(rt, frame.at(0x14u), G[17]);
    if (G[6] == 2u) pair_setup(rt, ctx, frame, G[7], 0x08A11A58u, 0x08CA98D8u);
    G[19] = word(rt, frame.at(0x1Cu));
    G[18] = word(rt, frame.at(0x18u));
    G[17] = word(rt, frame.at(0x14u));
    G[16] = word(rt, frame.at(0x10u));
}
// 08C577F0: as 08C576B4, slot +0x2C.
void func_08C577F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x40u); put(rt, frame.at(0x30u), G[16]); G[16] = G[4]; G[6] = 0u; put(rt, frame.at(0x34u), G[17]); G[4] = frame.at(0u); G[17] = G[5]; put(rt, frame.at(0x38u), G[31]); G[5] = G[16]; call_here(rt, ctx, 0x08C55FDCu); G[2] = load8(frame.at(0u)); const bool ok = G[2] != 0u; G[2] = G[16]; if (ok) { G[3] = word(rt, G[16]); put(rt, frame.at(4u), 0u); G[2] = word(rt, G[3] - 0xCu); G[7] = G[16] + G[2]; G[4] = word(rt, G[7] + 0x84u); G[3] = 0xFFFFFFFFu; if (G[4] == 0u) { call_here(rt, ctx, 0x08B5A9FCu); } else { G[2] = word(rt, G[7] + 0x78u); G[10] = word(rt, G[4]); put(rt, frame.at(0x18u), G[2]); G[9] = G[17]; G[5] = frame.at(0x18u); put(rt, frame.at(0x14u), G[3]); G[6] = frame.at(0x10u); put(rt, frame.at(0x1Cu), G[3]); put(rt, frame.at(0x10u), 0u); G[2] = word(rt, G[10] + 0x2Cu); G[8] = frame.at(4u); call_here(rt, ctx, G[2]); put(rt, frame.at(8u), G[2]); put(rt, frame.at(0xCu), G[3]); put(rt, frame.at(0x20u), G[2]); put(rt, frame.at(0x24u), G[3]); G[3] = word(rt, frame.at(4u)); G[2] = G[16]; if (G[3] != 0u) { G[2] = word(rt, G[16]); G[4] = word(rt, G[2] - 0xCu); G[4] = G[16] + G[4]; G[5] = word(rt, G[4] + 0x14u) | G[3]; call_here(rt, ctx, 0x08C54CFCu); G[2] = G[16]; } } } G[17] = word(rt, frame.at(0x34u)); G[16] = word(rt, frame.at(0x30u)); } }
// 08C5792C: as 08C576B4, slot +0x28.
void func_08C5792C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x40u); put(rt, frame.at(0x30u), G[16]); G[16] = G[4]; G[6] = 0u; put(rt, frame.at(0x34u), G[17]); G[4] = frame.at(0u); G[17] = G[5]; put(rt, frame.at(0x38u), G[31]); G[5] = G[16]; call_here(rt, ctx, 0x08C55FDCu); G[2] = load8(frame.at(0u)); const bool ok = G[2] != 0u; G[2] = G[16]; if (ok) { G[3] = word(rt, G[16]); put(rt, frame.at(4u), 0u); G[2] = word(rt, G[3] - 0xCu); G[7] = G[16] + G[2]; G[4] = word(rt, G[7] + 0x84u); G[3] = 0xFFFFFFFFu; if (G[4] == 0u) { call_here(rt, ctx, 0x08B5A9FCu); } else { G[2] = word(rt, G[7] + 0x78u); G[10] = word(rt, G[4]); put(rt, frame.at(0x18u), G[2]); G[9] = G[17]; G[5] = frame.at(0x18u); put(rt, frame.at(0x14u), G[3]); G[6] = frame.at(0x10u); put(rt, frame.at(0x1Cu), G[3]); put(rt, frame.at(0x10u), 0u); G[2] = word(rt, G[10] + 0x28u); G[8] = frame.at(4u); call_here(rt, ctx, G[2]); put(rt, frame.at(8u), G[2]); put(rt, frame.at(0xCu), G[3]); put(rt, frame.at(0x20u), G[2]); put(rt, frame.at(0x24u), G[3]); G[3] = word(rt, frame.at(4u)); G[2] = G[16]; if (G[3] != 0u) { G[2] = word(rt, G[16]); G[4] = word(rt, G[2] - 0xCu); G[4] = G[16] + G[4]; G[5] = word(rt, G[4] + 0x14u) | G[3]; call_here(rt, ctx, 0x08C54CFCu); G[2] = G[16]; } } } G[17] = word(rt, frame.at(0x34u)); G[16] = word(rt, frame.at(0x30u)); } }
// 08C57A68: as 08C576B4, slot +0x24.
void func_08C57A68(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x40u); put(rt, frame.at(0x30u), G[16]); G[16] = G[4]; G[6] = 0u; put(rt, frame.at(0x34u), G[17]); G[4] = frame.at(0u); G[17] = G[5]; put(rt, frame.at(0x38u), G[31]); G[5] = G[16]; call_here(rt, ctx, 0x08C55FDCu); G[2] = load8(frame.at(0u)); const bool ok = G[2] != 0u; G[2] = G[16]; if (ok) { G[3] = word(rt, G[16]); put(rt, frame.at(4u), 0u); G[2] = word(rt, G[3] - 0xCu); G[7] = G[16] + G[2]; G[4] = word(rt, G[7] + 0x84u); G[3] = 0xFFFFFFFFu; if (G[4] == 0u) { call_here(rt, ctx, 0x08B5A9FCu); } else { G[2] = word(rt, G[7] + 0x78u); G[10] = word(rt, G[4]); put(rt, frame.at(0x18u), G[2]); G[9] = G[17]; G[5] = frame.at(0x18u); put(rt, frame.at(0x14u), G[3]); G[6] = frame.at(0x10u); put(rt, frame.at(0x1Cu), G[3]); put(rt, frame.at(0x10u), 0u); G[2] = word(rt, G[10] + 0x24u); G[8] = frame.at(4u); call_here(rt, ctx, G[2]); put(rt, frame.at(8u), G[2]); put(rt, frame.at(0xCu), G[3]); put(rt, frame.at(0x20u), G[2]); put(rt, frame.at(0x24u), G[3]); G[3] = word(rt, frame.at(4u)); G[2] = G[16]; if (G[3] != 0u) { G[2] = word(rt, G[16]); G[4] = word(rt, G[2] - 0xCu); G[4] = G[16] + G[4]; G[5] = word(rt, G[4] + 0x14u) | G[3]; call_here(rt, ctx, 0x08C54CFCu); G[2] = G[16]; } } } G[17] = word(rt, frame.at(0x34u)); G[16] = word(rt, frame.at(0x30u)); } }
// 08C57BA4: as 08C576B4, slot +0x20.
void func_08C57BA4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x40u); put(rt, frame.at(0x30u), G[16]); G[16] = G[4]; G[6] = 0u; put(rt, frame.at(0x34u), G[17]); G[4] = frame.at(0u); G[17] = G[5]; put(rt, frame.at(0x38u), G[31]); G[5] = G[16]; call_here(rt, ctx, 0x08C55FDCu); G[2] = load8(frame.at(0u)); const bool ok = G[2] != 0u; G[2] = G[16]; if (ok) { G[3] = word(rt, G[16]); put(rt, frame.at(4u), 0u); G[2] = word(rt, G[3] - 0xCu); G[7] = G[16] + G[2]; G[4] = word(rt, G[7] + 0x84u); G[3] = 0xFFFFFFFFu; if (G[4] == 0u) { call_here(rt, ctx, 0x08B5A9FCu); } else { G[2] = word(rt, G[7] + 0x78u); G[10] = word(rt, G[4]); put(rt, frame.at(0x18u), G[2]); G[9] = G[17]; G[5] = frame.at(0x18u); put(rt, frame.at(0x14u), G[3]); G[6] = frame.at(0x10u); put(rt, frame.at(0x1Cu), G[3]); put(rt, frame.at(0x10u), 0u); G[2] = word(rt, G[10] + 0x20u); G[8] = frame.at(4u); call_here(rt, ctx, G[2]); put(rt, frame.at(8u), G[2]); put(rt, frame.at(0xCu), G[3]); put(rt, frame.at(0x20u), G[2]); put(rt, frame.at(0x24u), G[3]); G[3] = word(rt, frame.at(4u)); G[2] = G[16]; if (G[3] != 0u) { G[2] = word(rt, G[16]); G[4] = word(rt, G[2] - 0xCu); G[4] = G[16] + G[4]; G[5] = word(rt, G[4] + 0x14u) | G[3]; call_here(rt, ctx, 0x08C54CFCu); G[2] = G[16]; } } } G[17] = word(rt, frame.at(0x34u)); G[16] = word(rt, frame.at(0x30u)); } }
// 08C57CE0: as 08C576B4, slot +0x1C.
void func_08C57CE0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x40u); put(rt, frame.at(0x30u), G[16]); G[16] = G[4]; G[6] = 0u; put(rt, frame.at(0x34u), G[17]); G[4] = frame.at(0u); G[17] = G[5]; put(rt, frame.at(0x38u), G[31]); G[5] = G[16]; call_here(rt, ctx, 0x08C55FDCu); G[2] = load8(frame.at(0u)); const bool ok = G[2] != 0u; G[2] = G[16]; if (ok) { G[3] = word(rt, G[16]); put(rt, frame.at(4u), 0u); G[2] = word(rt, G[3] - 0xCu); G[7] = G[16] + G[2]; G[4] = word(rt, G[7] + 0x84u); G[3] = 0xFFFFFFFFu; if (G[4] == 0u) { call_here(rt, ctx, 0x08B5A9FCu); } else { G[2] = word(rt, G[7] + 0x78u); G[10] = word(rt, G[4]); put(rt, frame.at(0x18u), G[2]); G[9] = G[17]; G[5] = frame.at(0x18u); put(rt, frame.at(0x14u), G[3]); G[6] = frame.at(0x10u); put(rt, frame.at(0x1Cu), G[3]); put(rt, frame.at(0x10u), 0u); G[2] = word(rt, G[10] + 0x1Cu); G[8] = frame.at(4u); call_here(rt, ctx, G[2]); put(rt, frame.at(8u), G[2]); put(rt, frame.at(0xCu), G[3]); put(rt, frame.at(0x20u), G[2]); put(rt, frame.at(0x24u), G[3]); G[3] = word(rt, frame.at(4u)); G[2] = G[16]; if (G[3] != 0u) { G[2] = word(rt, G[16]); G[4] = word(rt, G[2] - 0xCu); G[4] = G[16] + G[4]; G[5] = word(rt, G[4] + 0x14u) | G[3]; call_here(rt, ctx, 0x08C54CFCu); G[2] = G[16]; } } } G[17] = word(rt, frame.at(0x34u)); G[16] = word(rt, frame.at(0x30u)); } }
// 08C57E1C: as 08C576B4, slot +0x18.
void func_08C57E1C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x40u); put(rt, frame.at(0x30u), G[16]); G[16] = G[4]; G[6] = 0u; put(rt, frame.at(0x34u), G[17]); G[4] = frame.at(0u); G[17] = G[5]; put(rt, frame.at(0x38u), G[31]); G[5] = G[16]; call_here(rt, ctx, 0x08C55FDCu); G[2] = load8(frame.at(0u)); const bool ok = G[2] != 0u; G[2] = G[16]; if (ok) { G[3] = word(rt, G[16]); put(rt, frame.at(4u), 0u); G[2] = word(rt, G[3] - 0xCu); G[7] = G[16] + G[2]; G[4] = word(rt, G[7] + 0x84u); G[3] = 0xFFFFFFFFu; if (G[4] == 0u) { call_here(rt, ctx, 0x08B5A9FCu); } else { G[2] = word(rt, G[7] + 0x78u); G[10] = word(rt, G[4]); put(rt, frame.at(0x18u), G[2]); G[9] = G[17]; G[5] = frame.at(0x18u); put(rt, frame.at(0x14u), G[3]); G[6] = frame.at(0x10u); put(rt, frame.at(0x1Cu), G[3]); put(rt, frame.at(0x10u), 0u); G[2] = word(rt, G[10] + 0x18u); G[8] = frame.at(4u); call_here(rt, ctx, G[2]); put(rt, frame.at(8u), G[2]); put(rt, frame.at(0xCu), G[3]); put(rt, frame.at(0x20u), G[2]); put(rt, frame.at(0x24u), G[3]); G[3] = word(rt, frame.at(4u)); G[2] = G[16]; if (G[3] != 0u) { G[2] = word(rt, G[16]); G[4] = word(rt, G[2] - 0xCu); G[4] = G[16] + G[4]; G[5] = word(rt, G[4] + 0x14u) | G[3]; call_here(rt, ctx, 0x08C54CFCu); G[2] = G[16]; } } } G[17] = word(rt, frame.at(0x34u)); G[16] = word(rt, frame.at(0x30u)); } }
// 08C57F58: as 08C576B4, slot +0x0C.
void func_08C57F58(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x40u); put(rt, frame.at(0x30u), G[16]); G[16] = G[4]; G[6] = 0u; put(rt, frame.at(0x34u), G[17]); G[4] = frame.at(0u); G[17] = G[5]; put(rt, frame.at(0x38u), G[31]); G[5] = G[16]; call_here(rt, ctx, 0x08C55FDCu); G[2] = load8(frame.at(0u)); const bool ok = G[2] != 0u; G[2] = G[16]; if (ok) { G[3] = word(rt, G[16]); put(rt, frame.at(4u), 0u); G[2] = word(rt, G[3] - 0xCu); G[7] = G[16] + G[2]; G[4] = word(rt, G[7] + 0x84u); G[3] = 0xFFFFFFFFu; if (G[4] == 0u) { call_here(rt, ctx, 0x08B5A9FCu); } else { G[2] = word(rt, G[7] + 0x78u); G[10] = word(rt, G[4]); put(rt, frame.at(0x18u), G[2]); G[9] = G[17]; G[5] = frame.at(0x18u); put(rt, frame.at(0x14u), G[3]); G[6] = frame.at(0x10u); put(rt, frame.at(0x1Cu), G[3]); put(rt, frame.at(0x10u), 0u); G[2] = word(rt, G[10] + 0xCu); G[8] = frame.at(4u); call_here(rt, ctx, G[2]); put(rt, frame.at(8u), G[2]); put(rt, frame.at(0xCu), G[3]); put(rt, frame.at(0x20u), G[2]); put(rt, frame.at(0x24u), G[3]); G[3] = word(rt, frame.at(4u)); G[2] = G[16]; if (G[3] != 0u) { G[2] = word(rt, G[16]); G[4] = word(rt, G[2] - 0xCu); G[4] = G[16] + G[4]; G[5] = word(rt, G[4] + 0x14u) | G[3]; call_here(rt, ctx, 0x08C54CFCu); G[2] = G[16]; } } } G[17] = word(rt, frame.at(0x34u)); G[16] = word(rt, frame.at(0x30u)); } }
// 08C58094: as 08C576B4, slot +0x14.
void func_08C58094(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x40u); put(rt, frame.at(0x30u), G[16]); G[16] = G[4]; G[6] = 0u; put(rt, frame.at(0x34u), G[17]); G[4] = frame.at(0u); G[17] = G[5]; put(rt, frame.at(0x38u), G[31]); G[5] = G[16]; call_here(rt, ctx, 0x08C55FDCu); G[2] = load8(frame.at(0u)); const bool ok = G[2] != 0u; G[2] = G[16]; if (ok) { G[3] = word(rt, G[16]); put(rt, frame.at(4u), 0u); G[2] = word(rt, G[3] - 0xCu); G[7] = G[16] + G[2]; G[4] = word(rt, G[7] + 0x84u); G[3] = 0xFFFFFFFFu; if (G[4] == 0u) { call_here(rt, ctx, 0x08B5A9FCu); } else { G[2] = word(rt, G[7] + 0x78u); G[10] = word(rt, G[4]); put(rt, frame.at(0x18u), G[2]); G[9] = G[17]; G[5] = frame.at(0x18u); put(rt, frame.at(0x14u), G[3]); G[6] = frame.at(0x10u); put(rt, frame.at(0x1Cu), G[3]); put(rt, frame.at(0x10u), 0u); G[2] = word(rt, G[10] + 0x14u); G[8] = frame.at(4u); call_here(rt, ctx, G[2]); put(rt, frame.at(8u), G[2]); put(rt, frame.at(0xCu), G[3]); put(rt, frame.at(0x20u), G[2]); put(rt, frame.at(0x24u), G[3]); G[3] = word(rt, frame.at(4u)); G[2] = G[16]; if (G[3] != 0u) { G[2] = word(rt, G[16]); G[4] = word(rt, G[2] - 0xCu); G[4] = G[16] + G[4]; G[5] = word(rt, G[4] + 0x14u) | G[3]; call_here(rt, ctx, 0x08C54CFCu); G[2] = G[16]; } } } G[17] = word(rt, frame.at(0x34u)); G[16] = word(rt, frame.at(0x30u)); } }
void func_08C58314(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x40u); put(rt, frame.at(0x30u), G[16]); G[16] = G[4]; G[6] = 0u; put(rt, frame.at(0x34u), G[17]); G[4] = frame.at(0u); G[17] = G[5]; put(rt, frame.at(0x38u), G[31]); G[5] = G[16]; call_here(rt, ctx, 0x08C55FDCu); G[2] = load8(frame.at(0u)); const bool ok = G[2] != 0u; G[2] = G[16]; if (ok) { G[3] = word(rt, G[16]); put(rt, frame.at(4u), 0u); G[2] = word(rt, G[3] - 0xCu); G[7] = G[16] + G[2]; G[4] = word(rt, G[7] + 0x84u); G[3] = 0xFFFFFFFFu; if (G[4] == 0u) { call_here(rt, ctx, 0x08B5A9FCu); } else { G[2] = word(rt, G[7] + 0x78u); G[10] = word(rt, G[4]); put(rt, frame.at(0x18u), G[2]); G[9] = G[17]; G[5] = frame.at(0x18u); put(rt, frame.at(0x14u), G[3]); G[6] = frame.at(0x10u); put(rt, frame.at(0x1Cu), G[3]); put(rt, frame.at(0x10u), 0u); G[2] = word(rt, G[10] + 0x10u); G[8] = frame.at(4u); call_here(rt, ctx, G[2]); put(rt, frame.at(8u), G[2]); put(rt, frame.at(0xCu), G[3]); put(rt, frame.at(0x20u), G[2]); put(rt, frame.at(0x24u), G[3]); G[3] = word(rt, frame.at(4u)); G[2] = G[16]; if (G[3] != 0u) { G[2] = word(rt, G[16]); G[4] = word(rt, G[2] - 0xCu); G[4] = G[16] + G[4]; G[5] = word(rt, G[4] + 0x14u) | G[3]; call_here(rt, ctx, 0x08C54CFCu); G[2] = G[16]; } } } G[17] = word(rt, frame.at(0x34u)); G[16] = word(rt, frame.at(0x30u)); } }
void func_08C585C4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x40u); put(rt, frame.at(0x30u), G[16]); G[16] = G[4]; G[6] = 0u; put(rt, frame.at(0x34u), G[17]); G[4] = frame.at(0u); G[17] = G[5]; put(rt, frame.at(0x38u), G[31]); G[5] = G[16]; call_here(rt, ctx, 0x08C55FDCu); G[2] = load8(frame.at(0u)); const bool ok = G[2] != 0u; G[2] = G[16]; if (ok) { G[3] = word(rt, G[16]); put(rt, frame.at(4u), 0u); G[2] = word(rt, G[3] - 0xCu); G[7] = G[16] + G[2]; G[4] = word(rt, G[7] + 0x84u); G[3] = 0xFFFFFFFFu; if (G[4] == 0u) { call_here(rt, ctx, 0x08B5A9FCu); } else { G[2] = word(rt, G[7] + 0x78u); G[10] = word(rt, G[4]); put(rt, frame.at(0x18u), G[2]); G[9] = G[17]; G[5] = frame.at(0x18u); put(rt, frame.at(0x14u), G[3]); G[6] = frame.at(0x10u); put(rt, frame.at(0x1Cu), G[3]); put(rt, frame.at(0x10u), 0u); G[2] = word(rt, G[10] + 0x8u); G[8] = frame.at(4u); call_here(rt, ctx, G[2]); put(rt, frame.at(8u), G[2]); put(rt, frame.at(0xCu), G[3]); put(rt, frame.at(0x20u), G[2]); put(rt, frame.at(0x24u), G[3]); G[3] = word(rt, frame.at(4u)); G[2] = G[16]; if (G[3] != 0u) { G[2] = word(rt, G[16]); G[4] = word(rt, G[2] - 0xCu); G[4] = G[16] + G[4]; G[5] = word(rt, G[4] + 0x14u) | G[3]; call_here(rt, ctx, 0x08C54CFCu); G[2] = G[16]; } } } G[17] = word(rt, frame.at(0x34u)); G[16] = word(rt, frame.at(0x30u)); } }

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_232
} // namespace gt::game

#define HOT232(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_232::name, gt::ReturnKind::kind)
HOT232(0x0890E7DCu, func_0890E7DC, Word);
HOT232(0x08BFAA94u, func_08BFAA94, Word);
// HOT232(0x08C576B4u, func_08C576B4, Word);  // mismatched: the null-buffer path throws (func_08B5A9FC) and the original catch handler is not modelled
HOT232(0x089F5660u, func_089F5660, Word);
HOT232(0x089C5394u, func_089C5394, Word);
HOT232(0x08AF5040u, func_08AF5040, Word);
// HOT232(0x08BFB9D8u, func_08BFB9D8, Word);  // no comparable synthetic case yet
HOT232(0x08C2ABE4u, func_08C2ABE4, Word);
// HOT232(0x08C2B0D4u, func_08C2B0D4, Word);  // no comparable synthetic case yet
HOT232(0x08C2C09Cu, func_08C2C09C, Word);
HOT232(0x08A0BC44u, func_08A0BC44, Word);
HOT232(0x08A11A98u, func_08A11A98, Word);
// HOT232(0x08C577F0u, func_08C577F0, Word);  // mismatched: the null-buffer path throws (func_08B5A9FC) and the original catch handler is not modelled
// HOT232(0x08C5792Cu, func_08C5792C, Word);  // mismatched: the null-buffer path throws (func_08B5A9FC) and the original catch handler is not modelled
// HOT232(0x08C57A68u, func_08C57A68, Word);  // mismatched: the null-buffer path throws (func_08B5A9FC) and the original catch handler is not modelled
// HOT232(0x08C57BA4u, func_08C57BA4, Word);  // mismatched: the null-buffer path throws (func_08B5A9FC) and the original catch handler is not modelled
// HOT232(0x08C57CE0u, func_08C57CE0, Word);  // mismatched: the null-buffer path throws (func_08B5A9FC) and the original catch handler is not modelled
// HOT232(0x08C57E1Cu, func_08C57E1C, Word);  // mismatched: the null-buffer path throws (func_08B5A9FC) and the original catch handler is not modelled
// HOT232(0x08C57F58u, func_08C57F58, Word);  // mismatched: the null-buffer path throws (func_08B5A9FC) and the original catch handler is not modelled
// HOT232(0x08C58094u, func_08C58094, Word);  // mismatched: the null-buffer path throws (func_08B5A9FC) and the original catch handler is not modelled
// HOT232(0x08C58314u, func_08C58314, Word);  // mismatched: the null-buffer path throws (func_08B5A9FC) and the original catch handler is not modelled
// HOT232(0x08C585C4u, func_08C585C4, Word);  // mismatched: the null-buffer path throws (func_08B5A9FC) and the original catch handler is not modelled
