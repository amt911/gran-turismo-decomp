// Structured rewrites of functions from 089CD910 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CC9.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/0899.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Shared destructor body: resets the two vtables, destroys the holders, frees the two 12-byte vectors (+0x160, +0x16C)
// from last to first, drops the reference of the string at +0x150 and runs the base destructor 0x08995714.
static u32 destroy_object_with_vectors_573(Game &game, u32 self) {
    GT_FRAME(0x30u);
    const u32 first_vector = self + 0x160u;
    const u32 vectors_end = self + 0x178u;
    put(game, self, methods_of_mListBox);
    put(game, self + 0x38u, methods_08CC9FB8);
    gt_core_holder_destroy(game, self + 0x188u);
    gt_core_holder_destroy(game, self + 0x184u);
    gt_core_holder_destroy(game, self + 0x180u);
    gt_core_holder_destroy(game, self + 0x17Cu);
    if (first_vector != 0u && first_vector != vectors_end) {
        u32 vector = vectors_end;
        do {
            vector -= 0xCu;
            destroy_listbox_vector_holders(game, word(game, vector), word(game, vector + 4u), frame.at(1u));
            const u32 storage = word(game, vector);
            if (storage != 0u) free_memory(game, storage);
        } while (vector != first_vector);
    }
    gt_core_holder_destroy(game, self + 0x154u);
    const u32 text = word(game, self + 0x150u);
    const u32 header = text - 0xCu;
    if (header != &g_empty_string_sentinel) {
        const s32 uses = signed_of(exchange_and_add(game, text - 4u, 0xFFFFFFFFu));
        if (uses <= 0) String_free_block(game, header);
    }
    return mScrollRange_destroy_2(game, self);
}

// Shared constructor body: base constructor 0x08965984, vtable 0x08CC9628, a weakly retained target at +0x24,
// three words (a3, t0, t1) at +0x28 and two floats (f12, f13) at +0x34.
static u32 construct_with_target_573(Game &game, u32 self, u32 owner, u32 target, u32 field_28, u32 field_2c, u32 field_30, float field_34, float field_38) {
    u32 result = 0u;
    GT_FRAME(0x30u);
    mWidgetEvent_construct(game, self, owner, target);
    put(game, self, methods_of_mKeyEvent);
    put(game, self + 0x24u, target);
    result = methods_of_mKeyEvent;
    if (target != 0u) result = gt_core_object_retain_weak(game, target);
    put_float(game, self + 0x38u, field_38);
    put(game, self + 0x28u, field_28);
    put(game, self + 0x2Cu, field_2c);
    put(game, self + 0x30u, field_30);
    put_float(game, self + 0x34u, field_34);
    return result;
}

// Asks 0x0896A35C for a float of the object (through the a3 or t0 out pointer, chosen by +0x120)
// and returns it minus twice the float at +0x124.
GT_FUNCTION(0x089CD910u, get_inner_main_axis_size, Float, (Game &game, Ptr<Object_0896E9F4_1> object)) {
    GT_FRAME(0x20u);
    const u32 out = frame.at(0u);
    const bool flag_clear = object->style.style == 0u;
    get_rectangle_by_mode(game, pointer_cast<Object_08965BE0>(object), 0u, 0u, flag_clear ? out : 0u, flag_clear ? 0u : out);
    const float offset = object->style.f34;
    return float_at(game, out) + offset * -2.0f;
}

// Returns the float that 0x0896A35C writes for the object, through a3 when +0x120 is set and through t0 otherwise.
GT_FUNCTION(0x089CD978u, get_rectangle_float_by_mode, Float, (Game &game, Ptr<Object_0896E9F4_1> object)) {
    GT_FRAME(0x20u);
    const u32 out = frame.at(0u);
    const u32 flag = object->style.style;
    get_rectangle_by_mode(game, pointer_cast<Object_08965BE0>(object), 0u, 0u, flag != 0u ? out : 0u, flag != 0u ? 0u : out);
    return float_at(game, out);
}

// Returns the float that 0x0896A35C writes for the object held at self+0x188, through a3 when
// self+0x120 is clear and through t0 otherwise.
GT_FUNCTION(0x089CD9C0u, get_main_axis_size, Float, (Game &game, Ptr<Object_0896E9F4_1> self)) {
    GT_FRAME(0x20u);
    const u32 out = frame.at(0u);
    const u32 flag = self->style.style;
    const Ptr<Object_08808D54> object = self->style.f98;
    if (object == 0u) gt_core_null_object_check(game);
    get_rectangle_by_mode(game, pointer_cast<Object_08965BE0>(object), 0u, 0u, flag == 0u ? out : 0u, flag == 0u ? 0u : out);
    return float_at(game, out);
}

