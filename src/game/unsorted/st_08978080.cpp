// Structured rewrites of functions from 08978080 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CB8.hpp"
#include "gt/globals/08CC9.hpp"
#include "gt/globals/08CCE.hpp"
#include "gt/globals/08CDE.hpp"
#include "gt/globals/08CF4.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/089A.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/0897.hpp"
#include "gt/types/0898.hpp"
#include "gt/types/089D.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/0898.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08978080 {

using namespace gt::game::structured;

namespace {

// Takes the scoped object that `make_scope` builds, copies its pair of floats at +0x130 / +0x134 to +0x1AC / +0x1B0 (as raw words)
// and destroys the scope. `class_name` is what the null check is given.
static void copy_scoped_float_pair_564(Runtime &rt, AllegrexContext &ctx, u32 make_scope, u32 class_name) {
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, make_scope, {frame.at(0u)});
    const u32 object = word(rt, frame.at(0u));
    if (object == 0u) call(rt, ctx, guest::null_object_check, {class_name});
    const u32 member = object + 0xF0u;
    const u32 first = word(rt, member + 0x40u);
    const u32 second = word(rt, member + 0x44u);
    put(rt, member + 0xBCu, first);
    put(rt, member + 0xC0u, second);
    give(ctx, member);
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
}

} // namespace

} // namespace st_08978080
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08978080;

// Tail-calls 0x089C4558 with 1 when `count` (a1) is not positive, else with 60 times the float that virtual +0x54 of the
// object in `slot` (a2) answers, truncated (minutes to seconds or the like).
GT_FUNCTION(0x08978080u, MUpdateContext_Sync, Word, (Game &game, u32, s32 count, Ptr<Object_08978080_2> slot)) {
    u32 amount = 1u;
    {
        GT_FRAME(0x10u);
        if (count > 0) {
            const Ptr<Object_08978080_object> object = slot->f0;
            if (object == 0u) gt_core_null_object_check(game);
            const u32 method = object->method_table->f54;
            low_word_before(game, method);
            amount = static_cast<u32>(gt::trunc_word(call_pointer(game, method, {object}).f0 * 60.0f));
        }
    }
    return func_089C4558(game, amount);
}

// Initialiser of the object in a0: empties its list at +0x18 under the lock at +0x20, sets the default fields, calls
// virtual +0x194 of the object 0x08977260 answers and two more set-up functions. Returns 1.
GT_FUNCTION(0x08979B08u, mUpdateContext_initialize, Word, (Game &game, Ptr<Object_089771F4> self)) {
    GT_FRAME(0x10u);
    const u32 lock = self + 0x20u;
    const Ptr<Object_089FD5AC> list = address_of(self->event_list);
    gt_libc_page_heap_heap_lock(game, lock);
    clear_release_handle_holder_list(game, pointer_cast<Object_08BEDD64>(list));
    list->tail = list;
    self->event_list.head = pointer_cast<Object_08BEDE24_1>(list);
    gt_libc_page_heap_heap_unlock(game, lock);

    const Ptr<Object_0897876C_end_word> field_74 = self->signal_waiter.node.f0;
    const u32 field_78 = self->signal_waiter.node.f4;
    self->signal_waiter.node.f8.interrupt_state = field_78;
    self->signal_waiter.node.f8.count = field_74;
    put(game, self + 0x90u, 0x01000000u);
    put8(game, self + 0x88u, 0u);
    put(game, self + 0x8Cu, 0u);
    for (u32 i = 0u; i < 22u; ++i) {
        put(game, self + 0x94u + i * 4u, 0u);
        put(game, self + 0xECu + i * 4u, 0u);
    }
    self->first_threshold = 10u;
    self->repeat_start = 20u;
    self->repeat_threshold = 300u;
    self->f155 = 0xFFu;
    self->f170 = 1.0f;
    self->f149 = 0xFFu;
    self->f154 = 0xFFu;
    self->repeat_span = 6u;
    self->f17C = 0x00FFFFFFu;
    self->f144 = 0u;
    self->f148 = 0u;
    self->f14A[0u].f0 = 0u;
    self->f14A[0u].f1 = 0u;
    self->stick_lengths[0u] = 0.0f;
    self->f150 = 0u;
    self->repeat_counters[0u] = 0u;
    self->f158 = 0u;
    self->f159 = 0u;
    self->f15A = 0u;
    self->f15B = 0u;
    self->f15C[0u] = 0u;
    self->f160 = 0u;
    self->hold_counter = 0u;
    self->f178 = 0u;

    const u32 object = func_08977260(game, pointer_cast<Object_08977260>(self));
    call_virtual(game, object, 0x194u, {object});
    reset_two_holder_lists(game, self);
    clear_tick_callbacks(game, self);
    self->enabled = 1u;
    self->callback = 0u;
    return 1u;
}

