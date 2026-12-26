// Functions from 089E4000 on, in address order.
#include "gt/functions/0896.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/0899.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

// func_089E4AEC(this): base constructor func_089FE2F8, the vtable, then 1.0 at +0x18 / +0x1C and the
// halfwords at +0x12 / +0x14 cleared.
GT_FUNCTION(0x089E4AECu, func_089E4AEC, Void, (Game &game, u32 self, u32 a1)) {
    {
        Frame frame(game, 0x10u);
        (void)func_089FE2F8(game, self, a1);
    }
    const u32 one = std::bit_cast<u32>(1.0f);
    put(game, self + 0x1Cu, one);
    put(game, self, 0x08CCF8B0u);
    put16(game, self + 0x12u, 0u);
    put16(game, self + 0x14u, 0u);
    put(game, self + 0x18u, one);
}

GT_FUNCTION(0x089E4B7Cu, func_089E4B7C, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        {
            put(game, self, 0x08CCF8B0u);
            func_089FE3F4(game, self);
        }
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x089E4BB8u, func_089E4BB8, Void, (Game &game, u32 a0)) {
    constexpr u32 kLookupTable = 0x08CF6ED8u; func_089FE2D8(game, a0, kLookupTable); }

// func_089E4BC4(this, out, flag): out = {0, 0, x, 0, ...} with x = this->+0x18 and y = this->+0x1C laid out in one of two
// orders: flag set -> +0x10 x, +0x14 y, +0x18 0, +0x1C y; clear -> +0x10 0, +0x14 y, +0x18 x, +0x1C y.
GT_FUNCTION(0x089E4BC4u, func_089E4BC4, Void, (Game &game, u32 self, u32 out, u32 a2)) {
    const u32 x = word(game, self + 0x18u);
    const u32 next_a2 = a2 & (0xFFu);
    const u32 y = word(game, self + 0x1Cu);
    put(game, out, 0u);
    put(game, out + 4u, 0u);
    put(game, out + 8u, x);
    put(game, out + 0xCu, 0u);
    if (next_a2 != 0u) {
        put(game, out + 0x1Cu, y);
        put(game, out + 0x10u, x);
        put(game, out + 0x14u, y);
        put(game, out + 0x18u, 0u);
    } else {
        put(game, out + 0x1Cu, y);
        put(game, out + 0x18u, x);
        put(game, out + 0x10u, 0u);
        put(game, out + 0x14u, y);
    }
}

GT_FUNCTION(0x089E4C0Cu, func_089E4C0C, Word, (Game &game, u32 a0, u32 a1)) {
    return func_089FE2D8(game, a0, a1);
}

GT_FUNCTION(0x089E4C14u, func_089E4C14, Word, (Game &game, u32 a0, u32 a1)) {
    return func_089FE2D8(game, a0, a1);
}

GT_FUNCTION(0x089E4C1Cu, func_089E4C1C, Word, (Game &game, u32 a0, u32 a1)) {
    return func_089FE2E8(game, a0, a1);
}

GT_FUNCTION(0x089E4C24u, func_089E4C24, Void, (Game &game, u32 a0, u32 a1)) {
    func_089FE2E8(game, a0, a1);
}

GT_FUNCTION(0x089E4C2Cu, func_089E4C2C, Void, (Game &game, u32 self, u32 a1)) {
    const u32 x = false ? static_cast<u32>(static_cast<s32>(static_cast<s8>(a1))) : a1;
    Frame frame(game, 0x20u);
    const u32 object = func_08A5BC20(game, 40u, 4u);
    (void)func_08A12534(game, object, x);
    put(game, frame.at(0u), object);
    func_089FE2D8(game, self, frame.at(0u));
}

GT_FUNCTION(0x089E4C8Cu, func_089E4C8C, Word, (Game &game, u32 a0)) {
    return func_089FE2D8(game, a0, 0x08CF6ED8u);
}

