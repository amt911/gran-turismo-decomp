// Structured rewrites of functions from 0899EB14 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CA4.hpp"
#include "gt/globals/08CCB.hpp"
#include "gt/globals/08CCD.hpp"
#include "gt/globals/08CCE.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/0899.hpp"
#include "gt/types/089A.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/0899.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/08A3.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0899EB14 {

using namespace gt::game::structured;

namespace {

// The object a script call acts on, returned through the holder in `holder`; a null one is reported.
static u32 bound_object_064(Runtime &rt, AllegrexContext &ctx, u32 holder) {
    call(rt, ctx, 0x0899DD60u, {holder});
    const u32 object = word(rt, holder);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {text_08CA496C});
    return object;
}
// The number held by the script argument at `arguments` (virtual +0x54 of that object).
static float argument_float_064(Runtime &rt, AllegrexContext &ctx, u32 arguments) {
    const u32 value = word(rt, arguments);
    if (value == 0u) call(rt, ctx, guest::null_object_check, {text_08CA485C});
    const u32 table = word(rt, value);
    const u32 method = word(rt, table + 0x54u);
    give_pair(ctx, method, table);
    return call_float(rt, ctx, method, {value});
}
// Makes a float object in `holder`, stores it in the holder `out` and drops the temporary reference.
static void return_float_064(Runtime &rt, AllegrexContext &ctx, u32 out, u32 holder, float number) {
    call(rt, ctx, guest::new_float_object, {holder}, {number});
    if (out != holder) call(rt, ctx, guest::holder_reset, {out, word(rt, holder)});
    call(rt, ctx, guest::holder_destroy, {holder});
}
// Releases the string of a stream reader record (its text at +4) after the stream has filled the value.
static void release_reader_064(Runtime &rt, AllegrexContext &ctx, u32 reader, u32 scratch) {
    const u32 text = word(rt, reader + 4u);
    const u32 header = text - 0xCu;
    put(rt, reader, methods_08CCD990);
    give(ctx, methods_08CCD990);
    if (header != &g_empty_string_sentinel && signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) {
        call(rt, ctx, 0x08B8542Cu, {header, scratch});
    }
}
// Fills a stream reader record: its tag, an empty string and where the value goes.
static void prepare_reader_064(Runtime &rt, u32 reader, u32 tag, u32 destination) {
    put(rt, reader + 4u, &g_empty_string_table);
    put(rt, reader + 8u, 0xFFFFFFFFu);
    put(rt, reader, tag);
    put(rt, reader + 0xCu, destination);
}
} // namespace

} // namespace st_0899EB14
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_0899EB14;

// The constructor shared by the two identical copies at 0x089A1CD0 and 0x089A1DA4.
static u32 construct_object_064(Game &game, u32 self) {
    const u32 record = self + 0xA8u;
    const u32 name = methods_08CCE6E0;
    GT_FRAME(0x50u);
    mInterpolator_construct_2(game, self);
    put(game, self, methods_of_mScalarInterpolator);
    put(game, self + 0x38u, methods_08CCB5DC);
    put(game, record, 0u);
    put(game, record + 4u, 0u);
    put(game, record + 8u, 0u);
    const u32 block = allocate_memory(game, 0u, 4u);
    put(game, record, block);
    put(game, record + 4u, block);
    put(game, record + 8u, block);
    Class_08CCF440_construct_2(game, frame.at(4u));
    put(game, frame.at(4u), name);
    put(game, frame.at(0x24u), 0u);
    put(game, frame.at(0x28u), 0u);
    construct_40byte_record_copies(game, block, 0u, frame.at(4u));
    put(game, frame.at(4u), name);
    func_089D6684(game, frame.at(4u));
    const u32 start = word(game, record);
    put(game, record + 4u, start);
    put(game, self + 0xB4u, 0u);
    return start;
}

