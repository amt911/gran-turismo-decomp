// shape_batch_41: one function per code shape that had no decompiled sibling (tools.function_list added them on 2026-12-22). Written from the asm;
// the siblings that differ only in constants are written by tools.family_clone from these bodies.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace shape_batch_41 {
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

// Rewinds a stream window: start/current/end from the base at +0x78, and the loop bounds.
void func_08C76DF8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const s32 length = static_cast<s32>(ctx.gpr[5]);
    const u32 flags = word(rt, self + 0x2Cu);
    const bool looping = (flags & 0x10u) != 0u;
    ctx.gpr[2] = flags;
    u32 base = 0u;
    if ((flags & 0x8u) != 0u && length > 0) {
        base = word(rt, self + 0x78u);
        ctx.gpr[2] = base + static_cast<u32>(length);
        put(rt, self + 0xCu, base + static_cast<u32>(length));
        put(rt, self + 0x4u, base);
        put(rt, self + 0x8u, base);
    } else {
        base = word(rt, self + 0x78u);
        put(rt, self + 0x4u, base);
        put(rt, self + 0x8u, base);
        put(rt, self + 0xCu, base);
    }
    if (looping && length == 0) {
        const u32 size = word(rt, self + 0x7Cu);
        ctx.gpr[2] = size < 2u ? 1u : 0u;
        if (size >= 2u) {
            ctx.gpr[2] = 0u;
            put(rt, self + 0x18u, base + size - 1u);
            put(rt, self + 0x14u, base);
            put(rt, self + 0x10u, base);
            return;
        }
    }
    put(rt, self + 0x18u, 0u);
    put(rt, self + 0x14u, 0u);
    put(rt, self + 0x10u, 0u);
}

// Asks each child in turn until one answers zero; always returns 0.
void func_088884F8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const GuestFrame frame(ctx, 0x10u);
    const s32 count = static_cast<s32>(call(rt, ctx, 0x088884D4u, {self}));
    for (s32 index = 0; index < count; ++index) {
        const u32 child = word(rt, word(rt, self + 0xCu) + (static_cast<u32>(index) << 3));
        if (child == 0u) continue;
        const u32 method = word(rt, word(rt, child) + 0x20u);
        if (call_indirect(rt, ctx, method, {child}) == 0u) break;
    }
    ctx.gpr[2] = 0u;
}

// Unless the time is below 1e-6, forwards the float to the child object's method at +0x40.
void func_08927B04(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const float amount = ctx.fpr[12];
    u32 child = 0u;
    u32 method = 0u;
    {
        const GuestFrame frame(ctx, 0x20u);
        const u32 low = call(rt, ctx, 0x08B70F28u, {self});
        const u32 high = ctx.gpr[3];
        const s32 order = static_cast<s32>(call(rt, ctx, 0x08B71BD0u, {low, high, 0xA0B5ED8Du, 0x3EB0C6F7u}));
        if (order < 0) return;
        child = call(rt, ctx, 0x08927120u, {self});
        method = word(rt, word(rt, child) + 0x40u);
    }
    ctx.fpr[12] = amount;
    gt::tail_call(ctx, method, {child});
}

// The word at +4 of the record an indexed entry points to; the count for a negative index, else 0.
void func_08ADCB94(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const s32 index = static_cast<s32>(ctx.gpr[5]);
    const GuestFrame frame(ctx, 0x10u);
    const u32 object = call(rt, ctx, 0x08ADB278u, {self, 0x08C90F5Cu});
    u32 result = 0u;
    if (object != 0u) {
        const u32 entries = word(rt, object + 0x34u);
        if (entries != 0u) {
            const s32 count = static_cast<s32>(word(rt, object + 0x38u));
            if (index < count) {
                if (index < 0) {
                    result = static_cast<u32>(count);
                } else {
                    const u32 offset = word(rt, entries + (static_cast<u32>(index) << 2) + 0x8u);
                    if (offset != 0u) result = word(rt, word(rt, object + 0x14u) + offset + 0x4u);
                }
            }
        }
    }
    ctx.gpr[2] = result;
}

// Sets the halfword at +0x12 when the value is in -1..31, else reports it.
void func_08ADCCD4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 value = ctx.gpr[5];
    const GuestFrame frame(ctx, 0x10u);
    const u32 object = call(rt, ctx, 0x08ADB278u, {self, 0x08C90F74u});
    const bool valid = value + 1u < 0x21u;
    ctx.gpr[2] = valid ? 1u : 0u;
    if (object == 0u) return;
    if (valid) {
        rt.memory().store16(object + 0x12u, static_cast<std::uint16_t>(value));
        return;
    }
    ctx.gpr[2] = 0x08CE0000u;
    if ((word(rt, 0x08CDFB3Cu) & 1u) == 0u) return;
    call(rt, ctx, 0x08AD83B8u, {word(rt, 0x08CDFB40u), 0x08C90D44u, 0x5CEu, 0x08C90F80u, value});
}

// Looks a key up in a table of 20-byte entries and returns the entry's value, or 0.
void func_08AF11C8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 key = ctx.gpr[5];
    const u32 first = word(rt, self + 0x4u);
    const s32 count = static_cast<s32>(word(rt, first + 0x298u));
    u32 result = 0u;
    if (count > 0) {
        if (key == word(rt, first + 0x20u)) {
            result = word(rt, first + 0x18u);
        } else {
            for (s32 index = 1; index < count; ++index) {
                const u32 entry = word(rt, self + 0x4u) + static_cast<u32>(index) * 20u;
                if (word(rt, entry + 0x20u) == key) {
                    result = word(rt, entry + 0x18u);
                    break;
                }
            }
        }
    }
    ctx.gpr[2] = result;
}

// The sum of the sixteen elements of a 4x4 matrix, column by column.
void func_08B4DEB4(Runtime &rt, AllegrexContext &ctx) {
    const u32 matrix = ctx.gpr[4];
    float sum = float_at(rt, matrix);
    for (const u32 offset : {0x10u, 0x20u, 0x30u, 0x4u, 0x14u, 0x24u, 0x34u, 0x8u, 0x18u, 0x28u, 0x38u, 0xCu, 0x1Cu, 0x2Cu, 0x3Cu})
        sum = sum + float_at(rt, matrix + offset);
    ctx.fpr[0] = sum;
}

// The first 72-byte record whose name matches (the comparison returns 0), or 0.
void func_08AF8328(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 name = ctx.gpr[5];
    const GuestFrame frame(ctx, 0x10u);
    u32 found = 0u;
    if (name != 0u) {
        const u32 count = rt.memory().load16(self + 0x1Au);
        if (count != 0u) {
            const u32 begin = word(rt, self + 0x50u);
            const u32 end = begin + count * 72u;
            for (u32 record = begin; record != end; record += 0x48u) {
                if (call(rt, ctx, 0x08B35FD8u, {word(rt, record + 0x40u), name}) == 0u) {
                    found = record;
                    break;
                }
            }
        }
    }
    ctx.gpr[2] = found;
}

