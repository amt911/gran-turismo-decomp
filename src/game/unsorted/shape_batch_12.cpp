// shape_batch_12: one function per code shape that had no decompiled sibling (tools.function_list added them on 2026-12-22). Written from the asm;
// the siblings that differ only in constants are written by tools.family_clone from these bodies.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace shape_batch_12 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call that leaves v0 (and v1) as the callee did.
[[maybe_unused]] u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    return result.v0;
}
} // namespace

// float->int as trunc.w.s does it.
namespace {
[[maybe_unused]] s32 trunc_w_s(float value) {
    if (!(value == value) || value >= 2147483648.0f) return 0x7FFFFFFF;
    if (value <= -2147483648.0f) return static_cast<s32>(0x80000000u);
    return static_cast<s32>(value);
}
// A guest call with float arguments; v0, v1 and f0 are left as the callee did.
[[maybe_unused]] float call_f(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                              std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.f0;
}
} // namespace

// Wraps x into one period of the object's length (asks 08907A60 for the period when x is past the end).
void func_08907ADC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const float x = ctx.fpr[12];
    GuestFrame frame(ctx, 0x20u);
    float wrapped = x;
    if (!(x < 0.0f) && !(x < float_at(rt, self + 0x18u))) {
        const float period = call_f(rt, ctx, 0x08907A60u, {self}, {x});
        const float turns = static_cast<float>(trunc_w_s(period / x));
        wrapped = x - psp_mul(period, turns);
    }
    ctx.fpr[0] = wrapped;
}

// Copy step: base part, then the members at +0x1E0 and +0xF0 when there is a source.
void func_0897E6AC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x0896E9F4u, {self, source});
        if (source == 0u) return;
        call(rt, ctx, 0x08B855E0u, {self + 0x1E0u, source + 0x1E0u});
    }
    gt::tail_call(ctx, 0x0898449Cu, {self + 0xF0u, source + 0xF0u});
}

// Easing curve in two halves (quadratic).
void func_089D6ECC(Runtime &, AllegrexContext &ctx) {
    const float t = ctx.fpr[12] + ctx.fpr[12];
    const float base = ctx.fpr[13];
    const float range = ctx.fpr[14];
    const float shifted = t - 1.0f;
    if (t < 1.0f) {
        const float half = psp_mul(range, 0.5f);
        ctx.fpr[0] = base + psp_mul(t, psp_mul(t, half));
    } else {
        const float minus_half = psp_mul(range, -0.5f);
        const float curve = psp_mul(shifted, shifted - 2.0f) - 1.0f;
        ctx.fpr[0] = psp_mul(minus_half, curve) + base;
    }
}

// Initialises through 08A951B8, then forwards to the other object's virtual at +0x108.
void func_08AB6044(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 other = ctx.gpr[5];
    const u32 extra = ctx.gpr[6];
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08A951B8u, {self, extra, extra});
    const u32 table = word(rt, self);
    const u32 other_table = word(rt, other);
    const u32 value = word(rt, table + 0x14u);
    call_indirect(rt, ctx, word(rt, other_table + 0x108u), {other, value, extra});
    ctx.gpr[2] = self;
}

// Runs the optional callback and records its non-negative result in the output record.
void func_08B0C3DC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 out = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    const u32 callback = word(rt, self + 0x18u);
    put(rt, self + 0x8u, out);
    if (callback != 0u) {
        const u32 result = call_indirect(rt, ctx, callback, {word(rt, self + 0x1Cu), self});
        if (static_cast<s32>(result) >= 0) {
            put(rt, out + 0xB8u, result);
            put(rt, out + 0xBCu, static_cast<u32>(static_cast<s32>(result) >> 31));
        }
    }
    const u32 value = word(rt, self + 0x4u);
    put(rt, out + 0xA8u, value);
    ctx.gpr[2] = value;
}

// Static constructor/destructor: clears the table and registers, or unregisters.
void func_08B15B20(Runtime &rt, AllegrexContext &ctx) {
    const u32 initialize = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[2] = 0xFFFFu;
    if (initialize == 1u) {
        ctx.gpr[2] = 0x08D50000u;
        if (priority != 0xFFFFu) return;
        for (u32 entry = 0x08D4F8A8u; entry != 0x08D508A8u; entry += 0x8u) {
            put(rt, entry, 0u);
            put(rt, entry + 0x4u, 0u);
        }
        ctx.gpr[2] = 0x08D508A8u;
        ctx.gpr[3] = 0x08D508A8u;
        gt::tail_call(ctx, 0x08B28DCCu, {0x08D4F880u});
    } else if (initialize == 0u && priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08B28DC4u, {0x08D4F880u});
    }
}

// Sets bits of the mask at +0x48 (new ones are recorded at +0x44) and of +0x70; marks dirty. Returns the old +0x70.
void func_08B58814(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 bits = ctx.gpr[5];
    const u32 mask = word(rt, self + 0x48u);
    const u32 previous = word(rt, self + 0x70u);
    const u32 present = bits & mask;
    const u32 next = previous | bits;
    if (bits != present) {
        const u32 changed = word(rt, self + 0x44u);
        const u32 dirty = word(rt, self + 0x6Cu);
        put(rt, self + 0x48u, bits | mask);
        put(rt, self + 0x6Cu, dirty | 1u);
        put(rt, self + 0x44u, changed | (bits ^ present));
        put(rt, self + 0x70u, next);
    } else if (previous != next) {
        const u32 dirty = word(rt, self + 0x6Cu);
        put(rt, self + 0x70u, next);
        put(rt, self + 0x6Cu, dirty | 1u);
    }
    ctx.gpr[2] = previous;
}

// Appends four GE commands (0x42..0x46) built from the object's values to the list at +0x5C.
void func_08B5940C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 second = word(rt, self + 0x114u);
    const u32 first = word(rt, self + 0x110u);
    const u32 third = word(rt, self + 0x120u);
    const u32 fourth = word(rt, self + 0x124u);
    const u32 list = word(rt, self + 0x5Cu);
    put(rt, list, (first >> 8) | 0x42000000u);
    put(rt, list + 0x4u, (second >> 8) | 0x43000000u);
    put(rt, list + 0x8u, (third >> 8) | 0x45000000u);
    put(rt, list + 0xCu, (fourth >> 8) | 0x46000000u);
    put(rt, self + 0x5Cu, list + 0x10u);
    ctx.gpr[2] = list + 0x10u;
}

// When the entry is active, records its index in the context and forwards to one of two handlers by sign.
void func_08BD3554(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 context = ctx.gpr[6];
    const u32 active = rt.memory().load16(self + 0x16u) & 1u;
    ctx.gpr[2] = active;
    if (active == 0u) return;
    put(rt, context + 0x7334u, static_cast<u32>(static_cast<std::int8_t>(rt.memory().load8(self + 0x15u))));
    const u32 flags = word(rt, self + 0x14u);
    const u32 value = word(rt, self + 0xCu);
    const u32 data = word(rt, self + 0x4u);
    const u32 bit = (flags >> 17) & 1u;
    ctx.gpr[2] = value;
    ctx.gpr[3] = bit;
    if (static_cast<s32>(value) < 0) {
        gt::tail_call(ctx, 0x08AFA364u, {word(rt, data), context, bit, data, data});
    } else {
        gt::tail_call(ctx, 0x08AFA208u, {word(rt, data), context, bit, value, data});
    }
}