// Direction input (a3 = x, t0 = y) on the record at a1 + a0, for the object in a2: picks one of 4 or 8 sectors, and once the
// counter at +0x148 reaches 10 creates an object for that sector and hands it to 0x0897783C(a0, holder). Returns 1 then, else 0.
GT_FUNCTION(0x0897C460u, push_held_direction_key_event, Word, (Game &game, Ptr<Object_089771F4> origin, u32 offset, Ptr<Object_08809BB0_1> asked, s32 input_x, s32 input_y)) {
    GT_FRAME(0x50u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(Object_089AA95C_1, local_8, 8u);
    GT_LOCAL(Object_089AA95C_2, local_C, 0xCu);
    const Ptr<Object_08968668> record_object = mRenderContext_getRootWindow(game, asked);
    if (record_object == 0u) {
        return 0u;
    }
    const float x = static_cast<float>(input_x);
    const float y = static_cast<float>(input_y);
    const float length = std::sqrt(x * x + y * y);
    if (!(0.0f < length)) {
        return 0u;
    }
    const bool eight_way = (word(game, record_object + 0x138u) & 0x20u) != 0u;
    const float unit_x = x / length;
    const float unit_y = y / length;
    const s32 sectors = eight_way ? 8 : 4;
    const s32 step = eight_way ? 1 : 2;
    const float step_value = static_cast<float>(step);
    const float angle = compute_arctangent2_checked(game, unit_y, unit_x);
    const float degrees = angle * 180.0f / 3.14159274101257324f;
    const s32 sector = gt::trunc_word((degrees + 180.0f + step_value * 22.5f) / (step_value * 45.0f));
    u32 direction = 0u;
    if (sector != sectors) direction = static_cast<u32>(sector) * static_cast<u32>(step);

    const Ptr<Object_0897C460_record> record = offset + origin;
    if (record->direction != signed_of(direction)) record->f148 = 5u;
    const u32 advance = static_cast<u32>(gt::trunc_word(length / 10.0f));
    const s32 counter = static_cast<s8>(advance + record->f148 + 1u);
    record->f148 = static_cast<u32>(counter);
    if (counter < 10) {
        record->direction = direction;
        return 0u;
    }

    get_locked_float_pair(game, asked, &local_8, &local_C);
    const float first = float_of(local_8.x);
    const float second = float_of(local_C.y);
    const u32 entry = table_direction_key_entries[direction];
    const Ptr<mKeyPressEvent> block = allocate_memory(game, 0x40u, 4u);
    construct_key_event(game, pointer_cast<mKeyEvent>(block), asked, record_object, entry, offset, 0u, first, second);
    block->method_table = methods_of_mKeyPressEvent;
    block->f3C = 0u;
    local_0 = block;
    func_089D5E8C(game, address_of(local_4), address_of(local_0));
    push_event(game, origin, &local_4);
    gt_core_holder_destroy(game, &local_4);
    record->f148 = 0u;
    record->direction = direction;
    return 1u;
}

// Constructor: base constructor on a0, its own vtable, and a copy of the 3x3 block of words in a1 to +0x14.
GT_FUNCTION(0x0897D930u, mTransform_construct_3, Word, (Game &game, Ptr<mTransform> self, u32 source)) {
    GT_FRAME(0x10u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
    self->method_table = methods_of_mTransform;
    for (u32 column = 0u; column < 3u; ++column) {
        for (u32 row = 0u; row < 3u; ++row) {
            const u32 offset = row * 0xCu + column * 4u;
            put(game, self + 0x14u + offset, word(game, source + offset));
        }
    }
    return methods_of_mTransform;
}

// Under the lock 0x08CF4100, assigns to a0 the string made from the owner a1 and releases the temporary string. Returns a0.
GT_FUNCTION(0x0897F134u, get_text_locked, Void, (Game &game, u32 self, Ptr<mToolTipFace> owner)) {
    GT_FRAME(0x20u);
    gt_libc_page_heap_heap_lock(game, &g_tooltip_text_mutex);
    String_copy(game, frame.at(4u), owner->text_node + 8u);
    String_from_text(game, self, word(game, frame.at(4u)), frame.at(1u));
    const u32 data = word(game, frame.at(4u));
    const u32 representation = data - 0xCu;
    if (representation != &g_empty_string_sentinel) {
        const s32 previous = signed_of(exchange_and_add(game, data - 4u, 0xFFFFFFFFu));
        if (previous <= 0) String_free_block(game, representation);
    }
    gt_libc_page_heap_heap_unlock(game, &g_tooltip_text_mutex);
}

// Constructor of a0: base constructor 0x089ECAE0, its vtable, an empty string at +0x30 and zero at +0x34.
GT_FUNCTION(0x08985EE8u, Class_08CCE1A8_construct, Word, (Game &game, Ptr<Object_08970758_1> self, Ptr<Object_08985EE8_1> holder)) {
    GT_FRAME(0x10u);
    Class_08CCFA30_construct(game, pointer_cast<Object_089EC798>(self), holder);
    self->method_table = pointer_cast<Object_089FB5B4_vtable>(methods_08CCE1A8);
    self->name = &g_empty_string_table;
    self->token = 0u;
    return methods_08CCE1A8;
}

// Destructor of a0: releases the string at +0x30 unless it is the shared empty one, then 0x089ECC78 and 0x08B64654.
GT_FUNCTION(0x08986058u, Class_08CCE1A8_destroy_and_free, Void, (Game &game, Ptr<Object_08970758_1> self)) {
    GT_FRAME(0x20u);
    const u32 data = self->name;
    const u32 representation = data - 0xCu;
    self->method_table = pointer_cast<Object_089FB5B4_vtable>(methods_08CCE1A8);
    if (representation != &g_empty_string_sentinel) {
        const s32 previous = signed_of(exchange_and_add(game, data - 4u, 0xFFFFFFFFu));
        if (previous <= 0) String_free_block(game, representation);
    }
    destroy_text_reader(game, pointer_cast<Object_089EC798>(self));
    operator_delete(game, self);
}

// Hands the member +0x1E0 of a0 (null-checked) to 0x089CC068.
GT_FUNCTION(0x089893A4u, count_text_characters, Word, (Game &game, Ptr<Object_089893A4> self)) {
    u32 member;
    {
        GT_FRAME(0x10u);
        member = self->text_object;
        if (member == 0u) gt_core_null_object_check(game);
    }
    return count_locked_string_characters(game, member);
}

// Assigns a1 to the member at self + 0x100: 0x089641C4 and then the word at +0x10, unless a1 is that member itself.
GT_FUNCTION(0x089899A8u, mTextFace_set_text_color, Void, (Game &game, Ptr<mTextFace> self, Ptr<Object_089899A8_1> source)) {
    const Ptr<Object_08988F2C_result> member = address_of(self->text_color);
    GT_FRAME(0x10u);
    if (source != member) {
        Vector4_assign(game, member, source);
        member->f10 = source->text_color;
    }
}

} // namespace gt::game

