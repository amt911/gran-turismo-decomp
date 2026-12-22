// shape_batch_10: one function per code shape that had no decompiled sibling (tools.function_list added them on 2026-12-22). Written from the asm;
// the siblings that differ only in constants are written by tools.family_clone from these bodies.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace shape_batch_10 {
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

// Passes eight floats of the object (f12-f19) and one more on the stack to 0x08B513B0.
void func_08B504B4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const float extra = float_at(rt, self + 0x20u);
    const float f12 = float_at(rt, self + 0x0u);
    const float f13 = float_at(rt, self + 0x4u);
    const float f14 = float_at(rt, self + 0x8u);
    const float f15 = float_at(rt, self + 0xCu);
    const float f16 = float_at(rt, self + 0x10u);
    const float f17 = float_at(rt, self + 0x14u);
    const float f18 = float_at(rt, self + 0x18u);
    const float f19 = float_at(rt, self + 0x1Cu);
    ctx.fpr[0] = extra;
    GuestFrame frame(ctx, 0x20u);
    put_float(rt, frame.at(0x0u), extra);
    const GuestResult result = call_guest(rt, ctx, 0x08B513B0u, {self}, {f12, f13, f14, f15, f16, f17, f18, f19});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}

// Byte address of a pixel: base + bytes-per-pixel (2 for format 3, else 4) * (x + y * stride rounded up to 64).
void func_08B52B08(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 x = ctx.gpr[5];
    const u32 y = ctx.gpr[6];
    const u32 stride = (word(rt, self + 0x8u) + 0x3Fu) & ~0x3Fu;
    const u32 format = word(rt, self + 0x4u);
    const u32 pixel = x + stride * y;
    const u32 base = word(rt, self + 0x0u);
    const u32 bytes = (format ^ 0x3u) != 0u ? 0x2u : 0x4u;
    ctx.gpr[2] = base + bytes * pixel;
}

// Clears three words of the current entry and ORs the pending 64-bit flags into the accumulated ones.
void func_08B56468(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 index = word(rt, self + 0xD10u);
    const u32 entry = word(rt, self + (index << 2) + 0xD00u);
    put(rt, entry + 0x30u, 0u);
    put(rt, entry + 0x38u, 0u);
    put(rt, entry + 0x34u, 0u);
    const u32 low = word(rt, self + 0xD18u);
    const u32 high = word(rt, self + 0xD1Cu);
    const u32 add_low = word(rt, self + 0xD20u);
    const u32 add_high = word(rt, self + 0xD24u);
    put(rt, self + 0xD18u, low | add_low);
    put(rt, self + 0xD1Cu, high | add_high);
    ctx.gpr[2] = low | add_low;
    ctx.gpr[3] = high | add_high;
}

// Copies a 0x74-byte structure from a2 to a1.
void func_08B9B37C(Runtime &rt, AllegrexContext &ctx) {
    u32 to = ctx.gpr[5];
    u32 from = ctx.gpr[6];
    const u32 end = from + 0x70u;
    u32 second = 0u;
    do {
        const u32 a = word(rt, from + 0x0u);
        const u32 b = word(rt, from + 0x4u);
        const u32 c = word(rt, from + 0x8u);
        const u32 d = word(rt, from + 0xCu);
        put(rt, to + 0x0u, a);
        put(rt, to + 0x4u, b);
        put(rt, to + 0x8u, c);
        put(rt, to + 0xCu, d);
        second = b;
        from += 0x10u;
        to += 0x10u;
    } while (from != end);
    const u32 last = word(rt, from);
    put(rt, to, last);
    ctx.gpr[2] = last;
    ctx.gpr[3] = second;
}

// Adjusts `this` by -0x18, calls its virtual +0x2C and clears two words of the a2 object; answers 1.
void func_08BBA578(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 out = ctx.gpr[6];
    const u32 method = word(rt, word(rt, self) + 0x2Cu);
    GuestFrame frame(ctx, 0x10u);
    call_indirect(rt, ctx, method, {self, ctx.gpr[5], out});
    put(rt, out + 0x14u, 0u);
    put(rt, out + 0x10u, 0u);
    ctx.gpr[2] = 1u;
}

// The entry of a secondary base: `this` moved to the whole object, then the function itself.
void func_08BBA570(Runtime &, AllegrexContext &ctx) {
    gt::tail_call(ctx, 0x08BBA578u, {ctx.gpr[4] - 0x18u});
}

// Calls through a pointer to member function: this-adjustment in +0x10 (bit 0 = virtual), target or vtable offset in +0xC.
void func_08BBD154(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 packed = word(rt, self + 0x10u);
    const u32 base = word(rt, self + 0x4u);
    const u32 half = static_cast<u32>(static_cast<s32>(packed) >> 1);
    const u32 object = base + half;
    u32 target = 0u;
    if ((packed & 0x1u) != 0u) {
        const u32 offset = word(rt, self + 0xCu);
        const u32 entry = word(rt, object) + offset;
        ctx.gpr[2] = entry;
        ctx.gpr[3] = offset;
        target = word(rt, entry);
    } else {
        target = word(rt, self + 0xCu);
        ctx.gpr[2] = half;
        ctx.gpr[3] = packed;
    }
    gt::tail_call(ctx, target, {object, object});
}
// func_08BBD154 with other constants:
void func_08BBD210(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 packed = word(rt, self + 0x10u);
    const u32 base = word(rt, self + 0x4u);
    const u32 half = static_cast<u32>(static_cast<s32>(packed) >> 1);
    const u32 object = base + half;
    u32 target = 0u;
    if ((packed & 0x1u) != 0u) {
        const u32 offset = word(rt, self + 0xCu);
        const u32 entry = word(rt, object) + offset;
        ctx.gpr[2] = entry;
        ctx.gpr[3] = offset;
        target = word(rt, entry);
    } else {
        target = word(rt, self + 0xCu);
        ctx.gpr[2] = half;
        ctx.gpr[3] = packed;
    }
    gt::tail_call(ctx, target, {object, object});
}

// Destructor: sets both vtables, destroys the base and frees the object.
void func_08BDD39C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self + 0x0u, 0x08CC5EA0u);
        put(rt, self + 0xCu, 0x08CC6130u);
        call(rt, ctx, 0x08925F98u, {self});
    }
    gt::tail_call(ctx, 0x08B64654u, {self});
}

// Swaps the 8-byte elements of [a0, a1) with those at a2; answers the end of the second range.
void func_08BF95B0(Runtime &rt, AllegrexContext &ctx) {
    u32 first = ctx.gpr[4];
    const u32 last = ctx.gpr[5];
    u32 other = ctx.gpr[6];
    if (last != first) {
        do {
            const u32 other_low = word(rt, other + 0x0u);
            const u32 other_high = word(rt, other + 0x4u);
            const u32 high = word(rt, first + 0x4u);
            const u32 low = word(rt, first + 0x0u);
            put(rt, first + 0x4u, other_high);
            put(rt, first + 0x0u, other_low);
            first += 0x8u;
            put(rt, other + 0x4u, high);
            put(rt, other + 0x0u, low);
            other += 0x8u;
        } while (first != last);
    }
    ctx.gpr[2] = other;
}

// Static constructor entry: for (1, 0xFFFF) tail calls 0x0897D534 with its four addresses.
void func_0897D580(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x0897D534u, {0x08CF4080u, 0x08CA32D8u, 0x0897D6B8u, 0x0897D674u});
    }
}

// Chooses the three floats by whether +0x1EC is set and goes on to 0x089823F8.
void func_08982BA4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 flag = word(rt, self + 0x1ECu);
    ctx.gpr[2] = flag;
    float f12 = 0.0f;
    float f14 = std::bit_cast<float>(0x43000000u);
    if (flag == 0u) {
        f12 = std::bit_cast<float>(0x3E4CCCCDu);
    } else {
        f14 = std::bit_cast<float>(0x461C4000u);
    }
    ctx.fpr[12] = f12;
    ctx.fpr[13] = std::bit_cast<float>(0x3F800000u);
    ctx.fpr[14] = f14;
    gt::tail_call(ctx, 0x089823F8u, {self});
}

// Resets the state words, stops the current item and restarts through 0x089AB114 with the a1 object.
void func_0899D8C4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 next = ctx.gpr[5];
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 flags = word(rt, self + 0x13Cu);
        put(rt, self + 0x15Cu, 0u);
        put(rt, self + 0x13Cu, flags & ~0x8u);
        put(rt, self + 0x158u, 0u);
        put(rt, self + 0x154u, 0u);
        call(rt, ctx, 0x08A02244u, {self, next});
    }
    gt::tail_call(ctx, 0x089AB114u, {next, 0u});
}

// Initialises the base, clears +0x234 and passes a {0, 0.5} pair to 0x08968ED8.
void func_089B489C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x089E0288u, {self});
    put(rt, self + 0x234u, 0u);
    ctx.fpr[0] = 0.5f;
    put_float(rt, frame.at(0x4u), 0.5f);
    put(rt, frame.at(0x0u), 0u);
    call(rt, ctx, 0x08968ED8u, {self, frame.at(0x0u)});
}

