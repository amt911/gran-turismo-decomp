// Hot batch 319: functions no route reaches (straight-line code, forward branches, simple loops and FPU arithmetic),
// drafted from `tools.disasm` with a register-level emitter (pipeline/bodyx.py), read against the asm and verified
// by synthetic cases.
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>
#include <utility>

namespace gt::game {
namespace hot_batch_319 {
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

// 0x089B7378 (a0 = the object; v0 = the word +0x124 when no child is visited, else 0; f0 = the child count's float sum): the owner is word +0x124. 0x08A0D048(owner, 0, 0, frame + 8, frame + 0xC) gives two integer words (+8, +0xC) and
// 0x0896A35C(object, 0, 0, frame + 0x10, 0) a float (+0x10, the starting offset f21). Each child of the owner (first = the word +0xF4 of the owner, next = 0x08968A38(child) until null) whose flag word +0xE0 does not have bit 0x1000 is placed:
// 0x0896A824(child, 1), 0x089663BC(child, 1), 0x0896A9C4(child, 0, 0, frame + 0x10, 0), 0x08966E24(child, frame + 0x10, 0) (each with +0x10 = f21 set before the call); when the object's flag word +0xE0 has bit 0x800000 and the child's has not,
// the child gets it and is described (0x08B85EB8(text, 0x08C8C974, sp + 1), 0x08968F90(child, text), the text released: unless it is the empty header 0x08D74FD0 its count 0x08B60804(data - 4, -1) drops and 0x08B8542C(header, sp) frees it
// when none is left). From the second child on, f20 grows by the float of the owner's integer word +0x128; then +0x10 = f20, 0x0896A9C4(child, 0, frame + 0x10, 0, 0) and 0x0896A35C(child, 0, 0, 0, frame + 0x10) run, f20 grows by the
// float at +0x10 and the counter by 1. f20 starts as the float of the integer at +8. The result is the float of the integer at +0xC plus f20.
void func_089B7378(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x50u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x3Cu}, {19u, 0x2Cu}, {18u, 0x28u}, {16u, 0x20u}, {22u, 0x38u}, {21u, 0x34u}, {20u, 0x30u}, {17u, 0x24u}, {53u, 0x44u}, {52u, 0x40u}});
    const u32 offset_frame = frame.at(0x10u);
    ctx.gpr[18] = self;
    ctx.gpr[19] = offset_frame;
    call_set(rt, ctx, 0x08A0D048u, {word(rt, self + 0x124u), 0u, 0u, frame.at(0x8u), frame.at(0xCu)});
    call_set(rt, ctx, 0x0896A35Cu, {self, 0u, 0u, offset_frame, 0u});
    const u32 owner = word(rt, self + 0x124u);
    float step = float_at(rt, offset_frame);
    ctx.fpr[0] = float_at(rt, frame.at(0x8u));
    ctx.fpr[21] = step;
    u32 child = word(rt, owner + 0xF4u);
    float total = static_cast<float>(static_cast<s32>(word(rt, frame.at(0x8u))));
    ctx.fpr[20] = total;
    ctx.gpr[16] = child;
    ctx.gpr[2] = owner;
    if (child != 0u) {
        const u32 empty = 0x08D74FD0u;
        const u32 text = frame.at(0x4u);
        u32 counter = 0u;
        ctx.gpr[22] = empty;
        ctx.gpr[20] = 0u;
        ctx.gpr[21] = text;
        for (;;) {
            if ((word(rt, child + 0xE0u) & 0x1000u) == 0u) {
                call_set(rt, ctx, 0x0896A824u, {child, 1u});
                call_set(rt, ctx, 0x089663BCu, {child, 1u});
                put_float(rt, offset_frame, step);
                call_set(rt, ctx, 0x0896A9C4u, {child, 0u, 0u, offset_frame, 0u});
                put_float(rt, offset_frame, step);
                call_set(rt, ctx, 0x08966E24u, {child, offset_frame, 0u});
                if ((word(rt, self + 0xE0u) & 0x800000u) != 0u) {
                    const u32 flags = word(rt, child + 0xE0u);
                    if ((flags & 0x800000u) == 0u) {
                        put(rt, child + 0xE0u, flags | 0x800000u);
                        call_set(rt, ctx, 0x08B85EB8u, {text, 0x08C8C974u, frame.at(0x1u)});
                        call_set(rt, ctx, 0x08968F90u, {child, text});
                        const u32 data = word(rt, text);
                        const u32 header = data - 0xCu;
                        ctx.gpr[17] = header;
                        if (header != empty) {
                            const u32 count = call_set(rt, ctx, 0x08B60804u, {data - 0x4u, 0xFFFFFFFFu});
                            if (static_cast<s32>(count) <= 0) call_set(rt, ctx, 0x08B8542Cu, {header, frame.at(0u)});
                        }
                    }
                }
                if (static_cast<s32>(counter) > 0) {
                    const u32 grown = word(rt, word(rt, self + 0x124u) + 0x128u);
                    ctx.fpr[0] = std::bit_cast<float>(grown);
                    ctx.fpr[1] = static_cast<float>(static_cast<s32>(grown));
                    total = total + ctx.fpr[1];
                    ctx.fpr[20] = total;
                }
                put_float(rt, offset_frame, total);
                call_set(rt, ctx, 0x0896A9C4u, {child, 0u, offset_frame, 0u, 0u});
                call_set(rt, ctx, 0x0896A35Cu, {child, 0u, 0u, 0u, offset_frame});
                ctx.fpr[0] = float_at(rt, offset_frame);
                ++counter;
                ctx.gpr[20] = counter;
                total = total + ctx.fpr[0];
                ctx.fpr[20] = total;
            }
            const u32 next = call_set(rt, ctx, 0x08968A38u, {child});
            ctx.gpr[16] = next;
            if (next == 0u) break;
            child = next;
        }
    }
    ctx.fpr[1] = float_at(rt, frame.at(0xCu));
    ctx.fpr[0] = static_cast<float>(static_cast<s32>(word(rt, frame.at(0xCu)))) + total;
}
// 0x088B73D0 (a0 = the object, a1 = the source; v0 = the last call's): sets up the object's matrices from the source. 0x08B498AC(frame, frame + 4) with f12 = the source's float +0x10 gives (frame +0, +4) two floats (sine / cosine style): the 3 x 4 matrix at
// the object (+0x00..+0x2C: rows (-b, 0, a, 0), (0, 1, 0, 0), (-a, 0, -b, 0) with a = frame +0 and b = frame +4) and its translation row +0x30 = the source's floats +4, +8, +0xC and 1.0. The 0x40 bytes are copied to +0x40
// and that copy is inverted in place: the translation becomes minus its product with the rotation rows (each sum in the order row0 + row1 + row2) and the rotation is transposed (words +4 <-> +0x10, +8 <-> +0x20, +0x18 <-> +0x24; +0xC, +0x1C, +0x2C
// cleared). The source's floats +0x20 / +0x24 go to +0x80 / +0x84 and +0x188 is cleared. 0x088B6758(object, frame + 8, ...) then takes the negated floats +0x64, +0x68, +0x6C of the source (frame +8, +0xC, +0x10).
void func_088B73D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{17u, 0x24u}, {16u, 0x20u}, {31u, 0x28u}});
    ctx.gpr[17] = source;
    ctx.gpr[16] = self;
    ctx.fpr[12] = float_at(rt, source + 0x10u);
    call_set(rt, ctx, 0x08B498ACu, {frame.at(0u), frame.at(0x4u)});
    const float sine = float_at(rt, frame.at(0x0u)), cosine = float_at(rt, frame.at(0x4u));
    put_float(rt, self + 0x4u, 0.0f);
    put_float(rt, self + 0x0u, -cosine);
    put_float(rt, self + 0x8u, sine);
    put_float(rt, self + 0xCu, 0.0f);
    put_float(rt, self + 0x10u, 0.0f);
    put_float(rt, self + 0x1Cu, 0.0f);
    put_float(rt, self + 0x14u, 1.0f);
    put_float(rt, self + 0x18u, 0.0f);
    put_float(rt, self + 0x20u, -sine);
    put_float(rt, self + 0x28u, -cosine);
    put_float(rt, self + 0x2Cu, 0.0f);
    put_float(rt, self + 0x24u, 0.0f);
    const u32 translation = self + 0x30u, origin = source + 0x4u;
    put_float(rt, translation, float_at(rt, origin));
    put_float(rt, translation + 0x4u, float_at(rt, origin + 0x4u));
    put_float(rt, translation + 0x8u, float_at(rt, origin + 0x8u));
    put_float(rt, translation + 0xCu, 1.0f);
    const u32 matrix = self + 0x40u;
    for (u32 offset = 0; offset < 0x40u; offset += 4u) put(rt, matrix + offset, word(rt, self + offset));
    auto at = [&](u32 offset) { return float_at(rt, matrix + offset); };
    const float t_x = at(0x30u), t_y = at(0x34u), t_z = at(0x38u);
    const float x = -(psp_mul(at(0x0u), t_x) + psp_mul(at(0x4u), t_y) + psp_mul(at(0x8u), t_z));
    const float y = -(psp_mul(at(0x10u), t_x) + psp_mul(at(0x14u), t_y) + psp_mul(at(0x18u), t_z));
    const float z = -(psp_mul(at(0x20u), t_x) + psp_mul(at(0x24u), t_y) + psp_mul(at(0x28u), t_z));
    const u32 row = matrix + 0x30u;
    put_float(rt, row, x);
    put_float(rt, row + 0xCu, 1.0f);
    put_float(rt, row + 0x4u, y);
    put_float(rt, row + 0x8u, z);
    const float m10 = at(0x10u), m20 = at(0x20u), m24 = at(0x24u), m4 = at(0x4u), m8 = at(0x8u), m18 = at(0x18u);
    put_float(rt, matrix + 0x4u, m10);
    put_float(rt, matrix + 0x18u, m24);
    put_float(rt, matrix + 0x10u, m4);
    put_float(rt, matrix + 0x8u, m20);
    put_float(rt, matrix + 0x20u, m8);
    put_float(rt, matrix + 0x24u, m18);
    put(rt, matrix + 0xCu, 0u);
    put(rt, matrix + 0x2Cu, 0u);
    put(rt, matrix + 0x1Cu, 0u);
    put_float(rt, self + 0x80u, float_at(rt, source + 0x20u));
    put_float(rt, self + 0x84u, float_at(rt, source + 0x24u));
    put(rt, self + 0x188u, 0u);
    const u32 direction = source + 0x64u;
    put_float(rt, frame.at(0x8u), -float_at(rt, direction));
    put_float(rt, frame.at(0xCu), -float_at(rt, direction + 0x4u));
    put_float(rt, frame.at(0x10u), -float_at(rt, direction + 0x8u));
    call_set(rt, ctx, 0x088B6758u, {self, frame.at(0x8u)});
}
// 0x088C8130 (a0 = the object, a1 = a key): builds a 0x280-byte vertex block (0x08B550E0(0x280); the calls 0x08B56A00(0) before and after it open and close the allocation) of 0x14 pairs of two vertices (16 bytes each: a color word and three floats).
// The pair counter on the frame (+0x34) starts at -1 and the vertex count (+0x30) at 0; each pair takes the color 0x7FFFFFFF when the counter is below 0x12 (unsigned: -1 and 0x12 are not) and 0x00FFFFFF otherwise (the
// code converts 127.5 or 0.0 to an integer and puts it in the alpha byte) and, for the two slots of the pair (object + 0x8E4 + 0x18 * pair + 0xC * slot), 0x088C7920(slot, frame + 0x10) and 0x088C8070(frame, frame + 0x10) give a point
// 0x08B5A7F0(frame + 0x20, frame + 0x10) turns into the three floats; the point 0x08AF26F0(key) (three floats and 1.0) is the frame's start at +0. At the end 0x08B569A0(), 0x08B56510(), 0x08B555F8(block),
// 0x08B556A0(0, 0, 0x103, 0, 3, 0), 0x08B55588(4, vertex count) and 0x08B56940() draw and close it.
void func_088C8130(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 key = ctx.gpr[5];
    GuestFrame frame(ctx, 0x70u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x40u}, {31u, 0x64u}, {22u, 0x58u}, {21u, 0x54u}, {20u, 0x50u}, {30u, 0x60u}, {23u, 0x5Cu}, {19u, 0x4Cu}, {18u, 0x48u}, {17u, 0x44u}});
    ctx.gpr[16] = self;
    ctx.gpr[22] = self;
    const u32 scratch = frame.at(0x10u);
    ctx.gpr[21] = scratch;
    const u32 point = call_set(rt, ctx, 0x08AF26F0u, {key});
    put_float(rt, frame.at(0x0u), float_at(rt, point));
    put_float(rt, frame.at(0x4u), float_at(rt, point + 0x4u));
    put_float(rt, frame.at(0x8u), float_at(rt, point + 0x8u));
    put_float(rt, frame.at(0xCu), 1.0f);
    put(rt, frame.at(0x34u), 0xFFFFFFFFu);
    put(rt, frame.at(0x30u), 0u);
    call_set(rt, ctx, 0x08B56A00u, {0u});
    const u32 block = call_set(rt, ctx, 0x08B550E0u, {0x280u});
    put(rt, frame.at(0x38u), block);
    call_set(rt, ctx, 0x08B56A00u, {0u});
    u32 vertex = word(rt, frame.at(0x38u));
    ctx.gpr[20] = vertex;
    u32 group = self;
    u32 count = 0u;
    do {
        count = word(rt, frame.at(0x30u));
        const u32 pair = word(rt, frame.at(0x34u));
        ctx.gpr[19] = count;
        // alpha 127 (127.5 converted) below the 0x12th pair, else 0
        const u32 colour = ((pair < 0x12u ? 127u : 0u) << 24) | 0x00FFFFFFu;
        ctx.gpr[30] = colour;
        ctx.gpr[16] = vertex;
        ctx.gpr[22] = group;
        ctx.gpr[17] = group + 0x8E4u;
        for (u32 slot = 0; slot < 2u; ++slot) {
            call_set(rt, ctx, 0x088C7920u, {group + 0x8E4u + 0xCu * slot, scratch});
            call_set(rt, ctx, 0x088C8070u, {frame.at(0u), scratch});
            call_set(rt, ctx, 0x08B5A7F0u, {frame.at(0x20u), scratch});
            const u32 out = vertex + 0x10u * slot;
            put(rt, out, colour);
            ++count;
            put_float(rt, out + 0x4u, float_at(rt, frame.at(0x20u)));
            put_float(rt, out + 0x8u, float_at(rt, frame.at(0x24u)));
            put_float(rt, out + 0xCu, float_at(rt, frame.at(0x28u)));
        }
        ctx.gpr[19] = count;
        put(rt, frame.at(0x34u), word(rt, frame.at(0x34u)) + 1u);
        put(rt, frame.at(0x30u), word(rt, frame.at(0x30u)) + 2u);
        vertex += 0x20u;
        group += 0x18u;
        ctx.gpr[20] = vertex;
    } while (word(rt, frame.at(0x34u)) != 0x13u);
    call_set(rt, ctx, 0x08B569A0u, {});
    call_set(rt, ctx, 0x08B56510u, {});
    call_set(rt, ctx, 0x08B555F8u, {word(rt, frame.at(0x38u))});
    call_set(rt, ctx, 0x08B556A0u, {0u, 0u, 0x103u, 0u, 3u, 0u});
    call_set(rt, ctx, 0x08B55588u, {4u, count});
    call_set(rt, ctx, 0x08B56940u, {});
}
// 0x088CFEB0 (a0 = self, a1 = an object with a vtable): refreshes the transform of self. The record of self (0x088DA788) and its
// owner (0x088FE518, then the object's vtable +0x38 gives the two sub-results placed by 0x088FAB84 and 0x088FAC80), a placement by
// 0x088D390C, then the floats at +0x148..+0x158 come from the object's vtable (+0x3C, +0x18) and the two float helpers 0x088D2DE0
// and 0x088FB100. The stored values are |x| (+0x140) and max(x, 0) (+0x154, from the helper's result).
void func_088CFEB0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x90u); put(rt, frame.at(0x78u), G[31]); put(rt, frame.at(0x74u), G[21]); put(rt, frame.at(0x70u), G[20]); put(rt, frame.at(0x6Cu), G[19]); put(rt, frame.at(0x68u), G[18]); put(rt, frame.at(0x64u), G[17]); put(rt, frame.at(0x60u), G[16]); auto &F = ctx.fpr; G[2] = 0xFFFFFFFFu; G[19] = G[5]; G[18] = G[4]; G[17] = frame.at(0x10u); put_float(rt, frame.at(0x88u), F[22]); F[22] = std::bit_cast<float>(0u); put_float(rt, frame.at(0x84u), F[21]); put_float(rt, frame.at(0x80u), F[20]); G[5] = word(rt, G[18] + 0x10u); G[4] = word(rt, G[4] + 0x0u); put(rt, frame.at(0x5Cu), G[2]); put(rt, frame.at(0x58u), 0u); call_here(rt, ctx, 0x088DA788u); G[20] = G[2]; G[4] = word(rt, G[18] + 0xCu); G[2] = word(rt, G[18] + 0x0u); G[21] = word(rt, G[2] + 0x61Cu); call_here(rt, ctx, 0x088FE518u); G[3] = word(rt, G[19] + 0x0u); G[16] = G[2]; G[2] = word(rt, G[3] + 0x38u); { const std::uint32_t tg = G[2]; G[4] = G[19]; call_here(rt, ctx, tg); } G[6] = G[2]; G[5] = frame.at(0x28u); G[4] = G[16]; call_here(rt, ctx, 0x088FAB84u); G[4] = word(rt, G[18] + 0xCu); call_here(rt, ctx, 0x088FE518u); G[3] = word(rt, G[19] + 0x0u); G[16] = G[2]; G[2] = word(rt, G[3] + 0x38u); { const std::uint32_t tg = G[2]; G[4] = G[19]; call_here(rt, ctx, tg); } F[12] = float_at(rt, G[20] + 0x0u); G[6] = G[2]; G[4] = frame.at(0u); G[5] = G[16]; call_here(rt, ctx, 0x088FAC80u); F[13] = F[22]; F[12] = float_at(rt, G[20] + 0x0u); G[7] = 0x6u; G[5] = G[17]; G[6] = frame.at(0x1Cu); G[4] = G[21]; call_here(rt, ctx, 0x088D390Cu); G[4] = word(rt, G[18] + 0xCu); call_here(rt, ctx, 0x088FE518u); F[12] = float_at(rt, G[20] + 0x0u); G[5] = G[2]; G[6] = G[17]; G[4] = frame.at(0x8u); call_here(rt, ctx, 0x088FAC80u); F[1] = float_at(rt, frame.at(0x8u)); F[0] = float_at(rt, frame.at(0x0u)); G[2] = word(rt, G[18] + 0x0u); put_float(rt, G[18] + 0x14Cu, F[1]); put_float(rt, G[18] + 0x148u, F[0]); G[3] = word(rt, G[2] + 0x14Cu); { const bool tk = G[3] == 0u; if (tk) { G[3] = word(rt, G[19] + 0x0u); } else { G[3] = word(rt, G[3] + 0x40u); { const bool tk = G[3] == 0u; G[4] = G[3]; if (!tk) { G[3] = word(rt, G[3] + 0x0u); G[2] = word(rt, G[3] + 0x1Cu); { const std::uint32_t tg = G[2]; G[5] = word(rt, G[18] + 0x10u); call_here(rt, ctx, tg); } { const bool tk = G[2] == 0u; G[4] = G[2]; if (!tk) { G[2] = word(rt, G[2] + 0x0u); G[3] = word(rt, G[2] + 0x1Cu); { const std::uint32_t tg = G[3]; call_here(rt, ctx, tg); } put_float(rt, G[18] + 0x150u, F[0]); } } } } G[3] = word(rt, G[19] + 0x0u); } } G[2] = word(rt, G[3] + 0x3Cu); { const std::uint32_t tg = G[2]; G[4] = G[19]; call_here(rt, ctx, tg); } G[3] = word(rt, G[19] + 0x0u); F[20] = float_at(rt, G[2] + 0x4u); G[2] = word(rt, G[3] + 0x18u); { const std::uint32_t tg = G[2]; G[4] = G[19]; call_here(rt, ctx, tg); } F[12] = F[20] - F[0]; G[4] = G[21]; F[21] = F[0]; call_here(rt, ctx, 0x088D2DE0u); ctx.set_fpu_condition(F[0] < F[22]); F[1] = -F[0]; { const bool tk = !ctx.fpu_condition(); put_float(rt, G[18] + 0x140u, F[0]); if (!tk) { put_float(rt, G[18] + 0x140u, F[1]); } } G[4] = word(rt, G[18] + 0xCu); put_float(rt, G[18] + 0x144u, F[21]); call_here(rt, ctx, 0x088FE518u); F[12] = float_at(rt, G[20] + 0xCu); F[13] = float_at(rt, G[18] + 0x158u); G[4] = G[2]; G[5] = 0u; call_here(rt, ctx, 0x088FB100u); ctx.set_fpu_condition(F[0] < F[22]); { const bool tk = !ctx.fpu_condition(); put_float(rt, G[18] + 0x154u, F[0]); if (!tk) { put_float(rt, G[18] + 0x154u, F[22]); } } F[0] = float_at(rt, G[20] + 0xCu); put_float(rt, G[18] + 0x158u, F[0]); F[22] = float_at(rt, frame.at(0x88u)); F[21] = float_at(rt, frame.at(0x84u)); F[20] = float_at(rt, frame.at(0x80u));  G[21] = word(rt, frame.at(0x74u)); G[20] = word(rt, frame.at(0x70u)); G[19] = word(rt, frame.at(0x6Cu)); G[18] = word(rt, frame.at(0x68u)); G[17] = word(rt, frame.at(0x64u)); G[16] = word(rt, frame.at(0x60u)); }  } }
// 0x08B4DBC4 (a0 = the first matrix, also the destination, a1 = the second): composes the two 3 x 4 row-major
// matrices in place, out(i, j) = (a1(i,0) * a0(0,j) + a1(i,1) * a0(1,j)) + a1(i,2) * a0(2,j) for the rows i = 0..2
// and columns j = 0..3, each term in that order in single precision (a1's fourth column and a0's fourth row are
// never read). The twelve results are built on the frame and copied back four words at a time; f20-f30 and s0-s7
// are preserved.
void func_08B4DBC4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 other = ctx.gpr[5];
    GuestFrame frame(ctx, 0x60u);
    SavedRegisters saved(rt, ctx, frame, {{62u, 0x58u}, {61u, 0x54u}, {60u, 0x50u}, {59u, 0x4Cu}, {58u, 0x48u}, {57u, 0x44u}, {56u, 0x40u}, {55u, 0x3Cu}, {54u, 0x38u}, {53u, 0x34u}, {52u, 0x30u}});
    // the operands as the original loads them: a0 row by row (3 rows of 4 floats) and a1 (3 rows of 3)
    float left[3][4];
    for (unsigned row = 0; row < 3u; ++row)
        for (unsigned column = 0; column < 4u; ++column) left[row][column] = float_at(rt, self + 0x10u * row + 0x4u * column);
    float right[3][3];
    for (unsigned row = 0; row < 3u; ++row)
        for (unsigned column = 0; column < 3u; ++column) right[row][column] = float_at(rt, other + 0x10u * row + 0x4u * column);
    for (unsigned row = 0; row < 3u; ++row) {
        for (unsigned column = 0; column < 4u; ++column) {
            const float sum = (psp_mul(right[row][0], left[0][column]) + psp_mul(right[row][1], left[1][column])) + psp_mul(right[row][2], left[2][column]);
            put_float(rt, frame.at(0x10u * row + 0x4u * column), sum);
        }
    }
    for (unsigned offset = 0; offset < 0x30u; offset += 0x10u) {
        for (unsigned index = 0; index < 4u; ++index) put(rt, self + offset + 0x4u * index, word(rt, frame.at(offset + 0x4u * index)));
    }
    // the copy loop's last loads stay in v0 / v1, and f0 keeps the last product
    ctx.gpr[2] = word(rt, self + 0x20u);
    ctx.gpr[3] = word(rt, self + 0x24u);
    ctx.fpr[0] = psp_mul(left[2][2], right[0][2]);
}
// 0x0887CDA4 (a0 = self): sets up the object at self. A chain of calls (0x08BA0210 ... 0x08BA3718, 0x08B9FE44 ... 0x08B9FA50)
// fills it: float defaults 1000.0, 1.0, 0.9, 200.0, 100.0, 0.7, 0.3, 0.2 and 400.0 at fixed offsets, the zeroed words of the
// blocks at +0x3C, +0x3DC and +0x3EC, and the flag byte +0x3F8 set to 1. It returns v0 = 1, v1 = self + 0x5C.
void func_0887CDA4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x10u}, {19u, 0xCu}, {18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}, {53u, 0x24u}, {52u, 0x20u}});
    const u32 part_3c = object + 0x3Cu;
    const u32 part_3dc = object + 0x3DCu;
    const u32 part_3ec = object + 0x3ECu;
    const u32 part_4 = object + 0x4u;
    ctx.gpr[16] = object;
    ctx.gpr[19] = part_3c;
    ctx.gpr[18] = part_3dc;
    ctx.gpr[17] = part_4;

    ctx.fpr[21] = 1000.0f;
    ctx.gpr[4] = object;
    call_here(rt, ctx, 0x08BA0210u);
    ctx.gpr[4] = object;
    call_here(rt, ctx, 0x08BA0140u);
    ctx.fpr[20] = 1.0f;
    ctx.gpr[4] = object;
    call_here(rt, ctx, 0x08BA1C34u);
    ctx.gpr[4] = part_4;
    call_here(rt, ctx, 0x08BA2360u);
    put_float(rt, object + 0x4u, ctx.fpr[20]);
    ctx.gpr[4] = object + 0x8u;
    call_here(rt, ctx, 0x08BA22D4u);
    put_float(rt, object + 0x8u, 0.9f);
    ctx.gpr[4] = object + 0xCu;
    call_here(rt, ctx, 0x08BA21E4u);
    put_float(rt, object + 0xCu, ctx.fpr[21]);
    ctx.gpr[4] = object + 0x10u;
    call_here(rt, ctx, 0x08BA20F4u);
    put_float(rt, object + 0x10u, ctx.fpr[20]);
    ctx.gpr[4] = object + 0x14u;
    call_here(rt, ctx, 0x08BA2004u);
    ctx.gpr[4] = object + 0x18u;
    put(rt, object + 0x14u, 0u);
    call_here(rt, ctx, 0x08BA1F14u);
    put_float(rt, object + 0x18u, 200.0f);
    ctx.gpr[4] = object + 0x1Cu;
    call_here(rt, ctx, 0x08BA1E24u);
    ctx.gpr[4] = part_4;
    put(rt, object + 0x1Cu, 0u);
    ctx.gpr[17] = object + 0x20u;
    call_here(rt, ctx, 0x08BA1BA8u);
    ctx.gpr[4] = ctx.gpr[17];
    call_here(rt, ctx, 0x08BA1704u);
    ctx.gpr[4] = object + 0x30u;
    call_here(rt, ctx, 0x08BA1678u);
    put_float(rt, object + 0x30u, 100.0f);
    ctx.gpr[4] = object + 0x34u;
    call_here(rt, ctx, 0x08BA1588u);
    put_float(rt, object + 0x34u, ctx.fpr[21]);
    ctx.gpr[4] = object + 0x38u;
    call_here(rt, ctx, 0x08BA1498u);
    ctx.gpr[4] = object + 0x20u;
    put(rt, object + 0x38u, 0u);
    call_here(rt, ctx, 0x08BA1AB8u);
    ctx.gpr[4] = part_3c;
    call_here(rt, ctx, 0x08BA3718u);
    ctx.gpr[4] = part_3dc;
    ctx.gpr[17] = object + 0x3ECu;
    call_here(rt, ctx, 0x08B9FE44u);
    ctx.gpr[4] = part_3dc;
    call_here(rt, ctx, 0x08BA1964u);
    ctx.gpr[4] = object + 0x3ECu;
    call_here(rt, ctx, 0x08B9FC30u);
    put(rt, part_3ec + 0x8u, 0u);
    ctx.gpr[4] = object + 0x3ECu;
    put(rt, part_3ec + 0x4u, 0u);
    put(rt, object + 0x3ECu, 0u);
    call_here(rt, ctx, 0x08B9FB40u);
    ctx.gpr[4] = object + 0x3F8u;
    call_here(rt, ctx, 0x08B9F960u);
    ctx.gpr[2] = 1u;
    put(rt, object + 0x3ECu, 0u);
    ctx.gpr[4] = object + 0x3ECu;
    put(rt, part_3ec + 0x4u, 0u);
    put(rt, part_3ec + 0x8u, 0u);
    store8(object + 0x3F8u, ctx.gpr[2]);
    call_here(rt, ctx, 0x08B9FA50u);

    ctx.gpr[2] = 1u;
    ctx.gpr[3] = object + 0x5Cu;
    ctx.fpr[0] = 0.7f;
    put(rt, object + 0x0u, ctx.gpr[2]);
    ctx.gpr[4] = object + 0x6Cu;
    ctx.gpr[5] = object + 0x4Cu;
    put_float(rt, part_3c + 0x4u, ctx.fpr[20]);
    ctx.fpr[1] = 0.3f;
    ctx.fpr[2] = 0.2f;
    put_float(rt, object + 0x5Cu, ctx.fpr[0]);
    put_float(rt, ctx.gpr[3] + 0x8u, ctx.fpr[0]);
    put_float(rt, ctx.gpr[3] + 0x4u, ctx.fpr[0]);
    ctx.fpr[0] = 400.0f;
    put_float(rt, ctx.gpr[3] + 0xCu, ctx.fpr[20]);
    put_float(rt, object + 0x6Cu, ctx.fpr[20]);
    put_float(rt, ctx.gpr[4] + 0xCu, ctx.fpr[20]);
    put_float(rt, ctx.gpr[4] + 0x4u, ctx.fpr[20]);
    put_float(rt, ctx.gpr[4] + 0x8u, ctx.fpr[20]);
    put(rt, object + 0x4Cu, 0u);
    put_float(rt, ctx.gpr[5] + 0xCu, ctx.fpr[20]);
    put(rt, ctx.gpr[5] + 0x4u, 0u);
    put(rt, ctx.gpr[5] + 0x8u, 0u);
    put_float(rt, part_3dc, ctx.fpr[1]);
    put_float(rt, part_3dc + 0x8u, ctx.fpr[1]);
    put_float(rt, part_3dc + 0xCu, ctx.fpr[20]);
    put_float(rt, part_3dc + 0x4u, ctx.fpr[1]);
    put_float(rt, object + 0x4u, ctx.fpr[20]);
    put_float(rt, object + 0xCu, ctx.fpr[0]);
    put_float(rt, object + 0x3ECu, ctx.fpr[2]);
    put_float(rt, part_3ec + 0x8u, ctx.fpr[2]);
    put_float(rt, part_3ec + 0x4u, ctx.fpr[2]);
    ctx.gpr[2] = 1u;
    ctx.fpr[0] = 400.0f;
}
// 0x08886814 (a0 = self): sets up the object at self. It stores 0x08CC1798 at +0x50 and clears the words at +0x40..+0x4C; it
// allocates 0xEC bytes (0x08B62344) for a part that gets the vtable 0x08CC1800 and the table 0x08D752A4 (two words at +0xC and +0x10,
// then two pairs of zero words from +0x14), and a 0x10-byte node (vtable 0x08CC1840, linked by 0x08B8E380 to the part, +0x6C) that
// hangs off the object at +0x68. Then the float fields +0x160 = 3.0, +0x168 = 0x3C888889, +0x170 = 1.0, the flag word +0x78 with
// its low 12 bits cleared, bit 0x1000 set and bits 13..15 cleared, a block of 0x20 zero words at +0x198, sixteen 6-byte records
// at +0x2B8 (a zero byte and two 0xFFFF halfwords), and the calls 0x08B4E648(self), 0x08B945C4(self + 0x188, 0x08C89A48, 0),
// 0x08884DA0(self, 1) and the zeroing of the two words at +0x174 and +0x17C (twice, stepping by 4).
void func_08886814(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{17u, 0x4u}, {20u, 0x10u}, {19u, 0xCu}, {18u, 0x8u}, {31u, 0x18u}, {21u, 0x14u}, {16u, 0x0u}});

    put(rt, self + 0x50u, 0x08CC1798u);
    put(rt, self + 0x40u, 0u);
    put(rt, self + 0x44u, 0u);
    put(rt, self + 0x48u, 0u);
    put(rt, self + 0x4Cu, 0u);
    const u32 flags64 = word(rt, self + 0x64u);
    put(rt, self + 0x60u, 0u);
    put(rt, self + 0x64u, flags64 & ~0x3u);
    ctx.gpr[4] = 0xECu;
    call_here(rt, ctx, 0x08B62344u);
    const u32 part = ctx.gpr[2];

    const u32 table = 0x08D752A4u;
    put(rt, part + 0x0u, 0x08CC1800u);
    put(rt, part + 0x4u, 0u);
    put(rt, part + 0x8u, 0u);
    for (u32 i = 0; i < 2u; ++i) put(rt, part + 0xCu + 4u * i, table);
    for (u32 i = 0; i < 2u; ++i) {
        put(rt, part + 0x14u + 8u * i, 0u);
        put(rt, part + 0x18u + 8u * i, 0u);
    }
    store8(part + 0x24u, 0u);
    store8(part + 0x25u, 0u);
    put(rt, part + 0x0u, 0x08CC17C0u);
    const u32 part_flags = word(rt, part + 0x24u);
    put(rt, part + 0x24u, part_flags & ~0x10000u);
    put(rt, self + 0x68u, part);
    ctx.gpr[4] = 0x10u;
    call_here(rt, ctx, 0x08B62344u);
    const u32 node = ctx.gpr[2];
    put(rt, node + 0x0u, 0x08CC1840u);
    put(rt, node + 0x4u, 1u);
    put(rt, node + 0x8u, 1u);
    put(rt, node + 0xCu, part);
    put(rt, self + 0x6Cu, node);
    ctx.gpr[4] = self + 0x6Cu;
    ctx.gpr[5] = part;
    ctx.gpr[6] = part;
    ctx.gpr[7] = 1u;
    call_here(rt, ctx, 0x08B8E380u);

    ctx.fpr[0] = std::bit_cast<float>(0x40400000u);
    const u32 flags78 = word(rt, self + 0x78u);
    put_float(rt, self + 0x160u, ctx.fpr[0]);
    ctx.fpr[1] = std::bit_cast<float>(0x3F800000u);
    const u32 flags78_new = ((flags78 & ~0xFFFu) | 0x1000u) & ~0xE000u;
    ctx.fpr[0] = std::bit_cast<float>(0x3C888889u);
    put(rt, self + 0x78u, flags78_new);
    put_float(rt, self + 0x168u, ctx.fpr[0]);
    put_float(rt, self + 0x170u, ctx.fpr[1]);
    put(rt, self + 0x188u, table);
    put(rt, self + 0x70u, 0u);
    put(rt, self + 0x74u, 0u);
    store16(self + 0x7Au, 0u);
    store16(self + 0x9Au, 0u);
    put(rt, self + 0x15Cu, 0u);
    put(rt, self + 0x164u, 0u);
    put(rt, self + 0x16Cu, 0u);
    put(rt, self + 0x184u, table);
    put(rt, self + 0x18Cu, 0u);
    put(rt, self + 0x190u, 0u);
    put(rt, self + 0x194u, 0u);
    for (u32 i = 0; i < 0x20u; ++i) put(rt, self + 0x198u + 4u * i, 0u);

    for (u32 i = 0; i < 0x10u; ++i) {
        const u32 record = self + 0x2B8u + 6u * i;
        store8(record, 0u);
        store16(record + 0x2u, 0xFFFFu);
        store16(record + 0x4u, 0xFFFFu);
    }

    ctx.gpr[4] = self;
    call_here(rt, ctx, 0x08B4E648u);
    ctx.gpr[4] = self + 0x188u;
    ctx.gpr[5] = 0x08C89A48u;
    ctx.gpr[6] = 0u;
    call_here(rt, ctx, 0x08B945C4u);
    ctx.gpr[4] = self;
    ctx.gpr[5] = 1u;
    call_here(rt, ctx, 0x08884DA0u);
    for (u32 i = 0; i < 2u; ++i) {
        put(rt, self + 0x174u + 4u * i, 0u);
        put(rt, self + 0x17Cu + 4u * i, 0u);
    }
    ctx.gpr[2] = 2u;
    ctx.gpr[3] = 2u;
}
// 0x088CD9C8 (a0 = out, a1 = object, a2 = count): reads the object's state through its vtable. Each virtual call (vtable +0x8 to
// +0x60, the same object as a0) gives one flag: a byte at out+1, the bits 0..7 of the word at out, the byte at out+2, the half at
// out+4, the words at out+8..+0x18, the float at out+0x9C, bits 0, 16 and 17 of the word at out+0xA0 and the byte at out+0xA1.
// For each of the count entries i: vtable +0x34(obj, i) goes to out+0x1C and +0x38(obj, i) to out+0x5C, and out advances by 4.
void func_088CD9C8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x10u), G[31]); put(rt, frame.at(0xCu), G[19]); put(rt, frame.at(0x4u), G[17]); put(rt, frame.at(0x0u), G[16]); put(rt, frame.at(0x8u), G[18]); auto &F = ctx.fpr; G[19] = G[6]; G[17] = G[4]; G[4] = G[5]; G[3] = word(rt, G[5] + 0x0u); G[2] = word(rt, G[3] + 0x8u); { const std::uint32_t tg = G[2]; G[16] = G[5]; call_here(rt, ctx, tg); } store8(G[17] + 0x1u, G[2]); G[3] = word(rt, G[16] + 0x0u); G[2] = word(rt, G[3] + 0xCu); { const std::uint32_t tg = G[2]; G[4] = G[16]; call_here(rt, ctx, tg); } G[3] = word(rt, G[17] + 0x0u); G[3] = (G[3] & ~0x1u) | ((G[2] << 0) & 0x1u); put(rt, G[17] + 0x0u, G[3]); G[5] = word(rt, G[16] + 0x0u); G[2] = word(rt, G[5] + 0x10u); { const std::uint32_t tg = G[2]; G[4] = G[16]; call_here(rt, ctx, tg); } G[3] = word(rt, G[17] + 0x0u); G[3] = (G[3] & ~0x2u) | ((G[2] << 1) & 0x2u); put(rt, G[17] + 0x0u, G[3]); G[5] = word(rt, G[16] + 0x0u); G[2] = word(rt, G[5] + 0x14u); { const std::uint32_t tg = G[2]; G[4] = G[16]; call_here(rt, ctx, tg); } G[3] = word(rt, G[17] + 0x0u); G[3] = (G[3] & ~0x4u) | ((G[2] << 2) & 0x4u); put(rt, G[17] + 0x0u, G[3]); G[5] = word(rt, G[16] + 0x0u); G[2] = word(rt, G[5] + 0x3Cu); { const std::uint32_t tg = G[2]; G[4] = G[16]; call_here(rt, ctx, tg); } G[3] = word(rt, G[17] + 0x0u); G[3] = (G[3] & ~0x8u) | ((G[2] << 3) & 0x8u); put(rt, G[17] + 0x0u, G[3]); G[5] = word(rt, G[16] + 0x0u); G[2] = word(rt, G[5] + 0x40u); { const std::uint32_t tg = G[2]; G[4] = G[16]; call_here(rt, ctx, tg); } G[3] = word(rt, G[17] + 0x0u); G[3] = (G[3] & ~0x10u) | ((G[2] << 4) & 0x10u); put(rt, G[17] + 0x0u, G[3]); G[5] = word(rt, G[16] + 0x0u); G[2] = word(rt, G[5] + 0x44u); { const std::uint32_t tg = G[2]; G[4] = G[16]; call_here(rt, ctx, tg); } G[3] = word(rt, G[17] + 0x0u); G[3] = (G[3] & ~0x20u) | ((G[2] << 5) & 0x20u); put(rt, G[17] + 0x0u, G[3]); G[5] = word(rt, G[16] + 0x0u); G[2] = word(rt, G[5] + 0x48u); { const std::uint32_t tg = G[2]; G[4] = G[16]; call_here(rt, ctx, tg); } G[3] = word(rt, G[17] + 0x0u); G[3] = (G[3] & ~0x40u) | ((G[2] << 6) & 0x40u); put(rt, G[17] + 0x0u, G[3]); G[5] = word(rt, G[16] + 0x0u); G[2] = word(rt, G[5] + 0x4Cu); { const std::uint32_t tg = G[2]; G[4] = G[16]; call_here(rt, ctx, tg); } G[3] = word(rt, G[17] + 0x0u); G[3] = (G[3] & ~0x80u) | ((G[2] << 7) & 0x80u); put(rt, G[17] + 0x0u, G[3]); G[5] = word(rt, G[16] + 0x0u); G[2] = word(rt, G[5] + 0x18u); { const std::uint32_t tg = G[2]; G[4] = G[16]; call_here(rt, ctx, tg); } store8(G[17] + 0x2u, G[2]); G[3] = word(rt, G[16] + 0x0u); G[2] = word(rt, G[3] + 0x1Cu); { const std::uint32_t tg = G[2]; G[4] = G[16]; call_here(rt, ctx, tg); } store16(G[17] + 0x4u, G[2]); G[3] = word(rt, G[16] + 0x0u); G[2] = word(rt, G[3] + 0x20u); { const std::uint32_t tg = G[2]; G[4] = G[16]; call_here(rt, ctx, tg); } put(rt, G[17] + 0x8u, G[2]); G[3] = word(rt, G[16] + 0x0u); G[2] = word(rt, G[3] + 0x24u); { const std::uint32_t tg = G[2]; G[4] = G[16]; call_here(rt, ctx, tg); } put(rt, G[17] + 0xCu, G[2]); G[3] = word(rt, G[16] + 0x0u); G[2] = word(rt, G[3] + 0x28u); { const std::uint32_t tg = G[2]; G[4] = G[16]; call_here(rt, ctx, tg); } put(rt, G[17] + 0x10u, G[2]); G[3] = word(rt, G[16] + 0x0u); G[2] = word(rt, G[3] + 0x2Cu); { const std::uint32_t tg = G[2]; G[4] = G[16]; call_here(rt, ctx, tg); } put(rt, G[17] + 0x14u, G[2]); G[3] = word(rt, G[16] + 0x0u); G[2] = word(rt, G[3] + 0x30u); { const std::uint32_t tg = G[2]; G[4] = G[16]; call_here(rt, ctx, tg); } put(rt, G[17] + 0x18u, G[2]); G[2] = word(rt, G[16] + 0x0u); G[3] = word(rt, G[2] + 0x50u); { const std::uint32_t tg = G[3]; G[4] = G[16]; call_here(rt, ctx, tg); } put_float(rt, G[17] + 0x9Cu, F[0]); G[3] = word(rt, G[16] + 0x0u); G[2] = word(rt, G[3] + 0x54u); { const std::uint32_t tg = G[2]; G[4] = G[16]; call_here(rt, ctx, tg); } G[3] = word(rt, G[17] + 0xA0u); G[3] = (G[3] & ~0x1u) | ((G[2] << 0) & 0x1u); put(rt, G[17] + 0xA0u, G[3]); G[5] = word(rt, G[16] + 0x0u); G[2] = word(rt, G[5] + 0x58u); { const std::uint32_t tg = G[2]; G[4] = G[16]; call_here(rt, ctx, tg); } store8(G[17] + 0xA1u, G[2]); G[3] = word(rt, G[16] + 0x0u); G[2] = word(rt, G[3] + 0x5Cu); { const std::uint32_t tg = G[2]; G[4] = G[16]; call_here(rt, ctx, tg); } G[3] = word(rt, G[17] + 0xA0u); G[3] = (G[3] & ~0x10000u) | ((G[2] << 16) & 0x10000u); put(rt, G[17] + 0xA0u, G[3]); G[5] = word(rt, G[16] + 0x0u); G[2] = word(rt, G[5] + 0x60u); { const std::uint32_t tg = G[2]; G[4] = G[16]; call_here(rt, ctx, tg); } G[3] = word(rt, G[17] + 0xA0u); G[3] = (G[3] & ~0x20000u) | ((G[2] << 17) & 0x20000u); { const bool tk = static_cast<std::int32_t>(G[19]) <= 0; put(rt, G[17] + 0xA0u, G[3]); if (!tk) { G[18] = 0u; while (true) { G[3] = word(rt, G[16] + 0x0u); G[5] = G[18]; G[2] = word(rt, G[3] + 0x34u); { const std::uint32_t tg = G[2]; G[4] = G[16]; call_here(rt, ctx, tg); } put(rt, G[17] + 0x1Cu, G[2]); G[5] = G[18]; G[4] = G[16]; G[3] = word(rt, G[16] + 0x0u); G[2] = word(rt, G[3] + 0x38u); { const std::uint32_t tg = G[2]; G[18] = G[18] + 0x1u; call_here(rt, ctx, tg); } put(rt, G[17] + 0x5Cu, G[2]); { const bool tk = G[19] != G[18]; G[17] = G[17] + 0x4u; if (!tk) break; } } } }  G[19] = word(rt, frame.at(0xCu)); G[17] = word(rt, frame.at(0x4u)); G[16] = word(rt, frame.at(0x0u)); G[18] = word(rt, frame.at(0x8u)); }  } }
// 0x08AFF7E0 (a0 = self, a1 = output cursor, a2 = index << 9, a3 = source, t0 = a vector, t1 = result pointer or 0): takes the
// pair from 0x08BAC230(a3) and negates its first three floats into a 4-float vector at frame+0x3C; 0x08BAC270 and 0x08BAC25C
// then 0x08BAC428, 0x08BAC284 and 0x08BAC248 combine them into the frame's vectors; 0x08C45E94 gives two matrix pointers whose
// products (psp_mul) form the 4 floats at frame+0x4C..0x58 (0x08C46184 uses them). Then it walks the list of 0x10-byte records at
// self+0xD8 (count from +0x1FC & 0xF0, starting at the offset a2 << 9 + 0x80): each entry goes through 0x08C45D84, 0x08C45F1C and
// 0x08C46A5C, the output cursor advances by 0x10 per entry, and when t1 is set its three words (+0x30, +0x34, +0x38) are stored at t1.
void func_08AFF7E0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0xE0u); put(rt, frame.at(0xC0u), G[20]); put(rt, frame.at(0xD0u), G[31]); put(rt, frame.at(0xCCu), G[23]); put(rt, frame.at(0xC8u), G[22]); put(rt, frame.at(0xC4u), G[21]); put(rt, frame.at(0xBCu), G[19]); put(rt, frame.at(0xB8u), G[18]); put(rt, frame.at(0xB4u), G[17]); put(rt, frame.at(0xB0u), G[16]); auto &F = ctx.fpr; G[20] = G[4]; G[4] = G[7]; G[23] = frame.at(0x5Cu); G[22] = G[9]; G[21] = G[5]; G[19] = frame.at(0x3Cu); G[18] = frame.at(0x30u); G[17] = G[6]; G[17] = G[17] << 9; G[16] = G[8]; call_here(rt, ctx, 0x08BAC230u); put(rt, frame.at(0x0u), G[2]); G[5] = G[16]; G[4] = G[20] + 0x20u; F[1] = float_at(rt, G[2] + 0x0u); G[16] = frame.at(0x4Cu); G[17] = G[17] + 0x80u; F[1] = -F[1]; put_float(rt, frame.at(0x3Cu), F[1]); F[0] = float_at(rt, G[2] + 0x4u); F[0] = -F[0]; put_float(rt, frame.at(0x40u), F[0]); F[1] = float_at(rt, G[2] + 0x8u); F[1] = -F[1]; put_float(rt, frame.at(0x44u), F[1]); F[0] = float_at(rt, G[2] + 0xCu); put_float(rt, frame.at(0x48u), F[0]); call_here(rt, ctx, 0x08BAC270u); G[4] = G[19]; G[5] = frame.at(0x20u); put(rt, frame.at(0x20u), G[2]); put(rt, frame.at(0x24u), G[3]); put(rt, frame.at(0xA0u), G[2]); put(rt, frame.at(0xA4u), G[3]); call_here(rt, ctx, 0x08BAC25Cu); G[4] = G[16]; put(rt, frame.at(0x28u), G[2]); put(rt, frame.at(0xA0u), G[2]); put(rt, frame.at(0xA4u), G[3]); put(rt, frame.at(0x2Cu), G[3]); G[6] = word(rt, G[3] + 0x4u); G[5] = word(rt, G[3] + 0x0u); call_here(rt, ctx, 0x08BAC428u); G[5] = word(rt, frame.at(0x28u)); G[6] = G[16]; G[4] = G[18]; call_here(rt, ctx, 0x08BAC284u); G[4] = G[19]; G[5] = G[20]; call_here(rt, ctx, 0x08BAC248u); G[5] = G[18]; G[4] = frame.at(0x10u); put(rt, frame.at(0x10u), G[2]); put(rt, frame.at(0x14u), G[3]); put(rt, frame.at(0xA0u), G[2]); put(rt, frame.at(0xA4u), G[3]); call_here(rt, ctx, 0x08C45E94u); G[7] = G[2]; put(rt, frame.at(0xA0u), G[2]); G[6] = G[3]; G[5] = G[16]; put(rt, frame.at(0xA4u), G[3]); G[4] = G[23]; put(rt, frame.at(0x18u), G[2]); put(rt, frame.at(0x1Cu), G[3]); G[3] = word(rt, G[2] + 0x4u); G[2] = word(rt, G[7] + 0x0u); F[6] = float_at(rt, G[3] + 0xCu); F[13] = float_at(rt, G[2] + 0xCu); F[4] = float_at(rt, G[2] + 0x0u); F[5] = float_at(rt, G[2] + 0x4u); F[7] = float_at(rt, G[2] + 0x8u); F[8] = float_at(rt, G[3] + 0x0u); F[9] = float_at(rt, G[3] + 0x4u); F[12] = float_at(rt, G[3] + 0x8u); F[15] = psp_mul(F[4], F[8]); F[14] = psp_mul(F[7], F[9]); F[10] = psp_mul(F[4], F[12]); F[11] = psp_mul(F[5], F[8]); F[3] = psp_mul(F[13], F[6]); F[2] = psp_mul(F[5], F[12]); F[1] = psp_mul(F[7], F[8]); F[0] = psp_mul(F[4], F[9]); F[3] = F[3] - F[15]; F[4] = psp_mul(F[4], F[6]); F[2] = F[2] - F[14]; F[1] = F[1] - F[10]; F[0] = F[0] - F[11]; F[10] = psp_mul(F[5], F[9]); F[5] = psp_mul(F[5], F[6]); F[6] = psp_mul(F[7], F[6]); F[8] = psp_mul(F[13], F[8]); F[9] = psp_mul(F[13], F[9]); F[3] = F[3] - F[10]; F[2] = F[2] + F[4]; F[1] = F[1] + F[5]; F[0] = F[0] + F[6]; F[7] = psp_mul(F[7], F[12]); F[13] = psp_mul(F[13], F[12]); F[2] = F[2] + F[8]; F[1] = F[1] + F[9]; F[3] = F[3] - F[7]; F[0] = F[0] + F[13]; put_float(rt, frame.at(0x4Cu), F[2]); put_float(rt, frame.at(0x58u), F[3]); put_float(rt, frame.at(0x50u), F[1]); put_float(rt, frame.at(0x54u), F[0]); call_here(rt, ctx, 0x08C46184u); G[3] = word(rt, G[20] + 0xD8u); G[3] = G[3] + G[17]; G[2] = word(rt, G[3] + 0x1FCu); G[2] = G[2] & 0xF0u; G[16] = G[3] + G[2]; { const bool tk = G[16] == G[3]; put(rt, frame.at(0x4u), G[3]); if (!tk) { G[17] = frame.at(0x8u); G[18] = frame.at(0x4u); while (true) { G[4] = G[18]; call_here(rt, ctx, 0x08C45D84u); G[5] = G[2]; G[4] = G[23]; call_here(rt, ctx, 0x08C45F1Cu); put(rt, frame.at(0x8u), G[2]); G[5] = G[21] + 0x10u; G[4] = G[21]; put(rt, frame.at(0xCu), G[3]); G[21] = G[5]; G[6] = word(rt, G[17] + 0x4u); G[5] = word(rt, G[17] + 0x0u); put(rt, frame.at(0xA0u), G[2]); put(rt, frame.at(0xA4u), G[3]); call_here(rt, ctx, 0x08C46A5Cu); G[2] = word(rt, frame.at(0x4u)); G[2] = G[2] + 0x10u; { const bool tk = G[16] != G[2]; put(rt, frame.at(0x4u), G[2]); if (!tk) break; } } } } { const bool tk = G[22] == 0u; G[4] = word(rt, frame.at(0x34u)); if (!tk) { G[3] = word(rt, frame.at(0x38u)); G[2] = word(rt, frame.at(0x30u)); put(rt, G[22] + 0x4u, G[4]); put(rt, G[22] + 0x0u, G[2]); put(rt, G[22] + 0x8u, G[3]); } }  G[20] = word(rt, frame.at(0xC0u)); G[23] = word(rt, frame.at(0xCCu)); G[22] = word(rt, frame.at(0xC8u)); G[21] = word(rt, frame.at(0xC4u)); G[19] = word(rt, frame.at(0xBCu)); G[18] = word(rt, frame.at(0xB8u)); G[17] = word(rt, frame.at(0xB4u)); G[16] = word(rt, frame.at(0xB0u)); }  } }
// 0x08B06978 (a0 = object, a1 = left, a2 = right, a3 = an extra argument): blends the object's sub-blocks from the left and
// right sources. Each source's +0xD8 record (float +0x60) feeds 0x08C45E40, 0x08C46718, 0x08C4AC84 and 0x08C4B5C8 to build
// vectors in the frame. The weights are 1.4 or 1.0 (1.0 when the signed halfword +0xE6 of the right source is not the lower
// one), summed from 0x08BBBEC4 results and normalised by 0x08C4ACD0 into the blocks. Last, the object's +0x64 is rescaled
// and 0x08B057F0 runs twice with the extra argument. v0 / v1 / f0 are the last callee's.
void func_08B06978(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const u32 left = ctx.gpr[5];
    const u32 right = ctx.gpr[6];
    const u32 extra = ctx.gpr[7];
    GuestFrame frame(ctx, 0xA0u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x50u}, {17u, 0x54u}, {18u, 0x58u}, {19u, 0x5Cu}, {20u, 0x60u}, {21u, 0x64u},
                                          {22u, 0x68u}, {23u, 0x6Cu}, {30u, 0x70u}, {56u, 0x90u}, {55u, 0x8Cu}, {54u, 0x88u},
                                          {53u, 0x84u}, {52u, 0x80u}});
    put(rt, frame.at(0x74u), ctx.gpr[31]);
    const u32 block30 = object + 0x30u;
    const u32 block0c = object + 0x0Cu;
    const u32 block3c = object + 0x3Cu;
    const u32 block18 = object + 0x18u;
    const u32 block48 = object + 0x48u;
    const u32 block54 = object + 0x54u;

    ctx.fpr[24] = 1.4f;
    put(rt, frame.at(0x40u), extra);

    // left source: 0x08C45E40, then two vectors into the frame
    ctx.gpr[2] = word(rt, left + 0xD8u);
    ctx.fpr[12] = float_at(rt, ctx.gpr[2] + 0x60u);
    call_here(rt, ctx, 0x08C45E40u);
    ctx.gpr[6] = ctx.gpr[3];
    ctx.gpr[4] = block30;
    ctx.gpr[5] = frame.at(0x1Cu);
    put(rt, frame.at(0x1Cu), ctx.gpr[2]);
    put(rt, frame.at(0x30u), ctx.gpr[2]);
    put(rt, frame.at(0x34u), ctx.gpr[3]);
    put(rt, frame.at(0x20u), ctx.gpr[3]);
    call_here(rt, ctx, 0x08C46718u);
    ctx.gpr[4] = block0c;
    ctx.gpr[5] = left + 0x5Cu;
    call_here(rt, ctx, 0x08C4AC84u);
    ctx.gpr[5] = ctx.gpr[2];
    ctx.gpr[6] = ctx.gpr[3];
    ctx.gpr[4] = block3c;
    put(rt, frame.at(0x30u), ctx.gpr[2]);
    put(rt, frame.at(0x34u), ctx.gpr[3]);
    put(rt, frame.at(0x14u), ctx.gpr[2]);
    put(rt, frame.at(0x18u), ctx.gpr[3]);
    call_here(rt, ctx, 0x08C4B5C8u);

    // right source: the same chain into the other vectors
    ctx.gpr[4] = block18;
    ctx.gpr[2] = word(rt, right + 0xD8u);
    ctx.fpr[12] = float_at(rt, ctx.gpr[2] + 0x60u);
    call_here(rt, ctx, 0x08C45E40u);
    ctx.gpr[6] = ctx.gpr[3];
    ctx.gpr[4] = block48;
    ctx.gpr[5] = frame.at(0x0Cu);
    put(rt, frame.at(0x0Cu), ctx.gpr[2]);
    put(rt, frame.at(0x30u), ctx.gpr[2]);
    put(rt, frame.at(0x34u), ctx.gpr[3]);
    put(rt, frame.at(0x10u), ctx.gpr[3]);
    call_here(rt, ctx, 0x08C46718u);
    ctx.gpr[4] = object + 0x24u;
    ctx.gpr[5] = right + 0x5Cu;
    call_here(rt, ctx, 0x08C4AC84u);
    ctx.gpr[5] = ctx.gpr[2];
    ctx.gpr[6] = ctx.gpr[3];
    ctx.gpr[4] = block54;
    put(rt, frame.at(0x30u), ctx.gpr[2]);
    put(rt, frame.at(0x34u), ctx.gpr[3]);
    put(rt, frame.at(0x04u), ctx.gpr[2]);
    put(rt, frame.at(0x08u), ctx.gpr[3]);
    call_here(rt, ctx, 0x08C4B5C8u);

    // the weight: 1.4, or 1.0 by the signed halfword +0xE6 of both sources
    ctx.gpr[4] = signed_half(rt, left + 0xE6u);
    ctx.gpr[3] = signed_half(rt, right + 0xE6u);
    const s32 left_h = static_cast<s32>(ctx.gpr[4]);
    const s32 right_h = static_cast<s32>(ctx.gpr[3]);
    ctx.gpr[2] = right_h < left_h ? 1u : 0u;
    const bool right_below_left = ctx.gpr[2] != 0u;
    ctx.gpr[2] = left_h < right_h ? 1u : 0u;
    if (!right_below_left) ctx.fpr[24] = 1.0f;
    ctx.fpr[23] = 1.4f;
    if (ctx.gpr[2] == 0u) ctx.fpr[23] = 1.0f;

    // the sums of 0x08BBBEC4 results (each delay slot reads the previous result, as the original does)
    ctx.gpr[4] = block30;
    ctx.gpr[5] = object;
    call_here(rt, ctx, 0x08BBBEC4u);
    ctx.gpr[5] = block0c;
    ctx.gpr[4] = block3c;
    ctx.fpr[20] = ctx.fpr[0];
    call_here(rt, ctx, 0x08BBBEC4u);
    ctx.gpr[4] = block48;
    ctx.gpr[5] = block18;
    ctx.fpr[22] = ctx.fpr[0];
    call_here(rt, ctx, 0x08BBBEC4u);
    ctx.fpr[21] = ctx.fpr[0];
    ctx.gpr[4] = block48 + 0x0Cu;
    ctx.gpr[5] = block18 + 0x0Cu;
    call_here(rt, ctx, 0x08BBBEC4u);
    ctx.fpr[21] = ctx.fpr[21] + ctx.fpr[0];
    ctx.fpr[20] = ctx.fpr[20] + ctx.fpr[22];
    ctx.fpr[22] = 1.0f;
    ctx.gpr[4] = block30;
    ctx.fpr[21] = psp_mul(ctx.fpr[23], ctx.fpr[21]);
    ctx.fpr[20] = psp_mul(ctx.fpr[24], ctx.fpr[20]);
    ctx.gpr[5] = frame.at(0u);
    ctx.fpr[20] = ctx.fpr[20] + ctx.fpr[21];
    ctx.fpr[22] = ctx.fpr[22] / ctx.fpr[20];

    // normalise: 0x08C4ACD0 gets the weight at frame +0 for each block
    put_float(rt, frame.at(0x0u), ctx.fpr[22]);
    call_here(rt, ctx, 0x08C4ACD0u);
    ctx.gpr[4] = block3c;
    ctx.gpr[5] = frame.at(0u);
    put_float(rt, frame.at(0x0u), ctx.fpr[22]);
    call_here(rt, ctx, 0x08C4ACD0u);
    ctx.gpr[4] = block48;
    ctx.gpr[5] = frame.at(0u);
    put_float(rt, frame.at(0x0u), ctx.fpr[22]);
    call_here(rt, ctx, 0x08C4ACD0u);
    ctx.gpr[4] = block54;
    ctx.gpr[5] = frame.at(0u);
    put_float(rt, frame.at(0x0u), ctx.fpr[22]);
    call_here(rt, ctx, 0x08C4ACD0u);

    // rescale the object's +0x64 by the weight, then 0x08B057F0 with the extra argument, twice
    ctx.gpr[5] = object;
    ctx.fpr[0] = float_at(rt, object + 0x64u);
    ctx.gpr[2] = word(rt, object + 0x6Cu);
    ctx.fpr[12] = float_at(rt, object + 0x60u);
    ctx.fpr[22] = psp_mul(ctx.fpr[22], ctx.fpr[0]);
    ctx.gpr[2] = (ctx.gpr[2] >> 12) & 0x3FFu;
    ctx.gpr[4] = ctx.gpr[2] << 5;
    ctx.gpr[2] = ctx.gpr[2] << 3;
    put_float(rt, object + 0x64u, ctx.fpr[22]);
    ctx.gpr[4] = ctx.gpr[4] - ctx.gpr[2];
    ctx.gpr[2] = word(rt, frame.at(0x40u));
    ctx.gpr[4] = ctx.gpr[4] + ctx.gpr[2];
    call_here(rt, ctx, 0x08B057F0u);
    ctx.gpr[2] = word(rt, object + 0x6Cu);
    ctx.fpr[12] = float_at(rt, object + 0x60u);
    ctx.gpr[5] = block18;
    ctx.gpr[2] = ctx.gpr[2] >> 22;
    ctx.gpr[4] = ctx.gpr[2] << 5;
    ctx.gpr[2] = ctx.gpr[2] << 3;
    ctx.gpr[4] = ctx.gpr[4] - ctx.gpr[2];
    ctx.gpr[2] = word(rt, frame.at(0x40u));
    ctx.gpr[4] = ctx.gpr[2] + ctx.gpr[4];
    call_here(rt, ctx, 0x08B057F0u);
}
// 0x08996A18 (a0 = out, a1 = src, f12 = t): blends src's pairs of floats through a tree of calls on frame blocks. Each leaf
// copies a pair from src (+0, +4, +8, +0xC, +0x10, +0x14, +0x18, +0x1C) into the frame and scales it by t or by 1 - t
// (0x08B4A560); each node adds two blocks into a new one (0x08B4AC0C). The root goes to out's first two floats, and v0 = out.
// f20 = 1 - t and f21 = t are kept across the calls, as the original does.
void func_08996A18(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    const u32 src = ctx.gpr[5];
    GuestFrame frame(ctx, 0xC0u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x90u}, {17u, 0x94u}, {18u, 0x98u}, {19u, 0x9Cu}, {20u, 0xA0u}, {21u, 0xA4u},
                                          {22u, 0xA8u}, {52u, 0xB0u}, {53u, 0xB4u}});
    put(rt, frame.at(0xACu), ctx.gpr[31]);
    float &inv = ctx.fpr[20];
    float &t = ctx.fpr[21];
    inv = 1.0f - ctx.fpr[12];
    t = ctx.fpr[12];
    ctx.gpr[22] = frame.at(0x20u);
    ctx.gpr[20] = out;
    ctx.gpr[16] = src;
    ctx.gpr[21] = src + 0x10u;
    ctx.gpr[17] = frame.at(0x50u);
    ctx.gpr[18] = src + 0x8u;
    ctx.gpr[19] = frame.at(0x40u);

    // leaf 1: src[0..1] at +0x58, scaled by 1 - t
    put_float(rt, frame.at(0x58u), float_at(rt, src));
    put_float(rt, frame.at(0x5Cu), float_at(rt, src + 0x4u));
    ctx.gpr[4] = frame.at(0x58u);
    ctx.fpr[12] = inv;
    call_here(rt, ctx, 0x08B4A560u);

    // leaf 2: src[8..0xC] at +0x50, scaled by t
    put_float(rt, frame.at(0x54u), float_at(rt, src + 0xCu));
    put_float(rt, frame.at(0x50u), float_at(rt, src + 0x8u));
    ctx.fpr[12] = t;
    ctx.gpr[4] = frame.at(0x50u);
    call_here(rt, ctx, 0x08B4A560u);

    // node 1: block +0x60 = leaf 1 (+ leaf 2 into it), via 0x08B4AC0C(dst, dst, leaf 2)
    put_float(rt, frame.at(0x60u), float_at(rt, frame.at(0x58u)));
    put_float(rt, frame.at(0x64u), float_at(rt, frame.at(0x5Cu)));
    ctx.gpr[4] = frame.at(0x60u);
    ctx.gpr[5] = frame.at(0x60u);
    ctx.gpr[6] = frame.at(0x50u);
    ctx.gpr[17] = frame.at(0x30u);
    call_here(rt, ctx, 0x08B4AC0Cu);

    // leaf 3: src[8..0xC] again at +0x48 (+0x4C), scaled by 1 - t
    put_float(rt, frame.at(0x4Cu), float_at(rt, src + 0xCu));
    put_float(rt, frame.at(0x48u), float_at(rt, src + 0x8u));
    ctx.gpr[18] = frame.at(0x10u);
    ctx.fpr[12] = inv;
    ctx.gpr[4] = frame.at(0x48u);
    call_here(rt, ctx, 0x08B4A560u);

    // leaf 4: src[0x10..0x14] at +0x40, scaled by t
    put_float(rt, frame.at(0x40u), float_at(rt, src + 0x10u));
    put_float(rt, frame.at(0x44u), float_at(rt, src + 0x14u));
    ctx.fpr[12] = t;
    ctx.gpr[4] = frame.at(0x40u);
    call_here(rt, ctx, 0x08B4A560u);

    // node 2: block +0x68 = leaf 3 + leaf 4
    put_float(rt, frame.at(0x68u), float_at(rt, frame.at(0x48u)));
    put_float(rt, frame.at(0x6Cu), float_at(rt, frame.at(0x4Cu)));
    ctx.gpr[4] = frame.at(0x68u);
    ctx.gpr[5] = frame.at(0x68u);
    ctx.gpr[6] = frame.at(0x40u);
    call_here(rt, ctx, 0x08B4AC0Cu);

    // leaf 5: src[0x14..0x10] at +0x38, scaled by 1 - t
    put_float(rt, frame.at(0x3Cu), float_at(rt, src + 0x14u));
    put_float(rt, frame.at(0x38u), float_at(rt, src + 0x10u));
    ctx.fpr[12] = inv;
    ctx.gpr[4] = frame.at(0x38u);
    call_here(rt, ctx, 0x08B4A560u);

    // leaf 6: src[0x18..0x1C] at +0x30, scaled by t
    put_float(rt, frame.at(0x34u), float_at(rt, src + 0x1Cu));
    put_float(rt, frame.at(0x30u), float_at(rt, src + 0x18u));
    ctx.fpr[12] = t;
    ctx.gpr[4] = ctx.gpr[17];
    call_here(rt, ctx, 0x08B4A560u);

    // node 3: block +0x70 = leaf 5 + leaf 6
    put_float(rt, frame.at(0x70u), float_at(rt, frame.at(0x38u)));
    put_float(rt, frame.at(0x74u), float_at(rt, frame.at(0x3Cu)));
    ctx.gpr[4] = frame.at(0x70u);
    ctx.gpr[5] = frame.at(0x70u);
    ctx.gpr[6] = ctx.gpr[17];
    call_here(rt, ctx, 0x08B4AC0Cu);

    // leaf 7: block +0x60 (node 1) at +0x28, scaled by 1 - t
    put_float(rt, frame.at(0x28u), float_at(rt, frame.at(0x60u)));
    put_float(rt, frame.at(0x2Cu), float_at(rt, frame.at(0x64u)));
    ctx.fpr[12] = inv;
    ctx.gpr[4] = frame.at(0x28u);
    call_here(rt, ctx, 0x08B4A560u);

    // leaf 8: node 2 at +0x20, scaled by t
    put_float(rt, frame.at(0x20u), float_at(rt, frame.at(0x68u)));
    put_float(rt, frame.at(0x24u), float_at(rt, frame.at(0x6Cu)));
    ctx.fpr[12] = t;
    ctx.gpr[4] = ctx.gpr[22];
    call_here(rt, ctx, 0x08B4A560u);

    // node 4: block +0x78 = leaf 7 + leaf 8
    put_float(rt, frame.at(0x78u), float_at(rt, frame.at(0x28u)));
    put_float(rt, frame.at(0x7Cu), float_at(rt, frame.at(0x2Cu)));
    ctx.gpr[4] = frame.at(0x78u);
    ctx.gpr[5] = frame.at(0x78u);
    ctx.gpr[6] = ctx.gpr[22];
    call_here(rt, ctx, 0x08B4AC0Cu);

    // leaf 9: node 2 at +0x18, scaled by 1 - t
    put_float(rt, frame.at(0x18u), float_at(rt, frame.at(0x68u)));
    put_float(rt, frame.at(0x1Cu), float_at(rt, frame.at(0x6Cu)));
    ctx.fpr[12] = inv;
    ctx.gpr[4] = frame.at(0x18u);
    call_here(rt, ctx, 0x08B4A560u);

    // leaf 10: node 3 at +0x10, scaled by t
    put_float(rt, frame.at(0x10u), float_at(rt, frame.at(0x70u)));
    put_float(rt, frame.at(0x14u), float_at(rt, frame.at(0x74u)));
    ctx.fpr[12] = t;
    ctx.gpr[4] = ctx.gpr[18];
    call_here(rt, ctx, 0x08B4A560u);

    // node 5: block +0x80 = leaf 9 + leaf 10
    put_float(rt, frame.at(0x80u), float_at(rt, frame.at(0x18u)));
    put_float(rt, frame.at(0x84u), float_at(rt, frame.at(0x1Cu)));
    ctx.gpr[4] = frame.at(0x80u);
    ctx.gpr[5] = frame.at(0x80u);
    ctx.gpr[6] = ctx.gpr[18];
    call_here(rt, ctx, 0x08B4AC0Cu);

    // leaf 11: node 4 at +0x08, scaled by 1 - t
    put_float(rt, frame.at(0x08u), float_at(rt, frame.at(0x78u)));
    put_float(rt, frame.at(0x0Cu), float_at(rt, frame.at(0x7Cu)));
    ctx.fpr[12] = inv;
    ctx.gpr[4] = frame.at(0x08u);
    call_here(rt, ctx, 0x08B4A560u);

    // leaf 12: node 5 at +0x00, scaled by t
    put_float(rt, frame.at(0x00u), float_at(rt, frame.at(0x80u)));
    put_float(rt, frame.at(0x04u), float_at(rt, frame.at(0x84u)));
    ctx.fpr[12] = t;
    ctx.gpr[4] = frame.at(0x00u);
    call_here(rt, ctx, 0x08B4A560u);

    // root: out = leaf 11 + leaf 12
    put_float(rt, out, float_at(rt, frame.at(0x08u)));
    put_float(rt, out + 0x4u, float_at(rt, frame.at(0x0Cu)));
    ctx.gpr[4] = out;
    ctx.gpr[5] = out;
    ctx.gpr[6] = frame.at(0x00u);
    call_here(rt, ctx, 0x08B4AC0Cu);
    ctx.gpr[2] = out;
}
// 0x08B063FC (a0 = object, a1..a3 and t0 = arguments, f12 / f13 = floats): fills the object's three sub-blocks (+0x0, +0x70,
// +0xE0; each with a 0x08B05F9C pass and a packed word at +0x6C). It calls 0x08BAC270, 0x08C4AC98 and 0x08BAC428 to set up
// the first sources, then 0x08BAE264 / 0x08BAE2B0 for each block, 0x08B05F9C with the floats from the argument block
// (+0x34 / +0x38 / +0x3C), and 0x08B062BC, which packs the word at +0x6C from t0 and the constants 0xFFF / 0x3FF. Returns v0 = 3.
void func_08B063FC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const u32 arg1 = ctx.gpr[5];
    const u32 arg2 = ctx.gpr[6];
    const u32 arg3 = ctx.gpr[7];
    const u32 arg4 = ctx.gpr[8];
    GuestFrame frame(ctx, 0x90u);
    SavedRegisters saved(rt, ctx, frame, {{23u, 0x6Cu}, {22u, 0x68u}, {16u, 0x50u}, {30u, 0x70u}, {21u, 0x64u}, {20u, 0x60u},
                                          {19u, 0x5Cu}, {18u, 0x58u}, {17u, 0x54u}, {55u, 0x8Cu}, {54u, 0x88u}, {53u, 0x84u},
                                          {52u, 0x80u}});
    put(rt, frame.at(0x74u), ctx.gpr[31]);
    const u32 block70 = object + 0x70u;
    const u32 blockE0 = object + 0xE0u;
    const u32 arg2c = arg2 + 0xCu;
    ctx.gpr[23] = arg1;
    ctx.gpr[22] = arg2c;
    ctx.gpr[16] = object;
    ctx.gpr[30] = arg4;
    ctx.gpr[21] = arg2;
    ctx.gpr[19] = arg3;
    ctx.gpr[20] = frame.at(0x34u);
    ctx.gpr[18] = blockE0;
    ctx.gpr[17] = block70;
    ctx.fpr[23] = ctx.fpr[13];
    ctx.fpr[22] = ctx.fpr[12];
    ctx.fpr[21] = std::bit_cast<float>(0xFF7FFFFFu);

    // first sources: 0x08BAC270 on (arg2 + 0x18, arg3 + 0x20), then 0x08C4AC98 on the frame
    ctx.gpr[4] = arg2 + 0x18u;
    ctx.gpr[5] = arg3 + 0x20u;
    call_here(rt, ctx, 0x08BAC270u);
    ctx.gpr[4] = frame.at(0x18u);
    ctx.gpr[5] = arg2c;
    put(rt, frame.at(0x18u), ctx.gpr[2]);
    ctx.fpr[20] = 1.0f;
    put(rt, frame.at(0x1Cu), ctx.gpr[3]);
    put(rt, frame.at(0x40u), ctx.gpr[2]);
    put(rt, frame.at(0x44u), ctx.gpr[3]);
    call_here(rt, ctx, 0x08C4AC98u);
    ctx.gpr[4] = ctx.gpr[20];
    put(rt, frame.at(0x24u), ctx.gpr[3]);
    put(rt, frame.at(0x40u), ctx.gpr[2]);
    put(rt, frame.at(0x44u), ctx.gpr[3]);
    put(rt, frame.at(0x20u), ctx.gpr[2]);
    ctx.gpr[6] = word(rt, ctx.gpr[2] + 0x4u);
    ctx.gpr[5] = word(rt, ctx.gpr[2] + 0x0u);
    call_here(rt, ctx, 0x08BAC428u);
    ctx.gpr[6] = word(rt, frame.at(0x24u));
    ctx.gpr[5] = ctx.gpr[20];
    ctx.gpr[4] = frame.at(0x28u);
    call_here(rt, ctx, 0x08BAC428u);

    // block +0: a pair of 0x08BAE264 / 0x08BAE2B0, then the 0x08B05F9C pass and the packed word
    ctx.gpr[4] = ctx.gpr[22];
    ctx.gpr[5] = object;
    put_float(rt, object, ctx.fpr[20]);
    put(rt, object + 0x8u, 0u);
    put(rt, object + 0x4u, 0u);
    call_here(rt, ctx, 0x08BAE264u);
    ctx.gpr[6] = ctx.gpr[3];
    ctx.gpr[5] = ctx.gpr[2];
    ctx.gpr[4] = object + 0xCu;
    put(rt, frame.at(0x40u), ctx.gpr[2]);
    put(rt, frame.at(0x44u), ctx.gpr[3]);
    put(rt, frame.at(0x10u), ctx.gpr[2]);
    put(rt, frame.at(0x14u), ctx.gpr[3]);
    call_here(rt, ctx, 0x08BAE2B0u);
    ctx.fpr[12] = ctx.fpr[22];
    ctx.fpr[13] = ctx.fpr[23];
    const float sample0 = float_at(rt, arg2 + 0x34u);
    ctx.fpr[0] = sample0;
    ctx.fpr[14] = float_at(rt, frame.at(0x28u));
    ctx.gpr[4] = object;
    put_float(rt, object + 0x68u, ctx.fpr[21]);
    ctx.gpr[5] = arg3;
    put_float(rt, object + 0x60u, sample0);
    call_here(rt, ctx, 0x08B05F9Cu);
    ctx.gpr[3] = 0xFFFu;
    ctx.gpr[2] = word(rt, object + 0x6Cu);
    put_float(rt, object + 0x64u, ctx.fpr[0]);
    ctx.gpr[6] = arg1;
    ctx.gpr[2] = (ctx.gpr[2] & ~0xFFFu) | (ctx.gpr[3] & 0xFFFu);
    ctx.gpr[2] = (ctx.gpr[2] & ~0x3FF000u) | ((arg4 << 12) & 0x3FF000u);
    ctx.gpr[3] = 0x3FFu;
    ctx.gpr[2] = (ctx.gpr[2] & ~0xFFC00000u) | ((ctx.gpr[3] << 22) & 0xFFC00000u);
    ctx.gpr[4] = object;
    put(rt, object + 0x6Cu, ctx.gpr[2]);
    ctx.gpr[5] = arg3;
    call_here(rt, ctx, 0x08B062BCu);

    // block +0x70: the same steps on the second sub-block (its sample is +0x38 of the argument block)
    put_float(rt, block70 + 0x4u, ctx.fpr[20]);
    ctx.gpr[4] = ctx.gpr[22];
    ctx.gpr[5] = block70;
    put(rt, block70 + 0x8u, 0u);
    put(rt, object + 0x70u, 0u);
    call_here(rt, ctx, 0x08BAE264u);
    ctx.gpr[6] = ctx.gpr[3];
    ctx.gpr[5] = ctx.gpr[2];
    ctx.gpr[4] = block70 + 0xCu;
    put(rt, frame.at(0x40u), ctx.gpr[2]);
    put(rt, frame.at(0x44u), ctx.gpr[3]);
    put(rt, frame.at(0x8u), ctx.gpr[2]);
    put(rt, frame.at(0xCu), ctx.gpr[3]);
    call_here(rt, ctx, 0x08BAE2B0u);
    ctx.fpr[12] = ctx.fpr[22];
    ctx.fpr[13] = ctx.fpr[23];
    const float sample1 = float_at(rt, arg2 + 0x38u);
    ctx.fpr[0] = sample1;
    ctx.fpr[14] = float_at(rt, frame.at(0x2Cu));
    ctx.gpr[4] = block70;
    put_float(rt, block70 + 0x68u, ctx.fpr[21]);
    ctx.gpr[5] = arg3;
    put_float(rt, block70 + 0x60u, sample1);
    call_here(rt, ctx, 0x08B05F9Cu);
    ctx.gpr[3] = 0xFFFu;
    ctx.gpr[2] = word(rt, block70 + 0x6Cu);
    put_float(rt, block70 + 0x64u, ctx.fpr[0]);
    ctx.gpr[6] = arg1;
    ctx.gpr[2] = (ctx.gpr[2] & ~0xFFFu) | (ctx.gpr[3] & 0xFFFu);
    ctx.gpr[2] = (ctx.gpr[2] & ~0x3FF000u) | ((arg4 << 12) & 0x3FF000u);
    ctx.gpr[3] = 0x3FFu;
    ctx.gpr[2] = (ctx.gpr[2] & ~0xFFC00000u) | ((ctx.gpr[3] << 22) & 0xFFC00000u);
    ctx.gpr[4] = block70;
    put(rt, block70 + 0x6Cu, ctx.gpr[2]);
    ctx.gpr[5] = arg3;
    call_here(rt, ctx, 0x08B062BCu);

    // block +0xE0: the same steps on the third sub-block (sample +0x3C, frame +0x30)
    put_float(rt, blockE0 + 0x8u, ctx.fpr[20]);
    ctx.gpr[4] = ctx.gpr[22];
    ctx.gpr[5] = blockE0;
    put(rt, blockE0 + 0x4u, 0u);
    put(rt, object + 0xE0u, 0u);
    call_here(rt, ctx, 0x08BAE264u);
    ctx.gpr[6] = ctx.gpr[3];
    ctx.gpr[5] = ctx.gpr[2];
    ctx.gpr[4] = object + 0xECu;
    put(rt, frame.at(0x40u), ctx.gpr[2]);
    put(rt, frame.at(0x44u), ctx.gpr[3]);
    put(rt, frame.at(0x0u), ctx.gpr[2]);
    put(rt, frame.at(0x4u), ctx.gpr[3]);
    call_here(rt, ctx, 0x08BAE2B0u);
    ctx.fpr[12] = ctx.fpr[22];
    ctx.fpr[13] = ctx.fpr[23];
    const float sample2 = float_at(rt, arg2 + 0x3Cu);
    ctx.fpr[0] = sample2;
    ctx.fpr[14] = float_at(rt, frame.at(0x30u));
    ctx.gpr[4] = blockE0;
    ctx.gpr[5] = arg3;
    put_float(rt, blockE0 + 0x68u, ctx.fpr[21]);
    put_float(rt, blockE0 + 0x60u, sample2);
    call_here(rt, ctx, 0x08B05F9Cu);
    ctx.gpr[3] = 0xFFFu;
    ctx.gpr[2] = word(rt, blockE0 + 0x6Cu);
    ctx.gpr[4] = blockE0;
    put_float(rt, blockE0 + 0x64u, ctx.fpr[0]);
    ctx.gpr[2] = (ctx.gpr[2] & ~0xFFFu) | (ctx.gpr[3] & 0xFFFu);
    ctx.gpr[2] = (ctx.gpr[2] & ~0x3FF000u) | ((arg4 << 12) & 0x3FF000u);
    ctx.gpr[3] = 0x3FFu;
    ctx.gpr[2] = (ctx.gpr[2] & ~0xFFC00000u) | ((ctx.gpr[3] << 22) & 0xFFC00000u);
    put(rt, blockE0 + 0x6Cu, ctx.gpr[2]);
    ctx.gpr[6] = arg1;
    ctx.gpr[5] = arg3;
    call_here(rt, ctx, 0x08B062BCu);

    ctx.gpr[2] = 3u;
}
void func_08B066B8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x90u); put(rt, frame.at(0x74u), G[31]); put(rt, frame.at(0x70u), G[30]); put(rt, frame.at(0x6Cu), G[23]); put(rt, frame.at(0x68u), G[22]); put(rt, frame.at(0x64u), G[21]); put(rt, frame.at(0x60u), G[20]); put(rt, frame.at(0x5Cu), G[19]); put(rt, frame.at(0x58u), G[18]); put(rt, frame.at(0x54u), G[17]); put(rt, frame.at(0x50u), G[16]); auto &F = ctx.fpr; G[30] = G[6]; G[23] = G[4]; G[22] = G[7]; G[21] = G[30] + 0xCu; put_float(rt, frame.at(0x84u), F[21]); F[21] = F[13]; put_float(rt, frame.at(0x80u), F[20]); F[20] = F[12]; G[2] = word(rt, G[6] + 0x0u); G[3] = word(rt, G[6] + 0x4u); G[6] = word(rt, G[6] + 0x8u); put(rt, G[4] + 0x0u, G[2]); put(rt, G[4] + 0x4u, G[3]); G[4] = G[21]; put(rt, frame.at(0x44u), G[5]); G[5] = G[30]; put(rt, G[23] + 0x8u, G[6]); put(rt, frame.at(0x48u), G[8]); put(rt, frame.at(0x4Cu), G[9]); call_here(rt, ctx, 0x08BAE264u); G[5] = G[2]; G[6] = G[3]; G[4] = G[23] + 0xCu; put(rt, frame.at(0x30u), G[2]); put(rt, frame.at(0x34u), G[3]); put(rt, frame.at(0x10u), G[2]); put(rt, frame.at(0x14u), G[3]); call_here(rt, ctx, 0x08BAE2B0u); F[13] = F[21]; F[0] = float_at(rt, G[30] + 0x34u); F[12] = F[20]; G[4] = G[23]; G[5] = G[30]; G[6] = G[22]; put(rt, G[23] + 0x68u, 0u); put_float(rt, G[23] + 0x60u, F[0]); call_here(rt, ctx, 0x08B0603Cu); G[3] = 0xFFFu; G[2] = word(rt, G[23] + 0x6Cu); put_float(rt, G[23] + 0x64u, F[0]); G[4] = G[23]; G[2] = (G[2] & ~0xFFFu) | ((G[3] << 0) & 0xFFFu); G[3] = word(rt, frame.at(0x48u)); G[5] = G[22]; G[2] = (G[2] & ~0x3FF000u) | ((G[3] << 12) & 0x3FF000u); G[3] = 0x3FFu; G[2] = (G[2] & ~0xFFC00000u) | ((G[3] << 22) & 0xFFC00000u); put(rt, G[23] + 0x6Cu, G[2]); G[6] = word(rt, frame.at(0x44u)); call_here(rt, ctx, 0x08B062BCu); F[21] = float_at(rt, G[30] + 0x28u); F[0] = std::bit_cast<float>(0u); ctx.set_fpu_condition(F[21] == F[0]); { const bool tk = ctx.fpu_condition(); G[2] = 0x1u; if (!tk) { G[17] = frame.at(0x18u); G[5] = G[17]; G[6] = frame.at(0x24u); G[4] = G[30]; call_here(rt, ctx, 0x08B0562Cu); G[2] = word(rt, frame.at(0x18u)); G[6] = word(rt, frame.at(0x20u)); G[3] = word(rt, frame.at(0x1Cu)); G[16] = G[23] + 0x70u; put(rt, G[23] + 0x70u, G[2]); G[2] = G[22] + 0x38u; G[5] = G[17]; G[4] = G[21]; put(rt, G[16] + 0x4u, G[3]); G[18] = G[23] + 0x7Cu; G[20] = G[22] + 0x50u; put(rt, frame.at(0x40u), G[2]); G[17] = G[23] + 0xE0u; G[19] = G[23] + 0xECu; put(rt, G[16] + 0x8u, G[6]); call_here(rt, ctx, 0x08BAE264u); G[6] = G[3]; G[5] = G[2]; G[4] = G[18]; put(rt, frame.at(0x30u), G[2]); put(rt, frame.at(0x34u), G[3]); put(rt, frame.at(0x8u), G[2]); put(rt, frame.at(0xCu), G[3]); call_here(rt, ctx, 0x08BAE2B0u); G[4] = G[16]; F[0] = float_at(rt, G[30] + 0x38u); put_float(rt, G[16] + 0x68u, F[21]); G[5] = word(rt, frame.at(0x40u)); put_float(rt, G[16] + 0x60u, F[0]); call_here(rt, ctx, 0x08BBBEC4u); F[20] = F[0]; G[4] = G[18]; G[5] = G[20]; call_here(rt, ctx, 0x08BBBEC4u); G[3] = word(rt, frame.at(0x4Cu)); G[2] = word(rt, G[16] + 0x6Cu); F[20] = F[20] + F[0]; G[4] = G[16]; G[2] = (G[2] & ~0xFFFu) | ((G[3] << 0) & 0xFFFu); G[3] = word(rt, frame.at(0x48u)); put_float(rt, G[16] + 0x64u, F[20]); G[5] = G[22]; G[2] = (G[2] & ~0x3FF000u) | ((G[3] << 12) & 0x3FF000u); G[6] = word(rt, frame.at(0x44u)); G[3] = 0x3FFu; G[2] = (G[2] & ~0xFFC00000u) | ((G[3] << 22) & 0xFFC00000u); put(rt, G[16] + 0x6Cu, G[2]); call_here(rt, ctx, 0x08B062BCu); G[4] = G[21]; G[6] = word(rt, frame.at(0x2Cu)); G[3] = word(rt, frame.at(0x28u)); G[2] = word(rt, frame.at(0x24u)); G[5] = frame.at(0x24u); put(rt, G[23] + 0xE0u, G[2]); put(rt, G[17] + 0x8u, G[6]); put(rt, G[17] + 0x4u, G[3]); call_here(rt, ctx, 0x08BAE264u); G[6] = G[3]; G[5] = G[2]; G[4] = G[19]; put(rt, frame.at(0x30u), G[2]); put(rt, frame.at(0x34u), G[3]); put(rt, frame.at(0x0u), G[2]); put(rt, frame.at(0x4u), G[3]); call_here(rt, ctx, 0x08BAE2B0u); G[4] = G[17]; F[0] = float_at(rt, G[30] + 0x3Cu); G[5] = word(rt, frame.at(0x40u)); put_float(rt, G[17] + 0x68u, F[21]); put_float(rt, G[17] + 0x60u, F[0]); call_here(rt, ctx, 0x08BBBEC4u); F[20] = F[0]; G[4] = G[19]; G[5] = G[20]; call_here(rt, ctx, 0x08BBBEC4u); G[3] = word(rt, frame.at(0x4Cu)); G[2] = word(rt, G[17] + 0x6Cu); F[20] = F[20] + F[0]; G[4] = G[17]; G[2] = (G[2] & ~0xFFFu) | ((G[3] << 0) & 0xFFFu); G[3] = word(rt, frame.at(0x48u)); put_float(rt, G[17] + 0x64u, F[20]); G[5] = G[22]; G[2] = (G[2] & ~0x3FF000u) | ((G[3] << 12) & 0x3FF000u); G[6] = word(rt, frame.at(0x44u)); G[3] = 0x3FFu; G[2] = (G[2] & ~0xFFC00000u) | ((G[3] << 22) & 0xFFC00000u); put(rt, G[17] + 0x6Cu, G[2]); call_here(rt, ctx, 0x08B062BCu); G[2] = 0x3u; } } F[21] = float_at(rt, frame.at(0x84u)); F[20] = float_at(rt, frame.at(0x80u));  G[30] = word(rt, frame.at(0x70u)); G[23] = word(rt, frame.at(0x6Cu)); G[22] = word(rt, frame.at(0x68u)); G[21] = word(rt, frame.at(0x64u)); G[20] = word(rt, frame.at(0x60u)); G[19] = word(rt, frame.at(0x5Cu)); G[18] = word(rt, frame.at(0x58u)); G[17] = word(rt, frame.at(0x54u)); G[16] = word(rt, frame.at(0x50u)); }  } }
void func_089164E8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x100u); put(rt, frame.at(0xECu), G[31]); put(rt, frame.at(0xE8u), G[22]); put(rt, frame.at(0xE4u), G[21]); put(rt, frame.at(0xE0u), G[20]); put(rt, frame.at(0xDCu), G[19]); put(rt, frame.at(0xD8u), G[18]); put(rt, frame.at(0xD4u), G[17]); put(rt, frame.at(0xD0u), G[16]); auto &F = ctx.fpr; G[6] = 0x6u; G[22] = frame.at(0x90u); G[18] = frame.at(0x48u); G[17] = G[5]; G[19] = G[17] + 0x10u; G[16] = G[4]; G[20] = G[17] + 0x20u; put_float(rt, frame.at(0xF4u), F[21]); F[21] = F[12]; G[21] = G[17] + 0x30u; put_float(rt, frame.at(0xF0u), F[20]); G[1] = 0x3F800000u; F[20] = std::bit_cast<float>(G[1]); G[5] = word(rt, G[4] + 0x4u); G[4] = frame.at(0xCu); call_here(rt, ctx, 0x088D32E0u); F[0] = float_at(rt, frame.at(0xCu)); G[5] = word(rt, G[16] + 0x4u); F[12] = F[21] + F[20]; put_float(rt, frame.at(0x28u), F[0]); G[4] = frame.at(0u); G[6] = 0x6u; F[0] = float_at(rt, frame.at(0x10u)); put_float(rt, frame.at(0x34u), F[20]); G[16] = frame.at(0x58u); put_float(rt, frame.at(0x2Cu), F[0]); F[0] = float_at(rt, frame.at(0x14u)); put_float(rt, frame.at(0x30u), F[0]); call_here(rt, ctx, 0x088D32E0u); G[4] = frame.at(0x18u); F[0] = float_at(rt, frame.at(0x28u)); F[2] = float_at(rt, frame.at(0x0u)); F[3] = float_at(rt, frame.at(0x4u)); F[4] = float_at(rt, frame.at(0x8u)); F[1] = float_at(rt, frame.at(0x2Cu)); put_float(rt, frame.at(0x18u), F[0]); G[5] = G[4]; G[6] = frame.at(0x38u); F[0] = float_at(rt, frame.at(0x30u)); put_float(rt, frame.at(0x38u), F[2]); put_float(rt, frame.at(0x3Cu), F[3]); put_float(rt, frame.at(0x40u), F[4]); put_float(rt, frame.at(0xCu), F[2]); put_float(rt, frame.at(0x10u), F[3]); put_float(rt, frame.at(0x14u), F[4]); put_float(rt, frame.at(0x1Cu), F[1]); put_float(rt, frame.at(0x20u), F[0]); put_float(rt, frame.at(0x5Cu), F[20]); put_float(rt, frame.at(0x34u), F[20]); put_float(rt, frame.at(0x44u), F[20]); put_float(rt, frame.at(0x24u), F[20]); put(rt, frame.at(0x58u), 0u); put(rt, frame.at(0x60u), 0u); put(rt, frame.at(0x64u), 0u); call_here(rt, ctx, 0x08B4A8D4u); G[4] = G[18]; F[0] = float_at(rt, frame.at(0x18u)); F[1] = float_at(rt, frame.at(0x1Cu)); put_float(rt, frame.at(0x34u), F[20]); put_float(rt, frame.at(0x48u), F[0]); F[0] = float_at(rt, frame.at(0x20u)); put_float(rt, frame.at(0x4Cu), F[1]); put_float(rt, frame.at(0x50u), F[0]); put(rt, frame.at(0x54u), 0u); call_here(rt, ctx, 0x08B4A744u); F[0] = std::sqrt(F[0]); G[4] = G[18]; F[12] = F[20] / F[0]; call_here(rt, ctx, 0x08B4A6A0u); G[4] = G[16]; put(rt, frame.at(0x64u), 0u); call_here(rt, ctx, 0x08B4A744u); F[0] = std::sqrt(F[0]); G[4] = G[16]; F[12] = F[20] / F[0]; call_here(rt, ctx, 0x08B4A6A0u); G[5] = G[16]; G[6] = G[18]; G[4] = frame.at(0x78u); call_here(rt, ctx, 0x08B4A82Cu); F[0] = float_at(rt, frame.at(0x58u)); F[1] = float_at(rt, frame.at(0x5Cu)); F[2] = std::bit_cast<float>(0u); put_float(rt, frame.at(0xA0u), F[0]); G[1] = 0x3F000000u; F[9] = std::bit_cast<float>(G[1]); G[1] = 0x3E4C0000u; G[1] = G[1] | 0xCCCDu; F[6] = std::bit_cast<float>(G[1]); F[0] = float_at(rt, frame.at(0x60u)); put_float(rt, frame.at(0xA4u), F[1]); G[1] = 0xBF000000u; F[7] = std::bit_cast<float>(G[1]); G[1] = 0x3F990000u; G[1] = G[1] | 0x999Au; F[8] = std::bit_cast<float>(G[1]); put_float(rt, frame.at(0xA8u), F[0]); G[4] = G[17]; G[5] = G[22]; F[0] = float_at(rt, frame.at(0x48u)); F[1] = float_at(rt, frame.at(0x64u)); F[3] = float_at(rt, frame.at(0x78u)); put_float(rt, frame.at(0xB0u), F[0]); G[6] = G[17]; F[0] = float_at(rt, frame.at(0x50u)); put_float(rt, frame.at(0xACu), F[1]); put_float(rt, frame.at(0xB8u), F[0]); F[1] = float_at(rt, frame.at(0x4Cu)); F[0] = float_at(rt, frame.at(0x28u)); F[4] = float_at(rt, frame.at(0x7Cu)); put_float(rt, frame.at(0xB4u), F[1]); put_float(rt, frame.at(0xC0u), F[0]); F[1] = float_at(rt, frame.at(0x54u)); F[0] = float_at(rt, frame.at(0x30u)); F[5] = float_at(rt, frame.at(0x80u)); put_float(rt, frame.at(0xBCu), F[1]); put_float(rt, frame.at(0xC8u), F[0]); F[1] = float_at(rt, frame.at(0x2Cu)); F[0] = float_at(rt, frame.at(0x34u)); put_float(rt, frame.at(0x90u), F[3]); put_float(rt, frame.at(0x94u), F[4]); put_float(rt, frame.at(0x98u), F[5]); put_float(rt, frame.at(0xC4u), F[1]); put_float(rt, frame.at(0x68u), F[3]); put_float(rt, frame.at(0x6Cu), F[4]); put_float(rt, frame.at(0x70u), F[5]); put_float(rt, frame.at(0x9Cu), F[2]); put_float(rt, frame.at(0x74u), F[2]); put_float(rt, frame.at(0xCCu), F[0]); put_float(rt, G[17] + 0x0u, F[9]); put_float(rt, G[17] + 0x4u, F[6]); put_float(rt, G[17] + 0x8u, F[2]); put_float(rt, G[17] + 0x10u, F[7]); put_float(rt, G[17] + 0xCu, F[20]); put_float(rt, G[19] + 0x4u, F[6]); put_float(rt, G[19] + 0x8u, F[2]); put_float(rt, G[19] + 0xCu, F[20]); put_float(rt, G[17] + 0x20u, F[7]); put_float(rt, G[20] + 0x4u, F[8]); put_float(rt, G[20] + 0x8u, F[2]); put_float(rt, G[20] + 0xCu, F[20]); put_float(rt, G[17] + 0x30u, F[9]); put_float(rt, G[21] + 0x4u, F[8]); put_float(rt, G[21] + 0x8u, F[2]); put_float(rt, G[21] + 0xCu, F[20]); call_here(rt, ctx, 0x08B4A774u); G[4] = G[19]; G[5] = G[22]; G[6] = G[19]; call_here(rt, ctx, 0x08B4A774u); G[4] = G[20]; G[5] = G[22]; G[6] = G[20]; call_here(rt, ctx, 0x08B4A774u); G[4] = G[21]; G[5] = G[22]; G[6] = G[21]; call_here(rt, ctx, 0x08B4A774u); F[21] = float_at(rt, frame.at(0xF4u)); F[20] = float_at(rt, frame.at(0xF0u));  G[22] = word(rt, frame.at(0xE8u)); G[21] = word(rt, frame.at(0xE4u)); G[20] = word(rt, frame.at(0xE0u)); G[19] = word(rt, frame.at(0xDCu)); G[18] = word(rt, frame.at(0xD8u)); G[17] = word(rt, frame.at(0xD4u)); G[16] = word(rt, frame.at(0xD0u)); }  } }
// 0x088A2CD4 (a0 = self, a1 = count): stores count at self+0x14 and clears self+0x1C. Then each list of the object is allocated
// (0x08B6461C) the first time it is empty, in this order: +0x4C (1680 bytes per count), +0x8 (a 16-byte header with the count at
// +0xC, then count entries of 0x430 bytes each set up by 0x088A4D18), +0x60 (a count word, then 0x14-byte entries set by
// 0x0892BF64), +0x20 (count words cleared), +0xC (count bytes cleared), +0x10 (count halfwords set to -1), +0x44 (an 8-byte object
// from 0x088AFAF0, flag byte +0x40 = 1), +0x50 (a 0x24-byte object from 0x088AFA88, its vtable +8 and 0x088AF2A4), +0x3C (a 0x10-byte
// object from 0x088A2BF8) and +0x54 (a 0x3EC-byte object from 0x0894CCC4, then 0x0894CD28 and the word +0x3C stored at +0x1C).
void func_088A2CD4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 count = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x14u}, {20u, 0x10u}, {19u, 0xCu}, {18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}});
    ctx.gpr[17] = self;
    put(rt, self + 0x14u, count);
    put(rt, self + 0x1Cu, 0u);
    // +0x4C: 1680 bytes per count.
    if (word(rt, self + 0x4Cu) == 0u) {
        const u32 records = call_set(rt, ctx, 0x08B6461Cu, {count * 1680u});
        put(rt, self + 0x4Cu, records);
    }
    // +0x8: a 16-byte header (count at +0xC) and count entries of 0x430 bytes, each set up by 0x088A4D18.
    if (word(rt, self + 0x8u) == 0u) {
        const u32 n = word(rt, self + 0x14u);
        ctx.gpr[19] = n;
        const u32 header = call_set(rt, ctx, 0x08B6461Cu, {n * 1072u + 0x10u});
        put(rt, header + 0xCu, n);
        const u32 entries = header + 0x10u;
        ctx.gpr[20] = entries;
        if (n != 0u) {
            ctx.gpr[16] = entries;
            ctx.gpr[18] = 0u;
            do {
                ctx.gpr[4] = ctx.gpr[16];
                ctx.gpr[18] = ctx.gpr[18] + 1u;
                call_here(rt, ctx, 0x088A4D18u);
                ctx.gpr[16] = ctx.gpr[16] + 0x430u;
            } while (ctx.gpr[18] != n);
        }
        put(rt, self + 0x8u, entries);
    }
    // +0x60: a count word, then count entries of 0x14 bytes, each set up by 0x0892BF64.
    if (word(rt, self + 0x60u) == 0u) {
        const u32 n = word(rt, self + 0x14u);
        ctx.gpr[19] = n;
        const u32 header = call_set(rt, ctx, 0x08B6461Cu, {n * 20u + 4u});
        put(rt, header, n);
        const u32 entries = header + 4u;
        ctx.gpr[20] = entries;
        if (n != 0u) {
            ctx.gpr[16] = entries;
            ctx.gpr[18] = 0u;
            do {
                ctx.gpr[4] = ctx.gpr[16];
                ctx.gpr[18] = ctx.gpr[18] + 1u;
                call_here(rt, ctx, 0x0892BF64u);
                ctx.gpr[16] = ctx.gpr[16] + 0x14u;
            } while (ctx.gpr[18] != n);
        }
        put(rt, self + 0x60u, entries);
    }
    // +0x20: count words, all cleared.
    if (word(rt, self + 0x20u) == 0u) {
        const u32 words = call_set(rt, ctx, 0x08B6461Cu, {word(rt, self + 0x14u) << 2});
        ctx.gpr[3] = word(rt, self + 0x14u);
        put(rt, self + 0x20u, words);
        const s32 n = static_cast<s32>(ctx.gpr[3]);
        for (s32 i = 0; i < n; ++i) {
            ctx.gpr[3] = static_cast<u32>(i) * 4u + words;
            put(rt, ctx.gpr[3], 0u);
        }
    }
    // +0xC: count bytes, all cleared.
    if (word(rt, self + 0xCu) == 0u) {
        const u32 bytes = call_set(rt, ctx, 0x08B6461Cu, {word(rt, self + 0x14u)});
        ctx.gpr[3] = word(rt, self + 0x14u);
        put(rt, self + 0xCu, bytes);
        const s32 n = static_cast<s32>(ctx.gpr[3]);
        for (s32 i = 0; i < n; ++i) {
            store8(bytes + static_cast<u32>(i), 0u);
            ctx.gpr[3] = static_cast<u32>(i + 1);
        }
    }
    // +0x10: count halfwords, all set to -1.
    if (word(rt, self + 0x10u) == 0u) {
        const u32 halves = call_set(rt, ctx, 0x08B6461Cu, {word(rt, self + 0x14u) << 1});
        ctx.gpr[3] = word(rt, self + 0x14u);
        put(rt, self + 0x10u, halves);
        const s32 n = static_cast<s32>(ctx.gpr[3]);
        if (n > 0) {
            ctx.gpr[5] = 0xFFFFFFFFu;
            for (s32 i = 0; i < n; ++i) {
                ctx.gpr[3] = static_cast<u32>(i) * 2u + halves;
                store16(ctx.gpr[3], 0xFFFFFFFFu);
            }
        }
    }
    // +0x44: an 8-byte object from 0x088AFAF0, its flag byte +0x40 set to 1.
    if (word(rt, self + 0x44u) == 0u) {
        const u32 raw = call_set(rt, ctx, 0x08B62344u, {8u});
        call_set(rt, ctx, 0x088AFAF0u, {raw});
        ctx.gpr[2] = 1u;
        put(rt, self + 0x44u, raw);
        store8(self + 0x40u, 1u);
    }
    // +0x50: a 0x24-byte object from 0x088AFA88, then its vtable +8 (called with the object and the count) and 0x088AF2A4.
    if (word(rt, self + 0x50u) == 0u) {
        const u32 raw = call_set(rt, ctx, 0x08B62344u, {0x24u});
        call_set(rt, ctx, 0x088AFA88u, {raw});
        put(rt, self + 0x50u, raw);
        ctx.gpr[3] = word(rt, raw);
        const u32 method = word(rt, ctx.gpr[3] + 8u);
        ctx.gpr[2] = method;
        ctx.gpr[4] = raw;
        ctx.gpr[5] = word(rt, self + 0x14u);
        call_here(rt, ctx, method);
        call_set(rt, ctx, 0x088AF2A4u, {raw, 0x088A1444u, self});
    }
    // +0x3C: a 0x10-byte object from 0x088A2BF8 (count as its argument).
    if (word(rt, self + 0x3Cu) == 0u) {
        const u32 raw = call_set(rt, ctx, 0x08B62344u, {0x10u});
        const u32 n = word(rt, self + 0x14u);
        call_set(rt, ctx, 0x088A2BF8u, {raw, n});
        put(rt, self + 0x3Cu, raw);
    }
    // +0x54: a 0x3EC-byte object (0x0894CCC4, then 0x0894CD28 with the count); its word +0x1C is the word at +0x3C.
    ctx.gpr[31] = word(rt, frame.at(0x14u));
    if (word(rt, self + 0x54u) == 0u) {
        const u32 raw = call_set(rt, ctx, 0x08B62344u, {0x3ECu});
        call_set(rt, ctx, 0x0894CCC4u, {raw});
        const u32 n = word(rt, self + 0x14u);
        put(rt, self + 0x54u, raw);
        call_set(rt, ctx, 0x0894CD28u, {raw, n});
        ctx.gpr[3] = word(rt, self + 0x3Cu);
        put(rt, raw + 0x1Cu, ctx.gpr[3]);
    }
    ctx.gpr[2] = word(rt, self + 0x54u);
}
// 0x089475F0: a leaf table computation with no calls. It reads 24 bytes from 0x08CDE054..0x08CDE06E, turns them into floats
// (weights of 100, 981, 99840 and 6000, and 0.1), and stores 25 results at 0x08CF2E.. / 0x08CF2EC0..0x08CF2F04. f20 and f21
// are saved on the frame and given back; v0 and v1 are 0x08CF0000 and f0 is the last result.
void func_089475F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{53u, 0x4u}, {52u, 0x0u}});

    const float hundred = std::bit_cast<float>(0x42C80000u);
    const float six_thousand = std::bit_cast<float>(0x45BB8000u);
    const float big = std::bit_cast<float>(0x47C35000u);
    const float nine_eighty_one = std::bit_cast<float>(0x44750000u);
    const float tenth = std::bit_cast<float>(0x3DCCCCCDu);

    // the bytes, as the original loads them
    const u32 b_06e = load8(0x08CDE06Eu), b_06d = load8(0x08CDE06Du), b_067 = load8(0x08CDE067u);
    const u32 b_060 = load8(0x08CDE060u), b_05f = load8(0x08CDE05Fu), b_063 = load8(0x08CDE063u);
    const u32 b_062 = load8(0x08CDE062u), b_05e = load8(0x08CDE05Eu), b_068 = load8(0x08CDE068u);
    const u32 b_064 = load8(0x08CDE064u), b_06c = load8(0x08CDE06Cu), b_06b = load8(0x08CDE06Bu);
    const u32 b_06a = load8(0x08CDE06Au), b_069 = load8(0x08CDE069u), b_066 = load8(0x08CDE066u);
    const u32 b_061 = load8(0x08CDE061u), b_065 = load8(0x08CDE065u), b_05a = load8(0x08CDE05Au);
    const u32 b_059 = load8(0x08CDE059u), b_058 = load8(0x08CDE058u), b_057 = load8(0x08CDE057u);
    const u32 b_056 = load8(0x08CDE056u), b_055 = load8(0x08CDE055u), b_054 = load8(0x08CDE054u);

    // the first group of weights
    const float w1 = static_cast<float>(b_06e);
    const float w2 = static_cast<float>(b_06d);
    const float w3 = static_cast<float>(b_067);
    const float span = w2 + (w1 + w1);
    const float lift = psp_mul(w3, span);
    const float w4 = static_cast<float>(b_060);
    const float w5 = static_cast<float>(b_05f);
    const float w6 = static_cast<float>(b_063) / big;
    const float w7 = static_cast<float>(b_062) / hundred;
    const float w8 = static_cast<float>(b_05e);
    const float w9 = static_cast<float>(b_068);
    const float w10 = static_cast<float>(b_064);
    const float ratio = w8 / w1;
    const float mix4 = psp_mul(lift, w4) / hundred;
    const float mix5 = psp_mul(lift, w5) / hundred;

    // the integer sums, stored as floats
    const u32 c11x10 = b_06c * 10u, c12x10 = b_06b * 10u, c13x10 = b_06a * 10u, c14x10 = b_069 * 10u;
    const u32 c15x5 = b_066 * 5u, c17x5 = b_065 * 5u;
    const float f_c9 = static_cast<float>(b_068);
    put_float(rt, 0x08CF2EE4u, static_cast<float>(c11x10));
    put_float(rt, 0x08CF2EB0u, static_cast<float>(c12x10));
    put_float(rt, 0x08CF2ED4u, static_cast<float>(c13x10));
    put_float(rt, 0x08CF2EACu, static_cast<float>(c14x10));
    put_float(rt, 0x08CF2EE8u, psp_mul(f_c9, tenth));
    put_float(rt, 0x08CF2EECu, static_cast<float>(c15x5));
    put_float(rt, 0x08CF2EB4u, static_cast<float>(c17x5));
    put_float(rt, 0x08CF2F04u, psp_mul(w10, hundred));
    put_float(rt, 0x08CF2F00u, w6);
    put_float(rt, 0x08CF2EFCu, w7);
    put_float(rt, 0x08CF2EF8u, static_cast<float>(b_061));
    put_float(rt, 0x08CF2EB8u, mix4);
    put_float(rt, 0x08CF2EBCu, mix5);
    put_float(rt, 0x08CF2EA8u, w1);
    put_float(rt, 0x08CF2EA4u, w2);
    put_float(rt, 0x08CF2EC4u, lift);
    put_float(rt, 0x08CF2EF0u, ratio);

    // the second group
    const float six_over_span = six_thousand / span;
    const float tail0 = static_cast<float>(b_05a) / hundred;
    const float tail1 = static_cast<float>(b_059) / nine_eighty_one;
    const float tail2 = static_cast<float>(b_058) / nine_eighty_one;
    const float tail3 = static_cast<float>(b_057) / hundred;
    const float tail4 = static_cast<float>(b_056) / nine_eighty_one;
    const float tail5 = static_cast<float>(b_055) / nine_eighty_one;
    const float tail6 = static_cast<float>(b_054) / hundred;
    put_float(rt, 0x08CF2EC0u, six_over_span);
    put_float(rt, 0x08CF2EF4u, tail0);
    put_float(rt, 0x08CF2EDCu, tail1);
    put_float(rt, 0x08CF2EE0u, tail2);
    put_float(rt, 0x08CF2ED8u, tail3);
    put_float(rt, 0x08CF2ECCu, tail4);
    put_float(rt, 0x08CF2ED0u, tail5);
    put_float(rt, 0x08CF2EC8u, tail6);

    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[3] = 0x08CF0000u;
    ctx.fpr[0] = tail0;
}
void func_088C9088(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0xD0u); put(rt, frame.at(0x90u), G[20]); put(rt, frame.at(0x8Cu), G[19]); put(rt, frame.at(0xA4u), G[31]); put(rt, frame.at(0xA0u), G[30]); put(rt, frame.at(0x9Cu), G[23]); put(rt, frame.at(0x98u), G[22]); put(rt, frame.at(0x94u), G[21]); put(rt, frame.at(0x88u), G[18]); put(rt, frame.at(0x84u), G[17]); put(rt, frame.at(0x80u), G[16]); auto &F = ctx.fpr; G[5] = 0x9u; G[20] = 0x9u; G[19] = G[4]; put_float(rt, frame.at(0xB4u), F[21]); F[21] = F[12]; put_float(rt, frame.at(0xC0u), F[24]); put_float(rt, frame.at(0xBCu), F[23]); put_float(rt, frame.at(0xB8u), F[22]); put_float(rt, frame.at(0xB0u), F[20]); G[4] = word(rt, G[4] + 0x4u); call_here(rt, ctx, 0x088D2C30u); { const bool tk = G[2] != 0u; G[4] = word(rt, G[19] + 0x4u); if (!tk) { G[5] = 0x2u; G[20] = 0x2u; call_here(rt, ctx, 0x088D2C30u); G[3] = 0x6u; if (G[2] == 0u) G[20] = G[3]; G[4] = word(rt, G[19] + 0x4u); } } G[5] = 0x8u; G[16] = 0x8u; call_here(rt, ctx, 0x088D2C30u); { const bool tk = G[2] != 0u; G[5] = 0x1u; if (!tk) { G[4] = word(rt, G[19] + 0x4u); G[16] = 0x1u; call_here(rt, ctx, 0x088D2C30u); G[3] = 0x6u; if (G[2] == 0u) G[16] = G[3]; } } G[1] = 0x3F990000u; G[1] = G[1] | 0x999Au; F[20] = std::bit_cast<float>(G[1]); F[20] = F[21] + F[20]; F[12] = F[21]; G[5] = word(rt, G[19] + 0x4u); G[17] = frame.at(0x18u); G[4] = G[17]; G[6] = G[20]; call_here(rt, ctx, 0x088D32E0u); F[12] = F[20]; G[5] = word(rt, G[19] + 0x4u); G[18] = frame.at(0x24u); G[6] = G[20]; G[4] = G[18]; call_here(rt, ctx, 0x088D32E0u); F[12] = F[21]; G[5] = word(rt, G[19] + 0x4u); G[6] = G[16]; G[4] = frame.at(0x30u); call_here(rt, ctx, 0x088D32E0u); F[12] = F[20]; G[5] = word(rt, G[19] + 0x4u); G[6] = G[16]; G[4] = frame.at(0x3Cu); call_here(rt, ctx, 0x088D32E0u); F[0] = float_at(rt, frame.at(0x30u)); G[16] = frame.at(0x48u); G[6] = G[17]; put_float(rt, frame.at(0x48u), F[0]); G[4] = G[16]; G[5] = G[16]; F[0] = float_at(rt, frame.at(0x34u)); G[17] = frame.at(0x54u); G[1] = 0x3F800000u; F[20] = std::bit_cast<float>(G[1]); put_float(rt, frame.at(0x4Cu), F[0]); G[23] = 0u; G[22] = 0u; F[0] = float_at(rt, frame.at(0x38u)); G[30] = frame.at(0xCu); G[21] = frame.at(0x60u); put_float(rt, frame.at(0x50u), F[0]); call_here(rt, ctx, 0x08B4AA68u); G[6] = G[18]; F[0] = float_at(rt, frame.at(0x3Cu)); G[5] = G[17]; G[4] = G[17]; put_float(rt, frame.at(0x54u), F[0]); G[20] = frame.at(0x6Cu); G[18] = G[19] + 0x8ECu; F[0] = float_at(rt, frame.at(0x40u)); put_float(rt, frame.at(0x58u), F[0]); F[0] = float_at(rt, frame.at(0x44u)); put_float(rt, frame.at(0x5Cu), F[0]); call_here(rt, ctx, 0x08B4AA68u); G[4] = G[16]; call_here(rt, ctx, 0x08B4A720u); G[4] = G[17]; F[22] = std::sqrt(F[0]); call_here(rt, ctx, 0x08B4A720u); F[21] = std::sqrt(F[0]); G[4] = G[16]; G[1] = 0x41A00000u; F[0] = std::bit_cast<float>(G[1]); F[24] = F[22] / F[0]; F[23] = F[21] / F[0]; call_here(rt, ctx, 0x08B4A720u); F[0] = std::sqrt(F[0]); G[4] = G[16]; F[12] = F[20] / F[0]; call_here(rt, ctx, 0x08B4A5E8u); G[4] = G[17]; call_here(rt, ctx, 0x08B4A720u); F[0] = std::sqrt(F[0]); G[4] = G[17]; F[12] = F[20] / F[0]; call_here(rt, ctx, 0x08B4A5E8u); while (true) { F[4] = std::bit_cast<float>(G[22]); F[1] = float_at(rt, frame.at(0x48u)); F[2] = float_at(rt, frame.at(0x4Cu)); F[0] = static_cast<float>(static_cast<std::int32_t>(bits_of(F[4]))); F[3] = float_at(rt, frame.at(0x50u)); G[4] = G[30]; G[23] = G[23] + 0x2u; F[12] = psp_mul(F[24], F[0]); G[22] = G[22] + 0x1u; ctx.set_fpu_condition(F[22] < F[12]); { const bool tk = !ctx.fpu_condition(); F[20] = psp_mul(F[23], F[0]); if (!tk) { F[12] = F[22]; } } ctx.set_fpu_condition(F[21] < F[20]); { const bool tk = ctx.fpu_condition(); if (tk) { F[20] = F[21]; } else { } } put_float(rt, frame.at(0x10u), F[2]); put_float(rt, frame.at(0x14u), F[3]); put_float(rt, frame.at(0xCu), F[1]); call_here(rt, ctx, 0x08B4A5E8u); G[5] = G[21]; F[0] = float_at(rt, frame.at(0x18u)); F[1] = float_at(rt, frame.at(0x1Cu)); G[6] = G[30]; put_float(rt, frame.at(0x60u), F[0]); G[4] = G[21]; F[0] = float_at(rt, frame.at(0x20u)); put_float(rt, frame.at(0x64u), F[1]); put_float(rt, frame.at(0x68u), F[0]); call_here(rt, ctx, 0x08B4AA34u); F[12] = F[20]; F[0] = float_at(rt, frame.at(0x54u)); F[1] = float_at(rt, frame.at(0x58u)); G[4] = frame.at(0u); put_float(rt, frame.at(0x0u), F[0]); F[0] = float_at(rt, frame.at(0x5Cu)); put_float(rt, frame.at(0x4u), F[1]); put_float(rt, frame.at(0x8u), F[0]); call_here(rt, ctx, 0x08B4A5E8u); G[6] = frame.at(0u); F[0] = float_at(rt, frame.at(0x24u)); F[1] = float_at(rt, frame.at(0x28u)); G[4] = G[20]; put_float(rt, frame.at(0x6Cu), F[0]); G[5] = G[20]; F[0] = float_at(rt, frame.at(0x2Cu)); put_float(rt, frame.at(0x70u), F[1]); put_float(rt, frame.at(0x74u), F[0]); call_here(rt, ctx, 0x08B4AA34u); G[4] = G[19]; G[5] = G[21]; call_here(rt, ctx, 0x088C896Cu); G[4] = G[19]; G[5] = G[20]; call_here(rt, ctx, 0x088C896Cu); F[1] = float_at(rt, frame.at(0x64u)); F[2] = float_at(rt, frame.at(0x68u)); F[0] = float_at(rt, frame.at(0x60u)); F[3] = float_at(rt, frame.at(0x6Cu)); F[4] = float_at(rt, frame.at(0x70u)); F[5] = float_at(rt, frame.at(0x74u)); G[2] = 0x28u; put_float(rt, G[18] + 0xFFFFFFF8u, F[0]); put_float(rt, G[18] + 0xFFFFFFFCu, F[1]); put_float(rt, G[18] + 0x0u, F[2]); G[18] = G[18] + 0x18u; put_float(rt, G[18] + 0xFFFFFFECu, F[3]); put_float(rt, G[18] + 0xFFFFFFF0u, F[4]); { const bool tk = G[23] != G[2]; put_float(rt, G[18] + 0xFFFFFFF4u, F[5]); if (!tk) break; } } F[24] = float_at(rt, frame.at(0xC0u)); F[23] = float_at(rt, frame.at(0xBCu)); F[22] = float_at(rt, frame.at(0xB8u)); F[21] = float_at(rt, frame.at(0xB4u)); F[20] = float_at(rt, frame.at(0xB0u));  G[20] = word(rt, frame.at(0x90u)); G[19] = word(rt, frame.at(0x8Cu)); G[30] = word(rt, frame.at(0xA0u)); G[23] = word(rt, frame.at(0x9Cu)); G[22] = word(rt, frame.at(0x98u)); G[21] = word(rt, frame.at(0x94u)); G[18] = word(rt, frame.at(0x88u)); G[17] = word(rt, frame.at(0x84u)); G[16] = word(rt, frame.at(0x80u)); }  } }
// 0x08872AC8 (a0 = object, a1 = out, a2 = src; nothing when src is 0): five vtable calls on src (slots 0xA0, 0xA4, 0xA8, 0xAC, 0xB0)
// give two float triples and a scale f21. When f21 >= 1.0 and the object's f20 (= +0x24 + +0x3C) < 1.0, the object's matrix block is
// rebuilt from src's floats. Then out+0x38 = sqrt of 0x08B4A720's result and out+0x3C = f22, after calls 0x08AF4408 and 0x08AF4458.
void func_08872AC8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0xE0u); put(rt, frame.at(0xBCu), G[23]); put(rt, frame.at(0xB8u), G[22]); put(rt, frame.at(0xA0u), G[16]); put(rt, frame.at(0xC4u), G[31]); put(rt, frame.at(0xC0u), G[30]); put(rt, frame.at(0xB4u), G[21]); put(rt, frame.at(0xB0u), G[20]); put(rt, frame.at(0xACu), G[19]); put(rt, frame.at(0xA8u), G[18]); put(rt, frame.at(0xA4u), G[17]); auto &F = ctx.fpr; G[23] = G[5]; G[22] = G[4]; G[16] = G[6]; put_float(rt, frame.at(0xD8u), F[22]); put_float(rt, frame.at(0xD4u), F[21]); { const bool tk = G[6] == 0u; put_float(rt, frame.at(0xD0u), F[20]); if (!tk) { G[2] = word(rt, G[6] + 0x0u); G[20] = frame.at(0x78u); G[4] = G[6]; G[3] = word(rt, G[2] + 0xA0u); G[5] = G[20]; { const std::uint32_t tg = G[3]; G[30] = frame.at(0x84u); call_here(rt, ctx, tg); } G[6] = word(rt, G[16] + 0x0u); G[4] = G[16]; G[5] = G[30]; G[2] = word(rt, G[6] + 0xA4u); { const std::uint32_t tg = G[2]; G[21] = frame.at(0x90u); call_here(rt, ctx, tg); } G[3] = word(rt, G[16] + 0x0u); G[5] = G[21]; G[2] = word(rt, G[3] + 0xA8u); { const std::uint32_t tg = G[2]; G[4] = G[16]; call_here(rt, ctx, tg); } G[3] = word(rt, G[16] + 0x0u); G[2] = word(rt, G[3] + 0xACu); { const std::uint32_t tg = G[2]; G[4] = G[16]; call_here(rt, ctx, tg); } G[3] = word(rt, G[16] + 0x0u); F[21] = F[0]; G[2] = word(rt, G[3] + 0xB0u); { const std::uint32_t tg = G[2]; G[4] = G[16]; call_here(rt, ctx, tg); } G[1] = 0x3F800000u; F[2] = std::bit_cast<float>(G[1]); ctx.set_fpu_condition(F[21] < F[2]); { const bool tk = ctx.fpu_condition(); F[22] = F[0]; if (!tk) { F[1] = float_at(rt, G[22] + 0x24u); F[0] = float_at(rt, G[22] + 0x3Cu); F[20] = F[1] + F[0]; ctx.set_fpu_condition(F[20] < F[2]); { const bool tk = !ctx.fpu_condition(); F[0] = float_at(rt, frame.at(0x78u)); if (!tk) { G[4] = frame.at(0x54u); G[16] = G[22] + 0x48u; put_float(rt, frame.at(0x54u), F[0]); G[5] = G[4]; G[6] = G[16]; F[0] = float_at(rt, frame.at(0x7Cu)); G[18] = frame.at(0x60u); G[17] = G[22] + 0x54u; put_float(rt, frame.at(0x58u), F[0]); G[19] = G[22] + 0x60u; F[0] = float_at(rt, frame.at(0x80u)); put_float(rt, frame.at(0x5Cu), F[0]); call_here(rt, ctx, 0x08B4AA68u); F[12] = F[20]; F[0] = float_at(rt, frame.at(0x54u)); F[1] = float_at(rt, frame.at(0x5Cu)); G[4] = G[18]; put_float(rt, frame.at(0x60u), F[0]); F[0] = float_at(rt, frame.at(0x58u)); put_float(rt, frame.at(0x68u), F[1]); put_float(rt, frame.at(0x64u), F[0]); call_here(rt, ctx, 0x08B4A5E8u); G[4] = frame.at(0x6Cu); F[2] = float_at(rt, G[16] + 0x8u); F[0] = float_at(rt, G[22] + 0x48u); F[1] = float_at(rt, G[16] + 0x4u); G[5] = G[4]; G[6] = G[18]; put_float(rt, frame.at(0x74u), F[2]); put_float(rt, frame.at(0x6Cu), F[0]); put_float(rt, frame.at(0x70u), F[1]); call_here(rt, ctx, 0x08B4AA34u); G[4] = frame.at(0x30u); F[0] = float_at(rt, frame.at(0x6Cu)); F[1] = float_at(rt, frame.at(0x70u)); G[5] = G[4]; put_float(rt, frame.at(0x78u), F[0]); G[6] = G[17]; F[0] = float_at(rt, frame.at(0x74u)); put_float(rt, frame.at(0x7Cu), F[1]); F[1] = float_at(rt, frame.at(0x84u)); put_float(rt, frame.at(0x80u), F[0]); put_float(rt, frame.at(0x30u), F[1]); F[0] = float_at(rt, frame.at(0x88u)); F[1] = float_at(rt, frame.at(0x8Cu)); put_float(rt, frame.at(0x34u), F[0]); put_float(rt, frame.at(0x38u), F[1]); call_here(rt, ctx, 0x08B4AA68u); F[12] = F[20]; F[0] = float_at(rt, frame.at(0x30u)); F[1] = float_at(rt, frame.at(0x34u)); G[4] = frame.at(0x3Cu); put_float(rt, frame.at(0x3Cu), F[0]); F[0] = float_at(rt, frame.at(0x38u)); put_float(rt, frame.at(0x40u), F[1]); put_float(rt, frame.at(0x44u), F[0]); call_here(rt, ctx, 0x08B4A5E8u); G[4] = frame.at(0x48u); F[2] = float_at(rt, G[17] + 0x8u); F[0] = float_at(rt, G[22] + 0x54u); F[1] = float_at(rt, G[17] + 0x4u); G[5] = G[4]; G[6] = frame.at(0x3Cu); put_float(rt, frame.at(0x50u), F[2]); put_float(rt, frame.at(0x48u), F[0]); put_float(rt, frame.at(0x4Cu), F[1]); call_here(rt, ctx, 0x08B4AA34u); G[4] = frame.at(0xCu); F[0] = float_at(rt, frame.at(0x48u)); F[1] = float_at(rt, frame.at(0x4Cu)); G[5] = G[4]; put_float(rt, frame.at(0x84u), F[0]); G[6] = G[19]; F[0] = float_at(rt, frame.at(0x50u)); put_float(rt, frame.at(0x88u), F[1]); F[1] = float_at(rt, frame.at(0x90u)); put_float(rt, frame.at(0x8Cu), F[0]); put_float(rt, frame.at(0xCu), F[1]); F[0] = float_at(rt, frame.at(0x94u)); F[1] = float_at(rt, frame.at(0x98u)); put_float(rt, frame.at(0x10u), F[0]); put_float(rt, frame.at(0x14u), F[1]); call_here(rt, ctx, 0x08B4AA68u); F[12] = F[20]; F[0] = float_at(rt, frame.at(0xCu)); F[1] = float_at(rt, frame.at(0x10u)); G[4] = frame.at(0x18u); put_float(rt, frame.at(0x18u), F[0]); F[0] = float_at(rt, frame.at(0x14u)); put_float(rt, frame.at(0x1Cu), F[1]); put_float(rt, frame.at(0x20u), F[0]); call_here(rt, ctx, 0x08B4A5E8u); G[4] = frame.at(0x24u); F[2] = float_at(rt, G[19] + 0x8u); F[0] = float_at(rt, G[22] + 0x60u); F[1] = float_at(rt, G[19] + 0x4u); G[6] = frame.at(0x18u); G[5] = G[4]; put_float(rt, frame.at(0x24u), F[0]); put_float(rt, frame.at(0x28u), F[1]); put_float(rt, frame.at(0x2Cu), F[2]); call_here(rt, ctx, 0x08B4AA34u); F[3] = float_at(rt, G[22] + 0x70u); F[4] = float_at(rt, G[22] + 0x6Cu); F[0] = float_at(rt, frame.at(0x24u)); F[1] = F[22] - F[3]; F[2] = F[21] - F[4]; put_float(rt, frame.at(0x90u), F[0]); F[1] = psp_mul(F[20], F[1]); F[2] = psp_mul(F[20], F[2]); F[0] = float_at(rt, frame.at(0x28u)); F[22] = F[3] + F[1]; F[21] = F[4] + F[2]; F[1] = float_at(rt, frame.at(0x2Cu)); put_float(rt, frame.at(0x94u), F[0]); put_float(rt, frame.at(0x98u), F[1]); F[0] = float_at(rt, frame.at(0x78u)); } } F[1] = float_at(rt, frame.at(0x7Cu)); G[5] = frame.at(0u); put_float(rt, frame.at(0x0u), F[0]); G[6] = G[30]; G[4] = frame.at(0u); F[0] = float_at(rt, frame.at(0x80u)); put_float(rt, frame.at(0x4u), F[1]); put_float(rt, frame.at(0x8u), F[0]); call_here(rt, ctx, 0x08B4AA68u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08B4A720u); F[20] = std::sqrt(F[0]); G[5] = G[20]; G[6] = G[30]; G[7] = G[21]; G[4] = G[23]; call_here(rt, ctx, 0x08AF4408u); F[12] = F[21]; G[4] = G[23]; call_here(rt, ctx, 0x08AF4458u); put_float(rt, G[23] + 0x3Cu, F[22]); put_float(rt, G[23] + 0x38u, F[20]); } } } } F[22] = float_at(rt, frame.at(0xD8u)); F[21] = float_at(rt, frame.at(0xD4u)); F[20] = float_at(rt, frame.at(0xD0u));  G[23] = word(rt, frame.at(0xBCu)); G[22] = word(rt, frame.at(0xB8u)); G[16] = word(rt, frame.at(0xA0u)); G[30] = word(rt, frame.at(0xC0u)); G[21] = word(rt, frame.at(0xB4u)); G[20] = word(rt, frame.at(0xB0u)); G[19] = word(rt, frame.at(0xACu)); G[18] = word(rt, frame.at(0xA8u)); G[17] = word(rt, frame.at(0xA4u)); }  } }
// 0x088BAE08 (a0 = object, a1 = record, a2 = aux, a3 = flag): fills the object from the record's bytes: the scale floats at +0x14..+0x40,
// the table-fed floats at +0x88.., the flags at +0x4C and +0x94..+0x99, the per-entry floats at +0x7C.. (from record bytes +0x1B..),
// and +0x54 scaled by the value that 0x088BA61C returns. v0 = the last loop value.
void func_088BAE08(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x10u); put(rt, frame.at(0x8u), G[18]); put(rt, frame.at(0x4u), G[17]); put(rt, frame.at(0x0u), G[16]); put(rt, frame.at(0xCu), G[31]); auto &F = ctx.fpr; G[1] = 0x3E8E0000u; G[1] = G[1] | 0x38E4u; F[2] = std::bit_cast<float>(G[1]); G[1] = 0x3F800000u; F[3] = std::bit_cast<float>(G[1]); G[18] = G[7]; G[17] = G[5]; G[16] = G[4]; G[3] = load8(G[5] + 0x3u); G[2] = G[3] << 2; G[2] = G[2] + G[3]; F[0] = std::bit_cast<float>(G[2]); G[3] = 0x3u; F[1] = static_cast<float>(static_cast<std::int32_t>(bits_of(F[0]))); G[1] = 0x3C230000u; G[1] = G[1] | 0xD70Au; F[0] = std::bit_cast<float>(G[1]); F[1] = psp_mul(F[1], F[0]); put_float(rt, G[4] + 0x14u, F[1]); G[2] = load8(G[5] + 0x7u); F[0] = std::bit_cast<float>(G[2]); F[1] = static_cast<float>(static_cast<std::int32_t>(bits_of(F[0]))); put_float(rt, G[4] + 0x24u, F[1]); G[2] = load8(G[5] + 0x8u); F[0] = std::bit_cast<float>(G[2]); F[1] = static_cast<float>(static_cast<std::int32_t>(bits_of(F[0]))); put_float(rt, G[4] + 0x28u, F[1]); G[2] = load8(G[5] + 0x6u); put_float(rt, G[4] + 0x40u, F[3]); G[2] = G[2] << 1; F[1] = std::bit_cast<float>(G[2]); F[0] = static_cast<float>(static_cast<std::int32_t>(bits_of(F[1]))); F[0] = psp_mul(F[0], F[2]); F[3] = F[3] / F[0]; put_float(rt, G[4] + 0x20u, F[3]); G[2] = load8(G[5] + 0x1Eu); { const bool tk = G[7] != G[3]; store8(G[4] + 0x94u, G[2]); if (!tk) { G[2] = 0x1u; store8(G[4] + 0x94u, G[2]); } } G[2] = load8(G[17] + 0x2Au); G[3] = 0x08C90000u; G[3] = 0x08C89DC0u; store8(G[16] + 0x95u, G[2]); G[2] = 0x08C90000u; G[2] = 0x08C89DC3u; G[7] = G[17]; G[5] = G[16]; while (true) { G[4] = load8(G[7] + 0x27u); { const bool tk = G[4] != 0u; G[7] = G[7] + 0x1u; if (!tk) { G[4] = load8(G[3] + 0x0u); } } F[1] = std::bit_cast<float>(G[4]); G[3] = G[3] + 0x1u; F[0] = static_cast<float>(static_cast<std::int32_t>(bits_of(F[1]))); put_float(rt, G[5] + 0x88u, F[0]); { const bool tk = G[3] != G[2]; G[5] = G[5] + 0x4u; if (!tk) break; } } G[2] = load8(G[17] + 0x0u); G[1] = 0x3C230000u; G[1] = G[1] | 0xD70Au; F[2] = std::bit_cast<float>(G[1]); G[1] = 0x3F800000u; F[3] = std::bit_cast<float>(G[1]); F[1] = std::bit_cast<float>(G[2]); put_float(rt, G[16] + 0x4u, F[3]); G[1] = 0x3E8E0000u; G[1] = G[1] | 0x38E4u; F[4] = std::bit_cast<float>(G[1]); F[0] = static_cast<float>(static_cast<std::int32_t>(bits_of(F[1]))); G[1] = 0x42A00000u; F[5] = std::bit_cast<float>(G[1]); F[0] = psp_mul(F[0], F[2]); put_float(rt, G[16] + 0x0u, F[0]); G[2] = load8(G[17] + 0x1u); put_float(rt, G[16] + 0xCu, F[3]); F[1] = std::bit_cast<float>(G[2]); F[0] = static_cast<float>(static_cast<std::int32_t>(bits_of(F[1]))); F[0] = psp_mul(F[0], F[2]); put_float(rt, G[16] + 0x8u, F[0]); G[2] = load8(G[17] + 0x2u); G[2] = G[2] + 0xFFFFFF9Cu; F[1] = std::bit_cast<float>(G[2]); F[0] = static_cast<float>(static_cast<std::int32_t>(bits_of(F[1]))); F[0] = psp_mul(F[0], F[4]); put_float(rt, G[16] + 0x10u, F[0]); G[2] = load8(G[17] + 0x4u); F[1] = std::bit_cast<float>(G[2]); F[0] = static_cast<float>(static_cast<std::int32_t>(bits_of(F[1]))); F[0] = psp_mul(F[0], F[2]); put_float(rt, G[16] + 0x18u, F[0]); G[2] = load8(G[17] + 0x5u); F[1] = std::bit_cast<float>(G[2]); F[0] = static_cast<float>(static_cast<std::int32_t>(bits_of(F[1]))); F[0] = psp_mul(F[0], F[2]); put_float(rt, G[16] + 0x1Cu, F[0]); G[2] = load8(G[17] + 0xEu); F[1] = std::bit_cast<float>(G[2]); F[0] = static_cast<float>(static_cast<std::int32_t>(bits_of(F[1]))); F[0] = psp_mul(F[0], F[2]); G[1] = 0x3C8E0000u; G[1] = G[1] | 0xFA35u; F[2] = std::bit_cast<float>(G[1]); put_float(rt, G[16] + 0x2Cu, F[0]); G[2] = load8(G[17] + 0xFu); F[1] = std::bit_cast<float>(G[2]); F[0] = static_cast<float>(static_cast<std::int32_t>(bits_of(F[1]))); F[0] = psp_mul(F[0], F[4]); put_float(rt, G[16] + 0x30u, F[0]); G[2] = load8(G[17] + 0x10u); G[3] = G[2] << 3; G[2] = G[2] << 1; G[2] = G[2] + G[3]; F[1] = std::bit_cast<float>(G[2]); F[0] = static_cast<float>(static_cast<std::int32_t>(bits_of(F[1]))); F[0] = psp_mul(F[0], F[2]); put_float(rt, G[16] + 0x34u, F[0]); G[2] = load8(G[17] + 0x11u); G[3] = G[2] << 3; G[2] = G[2] << 1; G[2] = G[2] + G[3]; put(rt, G[16] + 0x3Cu, G[2]); G[2] = load8(G[17] + 0x12u); { const bool tk = G[2] == 0u; F[0] = std::bit_cast<float>(G[2]); if (!tk) { F[5] = static_cast<float>(static_cast<std::int32_t>(bits_of(F[0]))); } } G[1] = 0x3E8E0000u; G[1] = G[1] | 0x38E4u; F[3] = std::bit_cast<float>(G[1]); F[1] = psp_mul(F[5], F[3]); F[0] = float_at(rt, G[16] + 0x0u); put_float(rt, G[16] + 0x38u, F[1]); F[2] = float_at(rt, G[6] + 0xFCu); store8(G[16] + 0x4Cu, 0u); F[0] = psp_mul(F[0], F[2]); put(rt, G[16] + 0x50u, 0u); put_float(rt, G[16] + 0x0u, F[0]); put(rt, G[16] + 0x54u, 0u); G[2] = load8(G[17] + 0x1Du); { const bool tk = G[2] == 0u; if (!tk) { G[2] = load8(G[17] + 0x1Cu); { const bool tk = G[2] == 0u; G[2] = 0x1u; if (!tk) { store8(G[16] + 0x4Cu, G[2]); G[1] = 0x3C8E0000u; G[1] = G[1] | 0xFA35u; F[2] = std::bit_cast<float>(G[1]); G[2] = load8(G[17] + 0x1Cu); F[1] = std::bit_cast<float>(G[2]); F[0] = static_cast<float>(static_cast<std::int32_t>(bits_of(F[1]))); F[0] = psp_mul(F[0], F[2]); put_float(rt, G[16] + 0x50u, F[0]); G[2] = load8(G[17] + 0x1Du); F[1] = std::bit_cast<float>(G[2]); F[0] = static_cast<float>(static_cast<std::int32_t>(bits_of(F[1]))); F[0] = psp_mul(F[0], F[3]); put_float(rt, G[16] + 0x54u, F[0]); } } } } call_here(rt, ctx, 0x088BA61Cu); G[2] = G[18] + G[2]; G[7] = load8(G[2] + 0x20u); { const bool tk = G[7] == 0u; G[3] = G[17]; if (!tk) { G[2] = 0x64u; { const bool tk = G[7] == G[2]; F[1] = std::bit_cast<float>(G[7]); if (!tk) { G[1] = 0x42C80000u; F[2] = std::bit_cast<float>(G[1]); F[0] = static_cast<float>(static_cast<std::int32_t>(bits_of(F[1]))); F[1] = float_at(rt, G[16] + 0x54u); F[0] = F[0] / F[2]; F[1] = psp_mul(F[1], F[0]); put_float(rt, G[16] + 0x54u, F[1]); G[3] = G[17]; } } } } G[4] = G[16]; G[5] = G[17] + 0x3u; G[1] = 0x3F800000u; F[1] = std::bit_cast<float>(G[1]); G[6] = 0x20u; G[7] = 0x64u; G[1] = 0x42C80000u; F[2] = std::bit_cast<float>(G[1]); while (true) { put_float(rt, G[4] + 0x7Cu, F[1]); G[2] = load8(G[17] + 0x1Bu); { const bool tk = G[2] != G[6]; if (tk) { G[3] = G[3] + 0x1u; } else { G[2] = load8(G[3] + 0x20u); { const bool tk = G[2] == 0u; if (tk) { G[3] = G[3] + 0x1u; } else { F[3] = std::bit_cast<float>(G[2]); { const bool tk = G[2] == G[7]; F[0] = static_cast<float>(static_cast<std::int32_t>(bits_of(F[3]))); if (!tk) { F[0] = F[0] / F[2]; put_float(rt, G[4] + 0x7Cu, F[0]); } } G[3] = G[3] + 0x1u; } } } } { const bool tk = G[5] != G[3]; G[4] = G[4] + 0x4u; if (!tk) break; } } store8(G[16] + 0x99u, 0u); store8(G[16] + 0x96u, 0u); store8(G[16] + 0x97u, 0u); store8(G[16] + 0x98u, 0u);  G[18] = word(rt, frame.at(0x8u)); G[17] = word(rt, frame.at(0x4u)); G[16] = word(rt, frame.at(0x0u)); }  } }
void func_088AE41C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0xD0u); put(rt, frame.at(0xB4u), G[31]); put(rt, frame.at(0xB0u), G[30]); put(rt, frame.at(0xACu), G[23]); put(rt, frame.at(0xA8u), G[22]); put(rt, frame.at(0xA4u), G[21]); put(rt, frame.at(0xA0u), G[20]); put(rt, frame.at(0x9Cu), G[19]); put(rt, frame.at(0x98u), G[18]); put(rt, frame.at(0x94u), G[17]); put(rt, frame.at(0x90u), G[16]); auto &F = ctx.fpr; G[30] = G[4]; G[22] = G[30] + 0x3Cu; G[21] = frame.at(0x28u); G[20] = frame.at(0x18u); G[19] = frame.at(0x54u); G[17] = frame.at(0x44u); G[16] = G[5]; G[5] = frame.at(0x4u); put_float(rt, frame.at(0xC4u), F[21]); G[1] = 0x3F800000u; F[21] = std::bit_cast<float>(G[1]); G[23] = G[16] + 0x3Cu; put_float(rt, frame.at(0xC0u), F[20]); G[2] = word(rt, G[4] + 0x3D0u); F[12] = float_at(rt, G[4] + 0x14u); G[4] = frame.at(0u); G[3] = G[2] << 6; G[2] = G[2] << 2; G[2] = G[2] + G[3]; G[2] = G[2] + 0x60u; G[2] = G[16] + G[2]; put(rt, frame.at(0x84u), G[2]); call_here(rt, ctx, 0x08B67C24u); G[4] = frame.at(0x8u); F[12] = float_at(rt, G[16] + 0x14u); G[5] = frame.at(0xCu); call_here(rt, ctx, 0x08B67C24u); F[2] = float_at(rt, frame.at(0x8u)); F[1] = float_at(rt, frame.at(0x0u)); G[2] = word(rt, frame.at(0x84u)); F[5] = -F[2]; F[0] = -F[1]; F[4] = float_at(rt, frame.at(0x4u)); F[3] = float_at(rt, frame.at(0xCu)); G[8] = G[16]; G[18] = G[2] + 0x4u; G[4] = G[30]; G[2] = G[30] + 0x3F0u; G[5] = frame.at(0x20u); G[6] = G[17]; G[7] = G[19]; put_float(rt, frame.at(0x50u), F[4]); put_float(rt, frame.at(0x5Cu), F[5]); put_float(rt, frame.at(0x44u), F[4]); put_float(rt, frame.at(0x58u), F[2]); put_float(rt, frame.at(0x60u), F[3]); put_float(rt, frame.at(0x54u), F[3]); put_float(rt, frame.at(0x48u), F[1]); put(rt, frame.at(0x80u), G[2]); put_float(rt, frame.at(0x4Cu), F[0]); call_here(rt, ctx, 0x088ACFD8u); G[7] = G[16]; G[5] = G[17]; G[6] = G[19]; G[4] = G[30]; call_here(rt, ctx, 0x088ACBA0u); G[4] = G[17]; call_here(rt, ctx, 0x08B4D0C8u); G[4] = G[19]; call_here(rt, ctx, 0x08B4D0C8u); G[2] = word(rt, G[18] + 0x20u); put(rt, G[18] + 0x3Cu, G[30]); G[4] = G[20]; G[2] = G[2] | 0x2u; put(rt, G[18] + 0x20u, G[2]); G[3] = word(rt, G[30] + 0x3CCu); put(rt, G[18] + 0x40u, G[3]); F[12] = float_at(rt, G[30] + 0x42Cu); F[1] = float_at(rt, frame.at(0x24u)); F[0] = float_at(rt, frame.at(0x20u)); F[12] = F[21] / F[12]; put_float(rt, frame.at(0x1Cu), F[1]); put_float(rt, frame.at(0x18u), F[0]); call_here(rt, ctx, 0x08B4A560u); G[4] = G[22]; G[5] = G[22]; G[6] = G[20]; call_here(rt, ctx, 0x08B4AC0Cu); G[6] = frame.at(0x20u); G[5] = G[17]; G[4] = G[21]; call_here(rt, ctx, 0x08B4AD90u); G[4] = word(rt, frame.at(0x80u)); G[5] = G[21]; F[20] = float_at(rt, G[30] + 0x48u); call_here(rt, ctx, 0x08B4ABECu); F[3] = float_at(rt, G[30] + 0x430u); F[12] = float_at(rt, G[16] + 0x42Cu); F[1] = float_at(rt, frame.at(0x20u)); F[3] = F[21] / F[3]; F[12] = F[21] / F[12]; F[2] = float_at(rt, frame.at(0x24u)); put_float(rt, frame.at(0x10u), F[1]); G[4] = frame.at(0x10u); put_float(rt, frame.at(0x14u), F[2]); F[0] = psp_mul(F[0], F[3]); F[20] = F[20] + F[0]; put_float(rt, G[30] + 0x48u, F[20]); call_here(rt, ctx, 0x08B4A560u); G[4] = G[23]; G[5] = G[23]; G[6] = frame.at(0x10u); call_here(rt, ctx, 0x08B4AC30u); G[5] = G[19]; G[4] = frame.at(0x30u); G[6] = frame.at(0x20u); call_here(rt, ctx, 0x08B4AD90u); G[4] = G[18]; G[5] = frame.at(0x30u); F[20] = float_at(rt, G[16] + 0x48u); call_here(rt, ctx, 0x08B4ABECu); F[2] = float_at(rt, G[16] + 0x430u); G[1] = 0xBF800000u; F[1] = std::bit_cast<float>(G[1]); G[2] = word(rt, G[30] + 0x3FCu); F[1] = F[1] / F[2]; F[0] = psp_mul(F[0], F[1]); F[20] = F[20] + F[0]; { const bool tk = G[2] == 0u; put_float(rt, G[16] + 0x48u, F[20]); if (!tk) { G[4] = frame.at(0x20u); G[5] = G[4]; call_here(rt, ctx, 0x08B4ABCCu); G[1] = 0x4BE40000u; G[1] = G[1] | 0xE1C0u; F[1] = std::bit_cast<float>(G[1]); ctx.set_fpu_condition(F[1] < F[0]); { const bool tk = !ctx.fpu_condition(); put_float(rt, G[30] + 0x418u, F[0]); if (!tk) { G[2] = word(rt, frame.at(0x80u)); F[1] = float_at(rt, G[30] + 0x3F0u); G[4] = word(rt, G[30] + 0x3FCu); F[0] = float_at(rt, G[2] + 0x4u); F[12] = std::bit_cast<float>(0u); put_float(rt, frame.at(0x38u), F[1]); F[0] = -F[0]; G[16] = frame.at(0x64u); put_float(rt, frame.at(0x3Cu), F[12]); G[17] = G[30] + 0x400u; G[18] = G[30] + 0x1Cu; put_float(rt, frame.at(0x40u), F[0]); call_here(rt, ctx, 0x08956200u); F[12] = std::bit_cast<float>(0u); G[4] = word(rt, G[30] + 0x3FCu); F[21] = F[0]; call_here(rt, ctx, 0x089562D0u); F[20] = F[0]; G[4] = word(rt, G[30] + 0x3FCu); F[12] = std::bit_cast<float>(0u); call_here(rt, ctx, 0x08956268u); F[14] = -F[0]; F[13] = F[20]; F[12] = F[21]; G[4] = G[16]; call_here(rt, ctx, 0x08B4CBDCu); G[4] = G[16]; G[5] = frame.at(0x38u); call_here(rt, ctx, 0x08B4BAA8u); F[1] = float_at(rt, G[30] + 0x1Cu); F[0] = float_at(rt, frame.at(0x38u)); F[2] = float_at(rt, G[30] + 0x24u); F[20] = float_at(rt, frame.at(0x3Cu)); F[0] = F[0] + F[1]; G[4] = word(rt, G[30] + 0x3FCu); F[20] = F[20] + F[2]; put_float(rt, G[30] + 0x400u, F[0]); call_here(rt, ctx, 0x089552E8u); G[1] = 0x3E990000u; G[1] = G[1] | 0x999Au; F[1] = std::bit_cast<float>(G[1]); F[0] = psp_mul(F[0], F[1]); F[2] = float_at(rt, frame.at(0x40u)); G[3] = G[30] + 0x40Cu; F[20] = F[20] + F[0]; put_float(rt, G[17] + 0x4u, F[20]); F[0] = float_at(rt, G[18] + 0x4u); F[2] = F[2] - F[0]; put_float(rt, G[17] + 0x8u, F[2]); G[2] = word(rt, frame.at(0x84u)); F[0] = float_at(rt, G[2] + 0xCu); F[1] = float_at(rt, G[2] + 0x10u); G[2] = 0x1u; F[0] = -F[0]; put_float(rt, G[30] + 0x40Cu, F[0]); put_float(rt, G[3] + 0x8u, F[1]); put(rt, G[3] + 0x4u, 0u); store8(G[30] + 0x43Fu, G[2]); } } } } G[4] = frame.at(0x20u); call_here(rt, ctx, 0x08B4A708u); F[0] = std::sqrt(F[0]); F[21] = float_at(rt, frame.at(0xC4u)); F[20] = float_at(rt, frame.at(0xC0u));  G[30] = word(rt, frame.at(0xB0u)); G[23] = word(rt, frame.at(0xACu)); G[22] = word(rt, frame.at(0xA8u)); G[21] = word(rt, frame.at(0xA4u)); G[20] = word(rt, frame.at(0xA0u)); G[19] = word(rt, frame.at(0x9Cu)); G[18] = word(rt, frame.at(0x98u)); G[17] = word(rt, frame.at(0x94u)); G[16] = word(rt, frame.at(0x90u)); }  } }
void func_0889973C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0xE0u); put(rt, frame.at(0xC0u), G[30]); put(rt, frame.at(0xBCu), G[23]); put(rt, frame.at(0xC4u), G[31]); put(rt, frame.at(0xB8u), G[22]); put(rt, frame.at(0xB4u), G[21]); put(rt, frame.at(0xB0u), G[20]); put(rt, frame.at(0xACu), G[19]); put(rt, frame.at(0xA8u), G[18]); put(rt, frame.at(0xA4u), G[17]); put(rt, frame.at(0xA0u), G[16]); auto &F = ctx.fpr; G[30] = G[5]; put_float(rt, frame.at(0xD8u), F[22]); put_float(rt, frame.at(0xD4u), F[21]); put_float(rt, frame.at(0xD0u), F[20]); G[2] = word(rt, G[4] + 0xB84u); { const bool tk = G[2] == 0u; G[23] = G[4]; if (!tk) { G[4] = G[5]; call_here(rt, ctx, 0x08AF2924u); G[4] = G[30]; G[21] = G[2]; call_here(rt, ctx, 0x08AF2834u); G[4] = G[30]; G[22] = G[2]; call_here(rt, ctx, 0x08AF2840u); G[4] = G[30]; G[5] = 0u; put(rt, frame.at(0x90u), G[2]); call_here(rt, ctx, 0x08AF284Cu); G[5] = 0u; G[4] = G[30]; call_here(rt, ctx, 0x08AF2858u); G[4] = 0x1u; call_here(rt, ctx, 0x08B56A00u); G[4] = frame.at(0x50u); call_here(rt, ctx, 0x08B567F4u); F[20] = float_at(rt, frame.at(0x50u)); G[1] = 0x3FE30000u; G[1] = G[1] | 0x8E39u; F[0] = std::bit_cast<float>(G[1]); G[4] = frame.at(0u); F[20] = psp_mul(F[20], F[0]); F[0] = float_at(rt, frame.at(0x64u)); G[5] = frame.at(0x4u); G[6] = frame.at(0x8u); F[20] = F[20] / F[0]; G[1] = 0x3EB30000u; G[1] = G[1] | 0x3333u; F[0] = std::bit_cast<float>(G[1]); G[7] = frame.at(0xCu); G[1] = 0x3DF50000u; G[1] = G[1] | 0xC28Fu; F[21] = std::bit_cast<float>(G[1]); F[22] = std::bit_cast<float>(0u); G[20] = frame.at(0x10u); F[20] = psp_mul(F[20], F[0]); call_here(rt, ctx, 0x08B551D0u); F[0] = float_at(rt, frame.at(0x8u)); G[1] = 0xBF000000u; F[2] = std::bit_cast<float>(G[1]); F[2] = psp_mul(F[20], F[2]); F[4] = static_cast<float>(static_cast<std::int32_t>(bits_of(F[0]))); F[0] = float_at(rt, frame.at(0xCu)); G[1] = 0x3F000000u; F[1] = std::bit_cast<float>(G[1]); F[2] = F[2] + F[1]; F[1] = static_cast<float>(static_cast<std::int32_t>(bits_of(F[0]))); F[0] = psp_mul(F[20], F[4]); G[18] = word(rt, frame.at(0x0u)); F[2] = psp_mul(F[2], F[4]); F[3] = psp_mul(F[1], F[21]); F[21] = F[21] / F[20]; F[4] = std::bit_cast<float>(trunc_to_word(F[0])); F[5] = std::bit_cast<float>(trunc_to_word(F[2])); F[1] = psp_mul(F[1], F[22]); F[0] = std::bit_cast<float>(trunc_to_word(F[3])); G[2] = bits_of(F[4]); G[17] = word(rt, frame.at(0x4u)); F[2] = std::bit_cast<float>(trunc_to_word(F[1])); G[19] = G[18] + G[2]; G[2] = bits_of(F[5]); G[6] = G[19]; G[18] = G[2] + G[18]; G[2] = bits_of(F[0]); G[4] = G[18]; G[16] = G[17] + G[2]; G[2] = bits_of(F[2]); G[7] = G[16]; G[17] = G[2] + G[17]; G[5] = G[17]; call_here(rt, ctx, 0x08B58A54u); G[6] = G[19]; G[7] = G[16]; G[5] = G[17]; G[4] = G[18]; call_here(rt, ctx, 0x08B58978u); G[1] = 0x40200000u; F[12] = std::bit_cast<float>(G[1]); F[13] = F[12]; F[12] = psp_mul(F[21], F[12]); G[1] = 0x3F800000u; F[14] = std::bit_cast<float>(G[1]); G[16] = G[17] + G[16]; G[19] = G[18] + G[19]; call_here(rt, ctx, 0x08B562E0u); G[1] = 0x3DAC0000u; G[1] = G[1] | 0x831u; F[12] = std::bit_cast<float>(G[1]); call_here(rt, ctx, 0x08B540E0u); G[4] = 0u; call_here(rt, ctx, 0x08B56A00u); G[4] = 0x1u; call_here(rt, ctx, 0x08B587F8u); G[4] = G[20]; call_here(rt, ctx, 0x08B567F4u); call_here(rt, ctx, 0x08B56510u); G[1] = 0x3F800000u; F[12] = std::bit_cast<float>(G[1]); G[1] = 0xBF800000u; F[14] = std::bit_cast<float>(G[1]); F[13] = F[12]; call_here(rt, ctx, 0x08B562E0u); G[4] = G[20]; call_here(rt, ctx, 0x08B566BCu); G[5] = 0x2u; G[4] = G[30]; call_here(rt, ctx, 0x08AF2930u); G[4] = 0x4u; call_here(rt, ctx, 0x08B58218u); G[4] = word(rt, G[23] + 0xB84u); G[3] = word(rt, G[4] + 0x0u); G[2] = word(rt, G[3] + 0x0u); { const std::uint32_t tg = G[2]; G[5] = G[30]; call_here(rt, ctx, tg); } G[4] = 0u; call_here(rt, ctx, 0x08B587F8u); G[4] = 0x70u; call_here(rt, ctx, 0x08B58874u); G[4] = 0x1u; call_here(rt, ctx, 0x08B58A74u); F[12] = F[22]; call_here(rt, ctx, 0x08B581BCu); G[4] = 0x4u; call_here(rt, ctx, 0x08B58218u); G[1] = 0x3F800000u; F[12] = std::bit_cast<float>(G[1]); call_here(rt, ctx, 0x08B581BCu); G[1] = 0x3F800000u; F[12] = std::bit_cast<float>(G[1]); call_here(rt, ctx, 0x08B540E0u); G[4] = word(rt, frame.at(0x0u)); G[5] = word(rt, frame.at(0x4u)); G[6] = word(rt, frame.at(0x8u)); G[7] = word(rt, frame.at(0xCu)); call_here(rt, ctx, 0x08B58A54u); G[5] = word(rt, frame.at(0x4u)); G[6] = word(rt, frame.at(0x8u)); G[7] = word(rt, frame.at(0xCu)); G[4] = word(rt, frame.at(0x0u)); call_here(rt, ctx, 0x08B58978u); call_here(rt, ctx, 0x08AFBF3Cu); G[4] = 0x2u; call_here(rt, ctx, 0x08B54FB8u); F[12] = F[22]; F[13] = F[22]; G[1] = 0x3F800000u; F[15] = std::bit_cast<float>(G[1]); F[14] = F[22]; call_here(rt, ctx, 0x08B5A838u); G[5] = G[16]; G[4] = G[18]; G[6] = G[18]; G[7] = G[17]; call_here(rt, ctx, 0x08B5547Cu); G[4] = G[19] + 0xFFFFFFFFu; G[6] = G[4]; G[5] = G[16]; G[7] = G[17]; G[16] = G[16] + 0xFFFFFFFFu; call_here(rt, ctx, 0x08B5547Cu); G[6] = G[19]; G[7] = G[16]; G[5] = G[16]; G[4] = G[18]; call_here(rt, ctx, 0x08B5547Cu); G[4] = G[30]; G[5] = G[21]; call_here(rt, ctx, 0x08AF2930u); G[4] = G[30]; G[5] = G[22]; call_here(rt, ctx, 0x08AF284Cu); G[5] = word(rt, frame.at(0x90u)); G[4] = G[30]; call_here(rt, ctx, 0x08AF2858u); G[4] = G[30]; call_here(rt, ctx, 0x08AF2864u); } } F[22] = float_at(rt, frame.at(0xD8u)); F[21] = float_at(rt, frame.at(0xD4u)); F[20] = float_at(rt, frame.at(0xD0u));  G[30] = word(rt, frame.at(0xC0u)); G[23] = word(rt, frame.at(0xBCu)); G[22] = word(rt, frame.at(0xB8u)); G[21] = word(rt, frame.at(0xB4u)); G[20] = word(rt, frame.at(0xB0u)); G[19] = word(rt, frame.at(0xACu)); G[18] = word(rt, frame.at(0xA8u)); G[17] = word(rt, frame.at(0xA4u)); G[16] = word(rt, frame.at(0xA0u)); }  } }
// 0x08BCCA54 (a0 = out): builds a new object of 0x4B0 bytes (0x08B62344) and fills it: the 0x08BA.. setters of its
// vectors and floats (+0x4 .. +0x38: 1000.0, 0.9, 200.0, 100.0 ...), the sub-objects at +0x3DC, +0x3EC, +0x3FC .. +0x49C
// through 0x08BC.., 0x08BCC.. and 0x08BCB.. constructors, the floats 0.1 and 0.5, and the zeroed fields of +0x4A4 .. +0x4AC.
// The object is stored at out's first word, returned in v0 = out, and its flags follow.
void func_08BCCA54(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x50u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {19u, 0x1Cu}, {20u, 0x20u}, {21u, 0x24u},
                                          {22u, 0x28u}, {23u, 0x2Cu}, {30u, 0x30u}, {52u, 0x40u}, {53u, 0x44u}, {54u, 0x48u},
                                          {55u, 0x4Cu}});
    put(rt, frame.at(0x34u), ctx.gpr[31]);
    put(rt, frame.at(0x4u), ctx.gpr[4]);
    const u32 arg_slot = frame.at(0x4u);

    // the new object: 0x4B0 bytes from the allocator
    ctx.gpr[4] = 0x4B0u;
    ctx.fpr[23] = std::bit_cast<float>(0x42C80000u);
    ctx.fpr[22] = std::bit_cast<float>(0x447A0000u);
    ctx.fpr[21] = std::bit_cast<float>(0x3F800000u);
    call_here(rt, ctx, 0x08B62344u);
    const u32 obj = ctx.gpr[2];
    ctx.gpr[16] = obj;
    ctx.gpr[4] = obj;
    call_here(rt, ctx, 0x08BA0210u);
    ctx.gpr[4] = obj;
    call_here(rt, ctx, 0x08BA0140u);
    const u32 sub4 = obj + 0x4u;
    ctx.gpr[17] = sub4;
    ctx.gpr[4] = obj;
    call_here(rt, ctx, 0x08BA1C34u);
    ctx.gpr[4] = sub4;
    call_here(rt, ctx, 0x08BA2360u);
    put_float(rt, obj + 0x4u, ctx.fpr[21]);
    ctx.gpr[4] = obj + 0x8u;
    call_here(rt, ctx, 0x08BA22D4u);
    put_float(rt, obj + 0x8u, std::bit_cast<float>(0x3F666666u));
    ctx.gpr[4] = obj + 0xCu;
    call_here(rt, ctx, 0x08BA21E4u);
    put_float(rt, obj + 0xCu, ctx.fpr[22]);
    ctx.gpr[4] = obj + 0x10u;
    call_here(rt, ctx, 0x08BA20F4u);
    put_float(rt, obj + 0x10u, ctx.fpr[21]);
    ctx.gpr[4] = obj + 0x14u;
    call_here(rt, ctx, 0x08BA2004u);
    ctx.gpr[4] = obj + 0x18u;
    put(rt, obj + 0x14u, 0u);
    call_here(rt, ctx, 0x08BA1F14u);
    put_float(rt, obj + 0x18u, std::bit_cast<float>(0x43480000u));
    ctx.gpr[4] = obj + 0x1Cu;
    call_here(rt, ctx, 0x08BA1E24u);
    ctx.gpr[4] = sub4;
    put(rt, obj + 0x1Cu, 0u);
    const u32 sub20 = obj + 0x20u;
    ctx.gpr[17] = sub20;
    call_here(rt, ctx, 0x08BA1BA8u);
    ctx.gpr[4] = sub20;
    call_here(rt, ctx, 0x08BA1704u);
    ctx.gpr[4] = obj + 0x30u;
    call_here(rt, ctx, 0x08BA1678u);
    put_float(rt, obj + 0x30u, ctx.fpr[23]);
    ctx.gpr[4] = obj + 0x34u;
    call_here(rt, ctx, 0x08BA1588u);
    put_float(rt, obj + 0x34u, ctx.fpr[22]);
    ctx.gpr[4] = obj + 0x38u;
    call_here(rt, ctx, 0x08BA1498u);
    ctx.gpr[4] = sub20;
    put(rt, obj + 0x38u, 0u);
    call_here(rt, ctx, 0x08BA1AB8u);

    // the sub-objects at +0x3DC and +0x3EC
    const u32 sub3dc = obj + 0x3DCu;
    ctx.gpr[18] = sub3dc;
    ctx.gpr[4] = obj + 0x3Cu;
    call_here(rt, ctx, 0x08BA3718u);
    ctx.gpr[4] = sub3dc;
    const u32 sub3ec = obj + 0x3ECu;
    ctx.gpr[17] = sub3ec;
    call_here(rt, ctx, 0x08B9FE44u);
    ctx.gpr[4] = sub3dc;
    call_here(rt, ctx, 0x08BA1964u);
    ctx.gpr[4] = sub3ec;
    call_here(rt, ctx, 0x08BC624Cu);
    ctx.fpr[20] = std::bit_cast<float>(0x3F000000u);
    ctx.gpr[2] = obj + 0x458u;
    put_float(rt, obj + 0x3ECu, ctx.fpr[21]);
    ctx.gpr[19] = obj + 0x3FCu;
    ctx.gpr[4] = sub3ec;
    put_float(rt, sub3ec + 0x4u, ctx.fpr[21]);
    ctx.gpr[18] = obj + 0x424u;
    ctx.gpr[23] = obj + 0x438u;
    put_float(rt, sub3ec + 0x8u, ctx.fpr[21]);
    ctx.gpr[20] = obj + 0x448u;
    ctx.gpr[21] = obj + 0x488u;
    put(rt, frame.at(0x0u), ctx.gpr[2]);
    ctx.gpr[22] = obj + 0x498u;
    ctx.gpr[30] = obj + 0x49Cu;
    put_float(rt, sub3ec + 0xCu, ctx.fpr[20]);
    call_here(rt, ctx, 0x08BCC9C8u);

    // the constructors of the blocks at +0x3FC .. +0x420, each with its own pointer
    ctx.gpr[4] = ctx.gpr[19];
    call_here(rt, ctx, 0x08BCBD68u);
    ctx.gpr[4] = obj + 0x400u;
    call_here(rt, ctx, 0x08BCBCDCu);
    ctx.gpr[4] = obj + 0x404u;
    call_here(rt, ctx, 0x08BCBBECu);
    ctx.gpr[4] = obj + 0x408u;
    call_here(rt, ctx, 0x08BCBAFCu);
    ctx.gpr[4] = obj + 0x40Cu;
    call_here(rt, ctx, 0x08BCBA0Cu);
    ctx.gpr[4] = obj + 0x410u;
    call_here(rt, ctx, 0x08BCB91Cu);
    ctx.gpr[4] = obj + 0x414u;
    call_here(rt, ctx, 0x08BCB82Cu);
    ctx.gpr[4] = obj + 0x418u;
    call_here(rt, ctx, 0x08BCB73Cu);
    ctx.gpr[4] = obj + 0x41Cu;
    call_here(rt, ctx, 0x08BCB64Cu);
    ctx.gpr[4] = obj + 0x420u;
    call_here(rt, ctx, 0x08BCB55Cu);
    const float tenth = std::bit_cast<float>(0x3DCCCCCDu);
    ctx.fpr[0] = tenth;
    put_float(rt, obj + 0x420u, tenth);
    ctx.gpr[4] = ctx.gpr[19];
    ctx.gpr[17] = obj + 0x468u;
    put_float(rt, obj + 0x408u, tenth);
    ctx.gpr[19] = obj + 0x478u;
    put_float(rt, obj + 0x410u, tenth);
    put_float(rt, obj + 0x418u, tenth);
    put_float(rt, obj + 0x41Cu, ctx.fpr[20]);
    put_float(rt, obj + 0x3FCu, ctx.fpr[21]);
    put_float(rt, obj + 0x400u, ctx.fpr[20]);
    put_float(rt, obj + 0x404u, ctx.fpr[20]);
    put_float(rt, obj + 0x40Cu, ctx.fpr[20]);
    put_float(rt, obj + 0x414u, ctx.fpr[20]);
    call_here(rt, ctx, 0x08BCC93Cu);
    ctx.gpr[4] = ctx.gpr[18];
    call_here(rt, ctx, 0x08BC5B70u);
    ctx.gpr[4] = obj + 0x434u;
    call_here(rt, ctx, 0x08BC5C54u);
    put(rt, obj + 0x424u, 0u);
    ctx.gpr[4] = ctx.gpr[18];
    put_float(rt, ctx.gpr[18] + 0xCu, ctx.fpr[21]);
    put(rt, ctx.gpr[18] + 0x4u, 0u);
    put(rt, ctx.gpr[18] + 0x8u, 0u);
    put_float(rt, obj + 0x434u, ctx.fpr[21]);
    call_here(rt, ctx, 0x08BCC84Cu);

    // the per-block finishers (0x08BBA094 after each constructor)
    ctx.gpr[4] = ctx.gpr[23];
    call_here(rt, ctx, 0x08BBA094u);
    ctx.gpr[4] = ctx.gpr[23];
    call_here(rt, ctx, 0x08BCC75Cu);
    ctx.gpr[4] = ctx.gpr[20];
    call_here(rt, ctx, 0x08BBA094u);
    ctx.gpr[4] = ctx.gpr[20];
    call_here(rt, ctx, 0x08BCC66Cu);
    ctx.gpr[4] = word(rt, frame.at(0x0u));
    call_here(rt, ctx, 0x08BBA094u);
    ctx.gpr[4] = word(rt, frame.at(0x0u));
    call_here(rt, ctx, 0x08BCC57Cu);
    ctx.gpr[4] = ctx.gpr[17];
    call_here(rt, ctx, 0x08BBA094u);
    ctx.gpr[4] = ctx.gpr[17];
    call_here(rt, ctx, 0x08BCC48Cu);
    ctx.gpr[4] = ctx.gpr[19];
    call_here(rt, ctx, 0x08BBA094u);
    ctx.gpr[4] = ctx.gpr[19];
    call_here(rt, ctx, 0x08BCC39Cu);
    ctx.gpr[4] = ctx.gpr[21];
    call_here(rt, ctx, 0x08BBA094u);
    ctx.gpr[4] = ctx.gpr[21];
    call_here(rt, ctx, 0x08BCC2ACu);
    ctx.gpr[4] = ctx.gpr[22];
    call_here(rt, ctx, 0x08BBA1DCu);
    ctx.gpr[4] = ctx.gpr[22];
    call_here(rt, ctx, 0x08BCC1BCu);

    // the last block at +0x49C .. +0x4A8 and the zeroed fields
    ctx.gpr[4] = ctx.gpr[30];
    call_here(rt, ctx, 0x08BC52E0u);
    put_float(rt, obj + 0x49Cu, ctx.fpr[23]);
    ctx.gpr[4] = obj + 0x4A0u;
    call_here(rt, ctx, 0x08BC53B0u);
    put_float(rt, obj + 0x4A0u, ctx.fpr[22]);
    ctx.gpr[4] = obj + 0x4A4u;
    call_here(rt, ctx, 0x08BC5480u);
    ctx.gpr[4] = obj + 0x4A8u;
    put(rt, obj + 0x4A4u, 0u);
    call_here(rt, ctx, 0x08BC5550u);
    ctx.gpr[4] = ctx.gpr[30];
    store8(obj + 0x4A8u, 0u);
    call_here(rt, ctx, 0x08BCC0CCu);
    ctx.gpr[5] = obj;
    put(rt, obj + 0x4ACu, 0u);
    ctx.gpr[6] = 0u;
    ctx.gpr[4] = word(rt, arg_slot);
    put(rt, ctx.gpr[4] + 0x0u, 0u);
    ctx.gpr[3] = word(rt, arg_slot);
    put(rt, ctx.gpr[3] + 0x4u, 0u);
    store8(ctx.gpr[3] + 0x8u, 0u);
    call_here(rt, ctx, 0x08BBD0E4u);
    ctx.gpr[2] = 1u;
    ctx.gpr[3] = word(rt, arg_slot);
    store8(ctx.gpr[3] + 0x8u, ctx.gpr[2]);
    ctx.gpr[2] = word(rt, arg_slot);
}
void func_08B06C10(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0xF0u); put(rt, frame.at(0xC4u), G[21]); put(rt, frame.at(0xC0u), G[20]); put(rt, frame.at(0xB4u), G[17]); put(rt, frame.at(0xD4u), G[31]); put(rt, frame.at(0xD0u), G[30]); put(rt, frame.at(0xCCu), G[23]); put(rt, frame.at(0xC8u), G[22]); put(rt, frame.at(0xBCu), G[19]); put(rt, frame.at(0xB8u), G[18]); auto &F = ctx.fpr; G[2] = G[6] + 0x18u; G[21] = G[7]; G[20] = G[6]; G[17] = G[4]; G[4] = G[8] + 0x20u; put(rt, frame.at(0xA4u), G[5]); G[5] = G[2]; put(rt, frame.at(0xA8u), G[9]); put(rt, frame.at(0xACu), G[10]); G[30] = G[20] + 0xCu; G[23] = frame.at(0x6Cu); G[22] = G[8]; G[19] = G[17] + 0xE0u; G[18] = G[17] + 0x70u; put(rt, frame.at(0xB0u), G[16]); put_float(rt, frame.at(0xECu), F[23]); F[23] = F[13]; put_float(rt, frame.at(0xE8u), F[22]); F[22] = F[12]; put_float(rt, frame.at(0xE4u), F[21]); G[1] = 0xFF7F0000u; G[1] = G[1] | 0xFFFFu; F[21] = std::bit_cast<float>(G[1]); put_float(rt, frame.at(0xE0u), F[20]); G[1] = 0x3F800000u; F[20] = std::bit_cast<float>(G[1]); put(rt, frame.at(0xA0u), G[2]); call_here(rt, ctx, 0x08BDCCB8u); G[4] = frame.at(0x48u); G[5] = G[21] + 0x20u; put(rt, frame.at(0x48u), G[2]); put(rt, frame.at(0x4Cu), G[3]); put(rt, frame.at(0x90u), G[2]); put(rt, frame.at(0x94u), G[3]); call_here(rt, ctx, 0x08C4AC70u); G[4] = frame.at(0x50u); G[5] = G[30]; put(rt, frame.at(0x50u), G[2]); put(rt, frame.at(0x54u), G[3]); put(rt, frame.at(0x90u), G[2]); put(rt, frame.at(0x94u), G[3]); call_here(rt, ctx, 0x08C4ACACu); G[16] = G[2]; put(rt, frame.at(0x5Cu), G[3]); G[4] = frame.at(0x78u); put(rt, frame.at(0x94u), G[3]); put(rt, frame.at(0x90u), G[2]); put(rt, frame.at(0x58u), G[2]); G[2] = word(rt, G[2] + 0x0u); G[6] = word(rt, G[2] + 0x4u); G[5] = word(rt, G[2] + 0x0u); call_here(rt, ctx, 0x08BAE2FCu); G[6] = word(rt, G[16] + 0x4u); G[4] = G[23]; G[5] = frame.at(0x78u); call_here(rt, ctx, 0x08BAC428u); G[6] = word(rt, frame.at(0x5Cu)); G[5] = G[23]; G[4] = frame.at(0x60u); call_here(rt, ctx, 0x08BAC428u); G[4] = G[30]; G[5] = G[17]; put_float(rt, G[17] + 0x0u, F[20]); put(rt, G[17] + 0x8u, 0u); put(rt, G[17] + 0x4u, 0u); call_here(rt, ctx, 0x08BAE264u); G[6] = G[3]; G[5] = G[2]; G[4] = G[17] + 0xCu; put(rt, frame.at(0x94u), G[3]); put(rt, frame.at(0x44u), G[3]); put(rt, frame.at(0x90u), G[2]); put(rt, frame.at(0x40u), G[2]); call_here(rt, ctx, 0x08BAE2B0u); G[4] = G[17]; call_here(rt, ctx, 0x08C46D64u); G[5] = G[2]; G[4] = G[17] + 0x18u; put(rt, frame.at(0x14u), G[2]); call_here(rt, ctx, 0x08BAE364u); G[5] = G[17]; G[4] = word(rt, frame.at(0xA0u)); call_here(rt, ctx, 0x08BAE264u); G[4] = frame.at(0x38u); put(rt, frame.at(0x3Cu), G[3]); put(rt, frame.at(0x94u), G[3]); put(rt, frame.at(0x38u), G[2]); put(rt, frame.at(0x90u), G[2]); call_here(rt, ctx, 0x08C4ACC8u); G[4] = frame.at(0x78u); put(rt, frame.at(0x10u), G[2]); G[6] = word(rt, G[2] + 0x4u); G[5] = word(rt, G[2] + 0x0u); call_here(rt, ctx, 0x08BAE2B0u); G[4] = G[17] + 0x24u; G[5] = frame.at(0x78u); call_here(rt, ctx, 0x08BAE364u); F[12] = F[22]; F[13] = F[23]; F[0] = float_at(rt, G[20] + 0x34u); F[14] = float_at(rt, frame.at(0x60u)); G[4] = G[17]; put_float(rt, G[17] + 0x68u, F[21]); G[5] = G[21]; G[6] = G[22]; put_float(rt, G[17] + 0x60u, F[0]); call_here(rt, ctx, 0x08B061D8u); G[3] = 0xFFFu; G[2] = word(rt, G[17] + 0x6Cu); put_float(rt, G[17] + 0x64u, F[0]); G[6] = G[22]; G[2] = (G[2] & ~0xFFFu) | ((G[3] << 0) & 0xFFFu); G[3] = word(rt, frame.at(0xA8u)); G[7] = word(rt, frame.at(0xA4u)); G[4] = G[17]; G[2] = (G[2] & ~0x3FF000u) | ((G[3] << 12) & 0x3FF000u); G[3] = word(rt, frame.at(0xACu)); G[5] = G[21]; G[2] = (G[2] & ~0xFFC00000u) | ((G[3] << 22) & 0xFFC00000u); put(rt, G[17] + 0x6Cu, G[2]); call_here(rt, ctx, 0x08B06978u); G[4] = G[30]; put_float(rt, G[18] + 0x4u, F[20]); G[5] = G[18]; put(rt, G[18] + 0x8u, 0u); put(rt, G[17] + 0x70u, 0u); call_here(rt, ctx, 0x08BAE264u); G[6] = G[3]; G[5] = G[2]; G[4] = G[17] + 0x7Cu; put(rt, frame.at(0x94u), G[3]); put(rt, frame.at(0x34u), G[3]); put(rt, frame.at(0x90u), G[2]); put(rt, frame.at(0x30u), G[2]); call_here(rt, ctx, 0x08BAE2B0u); G[4] = G[18]; call_here(rt, ctx, 0x08C46D64u); G[5] = G[2]; G[4] = G[17] + 0x88u; put(rt, frame.at(0xCu), G[2]); call_here(rt, ctx, 0x08BAE364u); G[5] = G[18]; G[4] = word(rt, frame.at(0xA0u)); call_here(rt, ctx, 0x08BAE264u); G[4] = frame.at(0x28u); put(rt, frame.at(0x2Cu), G[3]); put(rt, frame.at(0x94u), G[3]); put(rt, frame.at(0x28u), G[2]); put(rt, frame.at(0x90u), G[2]); call_here(rt, ctx, 0x08C4ACC8u); G[4] = frame.at(0x78u); put(rt, frame.at(0x8u), G[2]); G[6] = word(rt, G[2] + 0x4u); G[5] = word(rt, G[2] + 0x0u); call_here(rt, ctx, 0x08BAE2B0u); G[4] = G[17] + 0x94u; G[5] = frame.at(0x78u); call_here(rt, ctx, 0x08BAE364u); F[12] = F[22]; F[13] = F[23]; F[0] = float_at(rt, G[20] + 0x38u); F[14] = float_at(rt, frame.at(0x64u)); G[4] = G[18]; put_float(rt, G[18] + 0x68u, F[21]); G[5] = G[21]; G[6] = G[22]; put_float(rt, G[18] + 0x60u, F[0]); call_here(rt, ctx, 0x08B061D8u); G[3] = 0xFFFu; G[2] = word(rt, G[18] + 0x6Cu); put_float(rt, G[18] + 0x64u, F[0]); G[6] = G[22]; G[2] = (G[2] & ~0xFFFu) | ((G[3] << 0) & 0xFFFu); G[3] = word(rt, frame.at(0xA8u)); G[4] = G[18]; G[5] = G[21]; G[2] = (G[2] & ~0x3FF000u) | ((G[3] << 12) & 0x3FF000u); G[3] = word(rt, frame.at(0xACu)); G[2] = (G[2] & ~0xFFC00000u) | ((G[3] << 22) & 0xFFC00000u); put(rt, G[18] + 0x6Cu, G[2]); G[7] = word(rt, frame.at(0xA4u)); call_here(rt, ctx, 0x08B06978u); put_float(rt, G[19] + 0x8u, F[20]); G[4] = G[30]; G[5] = G[19]; put(rt, G[19] + 0x4u, 0u); put(rt, G[17] + 0xE0u, 0u); call_here(rt, ctx, 0x08BAE264u); G[6] = G[3]; G[5] = G[2]; G[4] = G[17] + 0xECu; put(rt, frame.at(0x94u), G[3]); put(rt, frame.at(0x24u), G[3]); put(rt, frame.at(0x90u), G[2]); put(rt, frame.at(0x20u), G[2]); call_here(rt, ctx, 0x08BAE2B0u); G[4] = G[19]; call_here(rt, ctx, 0x08C46D64u); G[5] = G[2]; G[4] = G[17] + 0xF8u; put(rt, frame.at(0x4u), G[2]); call_here(rt, ctx, 0x08BAE364u); G[5] = G[19]; G[4] = word(rt, frame.at(0xA0u)); call_here(rt, ctx, 0x08BAE264u); G[4] = frame.at(0x18u); put(rt, frame.at(0x1Cu), G[3]); put(rt, frame.at(0x94u), G[3]); put(rt, frame.at(0x18u), G[2]); put(rt, frame.at(0x90u), G[2]); call_here(rt, ctx, 0x08C4ACC8u); G[4] = frame.at(0x78u); put(rt, frame.at(0x0u), G[2]); G[6] = word(rt, G[2] + 0x4u); G[5] = word(rt, G[2] + 0x0u); call_here(rt, ctx, 0x08BAE2B0u); G[4] = G[17] + 0x104u; G[5] = frame.at(0x78u); call_here(rt, ctx, 0x08BAE364u); F[0] = float_at(rt, G[20] + 0x3Cu); F[12] = F[22]; F[13] = F[23]; F[14] = float_at(rt, frame.at(0x68u)); G[4] = G[19]; G[5] = G[21]; put_float(rt, G[19] + 0x68u, F[21]); G[6] = G[22]; put_float(rt, G[19] + 0x60u, F[0]); call_here(rt, ctx, 0x08B061D8u); G[3] = 0xFFFu; G[2] = word(rt, G[19] + 0x6Cu); put_float(rt, G[19] + 0x64u, F[0]); G[4] = G[19]; G[2] = (G[2] & ~0xFFFu) | ((G[3] << 0) & 0xFFFu); G[3] = word(rt, frame.at(0xA8u)); G[5] = G[21]; G[6] = G[22]; G[2] = (G[2] & ~0x3FF000u) | ((G[3] << 12) & 0x3FF000u); G[3] = word(rt, frame.at(0xACu)); G[2] = (G[2] & ~0xFFC00000u) | ((G[3] << 22) & 0xFFC00000u); put(rt, G[19] + 0x6Cu, G[2]); G[7] = word(rt, frame.at(0xA4u)); call_here(rt, ctx, 0x08B06978u); G[16] = word(rt, frame.at(0xB0u)); F[23] = float_at(rt, frame.at(0xECu)); F[22] = float_at(rt, frame.at(0xE8u)); F[21] = float_at(rt, frame.at(0xE4u)); F[20] = float_at(rt, frame.at(0xE0u)); G[2] = 0x3u;  G[21] = word(rt, frame.at(0xC4u)); G[20] = word(rt, frame.at(0xC0u)); G[17] = word(rt, frame.at(0xB4u)); G[30] = word(rt, frame.at(0xD0u)); G[23] = word(rt, frame.at(0xCCu)); G[22] = word(rt, frame.at(0xC8u)); G[19] = word(rt, frame.at(0xBCu)); G[18] = word(rt, frame.at(0xB8u)); }  } }
// 0x08B07630 (a0 = the object filled, a1 = a further argument of the 0x08B06978 calls, a2 = the source,
// a3 / t0 = two more sources, t1 / t2 / t3 = three flag fields, f12 / f13 = two floats; v0 = 1 when the source's
// float +0x28 is zero, else 3): the object is a series of 0x70-byte blocks, each one described by
// 0x08B06978(block, a3, t0, a1) at its end. The first block starts with the source's vector +0, its +0xC / +0x18 /
// +0x24 take the pairs 0x08BAE2B0() builds from the vectors 0x08BAE264(source + 0xC / +0x18, vector) returns (the
// second of them through 0x08C4ACC8() and a scratch block), its +0x60 float is the source's +0x34, its +0x64 is the
// float 0x08B060E8(object, source, a3, t0) returns (with +0x68 cleared and f12 / f13 as they came in) and its flag
// word +0x6C gets the low 12 bits set with t1 in 12-21 and t2 in 22-31. When the source's float +0x28 is zero it
// stops there; otherwise 0x08B0562C() puts two vectors at frame +0x48 / +0x54 and the two blocks at +0x70 and +0xE0
// are built the same way from them, with +0x60 = the source's +0x38 / +0x3C, +0x68 = that weight, +0x64 = the sum
// (d(+0) + d(+0xC)) + (d(+0x18) + d(+0x24)) of the distances 0x08BBBEC4() takes to a3 +0x38 / +0x50 and t0 +0x38 /
// +0x50, and the flag word with t3 (first block) or 0xFFF in its low 12 bits, t1 in 12-21 and t2 in 22-31.
void func_08B07630(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x100u); put(rt, frame.at(0xE4u), G[31]); put(rt, frame.at(0xE0u), G[30]); put(rt, frame.at(0xDCu), G[23]); put(rt, frame.at(0xCCu), G[19]); put(rt, frame.at(0xD8u), G[22]); put(rt, frame.at(0xD4u), G[21]); put(rt, frame.at(0xD0u), G[20]); put(rt, frame.at(0xC8u), G[18]); put(rt, frame.at(0xC4u), G[17]); put(rt, frame.at(0xC0u), G[16]); auto &F = ctx.fpr; G[30] = G[4]; G[23] = G[6]; G[4] = G[23] + 0xCu; G[19] = G[7]; put_float(rt, frame.at(0xFCu), F[23]); put_float(rt, frame.at(0xF4u), F[21]); F[21] = F[13]; put_float(rt, frame.at(0xF0u), F[20]); F[20] = F[12]; put_float(rt, frame.at(0xF8u), F[22]); G[2] = word(rt, G[6] + 0x0u); G[3] = word(rt, G[6] + 0x4u); G[6] = word(rt, G[6] + 0x8u); put(rt, frame.at(0x94u), G[4]); put(rt, G[30] + 0x0u, G[2]); G[4] = word(rt, frame.at(0x94u)); put(rt, frame.at(0x98u), G[5]); G[5] = G[23]; put(rt, G[30] + 0x4u, G[3]); put(rt, frame.at(0x9Cu), G[8]); put(rt, G[30] + 0x8u, G[6]); put(rt, frame.at(0xA0u), G[9]); put(rt, frame.at(0xA4u), G[10]); put(rt, frame.at(0xA8u), G[11]); call_here(rt, ctx, 0x08BAE264u); G[8] = G[3]; G[7] = G[2]; G[6] = G[3]; G[5] = G[2]; G[4] = G[30] + 0xCu; put(rt, frame.at(0x74u), G[3]); G[3] = G[23] + 0x18u; put(rt, frame.at(0x44u), G[8]); put(rt, frame.at(0x40u), G[7]); put(rt, frame.at(0x90u), G[3]); put(rt, frame.at(0x70u), G[2]); call_here(rt, ctx, 0x08BAE2B0u); G[4] = G[23]; call_here(rt, ctx, 0x08C46D64u); G[5] = G[2]; G[4] = G[30] + 0x18u; put(rt, frame.at(0x14u), G[2]); call_here(rt, ctx, 0x08BAE364u); G[5] = G[23]; G[4] = word(rt, frame.at(0x90u)); call_here(rt, ctx, 0x08BAE264u); G[4] = frame.at(0x38u); put(rt, frame.at(0x3Cu), G[3]); put(rt, frame.at(0x74u), G[3]); put(rt, frame.at(0x38u), G[2]); put(rt, frame.at(0x70u), G[2]); call_here(rt, ctx, 0x08C4ACC8u); G[4] = frame.at(0x60u); put(rt, frame.at(0x10u), G[2]); G[6] = word(rt, G[2] + 0x4u); G[5] = word(rt, G[2] + 0x0u); call_here(rt, ctx, 0x08BAE2B0u); G[4] = G[30] + 0x24u; G[5] = frame.at(0x60u); call_here(rt, ctx, 0x08BAE364u); F[0] = float_at(rt, G[23] + 0x34u); F[12] = F[20]; F[13] = F[21]; put(rt, G[30] + 0x68u, 0u); G[4] = G[30]; G[5] = G[23]; put_float(rt, G[30] + 0x60u, F[0]); G[6] = G[19]; G[7] = word(rt, frame.at(0x9Cu)); call_here(rt, ctx, 0x08B060E8u); put_float(rt, G[30] + 0x64u, F[0]); G[3] = 0xFFFu; G[2] = word(rt, G[30] + 0x6Cu); G[4] = word(rt, frame.at(0xA0u)); G[5] = word(rt, frame.at(0xA4u)); G[2] = (G[2] & ~0xFFFu) | ((G[3] << 0) & 0xFFFu); G[2] = (G[2] & ~0x3FF000u) | ((G[4] << 12) & 0x3FF000u); G[2] = (G[2] & ~0xFFC00000u) | ((G[5] << 22) & 0xFFC00000u); put(rt, G[30] + 0x6Cu, G[2]); G[4] = G[30]; G[5] = G[19]; G[6] = word(rt, frame.at(0x9Cu)); G[7] = word(rt, frame.at(0x98u)); call_here(rt, ctx, 0x08B06978u); F[23] = float_at(rt, G[23] + 0x28u); F[0] = std::bit_cast<float>(0u); ctx.set_fpu_condition(F[23] == F[0]); { const bool tk = ctx.fpu_condition(); G[2] = 0x1u; if (!tk) { G[17] = frame.at(0x48u); G[5] = G[17]; G[6] = frame.at(0x54u); G[4] = G[23]; call_here(rt, ctx, 0x08B0562Cu); G[2] = word(rt, frame.at(0x48u)); G[6] = word(rt, frame.at(0x50u)); G[3] = word(rt, frame.at(0x4Cu)); put(rt, G[30] + 0x70u, G[2]); G[16] = G[30] + 0x70u; G[5] = G[17]; G[4] = word(rt, frame.at(0x94u)); put(rt, G[16] + 0x8u, G[6]); G[21] = G[30] + 0x7Cu; G[22] = G[30] + 0x88u; put(rt, G[16] + 0x4u, G[3]); call_here(rt, ctx, 0x08BAE264u); G[8] = G[3]; G[7] = G[2]; G[6] = G[3]; G[5] = G[2]; put(rt, frame.at(0x74u), G[3]); G[3] = G[19] + 0x38u; G[4] = G[21]; put(rt, frame.at(0x70u), G[2]); G[2] = G[19] + 0x50u; G[20] = G[30] + 0x94u; put(rt, frame.at(0x8Cu), G[3]); G[18] = G[30] + 0xE0u; put(rt, frame.at(0x88u), G[2]); G[3] = word(rt, frame.at(0x9Cu)); G[2] = word(rt, frame.at(0x9Cu)); put(rt, frame.at(0x34u), G[8]); G[3] = G[3] + 0x38u; G[2] = G[2] + 0x50u; put(rt, frame.at(0x30u), G[7]); put(rt, frame.at(0x84u), G[3]); put(rt, frame.at(0x80u), G[2]); call_here(rt, ctx, 0x08BAE2B0u); G[4] = G[17]; call_here(rt, ctx, 0x08C46D64u); G[5] = G[2]; G[4] = G[22]; put(rt, frame.at(0xCu), G[2]); call_here(rt, ctx, 0x08BAE364u); G[5] = G[17]; G[4] = word(rt, frame.at(0x90u)); G[17] = G[30] + 0xECu; call_here(rt, ctx, 0x08BAE264u); G[5] = G[30] + 0xF8u; G[4] = frame.at(0x28u); put(rt, frame.at(0xACu), G[5]); G[5] = G[30] + 0x104u; put(rt, frame.at(0x2Cu), G[3]); put(rt, frame.at(0x74u), G[3]); put(rt, frame.at(0xB0u), G[5]); put(rt, frame.at(0x28u), G[2]); put(rt, frame.at(0x70u), G[2]); call_here(rt, ctx, 0x08C4ACC8u); G[4] = frame.at(0x60u); put(rt, frame.at(0x8u), G[2]); G[6] = word(rt, G[2] + 0x4u); G[5] = word(rt, G[2] + 0x0u); call_here(rt, ctx, 0x08BAE2B0u); G[4] = G[20]; G[5] = frame.at(0x60u); call_here(rt, ctx, 0x08BAE364u); F[0] = float_at(rt, G[23] + 0x38u); put_float(rt, G[16] + 0x68u, F[23]); G[4] = G[16]; G[5] = word(rt, frame.at(0x8Cu)); put_float(rt, G[16] + 0x60u, F[0]); call_here(rt, ctx, 0x08BBBEC4u); G[5] = word(rt, frame.at(0x88u)); G[4] = G[21]; F[21] = F[0]; call_here(rt, ctx, 0x08BBBEC4u); G[5] = word(rt, frame.at(0x84u)); G[4] = G[22]; F[22] = F[0]; call_here(rt, ctx, 0x08BBBEC4u); F[20] = F[0]; G[5] = word(rt, frame.at(0x80u)); G[4] = G[20]; F[21] = F[21] + F[22]; call_here(rt, ctx, 0x08BBBEC4u); F[20] = F[20] + F[0]; G[3] = word(rt, frame.at(0xA8u)); G[2] = word(rt, G[16] + 0x6Cu); G[5] = word(rt, frame.at(0xA0u)); F[21] = F[21] + F[20]; G[2] = (G[2] & ~0xFFFu) | ((G[3] << 0) & 0xFFFu); G[3] = word(rt, frame.at(0xA4u)); G[7] = word(rt, frame.at(0x98u)); put_float(rt, G[16] + 0x64u, F[21]); G[2] = (G[2] & ~0x3FF000u) | ((G[5] << 12) & 0x3FF000u); G[2] = (G[2] & ~0xFFC00000u) | ((G[3] << 22) & 0xFFC00000u); G[6] = word(rt, frame.at(0x9Cu)); G[4] = G[16]; G[5] = G[19]; put(rt, G[16] + 0x6Cu, G[2]); call_here(rt, ctx, 0x08B06978u); G[5] = frame.at(0x54u); G[6] = word(rt, frame.at(0x5Cu)); G[3] = word(rt, frame.at(0x58u)); G[2] = word(rt, frame.at(0x54u)); G[4] = word(rt, frame.at(0x94u)); put(rt, G[30] + 0xE0u, G[2]); put(rt, G[18] + 0x8u, G[6]); put(rt, G[18] + 0x4u, G[3]); call_here(rt, ctx, 0x08BAE264u); G[6] = G[3]; G[5] = G[2]; G[4] = G[17]; put(rt, frame.at(0x74u), G[3]); put(rt, frame.at(0x24u), G[3]); put(rt, frame.at(0x70u), G[2]); put(rt, frame.at(0x20u), G[2]); call_here(rt, ctx, 0x08BAE2B0u); G[4] = frame.at(0x54u); call_here(rt, ctx, 0x08C46D64u); G[4] = word(rt, frame.at(0xACu)); G[5] = G[2]; put(rt, frame.at(0x4u), G[2]); call_here(rt, ctx, 0x08BAE364u); G[5] = frame.at(0x54u); G[4] = word(rt, frame.at(0x90u)); call_here(rt, ctx, 0x08BAE264u); G[4] = frame.at(0x18u); put(rt, frame.at(0x1Cu), G[3]); put(rt, frame.at(0x74u), G[3]); put(rt, frame.at(0x18u), G[2]); put(rt, frame.at(0x70u), G[2]); call_here(rt, ctx, 0x08C4ACC8u); G[4] = frame.at(0x60u); put(rt, frame.at(0x0u), G[2]); G[6] = word(rt, G[2] + 0x4u); G[5] = word(rt, G[2] + 0x0u); call_here(rt, ctx, 0x08BAE2B0u); G[4] = word(rt, frame.at(0xB0u)); G[5] = frame.at(0x60u); call_here(rt, ctx, 0x08BAE364u); F[0] = float_at(rt, G[23] + 0x3Cu); put_float(rt, G[18] + 0x68u, F[23]); G[4] = G[18]; G[5] = word(rt, frame.at(0x8Cu)); put_float(rt, G[18] + 0x60u, F[0]); call_here(rt, ctx, 0x08BBBEC4u); G[5] = word(rt, frame.at(0x88u)); G[4] = G[17]; F[21] = F[0]; call_here(rt, ctx, 0x08BBBEC4u); G[4] = word(rt, frame.at(0xACu)); G[5] = word(rt, frame.at(0x84u)); F[22] = F[0]; call_here(rt, ctx, 0x08BBBEC4u); F[20] = F[0]; G[4] = word(rt, frame.at(0xB0u)); G[5] = word(rt, frame.at(0x80u)); F[21] = F[21] + F[22]; call_here(rt, ctx, 0x08BBBEC4u); F[20] = F[20] + F[0]; G[3] = word(rt, frame.at(0xA8u)); G[2] = word(rt, G[18] + 0x6Cu); G[4] = G[18]; F[21] = F[21] + F[20]; G[2] = (G[2] & ~0xFFFu) | ((G[3] << 0) & 0xFFFu); G[3] = word(rt, frame.at(0xA0u)); G[5] = G[19]; G[2] = (G[2] & ~0x3FF000u) | ((G[3] << 12) & 0x3FF000u); G[3] = word(rt, frame.at(0xA4u)); put_float(rt, G[18] + 0x64u, F[21]); G[2] = (G[2] & ~0xFFC00000u) | ((G[3] << 22) & 0xFFC00000u); G[6] = word(rt, frame.at(0x9Cu)); G[7] = word(rt, frame.at(0x98u)); put(rt, G[18] + 0x6Cu, G[2]); call_here(rt, ctx, 0x08B06978u); G[2] = 0x3u; } } F[23] = float_at(rt, frame.at(0xFCu)); F[22] = float_at(rt, frame.at(0xF8u)); F[21] = float_at(rt, frame.at(0xF4u)); F[20] = float_at(rt, frame.at(0xF0u));  G[30] = word(rt, frame.at(0xE0u)); G[23] = word(rt, frame.at(0xDCu)); G[19] = word(rt, frame.at(0xCCu)); G[22] = word(rt, frame.at(0xD8u)); G[21] = word(rt, frame.at(0xD4u)); G[20] = word(rt, frame.at(0xD0u)); G[18] = word(rt, frame.at(0xC8u)); G[17] = word(rt, frame.at(0xC4u)); G[16] = word(rt, frame.at(0xC0u)); }  } }
void func_088CAC4C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x110u); put(rt, frame.at(0xD8u), G[18]); put(rt, frame.at(0xD4u), G[17]); put(rt, frame.at(0xD0u), G[16]); put(rt, frame.at(0xF4u), G[31]); put(rt, frame.at(0xF0u), G[30]); put(rt, frame.at(0xECu), G[23]); put(rt, frame.at(0xE8u), G[22]); put(rt, frame.at(0xE4u), G[21]); put(rt, frame.at(0xE0u), G[20]); put(rt, frame.at(0xDCu), G[19]); auto &F = ctx.fpr; G[18] = G[5]; G[5] = 0x9u; G[17] = G[6]; G[16] = G[4]; put_float(rt, frame.at(0x108u), F[22]); F[22] = F[12]; put_float(rt, frame.at(0x104u), F[21]); put_float(rt, frame.at(0x100u), F[20]); G[4] = word(rt, G[4] + 0xCu); G[3] = word(rt, G[4] + 0x0u); G[2] = word(rt, G[3] + 0x18u); { const std::uint32_t tg = G[2]; put(rt, frame.at(0xC4u), G[5]); call_here(rt, ctx, tg); } { const bool tk = G[2] != 0u; G[4] = word(rt, G[16] + 0xCu); if (!tk) { G[5] = 0x2u; put(rt, frame.at(0xC4u), G[5]); G[3] = word(rt, G[4] + 0x0u); G[2] = word(rt, G[3] + 0x18u); { const std::uint32_t tg = G[2]; call_here(rt, ctx, tg); } G[4] = word(rt, frame.at(0xC4u)); G[3] = 0x6u; if (G[2] == 0u) G[4] = G[3]; put(rt, frame.at(0xC4u), G[4]); G[4] = word(rt, G[16] + 0xCu); } } G[5] = 0x8u; put(rt, frame.at(0xC0u), G[5]); G[3] = word(rt, G[4] + 0x0u); G[2] = word(rt, G[3] + 0x18u); { const std::uint32_t tg = G[2]; call_here(rt, ctx, tg); } { const bool tk = G[2] != 0u; F[13] = F[22]; if (!tk) { G[4] = word(rt, G[16] + 0xCu); G[5] = 0x1u; put(rt, frame.at(0xC0u), G[5]); G[3] = word(rt, G[4] + 0x0u); G[2] = word(rt, G[3] + 0x18u); { const std::uint32_t tg = G[2]; call_here(rt, ctx, tg); } G[4] = word(rt, frame.at(0xC0u)); G[3] = 0x6u; if (G[2] == 0u) G[4] = G[3]; put(rt, frame.at(0xC0u), G[4]); F[13] = F[22]; } } F[12] = std::bit_cast<float>(0u); G[6] = word(rt, G[16] + 0x30u); G[7] = word(rt, G[16] + 0x34u); G[5] = word(rt, frame.at(0xC4u)); G[4] = G[16]; G[8] = frame.at(0x70u); G[9] = frame.at(0x90u); call_here(rt, ctx, 0x088CA2BCu); put(rt, G[16] + 0x30u, G[2]); F[13] = F[22]; F[12] = std::bit_cast<float>(0u); put(rt, G[16] + 0x34u, G[3]); G[6] = G[2]; G[7] = G[3]; G[5] = word(rt, frame.at(0xC0u)); G[4] = G[16]; G[8] = frame.at(0x80u); G[9] = 0u; call_here(rt, ctx, 0x088CA2BCu); G[1] = 0x3F800000u; F[20] = std::bit_cast<float>(G[1]); F[13] = F[22] + F[20]; put(rt, G[16] + 0x30u, G[2]); F[12] = std::bit_cast<float>(0u); G[7] = G[3]; put(rt, G[16] + 0x34u, G[3]); G[8] = frame.at(0x60u); G[9] = 0u; G[5] = word(rt, frame.at(0xC4u)); G[6] = G[2]; G[4] = G[16]; call_here(rt, ctx, 0x088CA2BCu); F[1] = float_at(rt, frame.at(0x84u)); F[2] = float_at(rt, frame.at(0x88u)); F[3] = float_at(rt, frame.at(0x8Cu)); F[0] = float_at(rt, frame.at(0x80u)); G[4] = frame.at(0x50u); put(rt, G[16] + 0x30u, G[2]); G[5] = G[4]; G[2] = G[17] << 9; put(rt, G[16] + 0x34u, G[3]); G[6] = frame.at(0x70u); G[17] = G[17] << 3; put_float(rt, frame.at(0x54u), F[1]); G[23] = G[18] << 10; G[22] = G[18] << 4; put_float(rt, frame.at(0x58u), F[2]); G[30] = frame.at(0x30u); G[21] = frame.at(0x40u); put_float(rt, frame.at(0x5Cu), F[3]); G[19] = frame.at(0xB0u); G[18] = 0u; put_float(rt, frame.at(0x50u), F[0]); put(rt, frame.at(0xCCu), G[2]); put(rt, frame.at(0xC8u), G[17]); call_here(rt, ctx, 0x08B4A8D4u); G[4] = frame.at(0xA0u); F[0] = float_at(rt, frame.at(0x50u)); G[3] = word(rt, frame.at(0xCCu)); G[2] = word(rt, frame.at(0xC8u)); put_float(rt, frame.at(0xA0u), F[0]); G[17] = 0u; G[20] = G[3] - G[2]; F[0] = float_at(rt, frame.at(0x54u)); put_float(rt, frame.at(0xA4u), F[0]); F[0] = float_at(rt, frame.at(0x58u)); put_float(rt, frame.at(0xA8u), F[0]); F[0] = float_at(rt, frame.at(0x5Cu)); put_float(rt, frame.at(0xACu), F[0]); call_here(rt, ctx, 0x08B4A744u); F[0] = std::sqrt(F[0]); G[4] = frame.at(0xA0u); G[1] = 0x41A00000u; F[1] = std::bit_cast<float>(G[1]); F[21] = F[0] / F[1]; call_here(rt, ctx, 0x08B4A744u); F[0] = std::sqrt(F[0]); G[4] = frame.at(0xA0u); F[12] = F[20] / F[0]; call_here(rt, ctx, 0x08B4A6A0u); while (true) { F[0] = float_at(rt, frame.at(0xA0u)); F[1] = float_at(rt, frame.at(0xA4u)); F[12] = F[21]; put_float(rt, frame.at(0x30u), F[0]); G[4] = G[30]; F[0] = float_at(rt, frame.at(0xA8u)); put_float(rt, frame.at(0x34u), F[1]); F[1] = float_at(rt, frame.at(0xACu)); put_float(rt, frame.at(0x38u), F[0]); put_float(rt, frame.at(0x3Cu), F[1]); call_here(rt, ctx, 0x08B4A6A0u); F[0] = std::bit_cast<float>(G[17]); F[1] = float_at(rt, frame.at(0x38u)); G[4] = G[21]; F[12] = static_cast<float>(static_cast<std::int32_t>(bits_of(F[0]))); F[0] = float_at(rt, frame.at(0x30u)); put_float(rt, frame.at(0x48u), F[1]); G[17] = G[17] + 0x1u; put_float(rt, frame.at(0x40u), F[0]); F[0] = float_at(rt, frame.at(0x34u)); put_float(rt, frame.at(0x44u), F[0]); F[0] = float_at(rt, frame.at(0x3Cu)); put_float(rt, frame.at(0x4Cu), F[0]); call_here(rt, ctx, 0x08B4A6A0u); G[5] = G[19]; F[0] = float_at(rt, frame.at(0x70u)); F[1] = float_at(rt, frame.at(0x74u)); G[6] = G[21]; put_float(rt, frame.at(0xB0u), F[0]); G[4] = G[19]; F[0] = float_at(rt, frame.at(0x78u)); put_float(rt, frame.at(0xB4u), F[1]); F[1] = float_at(rt, frame.at(0x7Cu)); put_float(rt, frame.at(0xB8u), F[0]); put_float(rt, frame.at(0xBCu), F[1]); call_here(rt, ctx, 0x08B4A890u); G[4] = G[16]; G[6] = word(rt, G[16] + 0x30u); G[7] = word(rt, G[16] + 0x34u); G[8] = G[19]; call_here(rt, ctx, 0x088C969Cu); F[1] = float_at(rt, frame.at(0xB4u)); G[1] = 0x3D4C0000u; G[1] = G[1] | 0xCCCDu; F[0] = std::bit_cast<float>(G[1]); G[4] = G[18] + G[20]; F[1] = F[1] + F[0]; G[5] = G[23] - G[22]; F[2] = float_at(rt, frame.at(0xB0u)); F[0] = float_at(rt, frame.at(0xB8u)); G[4] = G[4] + G[5]; G[4] = G[4] + 0xAB0u; put(rt, G[16] + 0x30u, G[2]); G[4] = G[16] + G[4]; G[2] = 0x15u; put(rt, G[16] + 0x34u, G[3]); G[18] = G[18] + 0x18u; put_float(rt, G[4] + 0x8u, F[0]); put_float(rt, G[4] + 0x0u, F[2]); { const bool tk = G[17] != G[2]; put_float(rt, G[4] + 0x4u, F[1]); if (!tk) break; } } G[1] = 0x3E990000u; G[1] = G[1] | 0x999Au; F[20] = std::bit_cast<float>(G[1]); F[20] = F[22] + F[20]; F[12] = std::bit_cast<float>(0u); G[6] = word(rt, G[16] + 0x30u); G[7] = word(rt, G[16] + 0x34u); F[13] = F[20]; G[5] = word(rt, frame.at(0xC4u)); G[9] = frame.at(0x90u); G[4] = G[16]; G[8] = frame.at(0x70u); call_here(rt, ctx, 0x088CA2BCu); F[13] = F[20]; G[5] = word(rt, frame.at(0xC0u)); F[12] = std::bit_cast<float>(0u); G[6] = G[2]; G[7] = G[3]; G[8] = frame.at(0x80u); G[4] = G[16]; G[9] = 0u; G[1] = 0x3F800000u; F[21] = std::bit_cast<float>(G[1]); put(rt, G[16] + 0x30u, G[2]); G[17] = 0u; G[20] = frame.at(0x10u); put(rt, G[16] + 0x34u, G[3]); call_here(rt, ctx, 0x088CA2BCu); F[13] = F[20] + F[21]; F[12] = std::bit_cast<float>(0u); G[5] = word(rt, frame.at(0xC4u)); G[7] = G[3]; G[8] = frame.at(0x60u); G[9] = 0u; G[6] = G[2]; G[4] = G[16]; put(rt, G[16] + 0x30u, G[2]); G[18] = 0u; put(rt, G[16] + 0x34u, G[3]); call_here(rt, ctx, 0x088CA2BCu); G[4] = frame.at(0x20u); F[2] = float_at(rt, frame.at(0x88u)); F[3] = float_at(rt, frame.at(0x8Cu)); F[0] = float_at(rt, frame.at(0x80u)); F[1] = float_at(rt, frame.at(0x84u)); put(rt, G[16] + 0x30u, G[2]); G[5] = G[4]; G[6] = frame.at(0x70u); put(rt, G[16] + 0x34u, G[3]); G[2] = word(rt, frame.at(0xCCu)); G[3] = word(rt, frame.at(0xC8u)); put_float(rt, frame.at(0x28u), F[2]); G[21] = G[2] - G[3]; put_float(rt, frame.at(0x2Cu), F[3]); put_float(rt, frame.at(0x20u), F[0]); put_float(rt, frame.at(0x24u), F[1]); call_here(rt, ctx, 0x08B4A8D4u); G[4] = frame.at(0xA0u); F[0] = float_at(rt, frame.at(0x20u)); F[1] = float_at(rt, frame.at(0x24u)); put_float(rt, frame.at(0xA0u), F[0]); put_float(rt, frame.at(0xA4u), F[1]); F[0] = float_at(rt, frame.at(0x28u)); F[1] = float_at(rt, frame.at(0x2Cu)); put_float(rt, frame.at(0xA8u), F[0]); put_float(rt, frame.at(0xACu), F[1]); call_here(rt, ctx, 0x08B4A744u); F[0] = std::sqrt(F[0]); G[4] = frame.at(0xA0u); G[1] = 0x41A00000u; F[1] = std::bit_cast<float>(G[1]); F[20] = F[0] / F[1]; call_here(rt, ctx, 0x08B4A744u); F[0] = std::sqrt(F[0]); G[4] = frame.at(0xA0u); F[12] = F[21] / F[0]; call_here(rt, ctx, 0x08B4A6A0u); while (true) { F[0] = float_at(rt, frame.at(0xA0u)); F[1] = float_at(rt, frame.at(0xA4u)); F[12] = F[20]; put_float(rt, frame.at(0x0u), F[0]); G[4] = frame.at(0u); F[0] = float_at(rt, frame.at(0xA8u)); put_float(rt, frame.at(0x4u), F[1]); F[1] = float_at(rt, frame.at(0xACu)); put_float(rt, frame.at(0x8u), F[0]); put_float(rt, frame.at(0xCu), F[1]); call_here(rt, ctx, 0x08B4A6A0u); F[0] = std::bit_cast<float>(G[17]); F[1] = float_at(rt, frame.at(0x8u)); G[4] = G[20]; F[12] = static_cast<float>(static_cast<std::int32_t>(bits_of(F[0]))); F[0] = float_at(rt, frame.at(0x0u)); put_float(rt, frame.at(0x18u), F[1]); G[17] = G[17] + 0x1u; put_float(rt, frame.at(0x10u), F[0]); F[0] = float_at(rt, frame.at(0x4u)); put_float(rt, frame.at(0x14u), F[0]); F[0] = float_at(rt, frame.at(0xCu)); put_float(rt, frame.at(0x1Cu), F[0]); call_here(rt, ctx, 0x08B4A6A0u); G[5] = G[19]; F[0] = float_at(rt, frame.at(0x70u)); F[1] = float_at(rt, frame.at(0x74u)); G[6] = G[20]; put_float(rt, frame.at(0xB0u), F[0]); G[4] = G[19]; F[0] = float_at(rt, frame.at(0x78u)); put_float(rt, frame.at(0xB4u), F[1]); F[1] = float_at(rt, frame.at(0x7Cu)); put_float(rt, frame.at(0xB8u), F[0]); put_float(rt, frame.at(0xBCu), F[1]); call_here(rt, ctx, 0x08B4A890u); G[4] = G[16]; G[6] = word(rt, G[16] + 0x30u); G[7] = word(rt, G[16] + 0x34u); G[8] = G[19]; call_here(rt, ctx, 0x088C969Cu); G[4] = G[18] + G[21]; G[5] = G[23] - G[22]; F[0] = float_at(rt, frame.at(0xB0u)); G[4] = G[4] + G[5]; G[4] = G[4] + 0xAB0u; G[4] = G[16] + G[4]; put(rt, G[16] + 0x30u, G[2]); G[1] = 0x3D4C0000u; G[1] = G[1] | 0xCCCDu; F[1] = std::bit_cast<float>(G[1]); G[2] = 0x15u; put(rt, G[16] + 0x34u, G[3]); G[3] = G[4] + 0xCu; G[18] = G[18] + 0x18u; put_float(rt, G[4] + 0xCu, F[0]); F[0] = float_at(rt, frame.at(0xB4u)); F[0] = F[0] + F[1]; put_float(rt, G[3] + 0x4u, F[0]); F[1] = float_at(rt, frame.at(0xB8u)); { const bool tk = G[17] != G[2]; put_float(rt, G[3] + 0x8u, F[1]); if (!tk) break; } } F[22] = float_at(rt, frame.at(0x108u)); F[21] = float_at(rt, frame.at(0x104u)); F[20] = float_at(rt, frame.at(0x100u));  G[18] = word(rt, frame.at(0xD8u)); G[17] = word(rt, frame.at(0xD4u)); G[16] = word(rt, frame.at(0xD0u)); G[30] = word(rt, frame.at(0xF0u)); G[23] = word(rt, frame.at(0xECu)); G[22] = word(rt, frame.at(0xE8u)); G[21] = word(rt, frame.at(0xE4u)); G[20] = word(rt, frame.at(0xE0u)); G[19] = word(rt, frame.at(0xDCu)); }  } }

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_319
} // namespace gt::game