// Releases every entry of the list except the current one.
void func_08B2E758(Runtime &rt, AllegrexContext &ctx) {
    const GuestFrame frame(ctx, 0x20u);
    const u32 current = call(rt, ctx, 0x08B2E6DCu);
    const s32 count = static_cast<s32>(word(rt, 0x08D68D88u));
    ctx.gpr[2] = static_cast<u32>(count);
    if (count <= 0) return;
    u32 entry = 0x08D68DC0u;
    s32 index = 0;
    do {
        const u32 item = word(rt, entry);
        ++index;
        entry += 0xCu;
        if (current != item) call(rt, ctx, 0x08C7AA00u, {item});
    } while (index < static_cast<s32>(word(rt, 0x08D68D88u)));
    ctx.gpr[2] = 0u;
}

// Allocates a 0x4000-byte buffer, then creates and starts the object that uses it.
void func_08B40158(Runtime &rt, AllegrexContext &ctx) {
    const u32 argument = ctx.gpr[4];
    const GuestFrame frame(ctx, 0x20u);
    const u32 buffer = call(rt, ctx, 0x08B2B4D8u, {0x10u, 0x4000u});
    put(rt, 0x08D694FCu, buffer);
    put(rt, frame.at(0x0u), buffer);
    put(rt, frame.at(0x8u), 0x08B40860u);
    put(rt, frame.at(0xCu), argument);
    put(rt, frame.at(0x4u), 0x4000u);
    const u32 first = call(rt, ctx, 0x08B2E314u, {0x5u, 0x1u, 0x08D70000u});
    const u32 second = call(rt, ctx, 0x08B2E134u, {first});
    const u32 object = call(rt, ctx, 0x08B2E7DCu, {frame.at(0x8u), frame.at(0x0u), second});
    put(rt, 0x08D69500u, object);
    call(rt, ctx, 0x08B2E214u, {object});
}

// Clamps the depth offset, converts it to an integer and stores it at the graphics state's +0x2C0.
void func_08B554D4(Runtime &rt, AllegrexContext &ctx) {
    float amount = ctx.fpr[12];
    const float scale = float_at(rt, 0x08D6CE00u + 0x178u);
    if (amount < 0.0f) {
        amount = 0.0f;
    } else {
        const float limit = float_at(rt, 0x08CB61A4u);
        if (limit < amount) amount = limit;
    }
    float value = psp_mul(amount, scale);
    value = value + float_at(rt, 0x08D6CE00u + 0x188u);
    const float wrap = float_at(rt, 0x08CB61A8u);
    u32 result = 0u;
    if (wrap <= value) {
        value = value - wrap;
        result = ctx.fpu_float_to_word(value, 1u) | 0x80000000u;
        ctx.gpr[2] = 0x80000000u;
    } else {
        result = ctx.fpu_float_to_word(value, 1u);
        ctx.gpr[2] = 0x08CB0000u;
    }
    ctx.gpr[3] = result;
    put(rt, 0x08D6CE00u + 0x2C0u, result);
}

// The signed byte for an index whose bit is set in the bitmap, or -1.
void func_088B2898(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 index = ctx.gpr[5];
    const s32 signed_index = static_cast<s32>(index);
    const u32 inverse_words = (~index) >> 5;
    u32 shift = (inverse_words << 5) + 0x20u;
    u32 address = word(rt, self + 0x2F0u);
    if (signed_index < 0) {
        address = address - (inverse_words << 2) - 4u;
    } else {
        address += (index >> 5) << 2;
        shift = index & 0x1Fu;
    }
    s32 result = -1;
    if ((word(rt, address) & (1u << (shift & 0x1Fu))) != 0u && signed_index >= 0 &&
        signed_index < static_cast<s32>(word(rt, self + 0x314u))) {
        const auto byte = static_cast<std::int8_t>(rt.memory().load8(word(rt, self + 0x310u) + index));
        if (byte >= 0) result = byte;
    }
    ctx.gpr[2] = static_cast<u32>(result);
}

// Stores a child's answer at +0x10 and returns it plus the child's own count.
void func_08A590D4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 argument = ctx.gpr[5];
    const GuestFrame frame(ctx, 0x10u);
    u32 child = word(rt, self + 0xCu);
    if (child == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CAF908u, argument});
    const u32 first = call(rt, ctx, 0x08A527E8u, {child, argument});
    child = word(rt, self + 0xCu);
    put(rt, self + 0x10u, first);
    if (child == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CAF908u});
    const u32 method = word(rt, word(rt, child) + 0x120u);
    const u32 second = call_indirect(rt, ctx, method, {child});
    ctx.gpr[2] = first + second;
}

// Builds the five projection terms from a scale and the sine and cosine of an angle.
void func_08AD746C(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    float scale = ctx.fpr[12];
    const GuestFrame frame(ctx, 0x30u);
    ctx.fpr[12] = ctx.fpr[13];
    call(rt, ctx, 0x08B498ACu, {frame.at(0x0u), frame.at(0x4u)});
    const float first = float_at(rt, frame.at(0x0u));
    const float second = float_at(rt, frame.at(0x4u));
    const float denominator = (first + second) + 1.0f;
    const float difference = (first - second) + 1.0f;
    const float inverse = 1.0f / denominator;
    scale = psp_mul(scale, inverse);
    const float side = psp_mul(first, scale);
    put_float(rt, out + 0x10u, psp_mul(inverse, 0.0f));
    put_float(rt, out + 0x4u, side);
    put_float(rt, out + 0x8u, psp_mul(scale, 0.0f));
    put_float(rt, out + 0xCu, psp_mul(difference, inverse));
    put_float(rt, out + 0x0u, side);
}

// Runs one of two copy routines on the destination and returns it.
void func_08AD88D4(Runtime &rt, AllegrexContext &ctx) {
    const u32 a0 = ctx.gpr[4];
    const u32 name = ctx.gpr[5];
    const u32 destination = ctx.gpr[6];
    const u32 source = ctx.gpr[7];
    const GuestFrame frame(ctx, 0x10u);
    if (call(rt, ctx, 0x08AD8800u, {a0, name, destination, source}) == 0u) {
        call(rt, ctx, 0x08B7BB6Cu, {destination, source});
    } else if ((word(rt, 0x08CDFB3Cu) & 4u) != 0u) {
        call(rt, ctx, 0x08AD8464u, {0x08C908ACu, name, destination});
    }
    ctx.gpr[2] = destination;
}