// Splits a doubled parameter at one half and goes on to the curve of that half.
void func_089D67C0(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const float t = ctx.fpr[12];
    const float twice = t + t;
    const float scaled = psp_mul(ctx.fpr[14], std::bit_cast<float>(0x3F000000u));
    const bool low = t < std::bit_cast<float>(0x3F000000u);
    ctx.fpr[0] = t;
    ctx.fpr[14] = scaled;
    if (low) {
        ctx.fpr[12] = twice;
        gt::tail_call(ctx, 0x089D6700u, {});
        return;
    }
    ctx.fpr[12] = twice - std::bit_cast<float>(0x3F800000u);
    ctx.fpr[13] = scaled + ctx.fpr[13];
    gt::tail_call(ctx, 0x089D66D8u, {});
}
// func_089D67C0 with other constants:
void func_089D69D0(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const float t = ctx.fpr[12];
    const float twice = t + t;
    const float scaled = psp_mul(ctx.fpr[14], std::bit_cast<float>(0x3F000000u));
    const bool low = t < std::bit_cast<float>(0x3F000000u);
    ctx.fpr[0] = t;
    ctx.fpr[14] = scaled;
    if (low) {
        ctx.fpr[12] = twice;
        gt::tail_call(ctx, 0x089D6804u, {});
        return;
    }
    ctx.fpr[12] = twice - std::bit_cast<float>(0x3F800000u);
    ctx.fpr[13] = scaled + ctx.fpr[13];
    gt::tail_call(ctx, 0x089D68FCu, {});
}
void func_089D6AA4(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const float t = ctx.fpr[12];
    const float twice = t + t;
    const float scaled = psp_mul(ctx.fpr[14], std::bit_cast<float>(0x3F000000u));
    const bool low = t < std::bit_cast<float>(0x3F000000u);
    ctx.fpr[0] = t;
    ctx.fpr[14] = scaled;
    if (low) {
        ctx.fpr[12] = twice;
        gt::tail_call(ctx, 0x089D6A28u, {});
        return;
    }
    ctx.fpr[12] = twice - std::bit_cast<float>(0x3F800000u);
    ctx.fpr[13] = scaled + ctx.fpr[13];
    gt::tail_call(ctx, 0x089D6A14u, {});
}
void func_089D6E58(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const float t = ctx.fpr[12];
    const float twice = t + t;
    const float scaled = psp_mul(ctx.fpr[14], std::bit_cast<float>(0x3F000000u));
    const bool low = t < std::bit_cast<float>(0x3F000000u);
    ctx.fpr[0] = t;
    ctx.fpr[14] = scaled;
    if (low) {
        ctx.fpr[12] = twice;
        gt::tail_call(ctx, 0x089D6D14u, {});
        return;
    }
    ctx.fpr[12] = twice - std::bit_cast<float>(0x3F800000u);
    ctx.fpr[13] = scaled + ctx.fpr[13];
    gt::tail_call(ctx, 0x089D6CA4u, {});
}
void func_089D6F2C(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const float t = ctx.fpr[12];
    const float twice = t + t;
    const float scaled = psp_mul(ctx.fpr[14], std::bit_cast<float>(0x3F000000u));
    const bool low = t < std::bit_cast<float>(0x3F000000u);
    ctx.fpr[0] = t;
    ctx.fpr[14] = scaled;
    if (low) {
        ctx.fpr[12] = twice;
        gt::tail_call(ctx, 0x089D6EACu, {});
        return;
    }
    ctx.fpr[12] = twice - std::bit_cast<float>(0x3F800000u);
    ctx.fpr[13] = scaled + ctx.fpr[13];
    gt::tail_call(ctx, 0x089D6E9Cu, {});
}
void func_089D701C(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const float t = ctx.fpr[12];
    const float twice = t + t;
    const float scaled = psp_mul(ctx.fpr[14], std::bit_cast<float>(0x3F000000u));
    const bool low = t < std::bit_cast<float>(0x3F000000u);
    ctx.fpr[0] = t;
    ctx.fpr[14] = scaled;
    if (low) {
        ctx.fpr[12] = twice;
        gt::tail_call(ctx, 0x089D6F88u, {});
        return;
    }
    ctx.fpr[12] = twice - std::bit_cast<float>(0x3F800000u);
    ctx.fpr[13] = scaled + ctx.fpr[13];
    gt::tail_call(ctx, 0x089D6F70u, {});
}
void func_089D7110(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const float t = ctx.fpr[12];
    const float twice = t + t;
    const float scaled = psp_mul(ctx.fpr[14], std::bit_cast<float>(0x3F000000u));
    const bool low = t < std::bit_cast<float>(0x3F000000u);
    ctx.fpr[0] = t;
    ctx.fpr[14] = scaled;
    if (low) {
        ctx.fpr[12] = twice;
        gt::tail_call(ctx, 0x089D707Cu, {});
        return;
    }
    ctx.fpr[12] = twice - std::bit_cast<float>(0x3F800000u);
    ctx.fpr[13] = scaled + ctx.fpr[13];
    gt::tail_call(ctx, 0x089D7060u, {});
}
void func_089D7250(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const float t = ctx.fpr[12];
    const float twice = t + t;
    const float scaled = psp_mul(ctx.fpr[14], std::bit_cast<float>(0x3F000000u));
    const bool low = t < std::bit_cast<float>(0x3F000000u);
    ctx.fpr[0] = t;
    ctx.fpr[14] = scaled;
    if (low) {
        ctx.fpr[12] = twice;
        gt::tail_call(ctx, 0x089D71ACu, {});
        return;
    }
    ctx.fpr[12] = twice - std::bit_cast<float>(0x3F800000u);
    ctx.fpr[13] = scaled + ctx.fpr[13];
    gt::tail_call(ctx, 0x089D7154u, {});
}
void func_089D786C(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const float t = ctx.fpr[12];
    const float twice = t + t;
    const float scaled = psp_mul(ctx.fpr[14], std::bit_cast<float>(0x3F000000u));
    const bool low = t < std::bit_cast<float>(0x3F000000u);
    ctx.fpr[0] = t;
    ctx.fpr[14] = scaled;
    if (low) {
        ctx.fpr[12] = twice;
        gt::tail_call(ctx, 0x089D7848u, {});
        return;
    }
    ctx.fpr[12] = twice - std::bit_cast<float>(0x3F800000u);
    ctx.fpr[13] = scaled + ctx.fpr[13];
    gt::tail_call(ctx, 0x089D7824u, {});
}
void func_089D7B9C(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const float t = ctx.fpr[12];
    const float twice = t + t;
    const float scaled = psp_mul(ctx.fpr[14], std::bit_cast<float>(0x3F000000u));
    const bool low = t < std::bit_cast<float>(0x3F000000u);
    ctx.fpr[0] = t;
    ctx.fpr[14] = scaled;
    if (low) {
        ctx.fpr[12] = twice;
        gt::tail_call(ctx, 0x089D7A60u, {});
        return;
    }
    ctx.fpr[12] = twice - std::bit_cast<float>(0x3F800000u);
    ctx.fpr[13] = scaled + ctx.fpr[13];
    gt::tail_call(ctx, 0x089D7920u, {});
}

// Builds a temporary from the a1 object's virtual +0x10 result and returns the a0 object.
void func_08A5B8EC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    const u32 method = word(rt, word(rt, source) + 0x10u);
    const u32 value = call_indirect(rt, ctx, method, {source, source});
    call(rt, ctx, 0x08B85EB8u, {self, value, frame.at(0x0u)});
    ctx.gpr[2] = self;
}

// Assigns a temporary made with 0.0f to the a0 object, then releases it.
void func_08A889A0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    ctx.fpr[12] = 0.0f;
    call_guest(rt, ctx, 0x08A87EECu, {frame.at(0x0u)}, {0.0f});
    if (self != frame.at(0x0u)) {
        call(rt, ctx, 0x08A5BAD8u, {self, word(rt, frame.at(0x0u))});
    }
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0x0u)});
}

// When enabled and the index is in range, goes on to 0x08AC22F4 with that entry's address.
void func_08AC1610(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 index = ctx.gpr[5];
    const u32 enabled = rt.memory().load16(self + 0x3Eu) & 0x1u;
    ctx.gpr[2] = enabled;
    if (enabled == 0u) return;
    const u32 table = word(rt, self + 0x30u);
    ctx.gpr[3] = table;
    const bool inside = index < rt.memory().load16(table + 0x10u);
    ctx.gpr[2] = inside ? 1u : 0u;
    if (!inside) return;
    const u32 offset = index << 2;
    const u32 slot = offset + word(rt, self + 0x34u);
    const u32 object = word(rt, self + 0x38u);
    ctx.gpr[2] = slot;
    gt::tail_call(ctx, 0x08AC22F4u, {object, table + word(rt, slot), offset});
}

// Keeps the pair's second word, hands the first to virtual +0x68 and finishes with virtual +0x58.
void func_08AD4344(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 pair = ctx.gpr[5];
    u32 last = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 second = word(rt, pair + 0x4u);
        const u32 table = word(rt, self);
        put(rt, self + 0x64u, second);
        const u32 method = word(rt, table + 0x68u);
        call_indirect(rt, ctx, method, {self, word(rt, pair + 0x0u), method});
        const u32 vtable = word(rt, self);
        ctx.gpr[2] = vtable;
        last = word(rt, vtable + 0x58u);
    }
    gt::tail_call(ctx, last, {self});
}

// Asks virtual +0x28 of the first of the two children; 5500.0f without any.
void func_08AF4010(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    ctx.gpr[2] = self;
    u32 child = word(rt, self + 0x4u);
    if (child == 0u) {
        child = word(rt, self + 0x8u);
        ctx.fpr[0] = std::bit_cast<float>(0x45ABE000u);
        if (child == 0u) return;
    }
    const u32 table = word(rt, child);
    const u32 method = word(rt, table + 0x28u);
    ctx.gpr[2] = method;
    ctx.gpr[3] = table;
    gt::tail_call(ctx, method, {child});
}
// func_08AF4010 with other constants:
void func_08AF41CC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    ctx.gpr[2] = self;
    u32 child = word(rt, self + 0x4u);
    if (child == 0u) {
        child = word(rt, self + 0x8u);
        ctx.fpr[0] = std::bit_cast<float>(0x3A83126Fu);
        if (child == 0u) return;
    }
    const u32 table = word(rt, child);
    const u32 method = word(rt, table + 0x1Cu);
    ctx.gpr[2] = method;
    ctx.gpr[3] = table;
    gt::tail_call(ctx, method, {child});
}
void func_08AF4210(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    ctx.gpr[2] = self;
    u32 child = word(rt, self + 0x4u);
    if (child == 0u) {
        child = word(rt, self + 0x8u);
        ctx.fpr[0] = std::bit_cast<float>(0x3CBF258Cu);
        if (child == 0u) return;
    }
    const u32 table = word(rt, child);
    const u32 method = word(rt, table + 0x20u);
    ctx.gpr[2] = method;
    ctx.gpr[3] = table;
    gt::tail_call(ctx, method, {child});
}

// Clamps the cursor at +0 into [low, high) given by +4 and +8 (an empty range sets it to high).
void func_08B20760(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 high = word(rt, self + 0x8u);
    const u32 low = word(rt, self + 0x4u);
    ctx.gpr[3] = low;
    if (low == high) {
        put(rt, self + 0x0u, high);
        return;
    }
    const s32 cursor = static_cast<s32>(word(rt, self + 0x0u));
    const bool below_high = cursor < static_cast<s32>(high);
    if (cursor < static_cast<s32>(low)) {
        ctx.gpr[2] = 1u;
        put(rt, self + 0x0u, low);
        return;
    }
    ctx.gpr[2] = high - 1u;
    if (!below_high) put(rt, self + 0x0u, high - 1u);
}

// Deletes a non-null object: destroys the member at +4 and frees it.
void func_08BABA0C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[5];
    {
        GuestFrame frame(ctx, 0x10u);
        if (object == 0u) return;
        call(rt, ctx, 0x08B28DC4u, {object + 0x4u, object});
    }
    gt::tail_call(ctx, 0x08B64654u, {object});
}
// func_08BABA0C with other constants:
void func_08BDFED4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[5];
    {
        GuestFrame frame(ctx, 0x10u);
        if (object == 0u) return;
        call(rt, ctx, 0x08929978u, {object + 0x4u, object});
    }
    gt::tail_call(ctx, 0x08B64654u, {object});
}

// Attaches the a1 object with this one's +4, then stores this one's +8 into its record.
void func_08C2188C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 other = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08A61DD4u, {other, word(rt, self + 0x4u)});
    const u32 record = word(rt, other + 0x3Cu);
    const u32 value = word(rt, self + 0x8u);
    put(rt, record + 0x1Cu, value);
    ctx.gpr[2] = value;
    ctx.gpr[3] = record;
}

