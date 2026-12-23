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

// A `jal` with the registers as they stand (the caller's frame already open); v0 / v1 / f0 back as the callee left them.
void call_here(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t target) {
    const GuestResult result = call_guest(rt, ctx, target, {}, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}

using u32 = std::uint32_t;
using s32 = std::int32_t;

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

} // namespace

#define G ctx.gpr
#define load8(address) rt.memory().load8(address)
#define load16(address) rt.memory().load16(address)
#define store8(address, value) rt.memory().store8((address), static_cast<std::uint8_t>(value))
#define store16(address, value) rt.memory().store16((address), static_cast<std::uint16_t>(value))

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
HOT281(0x08A153C4u, func_08A153C4, Word);