// Records a looked-up handle with its kind (kinds 2 and 3 only when the lookup succeeds).
void func_0892A980(Runtime &rt, AllegrexContext &ctx) {
    const u32 slot = ctx.gpr[4];
    const u32 name = ctx.gpr[5];
    const u32 kind = ctx.gpr[6];
    GuestFrame frame(ctx, 0x10u);
    const u32 handle = call(rt, ctx, 0x0892A92Cu, {name, name, kind});
    ctx.gpr[3] = handle;
    if (kind - 2u < 2u && handle == 0u) {
        ctx.gpr[2] = 1u;
        return;
    }
    const u32 flags = rt.memory().load8(slot);
    rt.memory().store16(slot + 0x4u, static_cast<std::uint16_t>(handle));
    rt.memory().store8(slot + 0x1u, static_cast<std::uint8_t>(kind));
    rt.memory().store8(slot, static_cast<std::uint8_t>(flags | 1u));
    ctx.gpr[2] = flags | 1u;
}

// Base step, then scales the pair at +0x26C by the factors and rounds with +0.5.
void func_089F17EC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const float scale_x = ctx.fpr[12];
    const float scale_y = ctx.fpr[13];
    GuestFrame frame(ctx, 0x20u);
    call_f(rt, ctx, 0x0896ABF4u, {self}, {scale_x, scale_y});
    const float x = float_at(rt, self + 0x26Cu);
    const float y = float_at(rt, self + 0x270u);
    put_float(rt, self + 0x26Cu, psp_mul(scale_x, x) + 0.5f);
    put_float(rt, self + 0x270u, psp_mul(scale_y, y) + 0.5f);
    ctx.fpr[0] = 0.5f;
}

// Formats a number taken from the source's float and builds the object from that text.
void func_08A87B50(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    GuestFrame frame(ctx, 0x40u);
    const u32 text = frame.at(0x1u);
    call_f(rt, ctx, 0x08B70F28u, {self, source}, {float_at(rt, source + 0x14u)});
    const u32 low = ctx.gpr[2];
    const u32 high = ctx.gpr[3];
    call(rt, ctx, 0x08B3767Cu, {text, 0x20u, 0x08CB19BCu, ctx.gpr[7], low, high});
    call(rt, ctx, 0x08B85EB8u, {self, text, frame.at(0x0u)});
    ctx.gpr[2] = self;
}

// Creates the object's worker with a callback record and keeps its handle at +4.
void func_08ABCFB8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    rt.memory().store8(self + 0x14u, 1u);
    put(rt, frame.at(0x4u), self);
    put(rt, frame.at(0x0u), 0x08ABCFA8u);
    const u32 first = call(rt, ctx, 0x08B2E314u, {5u, 0u});
    const u32 second = call(rt, ctx, 0x08B2E134u, {first});
    const u32 handle = call(rt, ctx, 0x08B1B92Cu, {frame.at(0x0u), self + 0x8u, second, 0u});
    put(rt, self + 0x4u, handle);
    ctx.gpr[2] = handle;
}

// Seeks: recomputes the position at +0x24 from the new 16.16 index.
void func_08AC24A4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 index = ctx.gpr[5] << 16;
    GuestFrame frame(ctx, 0x10u);
    const u32 stream = word(rt, self + 0x14u);
    const u32 position = word(rt, self + 0x24u);
    const u32 current = call(rt, ctx, 0x08AC26BCu, {stream});
    const u32 offset = (current + 1u) << 16;
    put(rt, self + 0x28u, index - 1u);
    put(rt, self + 0x24u, position - offset + index);
    put(rt, self + 0x10u, 0u);
    ctx.gpr[2] = offset;
}

// Finds the id among two slots; stops it, releases it and marks the slot free.
void func_08AE6EF4(Runtime &rt, AllegrexContext &ctx) {
    const u32 id = ctx.gpr[4];
    u32 slot = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    for (s32 i = 0; i < 2; ++i, slot += 0x2u) {
        const u32 stored = static_cast<u32>(static_cast<std::int16_t>(rt.memory().load16(slot)));
        if (stored != id) continue;
        call(rt, ctx, 0x08AEF874u, {stored, 3u, 0u, 0u});
        call(rt, ctx, 0x08AEF1A8u, {static_cast<u32>(static_cast<std::int16_t>(rt.memory().load16(slot)))});
        rt.memory().store16(slot, 0xFFFFu);
        ctx.gpr[2] = 0xFFFFFFFFu;
        return;
    }
    ctx.gpr[2] = 0u;
}

// Clears bits of +0x70 (and records new bits of the mask at +0x48); marks dirty. Returns the old +0x70.
void func_08B54F54(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 bits = ctx.gpr[5];
    const u32 mask = word(rt, self + 0x48u);
    const u32 previous = word(rt, self + 0x70u);
    const u32 present = bits & mask;
    const u32 next = previous & ~bits;
    if (bits != present) {
        const u32 changed = word(rt, self + 0x44u);
        const u32 dirty = word(rt, self + 0x6Cu);
        put(rt, self + 0x48u, bits | mask);
        put(rt, self + 0x6Cu, dirty | 1u);
        put(rt, self + 0x44u, changed | (bits ^ present));
        put(rt, self + 0x70u, next);
    } else if (previous != next) {
        const u32 dirty = word(rt, self + 0x6Cu);
        put(rt, self + 0x70u, next);
        put(rt, self + 0x6Cu, dirty | 1u);
    }
    ctx.gpr[2] = previous;
}

// Writes a "/", 2 header and advances the object's counter, filling the amount for its current stage.
void func_08894708(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 out = ctx.gpr[5];
    rt.memory().store8(out, 0x2Fu);
    rt.memory().store8(out + 0x1u, 0x2u);
    const s32 count = static_cast<s32>(word(rt, self + 0x54u) + 1u);
    put(rt, self + 0x54u, static_cast<u32>(count));
    if (count < 0x12C) {
        rt.memory().store16(out + 0x8u, 0x400u);
    } else if (count < 0x258) {
        rt.memory().store16(out + 0xAu, 0x1000u);
    } else if (count < 0x384) {
        rt.memory().store16(out + 0xCu, 0x800u);
    } else if (count < 0x4B0) {
        rt.memory().store16(out + 0xAu, 0x1000u);
    } else {
        put(rt, self + 0x54u, 0u);
    }
    ctx.gpr[2] = 1u;
}

// Address of element `index` (1 KiB each) when its presence bit is set, else 0.
void func_088B2994(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 index = ctx.gpr[5];
    const u32 negated_words = ~index >> 5;
    u32 entry = word(rt, self + 0x2F0u);
    u32 shift;
    if (static_cast<s32>(index) < 0) {
        entry = entry - (negated_words << 2) - 0x4u;
        shift = (negated_words << 5) + 0x20u;
    } else {
        entry += (index >> 5) << 2;
        shift = index & 0x1Fu;
    }
    const u32 present = word(rt, entry) & (1u << (shift & 31u));
    u32 element = 0u;
    if (present != 0u) element = word(rt, self + 0x2DCu) + (index << 10);
    ctx.gpr[2] = element;
}
// func_088B2994 with other constants:
void func_088B292C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 index = ctx.gpr[5];
    const u32 negated_words = ~index >> 5;
    u32 entry = word(rt, self + 0x2F0u);
    u32 shift;
    if (static_cast<s32>(index) < 0) {
        entry = entry - (negated_words << 2) - 0x4u;
        shift = (negated_words << 5) + 0x20u;
    } else {
        entry += (index >> 5) << 2;
        shift = index & 0x1Fu;
    }
    const u32 present = word(rt, entry) & (1u << (shift & 31u));
    u32 element = 0u;
    if (present != 0u) element = word(rt, self + 0x2DCu) + (index << 10);
    ctx.gpr[2] = element;
}
// func_088B2994 with other constants:
void func_088B2BD0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 index = ctx.gpr[5];
    const u32 negated_words = ~index >> 5;
    u32 entry = word(rt, self + 0x2F0u);
    u32 shift;
    if (static_cast<s32>(index) < 0) {
        entry = entry - (negated_words << 2) - 0x4u;
        shift = (negated_words << 5) + 0x20u;
    } else {
        entry += (index >> 5) << 2;
        shift = index & 0x1Fu;
    }
    const u32 present = word(rt, entry) & (1u << (shift & 31u));
    u32 element = 0u;
    if (present != 0u) element = word(rt, self + 0x2DCu) + (index << 10);
    ctx.gpr[2] = element;
}