// Destructor: sets both vtables, destroys the base and goes on to 0x08A5BC54.
void func_0880A8DC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self + 0x0u, 0x08CB9EF0u);
        put(rt, self + 0x38u, 0x08CBA128u);
        call(rt, ctx, 0x0896BC0Cu, {self});
    }
    gt::tail_call(ctx, 0x08A5BC54u, {self, 0xF0u, 0x4u});
}
// func_0880A8DC with other constants:
void func_0880DA14(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self + 0x0u, 0x08CB9550u);
        put(rt, self + 0x38u, 0x08CB9788u);
        call(rt, ctx, 0x0896BC0Cu, {self});
    }
    gt::tail_call(ctx, 0x08A5BC54u, {self, 0xF0u, 0x4u});
}
void func_08976B9C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self + 0x0u, 0x08CCCD10u);
        put(rt, self + 0x38u, 0x08CCCF68u);
        call(rt, ctx, 0x08993ECCu, {self});
    }
    gt::tail_call(ctx, 0x08A5BC54u, {self, 0x150u, 0x4u});
}
void func_089770C0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self + 0x0u, 0x08CCA998u);
        put(rt, self + 0x38u, 0x08CCABF0u);
        call(rt, ctx, 0x089FE990u, {self});
    }
    gt::tail_call(ctx, 0x08A5BC54u, {self, 0x140u, 0x4u});
}
void func_089921A8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self + 0x0u, 0x08CCC310u);
        put(rt, self + 0x38u, 0x08CCC4F0u);
        call(rt, ctx, 0x089FFD5Cu, {self});
    }
    gt::tail_call(ctx, 0x08A5BC54u, {self, 0xA4u, 0x4u});
}
void func_0899574C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self + 0x0u, 0x08CC9AE8u);
        put(rt, self + 0x38u, 0x08CC9D40u);
        call(rt, ctx, 0x08994D78u, {self});
    }
    gt::tail_call(ctx, 0x08A5BC54u, {self, 0x130u, 0x4u});
}
void func_0899B004(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self + 0x0u, 0x08CC9138u);
        put(rt, self + 0x38u, 0x08CC9390u);
        call(rt, ctx, 0x08994D78u, {self});
    }
    gt::tail_call(ctx, 0x08A5BC54u, {self, 0x130u, 0x4u});
}
void func_089A2A1C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self + 0x0u, 0x08CBAAA8u);
        put(rt, self + 0x38u, 0x08CBAD00u);
        call(rt, ctx, 0x08A0DD40u, {self});
    }
    gt::tail_call(ctx, 0x08A5BC54u, {self, 0x120u, 0x4u});
}
void func_089B56B0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self + 0x0u, 0x08CCAE88u);
        put(rt, self + 0x38u, 0x08CCB068u);
        call(rt, ctx, 0x089FFD5Cu, {self});
    }
    gt::tail_call(ctx, 0x08A5BC54u, {self, 0xA0u, 0x4u});
}
void func_089ED38C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self + 0x0u, 0x08CC8C48u);
        put(rt, self + 0x38u, 0x08CC8EA0u);
        call(rt, ctx, 0x08993ECCu, {self});
    }
    gt::tail_call(ctx, 0x08A5BC54u, {self, 0x150u, 0x4u});
}
void func_089ED8B0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self + 0x0u, 0x08CC8758u);
        put(rt, self + 0x38u, 0x08CC89B0u);
        call(rt, ctx, 0x089FE990u, {self});
    }
    gt::tail_call(ctx, 0x08A5BC54u, {self, 0x140u, 0x4u});
}
void func_089FC788(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self + 0x0u, 0x08CC79C0u);
        put(rt, self + 0x38u, 0x08CC7C18u);
        call(rt, ctx, 0x08A0DD40u, {self});
    }
    gt::tail_call(ctx, 0x08A5BC54u, {self, 0x120u, 0x4u});
}
void func_089FE9C8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self + 0x0u, 0x08CC84E0u);
        put(rt, self + 0x38u, 0x08CC8738u);
        call(rt, ctx, 0x08A0DD40u, {self});
    }
    gt::tail_call(ctx, 0x08A5BC54u, {self, 0x140u, 0x4u});
}
void func_08A03944(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self + 0x0u, 0x08CBB0A8u);
        put(rt, self + 0x38u, 0x08CBB300u);
        call(rt, ctx, 0x08A0298Cu, {self});
    }
    gt::tail_call(ctx, 0x08A5BC54u, {self, 0x120u, 0x4u});
}
void func_08A0DD78(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self + 0x0u, 0x08CBA830u);
        put(rt, self + 0x38u, 0x08CBAA88u);
        call(rt, ctx, 0x08A0298Cu, {self});
    }
    gt::tail_call(ctx, 0x08A5BC54u, {self, 0x120u, 0x4u});
}

// Copies the six words of record a2 (24 bytes each) to a1.
void func_088A01F0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 out = ctx.gpr[5];
    const u32 index = ctx.gpr[6];
    const u32 record = (index << 5) - (index << 3) + word(rt, self + 0x8u);
    const u32 last = word(rt, record + 0xECu);
    const u32 a = word(rt, record + 0xD8u);
    const u32 b = word(rt, record + 0xDCu);
    const u32 c = word(rt, record + 0xE0u);
    const u32 d = word(rt, record + 0xE4u);
    const u32 e = word(rt, record + 0xE8u);
    put(rt, out + 0x14u, last);
    put(rt, out + 0x0u, a);
    put(rt, out + 0x4u, b);
    put(rt, out + 0x8u, c);
    put(rt, out + 0xCu, d);
    put(rt, out + 0x10u, e);
    ctx.gpr[2] = record;
}

// Sets the default values of the a1 record; answers 1.
void func_088AF0B0(Runtime &rt, AllegrexContext &ctx) {
    const u32 record = ctx.gpr[5];
    ctx.fpr[0] = 1.0f;
    put_float(rt, record + 0x10u, 1.0f);
    put(rt, record + 0x30u, 0xFFFFFFFFu);
    put(rt, record + 0x34u, 0xFFFFFFFFu);
    rt.memory().store8(record + 0x2Cu, 0u);
    put(rt, record + 0xCu, 0u);
    put(rt, record + 0x18u, 0u);
    put_float(rt, record + 0x1Cu, 1.0f);
    put(rt, record + 0x20u, 0u);
    put(rt, record + 0x24u, 0u);
    put(rt, record + 0x14u, 0u);
    rt.memory().store8(record + 0x2Du, 0u);
    rt.memory().store8(record + 0x2Fu, 0u);
    ctx.gpr[2] = 1u;
}

// (f14 - curve(1 - f12, 0, f14)) + f13, the curve at 0x089D6804.
void func_089D68FC(Runtime &rt, AllegrexContext &ctx) {
    const float flipped = 1.0f - ctx.fpr[12];
    const float offset = ctx.fpr[13];
    const float height = ctx.fpr[14];
    GuestFrame frame(ctx, 0x20u);
    ctx.fpr[12] = flipped;
    ctx.fpr[13] = 0.0f;
    const GuestResult result = call_guest(rt, ctx, 0x089D6804u, {}, {flipped, 0.0f, height});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = (height - result.f0) + offset;
}

// f(f12 * pi/2) * f14 + f13, f at 0x08B66524.
void func_089D71AC(Runtime &rt, AllegrexContext &ctx) {
    const float angle = psp_mul(ctx.fpr[12], std::bit_cast<float>(0x3FC90FDBu));
    const float offset = ctx.fpr[13];
    const float height = ctx.fpr[14];
    GuestFrame frame(ctx, 0x20u);
    ctx.fpr[12] = angle;
    const GuestResult result = call_guest(rt, ctx, 0x08B66524u, {}, {angle, offset, height});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = psp_mul(result.f0, height) + offset;
}

// Copy assignment: the base, then the word at +0x128 and the byte at +0x124.
void func_089FE534(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08A0D0CCu, {self, source});
    if (source == 0u) return;
    const u32 value = word(rt, source + 0x128u);
    const u32 flag = rt.memory().load8(source + 0x124u);
    put(rt, self + 0x128u, value);
    rt.memory().store8(self + 0x124u, static_cast<std::uint8_t>(flag));
    ctx.gpr[2] = value;
    ctx.gpr[3] = flag;
}

// Counted initialisation: the first use stores what 0x08C7A888 returns, every use counts up.
void func_08AEB6EC(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    u32 count = word(rt, 0x08D42038u);
    if (count == 0u) {
        const u32 handle = call(rt, ctx, 0x08C7A888u);
        put(rt, 0x08D4203Cu, handle);
        count = word(rt, 0x08D42038u);
    }
    count += 1u;
    put(rt, 0x08D42038u, count);
    ctx.gpr[2] = count;
}

// Copies 0x88 bytes from the data of the a1 object (virtual +0x40) to a0.
void func_08AFA790(Runtime &rt, AllegrexContext &ctx) {
    const u32 to = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    const u32 method = word(rt, word(rt, source) + 0x40u);
    const u32 data = call_indirect(rt, ctx, method, {source, 0u});
    call(rt, ctx, 0x08B79BACu, {to, data, 0x88u});
    ctx.gpr[2] = to;
}

// Registers the callback 0x08B106F0 and keeps the id.
void func_08B10300(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x0u), 0x08B106F0u);
    rt.memory().store8(0x08D47495u, 1u);
    put(rt, frame.at(0x4u), 0u);
    const u32 id = call(rt, ctx, 0x08B1B96Cu, {frame.at(0x0u), 0u, 0u, 1u});
    put(rt, 0x08D4749Cu, id);
}

// Finds in the list at +0x30 the item whose first word is a1; 0 without one.
void func_08B47DD8(Runtime &rt, AllegrexContext &ctx) {
    const u32 key = ctx.gpr[5];
    u32 node = word(rt, ctx.gpr[4] + 0x30u);
    u32 found = 0u;
    while (node != 0u) {
        const u32 item = word(rt, node + 0x0u);
        const u32 first = word(rt, item + 0x0u);
        if (first == key) {
            found = item;
            break;
        }
        node = word(rt, node + 0x8u);
    }
    ctx.gpr[3] = node;
    ctx.gpr[2] = found;
}

// Finds in the list at +0x10 the item whose first word is a1; 0 without one.
void func_08B48078(Runtime &rt, AllegrexContext &ctx) {
    const u32 key = ctx.gpr[5];
    u32 node = word(rt, ctx.gpr[4] + 0x10u);
    u32 found = 0u;
    while (node != 0u) {
        const u32 item = word(rt, node + 0x0u);
        const u32 first = word(rt, item + 0x0u);
        if (first == key) {
            found = item;
            break;
        }
        node = word(rt, node + 0x8u);
    }
    ctx.gpr[3] = node;
    ctx.gpr[2] = found;
}

// Copies the four floats that 0x08B4B4A0 answers to a1.
void func_08B4BAB0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 out = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x08B4B4A0u, {self, frame.at(0x0u)});
    const u32 b = word(rt, frame.at(0x4u));
    const u32 c = word(rt, frame.at(0x8u));
    const u32 d = word(rt, frame.at(0xCu));
    const u32 a = word(rt, frame.at(0x0u));
    put(rt, out + 0x4u, b);
    put(rt, out + 0x0u, a);
    put(rt, out + 0xCu, d);
    put(rt, out + 0x8u, c);
}

// Records in the t3 result where the key of a0 matches: the t1 end, else the a3 node; answers 0.
void func_08B6283C(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = ctx.gpr[6];
    const u32 node = ctx.gpr[7];
    const u32 position = ctx.gpr[8];
    const u32 limit = ctx.gpr[9];
    const u32 end = ctx.gpr[10];
    const u32 out = ctx.gpr[11];
    const u32 key = word(rt, ctx.gpr[4] + 0x4u);
    ctx.gpr[2] = 0u;
    if (position == end && key == word(rt, limit + 0x4u)) {
        put(rt, out + 0x8u, value);
        return;
    }
    if (key != word(rt, node + 0x4u)) return;
    put(rt, out + 0xCu, 1u);
    put(rt, out + 0x0u, position);
    put(rt, out + 0x4u, value);
}

// Thunk destructor (this - 4): sets the vtables, destroys the base and frees the object.
void func_08BBB654(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self + 0x4u, 0x08CC4020u);
        put(rt, self + 0x0u, 0x08CC1730u);
        call(rt, ctx, 0x08AF20E8u, {self});
    }
    gt::tail_call(ctx, 0x08B64654u, {self});
}

// The entry of a secondary base: `this` moved to the whole object, then the function itself.
void func_08BBB64C(Runtime &, AllegrexContext &ctx) {
    gt::tail_call(ctx, 0x08BBB654u, {ctx.gpr[4] - 0x4u});
}

// Copies a 0x28-byte structure from a2 to a1.
void func_08BBC710(Runtime &rt, AllegrexContext &ctx) {
    u32 to = ctx.gpr[5];
    u32 from = ctx.gpr[6];
    const u32 end = from + 0x20u;
    do {
        const u32 a = word(rt, from + 0x0u);
        const u32 b = word(rt, from + 0x4u);
        const u32 c = word(rt, from + 0x8u);
        const u32 d = word(rt, from + 0xCu);
        put(rt, to + 0x0u, a);
        put(rt, to + 0x4u, b);
        put(rt, to + 0x8u, c);
        put(rt, to + 0xCu, d);
        from += 0x10u;
        to += 0x10u;
    } while (from != end);
    const u32 high = word(rt, from + 0x4u);
    const u32 low = word(rt, from + 0x0u);
    put(rt, to + 0x4u, high);
    put(rt, to + 0x0u, low);
    ctx.gpr[2] = high;
    ctx.gpr[3] = low;
}