// Script property (out, -, mode, args): mode 0 returns what 0x0899D100 reads from the bound object as a float object in
// `out`; mode 1 passes the number in `args` to 0x0899D108.
GT_FUNCTION(0x0899EB14u, mScaleBar_repeat_start, Word, (Game &game, u32 out, u32, u32 mode, u32 arguments)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_4, 4u);
    if (mode == 0u) {
        const Ptr<mScaleBar> object = bound_object_064(game.rt, game.ctx, address_of(local_4));
        const float number = func_0899D100(game, object);
        return_float_064(game.rt, game.ctx, out, frame.at(0u), number);
        return gt_core_holder_destroy(game, &local_4);
    }
    if (mode != 1u) return 1u;
    const Ptr<Object_0899D06C> object = bound_object_064(game.rt, game.ctx, address_of(local_4));
    const float number = argument_float_064(game.rt, game.ctx, arguments);
    clamp_scalebar_value_set_flag(game, object, number);
    return gt_core_holder_destroy(game, &local_4);
}

// Script property (out, -, mode, args) over the float at +0x130 of the bound object: mode 0 reads it, mode 1 writes it.
GT_FUNCTION(0x0899EF08u, mScaleBar_display_max, Word, (Game &game, u32 out, u32, u32 mode, u32 arguments)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    if (mode == 0u) {
        const Ptr<Object_0899EF08_object> object = bound_object_064(game.rt, game.ctx, address_of(local_4));
        return_float_064(game.rt, game.ctx, out, frame.at(8u), object->f130);
        return gt_core_holder_destroy(game, &local_4);
    }
    if (mode != 1u) return 1u;
    const Ptr<Object_0899EF08_object_v2> object = bound_object_064(game.rt, game.ctx, address_of(local_0));
    const float number = argument_float_064(game.rt, game.ctx, arguments);
    object->f130 = number;
    return gt_core_holder_destroy(game, &local_0);
}

// Script property (out, -, mode, args): mode 0 returns what 0x0899D164 reads from the bound object as a float object in
// `out`; mode 1 passes the number in `args` to 0x0899D16C.
GT_FUNCTION(0x0899F2D4u, mScaleBar_step, Word, (Game &game, u32 out, u32, u32 mode, u32 arguments)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_4, 4u);
    if (mode == 0u) {
        const Ptr<Object_0899D164> object = bound_object_064(game.rt, game.ctx, address_of(local_4));
        const float number = func_0899D164(game, object);
        return_float_064(game.rt, game.ctx, out, frame.at(0u), number);
        return gt_core_holder_destroy(game, &local_4);
    }
    if (mode != 1u) return 1u;
    const Ptr<Object_0899D16C> object = bound_object_064(game.rt, game.ctx, address_of(local_4));
    const float number = argument_float_064(game.rt, game.ctx, arguments);
    func_0899D16C(game, object, number);
    return gt_core_holder_destroy(game, &local_4);
}

// Script property (out, -, mode, args) over the float at +0x138 of the bound object: mode 0 reads it, mode 1 writes it.
GT_FUNCTION(0x0899F3D4u, mScaleBar_step_factor, Word, (Game &game, u32 out, u32, u32 mode, u32 arguments)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_4, 4u);
    if (mode == 0u) {
        const Ptr<Object_0899F3D4_object> object = bound_object_064(game.rt, game.ctx, address_of(local_4));
        return_float_064(game.rt, game.ctx, out, frame.at(0u), object->f138);
        return gt_core_holder_destroy(game, &local_4);
    }
    if (mode != 1u) return 1u;
    const Ptr<Object_0899F3D4_object_v2> object = bound_object_064(game.rt, game.ctx, address_of(local_4));
    const float number = argument_float_064(game.rt, game.ctx, arguments);
    object->f138 = number;
    return gt_core_holder_destroy(game, &local_4);
}

