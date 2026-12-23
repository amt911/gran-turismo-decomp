// Hot batch 281: seventy-two-instruction functions no route reaches, written by hand from `tools.disasm` and verified
// by synthetic cases (a guarded read through a cache, a vector insert, a bounding box of four rotated corners).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>
#include <utility>

namespace gt::game {
namespace hot_batch_281 {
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

// 0x089A2074 (a0 = a holder, a1 = an index): when the index is below the count that the vtable's slot 0x1C8 returns (a0 = holder),
// the list entry at the holder's +0xA8 list + index * 0x28 goes to 0x08BF5450 (a0 = list, a1 = entry + 0x28, a2 = entry).
// Otherwise a new entry is built on the frame by 0x089D76A8; it is copied to the list's current slot (or 0x08BF5120 is called
// when the list is full, and the slot is left as it is) and 0x089D6684 takes the frame.
void func_089A2074(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x40u);
    SavedRegisters saved(rt, ctx, frame, {{17u, 0x34u}, {16u, 0x30u}, {31u, 0x38u}});
    const u32 self = ctx.gpr[4];
    const u32 index = ctx.gpr[5];
    ctx.gpr[17] = self;
    ctx.gpr[16] = index;
    bool in_range = false;
    if (static_cast<s32>(index) >= 0) {
        call_here(rt, ctx, word(rt, word(rt, self) + 0x1C8u));
        in_range = static_cast<s32>(index) < static_cast<s32>(ctx.gpr[2]);
    }
    if (in_range) {
        const u32 base = word(rt, self + 0xA8u);
        const u32 entry = base + (index << 5u) + (index << 3u);
        ctx.gpr[4] = self + 0xA8u;
        ctx.gpr[5] = entry + 0x28u;
        ctx.gpr[6] = entry;
        call_here(rt, ctx, 0x08BF5450u);
        return;
    }
    const u32 list = self + 0xA8u;
    ctx.gpr[16] = list;
    ctx.gpr[4] = frame.at(0u);
    call_here(rt, ctx, 0x089D76A8u);
    const u32 cursor = word(rt, list + 4u);
    const u32 end = word(rt, list + 8u);
    put(rt, frame.at(0u), 0x08CCE6E0u);
    put(rt, frame.at(0x20u), 0u);
    put(rt, frame.at(0x24u), 0u);
    if (cursor == end) {
        ctx.gpr[4] = list;
        ctx.gpr[5] = cursor;
        ctx.gpr[6] = frame.at(0u);
        call_here(rt, ctx, 0x08BF5120u);
    } else {
        if (cursor != 0u) {
            for (u32 offset = 0u; offset <= 0x24u; offset += 4u) put(rt, cursor + offset, word(rt, frame.at(offset)));
        }
        put(rt, list + 4u, cursor + 0x28u);
    }
    ctx.gpr[4] = frame.at(0u);
    put(rt, frame.at(0u), 0x08CCE6E0u);
    call_here(rt, ctx, 0x089D6684u);
}
// 0x089A91D4 (a0 = a mode, a1 = an id): mode 1 with id 0xFFFF logs seven fixed strings through 0x08B28DCC and tail-calls
// 0x08A92114 with a fixed argument block; mode 0 with id 0xFFFF logs six through 0x08B28DC4 and tail-calls it with the seventh.
// Any other call returns with v0 = 1, or v0 = 0xFFFF for a mode of 0 or 1 whose id is not 0xFFFF.
void func_089A91D4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    put(rt, frame.at(0u), ctx.gpr[31]);
    const u32 mode = ctx.gpr[4];
    const u32 id = ctx.gpr[5];
    ctx.gpr[2] = 1u;
    if (mode == 1u) {
        ctx.gpr[2] = 0xFFFFu;
        ctx.gpr[4] = 0x08CF4ACCu;
        if (id != 0xFFFFu) return;
        static constexpr u32 kFirst[] = {0x08CF4ACCu, 0x08CF4AA4u, 0x08CF4A7Cu, 0x08CF4A54u, 0x08CF4A2Cu, 0x08CF4A04u, 0x08CF49DCu};
        for (const u32 text : kFirst) {
            ctx.gpr[4] = text;
            call_here(rt, ctx, 0x08B28DCCu);
        }
        tail_call(ctx, 0x08A92114u, {0x08CF49C0u, 0x08CA5070u, 0x180u, 0x089A88C4u, 0x089B2E88u, 0x089A88E8u});
    } else if (mode == 0u) {
        ctx.gpr[2] = 0xFFFFu;
        ctx.gpr[4] = 0x08CF49DCu;
        if (id != 0xFFFFu) return;
        static constexpr u32 kSecond[] = {0x08CF49DCu, 0x08CF4A04u, 0x08CF4A2Cu, 0x08CF4A54u, 0x08CF4A7Cu, 0x08CF4AA4u};
        for (const u32 text : kSecond) {
            ctx.gpr[4] = text;
            call_here(rt, ctx, 0x08B28DC4u);
        }
        ctx.gpr[4] = 0x08CF4ACCu;
        tail_call(ctx, 0x08B28DC4u, {});
    }
}
// 0x08A153C4 (a0 = a holder, a1 = min x, a2 = min y, a3 = max x, t0 = max y; v0 = sp + 0x20): rotates the four corners of the box (min x, min y) /
// (max x, max y) and grows the box around them. With the holder's word +0 clear its float +4 is the cosine and the negated float at +8 the sine, else 1.0 and
// 0.0. The corners' midpoints ((min + max) * 0.5) sit on the frame at +0 and +0x10, the ends at +8 / +0xC and +0x14 / +0x18 / +0x1C; the output pointers start
// at +999999 (the minima) and -999999 (the maxima) and each of the four pairs (x at +0 / +0x10, y at +4 / +0x14 alternate) is rotated (x' = cos x - sin y,
// y' = sin x + cos y) and folded into the box.
void func_08A153C4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 holder = ctx.gpr[4], min_x = ctx.gpr[5], min_y = ctx.gpr[6], max_x = ctx.gpr[7], max_y = ctx.gpr[8];
    GuestFrame frame(ctx, 0x20u);
    float cosine = 1.0f;
    float sine = 0.0f;
    if (word(rt, holder) == 0u) {
        cosine = float_at(rt, holder + 0x4u);
        sine = -float_at(rt, holder + 0x8u);
    }
    const float x0 = float_at(rt, min_x);
    const float x1 = float_at(rt, max_x);
    const float y0 = float_at(rt, min_y);
    const float y1 = float_at(rt, max_y);
    const float mid_x = psp_mul(x0 + x1, 0.5f);
    const float mid_y = psp_mul(y0 + y1, 0.5f);
    put_float(rt, min_x, 999999.0f);
    put_float(rt, max_x, -999999.0f);
    put_float(rt, frame.at(0x8u), x1);
    put_float(rt, min_y, 999999.0f);
    put_float(rt, frame.at(0x10u), mid_x);
    put_float(rt, frame.at(0x14u), y1);
    put_float(rt, frame.at(0x18u), x0);
    put_float(rt, frame.at(0x1Cu), mid_y);
    put_float(rt, frame.at(0x0u), mid_x);
    put_float(rt, max_y, -999999.0f);
    put_float(rt, frame.at(0x4u), y0);
    put_float(rt, frame.at(0xCu), mid_y);
    const u32 end = frame.at(0x20u);
    u32 cursor = frame.at(0x0u);
    do {
        const float point_x = float_at(rt, cursor);
        const float point_y = float_at(rt, cursor + 0x4u);
        const float current_min_x = float_at(rt, min_x);
        float rotated_x = psp_mul(cosine, point_x);
        const float sine_y = psp_mul(sine, point_y);
        float rotated_y = psp_mul(sine, point_x);
        const float cosine_y = psp_mul(cosine, point_y);
        rotated_x = rotated_x - sine_y;
        const bool below = rotated_x < current_min_x;
        rotated_y = rotated_y + cosine_y;
        if (below) put_float(rt, min_x, rotated_x);
        if (float_at(rt, max_x) < rotated_x) put_float(rt, max_x, rotated_x);
        if (rotated_y < float_at(rt, min_y)) put_float(rt, min_y, rotated_y);
        if (float_at(rt, max_y) < rotated_y) put_float(rt, max_y, rotated_y);
        cursor += 0x8u;
    } while (cursor != end);
    ctx.gpr[2] = end;
}
#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_281
} // namespace gt::game

#define HOT281(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_281::name, gt::ReturnKind::kind)
HOT281(0x089A2074u, func_089A2074, Word);
HOT281(0x089A91D4u, func_089A91D4, Word);
HOT281(0x08A153C4u, func_08A153C4, Word);