// Both virtual checks (+0x9C, then +0x4C with the argument) of the member at +0x538.
void func_088EBB90(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 argument = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    const u32 member = word(rt, self + 0x538u);
    u32 accepted = 0u;
    if (call_indirect(rt, ctx, word(rt, word(rt, member) + 0x9Cu), {member}) != 0u) {
        const u32 again = word(rt, self + 0x538u);
        if (call_indirect(rt, ctx, word(rt, word(rt, again) + 0x4Cu), {again, argument}) != 0u) accepted = 1u;
    }
    ctx.gpr[2] = accepted;
    ctx.gpr[3] = accepted;
}

// True when either of the two members (+0x38, +0xF0) accepts the arguments.
void func_0897E52C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 first = ctx.gpr[5];
    const u32 second = ctx.gpr[6];
    GuestFrame frame(ctx, 0x10u);
    u32 accepted = 1u;
    if (call(rt, ctx, 0x0897D5D0u, {self + 0x38u, first, second}) == 0u &&
        call(rt, ctx, 0x0897D5D0u, {self + 0xF0u, first, second}) == 0u) {
        accepted = 0u;
    }
    ctx.gpr[2] = accepted;
    ctx.gpr[3] = accepted;
}
// func_0897E52C with other constants:
void func_08988FF8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 first = ctx.gpr[5];
    const u32 second = ctx.gpr[6];
    GuestFrame frame(ctx, 0x10u);
    u32 accepted = 1u;
    if (call(rt, ctx, 0x0897D5D0u, {self + 0x38u, first, second}) == 0u &&
        call(rt, ctx, 0x0897D5D0u, {self + 0xF0u, first, second}) == 0u) {
        accepted = 0u;
    }
    ctx.gpr[2] = accepted;
    ctx.gpr[3] = accepted;
}
void func_0898DA54(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 first = ctx.gpr[5];
    const u32 second = ctx.gpr[6];
    GuestFrame frame(ctx, 0x10u);
    u32 accepted = 1u;
    if (call(rt, ctx, 0x0897D5D0u, {self + 0x38u, first, second}) == 0u &&
        call(rt, ctx, 0x0897D5D0u, {self + 0x130u, first, second}) == 0u) {
        accepted = 0u;
    }
    ctx.gpr[2] = accepted;
    ctx.gpr[3] = accepted;
}
void func_089BE8C0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 first = ctx.gpr[5];
    const u32 second = ctx.gpr[6];
    GuestFrame frame(ctx, 0x10u);
    u32 accepted = 1u;
    if (call(rt, ctx, 0x0897D5D0u, {self + 0x38u, first, second}) == 0u &&
        call(rt, ctx, 0x0897D5D0u, {self + 0x22Cu, first, second}) == 0u) {
        accepted = 0u;
    }
    ctx.gpr[2] = accepted;
    ctx.gpr[3] = accepted;
}

// Easing curve in two halves (quintic).
void func_089D70A8(Runtime &, AllegrexContext &ctx) {
    const float t = ctx.fpr[12] + ctx.fpr[12];
    const float base = ctx.fpr[13];
    const float half = psp_mul(ctx.fpr[14], 0.5f);
    const float shifted = t - 2.0f;
    if (t < 1.0f) {
        float curve = psp_mul(t, half);
        for (int i = 0; i < 4; ++i) curve = psp_mul(t, curve);
        ctx.fpr[0] = base + curve;
    } else {
        float curve = psp_mul(shifted, psp_mul(shifted, shifted));
        curve = psp_mul(shifted, curve);
        curve = psp_mul(shifted, curve) + 2.0f;
        ctx.fpr[0] = psp_mul(half, curve) + base;
    }
}

// Notifies the member at +0x4C through a temporary holder, then finishes the object.
void func_089FCBA0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    const u32 holder = frame.at(0x4u);
    const u32 member = word(rt, self + 0x4Cu);
    if (member != 0u) {
        put(rt, frame.at(0x0u), self);
        call(rt, ctx, 0x089FCB98u, {holder, frame.at(0x0u)});
        call(rt, ctx, 0x089BB9DCu, {member, holder});
        call(rt, ctx, 0x08A5B9ECu, {holder});
        call(rt, ctx, 0x089BB1E8u, {self});
    } else {
        call(rt, ctx, 0x089BB1E8u, {self, frame.at(0x0u)});
    }
}

// Calls the member's virtual at +0x15C with 0, then tail-calls the base step.
void func_08A5A544(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 argument = ctx.gpr[5];
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 member = word(rt, self + 0x38u);
        if (member == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CAFB04u});
        call_indirect(rt, ctx, word(rt, word(rt, member) + 0x15Cu), {member, 0u});
    }
    gt::tail_call(ctx, 0x08A52824u, {self, argument});
}

// Takes the reference at +0x1C and forwards to its virtual +0x20 (record at +0x18, argument).
void func_08A7AE48(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 argument = ctx.gpr[5];
    u32 member;
    u32 table;
    u32 method;
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08A5D50Cu, {self + 0x1Cu, argument});
        member = word(rt, self + 0x1Cu);
        if (member == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB123Cu});
        table = word(rt, member);
        method = word(rt, table + 0x20u);
    }
    ctx.gpr[2] = table;
    gt::tail_call(ctx, method, {member, self + 0x18u, argument});
}

// Takes the reference at +0x1C and forwards to its virtual +0x1C (argument, record at +0x18).
void func_08A7AEB0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 argument = ctx.gpr[5];
    u32 member;
    u32 table;
    u32 method;
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08A5D50Cu, {self + 0x1Cu, argument});
        member = word(rt, self + 0x1Cu);
        if (member == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB123Cu});
        table = word(rt, member);
        method = word(rt, table + 0x1Cu);
    }
    ctx.gpr[2] = table;
    gt::tail_call(ctx, method, {member, argument, self + 0x18u});
}

// Lets the object fill the request, then queues its payload under the lock.
void func_08AC8F74(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 request = ctx.gpr[5];
    {
        GuestFrame frame(ctx, 0x10u);
        call_indirect(rt, ctx, word(rt, word(rt, self) + 0x44u), {self});
        const u32 payload = word(rt, request + 0x4u);
        call(rt, ctx, 0x08B344E0u, {0x08CFFFA0u});
        call(rt, ctx, 0x08AD58D8u, {payload + 0x8u});
        call(rt, ctx, 0x08B2B800u, {0x08CFFFC8u, payload});
    }
    gt::tail_call(ctx, 0x08B3457Cu, {0x08CFFFA0u});
}

