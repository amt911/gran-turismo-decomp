// 0x08810FAC: the number display of a widget (see the comment on the function). Written against the asm
// (tools.disasm); verified by synthetic cases (a shape and a hand-built corpus, the display object being larger than
// what generated words reach). Two things the earlier draft got wrong: the count's tens and units are taken from
// the count only while it is BELOW 100 (else a pair of nines; the draft had the test inverted), and trunc.w.s
// saturates to the sign of an out-of-range float (the draft answered 0x7FFFFFFF for both signs).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <algorithm>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08810FAC {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call with the argument registers set as the original's `jal` leaves them (a0-a3, t0-t3 in order) and the
// floats in $f12..; afterwards v0 / v1 / f0 are the callee's (a callee that never writes v0 hands the previous one back).
GuestResult call_args(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                      std::initializer_list<float> floats = {}) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    return call_args(rt, ctx, target, arguments).v0;
}
float call_floats(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                  std::initializer_list<float> floats) {
    return call_args(rt, ctx, target, arguments, floats).f0;
}

// Allegrex `trunc.w.s` (toward zero): NaN and +infinity or anything at or above 2^31 give 0x7FFFFFFF, anything at or
// below -2^31 (and -infinity) gives 0x80000000. The earlier draft answered 0x7FFFFFFF for both signs; the recompiled
// original (fpu_float_to_word_ct) saturates to the sign, which a synthetic case with a huge negative count showed.
s32 trunc_w_s(float value) {
    if (!(value == value) || value >= 2147483648.0f) return 0x7FFFFFFF;
    if (value <= -2147483648.0f) return static_cast<s32>(0x80000000u);
    return static_cast<s32>(value);
}

// s0-s7, fp and ra are callee-saved: the body sets them where the asm sets them and the caller's values come back.
// f20-f31 are callee-saved too (SavedFpr below).
class SavedRegisters {
public:
    explicit SavedRegisters(AllegrexContext &ctx) : ctx_(ctx) {
        for (unsigned i = 0u; i < 8u; ++i) saved_[i] = ctx.gpr[16u + i];
        fp_ = ctx.gpr[30];
        ra_ = ctx.gpr[31];
    }
    ~SavedRegisters() {
        for (unsigned i = 0u; i < 8u; ++i) ctx_.gpr[16u + i] = saved_[i];
        ctx_.gpr[30] = fp_;
        ctx_.gpr[31] = ra_;
    }
    SavedRegisters(const SavedRegisters &) = delete;
    SavedRegisters &operator=(const SavedRegisters &) = delete;

private:
    AllegrexContext &ctx_;
    u32 saved_[8];
    u32 fp_;
    u32 ra_;
};

class SavedFpr {
public:
    explicit SavedFpr(AllegrexContext &ctx) : ctx_(ctx) {
        for (unsigned i = 0u; i < 12u; ++i) saved_[i] = ctx.fpr[20u + i];
    }
    ~SavedFpr() {
        for (unsigned i = 0u; i < 12u; ++i) ctx_.fpr[20u + i] = saved_[i];
    }
    SavedFpr(const SavedFpr &) = delete;
    SavedFpr &operator=(const SavedFpr &) = delete;

private:
    AllegrexContext &ctx_;
    float saved_[12];
};

