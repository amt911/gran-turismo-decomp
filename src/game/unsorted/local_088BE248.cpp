// Functions that share the helpers of this file.
#include "gt/functions/088B.hpp"
#include "gt/functions/0894.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 stride_280(u32 i) {
    const u32 times_40 = (i << 3) + (i << 5);
    return (times_40 << 3) - times_40;
}

void init_static_float(Game &game, u32 guard, u32 value_address, u32 value_bits) {
    if (s8_at(game, guard) != 0) return;
    if (static_cast<u32>(func_08B6441C(game, guard)) == 0u) return;
    put(game, value_address, value_bits);
    func_08B64494(game, guard);
}

void add_reference(Runtime &rt, u32 control) {
    if (control != 0u) put(rt, control + 4u, word(rt, control + 4u) + 1u);
}

u32 release_reference(Game &game, u32 control) {
    const u32 uses = word(game, control + 4u);
    put(game, control + 4u, uses - 1u);
    if (uses != 1u) return 1u;
    call_pointer(game, word(game, word(game, control) + 8u), {control});
    const u32 weak = word(game, control + 8u);
    put(game, control + 8u, weak - 1u);
    if (weak != 1u) return 1u;
    return call_pointer(game, word(game, word(game, control) + 0xCu), {control}).v0;
}

void assign_reference(Game &game, u32 slot, u32 control) {
    if (word(game, slot) == control) return;
    add_reference(game, control);
    const u32 old = word(game, slot);
    if (old != 0u) release_reference(game, old);
    put(game, slot, control);
}

} // namespace