#define HOT319(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_319::name, gt::ReturnKind::kind)
HOT319(0x089B7378u, func_089B7378, Word);
HOT319(0x088B73D0u, func_088B73D0, Word);
HOT319(0x088C8130u, func_088C8130, Word);
// HOT319(0x088CFEB0u, func_088CFEB0, Word);  // no comparable synthetic case yet
HOT319(0x08B4DBC4u, func_08B4DBC4, Word);
HOT319(0x0887CDA4u, func_0887CDA4, Word);
HOT319(0x08886814u, func_08886814, Word);
// HOT319(0x088CD9C8u, func_088CD9C8, Word);  // no comparable synthetic case yet
// HOT319(0x08AFF7E0u, func_08AFF7E0, Word);  // no comparable synthetic case yet
HOT319(0x08B06978u, func_08B06978, Word);
HOT319(0x08996A18u, func_08996A18, Word);
HOT319(0x08B063FCu, func_08B063FC, Word);
// HOT319(0x08B066B8u, func_08B066B8, Word);  // no comparable synthetic case yet
// HOT319(0x089164E8u, func_089164E8, Word);  // no comparable synthetic case yet
HOT319(0x088A2CD4u, func_088A2CD4, Word);
HOT319(0x089475F0u, func_089475F0, Word);
// HOT319(0x088C9088u, func_088C9088, Word);  // no comparable synthetic case yet
HOT319(0x08872AC8u, func_08872AC8, Word);
HOT319(0x088BAE08u, func_088BAE08, Word);
HOT319(0x088AE41Cu, func_088AE41C, Word);
HOT319(0x0889973Cu, func_0889973C, Word);
HOT319(0x08BCCA54u, func_08BCCA54, Word);
HOT319(0x08B06C10u, func_08B06C10, Word);
// HOT319(0x08B07630u, func_08B07630, Word);  // no comparable synthetic case yet
// HOT319(0x088CAC4Cu, func_088CAC4C, Word);  // no comparable synthetic case yet