// Builds a holder from the key (or a default one without a key) and hands it to 0x089CDA4C(self, object, holder).
// With a key it also activates it and passes self+0x158 / +0x15C to the object made by 0x089CD49C.
GT_FUNCTION(0x089CDC0Cu, set_attached_object_from_key_2, Void, (Game &game, Ptr<Object_0896E9F4_1> self, Ptr<Object_08809BB0_1> object, Ptr<Object_089BB55C_1> key)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(Object_0880B184_2, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    if (key != 0u) {
        copy_node_3(game, pointer_cast<Object_089BB6C0>(&local_8), key, 0u, 0u);
        mWidget_holder_from(game, address_of(local_C), &local_8);
        gt_core_holder_destroy(game, &local_8.f0);
        const Ptr<Object_08808D54> held = local_C;
        if (held == 0u) gt_core_null_object_check(game);
        mWidget_set_packable(game, held, 1u);
        replace_attached_object_2(game, self, object, &local_C);
        copy_member_under_lock(game, address_of(local_4), self);
        const u32 made = local_4;
        if (made == 0u) gt_core_null_object_check(game);
        get_rectangle_by_mode(game, made, 0u, 0u, address_of(self->style.f68), address_of(self->style.f6C));
        gt_core_holder_destroy(game, &local_4);
        gt_core_holder_destroy(game, &local_C);
    } else {
        func_08969188(game, &local_0, &g_empty_holder);
        replace_attached_object_2(game, self, object, &local_0);
        gt_core_holder_destroy(game, &local_0);
    }
}

// Wraps the third argument in a temporary holder for 0x089CDDF8(self, value, holder), then stores the state that
// 0x089CFCCC answers for self+0x198 at +0x1A0 and sets +0x1C0 to 2.
GT_FUNCTION(0x089CFD28u, enter_drag_mode_2, Void, (Game &game, Ptr<Object_0896E9F4_1> self, Ptr<Object_08809BB0_1> value, u32 source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, holder, 4u);
    local_0 = source;
    func_08969188(game, &holder, address_of(local_0));
    replace_selected_object(game, self, value, &holder);
    gt_core_holder_destroy(game, &holder);
    const u32 state = normalize_entry_index_locked(game, self, self->style.fA8);
    self->style.fCC.end = 2u;
    self->style.fB0 = state;
}

// Destructor of the object in a0 (same code as 089D05FC).
GT_FUNCTION(0x089D04F4u, mListBox_destroy, Word, (Game &game, Ptr<Object_0896E9F4_1> self)) {
    return destroy_object_with_vectors_573(game, self);
}

// If the object (a2) exists and 0x089660E8 answers 0 for it, forwards to its virtual +0x1D8 as (object, source, self);
// otherwise returns 0.
GT_FUNCTION(0x089D503Cu, mKeyReleaseEvent_dispatch_to_target, Word, (Game &game, Ptr<mKeyReleaseEvent> self, u32 source, Ptr<Object_08808D54> object)) {
    u32 method = 0u;
    bool forward = false;
    {
        GT_FRAME(0x10u);
        if (object != 0u && mWidget_get_insensitive(game, object) == 0u) {
            method = object->method_table->f1D8;
            forward = true;
        }
    }
    if (!forward) {
        return 0u;
    }
    return call_pointer(game, method, {object, source, self}).v0;
}

// If the object (a2) exists and 0x089660E8 answers 0 for it, forwards to its virtual +0x1D4 as (object, source, self);
// otherwise returns 0.
GT_FUNCTION(0x089D549Cu, mKeyPressEvent_dispatch_to_target, Word, (Game &game, Ptr<mKeyPressEvent> self, u32 source, Ptr<Object_08808D54> object)) {
    u32 method = 0u;
    bool forward = false;
    {
        GT_FRAME(0x10u);
        if (object != 0u && mWidget_get_insensitive(game, object) == 0u) {
            method = object->method_table->f1D4;
            forward = true;
        }
    }
    if (!forward) {
        return 0u;
    }
    return call_pointer(game, method, {object, source, self}).v0;
}

// Initialises out (a0) with 0x089D5E8C and the default at 0x08CF6ED8, then tail-calls 0x089D55E4(out, source).
GT_FUNCTION(0x089D57ACu, mKeyPressEvent_holder_from, Void, (Game &game, u32 out, u32 source)) {
    {
        GT_FRAME(0x10u);
        func_089D5E8C(game, out, &g_empty_holder);
    }
    mKeyPressEvent_take_or_empty(game, out, source);
}

// Constructor: (self, _, target, a3, t0, t1, f12, f13); same code as 089D6418.
GT_FUNCTION(0x089D6378u, construct_key_event, Void, (Game &game, Ptr<mKeyEvent> self, Ptr<Object_08809BB0_1> owner, Ptr<Object_08968668> target, u32 field_28, u32 field_2c, u32 field_30, float field_34, float field_38)) {
    construct_with_target_573(game, self, owner, target, field_28, field_2c, field_30, field_34, field_38);
}

// Constructor: (self, _, target, a3, t0, t1, f12, f13); same code as 089D6378.
GT_FUNCTION(0x089D6418u, func_089D6418, Word, (Game &game, Ptr<mKeyEvent> self, u32 owner, u32 target, u32 field_28, u32 field_2c, u32 field_30, float field_34, float field_38)) {
    return construct_with_target_573(game, self, owner, target, field_28, field_2c, field_30, field_34, field_38);
}

} // namespace gt::game