// The byte at +0xD4 + index of the object, for an index below 16.
void func_08AE1B00(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 index = ctx.gpr[5];
    const GuestFrame frame(ctx, 0x10u);
    const u32 object = call(rt, ctx, 0x08ADDCD4u, {self, 0x08C91358u});
    u32 result = 0u;
    if (object != 0u) {
        if (index < 0x10u) {
            result = rt.memory().load8(index + object + 0xD4u);
        } else if ((word(rt, 0x08CDFB3Cu) & 1u) != 0u) {
            call(rt, ctx, 0x08AD83B8u, {word(rt, 0x08CDFB40u), 0x08C90FE4u, 0xA5Eu, 0x08C9133Cu, index});
        }
    }
    ctx.gpr[2] = result;
}

// Adds the source vector times the factor to the destination vector, element by element.
void func_08B4E2D4(Runtime &rt, AllegrexContext &ctx) {
    const u32 base = ctx.gpr[4];
    const u32 destination = (ctx.gpr[5] << 4) + base;
    const u32 source = (ctx.gpr[6] << 4) + base;
    const float factor = ctx.fpr[12];
    const float x = psp_mul(float_at(rt, source), factor);
    put_float(rt, destination, float_at(rt, destination) + x);
    const float y = psp_mul(factor, float_at(rt, source + 0x4u));
    put_float(rt, destination + 0x4u, float_at(rt, destination + 0x4u) + y);
    const float z = psp_mul(factor, float_at(rt, source + 0x8u));
    put_float(rt, destination + 0x8u, float_at(rt, destination + 0x8u) + z);
    const float w = float_at(rt, source + 0xCu);
    const float last = float_at(rt, destination + 0xCu);
    put_float(rt, destination + 0xCu, last + psp_mul(factor, w));
}

// Stores the float in a child picked by index (or the default one), then calls the method at +0x198.
void func_089DA100(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 index = ctx.gpr[5];
    const float amount = ctx.fpr[12];
    u32 method = 0u;
    {
        const GuestFrame frame(ctx, 0x20u);
        if (rt.memory().load8(self + 0x8Cu) != 0u) {
            const u32 table = word(rt, self);
            const u32 counter = word(rt, table + 0x1C8u);
            const u32 picker = word(rt, table + 0x1D4u);
            const u32 count = call_indirect(rt, ctx, counter, {self, index});
            ctx.gpr[2] = count - index;
            const u32 child = call(rt, ctx, picker, {self, count - index - 1u});
            put_float(rt, child + 0xCu, amount);
        } else {
            const u32 child = call_indirect(rt, ctx, word(rt, word(rt, self) + 0x1D4u), {self, index});
            put_float(rt, child + 0x10u, amount);
        }
        ctx.gpr[2] = word(rt, self);
        method = word(rt, ctx.gpr[2] + 0x198u);
    }
    gt::tail_call(ctx, method, {self});
}

// The signed halfword at +0x19C + 2 * index, for an index below 4; else -1.
void func_08ADBC64(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 index = ctx.gpr[5];
    const GuestFrame frame(ctx, 0x10u);
    const u32 object = call(rt, ctx, 0x08ADB278u, {self, 0x08C90E38u});
    u32 result = 0xFFFFFFFFu;
    if (object != 0u) {
        if (index < 0x4u) {
            result = static_cast<u32>(static_cast<std::int16_t>(rt.memory().load16((index << 1) + object + 0x19Cu)));
        } else if ((word(rt, 0x08CDFB3Cu) & 1u) != 0u) {
            call(rt, ctx, 0x08AD83B8u, {word(rt, 0x08CDFB40u), 0x08C90D44u, 0x264u, 0x08C90E20u, index});
        }
    }
    ctx.gpr[2] = result;
}
// func_08ADBC64 with other constants:
void func_08AE19C0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 index = ctx.gpr[5];
    const GuestFrame frame(ctx, 0x10u);
    const u32 object = call(rt, ctx, 0x08ADDCD4u, {self, 0x08C91320u});
    u32 result = 0xFFFFFFFFu;
    if (object != 0u) {
        if (index < 0x4u) {
            result = static_cast<u32>(static_cast<std::int16_t>(rt.memory().load16((index << 1) + object + 0xA8u)));
        } else if ((word(rt, 0x08CDFB3Cu) & 1u) != 0u) {
            call(rt, ctx, 0x08AD83B8u, {word(rt, 0x08CDFB40u), 0x08C90FE4u, 0xA3Au, 0x08C911BCu, index});
        }
    }
    ctx.gpr[2] = result;
}

// The word at +0xB0 + 4 * index, for an index below 8.
void func_08AE0A24(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 index = ctx.gpr[5];
    const GuestFrame frame(ctx, 0x10u);
    const u32 object = call(rt, ctx, 0x08ADDCD4u, {self, 0x08C911D8u});
    u32 result = 0u;
    if (object != 0u) {
        if (index < 0x8u) {
            result = word(rt, (index << 2) + object + 0xB0u);
        } else {
            if ((word(rt, 0x08CDFB3Cu) & 1u) != 0u)
                call(rt, ctx, 0x08AD83B8u, {word(rt, 0x08CDFB40u), 0x08C90FE4u, 0x87Eu, 0x08C911BCu, index});
            result = 0xFFFFFFFFu;
        }
    }
    ctx.gpr[2] = result;
}

// Rounds a float to a whole number (zero below 1 in magnitude, unchanged from 2^23 up).
void func_08B49C38(Runtime &rt, AllegrexContext &ctx) {
    float value = ctx.fpr[12];
    const s32 exponent = static_cast<s32>((std::bit_cast<u32>(value) >> 23) & 0xFFu) - 0x7F;
    if (exponent < 0) {
        value = 0.0f;
    } else if (exponent < 0x17) {
        const s32 whole = static_cast<s32>(ctx.fpu_float_to_word(value, 1u));
        const float rounded = static_cast<float>(whole);
        if (value < 0.0f) {
            value = rounded < value ? static_cast<float>(whole + 1) : rounded;
        } else {
            value = value < rounded ? static_cast<float>(whole - 1) : rounded;
        }
    }
    ctx.fpr[0] = value;
}