// Allocates a voice id and, when one is free, starts it with the object's two parameters.
void func_08AE2AD8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    put(rt, self + 0x98u, 0xFFFFFFFFu);
    GuestFrame frame(ctx, 0x30u);
    const u32 id = call(rt, ctx, 0x08AE2F08u, {self});
    u32 started = 0u;
    if (static_cast<s32>(id) >= 0) {
        put(rt, self + 0x98u, id);
        const u32 first = word(rt, self + 0x14u);
        const u32 second = word(rt, self + 0x18u);
        put(rt, frame.at(0x0u), 1u);
        put(rt, frame.at(0x8u), first);
        put(rt, frame.at(0x4u), 0u);
        put(rt, frame.at(0xCu), second);
        call(rt, ctx, 0x08AE3BE8u, {id, frame.at(0x0u), second});
        started = 1u;
    }
    ctx.gpr[2] = started;
    ctx.gpr[3] = started;
}

// Static constructor: identity 4x4 matrix at 0x08D47080.
void func_08AF4BF8(Runtime &rt, AllegrexContext &ctx) {
    const u32 initialize = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[2] = 1u;
    if (initialize != 1u) return;
    ctx.gpr[2] = 0xFFFFu;
    if (priority != 0xFFFFu) return;
    const u32 matrix = 0x08D47080u;
    put_float(rt, matrix + 0x3Cu, 1.0f);
    put_float(rt, matrix, 1.0f);
    for (const u32 offset : {0x10u, 0x20u, 0x30u, 0x4u}) put(rt, matrix + offset, 0u);
    put_float(rt, matrix + 0x14u, 1.0f);
    for (const u32 offset : {0x24u, 0x34u, 0x8u, 0x18u}) put(rt, matrix + offset, 0u);
    put_float(rt, matrix + 0x28u, 1.0f);
    for (const u32 offset : {0x38u, 0xCu, 0x1Cu, 0x2Cu}) put(rt, matrix + offset, 0u);
}

// While the busy flag is set: runs the pump callback and waits.
void func_08B2EFF8(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    u32 busy = rt.memory().load8(0x08D6915Cu);
    ctx.gpr[2] = busy;
    if (busy == 0u) return;
    u32 pump = word(rt, 0x08CE0C7Cu);
    while (busy != 0u) {
        const GuestResult left = call_indirect(rt, ctx, pump, {}, std::initializer_list<float>{});
        call(rt, ctx, 0x08B1C820u, {0x08D69138u, left.a1, 0xFFFFFFFFu, 0xFFFFFFFFu});
        busy = rt.memory().load8(0x08D6915Cu);
        pump = word(rt, 0x08CE0C7Cu);
    }
    ctx.gpr[2] = pump;
}

// Handles event 0x80410B03: calls virtuals +0x14, +0x4C and tail-calls +0x18.
void func_08B46800(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 event = ctx.gpr[6];
    ctx.gpr[2] = 0x80410B03u;
    u32 method;
    {
        GuestFrame frame(ctx, 0x10u);
        if (event != 0x80410B03u) return;
        call_indirect(rt, ctx, word(rt, word(rt, self) + 0x14u), {self});
        const u32 table = word(rt, self);
        call_indirect(rt, ctx, word(rt, table + 0x4Cu), {self, table});
        const u32 again = word(rt, self);
        ctx.gpr[3] = again;
        method = word(rt, again + 0x18u);
    }
    gt::tail_call(ctx, method, {self});
}

// Tail-calls virtual +0x28 of item `index` of the current group's list, when there is one.
void func_088870C0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 index = ctx.gpr[5];
    const u32 group = word(rt, self + 0x54u);
    ctx.gpr[2] = 0u;
    if (static_cast<s32>(group) < 0) return;
    const u32 record = self + (group << 4) - (group << 2) + 0x20u;
    const u32 begin = word(rt, record + 0x8u);
    const u32 end = word(rt, record + 0xCu);
    if (!(static_cast<s32>(index) < (static_cast<s32>(end - begin) >> 3))) return;
    const u32 object = word(rt, (index << 3) + begin);
    if (object == 0u) return;
    const u32 table = word(rt, object);
    const u32 method = word(rt, table + 0x28u);
    ctx.gpr[2] = method;
    ctx.gpr[3] = table;
    gt::tail_call(ctx, method, {object, begin, group, index});
}
// func_088870C0 with other constants:
void func_088882C0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 index = ctx.gpr[5];
    const u32 group = word(rt, self + 0x54u);
    ctx.gpr[2] = 0u;
    if (static_cast<s32>(group) < 0) return;
    const u32 record = self + (group << 4) - (group << 2) + 0x20u;
    const u32 begin = word(rt, record + 0x8u);
    const u32 end = word(rt, record + 0xCu);
    if (!(static_cast<s32>(index) < (static_cast<s32>(end - begin) >> 3))) return;
    const u32 object = word(rt, (index << 3) + begin);
    if (object == 0u) return;
    const u32 table = word(rt, object);
    const u32 method = word(rt, table + 0x24u);
    ctx.gpr[2] = method;
    ctx.gpr[3] = table;
    gt::tail_call(ctx, method, {object, begin, group, index});
}
void func_08888578(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 index = ctx.gpr[5];
    const u32 group = word(rt, self + 0x48u);
    ctx.gpr[2] = 0u;
    if (static_cast<s32>(group) < 0) return;
    const u32 record = self + (group << 4) - (group << 2) + 0x10u;
    const u32 begin = word(rt, record + 0xCu);
    const u32 end = word(rt, record + 0x10u);
    if (!(static_cast<s32>(index) < (static_cast<s32>(end - begin) >> 3))) return;
    const u32 object = word(rt, (index << 3) + begin);
    if (object == 0u) return;
    const u32 table = word(rt, object);
    const u32 method = word(rt, table + 0x38u);
    ctx.gpr[2] = method;
    ctx.gpr[3] = table;
    gt::tail_call(ctx, method, {object, begin, group, index});
}

// Binary search over 124-byte records by their float key: index of the last one not above x, or -1.
void func_08907B3C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const float x = ctx.fpr[12];
    const u32 records = word(rt, self + 0x24u);
    ctx.gpr[2] = 0xFFFFFFFFu;
    if (x < float_at(rt, records + 0x4u)) return;
    s32 high = static_cast<s32>(word(rt, self + 0x20u));
    if (high <= 0) return;
    s32 low = 0;
    do {
        const s32 middle = static_cast<s32>(static_cast<u32>(high) + static_cast<u32>(low)) >> 1;
        const u32 record = (static_cast<u32>(middle) << 7) - (static_cast<u32>(middle) << 2) + records;
        if (x < float_at(rt, record + 0x4u)) high = middle;
        else low = middle + 1;
    } while (low < high);
    ctx.gpr[2] = static_cast<u32>(low - 1);
}

// Static constructor: builds the two singletons' records.
void func_0890E764(Runtime &rt, AllegrexContext &ctx) {
    const u32 initialize = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[2] = 1u;
    if (initialize != 1u) return;
    ctx.gpr[2] = 0xFFFFu;
    if (priority != 0xFFFFu) return;
    const u32 first = call(rt, ctx, 0x08B9BFC0u);
    const u32 first_value = call(rt, ctx, 0x08B9BF48u);
    put(rt, first + 0x8u, first_value);
    put(rt, first + 0x4u, 0x08CA175Cu);
    const u32 second = call(rt, ctx, 0x08B9BED0u);
    const u32 second_value = call(rt, ctx, 0x08B9BFC0u);
    put(rt, second + 0x8u, second_value);
    put(rt, second + 0x4u, 0x08CA1768u);
    ctx.gpr[2] = 0x08CA1768u;
}

