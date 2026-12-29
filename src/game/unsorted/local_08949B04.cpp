// Functions that share the helpers of this file.
#include "gt/globals/08C91.hpp"
#include "gt/globals/08CD7.hpp"
#include "gt/globals/08CDE.hpp"
#include "gt/globals/08D77.hpp"
#include "gt/types/0894.hpp"
#include "gt/types/08AF.hpp"
#include "gt/types/08B8.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0894.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Ramp over the record at 0x08CDE508: with its flag byte (+0x102) clear answers 1.0; otherwise, for the input (sign folded),
// answers k + value * (1 - k) / m inside the interval m, where k = byte(+0x104) * 0.01 and m = byte(+0x106) * 0.2778, else 1.0.
GT_FUNCTION(0x08949B04u, func_08949B04, Float, (Game &game, u32 base, float value)) {
    const Ptr<Object_08949B04_record> record = base + &g_08CDE508;
    if (record->f102 == 0u) return 1.0f;
    const float k = static_cast<float>(record->f104) * float_of(0x3C23D70Au);
    const float m = static_cast<float>(record->f106) * float_of(0x3E8E38E4u);
    const float rest = 1.0f - k;
    if (value < 0.0f) value = -value;
    if (value < m) return k + (value * rest) / m;
    return 1.0f;
}

// Clamps `amount` to +-0x80 and scales the entry from func_08ADDCD4 via func_08ADFC5C into func_08AE0EB0; 0x80 when absent.
GT_FUNCTION(0x08AE0FCCu, func_08AE0FCC, Word, (Game &game, u32 index, u32 amount, u32, u32, u32, u32, u32, u32, float value)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08ADDF88> entry = func_08ADDCD4(game, static_cast<s32>(index), text_08C912E8);
    if (entry == 0u) return 0x80u;
    const s32 signed_amount = static_cast<s32>(amount);
    const s32 step = signed_amount < -0x80 ? -0x80 : std::min(signed_amount, 0x80);
    const u32 level = func_08ADFC5C(game, static_cast<u32>(step));
    return func_08AE0EB0(game, entry, static_cast<s32>(level), 0u, value);
}

// Base constructor func_08AFB4E8(self), sets the vtable at +0 and clears +0xD4, then tail-calls func_08AFAF44 with the same arguments.
GT_FUNCTION(0x08AFB5B4u, func_08AFB5B4, Word, (Game &game, Ptr<Object_08AFA874> self, u32 first, u32 second, u32 third, u32 arg4, u32 arg5, u32 arg6)) {
    GT_FRAME(0x20u);
    func_08AFB4E8(game, pointer_cast<Object_08AFA5C0>(self));
    self->f0 = methods_08CD78A0;
    self->f2C.f20.f88 = 0u;
    frame.close();
    return func_08AFAF44(game, self, first, second, third, arg4, arg5, arg6);
}

// Calls func_08B77954 with `value`, clearing the error word first; on -1 with an error word set, stores it through `out`.
GT_FUNCTION(0x08B805F8u, func_08B805F8, Word, (Game &game, Ptr<Object_08B805F8> out, u32 value)) {
    GT_FRAME(0x10u);
    g_08D774A8 = 0u;
    const u32 result = func_08B77954(game, value);
    if (result == 0xFFFFFFFFu) {
        const u32 error = g_08D774A8;
        if (error != 0u) out->f0 = error;
    }
    return result;
}

} // namespace gt::game
