// Functions that share the helpers of this file.
#include "gt/globals/08CCA.hpp"
#include "gt/types/089A.hpp"
#include "gt/types/08A5.hpp"
#include "gt/types/08A8.hpp"
#include "gt/types/08B5.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// Constructs the object at self: runs mWidgetEvent_construct, installs the vtable 0x08CCA250 and stores the float pair at +0x24 / +0x28.
u32 construct_float_pair(Game &game, u32 self, u32 arg, u32 value, float x, float y) {
    {
        GT_FRAME(0x20u);
        mWidgetEvent_construct(game, self, arg, value);
    }
    constexpr u32 table = methods_of_mMotionEvent;
    put_float(game, self + 0x28u, y);
    put(game, self, table);
    put_float(game, self + 0x24u, x);
    return table;
}

// Builds a temporary object on the stack with `build`, assigns it to self and destroys the temporary. Returns self.
template <typename Build>
u32 assign_built(Game &game, u32 self, Build build) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    build(address_of(local_0));
    Holder_copy_3(game, self, &local_0);
    gt_core_holder_destroy(game, &local_0);
    return self;
}

} // namespace

// Adds the 64-bit result of convert_float_to_uint64(seconds * 60) to the 64-bit counter at self+0x108 (low) / +0x10C (high).
GT_FUNCTION(0x089A8920u, add_seconds_as_ticks, Void, (Game &game, Ptr<Object_089A8920> self, float seconds)) {
    const float scaled = psp_mul(seconds, 60.0f);
    u64 amount = 0u;
    {
        GT_FRAME(0x10u);
        amount = convert_float_to_uint64(game, scaled);
    }
    const u32 low = self->ticks_low;
    const u32 high = self->ticks_high;
    const u32 sum = low + static_cast<u32>(amount);
    const u32 carry = sum < low ? 1u : 0u;
    self->ticks_low = sum;
    self->ticks_high = high + static_cast<u32>(amount >> 32) + carry;
}

// Constructor with a float pair (x at +0x24, y at +0x28) and vtable 0x08CCA250; returns the vtable address (left in v0).
GT_FUNCTION(0x089C3634u, construct_float_pair_object, Word, (Game &game, Ptr<Object_08965984> self, u32 arg, u32 value, float x, float y)) {
    return construct_float_pair(game, self, arg, value, x, y);
}

// Constructor with a float pair (x at +0x24, y at +0x28) and vtable 0x08CCA250.
GT_FUNCTION(0x089C3684u, mMotionEvent_construct, Void, (Game &game, Ptr<Object_08965984> self, u32 arg, u32 value, float x, float y)) {
    construct_float_pair(game, self, arg, value, x, y);
}

// Assigns to self a long object built from src and its words at +0x18 / +0x1C. Returns self.
GT_FUNCTION(0x08A5DFD0u, hULong_copy_of_value, Word, (Game &game, Ptr<hULong> self, Ptr<Object_08A5DFD0_1> src)) {
    const u32 low = src->low;
    const u32 high = src->high;
    return assign_built(game, self, [&](u32 temporary) { adhoc_new_long_object(game, temporary, src, low, high); });
}

// Assigns to self an integer object built from the word at src+0x14. Returns self.
GT_FUNCTION(0x08A85BF0u, hInt_copy_of_value, Word, (Game &game, Ptr<hInt> self, Ptr<Object_08A85BF0_1> src)) {
    const u32 value = src->f14;
    return assign_built(game, self, [&](u32 temporary) { adhoc_new_integer_object(game, temporary, value); });
}

} // namespace gt::game