// Resets the object's list head after stopping its member, under the lock at +0x20.
void func_08977E7C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 lock = self + 0x20u;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 member = word(rt, self + 0x180u);
        const u32 head = self + 0x18u;
        call_indirect(rt, ctx, word(rt, word(rt, member) + 0x190u), {member});
        call(rt, ctx, 0x08A5B970u, {word(rt, self + 0x180u)});
        call(rt, ctx, 0x08B344E0u, {lock});
        call(rt, ctx, 0x08BEDD64u, {head});
        put(rt, self + 0x18u, head);
        put(rt, head + 0x4u, head);
    }
    gt::tail_call(ctx, 0x08B3457Cu, {lock});
}

// Copy step: base part, then the block at +0x138 and the byte at +0x15A.
void func_089B59D0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08A0D0CCu, {self, source});
    if (source == 0u) return;
    const u32 from = source + 0x138u;
    const u32 to = self + 0x138u;
    const u32 second = word(rt, from + 0x4u);
    const u32 flag_b = rt.memory().load8(from + 0xDu);
    const u32 third = word(rt, from + 0x8u);
    const u32 first = word(rt, source + 0x138u);
    const u32 flag_a = rt.memory().load8(from + 0xCu);
    rt.memory().store8(to + 0xDu, static_cast<std::uint8_t>(flag_b));
    put(rt, to + 0x4u, second);
    put(rt, to + 0x8u, third);
    rt.memory().store8(to + 0xCu, static_cast<std::uint8_t>(flag_a));
    put(rt, self + 0x138u, first);
    const u32 last = rt.memory().load8(source + 0x15Au);
    rt.memory().store8(self + 0x15Au, static_cast<std::uint8_t>(last));
    ctx.gpr[2] = last;
}

// Easing curve in two halves (quartic).
void func_089D6FB0(Runtime &, AllegrexContext &ctx) {
    const float t = ctx.fpr[12] + ctx.fpr[12];
    const float base = ctx.fpr[13];
    const float range = ctx.fpr[14];
    const float shifted = t - 2.0f;
    if (t < 1.0f) {
        float curve = psp_mul(t, psp_mul(range, 0.5f));
        for (int i = 0; i < 3; ++i) curve = psp_mul(t, curve);
        ctx.fpr[0] = base + curve;
    } else {
        float curve = psp_mul(shifted, psp_mul(shifted, shifted));
        curve = psp_mul(shifted, curve) - 2.0f;
        ctx.fpr[0] = psp_mul(psp_mul(range, -0.5f), curve) + base;
    }
}

// Aim point at +0x7C: the current side's value offset towards the other by the margin.
void func_089F6670(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 reversed = rt.memory().load8(self + 0x98u);
    float aim;
    if (reversed == 0u) {
        const float value = float_at(rt, self + 0x84u);
        const bool below = float_at(rt, self + 0x80u) < value;
        const float margin = std::fabs(float_at(rt, self + 0x90u));
        aim = below ? value + margin : value - margin;
    } else {
        const float value = float_at(rt, self + 0x80u);
        const bool below = value < float_at(rt, self + 0x84u);
        const float margin = std::fabs(float_at(rt, self + 0x94u));
        aim = below ? value - margin : value + margin;
    }
    put_float(rt, self + 0x7Cu, aim);
    ctx.gpr[2] = reversed;
    ctx.fpr[0] = aim;
}

// Aim point at +0x7C, with the two sides swapped.
void func_089F66DC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 reversed = rt.memory().load8(self + 0x98u);
    float aim;
    if (reversed != 0u) {
        const float value = float_at(rt, self + 0x84u);
        const bool below = float_at(rt, self + 0x80u) < value;
        const float margin = std::fabs(float_at(rt, self + 0x90u));
        aim = below ? value + margin : value - margin;
    } else {
        const float value = float_at(rt, self + 0x80u);
        const bool below = value < float_at(rt, self + 0x84u);
        const float margin = std::fabs(float_at(rt, self + 0x94u));
        aim = below ? value - margin : value + margin;
    }
    put_float(rt, self + 0x7Cu, aim);
    ctx.gpr[2] = reversed;
    ctx.fpr[0] = aim;
}

// Allocates a voice id and, when one is free, starts it with the object's four parameters.
void func_08AE2A6C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    put(rt, self + 0x98u, 0xFFFFFFFFu);
    GuestFrame frame(ctx, 0x30u);
    const u32 id = call(rt, ctx, 0x08AE2F08u, {self});
    ctx.gpr[3] = id;
    ctx.gpr[2] = 0u;
    if (static_cast<s32>(id) < 0) return;
    const u32 last = word(rt, self + 0x18u);
    put(rt, self + 0x98u, id);
    const u32 second = word(rt, self + 0x14u);
    const u32 pan = static_cast<u32>(static_cast<std::int16_t>(rt.memory().load16(self + 0x12u)));
    put(rt, frame.at(0x10u), last);
    put(rt, frame.at(0x0u), 0u);
    put(rt, frame.at(0x8u), pan);
    put(rt, frame.at(0xCu), second);
    put(rt, frame.at(0x4u), 0u);
    call(rt, ctx, 0x08AE3BE8u, {id, frame.at(0x0u), second});
    ctx.gpr[2] = 1u;
}

// Unpacks a descriptor into a stack request and submits it.
void func_08AE7DBC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 descriptor = ctx.gpr[5];
    GuestFrame frame(ctx, 0x50u);
    const u32 packed = word(rt, descriptor + 0x4u);
    const u32 bank = word(rt, self + 0x10u);
    const u32 extra = word(rt, descriptor + 0xCu);
    const u32 kind = static_cast<u32>(static_cast<s32>(packed) >> 24);
    const u32 entry = (((kind << 1) + kind) << 1) + self;
    const u32 program = rt.memory().load8(entry + 0x38u);
    const u32 channel = rt.memory().load8(entry + 0x39u);
    const u32 value = word(rt, descriptor + 0x8u);
    const u32 volume = static_cast<u32>(static_cast<std::int16_t>(rt.memory().load16((program << 1) + bank + 0xA8u)));
    put(rt, frame.at(0x4u), packed);
    put(rt, frame.at(0x8u), volume);
    put(rt, frame.at(0xCu), channel);
    put(rt, frame.at(0x10u), value);
    put(rt, frame.at(0x14u), extra);
    put(rt, frame.at(0x0u), 0u);
    call(rt, ctx, 0x08AE78E8u, {self, frame.at(0x0u), value, channel, bank, extra, packed});
}

// True when all eight resources of the object are present.
void func_08B27ED8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const bool ready = word(rt, self + 0x14u) != 0u && word(rt, self + 0x34u) != 0u && word(rt, self + 0x40u) != 0u &&
                       word(rt, self + 0x48u) != 0u && word(rt, self + 0x50u) != 0u && word(rt, self + 0x18u) != 0u &&
                       word(rt, self + 0x2Cu) != 0u && word(rt, self + 0x10u) != 0u;
    ctx.gpr[2] = ready ? 1u : 0u;
    ctx.gpr[3] = ready ? 1u : 0u;
}