// 0x088BE248 (a0 = object, a1 = input, a2 = float out; f0 result): a clamped steering-like value from the wheel set
// (object +4 -> pair of objects at +0/+4), the input's floats (+0, +4, +8, +0xC) and local-static limits; the result is
// clamped to +-the float at +0x78 of the first object of the pair. Stores a 0..1 ratio through a2 when it saturates.
GT_FUNCTION(0x088BE248u, func_088BE248, Float, (Game &game, u32 self, u32 input, u32 out)) {
    Frame frame(game, 0x60u);
    const u32 sp = frame.at(0u);
    init_static_float(game, 0x08CE3070u, 0x08CE30B8u, 0x3F490FDBu);
    init_static_float(game, 0x08CE3068u, 0x08CE30B4u, 0x3F060A92u);
    const u32 pair_value = self + 4u;
    const u32 s5 = word(game, self + 0x24u);
    const float lean = float_at(game, word(game, pair_value + 4u) + 0x6C4u);
    s32 sign = 1;
    float f2 = 0.0f;
    bool skip_all = false; // |lean| small: the result is the clamp of 0
    if (float_of(0x3F0E38E4u) < lean) {
        sign = 1;
    } else if (!(lean < float_of(0xBF0E38E4u))) {
        skip_all = true;
    } else {
        sign = -1;
    }
    if (!skip_all) {
        if (word(game, input + 0xCu) == 1u) {
            float f22 = 0.0f;
            u32 s2 = 0;
            for (u32 i = 0; i < 4u; ++i) {
                if (i >= 2u) continue;
                const u32 a1 = word(game, pair_value + 4u);
                const u32 kind = u8_at(game, a1 + stride_280(i) + 0x159u);
                const u32 r = func_0894268C(game, word(game, pair_value), i, kind);
                ++s2;
                f22 = f22 + float_at(game, r + 0xB8u);
            }
            if (s2 != 0u) f22 = f22 / static_cast<float>(static_cast<s32>(s2));
            const u32 a3 = word(game, pair_value + 4u);
            float sum = 0.0f;
            u32 counted = 0;
            for (u32 i = 0; i < 4u; ++i) {
                if (i >= 2u) continue;
                sum = sum + float_at(game, a3 + stride_280(i) + 0x98u);
                ++counted;
            }
            float f24 = 0.0f;
            if (counted != 0u) f24 = sum / static_cast<float>(static_cast<s32>(counted)) + f24;
            float f20 = 0.0f;
            if (u8_at(game, s5 + 0xFu) != 0u || u8_at(game, s5 + 0x6Du) != 0u) {
                const float steer = float_at(game, input + 8u);
                f20 = f22;
                if (!(float_of(0x3FB2B8C2u) < steer)) {
                    if (steer < float_of(0xBFB2B8C2u)) f20 = -f22;
                    else f20 = 0.0f;
                }
            }
            if (f20 != 0.0f) {
                f2 = f20 + f24;
            } else {
                float f1 = float_at(game, a3 + 0x6D0u);
                float f12 = float_at(game, a3 + 0x6CCu);
                float fx = float_at(game, input);
                f1 = hot::psp_mul(f1, f1);
                f12 = hot::psp_mul(f12, f12);
                float fy = float_at(game, input + 4u);
                fx = hot::psp_mul(fx, fx);
                fy = hot::psp_mul(fy, fy);
                f12 = f12 + f1;
                const float f23 = fx + fy;
                const float f21 = func_08B49D7C(game, f12);
                const u32 a_now = word(game, pair_value + 4u);
                float sa; // the f0 register after the rotation
                if (f21 < float_of(0x3FB1C71Du)) {
                    func_08B498AC(game, sp + 8u, sp + 0xCu, float_at(game, a_now + 0x704u));
                    float c0 = float_at(game, sp + 8u);
                    const float c1 = float_at(game, sp + 0xCu);
                    c0 = -c0;
                    put_float(game, sp + 4u, c1);
                    put_float(game, sp, c0);
                    sa = c0;
                } else {
                    const float g12 = -float_at(game, a_now + 0x6CCu);
                    const float g13 = float_at(game, a_now + 0x6D0u);
                    const float angle = func_08B4A430(game, g12, g13);
                    func_08B498AC(game, sp, sp + 4u, angle);
                    sa = -float_at(game, sp);
                    put_float(game, sp, sa);
                }
                float f3 = hot::psp_mul(float_at(game, input + 4u), sa);
                float f2a = float_at(game, input);
                const u32 a1 = word(game, pair_value + 4u);
                float f1b = hot::psp_mul(f21, float_of(0xC0000000u));
                f2a = hot::psp_mul(f2a, float_at(game, sp + 4u));
                const float f7 = 0.0f;
                const float roll = float_at(game, a1 + 0x6C4u);
                const float f6 = f2a - f3;
                f1b = hot::psp_mul(f6, f1b);
                float f2b = f1b / f23;
                if (roll < f7) f2b = -f2b;
                const u32 v0 = word(game, self + 0x14u);
                const u32 a0 = word(game, self + 0x18u);
                const float f5 = float_at(game, a1 + 0x6F8u);
                float f4 = float_at(game, a0 + 0x14u);
                if (u8_at(game, v0 + 2u) != 0u) {
                    float f0 = float_at(game, a1 + 0x6B0u);
                    f0 = f0 - f22;
                    f0 = -f0;
                    float f3b = f0 / f22;
                    bool second = true; // fall into the 0x088BE60C check
                    if (1.0f < f3b) {
                        f3b = 1.0f;
                        f4 = hot::psp_mul(f4, f3b);
                        second = false;
                    } else if (f3b < -1.0f) {
                        f3b = -1.0f;
                    } else if (!(f3b < f7)) {
                        f4 = hot::psp_mul(f4, f3b);
                        second = false;
                    }
                    if (second) {
                        const float f0b = hot::psp_mul(f6, float_at(game, s5 + 0x24u));
                        if (!(0.0f <= f0b)) {
                            f4 = hot::psp_mul(f4, f3b);
                        } else {
                            f3b = 1.0f;
                            f4 = hot::psp_mul(f4, f3b);
                        }
                    }
                }
                f2 = f20 + f24; // the value the paths that leave early use
                if (0.0f < f2b) {
                    if (f5 < f2b) {
                        float f0 = f2b - f5;
                        f0 = hot::psp_mul(f4, f0);
                        f20 = f20 + f0;
                        f2 = f20 + f24;
                        if (f22 < f20) {
                            put_float(game, out, f20 / f22);
                            const u32 kind = func_088B1A0C(game, word(game, self));
                            if (!(kind - 2u < 2u)) f20 = f22;
                            f2 = f20 + f24;
                        }
                    }
                } else if (f2b < 0.0f && f2b < f5) {
                    float f0 = f5 - f2b;
                    const float f21b = -f22;
                    f0 = hot::psp_mul(f4, f0);
                    f20 = f20 - f0;
                    f2 = f20 + f24;
                    if (f20 < f21b) {
                        put_float(game, out, (-f20) / f22);
                        const u32 kind = func_088B1A0C(game, word(game, self));
                        if (!(kind - 2u < 2u)) f20 = f21b;
                        f2 = f20 + f24;
                    }
                }
            }
            const float limit = float_at(game, 0x08CE30B8u);
            if (limit < f2) {
                f2 = limit;
            } else {
                const float neg = -limit;
                if (f2 < neg) f2 = neg;
            }
        } else {
            init_static_float(game, 0x08CE3060u, 0x08CE30B0u, 0x3EB2B8C2u);
            const float f1 = float_at(game, 0x08CE30B0u);
            f2 = float_at(game, input + 8u);
            if (f2 < -f1) {
                f2 = -float_at(game, 0x08CE30B4u);
            } else if (f1 < f2) {
                f2 = float_at(game, 0x08CE30B4u);
            } else {
                const float ratio = float_at(game, 0x08CE30B4u) / f1;
                f2 = hot::psp_mul(f2, ratio);
            }
        }
        if (sign == -1) f2 = -f2;
    }
    const float limit = float_at(game, word(game, pair_value) + 0x78u);
    float result = limit;
    if (!(limit < f2)) {
        result = -limit;
        if (!(f2 < result)) result = f2;
    }
    return result;
}