// Destructor: sets the four vtables, destroys the base and frees the object.
void func_08BDCCF0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self + 0x0u, 0x08CC5CA0u);
        put(rt, self + 0x2Cu, 0x08CC6130u);
        put(rt, self + 0x84u, 0x08CC6130u);
        put(rt, self + 0x58u, 0x08CC6130u);
        call(rt, ctx, 0x08925F98u, {self});
    }
    gt::tail_call(ctx, 0x08B64654u, {self});
}

// With flag 0x200 of +0x60, passes what 0x08A0F8C8 answers to 0x088350E4.
void func_088350F4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    u32 value = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 flag = word(rt, self + 0x60u) & 0x200u;
        ctx.gpr[2] = flag;
        if (flag == 0u) return;
        value = call(rt, ctx, 0x08A0F8C8u, {self});
    }
    gt::tail_call(ctx, 0x088350E4u, {self, value});
}

// Clears the six slots and the words from +0x18 to +0x40.
void func_0887BFCC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    u32 slot = self;
    for (u32 index = 0u; index != 0x6u; ++index) {
        put(rt, slot, 0u);
        slot += 0x4u;
    }
    put(rt, self + 0x40u, 0u);
    put(rt, self + 0x18u, 0u);
    put(rt, self + 0x1Cu, 0u);
    put(rt, self + 0x20u, 0u);
    put(rt, self + 0x24u, 0u);
    put(rt, self + 0x28u, 0u);
    put(rt, self + 0x2Cu, 0u);
    put(rt, self + 0x30u, 0u);
    put(rt, self + 0x34u, 0u);
    put(rt, self + 0x38u, 0u);
    put(rt, self + 0x3Cu, 0u);
    ctx.gpr[2] = slot;
    ctx.gpr[3] = 0x6u;
}

// Static constructor entry: for (1, 0xFFFF) sets the four floats at 0x08CE2FE0.
void func_08899DDC(Runtime &rt, AllegrexContext &ctx) {
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    ctx.gpr[3] = 0x08CE2FE0u;
    ctx.fpr[2] = 1.0f;
    if (priority != 0xFFFFu) return;
    ctx.fpr[0] = 5.0f;
    ctx.fpr[1] = std::bit_cast<float>(0x3E19999Au);
    put_float(rt, 0x08CE2FE0u + 0xCu, 1.0f);
    put_float(rt, 0x08CE2FE0u, 5.0f);
    put(rt, 0x08CE2FE0u + 0x4u, 0x3E19999Au);
    put_float(rt, 0x08CE2FE0u + 0x8u, 1.0f);
}

// Message dispatch: 0 goes to the listener's virtual +0xC0, 1 to 0x088DA964, others answer 1.
void func_088DC804(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 kind = ctx.gpr[5];
    const u32 first = ctx.gpr[7];
    const u32 second = ctx.gpr[8];
    ctx.gpr[3] = kind;
    if (kind == 0u) {
        const u32 listener = word(rt, self + 0x134u);
        ctx.gpr[2] = listener;
        if (listener == 0u) return;
        const u32 table = word(rt, listener);
        ctx.gpr[2] = table;
        const u32 method = word(rt, table + 0xC0u);
        gt::tail_call(ctx, method, {listener, word(rt, ctx.gpr[9]), first, second});
        return;
    }
    ctx.gpr[2] = 1u;
    if (kind == 1u) gt::tail_call(ctx, 0x088DA964u, {self, first, ctx.gpr[6], second});
}

// Runs 0x089191DC on the two sub-objects at +0x4E0 and +0xF00.
void func_08927304(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 first = ctx.gpr[5];
    const u32 second = ctx.gpr[6];
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x089191DCu, {self + 0x4E0u, first, second});
    }
    gt::tail_call(ctx, 0x089191DCu, {self + 0xF00u, first, second});
}

// Hands two values of this object to the target at +0x1C.
void func_089D5C90(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    u32 target = 0u;
    u32 value = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        target = word(rt, self + 0x1Cu);
        const u32 first = call(rt, ctx, 0x089D5B30u, {self});
        call(rt, ctx, 0x089A930Cu, {target, first});
        target = word(rt, self + 0x1Cu);
        value = call(rt, ctx, 0x08A0C918u);
    }
    gt::tail_call(ctx, 0x089A930Cu, {target, value});
}

// Assigns a temporary made with pi to the a0 object, then releases it.
void func_08AA30A0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const float pi = std::bit_cast<float>(0x40490FDBu);
    GuestFrame frame(ctx, 0x20u);
    ctx.fpr[12] = pi;
    call_guest(rt, ctx, 0x08A87EECu, {frame.at(0x0u)}, {pi});
    if (self != frame.at(0x0u)) {
        call(rt, ctx, 0x08A5BAD8u, {self, word(rt, frame.at(0x0u))});
    }
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0x0u)});
}

// Static constructor/destructor entry of the object at 0x08CFFA20.
void func_08ABA200(Runtime &rt, AllegrexContext &ctx) {
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[2] = 0xFFFFu;
    if (phase == 1u) {
        if (priority == 0xFFFFu) gt::tail_call(ctx, 0x08C3C140u, {0x08CFFA20u});
        return;
    }
    if (phase != 0u || priority != 0xFFFFu) return;
    ctx.gpr[2] = 0x08CD6008u;
    put(rt, 0x08CFFA20u, 0x08CD6008u);
    gt::tail_call(ctx, 0x08B1FD74u, {0x08CFFA20u});
}
// func_08ABA200 with other constants:
void func_08AD5E4C(Runtime &rt, AllegrexContext &ctx) {
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[2] = 0xFFFFu;
    if (phase == 1u) {
        if (priority == 0xFFFFu) gt::tail_call(ctx, 0x08C3E08Cu, {0x08D40598u});
        return;
    }
    if (phase != 0u || priority != 0xFFFFu) return;
    ctx.gpr[2] = 0x08CD6ED8u;
    put(rt, 0x08D40598u, 0x08CD6ED8u);
    gt::tail_call(ctx, 0x08B1F878u, {0x08D40598u});
}
void func_08B23F3C(Runtime &rt, AllegrexContext &ctx) {
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[2] = 0xFFFFu;
    if (phase == 1u) {
        if (priority == 0xFFFFu) gt::tail_call(ctx, 0x08C4FBC4u, {0x08D68C8Cu});
        return;
    }
    if (phase != 0u || priority != 0xFFFFu) return;
    ctx.gpr[2] = 0x08CD95F0u;
    put(rt, 0x08D68C8Cu, 0x08CD95F0u);
    gt::tail_call(ctx, 0x08B1F878u, {0x08D68C8Cu});
}

// Reads a2 sectors (64 KiB when more than 32) and answers the sector count, -1 for a partial one, or the error.
void func_08ACCD68(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 buffer = ctx.gpr[5];
    const u32 sectors = ctx.gpr[6];
    const u32 fits = sectors < 0x21u ? 1u : 0u;
    const u32 size = fits != 0u ? sectors << 11 : 0x10000u;
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x0u), buffer);
    put(rt, frame.at(0x4u), size);
    const u32 got = call(rt, ctx, 0x08B0C650u, {self + 0x40u, frame.at(0x0u), fits});
    const u32 rest = got & 0x7FFu;
    ctx.gpr[3] = rest;
    if (static_cast<s32>(got) < 0) return;
    ctx.gpr[2] = rest == 0u ? static_cast<u32>(static_cast<s32>(got) >> 11) : 0xFFFFFFFFu;
}

// Thunk destructor (this - 0x38): sets the vtables, releases the member at +0x7C and goes on to 0x08A101F8.
void func_08B89AF4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self + 0x0u, 0x08CBDDE8u);
        put(rt, self + 0x38u, 0x08CBDFB4u);
        call(rt, ctx, 0x08A5B9ECu, {self + 0x7Cu});
    }
    gt::tail_call(ctx, 0x08A101F8u, {self});
}

// The entry of a secondary base: `this` moved to the whole object, then the function itself.
void func_08B89AEC(Runtime &, AllegrexContext &ctx) {
    gt::tail_call(ctx, 0x08B89AF4u, {ctx.gpr[4] - 0x38u});
}

// Deletes a non-null object: destroys it and its member at +4, then frees it.
void func_08B89D30(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[5];
    {
        GuestFrame frame(ctx, 0x10u);
        if (object == 0u) return;
        call(rt, ctx, 0x08817988u, {object, object});
        call(rt, ctx, 0x08B89CF0u, {object + 0x4u});
    }
    gt::tail_call(ctx, 0x08B64654u, {object});
}

// Thunk destructor (this - 0xC): sets the four vtables and frees the object.
void func_08BB8090(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4] - 0xCu;
    put(rt, self + 0x0u, 0x08CC2128u);
    put(rt, self + 0xCu, 0x08CC2170u);
    put(rt, self + 0x8u, 0x08CC2158u);
    put(rt, self + 0x4u, 0x08CC2140u);
    ctx.gpr[2] = 0x08CC2158u;
    ctx.gpr[3] = 0x08CC2140u;
    gt::tail_call(ctx, 0x08B64654u, {self});
}

// Thunk destructor (this - 0xC): sets the four vtables.
void func_08BB810C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4] - 0xCu;
    put(rt, self + 0x0u, 0x08CC2128u);
    put(rt, self + 0xCu, 0x08CC2170u);
    put(rt, self + 0x8u, 0x08CC2158u);
    put(rt, self + 0x4u, 0x08CC2140u);
    ctx.gpr[2] = 0x08CC2158u;
    ctx.gpr[3] = 0x08CC2140u;
}

// Thunk (this - 0x18): describes entry a1 (32 bytes) of the current group into the a2 record; answers 1.
void func_08BBAF84(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 index = ctx.gpr[5];
    const u32 out = ctx.gpr[6];
    const u32 group = word(rt, self + 0x48u);
    const u32 slot = (group << 4) - (group << 2) + self;
    const u32 entry = word(rt, slot + 0x1Cu) + (index << 5);
    const std::uint16_t count = rt.memory().load16(entry + 0x1Cu);
    put(rt, out + 0x8u, entry + 0x10u);
    rt.memory().store16(out + 0x0u, count);
    put(rt, out + 0xCu, 0u);
    rt.memory().store16(out + 0x2u, 0u);
    put(rt, out + 0x4u, entry);
    ctx.gpr[2] = 1u;
    ctx.gpr[3] = entry + 0x10u;
}

// The entry of a secondary base: `this` moved to the whole object, then the function itself.
void func_08BBAF7C(Runtime &, AllegrexContext &ctx) {
    gt::tail_call(ctx, 0x08BBAF84u, {ctx.gpr[4] - 0x18u});
}

// Static constructor/destructor entry of the object at 0x08CE28A0.
void func_08805510(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase == 1u) {
        ctx.gpr[2] = 0xFFFFu;
        if (priority == 0xFFFFu) gt::tail_call(ctx, 0x08A9BA9Cu, {0x08CE28A0u, 0x08CF6ED8u});
        return;
    }
    ctx.gpr[2] = 1u;
    if (phase != 0u) return;
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) gt::tail_call(ctx, 0x08A5B9ECu, {0x08CE28A0u});
}
// func_08805510 with other constants:
void func_0890B504(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase == 1u) {
        ctx.gpr[2] = 0xFFFFu;
        if (priority == 0xFFFFu) gt::tail_call(ctx, 0x08BDAE2Cu, {0x08CE9F74u, 0x08CA1738u});
        return;
    }
    ctx.gpr[2] = 1u;
    if (phase != 0u) return;
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) gt::tail_call(ctx, 0x08BDAEACu, {0x08CE9F74u});
}
void func_08ABD6BC(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase == 1u) {
        ctx.gpr[2] = 0xFFFFu;
        if (priority == 0xFFFFu) gt::tail_call(ctx, 0x08C1A21Cu, {0x08CFFAC4u, 0x08CB43BCu});
        return;
    }
    ctx.gpr[2] = 1u;
    if (phase != 0u) return;
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) gt::tail_call(ctx, 0x08C1A2D4u, {0x08CFFAC4u});
}
void func_08B22DB8(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase == 1u) {
        ctx.gpr[2] = 0xFFFFu;
        if (priority == 0xFFFFu) gt::tail_call(ctx, 0x08C19C20u, {0x08D68C74u, 0x08CB53CCu});
        return;
    }
    ctx.gpr[2] = 1u;
    if (phase != 0u) return;
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) gt::tail_call(ctx, 0x08C19C60u, {0x08D68C74u});
}