// For events in bits 16-19: counts them under a lock and flips the sign of the flag's copy.
void func_08B3419C(Runtime &rt, AllegrexContext &ctx) {
    const u32 events = ctx.gpr[4];
    ctx.gpr[2] = 0xF0000u;
    GuestFrame frame(ctx, 0x20u);
    if ((events & 0xF0000u) == 0u) return;
    const u32 lock = frame.at(0x0u);
    call(rt, ctx, 0x08B34DA8u, {lock});
    call(rt, ctx, 0x08B34D40u, {lock});
    const u32 count = word(rt, 0x08D69270u) + 1u;
    const u32 previous = word(rt, 0x08CE0DA0u);
    put(rt, 0x08D69270u, count);
    put(rt, 0x08CE0DA0u, static_cast<s32>(previous) < 0 ? 0u - count : count);
    call(rt, ctx, 0x08B34D80u, {lock, 0x08D70000u});
    call(rt, ctx, 0x08B34DA0u, {lock});
}

// Destroys the six members from the last to the first, then the object itself.
void func_08BA4900(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[5];
    {
        GuestFrame frame(ctx, 0x10u);
        if (self == 0u) return;
        call(rt, ctx, 0x0886FE50u, {self + 0x64u});
        call(rt, ctx, 0x0886FCA4u, {self + 0x50u});
        call(rt, ctx, 0x0887104Cu, {self + 0x3Cu});
        call(rt, ctx, 0x08884B0Cu, {self + 0x28u});
        call(rt, ctx, 0x0886FAF8u, {self + 0x14u});
        call(rt, ctx, 0x08885EB0u, {self + 0x4u});
    }
    gt::tail_call(ctx, 0x08B64654u, {self});
}

// Adds the named entry to the list at +0x528 of the object's owner.
void func_088FBB00(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 reference = ctx.gpr[5];
    u32 list;
    u32 name;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 owner = call_indirect(rt, ctx, word(rt, word(rt, self) + 0x3Cu), {self});
        if (owner == 0u) return;
        list = owner + 0x528u;
        name = word(rt, reference);
        const u32 key = call(rt, ctx, 0x08AB8864u, {name});
        call(rt, ctx, 0x08910C6Cu, {list, key});
    }
    gt::tail_call(ctx, 0x08910C74u, {list, name});
}

// Static constructor: registers three static objects.
void func_0892C974(Runtime &rt, AllegrexContext &ctx) {
    const u32 initialize = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    {
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[3] = priority;
        ctx.gpr[2] = 1u;
        if (initialize != 1u) return;
        ctx.gpr[2] = 0xFFFFu;
        if (priority != 0xFFFFu) return;
        call(rt, ctx, 0x08B20920u, {0x08CF2960u, 0x08C8AE9Cu});
        call(rt, ctx, 0x08B20920u, {0x08CF2958u, 0x08C8AB0Cu});
    }
    gt::tail_call(ctx, 0x08B20920u, {0x08CF2950u, 0x08C8AAA4u});
}

// Exponential ease-in: base + range * 2^(10 (x - 1)), base at x == 0.
void func_089D6CA4(Runtime &rt, AllegrexContext &ctx) {
    const float x = ctx.fpr[12];
    float result = ctx.fpr[13];
    const float range = ctx.fpr[14];
    GuestFrame frame(ctx, 0x20u);
    if (!(x == 0.0f)) {
        const float power = call_f(rt, ctx, 0x08B67720u, {}, {2.0f, psp_mul(x - 1.0f, 10.0f)});
        result = result + psp_mul(power, range);
    }
    ctx.fpr[0] = result;
}

// Easing curve in two halves (circular).
void func_089D78B0(Runtime &, AllegrexContext &ctx) {
    const float t = ctx.fpr[12] + ctx.fpr[12];
    const float base = ctx.fpr[13];
    const float range = ctx.fpr[14];
    const float shifted = t - 2.0f;
    if (t < 1.0f) {
        const float root = std::sqrt(1.0f - psp_mul(t, t)) - 1.0f;
        ctx.fpr[0] = base + psp_mul(psp_mul(range, -0.5f), root);
    } else {
        const float root = std::sqrt(1.0f - psp_mul(shifted, shifted)) + 1.0f;
        ctx.fpr[0] = psp_mul(psp_mul(range, 0.5f), root) + base;
    }
}

// Passes a temporary and the record at +0x14 to the member's virtual +0x38.
void func_08A807D0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x08A76AA0u, {frame.at(0x0u)});
    const u32 member = word(rt, self + 0x18u);
    if (member == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB1524u});
    call_indirect(rt, ctx, word(rt, word(rt, member) + 0x38u), {member, frame.at(0x0u), self + 0x14u, 0u, 0u});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0x0u)});
}

// Builds a string from the looked-up entry and returns it in the result object.
void func_0884D470(Runtime &rt, AllegrexContext &ctx) {
    const u32 result = ctx.gpr[4];
    const u32 key = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    const u32 entry = call(rt, ctx, 0x0884D448u, {key});
    const u32 pool = call(rt, ctx, 0x088975C8u);
    call(rt, ctx, 0x08A950D0u, {frame.at(0x0u), 0u, pool, 0x10u});
    const u32 table = word(rt, frame.at(0x0u));
    call(rt, ctx, 0x088975D0u, {entry, word(rt, table + 0x14u)});
    call(rt, ctx, 0x08A76ABCu, {result, frame.at(0x0u)});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0x0u)});
    ctx.gpr[2] = result;
}

// Packs a four-byte header plus payload on the stack and sends it through the member's virtual +0xF4.
void func_088ECE38(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 header = ctx.gpr[5];
    const u32 kind = ctx.gpr[6];
    const u32 data = ctx.gpr[7];
    const u32 size = ctx.gpr[8];
    GuestFrame frame(ctx, 0x110u);
    const u32 first = rt.memory().load8(header);
    rt.memory().store8(frame.at(0x1u), static_cast<std::uint8_t>(kind));
    rt.memory().store8(frame.at(0x2u), static_cast<std::uint8_t>(size));
    rt.memory().store8(frame.at(0x0u), static_cast<std::uint8_t>(first));
    rt.memory().store8(frame.at(0x3u), 0u);
    call(rt, ctx, 0x08B79A88u, {frame.at(0x4u), data, size});
    const u32 member = word(rt, self + 0x538u);
    const u32 channel = rt.memory().load8(header + 0x2u);
    const u32 table = word(rt, member);
    call_indirect(rt, ctx, word(rt, table + 0xF4u), {member, 2u, channel, 9u, frame.at(0x0u), 0xF4u});
}

// Base step, then forwards the three option bits of +0x1B0 when the name at +0x1A4 is not empty.
void func_089E0478(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 name = self + 0x1A4u;
    u32 handle;
    u32 options;
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x089BA59Cu, {self});
        const u32 length = word(rt, word(rt, self + 0x1A4u) - 0xCu);
        ctx.gpr[2] = length;
        if (length == 0u) return;
        handle = call(rt, ctx, 0x089BD4DCu, {self});
        options = word(rt, self + 0x1B0u);
    }
    gt::tail_call(ctx, 0x089A5614u, {handle, name, (options >> 3) & 1u, (options >> 2) & 1u, (options >> 1) & 1u});
}