GT_FUNCTION(0x089E4C98u, func_089E4C98, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CCF8B0u);
    return func_089FE3F4(game, self);
}

GT_FUNCTION(0x089E4CA8u, func_089E4CA8, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CCF8B0u);
    return func_089FE3F4(game, self);
}

GT_FUNCTION(0x089E4D18u, func_089E4D18, Word, (Game &game)) {
    return word(game, 0x08CF564Cu);
}

GT_FUNCTION(0x089E4D24u, func_089E4D24, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    answer = func_08A9212C(game); result = answer;
    put(game, 0x08CF564Cu, answer);
    return result;
}

GT_FUNCTION(0x089E4D48u, func_089E4D48, Word, (Game &game)) {
    put(game, 0x08CF564Cu, 0u);
    return ((0x08CF564Cu + 0x8000u) & 0xFFFF0000u);
}

GT_FUNCTION(0x089E4D54u, func_089E4D54, Word, (Game &game)) {
    return func_089E4D18(game);
}

GT_FUNCTION(0x089E4D5Cu, func_089E4D5C, Void, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x10u);
    func_08A76ABC(game, self, a1 + 0x184u);
}

GT_FUNCTION(0x089E4D88u, func_089E4D88, Void, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x10u);
    func_08A76ABC(game, self, a1 + 0x188u);
}

GT_FUNCTION(0x089E4DB4u, func_089E4DB4, Void, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x10u);
    func_08A76ABC(game, self, a1 + 0x18Cu);
}

// func_089E4E28 with other constants:
GT_FUNCTION(0x089E4E14u, func_089E4E14, Float, (Game &game, u32 a0)) {
    float answer = 0.0f;
    float kept_f2 = 0.0f;
    float kept_f1 = 0.0f;
    kept_f1 = float_at(game, a0 + 0x154u);
    kept_f2 = float_at(game, a0 + 0x160u);
    answer = static_cast<float>(static_cast<s32>(bits_of(kept_f1)));
    return hot::psp_mul(kept_f2, answer);
}

GT_FUNCTION(0x089E4E28u, func_089E4E28, Float, (Game &game, u32 a0)) {
    float answer = 0.0f;
    float kept_f2 = 0.0f;
    float kept_f1 = 0.0f;
    kept_f1 = float_at(game, a0 + 0x158u);
    kept_f2 = float_at(game, a0 + 0x164u);
    answer = static_cast<float>(static_cast<s32>(bits_of(kept_f1)));
    return hot::psp_mul(kept_f2, answer);
}

// Product of two fields.
GT_FUNCTION(0x089E4E8Cu, func_089E4E8C, Word, (Game &game, u32 a0)) {
    u32 result = 0u;
    result = word(game, a0 + 0x154u) * word(game, a0 + 0x158u);
    word(game, a0 + 0x158u);
    return result;
}

// func_089E4EF0(this, a, x) -> 1: func_0897006C(this, a, x); +0x1D8 = 1 when x's owner (virtual +0x118) is
// this.
GT_FUNCTION(0x089E4EF0u, func_089E4EF0, Word, (Game &game, u32 self, u32 a1, u32 x)) {
    Frame frame(game, 0x10u);
    (void)func_0897006C(game, self, a1, x);
    if (call_pointer(game, word(game, word(game, x) + 280u), {x}).v0 == self) put(game, self + 472u, 1u);
    return 1u;
}

GT_FUNCTION(0x089E5084u, func_089E5084, Word, (Game &game, u32 self, u32 pointer, u32 argument_value)) {
    const u32 packed = word(game, pointer + 0x8u);
    const u32 adjustment = static_cast<u32>(static_cast<s32>(packed) >> 1);
    const u32 object = self + adjustment;
    u32 method = 0u;
    if ((packed & 1u) != 0u) {
        const u32 offset = word(game, pointer + 0x4u);
        const u32 slot = word(game, object) + offset;
        method = word(game, slot);
        low_word_before(game, slot); low_word_before(game, slot);
    } else {
        method = word(game, pointer + 0x4u);
        low_word_before(game, adjustment); low_word_before(game, adjustment);
    }
    return call_address(game, method, {object, argument_value, argument_value, self}).v0;
}

