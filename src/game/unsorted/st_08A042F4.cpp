// Structured rewrites of functions from 08A042F4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CBC.hpp"
#include "gt/globals/08CC6.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/types/089E.hpp"
#include "gt/types/08A0.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A042F4 {

using namespace gt::game::structured;

namespace {

// Element `index` of the 96-byte element table at object+0xA8, where index is the word at +0xA4; with the byte at +0x8C set it
// counts from the end of the virtual +0x1C8 count instead.
static u32 current_element_577(Runtime &rt, AllegrexContext &ctx, u32 object) {
    GuestFrame frame(ctx, 0x10u);
    u32 index;
    if (u8_at(rt, object + 0x8Cu) != 0u) {
        const u32 count = call_virtual(rt, ctx, object, 0x1C8u, {object});
        index = count - word(rt, object + 0xA4u) - 1u;
    } else {
        index = word(rt, object + 0xA4u);
    }
    return word(rt, object + 0xA8u) + index * 96u;
}

} // namespace

} // namespace st_08A042F4
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08A042F4;

// Unless `target` is null or 0x089660E8 answers non-zero for it (result 0), runs the virtual `slot` of `target` as a tail
// call with (target, a1, a0).
static u32 forward_to_target_577(Game &game, u32 self, u32 source, u32 target, u32 slot) {
    u32 function;
    {
        GT_FRAME(0x10u);
        if (target == 0u || mWidget_get_insensitive(game, target) != 0u) {
            return 0u;
        }
        function = word(game, word(game, target) + slot);
    }
    return call_pointer(game, function, {target, source, self}).v0;
}

// Allocates 0x40 bytes, constructs an object there from `source`, and hands a pointer to that pointer to 0x08A76AB4 with `out`.
GT_FUNCTION(0x08A042F4u, mColorObject_new_object_for_2, Void, (Game &game, Ptr<u32> out, Ptr<Object_08A03BB8_1> source)) {
    GT_FRAME(0x20u);
    const Ptr<mColorObject> object = allocate_memory(game, 0x40u, 4u);
    mColorObject_construct_2(game, object, source);
    put(game, frame.at(0u), object);
    Holder_copy(game, out, frame.at(0u));
}

// Address of the field at +0x40 of the current 96-byte element of `object`.
GT_FUNCTION(0x08A04F44u, get_current_second_color, Word, (Game &game, Ptr<mColorInterpolator> object)) {
    return current_element_577(game.rt, game.ctx, object) + 0x40u;
}

// Calls 0x089D8A60 on `out` with the data at 0x08CF6ED8, then goes on to 0x08A05058(out, source).
GT_FUNCTION(0x08A05104u, mColorInterpolator_holder_from, Void, (Game &game, u32 out, u32 source)) {
    {
        GT_FRAME(0x10u);
        func_089D8A60(game, out, &g_empty_holder);
    }
    mColorInterpolator_take_or_empty(game, out, source);
}

// Address of the field at +0x20 of the current 96-byte element of `object`.
GT_FUNCTION(0x08A051A4u, get_current_first_color, Word, (Game &game, Ptr<mColorInterpolator> object)) {
    return current_element_577(game.rt, game.ctx, object) + 0x20u;
}

// Runs the virtual +0x1B8 of `object` with -1 as its argument.
GT_FUNCTION(0x08A06E9Cu, func_08A06E9C, Word, (Game &game, Ptr<mColorFace> object)) {
    const Ptr<Object_08A06E9C_vtable> vtable = object->method_table;
    low_word_before(game, vtable);
    return call_address(game, vtable->method, {object, 0xFFFFFFFFu}).v0;
}

// Destructor of `object`: resets its vtables, destroys the member at +0x10C, frees the buffers of the vectors at +0x100,
// +0xF4 and +0xE8, then runs 0x0896BC0C on the object.
GT_FUNCTION(0x08A08A38u, mColorFace_destroy, Word, (Game &game, Ptr<Object_089E1F4C> object)) {
    GT_FRAME(0x20u);
    object->method_table = methods_of_mColorFace;
    object->second_method_table = methods_08CBC4C0;
    destroy_range_and_free(game, address_of(object->face_color));

    destroy_element_range_2(game, object->f100.f0, object->f100.f4);
    const u32 buffer = object->f100.f0;
    if (buffer != 0u) gt_libc_free(game, buffer);

    func_08BEEA84(game, object->fF4.begin, object->fF4.end);
    const u32 second = object->fF4.begin;
    if (second != 0u) free_memory(game, second);

    func_08BEEA84(game, object->fE8.begin, object->fE8.end);
    const u32 first = object->fE8.begin;
    if (first != 0u) free_memory(game, first);

    return mWidget_destroy_2(game, pointer_cast<mWidget>(object));
}