// Rotates a quaternion about one axis by the given angle.
void func_08B4BE38(Runtime &rt, AllegrexContext &ctx) {
    const u32 quaternion = ctx.gpr[4];
    const float half = psp_mul(ctx.fpr[12], 0.5f);
    const GuestFrame frame(ctx, 0x20u);
    ctx.fpr[12] = half;
    call(rt, ctx, 0x08B498ACu, {frame.at(0x0u), frame.at(0x4u)});
    const float s = float_at(rt, frame.at(0x0u));
    const float c = float_at(rt, frame.at(0x4u));
    const float x = float_at(rt, quaternion + 0x0u);
    const float y = float_at(rt, quaternion + 0x4u);
    const float z = float_at(rt, quaternion + 0x8u);
    const float w = float_at(rt, quaternion + 0xCu);
    const float new_z = psp_mul(s, y) + psp_mul(c, z);
    const float new_x = psp_mul(w, s) + psp_mul(x, c);
    const float new_w = psp_mul(w, c) - psp_mul(s, x);
    const float new_y = psp_mul(c, y) - psp_mul(s, z);
    put_float(rt, quaternion + 0x8u, new_z);
    put_float(rt, quaternion + 0xCu, new_w);
    put_float(rt, quaternion + 0x0u, new_x);
    put_float(rt, quaternion + 0x4u, new_y);
}

// Rotates a quaternion about one axis by the given angle.
void func_08B4BF50(Runtime &rt, AllegrexContext &ctx) {
    const u32 quaternion = ctx.gpr[4];
    const float half = psp_mul(ctx.fpr[12], 0.5f);
    const GuestFrame frame(ctx, 0x20u);
    ctx.fpr[12] = half;
    call(rt, ctx, 0x08B498ACu, {frame.at(0x0u), frame.at(0x4u)});
    const float s = float_at(rt, frame.at(0x0u));
    const float c = float_at(rt, frame.at(0x4u));
    const float x = float_at(rt, quaternion + 0x0u);
    const float y = float_at(rt, quaternion + 0x4u);
    const float z = float_at(rt, quaternion + 0x8u);
    const float w = float_at(rt, quaternion + 0xCu);
    const float new_z = psp_mul(c, z) - psp_mul(s, x);
    const float new_x = psp_mul(x, c) + psp_mul(z, s);
    const float new_w = psp_mul(c, w) - psp_mul(s, y);
    const float new_y = psp_mul(s, w) + psp_mul(c, y);
    put_float(rt, quaternion + 0x8u, new_z);
    put_float(rt, quaternion + 0xCu, new_w);
    put_float(rt, quaternion + 0x0u, new_x);
    put_float(rt, quaternion + 0x4u, new_y);
}

// Rotates a quaternion about one axis by the given angle.
void func_08B4C068(Runtime &rt, AllegrexContext &ctx) {
    const u32 quaternion = ctx.gpr[4];
    const float half = psp_mul(ctx.fpr[12], 0.5f);
    const GuestFrame frame(ctx, 0x20u);
    ctx.fpr[12] = half;
    call(rt, ctx, 0x08B498ACu, {frame.at(0x0u), frame.at(0x4u)});
    const float s = float_at(rt, frame.at(0x0u));
    const float c = float_at(rt, frame.at(0x4u));
    const float x = float_at(rt, quaternion + 0x0u);
    const float y = float_at(rt, quaternion + 0x4u);
    const float z = float_at(rt, quaternion + 0x8u);
    const float w = float_at(rt, quaternion + 0xCu);
    const float new_y = psp_mul(c, y) + psp_mul(x, s);
    const float new_w = psp_mul(c, w) - psp_mul(s, z);
    const float new_x = psp_mul(x, c) - psp_mul(y, s);
    const float new_z = psp_mul(s, w) + psp_mul(c, z);
    put_float(rt, quaternion + 0x4u, new_y);
    put_float(rt, quaternion + 0xCu, new_w);
    put_float(rt, quaternion + 0x0u, new_x);
    put_float(rt, quaternion + 0x8u, new_z);
}

// Writes an orthographic projection matrix for the box (f12, f13) x (f14, f15) x (f16, f17).
void func_08B50424(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    const float right = ctx.fpr[12], left = ctx.fpr[13];
    const float top = ctx.fpr[14], bottom = ctx.fpr[15];
    const float far_z = ctx.fpr[16], near_z = ctx.fpr[17];
    const float width = 1.0f / (right - left);
    const float height = 1.0f / (top - bottom);
    const float depth = 1.0f / (far_z - near_z);
    put_float(rt, out + 0x3Cu, 1.0f);
    put(rt, out + 0x10u, 0u);
    put(rt, out + 0x20u, 0u);
    put(rt, out + 0x4u, 0u);
    put(rt, out + 0x24u, 0u);
    put(rt, out + 0x8u, 0u);
    put(rt, out + 0x18u, 0u);
    put_float(rt, out + 0x30u, psp_mul(width, right + left));
    put_float(rt, out + 0x0u, psp_mul(width, -2.0f));
    put_float(rt, out + 0x14u, psp_mul(height, -2.0f));
    put_float(rt, out + 0x34u, psp_mul(height, top + bottom));
    put_float(rt, out + 0x28u, depth + depth);
    put_float(rt, out + 0x38u, psp_mul(depth, far_z + near_z));
    put(rt, out + 0xCu, 0u);
    put(rt, out + 0x1Cu, 0u);
    put(rt, out + 0x2Cu, 0u);
}

// Sets the stick position of one of eight channels, scaled from 0..127; returns an error code or 0.
void func_08B828AC(Runtime &rt, AllegrexContext &ctx) {
    const u32 channel = ctx.gpr[4];
    const u32 first = ctx.gpr[5];
    const u32 second = ctx.gpr[6];
    u32 result = 0u;
    if (channel >= 8u) {
        result = 0x80440005u;
    } else if (first >= 0x80u || second >= 0x80u) {
        result = 0x8044000Au;
    } else {
        const u32 entry = 0x08D73CD4u + (channel << 6);
        put(rt, entry + 0xCu, static_cast<u32>(static_cast<s32>(second << 12) / 127));
        put(rt, entry + 0x8u, static_cast<u32>(static_cast<s32>(first << 12) / 127));
    }
    ctx.gpr[2] = result;
}

// Updates the attached object and, when its flag 0x4000 is set, copies its position to +0x14.
void func_0880AB14(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    u32 position = 0u;
    u32 rotation = 0u;
    {
        const GuestFrame frame(ctx, 0x10u);
        ctx.gpr[2] = 0u;
        if (rt.memory().load8(self + 0x8u) == 0u) return;
        const u32 object = word(rt, self + 0x4u);
        if (object == 0u) return;
        call(rt, ctx, 0x088936D4u, {object});
        const u32 target = word(rt, self + 0x10u);
        ctx.gpr[2] = 0u;
        if (target == 0u) return;
        if ((word(rt, target + 0xE0u) & 0x4000u) == 0u) return;
        position = call(rt, ctx, 0x08893768u, {word(rt, self + 0x4u)});
        rotation = call(rt, ctx, 0x08893684u, {word(rt, self + 0x4u), 0u});
    }
    gt::tail_call(ctx, 0x088173ACu, {self + 0x14u, position, rotation});
}