// Copy assignment: base class, then eight words and five one-bit flags.
GT_FUNCTION(0x089E50C0u, func_089E50C0, Void, (Game &game, u32 self, u32 source)) {
    Frame frame(game, 0x10u);
    func_0899AA68(game, self, source);
    if (source == 0u) return;
    u32 values[9];
    for (u32 index = 0u; index < 9u; ++index) values[index] = word(game, source + 0x12Cu + index * 4u);
    for (u32 index = 0u; index < 9u; ++index) put(game, self + 0x12Cu + index * 4u, values[index]);
    u32 bit = word(game, source + 0x150u);
    u32 flags = (word(game, self + 0x150u) & ~1u) | (bit & 1u);
    put(game, self + 0x150u, flags);
    for (u32 position = 1u; position <= 4u; ++position) {
        bit = (word(game, source + 0x150u) >> position) & 1u;
        flags = (flags & ~(1u << position)) | (bit << position);
        put(game, self + 0x150u, flags);
    }
}

GT_FUNCTION(0x089E5190u, func_089E5190, Word, (Game &game, u32 a0)) {
    put8(game, a0 + 0x1DCu, static_cast<u8>(1u));
    return 1u;
}

// 0x089E556C: f0 = self->[0x160] plus a blend of the signed half at +0x128 and the count at +0x154; when the count
// is positive the blend is (base + (float)half) * (float)(count - 1), otherwise f0 = 0.
GT_FUNCTION(0x089E556Cu, func_089E556C, Float, (Game &game, u32 self)) {
    const float base = float_at(game, self + 0x160u);
    const s32 half = s16_at(game, self + 0x128u);
    const s32 count = static_cast<s32>(word(game, self + 0x154u));
    float result = 0.0f;
    const float blended = base + static_cast<float>(half);
    if (count > 0) result = base + hot::psp_mul(blended, static_cast<float>(count - 1));
    return result;
}

// 0x089E55A8: the same blend as 0x089E556C on the second pair of fields — signed half at +0x12A, count at +0x158,
// base at +0x164.
GT_FUNCTION(0x089E55A8u, func_089E55A8, Float, (Game &game, u32 self)) {
    const float base = float_at(game, self + 0x164u);
    const s32 half = s16_at(game, self + 0x12Au);
    const s32 count = static_cast<s32>(word(game, self + 0x158u));
    float result = 0.0f;
    const float blended = base + static_cast<float>(half);
    if (count > 0) result = base + hot::psp_mul(blended, static_cast<float>(count - 1));
    return result;
}