// Constructor of `object`: base 0x0896BDF8, its vtables, three empty vectors, the member at +0x10C and the default values
// of the blocks from +0x11C to +0x1A0.
GT_FUNCTION(0x08A08D14u, mColorFace_construct, Void, (Game &game, Ptr<Object_089E1F4C> object)) {
    GT_FRAME(0x10u);
    mWidget_construct_2(game, pointer_cast<mWidget>(object));
    object->method_table = methods_of_mColorFace;
    object->second_method_table = methods_08CBC4C0;
    object->fE8.storage_end = 0.0f;
    object->fE8.end = 0u;
    object->fF4.storage_end = 0.0f;
    object->fF4.end = 0u;
    object->fE8.begin = 0u;
    object->fF4.begin = 0u;
    object->f100.f0 = 0u;
    object->f100.f8 = 0u;
    object->f100.f4 = 0u;
    construct_with_default_record_2(game, address_of(object->face_color));

    put(game, object + 0x11Cu, 0u);
    put(game, object + 0x120u, 0u);
    put_float(game, object + 0x130u, 1.0f);
    put(game, object + 0x140u, 0xFFFFFFFFu);
    put_float(game, object + 0x134u, 1.0f);
    put_float(game, object + 0x138u, 1.0f);
    put(game, object + 0x13Cu, 0u);
    object->f150 = 0u;
    object->f154 = 0u;
    object->f158 = 0u;
    object->umbra_color = 0.5f;
    object->f168 = 0.5f;
    object->f16C = 1.0f;
    object->f170 = 0xFFFFFFFFu;
    object->f164 = 0.5f;
    object->penumbra_color = 0u;
    object->f190 = 0xFFFFFFFFu;
    object->f184 = 0u;
    object->f188 = 0u;
    object->f18C = 0u;
    const u32 flags = object->mode_flags & ~0xFFu;
    object->mode_flags = flags;
}

// Forwards (a0, a1) to the virtual +0x1F8 of the object in a2, as (a2, a1, a0); 0 when a2 is null or refused.
GT_FUNCTION(0x08A0BA5Cu, mCancelEvent_dispatch_to_target, Word, (Game &game, Ptr<mCancelEvent> self, u32 source, Ptr<Object_08808D54> target)) {
    return forward_to_target_577(game, self, source, target, 0x1F8u);
}

// Forwards (a0, a1) to the virtual +0x1E0 of the object in a2, as (a2, a1, a0); 0 when a2 is null or refused.
GT_FUNCTION(0x08A0C0A4u, mButtonReleaseEvent_dispatch_to_target, Word, (Game &game, Ptr<mButtonReleaseEvent> self, u32 source, Ptr<Object_08808D54> target)) {
    return forward_to_target_577(game, self, source, target, 0x1E0u);
}

// Forwards (a0, a1) to the virtual +0x1DC of the object in a2, as (a2, a1, a0); 0 when a2 is null or refused.
GT_FUNCTION(0x08A0C500u, mButtonPressEvent_dispatch_to_target, Word, (Game &game, Ptr<mButtonPressEvent> self, u32 source, Ptr<Object_08808D54> target)) {
    return forward_to_target_577(game, self, source, target, 0x1DCu);
}

// Hands a1, a2, a3 and t0 to four setters of `object`, the last one as a tail call.
GT_FUNCTION(0x08A0D51Cu, set_bounds, Word, (Game &game, Ptr<mVBox> object, u32 first, u32 second, u32 third, u32 fourth)) {
    {
        GT_FRAME(0x20u);
        set_x_2(game, object, first);
        set_y_2(game, object, second);
        set_width_2(game, object, third);
    }
    return set_height_2(game, object, fourth);
}

// Constructor of `object`: base 0x08A76ACC, its vtable, 1.0 at +0x18 and zeros at +0x14, +0x1C and +0x1D.
GT_FUNCTION(0x08A0E888u, mAdjustment_construct_2, Word, (Game &game, Ptr<mAdjustment> object)) {
    GT_FRAME(0x10u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(object));
    object->method_table = methods_of_mAdjustment;
    object->f18 = 1.0f;
    object->f1D = 0u;
    object->f14 = 0u;
    object->f1C = 0u;
    return methods_of_mAdjustment;
}

} // namespace gt::game