// --- 0x08810FAC -------------------------------------------------------------------------------------------------------
// a0 = the widget's owner (its +0x224 is the glyph table, +0x23C the block the tail call finishes), a1 = the display
// object (its +0xE0 holds the "shown" flag bit 14, +0xE8 a mode word), a2 = the value shown, a3 = a second value (the
// tail call gets +0x60 of the owner's block when both are the same positive number), t0 / t1 = the digit range
// (t0 - t1 - 1 is the count the display is built for).
//
// The glyph table: 16-byte records laid out backwards from +0x300 (`table - (count - 1) * 16 + 0x300` is record 0),
// +0 is the width scale, +4 the height scale, +8 the record count as a float, +0xC the record's own third value.
// 0x089DB078 fills a slot's origin (a1 = slot, f12 / f13 the origin, f14 / f15 the step) and 0x089DAEA0 draws the
// slot (f12 / f13 the position, f14 the width, f15 the height).
void func_08810FAC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 object = ctx.gpr[5];
    const u32 raw_value = ctx.gpr[6];
    const s32 value = static_cast<s32>(raw_value);
    const u32 other = ctx.gpr[7];
    const s32 highest = static_cast<s32>(ctx.gpr[8]);
    const s32 lowest = static_cast<s32>(ctx.gpr[9]);
    SavedRegisters saved(ctx);
    SavedFpr saved_fpr(ctx);
    GuestFrame frame(ctx, 0x80u);
    if (object == 0u) return;
    const s32 digits = highest - lowest - 1;
    if (digits <= 0) {
        // Nothing to show: clear the flag bit instead.
        ctx.gpr[2] = word(rt, object + 0xE0u) & ~0x4000u;
        put(rt, object + 0xE0u, ctx.gpr[2]);
        return;
    }

    // The table's scales and record 0 (the fixed slots below all draw record 0; only the digit slots index further).
    const u32 table = word(rt, self + 0x224u);
    const float width_scale = float_at(rt, table);  // f24
    const u32 count_shift = (static_cast<u32>(trunc_w_s(float_at(rt, table + 8u))) - 1u) << 4;
    // f23: record 0's +0xC times the table's height scale; the asm loads 0x30C of the base it just computed.
    const float lift = psp_mul(float_at(rt, table - count_shift + 0x30Cu), float_at(rt, table + 4u));

    // Record 0 of the table as a block reads it (each block of the asm re-reads the table and recomputes the base).
    const auto record_zero = [&]() -> u32 {
        const u32 table_now = word(rt, self + 0x224u);
        const u32 shift = (static_cast<u32>(trunc_w_s(float_at(rt, table_now + 8u))) - 1u) << 4;
        return table_now - shift + 0x300u;
    };
    const auto glyph = [&](const u32 table_now, s32 index) -> u32 {
        const s32 count_now = trunc_w_s(float_at(rt, table_now + 8u));
        const u32 shift = (static_cast<u32>(index) - (static_cast<u32>(count_now) - 1u)) << 4;
        return table_now + shift + 0x300u;
    };

    const u32 magnitude = static_cast<u32>(std::max<s32>(value, static_cast<s32>(0u - raw_value)));
    if (call(rt, ctx, 0x089DDC94u, {object, raw_value, static_cast<u32>(trunc_w_s(float_at(rt, table + 8u)))}) != 0x14u) {
        put(rt, object + 0xE8u, 6u);
        call(rt, ctx, 0x089DE054u, {object, 0x14u});
        call(rt, ctx, 0x089DE1BCu, {object, 0x14u});

        // Seven fixed slots, all drawing record 0: the first starts the run, 0xA / 8 / 6 / 4 advance it by each glyph's
        // own width, 2 keeps its width for the last one, and 0 is drawn after it.
        const auto fixed_slot = [&](u32 slot, float x) -> float {
            const u32 glyph_record = record_zero();
            call_floats(rt, ctx, 0x089DB078u, {object, slot},
                        {float_at(rt, glyph_record), float_at(rt, glyph_record + 4u), 0.0f, 0.0f});
            const float scaled = psp_mul(width_scale, float_at(rt, glyph_record + 8u));
            call_floats(rt, ctx, 0x089DAEA0u, {object, slot}, {x, 0.0f, scaled, lift});
            return scaled;
        };
        // The asm adds the zero register to the first width (`add.s f20, f20, f21`, f21 = 0.0f): a width of -0.0f
        // becomes +0.0f there, and every later position starts from it (verdict 1511, save_garage scene).
        float offset = fixed_slot(0xCu, 0.0f) + 0.0f;
        offset += fixed_slot(0xAu, offset);
        offset += fixed_slot(8u, offset);
        offset += fixed_slot(6u, offset);
        offset += fixed_slot(4u, offset);
        const float last_width = fixed_slot(2u, offset);
        (void)fixed_slot(0u, offset + last_width);

        // Three display-list blocks; each gets the previous one's float answer as f12.
        float answer = call_floats(rt, ctx, 0x0880E0F8u, {self + 0x224u, object, 0x10u, 0x30u}, {-25.0f, 1.0f, 0.9f});
        answer = call_floats(rt, ctx, 0x0880E0F8u, {self + 0x224u, object, 0x0Eu, 0x30u}, {answer, 1.0f, 0.9f});
        (void)call_floats(rt, ctx, 0x0880E0F8u, {self + 0x224u, object, 0x12u, 0x3Au}, {answer, 1.0f, 0.9f});
    }

    // The "shown" flag, and the value the digits are taken from: capped at 9999999.
    ctx.gpr[2] = word(rt, object + 0xE0u) | 0x4000u;
    put(rt, object + 0xE0u, ctx.gpr[2]);
    u32 capped = 9999999u;
    if (!(9999999 < static_cast<s32>(magnitude))) {
        capped = static_cast<u32>(std::max<s32>(static_cast<s32>(magnitude), static_cast<s32>(0u - magnitude)));
    }

    // Seven digit slots (2, 4, .. 0xC wide by two): each iteration takes the next decimal digit through
    // 0x08B77CD8 (v0 = quotient, v1 = remainder) and draws it; the first iteration draws the full record, the rest only
    // its origin (the asm's four-float call becomes two floats plus the zero step).
    u32 number = capped;
    bool reached_last = false;  // s3: set once the quotient ran out
    for (u32 slot = 0u; slot != 0xEu; slot += 2u) {
        const GuestResult divided = call_args(rt, ctx, 0x08B77CD8u, {number, 0xAu});
        const u32 quotient = divided.v0;
        number = quotient;
        const u32 glyph_record = glyph(word(rt, self + 0x224u), static_cast<s32>(divided.v1));
        if (reached_last) {
            call_floats(rt, ctx, 0x089DB078u, {object, slot},
                        {float_at(rt, glyph_record), float_at(rt, glyph_record + 4u), 0.0f, 0.0f});
        } else {
            call_floats(rt, ctx, 0x089DB078u, {object, slot},
                        {float_at(rt, glyph_record), float_at(rt, glyph_record + 4u), float_at(rt, glyph_record + 8u),
                         float_at(rt, glyph_record + 0xCu)});
        }
        if (!(static_cast<s32>(quotient) > 0)) reached_last = true;
    }

    // The two least significant digits of the count: its tens and units while it is below 100, else a pair of nines.
    s32 units = 9;
    s32 tens = 9;
    if (digits < 100) {
        tens = digits / 10;
        units = digits - tens * 10;
    }
    {
        const u32 glyph_record = glyph(word(rt, self + 0x224u), units);
        call_floats(rt, ctx, 0x089DB078u, {object, 0xEu},
                    {float_at(rt, glyph_record), float_at(rt, glyph_record + 4u), float_at(rt, glyph_record + 8u),
                     float_at(rt, glyph_record + 0xCu)});
    }
    {
        const u32 table_now = word(rt, self + 0x224u);
        const u32 glyph_record = tens != 0 ? glyph(table_now, tens) : 0x08CE29F0u;
        call_floats(rt, ctx, 0x089DB078u, {object, 0x10u},
                    {float_at(rt, glyph_record), float_at(rt, glyph_record + 4u), float_at(rt, glyph_record + 8u),
                     float_at(rt, glyph_record + 0xCu)});
    }
    {
        // The mark after the digits comes from a second table at +0 (no +0x300 offset), indexed from its end.
        const u32 table_now = word(rt, self + 0x224u);
        const u32 count_now = static_cast<u32>(trunc_w_s(float_at(rt, table_now + 8u)));
        const u32 glyph_record = table_now + ((0x3Bu - count_now) << 4);
        call_floats(rt, ctx, 0x089DB078u, {object, 0x12u},
                    {float_at(rt, glyph_record), float_at(rt, glyph_record + 4u), float_at(rt, glyph_record + 8u),
                     float_at(rt, glyph_record + 0xCu)});
    }

    // The tail call takes the owner's block, or +0x60 into it when both numbers are the same positive one.
    u32 argument = word(rt, self + 0x23Cu);
    ctx.gpr[2] = raw_value;  // v0 as the original leaves it for the tail call
    if (value > 0 && raw_value == other) {
        ctx.gpr[2] = argument;
        argument += 0x60u;
    }
    tail_call(ctx, 0x089DB5CCu, {object, argument});
}

} // namespace
} // namespace big_08810FAC
} // namespace gt::game

GT_DECOMP(0x08810FACu, gt::game::big_08810FAC::func_08810FAC, gt::ReturnKind::Word);