// Static constructor entry: for (1, 0xFFFF) registers the class through 0x08A92114.
void func_0880855C(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CE28E8u, 0x08C97FC0u, 0x1Cu, 0x0880852Cu, 0x08808E54u, 0x08808550u});
    }
}
// func_0880855C with other constants:
void func_08809B30(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CE292Cu, 0x08C981ECu, 0x120u, 0x08809AF8u, 0x0880A240u, 0x08809B1Cu});
    }
}
void func_0880A5B0(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CE2948u, 0x08C98278u, 0xF0u, 0x0880A500u, 0x0880AA04u, 0x0880A524u});
    }
}
void func_0880AAB8(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CE2964u, 0x08C982F0u, 0xF0u, 0x0880AA1Cu, 0x0880B0ECu, 0x0880AA40u});
    }
}
void func_0880D6E8(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CE29B8u, 0x08C985D0u, 0xF0u, 0x0880D638u, 0x0880DB3Cu, 0x0880D65Cu});
    }
}
void func_0881B07C(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CE2AACu, 0x08C98F04u, 0x1Cu, 0x0881B030u, 0x0881C890u, 0x0881B054u});
    }
}
void func_08824718(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CE2B20u, 0x08C99B08u, 0x18u, 0x08824638u, 0x088257FCu, 0x0882465Cu});
    }
}
void func_088351BC(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CE2B94u, 0x08C9B570u, 0x88u, 0x088350B4u, 0x08835928u, 0x088350D8u});
    }
}
void func_08837518(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CE2BE4u, 0x08C9BA20u, 0x14u, 0x08837400u, 0x08837DA4u, 0x08837424u});
    }
}
void func_08838DCC(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CE2C00u, 0x08C9BB9Cu, 0x1Cu, 0x08838D70u, 0x08839FD0u, 0x08838D94u});
    }
}
void func_08841784(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CE2C24u, 0x08C9C528u, 0x1Cu, 0x08841744u, 0x08842CACu, 0x08841768u});
    }
}
void func_08843414(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CE2C40u, 0x08C9C78Cu, 0x1Cu, 0x088433CCu, 0x08844174u, 0x088433F0u});
    }
}
void func_0884464C(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CE2C5Cu, 0x08C9C910u, 0x1Cu, 0x088445FCu, 0x08845090u, 0x08844620u});
    }
}
void func_088457A0(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CE2C78u, 0x08C9CA5Cu, 0x1Cu, 0x08845760u, 0x08846070u, 0x08845784u});
    }
}
void func_08846E6C(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CE2C94u, 0x08C9CB88u, 0x1Cu, 0x08846E18u, 0x0884838Cu, 0x08846E3Cu});
    }
}
void func_0884C6D4(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CE2CB0u, 0x08C9D05Cu, 0x28u, 0x0884C464u, 0x0884CF6Cu, 0x0884C488u});
    }
}
void func_0884D3EC(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CE2CCCu, 0x08C9D160u, 0x1Cu, 0x0884D3A0u, 0x0884ED38u, 0x0884D3C4u});
    }
}
void func_08854694(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CE2D0Cu, 0x08C9E154u, 0x1Cu, 0x08854640u, 0x088554CCu, 0x08854664u});
    }
}
void func_08858708(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CE2D28u, 0x08C9E578u, 0x1Cu, 0x088586C0u, 0x08858BD4u, 0x088586E4u});
    }
}
void func_08965558(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CF3A38u, 0x08CA243Cu, 0x24u, 0x08965424u, 0x08965698u, 0x08965448u});
    }
}
void func_08973CD0(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CF3F68u, 0x08CA2BACu, 0x28u, 0x08973B5Cu, 0x08974298u, 0x08973B80u});
    }
}
void func_08976870(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CF4014u, 0x08CA2E60u, 0x150u, 0x089767C0u, 0x08976CC4u, 0x089767E4u});
    }
}
void func_08976D94(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CF4030u, 0x08CA2ED0u, 0x140u, 0x08976CE4u, 0x089771E8u, 0x08976D08u});
    }
}
void func_0897D814(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CF40A8u, 0x08CA32F4u, 0x38u, 0x0897D6D4u, 0x0897E21Cu, 0x0897D6F8u});
    }
}
void func_089916E8(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CF437Cu, 0x08CA3F64u, 0x1Cu, 0x08991604u, 0x0899185Cu, 0x08991628u});
    }
}
void func_08991BD8(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CF4398u, 0x08CA3FD4u, 0xA4u, 0x08991AE0u, 0x089922D0u, 0x08991B04u});
    }
}
void func_0899268C(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CF43B4u, 0x08CA404Cu, 0x140u, 0x089922F0u, 0x08992F5Cu, 0x08992314u});
    }
}
void func_0899B8F0(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CF46B0u, 0x08CA46D0u, 0x48u, 0x0899B8C0u, 0x0899C204u, 0x0899B8E4u});
    }
}
void func_0899C254(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CF46CCu, 0x08CA47C4u, 0x2Cu, 0x0899C21Cu, 0x0899C650u, 0x0899C240u});
    }
}
void func_089A2650(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CF4820u, 0x08CA4B7Cu, 0x120u, 0x089A24F8u, 0x089A2B44u, 0x089A251Cu});
    }
}
void func_089B4840(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CF4BA4u, 0x08CA5748u, 0x240u, 0x089B4808u, 0x089B4FB8u, 0x089B482Cu});
    }
}
void func_089B50E4(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CF4BC0u, 0x08CA5850u, 0xA0u, 0x089B4FD8u, 0x089B57D8u, 0x089B4FFCu});
    }
}
void func_089B9F24(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CF4CA4u, 0x08CA5BACu, 0x20u, 0x089B9E6Cu, 0x089BA0A0u, 0x089B9E90u});
    }
}
void func_089C3754(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CF4E2Cu, 0x08CA6240u, 0x2Cu, 0x089C35FCu, 0x089C38B0u, 0x089C3620u});
    }
}
void func_089D4D10(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CF515Cu, 0x08CA6C64u, 0x24u, 0x089D4CACu, 0x089D4E34u, 0x089D4CD0u});
    }
}
void func_089D50BC(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CF5178u, 0x08CA6CD4u, 0x3Cu, 0x089D5004u, 0x089D53B0u, 0x089D5028u});
    }
}
void func_089D551C(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CF5194u, 0x08CA6D50u, 0x40u, 0x089D5464u, 0x089D5A84u, 0x089D5488u});
    }
}
void func_089D5C34(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CF51B0u, 0x08CA6DD4u, 0x3Cu, 0x089D5B3Cu, 0x089D6608u, 0x089D5B60u});
    }
}
void func_089ED060(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CF5788u, 0x08CA7CF8u, 0x150u, 0x089ECFB0u, 0x089ED4B4u, 0x089ECFD4u});
    }
}
void func_089ED584(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CF57A4u, 0x08CA7D68u, 0x140u, 0x089ED4D4u, 0x089ED9D8u, 0x089ED4F8u});
    }
}
void func_089F0C34(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CF58ACu, 0x08CA7FF0u, 0x2Cu, 0x089F0BFCu, 0x089F1054u, 0x089F0C20u});
    }
}
void func_089F54AC(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CF5998u, 0x08CA8278u, 0x24u, 0x089F5448u, 0x089F58A0u, 0x089F546Cu});
    }
}
void func_089F5B00(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CF59B4u, 0x08CA82F4u, 0x24u, 0x089F5A9Cu, 0x089F5EF4u, 0x089F5AC0u});
    }
}
void func_089FC45C(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CF5B48u, 0x08CA86B4u, 0x120u, 0x089FB8E8u, 0x089FC8B0u, 0x089FB90Cu});
    }
}
void func_089FD9E8(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CF5BA8u, 0x08CA87C0u, 0x1Cu, 0x089FD940u, 0x089FDF74u, 0x089FD964u});
    }
}
void func_089FDFF0(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CF5BC4u, 0x08CA8850u, 0x24u, 0x089FDF8Cu, 0x089FE114u, 0x089FDFB0u});
    }
}
void func_089FEE40(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CF5C30u, 0x08CA893Cu, 0x24u, 0x089FEE08u, 0x089FEF64u, 0x089FEE2Cu});
    }
}
void func_08A03618(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CF5D5Cu, 0x08CA8C9Cu, 0x120u, 0x08A03570u, 0x08A03A6Cu, 0x08A03594u});
    }
}
void func_08A03B08(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CF5D78u, 0x08CA8D04u, 0x40u, 0x08A03A8Cu, 0x08A04BC4u, 0x08A03AB0u});
    }
}
void func_08A0BADC(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CF5FC4u, 0x08CA9280u, 0x24u, 0x08A0B9C4u, 0x08A0C054u, 0x08A0B9E8u});
    }
}
void func_08A0C124(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CF5FE0u, 0x08CA92F8u, 0x34u, 0x08A0C06Cu, 0x08A0C418u, 0x08A0C090u});
    }
}
void func_08A0C580(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CF5FFCu, 0x08CA9378u, 0x34u, 0x08A0C4C8u, 0x08A0C874u, 0x08A0C4ECu});
    }
}
void func_08A0C990(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CF6018u, 0x08CA93F4u, 0x34u, 0x08A0C924u, 0x08A0CF74u, 0x08A0C948u});
    }
}
void func_08A0E9E0(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CF6100u, 0x08CA9588u, 0x20u, 0x08A0E858u, 0x08A0F030u, 0x08A0E87Cu});
    }
}
void func_08A117B0(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CF61D8u, 0x08CA986Cu, 0x24u, 0x08A11718u, 0x08A11DFCu, 0x08A1173Cu});
    }
}
void func_08A11FA4(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CF61F8u, 0x08CA98FCu, 0x24u, 0x08A11E44u, 0x08A124F0u, 0x08A11E68u});
    }
}
void func_08A1425C(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CF621Cu, 0x08CA99F0u, 0x1B0u, 0x08A141B8u, 0x08A14B08u, 0x08A141DCu});
    }
}
void func_08A1B3D4(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CF6414u, 0x08CAA0A8u, 0x1Cu, 0x08A1B2E8u, 0x08A1BE64u, 0x08A1B30Cu});
    }
}
void func_08A1C184(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CF6430u, 0x08CAA1E8u, 0x1Cu, 0x08A1C0C4u, 0x08A1C6F8u, 0x08A1C0E8u});
    }
}
void func_08A1CD60(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CF644Cu, 0x08CAA2ECu, 0x1Cu, 0x08A1CAE4u, 0x08A1D904u, 0x08A1CB08u});
    }
}
void func_08A20AE4(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CF6470u, 0x08CAA7B8u, 0x20u, 0x08A20828u, 0x08A211B0u, 0x08A2084Cu});
    }
}
void func_08A21634(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CF648Cu, 0x08CAA8BCu, 0x20u, 0x08A214DCu, 0x08A21C3Cu, 0x08A21500u});
    }
}
void func_08A239C0(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CF64D4u, 0x08CAAC94u, 0x1Cu, 0x08A23984u, 0x08A242ECu, 0x08A239A8u});
    }
}
void func_08A2A1BC(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CF656Cu, 0x08CABBBCu, 0x18u, 0x08A2A11Cu, 0x08A2A5ECu, 0x08A2A140u});
    }
}
void func_08A2D15C(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CF6610u, 0x08CAC268u, 0x1Cu, 0x08A2D11Cu, 0x08A2D758u, 0x08A2D140u});
    }
}
void func_08A2E02C(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CF662Cu, 0x08CAC348u, 0x14u, 0x08A2DDB4u, 0x08A2EDD8u, 0x08A2DDD8u});
    }
}
void func_08A31634(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CF6654u, 0x08CAC9CCu, 0x1Cu, 0x08A31604u, 0x08A31CB0u, 0x08A31628u});
    }
}
void func_08A31D68(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CF6670u, 0x08CACACCu, 0x14u, 0x08A31CD0u, 0x08A320B8u, 0x08A31CF4u});
    }
}
void func_08A32404(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CF668Cu, 0x08CACB74u, 0x430u, 0x08A32278u, 0x08A32D08u, 0x08A3229Cu});
    }
}
void func_08A33274(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CF66A8u, 0x08CACCA4u, 0x20u, 0x08A330A8u, 0x08A33FA0u, 0x08A330CCu});
    }
}
void func_08A34148(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CF66C4u, 0x08CACE28u, 0x24u, 0x08A34094u, 0x08A34D28u, 0x08A340B8u});
    }
}
void func_08A34EAC(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CF66E0u, 0x08CACEC0u, 0x28u, 0x08A34D48u, 0x08A35EE0u, 0x08A34D6Cu});
    }
}
void func_08A36DE8(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CF66FCu, 0x08CAD098u, 0x1Cu, 0x08A36D40u, 0x08A37398u, 0x08A36D64u});
    }
}
void func_08A37654(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CF6718u, 0x08CAD160u, 0x1Cu, 0x08A375FCu, 0x08A37AD8u, 0x08A37620u});
    }
}
void func_08A37E34(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CF6734u, 0x08CAD234u, 0x9DCu, 0x08A37D20u, 0x08A38A20u, 0x08A37D44u});
    }
}
void func_08A38CCC(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CF6754u, 0x08CAD340u, 0xD8u, 0x08A38A40u, 0x08A398A4u, 0x08A38A64u});
    }
}
void func_08A3995C(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CF6770u, 0x08CAD44Cu, 0x14Cu, 0x08A398C4u, 0x08A3A0E4u, 0x08A398E8u});
    }
}
void func_08A3A83C(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CF678Cu, 0x08CAD510u, 0x38u, 0x08A3A2E0u, 0x08A3B8B8u, 0x08A3A304u});
    }
}
void func_08A3CBE4(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CF67A8u, 0x08CAD6FCu, 0x40u, 0x08A3CB44u, 0x08A3D388u, 0x08A3CB68u});
    }
}
void func_08A3D788(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CF67C8u, 0x08CAD8A0u, 0x1Cu, 0x08A3D6E0u, 0x08A3DE10u, 0x08A3D704u});
    }
}
void func_08A43D34(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CF6880u, 0x08CADD30u, 0x14u, 0x08A43CA4u, 0x08A443D4u, 0x08A43CC8u});
    }
}
void func_08A446B4(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CF689Cu, 0x08CADDFCu, 0x20u, 0x08A443ECu, 0x08A45324u, 0x08A44410u});
    }
}
void func_08A51CCC(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CF6D64u, 0x08CAF3C0u, 0x38u, 0x08A51C9Cu, 0x08A520B0u, 0x08A51CC0u});
    }
}
void func_08A5219C(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CF6D80u, 0x08CAF438u, 0x38u, 0x08A5216Cu, 0x08A52574u, 0x08A52190u});
    }
}
void func_08A52868(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CF6D9Cu, 0x08CAF4B0u, 0x38u, 0x08A52630u, 0x08A52D30u, 0x08A52654u});
    }
}
void func_08A530D8(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CF6DB8u, 0x08CAF528u, 0x5Cu, 0x08A53088u, 0x08A53EA4u, 0x08A530ACu});
    }
}
void func_08A55184(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CF6DD4u, 0x08CAF614u, 0x3Cu, 0x08A55154u, 0x08A5586Cu, 0x08A55178u});
    }
}
void func_08A558BC(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CF6DF0u, 0x08CAF6D8u, 0x38u, 0x08A5588Cu, 0x08A55C98u, 0x08A558B0u});
    }
}
void func_08A561E0(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CF6E10u, 0x08CAF780u, 0x20u, 0x08A561A8u, 0x08A582C4u, 0x08A561CCu});
    }
}
void func_08A58974(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CF6E2Cu, 0x08CAF86Cu, 0x3Cu, 0x08A588E0u, 0x08A58DE0u, 0x08A58904u});
    }
}
void func_08A591A4(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CF6E4Cu, 0x08CAF918u, 0x38u, 0x08A59174u, 0x08A59588u, 0x08A59198u});
    }
}
void func_08A59674(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CF6E68u, 0x08CAF990u, 0x38u, 0x08A59644u, 0x08A59A4Cu, 0x08A59668u});
    }
}
void func_08A59B38(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CF6E84u, 0x08CAFA08u, 0x38u, 0x08A59B08u, 0x08A59F14u, 0x08A59B2Cu});
    }
}
void func_08A5A000(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CF6EA0u, 0x08CAFA80u, 0x38u, 0x08A59FD0u, 0x08A5A3DCu, 0x08A59FF4u});
    }
}
void func_08A5A4E8(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CF6EBCu, 0x08CAFAF0u, 0x44u, 0x08A5A498u, 0x08A5AB58u, 0x08A5A4BCu});
    }
}
void func_08A5D060(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CFF168u, 0x08CB0008u, 0x18u, 0x08A5CF88u, 0x08A5D184u, 0x08A5CFACu});
    }
}
void func_08A5DB74(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CFF188u, 0x08CB0088u, 0x20u, 0x08A5D720u, 0x08A5F244u, 0x08A5D744u});
    }
}
void func_08A5F730(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CFF1A4u, 0x08CB0100u, 0x18u, 0x08A5F388u, 0x08A60A84u, 0x08A5F3ACu});
    }
}
void func_08A60BFC(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CFF1C0u, 0x08CB017Cu, 0x20u, 0x08A60BBCu, 0x08A61438u, 0x08A60BE0u});
    }
}
void func_08A68DA4(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CFF2F0u, 0x08CB03C0u, 0x1Cu, 0x08A68CE8u, 0x08A69330u, 0x08A68D0Cu});
    }
}
void func_08A695A0(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CFF30Cu, 0x08CB0454u, 0x18u, 0x08A69560u, 0x08A6AB5Cu, 0x08A69584u});
    }
}
void func_08A6ACFC(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CFF328u, 0x08CB050Cu, 0x24u, 0x08A6ACB4u, 0x08A6B154u, 0x08A6ACD8u});
    }
}
void func_08A701FC(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CFF368u, 0x08CB08ECu, 0x1Cu, 0x08A701CCu, 0x08A70934u, 0x08A701F0u});
    }
}
void func_08A70C88(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CFF384u, 0x08CB0994u, 0x24u, 0x08A70C58u, 0x08A719A0u, 0x08A70C7Cu});
    }
}
void func_08A71C9C(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CFF3A0u, 0x08CB0A68u, 0x1Cu, 0x08A719C0u, 0x08A724A8u, 0x08A719E4u});
    }
}
void func_08A72FF0(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CFF3C4u, 0x08CB0BB0u, 0x18u, 0x08A72CC8u, 0x08A742ECu, 0x08A72CECu});
    }
}
void func_08A76F94(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CFF3F8u, 0x08CB0E40u, 0x14u, 0x08A76B50u, 0x08A7AD80u, 0x08A76B74u});
    }
}
void func_08A7ADEC(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CFF414u, 0x08CB122Cu, 0x20u, 0x08A7ADA0u, 0x08A7B420u, 0x08A7ADC4u});
    }
}
void func_08A8040C(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CFF47Cu, 0x08CB14D0u, 0x1Cu, 0x08A803DCu, 0x08A80EC4u, 0x08A80400u});
    }
}
void func_08A80F28(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CFF498u, 0x08CB158Cu, 0x34u, 0x08A80EE4u, 0x08A82588u, 0x08A80F08u});
    }
}
void func_08A82DEC(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CFF4B4u, 0x08CB1694u, 0x20u, 0x08A82A70u, 0x08A84394u, 0x08A82A94u});
    }
}
void func_08A84510(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CFF4D0u, 0x08CB1710u, 0x20u, 0x08A844D8u, 0x08A84C80u, 0x08A844FCu});
    }
}
void func_08A84D94(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CFF4ECu, 0x08CB1794u, 0x18u, 0x08A84CA0u, 0x08A84ED4u, 0x08A84CC4u});
    }
}
void func_08A857C0(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CFF508u, 0x08CB1824u, 0x18u, 0x08A8545Cu, 0x08A86AB0u, 0x08A85480u});
    }
}
void func_08A86DC4(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CFF528u, 0x08CB18A4u, 0x18u, 0x08A86D94u, 0x08A87678u, 0x08A86DB8u});
    }
}
void func_08A87AF4(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CFF544u, 0x08CB1964u, 0x18u, 0x08A87698u, 0x08A88B74u, 0x08A876BCu});
    }
}
void func_08A88DF0(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CFF560u, 0x08CB19E4u, 0x148u, 0x08A88C10u, 0x08A89744u, 0x08A88C34u});
    }
}
void func_08A8990C(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CFF57Cu, 0x08CB1AA4u, 0x18u, 0x08A898DCu, 0x08A89C90u, 0x08A89900u});
    }
}
void func_08A8A1B8(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CFF598u, 0x08CB1B78u, 0x20u, 0x08A8A180u, 0x08A8A7E8u, 0x08A8A1A4u});
    }
}
void func_08A8AC90(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CFF5B4u, 0x08CB1BF0u, 0x20u, 0x08A8A808u, 0x08A8BEF4u, 0x08A8A82Cu});
    }
}
void func_08A8C010(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CFF5D0u, 0x08CB1C68u, 0x7Cu, 0x08A8BF98u, 0x08A8E634u, 0x08A8BFBCu});
    }
}
void func_08A903A0(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CFF5ECu, 0x08CB1DD4u, 0x34u, 0x08A90370u, 0x08A907C0u, 0x08A90394u});
    }
}
void func_08A921E0(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CFF614u, 0x08CB1F48u, 0xA4u, 0x08A921B0u, 0x08A92F54u, 0x08A921D4u});
    }
}
void func_08A936A8(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CFF634u, 0x08CB2094u, 0x28u, 0x08A93660u, 0x08A94448u, 0x08A93684u});
    }
}
void func_08A94AC8(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CFF650u, 0x08CB2124u, 0x24u, 0x08A94468u, 0x08A95A1Cu, 0x08A9448Cu});
    }
}
void func_08A95D64(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CFF66Cu, 0x08CB21F0u, 0x18u, 0x08A95A3Cu, 0x08A97060u, 0x08A95A60u});
    }
}
void func_08A97684(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CFF690u, 0x08CB22A0u, 0x18u, 0x08A9734Cu, 0x08A98188u, 0x08A97370u});
    }
}
void func_08A98374(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CFF6B0u, 0x08CB2330u, 0x24u, 0x08A98344u, 0x08A9B73Cu, 0x08A98368u});
    }
}
void func_08A9B7AC(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CFF6CCu, 0x08CB24E8u, 0x18u, 0x08A9B774u, 0x08A9B8D0u, 0x08A9B798u});
    }
}
void func_08AABB18(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CFF820u, 0x08CB31C0u, 0x38u, 0x08AABAE8u, 0x08AABEF4u, 0x08AABB0Cu});
    }
}
void func_08AABFE0(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CFF83Cu, 0x08CB3240u, 0x38u, 0x08AABFB0u, 0x08AAC3BCu, 0x08AABFD4u});
    }
}
void func_08AAC4A8(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CFF858u, 0x08CB32B8u, 0x38u, 0x08AAC478u, 0x08AAC888u, 0x08AAC49Cu});
    }
}
void func_08AAF50C(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CFF884u, 0x08CB39F0u, 0x1Cu, 0x08AAF4C4u, 0x08AAFB68u, 0x08AAF4E8u});
    }
}
void func_08AAFED0(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CFF8A0u, 0x08CB3A80u, 0x18u, 0x08AAFB88u, 0x08AB11CCu, 0x08AAFBACu});
    }
}
void func_08AB1654(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CFF8BCu, 0x08CB3AF8u, 0x18u, 0x08AB130Cu, 0x08AB2978u, 0x08AB1330u});
    }
}
void func_08AB2C0C(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CFF8D8u, 0x08CB3B68u, 0x28u, 0x08AB2AB8u, 0x08AB315Cu, 0x08AB2ADCu});
    }
}
void func_08AB3D94(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CFF8F8u, 0x08CB3D14u, 0x28u, 0x08AB3D5Cu, 0x08AB43A8u, 0x08AB3D80u});
    }
}
void func_08AB4B78(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CFF914u, 0x08CB3E14u, 0x14u, 0x08AB4A58u, 0x08AB4FE0u, 0x08AB4A7Cu});
    }
}
void func_08AB5558(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CFF934u, 0x08CB3E90u, 0x20u, 0x08AB5468u, 0x08AB5E44u, 0x08AB548Cu});
    }
}
void func_08AB5FE8(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    if (phase != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority == 0xFFFFu) {
        gt::tail_call(ctx, 0x08A92114u, {0x08CFF950u, 0x08CB4000u, 0x28u, 0x08AB5E64u, 0x08AB6958u, 0x08AB5E88u});
    }
}

