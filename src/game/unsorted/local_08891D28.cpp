// Functions that share the helpers of this file.
#include "gt/types/0886.hpp"
#include "gt/types/088D.hpp"
#include "gt/types/08A3.hpp"
#include "gt/types/08AA.hpp"
#include "gt/types/08AE.hpp"
#include "gt/types/08B2.hpp"
#include "gt/types/08B4.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/08A3.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// Calls 0x08891C5C on `self` when the low byte of `mode` is 1, else 0x088918F8.
GT_FUNCTION(0x08891D28u, func_08891D28, Void, (Game &game, Ptr<Object_08891014> self, u32 mode)) {
    Frame frame(game, 0x10u);
    if ((mode & 0xFFu) != 1u) func_088918F8(game, self);
    else func_08891C5C(game, self);
}

// Sets bits 0..count of the byte at self->0x130 + 0xE, one at a time (only the low five bits of the index shift).
GT_FUNCTION(0x088DC784u, func_088DC784, Void, (Game &game, Ptr<Object_08865F04_2> self, u32 count)) {
    const s32 last = signed_of(count);
    if (last < 0) return;
    for (s32 bit = 0; bit <= last; ++bit) {
        const Ptr<Object_088DC180> holder = word(game, self + 0x130u);
        const u32 mask = (1u << (static_cast<u32>(bit) & 31u)) | u8_at(game, holder + 0xEu);
        put8(game, holder + 0xEu, mask);
    }
}

// Returns `value` itself when it is below -limit; otherwise a negative value becomes -limit and one below limit becomes limit.
GT_FUNCTION(0x088F77ACu, func_088F77AC, Float, (Game &, float value, float limit)) {
    const float lowest = -limit;
    if (value < lowest) return value;
    if (value < 0.0f) return lowest;
    if (value < limit) return limit;
    return value;
}

// Runs 0x08A3A480 on the object held at self+0x1C with `amount`, after the null-object report when it is null.
GT_FUNCTION(0x08A35040u, func_08A35040, Void, (Game &game, Ptr<Object_08A35040> self, float amount)) {
    Frame frame(game, 0x20u);
    const Ptr<Object_08A3A480> member = self->f1C;
    if (member == 0u) gt_core_null_object_check(game);
    frame.close();
    func_08A3A480(game, member, amount);
}

// Calls 0x08C31394(object at self+4, value), after the null-object report when that object is null.
GT_FUNCTION(0x08AA9070u, func_08AA9070, Void, (Game &game, Ptr<Object_08AA9070> self, float value)) {
    Frame frame(game, 0x20u);
    const Ptr<Object_08A71B00> object = self->f4;
    if (object == 0u) gt_core_null_object_check(game);
    frame.close();
    func_08C31394(game, object, value);
}

// printf-style: formats `format` with the other arguments into a 0x100-byte stack buffer and prints it through 0x08ADBD84.
GT_FUNCTION(0x08ADBE50u, func_08ADBE50, Word, (Game &game, u32 format, u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g)) {
    Frame frame(game, 0x130u);
    const u32 values[] = {a, b, c, d, e, f, g};
    u32 offset = 0x114u;
    for (const u32 value : values) {
        put(game, frame.at(offset), value);
        offset += 4u;
    }
    gt_libc_vsprintf(game, frame.at(0u), format, frame.at(0x114u));
    return func_08ADBD84(game, frame.at(0u));
}

// Calls 0x08AE740C on the entry at self+0x1C, reloaded each time, until it is null or its word +8 is negative.
// Returns 1 in the low word when the negative word stopped it; the high word is 0.
GT_FUNCTION(0x08AE74F4u, func_08AE74F4, DoubleWord, (Game &game, Ptr<Object_08AE74F4> self)) {
    Frame frame(game, 0x10u);
    const Ptr<Object_08AE74F4_list> list = address_of(self->f18);
    while (true) {
        const Ptr<Object_08AE740C> entry = list->f4;
        if (signed_of(entry->f8) < 0) return pair(1u, 0u);
        if (entry == 0u) return pair(0u, 0u);
        func_08AE740C(game, entry);
    }
}

// Stores `value` at object+0x38 while holding the lock at object+4; returns what the unlock returns.
GT_FUNCTION(0x08B23EF4u, func_08B23EF4, Word, (Game &game, Ptr<Object_08B23EF4> object, u32 value)) {
    Frame frame(game, 0x10u);
    gt_libc_page_heap_heap_lock(game, object + 4u);
    object->f38 = value;
    frame.close();
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, object + 4u));
}

// Passes the 64-bit result of 0x08B2E05C minus the object's 64-bit field at +0x4890 to 0x08B6F518 with 1000.
GT_FUNCTION(0x08B46270u, func_08B46270, DoubleWord, (Game &game, Ptr<Object_08B46270> object)) {
    Frame frame(game, 0x10u);
    const u64 now = func_08B2E05C(game);
    const u32 low = object->f4890;
    const u32 high = object->f4894;
    const u64 difference = now - pair(low, high);
    return func_08B6F518(game, static_cast<u32>(difference), static_cast<u32>(difference >> 32), 1000u, 0u);
}

// Each non-null pointer receives the halfword +0x130 / +0x132 / +0x134 / +0x136 of the state (sign-extended).
GT_FUNCTION(0x08B551D0u, func_08B551D0, Void, (Game &game, u32 first, u32 second, u32 third, u32 fourth)) {
    const u32 outputs[] = {first, second, third, fourth};
    Ptr<s16> source = 0x08D6CF30u;
    for (const u32 out : outputs) {
        if (out != 0u) put(game, out, static_cast<u32>(*source));
        ++source;
    }
}

} // namespace gt::game