GT_FUNCTION(0x089E583Cu, func_089E583C, Word, (Game &game, u32 self, u32 index)) {
    Frame frame(game, 0x40u);
    float stretch = 1.0f;
    float offset = 0.0f;
    if ((word(game, self + 0x150u) & 8u) != 0u && 0.0f < float_at(game, self + 0x164u)) {
        const s32 total = s16_at(game, self + 0x120u) + s16_at(game, self + 0x122u);
        stretch = func_089E4E3C(game, self);
        stretch = stretch / func_089E4E28(game, self);
        const float phase = func_089E56D4(game, self);
        offset = hot::psp_mul(phase, float_at(game, self + 0x140u)) + static_cast<float>(total);
    }
    u32 child = word(game, self + 0x190u);
    if (child == 0u || index != word(game, self + 0x19Cu)) {
        child = word(game, func_089E5814(game, self, index) + 0xCu);
        if (child == 0u) {
            child = word(game, self + 0x15Cu);
            if (child == 0u) {
                return 0u;
            }
        }
    }
    u32 record = func_089E5814(game, self, index);
    const float x = float_at(game, record + 0x10u);
    const float y = float_at(game, record + 0x14u);
    const float z = float_at(game, record + 0x18u);
    const float w = float_at(game, record + 0x1Cu);
    put_float(game, frame.at(0xCu), offset + hot::psp_mul(stretch, x - offset));
    put_float(game, frame.at(8u), hot::psp_mul(stretch, y) + 0.0f);
    put_float(game, frame.at(4u), hot::psp_mul(stretch, z));
    put_float(game, frame.at(0u), hot::psp_mul(stretch, w));
    func_0896A9C4(game, child, frame.at(0xCu), frame.at(8u), frame.at(4u), frame.at(0u));
    const u32 flags = word(game, func_089E5814(game, self, index) + 0x20u);
    const u32 locked = ((flags & 0x10000u) != 0u && (flags & 0x20000u) != 0u) ? 1u : 0u;
    put(game, child + 0xE0u, (word(game, child + 0xE0u) & ~(1u << 14)) | (locked << 14));
    record = func_089E5814(game, self, index);
    func_089687D8(game, child, (word(game, record + 0x20u) >> 19) & 1u);
    record = func_089E5814(game, self, index);
    func_08968850(game, child, (word(game, record + 0x20u) >> 20) & 1u);
    return child;
}

GT_FUNCTION(0x089E5AB0u, func_089E5AB0, Void, (Game &game, u32 out, u32 source)) {
    const u32 object = word(game, source);
    if (object == 0u) {
        gt_core_holder_reset(game, out, 0u);
        return;
    }
    const u32 type = func_089E4D54(game);
    if (gt_game_isInstanceOf(game, object, type) != 0u) {
        gt_core_holder_reset(game, out, word(game, source));
        return;
    }
    Frame frame(game, 0x30u);
    const u32 made = frame.at(0u);
    func_08A76AA0(game, made);
    const u32 value = word(game, made);
    if (value != 0u) {
        gt_core_holder_reset(game, out, value);
    }
    gt_core_holder_destroy(game, made);
}

GT_FUNCTION(0x089E5D98u, func_089E5D98, Void, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x10u);
    gt_libc_page_heap_heap_lock(game, 0x08CF575Cu);
    func_08969178(game, self, a1 + 0x15Cu);
    gt_libc_page_heap_heap_unlock(game, 0x08CF575Cu);
}

GT_FUNCTION(0x089E5DF0u, func_089E5DF0, Word, (Game &game, u32 a0, u32 a1)) {
    return func_0899AE08(game, a0, a1);
}

GT_FUNCTION(0x089E5DF8u, func_089E5DF8, Word, (Game &game, u32 a0, u32 a1)) {
    return func_0899AE08(game, a0, a1);
}

GT_FUNCTION(0x089E5E00u, func_089E5E00, Word, (Game &game, u32 a0, u32 a1)) {
    return func_0899AE18(game, a0, a1);
}

GT_FUNCTION(0x089E5E08u, func_089E5E08, Word, (Game &game, u32 a0, u32 a1)) {
    return func_0899AE18(game, a0, a1);
}

GT_FUNCTION(0x089E5E10u, func_089E5E10, Void, (Game &game, u32 out, u32 source)) {
    func_0899AE08(game, out, 0x08CF6ED8u);  // a holder that holds nothing
    func_089E5AB0(game, out, source);
}

GT_FUNCTION(0x089E5E50u, func_089E5E50, Void, (Game &game, u32 out, u32 source)) {
    func_0899AE08(game, out, 0x08CF6ED8u);  // a holder that holds nothing
    func_089E5AB0(game, out, source);
}

// --- 0x089E63F0: three calls on a temporary, then two state words -------------------------------------------------------
GT_FUNCTION(0x089E63F0u, func_089E63F0, Void, (Game &game, u32 self, u32 argument_value, u32 third)) {
    Frame frame(game, 0x20u);
    put(game, frame.at(0u), third);  // the first `jal`'s delay slot
    func_08969188(game, frame.at(4u), frame.at(0u));
    func_089E6218(game, self, argument_value, frame.at(4u));
    gt_core_holder_destroy(game, frame.at(4u));
    put(game, self + 0x1D8u, 2u);
    put(game, self + 0x1A4u, word(game, self + 0x19Cu));
}