// Constructs the result from the request's string (its own, or the one of its owner).
void func_08A523B0(Runtime &rt, AllegrexContext &ctx) {
    const u32 result = ctx.gpr[4];
    const u32 request = ctx.gpr[6];
    u32 text = word(rt, request + 0x1Cu);
    GuestFrame frame(ctx, 0x20u);
    if (text == 0u) {
        const u32 owner = word(rt, request + 0x18u);
        if (owner == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CAF454u, 0u});
        text = word(rt, owner + 0xCu);
    }
    call(rt, ctx, 0x08A5FA8Cu, {frame.at(0x0u), word(rt, text)});
    call(rt, ctx, 0x08A76ABCu, {result, frame.at(0x0u)});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0x0u)});
    ctx.gpr[2] = result;
}
// func_08A523B0 with other constants:
void func_08A59888(Runtime &rt, AllegrexContext &ctx) {
    const u32 result = ctx.gpr[4];
    const u32 request = ctx.gpr[6];
    u32 text = word(rt, request + 0x1Cu);
    GuestFrame frame(ctx, 0x20u);
    if (text == 0u) {
        const u32 owner = word(rt, request + 0x18u);
        if (owner == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CAF9ACu, 0u});
        text = word(rt, owner + 0xCu);
    }
    call(rt, ctx, 0x08A85B1Cu, {frame.at(0x0u), word(rt, text)});
    call(rt, ctx, 0x08A76ABCu, {result, frame.at(0x0u)});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0x0u)});
    ctx.gpr[2] = result;
}

// True when 08AC2230 is false for every 44-byte element.
void func_08AC1474(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    u32 count = rt.memory().load16(self + 0x3Cu);
    u32 done = 0u;
    u32 offset = 0u;
    if (count != 0u) {
        do {
            const u32 element = word(rt, self + 0x38u) + offset;
            ++done;
            offset += 0x2Cu;
            if (call(rt, ctx, 0x08AC2230u, {element}) != 0u) {
                ctx.gpr[2] = 0u;
                return;
            }
            count = rt.memory().load16(self + 0x3Cu);
        } while (done < count);
    }
    ctx.gpr[2] = 1u;
}

// Replaces the slot's holder with a new one of a byte value; the old one is deleted through its vtable.
void func_08B9EF54(Runtime &rt, AllegrexContext &ctx) {
    const u32 slot = ctx.gpr[5];
    const u32 source = ctx.gpr[6];
    u32 previous;
    u32 table;
    u32 destructor;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 object = call(rt, ctx, 0x08B62344u, {0x8u});
        put(rt, object, 0x08CC0EB8u);
        rt.memory().store8(object + 0x4u, rt.memory().load8(source));
        previous = word(rt, slot);
        put(rt, slot, object);
        ctx.gpr[3] = previous;
        if (previous == 0u) return;
        table = word(rt, previous);
        destructor = word(rt, table + 0x4u);
    }
    ctx.gpr[2] = table;
    gt::tail_call(ctx, destructor, {previous});
}
// func_08B9EF54 with other constants:
void func_08BC382C(Runtime &rt, AllegrexContext &ctx) {
    const u32 slot = ctx.gpr[5];
    const u32 source = ctx.gpr[6];
    u32 previous;
    u32 table;
    u32 destructor;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 object = call(rt, ctx, 0x08B62344u, {0x8u});
        put(rt, object, 0x08CC5028u);
        rt.memory().store8(object + 0x4u, rt.memory().load8(source));
        previous = word(rt, slot);
        put(rt, slot, object);
        ctx.gpr[3] = previous;
        if (previous == 0u) return;
        table = word(rt, previous);
        destructor = word(rt, table + 0x4u);
    }
    ctx.gpr[2] = table;
    gt::tail_call(ctx, destructor, {previous});
}
void func_08BC38C0(Runtime &rt, AllegrexContext &ctx) {
    const u32 slot = ctx.gpr[5];
    const u32 source = ctx.gpr[6];
    u32 previous;
    u32 table;
    u32 destructor;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 object = call(rt, ctx, 0x08B62344u, {0x8u});
        put(rt, object, 0x08CC4FE0u);
        rt.memory().store8(object + 0x4u, rt.memory().load8(source));
        previous = word(rt, slot);
        put(rt, slot, object);
        ctx.gpr[3] = previous;
        if (previous == 0u) return;
        table = word(rt, previous);
        destructor = word(rt, table + 0x4u);
    }
    ctx.gpr[2] = table;
    gt::tail_call(ctx, destructor, {previous});
}
void func_08BC3954(Runtime &rt, AllegrexContext &ctx) {
    const u32 slot = ctx.gpr[5];
    const u32 source = ctx.gpr[6];
    u32 previous;
    u32 table;
    u32 destructor;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 object = call(rt, ctx, 0x08B62344u, {0x8u});
        put(rt, object, 0x08CC4F98u);
        rt.memory().store8(object + 0x4u, rt.memory().load8(source));
        previous = word(rt, slot);
        put(rt, slot, object);
        ctx.gpr[3] = previous;
        if (previous == 0u) return;
        table = word(rt, previous);
        destructor = word(rt, table + 0x4u);
    }
    ctx.gpr[2] = table;
    gt::tail_call(ctx, destructor, {previous});
}

// Replaces the slot's holder with a new one of a float value; the old one is deleted through its vtable.
void func_08B9F434(Runtime &rt, AllegrexContext &ctx) {
    const u32 slot = ctx.gpr[5];
    const u32 source = ctx.gpr[6];
    u32 previous;
    u32 table;
    u32 destructor;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 object = call(rt, ctx, 0x08B62344u, {0x8u});
        put(rt, object, 0x08CC02C0u);
        const u32 bits = word(rt, source);
        ctx.fpr[0] = std::bit_cast<float>(bits);
        put(rt, object + 0x4u, bits);
        previous = word(rt, slot);
        put(rt, slot, object);
        ctx.gpr[3] = previous;
        if (previous == 0u) return;
        table = word(rt, previous);
        destructor = word(rt, table + 0x4u);
    }
    ctx.gpr[2] = table;
    gt::tail_call(ctx, destructor, {previous});
}
// func_08B9F434 with other constants:
void func_08BB9BB0(Runtime &rt, AllegrexContext &ctx) {
    const u32 slot = ctx.gpr[5];
    const u32 source = ctx.gpr[6];
    u32 previous;
    u32 table;
    u32 destructor;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 object = call(rt, ctx, 0x08B62344u, {0x8u});
        put(rt, object, 0x08CC3CC8u);
        const u32 bits = word(rt, source);
        ctx.fpr[0] = std::bit_cast<float>(bits);
        put(rt, object + 0x4u, bits);
        previous = word(rt, slot);
        put(rt, slot, object);
        ctx.gpr[3] = previous;
        if (previous == 0u) return;
        table = word(rt, previous);
        destructor = word(rt, table + 0x4u);
    }
    ctx.gpr[2] = table;
    gt::tail_call(ctx, destructor, {previous});
}

