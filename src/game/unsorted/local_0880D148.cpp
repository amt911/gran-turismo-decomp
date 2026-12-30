// Functions that share the helpers of this file.
#include "gt/globals/08CB9.hpp"
#include "gt/globals/08CC7.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/089A.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/0897.hpp"
#include "gt/types/08A2.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0880.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A2.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

s32 trunc_w_s(float value) {
    if (value < -2147483648.0f) return static_cast<s32>(0x80000000u);  // Allegrex saturates both ways
    if (!(value < 2147483648.0f)) return 0x7FFFFFFF;
    return static_cast<s32>(value);
}

void release_cell(Game &game, u32 data, u32 flag, u32 empty, u32 dispose) {
      // the delay slot of the compare
    if (data - 0xCu == empty) return;
    const u32 references = exchange_and_add(game, data - 4u, 0xFFFFFFFFu);
      // the delay slot of the branch
    if (signed_of(references) <= 0) call_address(game, dispose, {data - 0xCu, flag});
}

// 0x08A5E164 / 0x08A5E1FC(self, target, hole, holder): adds (or subtracts, 0x08A5E1FC) the 64-bit word at holder->+0's
// virtual slot 0x50 to self's 64-bit [s0 = +0x18, s1 = +0x1C], and adhoc_new_long_object makes the temporary at frame +0 from
// the two halves (its a1 passed on), which the target receives. A null holder is reported as 0x08CB0080.
u32 value_add_sub(Game &game, u32 self, u32 target, u32 holder, bool subtract) {
    GT_FRAME(0x30u);
    const u32 low = word(game, self + 0x18u);
    const u32 high = word(game, self + 0x1Cu);
    const u32 object = word(game, holder);
    if (object == 0u) gt_core_null_object_check(game);
    const GuestResult addend = call_virtual(game, object, 0x50u, {object});
    u32 sum_low;
    u32 sum_high;
    if (subtract) {
        sum_low = low - addend.v0;
        sum_high = high - addend.v1 - (sum_low > low ? 1u : 0u);
    } else {
        sum_low = low + addend.v0;
        sum_high = high + addend.v1 + (sum_low < low ? 1u : 0u);
    }
    adhoc_new_long_object(game, frame.at(0u), addend.a1, sum_low, sum_high);
    {
        u32 temporary = frame.at(0u);
        if (target != temporary) gt_core_holder_reset(game, target, word(game, temporary));
        return gt_core_holder_destroy(game, temporary);
    }
}

} // namespace

GT_FUNCTION(0x0880D148u, Class_08CBCD10_find_value_by_path, Word, (Game &game, Ptr<Object_0880B5D8> self, Ptr<u8> text)) {
    constexpr u32 kEmptyStringRep = &g_empty_string_sentinel;
    constexpr u32 kStringRepDestroy = 0x08B8542Cu;
    GT_FRAME(0x20u);
    GT_LOCAL(Object_089A33F0_1, local_4, 4u);
    const Ptr<Object_0880BEB0_1> target = self->target;
    const u32 offset = *text == 0x2Fu ? 1u : 0u;
    String_from_text(game, pointer_cast<Object_08B85EB8>(&local_4), address_of(text[offset]), frame.at(1u));
    const u32 result = find_value_locally_or_shared(game, target, &local_4);
    release_cell(game, local_4.key, frame.at(0u), kEmptyStringRep, kStringRepDestroy);
    return result;
}

GT_FUNCTION(0x0880D1E0u, Class_08CBCD10_has_key_by_path, Word, (Game &game, Ptr<Object_0880B5D8> self, Ptr<u8> text)) {
    constexpr u32 kEmptyStringRep = &g_empty_string_sentinel;
    constexpr u32 kStringRepDestroy = 0x08B8542Cu;
    GT_FRAME(0x20u);
    GT_LOCAL(Object_089A32C4_1, local_4, 4u);
    const Ptr<Object_0880BEB0_1> target = self->target;
    const u32 offset = *text == 0x2Fu ? 1u : 0u;
    String_from_text(game, pointer_cast<Object_08B85EB8>(&local_4), address_of(text[offset]), frame.at(1u));
    const u32 result = has_key_locally_or_shared(game, target, &local_4);
    release_cell(game, local_4.string_rep, frame.at(0u), kEmptyStringRep, kStringRepDestroy);
    return result;
}

