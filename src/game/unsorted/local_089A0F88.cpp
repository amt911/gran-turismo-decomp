// Functions that share the helpers of this file.
#include "gt/functions/089A.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// mScalarInterpolator_start_value(out, arg, mode, third) and mScalarInterpolator_end_value (the same with other callees: getter / setter): a float property of the object o that mScalarInterpolator_holder_from_2(holder, arg, ...) fills in (a null o: gt_core_null_object_check(D_08CA4AE0) first).
// Mode 0 (getter): value = getter(o, 0) (a float in f0), assign_float_value(result, value) builds the result holder at sp+8, which gt_core_holder_reset(out, [sp+8]) copies to `out` unless it is `out`; both holders are destroyed (gt_core_holder_destroy).
// Mode 1 (setter): value = func_08B8C5D4(third) (a float), o is looked up with holder sp, setter(o, value) runs and the holder is destroyed. Any other mode: v0 = 1 and nothing else. f20 is saved and holds the value in mode 1.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): only the setter was compared (mScalarInterpolator_start_value on the garage route, mScalarInterpolator_end_value on the buy route, one case each): the getter (mode 0, 0x089A0FB0-0x089A1010 and 0x089A10AC-0x089A110C), the other modes (v0 = 1, 0x089A1018 and 0x089A1114) and the null-object assertion of the setter (0x089A1048 and 0x089A1144) are read from the asm only.
u32 float_property(Game &game, u32 out, u32 arg, u32 mode, u32 third, u32 getter, u32 setter) {
    GT_FRAME(0x30u);
    if (mode == 0u) {
        GT_LOCAL(u32, holder, 4u);
        mScalarInterpolator_holder_from_2(game, address_of(holder), arg);
        const u32 object = holder;
        if (object == 0u) {
            gt_core_null_object_check(game);
        }
        const float value = call_address(game, getter, {object, 0u}).f0;
        GT_LOCAL(u32, result, 8u);
        assign_float_value(game, address_of(result), value);
          // the delay slot of the compare: it runs on both paths
        if (out != address_of(result)) (void)gt_core_holder_reset(game, out, result);
        gt_core_holder_destroy(game, &result);
        return gt_core_holder_destroy(game, &holder);
    }
    if (mode != 1u) return 1u;
    const float value = func_08B8C5D4(game, third);
    GT_LOCAL(u32, holder, 0u);
    mScalarInterpolator_holder_from_2(game, address_of(holder), arg);
    const u32 object = holder;
      // the delay slot of the test: it runs on both paths
    if (object == 0u) {
        gt_core_null_object_check(game);
    }
    call_address(game, setter, {object}, {value});
    return gt_core_holder_destroy(game, &holder);
}

} // namespace

GT_FUNCTION(0x089A0F88u, mScalarInterpolator_start_value, Word, (Game &game, u32 out, u32 arg, u32 mode, u32 third)) {
    return float_property(game, out, arg, mode, third, 0x089A0B98u, 0x089A0A40u);
}

GT_FUNCTION(0x089A1084u, mScalarInterpolator_end_value, Word, (Game &game, u32 out, u32 arg, u32 mode, u32 third)) {
    return float_property(game, out, arg, mode, third, 0x089A0BB4u, 0x089A0AB4u);
}

} // namespace gt::game