// Forwards to the child's method at +0x28 once every resource is loaded; else 0.0.
void func_088B5244(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    if (word(rt, self + 0x4u) == 0u || word(rt, self + 0x8u) == 0u || word(rt, self + 0xCu) == 0u ||
        word(rt, self + 0x10u) == 0u || word(rt, self + 0x18u) == 0u || word(rt, self + 0x1Cu) == 0u ||
        word(rt, self + 0x20u) == 0u || word(rt, self + 0x28u) == 0u || word(rt, self + 0x2Cu) == 0u ||
        word(rt, self + 0x30u) == 0u) {
        ctx.gpr[2] = 0u;
        ctx.fpr[0] = 0.0f;
        return;
    }
    const u32 child = word(rt, self + 0x38u);
    const u32 method = word(rt, word(rt, child) + 0x28u);
    ctx.gpr[2] = method;
    gt::tail_call(ctx, method, {child, self + 0x4u});
}

// Builds the static default object once, then draws the item with it.
void func_08916978(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 item = ctx.gpr[5];
    u32 handle = 0u;
    {
        const GuestFrame frame(ctx, 0x20u);
        if (rt.memory().load8(0x08CF2100u) == 0u) {
            if (call(rt, ctx, 0x08B6441Cu, {0x08CF2100u, item}) != 0u) {
                put(rt, 0x08CF2118u, 0x08CC5870u);
                call(rt, ctx, 0x08B64494u, {0x08CF2100u});
                call(rt, ctx, 0x08B77B1Cu, {0x08916A24u});
            }
        }
        call(rt, ctx, 0x089161D0u, {self, word(rt, item + 0x1Cu)});
        handle = word(rt, item + 0x4u);
    }
    gt::tail_call(ctx, 0x08AF1DC8u, {handle, 0x08CF2118u, 0x10000u});
}

// Builds the five projection terms from a scale and the sine and cosine of an angle.
void func_08AD7504(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    float scale = ctx.fpr[12];
    const GuestFrame frame(ctx, 0x30u);
    ctx.fpr[12] = ctx.fpr[13];
    call(rt, ctx, 0x08B498ACu, {frame.at(0x0u), frame.at(0x4u)});
    const float second = float_at(rt, frame.at(0x4u));
    const float first = float_at(rt, frame.at(0x0u));
    const float side = second + 1.0f;
    const float denominator = (second + first) + 1.0f;
    const float difference = (first - second) + 1.0f;
    const float negated = -side;
    const float inverse = 1.0f / denominator;
    scale = psp_mul(scale, inverse);
    put_float(rt, out + 0x10u, psp_mul(inverse, 0.0f));
    put_float(rt, out + 0x0u, psp_mul(side, scale));
    put_float(rt, out + 0x4u, psp_mul(negated, scale));
    put_float(rt, out + 0x8u, psp_mul(scale, 0.0f));
    put_float(rt, out + 0xCu, psp_mul(difference, inverse));
}

// Posts a request for slot 1..16 of a device; -4 for a slot out of range.
void func_08ADF304(Runtime &rt, AllegrexContext &ctx) {
    const u32 device = ctx.gpr[4];
    const u32 slot = ctx.gpr[5];
    const u32 data = ctx.gpr[6];
    const u32 size = ctx.gpr[7];
    const GuestFrame frame(ctx, 0x10u);
    const u32 packed = (device << 16) | slot;
    if (slot - 1u < 0x10u) {
        call(rt, ctx, 0x08ADEBA0u, {0x3u, 0xFFFFFFFFu, packed, data, size, 0x08C91098u, data, slot});
        return;
    }
    if ((word(rt, 0x08CDFB3Cu) & 1u) != 0u)
        call(rt, ctx, 0x08AD83B8u, {word(rt, 0x08CDFB40u), 0x08C90FE4u, 0x460u, 0x08C910A8u, slot});
    ctx.gpr[2] = 0xFFFFFFFCu;
}

// Changes the mode halfword at +0x20 (below 32) and applies it when it differs.
void func_08AE0AB4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 value = ctx.gpr[5];
    const GuestFrame frame(ctx, 0x10u);
    const u32 object = call(rt, ctx, 0x08ADDCD4u, {self, 0x08C911E0u});
    const bool valid = value < 0x20u;
    ctx.gpr[2] = valid ? 1u : 0u;
    if (object == 0u) return;
    if (valid) {
        const u32 current = static_cast<u32>(static_cast<std::int16_t>(rt.memory().load16(object + 0x20u)));
        ctx.gpr[2] = current;
        if (current == value) return;
        rt.memory().store16(object + 0x20u, static_cast<std::uint16_t>(value));
        call(rt, ctx, 0x08ADDF88u, {object, 1u});
        return;
    }
    ctx.gpr[2] = 0x08CE0000u;
    if ((word(rt, 0x08CDFB3Cu) & 1u) == 0u) return;
    call(rt, ctx, 0x08AD83B8u, {word(rt, 0x08CDFB40u), 0x08C90FE4u, 0x88Fu, 0x08C911ECu, value});
}

// Copies the four corners of one cell of a grid of 3 columns.
void func_08B4EDA4(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    const u32 grid = ctx.gpr[5];
    const s32 column = static_cast<s32>(ctx.gpr[6]) % 3;
    const u32 row = static_cast<u32>(static_cast<s32>(ctx.gpr[7]) / 3);
    const u32 row_offset = row * 12u;
    const u32 next_row_offset = (row + 1u) * 12u;
    const u32 left = grid + (static_cast<u32>(column) << 2);
    put(rt, out + 0x0u, word(rt, left + row_offset));
    const u32 right = grid + (static_cast<u32>(column + 1) << 2);
    put(rt, out + 0x8u, word(rt, left + next_row_offset));
    put(rt, out + 0x4u, word(rt, row_offset + right));
    put(rt, out + 0xCu, word(rt, next_row_offset + right));
}