// Builds a temporary from the 64-bit value of *a1, makes the a0 result from it and releases it.
void func_088085B8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    const GuestResult value = call_guest(rt, ctx, 0x08931014u, {word(rt, source), source}, {});
    call(rt, ctx, 0x08A5DEE8u, {frame.at(0x0u), value.a1, value.v0, value.v1});
    call(rt, ctx, 0x08A76ABCu, {self, frame.at(0x0u)});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0x0u)});
    ctx.gpr[2] = self;
}
// func_088085B8 with other constants:
void func_08808640(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    const GuestResult value = call_guest(rt, ctx, 0x08930170u, {word(rt, source), source}, {});
    call(rt, ctx, 0x08A5DEE8u, {frame.at(0x0u), value.a1, value.v0, value.v1});
    call(rt, ctx, 0x08A76ABCu, {self, frame.at(0x0u)});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0x0u)});
    ctx.gpr[2] = self;
}

// Copies the three floats that virtual +0x14 of the member at +4 answers to a1.
void func_08886F74(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 out = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    const u32 member = word(rt, self + 0x4u);
    const u32 method = word(rt, word(rt, member) + 0x14u);
    call_indirect(rt, ctx, method, {frame.at(0x0u), member, member});
    const u32 y = word(rt, frame.at(0x4u));
    const u32 z = word(rt, frame.at(0x8u));
    const u32 x = word(rt, frame.at(0x0u));
    put(rt, out + 0x4u, y);
    put(rt, out + 0x0u, x);
    put(rt, out + 0x8u, z);
}