// Replaces the slot's holder with a new one of a word value; the old one is deleted through its vtable.
void func_08B9F5A0(Runtime &rt, AllegrexContext &ctx) {
    const u32 slot = ctx.gpr[5];
    const u32 source = ctx.gpr[6];
    u32 previous;
    u32 table;
    u32 destructor;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 object = call(rt, ctx, 0x08B62344u, {0x8u});
        put(rt, object, 0x08CC0140u);
        put(rt, object + 0x4u, word(rt, source));
        previous = word(rt, slot);
        put(rt, slot, object);
        ctx.gpr[3] = previous;
        if (previous == 0u) return;
        table = word(rt, previous);
        destructor = word(rt, table + 0x4u);
    }
    ctx.gpr[2] = table;
    gt::tail_call(ctx, destructor, {previous});
}
// func_08B9F5A0 with other constants:
void func_08B9F634(Runtime &rt, AllegrexContext &ctx) {
    const u32 slot = ctx.gpr[5];
    const u32 source = ctx.gpr[6];
    u32 previous;
    u32 table;
    u32 destructor;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 object = call(rt, ctx, 0x08B62344u, {0x8u});
        put(rt, object, 0x08CC0058u);
        put(rt, object + 0x4u, word(rt, source));
        previous = word(rt, slot);
        put(rt, slot, object);
        ctx.gpr[3] = previous;
        if (previous == 0u) return;
        table = word(rt, previous);
        destructor = word(rt, table + 0x4u);
    }
    ctx.gpr[2] = table;
    gt::tail_call(ctx, destructor, {previous});
}
void func_08B9F6C8(Runtime &rt, AllegrexContext &ctx) {
    const u32 slot = ctx.gpr[5];
    const u32 source = ctx.gpr[6];
    u32 previous;
    u32 table;
    u32 destructor;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 object = call(rt, ctx, 0x08B62344u, {0x8u});
        put(rt, object, 0x08CC0010u);
        put(rt, object + 0x4u, word(rt, source));
        previous = word(rt, slot);
        put(rt, slot, object);
        ctx.gpr[3] = previous;
        if (previous == 0u) return;
        table = word(rt, previous);
        destructor = word(rt, table + 0x4u);
    }
    ctx.gpr[2] = table;
    gt::tail_call(ctx, destructor, {previous});
}
void func_08BC3670(Runtime &rt, AllegrexContext &ctx) {
    const u32 slot = ctx.gpr[5];
    const u32 source = ctx.gpr[6];
    u32 previous;
    u32 table;
    u32 destructor;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 object = call(rt, ctx, 0x08B62344u, {0x8u});
        put(rt, object, 0x08CC5100u);
        put(rt, object + 0x4u, word(rt, source));
        previous = word(rt, slot);
        put(rt, slot, object);
        ctx.gpr[3] = previous;
        if (previous == 0u) return;
        table = word(rt, previous);
        destructor = word(rt, table + 0x4u);
    }
    ctx.gpr[2] = table;
    gt::tail_call(ctx, destructor, {previous});
}

} // namespace shape_batch_12
} // namespace gt::game

#define SHAPE12(address, name, kind) GT_DECOMP(address, gt::game::shape_batch_12::name, gt::ReturnKind::kind)

SHAPE12(0x08907ADCu, func_08907ADC, Float);
SHAPE12(0x0897E6ACu, func_0897E6AC, Word);
SHAPE12(0x089D6ECCu, func_089D6ECC, Float);
SHAPE12(0x08AB6044u, func_08AB6044, Word);
SHAPE12(0x08B0C3DCu, func_08B0C3DC, Word);
SHAPE12(0x08B15B20u, func_08B15B20, Word);
SHAPE12(0x08B58814u, func_08B58814, Word);
SHAPE12(0x08B5940Cu, func_08B5940C, Word);
SHAPE12(0x08BD3554u, func_08BD3554, Word);
SHAPE12(0x0892A980u, func_0892A980, Word);
SHAPE12(0x089F17ECu, func_089F17EC, Word);
SHAPE12(0x08A87B50u, func_08A87B50, Word);
SHAPE12(0x08ABCFB8u, func_08ABCFB8, Word);
SHAPE12(0x08AC24A4u, func_08AC24A4, Word);
SHAPE12(0x08AE6EF4u, func_08AE6EF4, Word);
SHAPE12(0x08B54F54u, func_08B54F54, Word);
SHAPE12(0x08894708u, func_08894708, Word);
SHAPE12(0x088B2994u, func_088B2994, Word);
SHAPE12(0x088B292Cu, func_088B292C, Word);
SHAPE12(0x088B2BD0u, func_088B2BD0, Word);
SHAPE12(0x088EBB90u, func_088EBB90, Word);
SHAPE12(0x0897E52Cu, func_0897E52C, Word);
SHAPE12(0x08988FF8u, func_08988FF8, Word);
SHAPE12(0x0898DA54u, func_0898DA54, Word);
SHAPE12(0x089BE8C0u, func_089BE8C0, Word);
SHAPE12(0x089D70A8u, func_089D70A8, Float);
SHAPE12(0x089FCBA0u, func_089FCBA0, Word);
SHAPE12(0x08A5A544u, func_08A5A544, Word);
SHAPE12(0x08A7AE48u, func_08A7AE48, Word);
SHAPE12(0x08A7AEB0u, func_08A7AEB0, Word);
SHAPE12(0x08AC8F74u, func_08AC8F74, Word);
SHAPE12(0x08AE2AD8u, func_08AE2AD8, Word);
SHAPE12(0x08AF4BF8u, func_08AF4BF8, Word);
SHAPE12(0x08B2EFF8u, func_08B2EFF8, Word);
SHAPE12(0x08B46800u, func_08B46800, Word);
SHAPE12(0x088870C0u, func_088870C0, Word);
SHAPE12(0x088882C0u, func_088882C0, Word);
SHAPE12(0x08888578u, func_08888578, Word);
SHAPE12(0x08907B3Cu, func_08907B3C, Word);
SHAPE12(0x0890E764u, func_0890E764, Word);
SHAPE12(0x08977E7Cu, func_08977E7C, Word);
SHAPE12(0x089B59D0u, func_089B59D0, Word);
SHAPE12(0x089D6FB0u, func_089D6FB0, Float);
SHAPE12(0x089F6670u, func_089F6670, Float);
SHAPE12(0x089F66DCu, func_089F66DC, Float);
SHAPE12(0x08AE2A6Cu, func_08AE2A6C, Word);
SHAPE12(0x08AE7DBCu, func_08AE7DBC, Word);
SHAPE12(0x08B27ED8u, func_08B27ED8, Word);
SHAPE12(0x08B3419Cu, func_08B3419C, Word);
SHAPE12(0x08BA4900u, func_08BA4900, Word);
SHAPE12(0x088FBB00u, func_088FBB00, Word);
SHAPE12(0x0892C974u, func_0892C974, Word);
SHAPE12(0x089D6CA4u, func_089D6CA4, Float);
SHAPE12(0x089D78B0u, func_089D78B0, Float);
SHAPE12(0x08A807D0u, func_08A807D0, Word);
SHAPE12(0x0884D470u, func_0884D470, Word);
SHAPE12(0x088ECE38u, func_088ECE38, Word);
SHAPE12(0x089E0478u, func_089E0478, Word);
SHAPE12(0x08A523B0u, func_08A523B0, Word);
SHAPE12(0x08A59888u, func_08A59888, Word);
SHAPE12(0x08AC1474u, func_08AC1474, Word);
SHAPE12(0x08B9EF54u, func_08B9EF54, Word);
SHAPE12(0x08BC382Cu, func_08BC382C, Word);
SHAPE12(0x08BC38C0u, func_08BC38C0, Word);
SHAPE12(0x08BC3954u, func_08BC3954, Word);
SHAPE12(0x08B9F434u, func_08B9F434, Word);
SHAPE12(0x08BB9BB0u, func_08BB9BB0, Word);
SHAPE12(0x08B9F5A0u, func_08B9F5A0, Word);
SHAPE12(0x08B9F634u, func_08B9F634, Word);
SHAPE12(0x08B9F6C8u, func_08B9F6C8, Word);
SHAPE12(0x08BC3670u, func_08BC3670, Word);