GT_FUNCTION(0x089E6748u, func_089E6748, Void, (Game &game)) {
    const u32 argument_value = word(game, 0x08D76EA4u + 0x8u);
    func_08BE9B60(game, 0x08D76EA4u, argument_value);
}

GT_FUNCTION(0x089E6798u, func_089E6798, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    const u32 list = func_08C098CC(game);
    func_08BE9B60(game, list, word(game, list + 8u));
    put(game, list + 0x10u, list + 4u);
    put(game, list + 0x14u, 0u);
    put(game, list + 0xCu, list + 4u);
    put(game, list + 8u, 0u);
    return list + 4u;
}

GT_FUNCTION(0x089E67DCu, func_089E67DC, Void, (Game &game)) {
    u32 object;
    {
        Frame frame(game, 0x10u);
        object = func_08C098CC(game);
    }
    func_089E6624(game, object);
}

GT_FUNCTION(0x089E6EECu, func_089E6EEC, Void, (Game &game, u32 self, u32 argument_value)) {
    Frame frame(game, 0x20u);
    const u32 ref = frame.at(0);
    func_08969188(game, ref, 0x08CF6ED8u);
    func_089E6218(game, self, argument_value, ref);
    gt_core_holder_destroy(game, ref);
    const s32 pending = static_cast<s32>(word(game, self + 0x1A4u));
    if (pending >= 0 && word(game, self + 0x19Cu) != static_cast<u32>(pending)) {
        const u32 marked = func_089E6E60(game, self, static_cast<u32>(pending));
        if (marked != 0u) func_089E6D0C(game, self, word(game, self + 0x1A4u), 0u);
        const s32 current = static_cast<s32>(word(game, self + 0x19Cu));
        if (current >= 0)
            func_089E6D0C(game, self, static_cast<u32>(current), word(game, self + 0x150u) & 1u);
        put(game, self + 0x1D8u, 1u);
    }
    put(game, self + 0x1A4u, 0xFFFFFFFFu);
}