// Gives the negated view axis in a1 and the position (with a zero middle) in a2.
void func_0889FCE8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 axis = ctx.gpr[5];
    const u32 position = ctx.gpr[6];
    put(rt, axis + 0x0u, word(rt, word(rt, self + 0x8u) + 0x98u) ^ 0x80000000u);
    put(rt, axis + 0x4u, word(rt, word(rt, self + 0x8u) + 0x9Cu) ^ 0x80000000u);
    put(rt, axis + 0x8u, word(rt, word(rt, self + 0x8u) + 0x90u) ^ 0x80000000u);
    const u32 x = word(rt, word(rt, self + 0x8u) + 0x98u);
    put(rt, position + 0x4u, 0u);
    put(rt, position + 0x0u, x);
    const u32 object = word(rt, self + 0x8u);
    const u32 z = word(rt, object + 0x94u);
    put(rt, position + 0x8u, z);
    ctx.gpr[2] = object;
    ctx.fpr[0] = std::bit_cast<float>(z);
}

// Copies the 0x48 bytes at +0x54 of the member at +8 to a1.
void func_088A866C(Runtime &rt, AllegrexContext &ctx) {
    const u32 member = word(rt, ctx.gpr[4] + 0x8u);
    u32 to = ctx.gpr[5];
    const u32 end = member + 0x94u;
    u32 from = member + 0x54u;
    do {
        const u32 a = word(rt, from + 0x0u);
        const u32 b = word(rt, from + 0x4u);
        const u32 c = word(rt, from + 0x8u);
        const u32 d = word(rt, from + 0xCu);
        put(rt, to + 0x0u, a);
        put(rt, to + 0x4u, b);
        put(rt, to + 0x8u, c);
        put(rt, to + 0xCu, d);
        from += 0x10u;
        to += 0x10u;
    } while (from != end);
    const u32 high = word(rt, from + 0x4u);
    const u32 low = word(rt, from + 0x0u);
    put(rt, to + 0x4u, high);
    put(rt, to + 0x0u, low);
    ctx.gpr[2] = high;
    ctx.gpr[3] = low;
}

// Copies record a2 % 4 (24 bytes each, from +0x30, three words and a byte) to a1.
void func_088A90B4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 out = ctx.gpr[5];
    const u32 index = static_cast<u32>(static_cast<s32>(ctx.gpr[6]) % 4);
    const u32 record = self + (index << 5) - (index << 3) + 0x30u;
    const u32 body = record + 0xCu;
    const u32 a = word(rt, record + 0xCu);
    const u32 c = word(rt, body + 0x8u);
    const u32 b = word(rt, body + 0x4u);
    put(rt, out + 0x0u, a);
    put(rt, out + 0x4u, b);
    put(rt, out + 0x8u, c);
    const std::uint8_t flag = rt.memory().load8(body + 0xCu);
    rt.memory().store8(out + 0xCu, flag);
    ctx.gpr[2] = flag;
    ctx.gpr[3] = body;
}

// Copy assignment: the base, then the words at +0x134 and +0x128 and the byte at +0x124.
void func_089932B4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08A0D0CCu, {self, source});
    if (source == 0u) return;
    const u32 first = word(rt, source + 0x134u);
    const std::uint8_t flag = rt.memory().load8(source + 0x124u);
    const u32 second = word(rt, source + 0x128u);
    put(rt, self + 0x134u, first);
    rt.memory().store8(self + 0x124u, flag);
    put(rt, self + 0x128u, second);
    ctx.gpr[2] = first;
    ctx.gpr[3] = flag;
}

// Whether the object and the one *a1 points at differ in +0x14 (a null one is reported).
void func_08A86E20(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    const u32 other = word(rt, ctx.gpr[5]);
    if (other == 0u) {
        call(rt, ctx, 0x08A5BB7Cu, {0x08CB18B4u});
    }
    const u32 mine = word(rt, self + 0x14u);
    const u32 theirs = word(rt, other + 0x14u);
    ctx.gpr[2] = (mine ^ theirs) != 0u ? 1u : 0u;
    ctx.gpr[3] = theirs;
}

} // namespace shape_batch_10
} // namespace gt::game

#define SHAPE10(address, name, kind) GT_DECOMP(address, gt::game::shape_batch_10::name, gt::ReturnKind::kind)