// Calls a member-function pointer to get an object, then a second one on it with the float.
void func_08C0BABC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 object = ctx.gpr[5];
    const float amount = ctx.fpr[12];
    u32 method = 0u;
    u32 receiver = 0u;
    u32 value = 0u;
    {
        const GuestFrame frame(ctx, 0x20u);
        const u32 flags = word(rt, self + 0x18u);
        const u32 adjusted = object + static_cast<u32>(static_cast<s32>(flags) >> 1);
        const u32 pointer = word(rt, self + 0x14u);
        u32 getter = pointer;
        if ((flags & 1u) != 0u) getter = word(rt, word(rt, adjusted) + pointer);
        ctx.gpr[2] = getter;
        value = call(rt, ctx, getter, {adjusted, object, pointer});
        const u32 second_flags = word(rt, self + 0x20u);
        receiver = value + static_cast<u32>(static_cast<s32>(second_flags) >> 1);
        if ((second_flags & 1u) != 0u) {
            const u32 slot = word(rt, receiver) + word(rt, self + 0x1Cu);
            method = word(rt, slot);
            ctx.gpr[2] = slot;
        } else {
            method = word(rt, self + 0x1Cu);
            ctx.gpr[2] = 0u;
        }
    }
    ctx.fpr[12] = amount;
    gt::tail_call(ctx, method, {receiver, value});
}

// Calls a member-function pointer to get an object, then a second one on it with the byte.
void func_08C151A8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 object = ctx.gpr[5];
    const u32 byte = ctx.gpr[6] & 0xFFu;
    u32 method = 0u;
    u32 receiver = 0u;
    u32 value = 0u;
    {
        const GuestFrame frame(ctx, 0x10u);
        const u32 flags = word(rt, self + 0x18u);
        const u32 adjusted = object + static_cast<u32>(static_cast<s32>(flags) >> 1);
        const u32 pointer = word(rt, self + 0x14u);
        u32 getter = pointer;
        if ((flags & 1u) != 0u) getter = word(rt, word(rt, adjusted) + pointer);
        ctx.gpr[2] = getter;
        value = call(rt, ctx, getter, {adjusted, object, pointer});
        const u32 second_flags = word(rt, self + 0x20u);
        receiver = value + static_cast<u32>(static_cast<s32>(second_flags) >> 1);
        if ((second_flags & 1u) != 0u) {
            const u32 offset = word(rt, self + 0x1Cu);
            method = word(rt, word(rt, receiver) + offset);
        } else {
            method = word(rt, self + 0x1Cu);
        }
    }
    gt::tail_call(ctx, method, {receiver, byte});
}

// Forwards to the child's method at +0x30 once every resource is loaded; else 0.0.
void func_088B5378(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 argument = ctx.gpr[5];
    if (word(rt, self + 0x4u) == 0u || word(rt, self + 0x8u) == 0u || word(rt, self + 0xCu) == 0u ||
        word(rt, self + 0x10u) == 0u || word(rt, self + 0x18u) == 0u || word(rt, self + 0x1Cu) == 0u ||
        word(rt, self + 0x20u) == 0u || word(rt, self + 0x28u) == 0u || word(rt, self + 0x2Cu) == 0u ||
        word(rt, self + 0x30u) == 0u) {
        ctx.gpr[2] = 0u;
        ctx.fpr[0] = 0.0f;
        return;
    }
    const u32 child = word(rt, self + 0x38u);
    const u32 method = word(rt, word(rt, child) + 0x30u);
    ctx.gpr[2] = method;
    gt::tail_call(ctx, method, {child, self + 0x4u, argument});
}

// Swaps the contents of two circular doubly linked lists given their sentinel nodes.
void func_08B5C0A8(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = ctx.gpr[4];
    const u32 second = ctx.gpr[5];
    const u32 first_next = word(rt, first);
    if (first == first_next) {
        const u32 next = word(rt, second);
        if (second == next) return;
        const u32 previous = word(rt, second + 0x4u);
        put(rt, first, next);
        put(rt, first + 0x4u, previous);
        put(rt, previous, first);
        put(rt, next + 0x4u, first);
        put(rt, second, second);
        put(rt, second + 0x4u, second);
        return;
    }
    const u32 second_next = word(rt, second);
    if (second == second_next) {
        const u32 previous = word(rt, first + 0x4u);
        put(rt, second, first_next);
        put(rt, second + 0x4u, previous);
        put(rt, previous, second);
        put(rt, first_next + 0x4u, second);
        put(rt, first, first);
        put(rt, first + 0x4u, first);
        return;
    }
    put(rt, first, second_next);
    put(rt, second, first_next);
    const u32 first_previous = word(rt, first + 0x4u);
    const u32 second_previous = word(rt, second + 0x4u);
    put(rt, first + 0x4u, second_previous);
    put(rt, second + 0x4u, first_previous);
    const u32 head = word(rt, first);
    const u32 tail = word(rt, first + 0x4u);
    put(rt, head + 0x4u, first);
    put(rt, tail, first);
    const u32 other_head = word(rt, second);
    const u32 other_tail = word(rt, second + 0x4u);
    put(rt, other_head + 0x4u, second);
    put(rt, other_tail, second);
}

// The 68-byte record at an index, or the static default one (built on first use).
void func_0886B374(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 index = ctx.gpr[5];
    const GuestFrame frame(ctx, 0x10u);
    if (rt.memory().load8(0x08CE2E90u) == 0u) {
        if (call(rt, ctx, 0x08B6441Cu, {0x08CE2E90u, index}) != 0u) {
            call(rt, ctx, 0x0887C020u, {0x08CE2E98u});
            call(rt, ctx, 0x08B64494u, {0x08CE2E90u});
            call(rt, ctx, 0x08B77B1Cu, {0x0886B368u});
        }
    }
    const u32 records = word(rt, word(rt, self + 0x4u) + 0xECu);
    ctx.gpr[2] = records != 0u ? records + index * 68u : 0x08CE2E98u;
}

// Passes a member to the visitor through a temporary field descriptor, then releases its name string.
void func_0899B49C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 visitor = ctx.gpr[5];
    const GuestFrame frame(ctx, 0x30u);
    const u32 table = word(rt, visitor);
    put(rt, frame.at(0x8u), 0x08D74FD0u + 0xCu);
    put(rt, frame.at(0xCu), 0xFFFFFFFFu);
    put(rt, frame.at(0x4u), 0x08CCE498u);
    put(rt, frame.at(0x10u), self + 0x12Au);
    call_indirect(rt, ctx, word(rt, table + 0x8u), {visitor, frame.at(0x4u), self + 0x12Au, table});
    const u32 text = word(rt, frame.at(0x8u));
    const u32 header = text - 0xCu;
    put(rt, frame.at(0x4u), 0x08CCD990u);
    ctx.gpr[2] = 0x08CCD990u;
    if (header == 0x08D74FD0u) return;
    if (static_cast<s32>(call(rt, ctx, 0x08B60804u, {text - 0x4u, 0xFFFFFFFFu})) <= 0)
        call(rt, ctx, 0x08B8542Cu, {header, frame.at(0x0u)});
}