// func_089E778C(self, index, flag, entry): with the lock 0x08CF575C held, the (negative) index bounds and the current
// entry's +0xC compared with *entry decide the early unlock; otherwise the lock is dropped, a temporary object in the
// frame (func_08969178) is filled from entry (func_089BA6CC with self+0xE8, func_089687D8, func_08968850), its +0x60
// gets bit 3, func_089BAA60(flag) runs, and the temporary is destroyed. A ledger in the frame is built by
// func_08969188(ledger, 0x08CF6ED8); the lock is taken again, the entry's value is assigned through func_08A5BAD8,
// self+0x1D8 is set to 1 when index equals self+0x19C, the lock is dropped, the ledger is adjusted
// (func_089BA4D8(flag), func_089BA6CC(ledger, 0)) and destroyed. v0/v1 are the last call's.
GT_FUNCTION(0x089E778Cu, func_089E778C, Void, (Game &game, u32 self, u32 index, u32 flag, u32 entry)) {
    Frame frame(game, 0x30u);
    const u32 lock = 0x08CF575Cu;
    gt_libc_page_heap_heap_lock(game, lock);
    if (signed_of(index) < 0) {
        gt_libc_page_heap_heap_unlock(game, lock);
        return;
    }
    if (!(signed_of(index) < signed_of(func_089E6B00(game, self)))) {
        gt_libc_page_heap_heap_unlock(game, lock);
        return;
    }
    const u32 slot = func_089E5814(game, self, index);
    if (word(game, entry) == word(game, slot + 0xCu)) {
        gt_libc_page_heap_heap_unlock(game, lock);
        return;
    }
    gt_libc_page_heap_heap_unlock(game, lock);
    if (word(game, entry) != 0u) {
        func_08969178(game, frame.at(4u), entry);
        u32 temporary = word(game, frame.at(4u));
        if (temporary == 0u) gt_core_null_object_check(game);
        func_089BA6CC(game, temporary, self + 0xE8u);
        temporary = word(game, frame.at(4u));
        if (temporary == 0u) gt_core_null_object_check(game);
        u32 value = func_089E6E60(game, self, index);
        func_089687D8(game, temporary, value);
        temporary = word(game, frame.at(4u));
        if (temporary == 0u) gt_core_null_object_check(game);
        value = func_089E6C80(game, self, index);
        func_08968850(game, temporary, value);
        temporary = word(game, frame.at(4u));
        if (temporary == 0u) gt_core_null_object_check(game);
        put(game, temporary + 0x60u, word(game, temporary + 0x60u) | 8u);
        if (flag != 0u) {
            temporary = word(game, frame.at(4u));
            if (temporary == 0u) gt_core_null_object_check(game);
            func_089BAA60(game, temporary, flag);
        }
        gt_core_holder_destroy(game, frame.at(4u));
    }
    func_08969188(game, frame.at(0u), 0x08CF6ED8u);
    gt_libc_page_heap_heap_lock(game, lock);
    u32 current = func_089E5814(game, self, index);
    if (frame.at(0u) != current + 0xCu) gt_core_holder_reset(game, frame.at(0u), word(game, current + 0xCu));
    current = func_089E5814(game, self, index);
    const u32 target = current + 0xCu;
    if (entry != target) gt_core_holder_reset(game, target, word(game, entry));
    if (index == word(game, self + 0x19Cu)) put(game, self + 0x1D8u, 1u);
    gt_libc_page_heap_heap_unlock(game, lock);
    u32 ledger = word(game, frame.at(0u));
    if (ledger != 0u) {
        if (flag != 0u) {
            func_089BA4D8(game, ledger, flag);
            ledger = word(game, frame.at(0u));
        }
        if (ledger == 0u) gt_core_null_object_check(game);
        func_089BA6CC(game, ledger, 0u);
    }
    gt_core_holder_destroy(game, frame.at(0u));
}

// func_089E7C4C(this, i): under the lock 0x08CF575C: the selection +0x19C takes i (clamped to the count func_089E6B00(this): negative -> 0 when the count
// is positive, i >= count -> count - 1), +0x1D8 = 1, and func_089E6D0C(this, selection, flag +0x150 & 1) runs when the selection is valid and +0x1A4 isn't.
GT_FUNCTION(0x089E7C4Cu, func_089E7C4C, Void, (Game &game, u32 self, u32 index)) {
    constexpr u32 kLock = 0x08CF575Cu;
    {
        Frame frame(game, 0x10u);
        (void)gt_libc_page_heap_heap_lock(game, kLock);
        const u32 before = word(game, self + 412u);
        if (static_cast<s32>(before) >= 0 && static_cast<s32>(word(game, self + 420u)) < 0)
            (void)func_089E6D0C(game, self, before, 0u);
        put(game, self + 412u, index);
        if (static_cast<s32>(index) >= 0) {
            const u32 count = func_089E6B00(game, self);
            if (!(static_cast<s32>(index) < static_cast<s32>(count))) put(game, self + 412u, count - 1u);
        } else {
            const u32 count = func_089E6B00(game, self);
            if (static_cast<s32>(count) > 0) put(game, self + 412u, 0u);
        }
        const u32 selection = word(game, self + 412u);
        put(game, self + 472u, 1u);
        if (static_cast<s32>(selection) >= 0 && static_cast<s32>(word(game, self + 420u)) < 0)
            (void)func_089E6D0C(game, self, selection, word(game, self + 336u) & 1u);
    }
    gt_libc_page_heap_heap_unlock(game, kLock);
}

} // namespace gt::game