// 0x089FD040(self): destructor. Stores the vtables 0x08CC7808 at +0 and 0x08CC79A4 at +0x38, destroys self + 0x68,
// releases the string at self->+0x64 (0x08D74FD0 / String_free_block), runs mNode_destroy_2(self) and frees self (0x6C bytes).
GT_FUNCTION(0x089FD040u, mExternalNode_destroy_and_free, Void, (Game &game, Ptr<Object_08808D54> self)) {
    constexpr u32 kEmptyStringRep = &g_empty_string_sentinel;
    constexpr u32 kStringRepDestroy = 0x08B8542Cu;
    GT_FRAME(0x20u);
    self->method_table = pointer_cast<Object_0880FA20_table>(methods_of_mExternalNode);
    put(game, self + 0x38u, methods_08CC79A4);
    gt_core_holder_destroy(game, self + 0x68u);
    release_cell(game, word(game, self + 0x64u), frame.at(0u), kEmptyStringRep, kStringRepDestroy);
    mNode_destroy_2(game, pointer_cast<mNode>(self));
    free_memory(game, self);
}

// 0x08A028F4(self): destructor. Stores the vtables 0x08CB9A00 at +0 and 0x08CB9C58 at +0x38, destroys self + 0x10C
// and self + 0x108, releases the string at self->+0x104 (0x08D74FD0 / String_free_block), runs Class_08CCEF10_destroy(self + 0xE8)
// and mWidget_destroy_2(self).
GT_FUNCTION(0x08A028F4u, mComposite_destroy, Word, (Game &game, Ptr<mComposite> self)) {
    constexpr u32 kEmptyStringRep = &g_empty_string_sentinel;
    constexpr u32 kStringRepDestroy = 0x08B8542Cu;
    GT_FRAME(0x20u);
    self->method_table = methods_of_mComposite;
    self->secondary_method_table = methods_08CB9C58;
    gt_core_holder_destroy(game, self + 0x10Cu);
    gt_core_holder_destroy(game, address_of(self->lookup_table));
    release_cell(game, self->mask_path, frame.at(0u), kEmptyStringRep, kStringRepDestroy);
    Class_08CCEF10_destroy(game, address_of(self->fE8));
    return mWidget_destroy_2(game, pointer_cast<mWidget>(self));
}

// 0x08A238A8(self): for each of the two objects at self + 0x5C and self + 0x60, when present: set_voice_volume(f12 =
// self->+0x74 for the first, +0x80 for the second), set_voice_pan(f12, f13 = +0x7C / +0x84, +0x88) and
// set_voice_loop_count_or_length(self->+0x70 truncated to its float bits); the second one's last call is a tail jump.
GT_FUNCTION(0x08A238A8u, apply_voice_settings, Void, (Game &game, Ptr<Object_08A23838> self)) {
    {
        GT_FRAME(0x10u);
        u32 object = self->first_voice_handle;
        if (object != 0u) {
            set_voice_volume(game, object, float_at(game, self + 0x74u));
            object = self->first_voice_handle;
            set_voice_pan(game, object, float_at(game, self + 0x78u), float_at(game, self + 0x7Cu));
            object = self->first_voice_handle;
            set_voice_loop_count_or_length(game, object, static_cast<u32>(trunc_w_s(float_at(game, self + 0x70u))));
        }
        object = self->second_voice_handle;
        if (object == 0u) {
            return;
        }
        set_voice_volume(game, object, float_at(game, self + 0x80u));
        object = self->second_voice_handle;
        set_voice_pan(game, object, float_at(game, self + 0x84u), float_at(game, self + 0x88u));
    }
    set_voice_loop_count_or_length(game, self->second_voice_handle, static_cast<u32>(trunc_w_s(float_at(game, self + 0x70u))));
}

GT_FUNCTION(0x08A5E164u, add_holder_value_to_target, Word, (Game &game, Ptr<Object_08A5E164> self, u32 target, u32, u32 holder)) {
    return value_add_sub(game, self, target, holder, false);
}

GT_FUNCTION(0x08A5E1FCu, subtract_holder_value_from_target, Word, (Game &game, Ptr<Object_08A5E164> self, u32 target, u32, u32 holder)) {
    return value_add_sub(game, self, target, holder, true);
}

} // namespace gt::game