// Passes a member to the visitor through a temporary field descriptor, then releases its name string.
void func_089D3CBC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 visitor = ctx.gpr[5];
    const GuestFrame frame(ctx, 0x30u);
    const u32 table = word(rt, visitor);
    put(rt, frame.at(0x8u), 0x08D74FD0u + 0xCu);
    put(rt, frame.at(0xCu), 0xFFFFFFFFu);
    put(rt, frame.at(0x4u), 0x08CCD9F0u);
    put(rt, frame.at(0x10u), self + 0x140u);
    call_indirect(rt, ctx, word(rt, table + 0x8u), {visitor, frame.at(0x4u), self + 0x140u, table});
    const u32 text = word(rt, frame.at(0x8u));
    const u32 header = text - 0xCu;
    put(rt, frame.at(0x4u), 0x08CCD990u);
    ctx.gpr[2] = 0x08CCD990u;
    if (header == 0x08D74FD0u) return;
    if (static_cast<s32>(call(rt, ctx, 0x08B60804u, {text - 0x4u, 0xFFFFFFFFu})) <= 0)
        call(rt, ctx, 0x08B8542Cu, {header, frame.at(0x0u)});
}

// Passes a member to the visitor through a temporary field descriptor, then releases its name string.
void func_089D95D0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 visitor = ctx.gpr[5];
    const GuestFrame frame(ctx, 0x30u);
    const u32 table = word(rt, visitor);
    put(rt, frame.at(0x8u), 0x08D74FD0u + 0xCu);
    put(rt, frame.at(0xCu), 0xFFFFFFFFu);
    put(rt, frame.at(0x4u), 0x08CCD9C0u);
    put(rt, frame.at(0x10u), self + 0x8Du);
    call_indirect(rt, ctx, word(rt, table + 0x8u), {visitor, frame.at(0x4u), self + 0x8Du, table});
    const u32 text = word(rt, frame.at(0x8u));
    const u32 header = text - 0xCu;
    put(rt, frame.at(0x4u), 0x08CCD990u);
    ctx.gpr[2] = 0x08CCD990u;
    if (header == 0x08D74FD0u) return;
    if (static_cast<s32>(call(rt, ctx, 0x08B60804u, {text - 0x4u, 0xFFFFFFFFu})) <= 0)
        call(rt, ctx, 0x08B8542Cu, {header, frame.at(0x0u)});
}

// Passes a member to the visitor through a temporary field descriptor, then releases its name string.
void func_089F7540(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 visitor = ctx.gpr[5];
    const GuestFrame frame(ctx, 0x30u);
    const u32 table = word(rt, visitor);
    put(rt, frame.at(0x8u), 0x08D74FD0u + 0xCu);
    put(rt, frame.at(0xCu), 0xFFFFFFFFu);
    put(rt, frame.at(0x4u), 0x08CCD9F0u);
    put(rt, frame.at(0x10u), self + 0x80u);
    call_indirect(rt, ctx, word(rt, table + 0x8u), {visitor, frame.at(0x4u), self + 0x80u, table});
    const u32 text = word(rt, frame.at(0x8u));
    const u32 header = text - 0xCu;
    put(rt, frame.at(0x4u), 0x08CCD990u);
    ctx.gpr[2] = 0x08CCD990u;
    if (header == 0x08D74FD0u) return;
    if (static_cast<s32>(call(rt, ctx, 0x08B60804u, {text - 0x4u, 0xFFFFFFFFu})) <= 0)
        call(rt, ctx, 0x08B8542Cu, {header, frame.at(0x0u)});
}

// Passes a member to the visitor through a temporary field descriptor, then releases its name string.
void func_08A001D4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 visitor = ctx.gpr[5];
    const GuestFrame frame(ctx, 0x30u);
    const u32 table = word(rt, visitor);
    put(rt, frame.at(0x8u), 0x08D74FD0u + 0xCu);
    put(rt, frame.at(0xCu), 0xFFFFFFFFu);
    put(rt, frame.at(0x4u), 0x08CCD9C0u);
    put(rt, frame.at(0x10u), self + 0x98u);
    call_indirect(rt, ctx, word(rt, table + 0x8u), {visitor, frame.at(0x4u), self + 0x98u, table});
    const u32 text = word(rt, frame.at(0x8u));
    const u32 header = text - 0xCu;
    put(rt, frame.at(0x4u), 0x08CCD990u);
    ctx.gpr[2] = 0x08CCD990u;
    if (header == 0x08D74FD0u) return;
    if (static_cast<s32>(call(rt, ctx, 0x08B60804u, {text - 0x4u, 0xFFFFFFFFu})) <= 0)
        call(rt, ctx, 0x08B8542Cu, {header, frame.at(0x0u)});
}

// Passes a member to the visitor through a temporary field descriptor, then releases its name string.
void func_08A0307C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 visitor = ctx.gpr[5];
    const GuestFrame frame(ctx, 0x30u);
    const u32 table = word(rt, visitor);
    put(rt, frame.at(0x8u), 0x08D74FD0u + 0xCu);
    put(rt, frame.at(0xCu), 0xFFFFFFFFu);
    put(rt, frame.at(0x4u), 0x08CCD9A8u);
    put(rt, frame.at(0x10u), self + 0xE8u);
    call_indirect(rt, ctx, word(rt, table + 0x8u), {visitor, frame.at(0x4u), self + 0xE8u, table});
    const u32 text = word(rt, frame.at(0x8u));
    const u32 header = text - 0xCu;
    put(rt, frame.at(0x4u), 0x08CCD990u);
    ctx.gpr[2] = 0x08CCD990u;
    if (header == 0x08D74FD0u) return;
    if (static_cast<s32>(call(rt, ctx, 0x08B60804u, {text - 0x4u, 0xFFFFFFFFu})) <= 0)
        call(rt, ctx, 0x08B8542Cu, {header, frame.at(0x0u)});
}

// The 3x3 rotation matrix of a quaternion, written as nine packed floats.
void func_08B4B074(Runtime &rt, AllegrexContext &ctx) {
    const u32 quaternion = ctx.gpr[4];
    const u32 out = ctx.gpr[5];
    const float z = float_at(rt, quaternion + 0x8u);
    const float y = float_at(rt, quaternion + 0x4u);
    const float x = float_at(rt, quaternion + 0x0u);
    const float z2 = z + z;
    const float y2 = y + y;
    const float x2 = x + x;
    const float w = float_at(rt, quaternion + 0xCu);
    const float zz = psp_mul(z, z2);
    const float yy = psp_mul(y, y2);
    const float xx = psp_mul(x, x2);
    const float wx = psp_mul(x2, w);
    const float wz = psp_mul(w, z2);
    const float xy = psp_mul(x2, y);
    const float wy = psp_mul(w, y2);
    const float xz = psp_mul(x2, z);
    const float yz = psp_mul(z, y2);
    put_float(rt, out + 0x20u, (1.0f - xx) - yy);
    put_float(rt, out + 0x0u, (1.0f - yy) - zz);
    put_float(rt, out + 0xCu, xy - wz);
    put_float(rt, out + 0x18u, xz + wy);
    put_float(rt, out + 0x4u, xy + wz);
    put_float(rt, out + 0x10u, (1.0f - zz) - xx);
    put_float(rt, out + 0x1Cu, yz - wx);
    put_float(rt, out + 0x8u, xz - wy);
    put_float(rt, out + 0x14u, wx + yz);
}

