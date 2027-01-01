// Structured rewrites of functions from 08A57CB0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CD1.hpp"
#include "gt/globals/08CD2.hpp"
#include "gt/globals/08CD4.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08A9.hpp"
#include "gt/types/08A5.hpp"
#include "gt/types/08C1.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Variant dispatch (self, -, kind, source): when kind == 1, fetches a target handle into frame+0, asks the object [source] for its
// virtual +0x3C value, builds the pair (target, value) in frame+4, stores it into `self` through 0x08A5BAD8 and destroys both slots.
GT_FUNCTION(0x08A57CB0u, adhoc_init_254118_getElement, Word, (Game &game, u32 self, u32 target_source, u32 kind, Ptr<Object_08A57CB0_3> source)) {
    {
        GT_FRAME(0x30u);
        GT_LOCAL(u32, local_0, 0u);
        if (kind == 1u) {
            GT_LOCAL(u32, slot, 4u);
            stRecord_holder_from_2(game, &local_0, target_source);
            const Ptr<Object_08A56504_1> target = local_0;
            if (target == 0u) gt_core_null_object_check(game);
            const u32 object = source->f0;
            if (object == 0u) gt_core_null_object_check(game);
            const u32 value = call_virtual(game, object, 0x3Cu, {object}).v0;
            get_element(game, pointer_cast<Object_08A54104_1>(&slot), target, value);
            if (self != address_of(slot)) gt_core_holder_reset(game, self, slot);
            gt_core_holder_destroy(game, &slot);
            return gt_core_holder_destroy(game, &local_0);
        }
    }
    return 1u;
}

// Stores the object [replacement] into the holder `source`: the slot is at source+0x1C or, when empty, at [word(source+0x18)+0xC];
// the incoming object is retained, the previous one released and the slot overwritten. v0 is the incoming object.
GT_FUNCTION(0x08A58E68u, stObject_set_value, Word, (Game &game, Ptr<stObject>, Ptr<Object_08A58E68_1> source, Ptr<Object_08A58E68_2> replacement)) {
    u32 result = 0u;
    Ptr<Object_08A58E68_object> object = source->f1C;
    {
        GT_FRAME(0x10u);
        if (object == 0u) {
            const Ptr<Object_08A58E68_holder> holder = source->holder;
            if (holder == 0u) gt_core_null_object_check(game);
            object = holder->fC;
        }
        const u32 incoming = replacement->f0;
        const u32 previous = object->f0;
        result = incoming;
        if (incoming != 0u) result = gt_core_object_retain(game, incoming);
        if (previous != 0u) result = gt_core_object_release(game, previous);
        object->f0 = incoming;
    }
    return result;
}

// Allocates a 0x14-byte object with 0x08B62344, installs vtable 0x08CD22B8, constructs the members at +4 and +8 (the second with
// the argument passed in a frame slot) and clears +0xC and +0x10. Returns the new object.
GT_FUNCTION(0x08A5A764u, stArray_construct_object_with_size_argument, Word, (Game &game, Ptr<stArray>, u32 size_arg)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08C1E594> object = static_cast<u32>(operator_new(game, 0x14u));
    object->method_table = methods_08CD1F30;
    Holder_make_empty(game, object + 4u);
    object->method_table = methods_08CD22B8;
    put(game, frame.at(0u), size_arg);
    Holder_copy_2(game, object + 8u, frame.at(0u));
    put8(game, object + 0xCu, 0u);
    put(game, object + 0x10u, 0u);
    return object;
}

// Varargs register-save prologue: spills the seven words after the first into the caller's frame slots sp+4..sp+0x1C.
GT_FUNCTION(0x08A5BD0Cu, spill_variadic_arguments, Void, (Game &game, u32, u32 first, u32 second, u32 third, u32 fourth, u32 fifth, u32 sixth, u32 seventh)) {
    GT_SHARED_FRAME(0x20u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    GT_LOCAL(u32, local_10, 0x10u);
    GT_LOCAL(u32, local_14, 0x14u);
    GT_LOCAL(u32, local_18, 0x18u);
    GT_LOCAL(u32, local_1C, 0x1Cu);
    local_4 = first;
    local_8 = second;
    local_C = third;
    local_10 = fourth;
    local_14 = fifth;
    local_18 = sixth;
    local_1C = seventh;
}

// Varargs register-save prologue: spills the six words after the first two into the caller's frame slots sp+8..sp+0x1C.
GT_FUNCTION(0x08A5BD34u, spill_variadic_arguments_2, Void, (Game &game, u32, u32, u32 second, u32 third, u32 fourth, u32 fifth, u32 sixth, u32 seventh)) {
    GT_SHARED_FRAME(0x20u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    GT_LOCAL(u32, local_10, 0x10u);
    GT_LOCAL(u32, local_14, 0x14u);
    GT_LOCAL(u32, local_18, 0x18u);
    GT_LOCAL(u32, local_1C, 0x1Cu);
    local_8 = second;
    local_C = third;
    local_10 = fourth;
    local_14 = fifth;
    local_18 = sixth;
    local_1C = seventh;
}

// Constructor (self, value, ...): stores the variadic words in the frame, runs the base constructor 0x08A5CB28, sets the
// vtable 0x08D74FDC and builds the frame block with 0x08A9E138, 0x08A9E20C and 0x08A9E848. Returns self.
GT_FUNCTION(0x08A5CCA8u, construct_with_format_args, Word, (Game &game, Ptr<u32> self, u32 value, u32 second, u32 third, u32 fourth, u32 fifth, u32 sixth, u32 seventh)) {
    GT_SHARED_FRAME(0x60u);
    GT_LOCAL(u32, sp, 0u);
    GT_LOCAL(u32[6], args, 0x48u);
    GT_LOCAL(Object_08A9E0F4, block, 4u);
    args[0] = second;
    args[1] = third;
    args[2] = fourth;
    args[3] = fifth;
    args[4] = sixth;
    args[5] = seventh;
    get_current_thread_object(game);
    *self = pointer_cast<u32>(&g_empty_string_table);
    Class_08CD48E0_construct_2(game, &block, self);
    sp = address_of(args[0]);
    func_08A9E20C(game, pointer_cast<Object_08A9E20C>(&block), value, address_of(args[0]));
    block.method_table = methods_08CD48E0;
    func_08A9E848(game, &block.method_table);
    return self;
}

// Converts the 64-bit integer at record+0x18/+0x1C to a float: when 0x08B6EE4C(low, high, 0, 0) is positive it converts directly
// with 0x08B6EF68, otherwise it halves the value keeping the low bit as a sticky bit, converts and doubles the float. Result in f0.
GT_FUNCTION(0x08A5D950u, hULong_to_float, Float, (Game &game, Ptr<hULong> record)) {
    const Ptr<u32> low = record->low_word;
    const u32 high = record->high_word;
    GT_FRAME(0x10u);
    const s32 sign = signed_of(compare_signed_int64(game, low, high, 0u, 0u));
    if (sign > 0) {
        return convert_int64_to_float(game, low, high);
    } else {
        const u32 shifted_low = (low >> 1u) | (high << 31u);
        const u32 shifted_high = high >> 1u;
        const float half = convert_int64_to_float(game, (low & 1u) | shifted_low, shifted_high);
        return half + half;
    }
}

} // namespace gt::game