// Input step of a widget (self, context, event): the key at event+0x28 may toggle bit 4 of the flags at +0x13C, then
// 0x0896ED94 gets the event; if it declines, 0x0899D214 / 0x0899D174 get +0x134 plus the scaled +0x138 and 0x08A34DA8 is told.
GT_FUNCTION(0x0899FED4u, mScaleBar_key_pressed, Word, (Game &game, Ptr<mScaleBar> self, Ptr<Object_08809BB0_1> context, Ptr<Object_0899FED4_2> event)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_0, 0u);
    const bool active = self->main_bar != 0u;
    const u32 key = event->key;
    if (active && key == 0xFF0Du) {
        const u32 flags = self->flags;
        if ((flags & 8u) != 0u) {
            self->flags = flags & ~0x10u;
            finish_scalebar_edit(game, pointer_cast<Object_0899D06C>(self), context);
        } else {
            begin_scalebar_edit(game, self, context);
        }
        return 1u;
    }
    if (active && key == 0xFF1Bu) {
        const u32 flags = self->flags;
        if ((flags & 8u) != 0u) {
            self->flags = flags | 0x10u;
            finish_scalebar_edit(game, pointer_cast<Object_0899D06C>(self), context);
            return 1u;
        }
    }
    if (is_left_or_up_key(game, self, key) != 0u || is_right_or_down_key(game, self, key) != 0u) {
        if (event->f3C == 0u) {
            clamp_scalebar_value_set_flag(game, pointer_cast<Object_0899D06C>(self), self->position);
        }
    }
    const u32 handled = mWidget_key_pressed(game, pointer_cast<mWidget>(self), context, event);
    if (handled != 0u) {
        return handled;
    }
    u32 flags = self->flags;
    if ((flags & 8u) == 0u && self->main_bar != 0u) {
        return 0u;
    }
    const float upper = func_0899D064(game, pointer_cast<Object_0899D064>(self));
    const float lower = func_0899D100(game, self);
    float span = upper - lower;
    if (span < 0.0f) span = -span;
    const float end = func_0899D144(game, pointer_cast<Object_0899D0A8>(self));
    const float start = func_0899D0A8(game, pointer_cast<Object_0899D0A8>(self));
    const float length = end - start;
    if (length == 0.0f) {
        return bit_field(flags, 3u, 1u);
    }
    const float ratio = span / length;
    u32 moved = 0u;
    if (is_left_or_up_key(game, self, key) != 0u) {
        const float step = psp_mul(ratio, self->step_scale);
        moved = decrease_value_snapped(game, pointer_cast<Object_0899D214>(self), self->base_step + step);
        flags = self->flags;
    } else if (is_right_or_down_key(game, self, key) != 0u) {
        const float step = psp_mul(ratio, self->step_scale);
        moved = increase_value_snapped(game, pointer_cast<Object_0899D174>(self), self->base_step + step);
        flags = self->flags;
    }
    if (moved == 0u) {
        return bit_field(flags, 3u, 1u);
    }
    get_shared_instance(game, address_of(local_0));
    const Ptr<Object_08A34DA8> player = local_0;
    if (player == 0u) gt_core_null_object_check(game);
    func_08A34DA8(game, player, text_08CA4A1C);
    gt_core_holder_destroy(game, &local_0);
    return 1u;
}

// Reads the float at self+0x128 from the stream in a1 and copies it to self+0x130.
GT_FUNCTION(0x089A01F8u, mScaleBar_load_max, Void, (Game &game, Ptr<Object_089A01F8> self, Ptr<Object_089A01F8_1> stream)) {
    GT_FRAME(0x30u);
    const u32 table = stream->method_table;
    prepare_reader_064(game, frame.at(4u), methods_08CCD9F0, self + 0x128u);
    call_virtual(game, stream, 8u, {stream, frame.at(4u), self + 0x128u, table});
    release_reader_064(game.rt, game.ctx, frame.at(4u), frame.at(0u));
    self->current_max = self->source_max;
}