// The vertex furthest along a direction (or against it) among those a list indexes, or 0.
void func_08908E4C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 direction = ctx.gpr[5];
    const bool against = (ctx.gpr[6] & 0xFFu) != 0u;
    const s32 count = static_cast<s32>(rt.memory().load16(self + 0x4u));
    u32 best = 0u;
    if (count > 0) {
        u32 element = word(rt, self + 0x24u);
        const u32 vertices = word(rt, self + 0x1Cu);
        const float z = float_at(rt, direction + 0x8u);
        const float x = float_at(rt, direction + 0x0u);
        const float y = float_at(rt, direction + 0x4u);
        float furthest = -100.0f;
        for (s32 index = 0; index != count; ++index) {
            const u32 vertex = vertices + (static_cast<u32>(rt.memory().load16(element)) << 4);
            element += 0x10u;
            const float along_x = psp_mul(float_at(rt, vertex), x);
            const float along_y = psp_mul(float_at(rt, vertex + 0x4u), y);
            const float along_z = psp_mul(float_at(rt, vertex + 0x8u), z);
            const float distance = psp_mul(against ? -1.0f : 1.0f, (along_x + along_y) + along_z);
            if (furthest < distance) {
                furthest = distance;
                best = vertex;
            }
        }
    }
    ctx.gpr[2] = best;
}

// Builds the five projection terms from a scale, an angle and an aspect divisor.
void func_08AD7938(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    float scale = ctx.fpr[12];
    const float divisor = ctx.fpr[14];
    const GuestFrame frame(ctx, 0x30u);
    ctx.fpr[12] = ctx.fpr[13];
    call(rt, ctx, 0x08B498ACu, {frame.at(0x0u), frame.at(0x4u)});
    const float ratio = psp_mul(float_at(rt, frame.at(0x0u)), 0.5f) / divisor;
    const float doubled = psp_mul(float_at(rt, frame.at(0x4u)), -2.0f);
    const float sum = ratio + 1.0f;
    const float difference = 1.0f - ratio;
    const float inverse = 1.0f / sum;
    scale = psp_mul(scale, inverse);
    put_float(rt, out + 0x10u, psp_mul(difference, inverse));
    put_float(rt, out + 0x4u, psp_mul(doubled, scale));
    put_float(rt, out + 0x8u, scale);
    put_float(rt, out + 0xCu, psp_mul(doubled, inverse));
    put_float(rt, out + 0x0u, scale);
}

} // namespace shape_batch_41
} // namespace gt::game

#define SHAPE41(address, name, kind) GT_DECOMP(address, gt::game::shape_batch_41::name, gt::ReturnKind::kind)

SHAPE41(0x08C76DF8u, func_08C76DF8, Void);
SHAPE41(0x088884F8u, func_088884F8, Word);
SHAPE41(0x08927B04u, func_08927B04, Word);
SHAPE41(0x08ADCB94u, func_08ADCB94, Word);
SHAPE41(0x08ADCCD4u, func_08ADCCD4, Void);
SHAPE41(0x08AF11C8u, func_08AF11C8, Word);
SHAPE41(0x08B4DEB4u, func_08B4DEB4, Float);
SHAPE41(0x08AF8328u, func_08AF8328, Word);
SHAPE41(0x08B2E758u, func_08B2E758, Void);
SHAPE41(0x08B40158u, func_08B40158, Word);
SHAPE41(0x08B554D4u, func_08B554D4, Void);
SHAPE41(0x088B2898u, func_088B2898, Word);
SHAPE41(0x08A590D4u, func_08A590D4, Word);
SHAPE41(0x08AD746Cu, func_08AD746C, Void);
SHAPE41(0x08AD88D4u, func_08AD88D4, Word);
SHAPE41(0x08AE1B00u, func_08AE1B00, Word);
SHAPE41(0x08B4E2D4u, func_08B4E2D4, Void);
SHAPE41(0x089DA100u, func_089DA100, Word);
SHAPE41(0x08ADBC64u, func_08ADBC64, Word);
SHAPE41(0x08AE19C0u, func_08AE19C0, Word);
SHAPE41(0x08AE0A24u, func_08AE0A24, Word);
SHAPE41(0x08B49C38u, func_08B49C38, Float);
SHAPE41(0x08B4BE38u, func_08B4BE38, Void);
SHAPE41(0x08B4BF50u, func_08B4BF50, Void);
SHAPE41(0x08B4C068u, func_08B4C068, Void);
SHAPE41(0x08B50424u, func_08B50424, Void);
SHAPE41(0x08B828ACu, func_08B828AC, Word);
SHAPE41(0x0880AB14u, func_0880AB14, Word);
SHAPE41(0x088B5244u, func_088B5244, Float);
SHAPE41(0x08916978u, func_08916978, Word);
SHAPE41(0x08AD7504u, func_08AD7504, Void);
SHAPE41(0x08ADF304u, func_08ADF304, Word);
SHAPE41(0x08AE0AB4u, func_08AE0AB4, Void);
SHAPE41(0x08B4EDA4u, func_08B4EDA4, Void);
SHAPE41(0x08C0BABCu, func_08C0BABC, Word);
SHAPE41(0x08C151A8u, func_08C151A8, Word);
SHAPE41(0x088B5378u, func_088B5378, Float);
SHAPE41(0x08B5C0A8u, func_08B5C0A8, Void);
SHAPE41(0x0886B374u, func_0886B374, Word);
SHAPE41(0x0899B49Cu, func_0899B49C, Void);
SHAPE41(0x089D3CBCu, func_089D3CBC, Void);
SHAPE41(0x089D95D0u, func_089D95D0, Void);
SHAPE41(0x089F7540u, func_089F7540, Void);
SHAPE41(0x08A001D4u, func_08A001D4, Void);
SHAPE41(0x08A0307Cu, func_08A0307C, Void);
SHAPE41(0x08B4B074u, func_08B4B074, Void);
SHAPE41(0x08908E4Cu, func_08908E4C, Word);
SHAPE41(0x08AD7938u, func_08AD7938, Void);