SHAPE10(0x08B504B4u, func_08B504B4, Float);
SHAPE10(0x08B52B08u, func_08B52B08, Word);
SHAPE10(0x08B56468u, func_08B56468, DoubleWord);
SHAPE10(0x08B9B37Cu, func_08B9B37C, Void);
SHAPE10(0x08BBA578u, func_08BBA578, Word);
SHAPE10(0x08BBA570u, func_08BBA570, Word);
SHAPE10(0x08BBD154u, func_08BBD154, Word);
SHAPE10(0x08BBD210u, func_08BBD210, Word);
SHAPE10(0x08BDD39Cu, func_08BDD39C, Void);
SHAPE10(0x08BF95B0u, func_08BF95B0, Word);
SHAPE10(0x0897D580u, func_0897D580, Word);
SHAPE10(0x08982BA4u, func_08982BA4, Word);
SHAPE10(0x0899D8C4u, func_0899D8C4, Void);
SHAPE10(0x089B489Cu, func_089B489C, Word);
SHAPE10(0x089D67C0u, func_089D67C0, Float);
SHAPE10(0x089D69D0u, func_089D69D0, Float);
SHAPE10(0x089D6AA4u, func_089D6AA4, Float);
SHAPE10(0x089D6E58u, func_089D6E58, Float);
SHAPE10(0x089D6F2Cu, func_089D6F2C, Float);
SHAPE10(0x089D701Cu, func_089D701C, Float);
SHAPE10(0x089D7110u, func_089D7110, Float);
SHAPE10(0x089D7250u, func_089D7250, Float);
SHAPE10(0x089D786Cu, func_089D786C, Float);
SHAPE10(0x089D7B9Cu, func_089D7B9C, Float);
SHAPE10(0x08A5B8ECu, func_08A5B8EC, Word);
SHAPE10(0x08A889A0u, func_08A889A0, Void);
SHAPE10(0x08AC1610u, func_08AC1610, Word);
SHAPE10(0x08AD4344u, func_08AD4344, Word);
SHAPE10(0x08AF4010u, func_08AF4010, Float);
SHAPE10(0x08AF41CCu, func_08AF41CC, Float);
SHAPE10(0x08AF4210u, func_08AF4210, Float);
SHAPE10(0x08B20760u, func_08B20760, Void);
SHAPE10(0x08BABA0Cu, func_08BABA0C, Void);
SHAPE10(0x08BDFED4u, func_08BDFED4, Void);
SHAPE10(0x08C2188Cu, func_08C2188C, Void);
SHAPE10(0x0880A8DCu, func_0880A8DC, Void);
SHAPE10(0x0880DA14u, func_0880DA14, Void);
SHAPE10(0x08976B9Cu, func_08976B9C, Void);
SHAPE10(0x089770C0u, func_089770C0, Void);
SHAPE10(0x089921A8u, func_089921A8, Void);
SHAPE10(0x0899574Cu, func_0899574C, Void);
SHAPE10(0x0899B004u, func_0899B004, Void);
SHAPE10(0x089A2A1Cu, func_089A2A1C, Void);
SHAPE10(0x089B56B0u, func_089B56B0, Void);
SHAPE10(0x089ED38Cu, func_089ED38C, Void);
SHAPE10(0x089ED8B0u, func_089ED8B0, Void);
SHAPE10(0x089FC788u, func_089FC788, Void);
SHAPE10(0x089FE9C8u, func_089FE9C8, Void);
SHAPE10(0x08A03944u, func_08A03944, Void);
SHAPE10(0x08A0DD78u, func_08A0DD78, Void);
SHAPE10(0x088A01F0u, func_088A01F0, Void);
SHAPE10(0x088AF0B0u, func_088AF0B0, Word);
SHAPE10(0x089D68FCu, func_089D68FC, Float);
SHAPE10(0x089D71ACu, func_089D71AC, Float);
SHAPE10(0x089FE534u, func_089FE534, Void);
SHAPE10(0x08AEB6ECu, func_08AEB6EC, Word);
SHAPE10(0x08AFA790u, func_08AFA790, Word);
SHAPE10(0x08B10300u, func_08B10300, Word);
SHAPE10(0x08B47DD8u, func_08B47DD8, Word);
SHAPE10(0x08B48078u, func_08B48078, Word);
SHAPE10(0x08B4BAB0u, func_08B4BAB0, Void);
SHAPE10(0x08B6283Cu, func_08B6283C, Word);
SHAPE10(0x08BBB654u, func_08BBB654, Void);
SHAPE10(0x08BBB64Cu, func_08BBB64C, Void);
SHAPE10(0x08BBC710u, func_08BBC710, Void);
SHAPE10(0x08BDCCF0u, func_08BDCCF0, Void);
SHAPE10(0x088350F4u, func_088350F4, Void);
SHAPE10(0x0887BFCCu, func_0887BFCC, Void);
SHAPE10(0x08899DDCu, func_08899DDC, Void);
SHAPE10(0x088DC804u, func_088DC804, Word);
SHAPE10(0x08927304u, func_08927304, Void);
SHAPE10(0x089D5C90u, func_089D5C90, Void);
SHAPE10(0x08AA30A0u, func_08AA30A0, Void);
SHAPE10(0x08ABA200u, func_08ABA200, Void);
SHAPE10(0x08AD5E4Cu, func_08AD5E4C, Void);
SHAPE10(0x08B23F3Cu, func_08B23F3C, Void);
SHAPE10(0x08ACCD68u, func_08ACCD68, Word);
SHAPE10(0x08B89AF4u, func_08B89AF4, Void);
SHAPE10(0x08B89AECu, func_08B89AEC, Void);
SHAPE10(0x08B89D30u, func_08B89D30, Void);
SHAPE10(0x08BB8090u, func_08BB8090, Void);
SHAPE10(0x08BB810Cu, func_08BB810C, Void);
SHAPE10(0x08BBAF84u, func_08BBAF84, Word);
SHAPE10(0x08BBAF7Cu, func_08BBAF7C, Word);
SHAPE10(0x08805510u, func_08805510, Void);
SHAPE10(0x0890B504u, func_0890B504, Void);
SHAPE10(0x08ABD6BCu, func_08ABD6BC, Void);
SHAPE10(0x08B22DB8u, func_08B22DB8, Void);
SHAPE10(0x0880855Cu, func_0880855C, Void);
SHAPE10(0x08809B30u, func_08809B30, Void);
SHAPE10(0x0880A5B0u, func_0880A5B0, Void);
SHAPE10(0x0880AAB8u, func_0880AAB8, Void);
SHAPE10(0x0880D6E8u, func_0880D6E8, Void);
SHAPE10(0x0881B07Cu, func_0881B07C, Void);
SHAPE10(0x08824718u, func_08824718, Void);
SHAPE10(0x088351BCu, func_088351BC, Void);
SHAPE10(0x08837518u, func_08837518, Void);
SHAPE10(0x08838DCCu, func_08838DCC, Void);
SHAPE10(0x08841784u, func_08841784, Void);
SHAPE10(0x08843414u, func_08843414, Void);
SHAPE10(0x0884464Cu, func_0884464C, Void);
SHAPE10(0x088457A0u, func_088457A0, Void);
SHAPE10(0x08846E6Cu, func_08846E6C, Void);
SHAPE10(0x0884C6D4u, func_0884C6D4, Void);
SHAPE10(0x0884D3ECu, func_0884D3EC, Void);
SHAPE10(0x08854694u, func_08854694, Void);
SHAPE10(0x08858708u, func_08858708, Void);
SHAPE10(0x08965558u, func_08965558, Void);
SHAPE10(0x08973CD0u, func_08973CD0, Void);
SHAPE10(0x08976870u, func_08976870, Void);
SHAPE10(0x08976D94u, func_08976D94, Void);
SHAPE10(0x0897D814u, func_0897D814, Void);
SHAPE10(0x089916E8u, func_089916E8, Void);
SHAPE10(0x08991BD8u, func_08991BD8, Void);
SHAPE10(0x0899268Cu, func_0899268C, Void);
SHAPE10(0x0899B8F0u, func_0899B8F0, Void);
SHAPE10(0x0899C254u, func_0899C254, Void);
SHAPE10(0x089A2650u, func_089A2650, Void);
SHAPE10(0x089B4840u, func_089B4840, Void);
SHAPE10(0x089B50E4u, func_089B50E4, Void);
SHAPE10(0x089B9F24u, func_089B9F24, Void);
SHAPE10(0x089C3754u, func_089C3754, Void);
SHAPE10(0x089D4D10u, func_089D4D10, Void);
SHAPE10(0x089D50BCu, func_089D50BC, Void);
SHAPE10(0x089D551Cu, func_089D551C, Void);
SHAPE10(0x089D5C34u, func_089D5C34, Void);
SHAPE10(0x089ED060u, func_089ED060, Void);
SHAPE10(0x089ED584u, func_089ED584, Void);
SHAPE10(0x089F0C34u, func_089F0C34, Void);
SHAPE10(0x089F54ACu, func_089F54AC, Void);
SHAPE10(0x089F5B00u, func_089F5B00, Void);
SHAPE10(0x089FC45Cu, func_089FC45C, Void);
SHAPE10(0x089FD9E8u, func_089FD9E8, Void);
SHAPE10(0x089FDFF0u, func_089FDFF0, Void);
SHAPE10(0x089FEE40u, func_089FEE40, Void);
SHAPE10(0x08A03618u, func_08A03618, Void);
SHAPE10(0x08A03B08u, func_08A03B08, Void);
SHAPE10(0x08A0BADCu, func_08A0BADC, Void);
SHAPE10(0x08A0C124u, func_08A0C124, Void);
SHAPE10(0x08A0C580u, func_08A0C580, Void);
SHAPE10(0x08A0C990u, func_08A0C990, Void);
SHAPE10(0x08A0E9E0u, func_08A0E9E0, Void);
SHAPE10(0x08A117B0u, func_08A117B0, Void);
SHAPE10(0x08A11FA4u, func_08A11FA4, Void);
SHAPE10(0x08A1425Cu, func_08A1425C, Void);
SHAPE10(0x08A1B3D4u, func_08A1B3D4, Void);
SHAPE10(0x08A1C184u, func_08A1C184, Void);
SHAPE10(0x08A1CD60u, func_08A1CD60, Void);
SHAPE10(0x08A20AE4u, func_08A20AE4, Void);
SHAPE10(0x08A21634u, func_08A21634, Void);
SHAPE10(0x08A239C0u, func_08A239C0, Void);
SHAPE10(0x08A2A1BCu, func_08A2A1BC, Void);
SHAPE10(0x08A2D15Cu, func_08A2D15C, Void);
SHAPE10(0x08A2E02Cu, func_08A2E02C, Void);
SHAPE10(0x08A31634u, func_08A31634, Void);
SHAPE10(0x08A31D68u, func_08A31D68, Void);
SHAPE10(0x08A32404u, func_08A32404, Void);
SHAPE10(0x08A33274u, func_08A33274, Void);
SHAPE10(0x08A34148u, func_08A34148, Void);
SHAPE10(0x08A34EACu, func_08A34EAC, Void);
SHAPE10(0x08A36DE8u, func_08A36DE8, Void);
SHAPE10(0x08A37654u, func_08A37654, Void);
SHAPE10(0x08A37E34u, func_08A37E34, Void);
SHAPE10(0x08A38CCCu, func_08A38CCC, Void);
SHAPE10(0x08A3995Cu, func_08A3995C, Void);
SHAPE10(0x08A3A83Cu, func_08A3A83C, Void);
SHAPE10(0x08A3CBE4u, func_08A3CBE4, Void);
SHAPE10(0x08A3D788u, func_08A3D788, Void);
SHAPE10(0x08A43D34u, func_08A43D34, Void);
SHAPE10(0x08A446B4u, func_08A446B4, Void);
SHAPE10(0x08A51CCCu, func_08A51CCC, Void);
SHAPE10(0x08A5219Cu, func_08A5219C, Void);
SHAPE10(0x08A52868u, func_08A52868, Void);
SHAPE10(0x08A530D8u, func_08A530D8, Void);
SHAPE10(0x08A55184u, func_08A55184, Void);
SHAPE10(0x08A558BCu, func_08A558BC, Void);
SHAPE10(0x08A561E0u, func_08A561E0, Void);
SHAPE10(0x08A58974u, func_08A58974, Void);
SHAPE10(0x08A591A4u, func_08A591A4, Void);
SHAPE10(0x08A59674u, func_08A59674, Void);
SHAPE10(0x08A59B38u, func_08A59B38, Void);
SHAPE10(0x08A5A000u, func_08A5A000, Void);
SHAPE10(0x08A5A4E8u, func_08A5A4E8, Void);
SHAPE10(0x08A5D060u, func_08A5D060, Void);
SHAPE10(0x08A5DB74u, func_08A5DB74, Void);
SHAPE10(0x08A5F730u, func_08A5F730, Void);
SHAPE10(0x08A60BFCu, func_08A60BFC, Void);
SHAPE10(0x08A68DA4u, func_08A68DA4, Void);
SHAPE10(0x08A695A0u, func_08A695A0, Void);
SHAPE10(0x08A6ACFCu, func_08A6ACFC, Void);
SHAPE10(0x08A701FCu, func_08A701FC, Void);
SHAPE10(0x08A70C88u, func_08A70C88, Void);
SHAPE10(0x08A71C9Cu, func_08A71C9C, Void);
SHAPE10(0x08A72FF0u, func_08A72FF0, Void);
SHAPE10(0x08A76F94u, func_08A76F94, Void);
SHAPE10(0x08A7ADECu, func_08A7ADEC, Void);
SHAPE10(0x08A8040Cu, func_08A8040C, Void);
SHAPE10(0x08A80F28u, func_08A80F28, Void);
SHAPE10(0x08A82DECu, func_08A82DEC, Void);
SHAPE10(0x08A84510u, func_08A84510, Void);
SHAPE10(0x08A84D94u, func_08A84D94, Void);
SHAPE10(0x08A857C0u, func_08A857C0, Void);
SHAPE10(0x08A86DC4u, func_08A86DC4, Void);
SHAPE10(0x08A87AF4u, func_08A87AF4, Void);
SHAPE10(0x08A88DF0u, func_08A88DF0, Void);
SHAPE10(0x08A8990Cu, func_08A8990C, Void);
SHAPE10(0x08A8A1B8u, func_08A8A1B8, Void);
SHAPE10(0x08A8AC90u, func_08A8AC90, Void);
SHAPE10(0x08A8C010u, func_08A8C010, Void);
SHAPE10(0x08A903A0u, func_08A903A0, Void);
SHAPE10(0x08A921E0u, func_08A921E0, Void);
SHAPE10(0x08A936A8u, func_08A936A8, Void);
SHAPE10(0x08A94AC8u, func_08A94AC8, Void);
SHAPE10(0x08A95D64u, func_08A95D64, Void);
SHAPE10(0x08A97684u, func_08A97684, Void);
SHAPE10(0x08A98374u, func_08A98374, Void);
SHAPE10(0x08A9B7ACu, func_08A9B7AC, Void);
SHAPE10(0x08AABB18u, func_08AABB18, Void);
SHAPE10(0x08AABFE0u, func_08AABFE0, Void);
SHAPE10(0x08AAC4A8u, func_08AAC4A8, Void);
SHAPE10(0x08AAF50Cu, func_08AAF50C, Void);
SHAPE10(0x08AAFED0u, func_08AAFED0, Void);
SHAPE10(0x08AB1654u, func_08AB1654, Void);
SHAPE10(0x08AB2C0Cu, func_08AB2C0C, Void);
SHAPE10(0x08AB3D94u, func_08AB3D94, Void);
SHAPE10(0x08AB4B78u, func_08AB4B78, Void);
SHAPE10(0x08AB5558u, func_08AB5558, Void);
SHAPE10(0x08AB5FE8u, func_08AB5FE8, Void);
SHAPE10(0x088085B8u, func_088085B8, Word);
SHAPE10(0x08808640u, func_08808640, Word);
SHAPE10(0x08886F74u, func_08886F74, Void);
SHAPE10(0x0889FCE8u, func_0889FCE8, Void);
SHAPE10(0x088A866Cu, func_088A866C, Void);
SHAPE10(0x088A90B4u, func_088A90B4, Void);
SHAPE10(0x089932B4u, func_089932B4, Void);
SHAPE10(0x08A86E20u, func_08A86E20, Word);