// 0x08B8F81C (a0 = vector of 16-byte records {raw, shared, raw, shared}, a1 = position, a2 = record): insert one record at
// the position. With room left the tail moves up one record (copy-assign, shifting from the end) and the new record is
// assigned in; when full a new buffer of twice the size is allocated and the ranges copied around the new record.
GT_FUNCTION(0x08B8F81Cu, func_08B8F81C, Void, (Game &game, u32 vector, u32 position, u32 value)) {
    constexpr u32 kMaxRecords = (0x0FFFu << 16) | 0xFFFFu;
    Frame frame(game, 0x60u);
    const u32 sp = frame.at(0u);
    const u32 end = word(game, vector + 4u);
    if (end == word(game, vector + 8u)) {
        // Full: grow.
        const u32 begin = word(game, vector);
        const u32 size = static_cast<u32>(static_cast<s32>(end - begin) >> 4);
        if (size == kMaxRecords) func_08B5ADDC(game, 0x08C9F5E8u);
        u32 capacity = 1u;
        u32 buffer = 0u;
        bool allocate = true;
        if (size != 0u) {
            capacity = size * 2u;
            if (!(capacity < size)) {
                if (capacity == 0u) allocate = false;
            } else {
                capacity = kMaxRecords;
            }
        }
        u32 bytes = 0u;
        if (allocate) {
            bytes = capacity << 4;
            buffer = static_cast<u32>(gt_libc_malloc(game, bytes));
        }
        u32 first = func_08B8F7A0(game, word(game, vector), position, buffer);
        if (first != 0u) {
            put(game, first, word(game, value));
            const u32 shared_a = word(game, value + 4u);
            put(game, first + 4u, shared_a);
            add_reference(game, shared_a);
            put(game, first + 8u, word(game, value + 8u));
            const u32 shared_b = word(game, value + 0xCu);
            put(game, first + 0xCu, shared_b);
            add_reference(game, shared_b);
        }
        const u32 tail_end = func_08B8F7A0(game, position, word(game, vector + 4u), first + 0x10u);
        const u32 old_begin = word(game, vector);
        func_08B8F680(game, old_begin, word(game, vector + 4u), sp);
        if (word(game, vector) != 0u) gt_libc_free(game, word(game, vector));
        put(game, vector + 8u, buffer + bytes);
        put(game, vector + 4u, tail_end);
        put(game, vector, buffer);
        return;
    }
    if (end != 0u) {
        const u32 last = end - 0x10u;
        put(game, end, word(game, last));
        const u32 shared_a = word(game, last + 4u);
        put(game, end + 4u, shared_a);
        add_reference(game, shared_a);
        put(game, end + 8u, word(game, last + 8u));
        const u32 shared_b = word(game, last + 0xCu);
        put(game, end + 0xCu, shared_b);
        add_reference(game, shared_b);
    }
    put(game, vector + 4u, word(game, vector + 4u) + 0x10u);
    // The temporary copy of the record (a use taken of each shared part).
    const u32 temp_raw_a = word(game, value);
    const u32 temp_shared_a = word(game, value + 4u);
    put(game, sp + 0x14u, temp_shared_a);
    put(game, sp + 0x10u, temp_raw_a);
    add_reference(game, temp_shared_a);
    const u32 temp_shared_b = word(game, value + 0xCu);
    put(game, sp + 0x1Cu, temp_shared_b);
    const u32 temp_raw_b = word(game, value + 8u);
    put(game, sp + 0x18u, temp_raw_b);
    add_reference(game, temp_shared_b);
    const u32 new_end = word(game, vector + 4u);
    u32 source_end = new_end - 0x20u; // s5
    const s32 count = static_cast<s32>(source_end - position) >> 4;
    put(game, sp + 0x20u, static_cast<u32>(count));
    if (count > 0) {
        u32 destination = new_end - 0x10u;
        u32 source = source_end - 0x10u;
        for (s32 done = 0; done != count; ++done) {
            const u32 raw = word(game, source);
            destination -= 0x10u;
            put(game, destination, raw);
            source_end = source;
            assign_reference(game, destination + 4u, word(game, source + 4u));
            put(game, destination + 8u, word(game, source + 8u));
            assign_reference(game, destination + 0xCu, word(game, source + 0xCu));
            source = source_end - 0x10u;
        }
    }
    put(game, position, word(game, sp + 0x10u));
    assign_reference(game, position + 4u, word(game, sp + 0x14u));
    put(game, position + 8u, word(game, sp + 0x18u));
    assign_reference(game, position + 0xCu, word(game, sp + 0x1Cu));
    const u32 shared_b = word(game, sp + 0x1Cu);
    if (shared_b != 0u) release_reference(game, shared_b);
    const u32 shared_a = word(game, sp + 0x14u);
    if (shared_a != 0u) release_reference(game, shared_a);
}

} // namespace gt::game