// Reads the float at self+0x124 from the stream in a1 and copies it to self+0x12C.
GT_FUNCTION(0x089A02ACu, mScaleBar_load_min, Void, (Game &game, Ptr<Object_089A02AC> self, Ptr<Object_089A02AC_1> stream)) {
    GT_FRAME(0x30u);
    const u32 table = stream->f0;
    prepare_reader_064(game, frame.at(4u), methods_08CCD9F0, self + 0x124u);
    call_virtual(game, stream, 8u, {stream, frame.at(4u), self + 0x124u, table});
    release_reader_064(game.rt, game.ctx, frame.at(4u), frame.at(0u));
    self->current_min = self->f124;
}

// Reads a byte from the stream in a1 and gives it to 0x0899D5C0 for the object in a0.
GT_FUNCTION(0x089A04A0u, mScaleBar_load_horizontal, Word, (Game &game, Ptr<mScaleBar> self, Ptr<Object_089A04A0_1> stream)) {
    GT_FRAME(0x30u);
    const u32 table = stream->method_table;
    prepare_reader_064(game, frame.at(4u), methods_08CCD9C0, frame.at(1u));
    call_virtual(game, stream, 8u, {stream, frame.at(4u), table});
    release_reader_064(game.rt, game.ctx, frame.at(4u), frame.at(0u));
    return mScaleBar_set_horizontal(game, self, u8_at(game, frame.at(1u)));
}

// Constructor of the object in a0: vtables at +0 and +0x38, an empty container at +0xA8 and a cleared word at +0xB4.
GT_FUNCTION(0x089A1CD0u, construct_scalar_interpolator, Word, (Game &game, Ptr<mScalarInterpolator> self)) {
    return construct_object_064(game, self);
}

// Constructor of the object in a0, the same code as 0x089A1CD0.
GT_FUNCTION(0x089A1DA4u, mScalarInterpolator_construct, Void, (Game &game, Ptr<mScalarInterpolator> self)) {
    construct_object_064(game, self);
}

// Reads a float from the stream in a1 and gives it to 0x089A0AB4 for the object in a0.
GT_FUNCTION(0x089A2234u, read_all_second_values, Word, (Game &game, Ptr<Object_089A0AB4> self, Ptr<Object_089A2234_1> stream)) {
    GT_FRAME(0x30u);
    GT_LOCAL(float, local_4, 4u);
    const u32 table = stream->table;
    prepare_reader_064(game, frame.at(8u), methods_08CCD9F0, address_of(local_4));
    call_virtual(game, stream, 8u, {stream, frame.at(8u), table});
    release_reader_064(game.rt, game.ctx, frame.at(8u), frame.at(0u));
    return set_all_second_values(game, self, local_4);
}

// Event handler (self, a1, event): after 0x0896F1BC declines, event kinds 1 and 2 build an action and run it (virtual
// +0x108). Returns the first handler's result, or 2 when the action reports success, else 0.
GT_FUNCTION(0x089A3744u, mRootWindow_handle_event, Word, (Game &game, Ptr<Object_08968668> self, u32 context, Ptr<Object_0896F1BC_2> event)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 handled = mWidget_query_root_window_event(game, self, context, event);
    if (handled != 0u) {
        return handled;
    }
    const u32 kind = event->kind;
    if (kind != 1u && kind != 2u) {
        return 0u;
    }
    const Ptr<Object_08968668> found = get_focused_widget(game, self);
    const Ptr<Object_08968668> target = found != 0u ? found : self;
    call_pointer(game, kind == 1u ? 0x08A11BF0u : 0x08A0BE48u, {address_of(local_0), context, target});
    const u32 action = local_0;
    if (action == 0u) gt_core_null_object_check(game);
    const u32 result = call_virtual(game, action, 0x108u, {action}).v0 != 0u ? 2u : 0u;
    gt_core_holder_destroy(game, &local_0);
    return result;
}

} // namespace gt::game
