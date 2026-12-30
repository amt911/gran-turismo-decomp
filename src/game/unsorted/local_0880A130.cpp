// Functions that share the helpers of this file.
#include "gt/globals/08C98.hpp"
#include "gt/globals/08CA3.hpp"
#include "gt/globals/08CB0.hpp"
#include "gt/globals/08CB2.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0880.hpp"
#include "gt/functions/0898.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

void drop_string_reference(Game &game, Frame &frame, u32 data) {
    constexpr u32 kEmptyStreamText = &g_empty_string_sentinel;
    const u32 representation = data - 0xCu;
    if (representation == kEmptyStreamText) return;
    const s32 remaining = static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu));
    if (remaining <= 0) String_free_block(game, representation);
}

struct PropertyHandles {
    u32 fill_handle;         // fills the handle slot with the object (a0 = slot)
    u32 null_object_message;
    u32 null_holder_message;
};

// A string property (a0 the output slot, a1 kept for the filler, a2 the mode, a3 a holder): reading copies the string field at object +
// `field` into the result slot (0x08A042F4); writing copies the holder's string into the slot at sp + 0xC (0x08A03E58), asks the object
// for the handle (a1 as the caller had it) and hands the string's characters to its virtual +0x1BC (null message `null_string_message`).
u32 string_property(Game &game, u32 out, u32 filler_argument, u32 mode, u32 holder, const PropertyHandles &handles, u32 field, u32 null_string_message) {
    u32 answer = 0u;
    GT_FRAME(0x30u);
    if (mode == 0u) {
        GT_LOCAL(u32, handle_slot, 4u);
        GT_LOCAL(u32, result_slot, 8u);
        call_address(game, handles.fill_handle, {address_of(handle_slot)});
        const u32 object = handle_slot;
        if (object == 0u) {
                              u32 message = handles.null_object_message; gt_core_null_object_check(game);
                          }
        mColorObject_new_object_for_2(game, &result_slot, object + field);
        const u32 value = result_slot;
        if (out != address_of(result_slot)) gt_core_holder_reset(game, out, value);
        gt_core_holder_destroy(game, &result_slot);
        return gt_core_holder_destroy(game, &handle_slot);
    }
    if (mode != 1u) return 1u;
    GT_LOCAL(u32, text_slot, 0xCu);
    mColorObject_holder_from(game, &text_slot, holder);
    GT_LOCAL(u32, handle_slot, 0u);
    call_address(game, handles.fill_handle, {address_of(handle_slot), filler_argument});
    const u32 object = handle_slot;
    if (object == 0u) {
                          u32 message = handles.null_object_message; gt_core_null_object_check(game);
                      }
    answer = word(game, object);
    const u32 setter = word(game, answer + 0x1BCu);
    const u32 text = text_slot;
    if (text == 0u) gt_core_null_object_check(game);
    call_address(game, setter, {object, text + 0x20u});
    gt_core_holder_destroy(game, &handle_slot);
    return gt_core_holder_destroy(game, &text_slot);
}

// A string-valued field with a change flag (a0 the object, a1 the new string): when the string differs from the field at object + `field`
// (compared by the 0x08B36170 byte compare over the shorter length, then by length) or the field is empty and the flag word at object +
// `flag` is clear, the field is replaced (0x08B855E0 for a non-empty string, otherwise 0x08BEEF60 from an empty one) and the object's
// virtual +0x230 is told (a1 = 1). A field already equal and non-empty with the flag set leaves v0 as the test read it.
u32 set_string_field(Game &game, u32 self, u32 text, u32 field, u32 flag) {
    u32 result = 0u;
    u32 answer_3 = 0u;
    u32 answer_2 = 0u;
    u32 answer = 0u;
    u32 vtable = 0u;
    constexpr u32 kEmptyStreamText = &g_empty_string_sentinel;
    GT_FRAME(0x30u);
    const u32 field_address = self + field;
    const u32 new_data = word(game, text);
    const u32 old_data = word(game, field_address);
    const u32 new_length = word(game, new_data - 0xCu);
    const u32 old_length = word(game, old_data - 0xCu);
    put(game, frame.at(8u), new_length);
    put(game, frame.at(0xCu), old_length);
    const u32 shorter_slot = old_length < new_length ? frame.at(0xCu) : frame.at(8u);
    const u32 order = gt_libc_memcmp(game, new_data, old_data, word(game, shorter_slot));
    u32 replacement_length = 0u;
    if (order != 0u || new_length != old_length) {
        replacement_length = word(game, new_data - 0xCu);
    } else {
        answer = word(game, old_data - 0xCu); result = answer;
        if (answer == 0u) return result;
        answer_2 = word(game, self + flag); result = answer_2;
        if (answer_2 != 0u) return result;
        replacement_length = word(game, new_data - 0xCu);
    }
    if (replacement_length != 0u) {
        String_assign(game, field_address, text);
    } else {
        const u32 slot = frame.at(4u);
        put(game, slot, kEmptyStreamText + 0xCu);
        swap_strings(game, slot, field_address);
        const u32 data = word(game, slot);
        const u32 representation = data - 0xCu;
        if (representation != kEmptyStreamText) {
            const s32 remaining = static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu));
            if (remaining <= 0) String_free_block(game, representation);
        }
    }
    vtable = word(game, self);
    answer_3 = word(game, vtable + 0x230u);
    return call_pointer(game, answer_3, {self, 1u}).v0;
}

// A string-valued field with a change flag (a0 the object, a1 the new string): when the string differs from the field at object + `field`
// (compared by the 0x08B36170 byte compare over the shorter length, then by length) or the field is empty and the flag word at object +
// `flag` is clear, the field is replaced (0x08B855E0 for a non-empty string, otherwise 0x08BEEF60 from an empty one) and the object's
// virtual +0x230 is told (a1 = 1). A field already equal and non-empty with the flag set leaves v0 as the test read it.
void set_string_field_void(Game &game, u32 self, u32 text, u32 field, u32 flag) {
    u32 answer_3 = 0u;
    u32 answer_2 = 0u;
    u32 answer = 0u;
    u32 vtable = 0u;
    constexpr u32 kEmptyStreamText = &g_empty_string_sentinel;
    GT_FRAME(0x30u);
    const u32 field_address = self + field;
    const u32 new_data = word(game, text);
    const u32 old_data = word(game, field_address);
    const u32 new_length = word(game, new_data - 0xCu);
    const u32 old_length = word(game, old_data - 0xCu);
    put(game, frame.at(8u), new_length);
    put(game, frame.at(0xCu), old_length);
    const u32 shorter_slot = old_length < new_length ? frame.at(0xCu) : frame.at(8u);
    const u32 order = gt_libc_memcmp(game, new_data, old_data, word(game, shorter_slot));
    u32 replacement_length = 0u;
    if (order != 0u || new_length != old_length) {
        replacement_length = word(game, new_data - 0xCu);
    } else {
        answer = word(game, old_data - 0xCu);
        if (answer == 0u) return;
        answer_2 = word(game, self + flag);
        if (answer_2 != 0u) return;
        replacement_length = word(game, new_data - 0xCu);
    }
    if (replacement_length != 0u) {
        String_assign(game, field_address, text);
    } else {
        const u32 slot = frame.at(4u);
        put(game, slot, kEmptyStreamText + 0xCu);
        swap_strings(game, slot, field_address);
        const u32 data = word(game, slot);
        const u32 representation = data - 0xCu;
        if (representation != kEmptyStreamText) {
            const s32 remaining = static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu));
            if (remaining <= 0) String_free_block(game, representation);
        }
    }
    vtable = word(game, self);
    answer_3 = word(game, vtable + 0x230u);
    call_pointer(game, answer_3, {self, 1u});
}

struct Registration {
    u32 text;
    u32 make_handle;
    u32 first_callback;
    u32 second_register;
    u32 second_table;
    u32 second_callback;
    u32 third_table;
    u32 third_callback;
};

u32 register_script_object(Game &game, u32 self, const Registration &r) {
    u32 answer = 0u;
    Frame frame(game, 0x20u);
    const u32 slot = frame.at(4u);
    answer = word(game, self);
    const u32 take = word(game, answer + 0x108u);
    String_from_text(game, slot, r.text, frame.at(1u));
    call_address(game, take, {self, slot});
    drop_string_reference(game, frame, word(game, slot));
    const u32 handle = call_address(game, r.make_handle, {}).v0;
    if (handle != 0u) gt_core_object_retain_weak(game, handle);
    const u32 previous = word(game, self + 0x38u);
    if (previous != 0u) gt_core_object_release_weak(game, previous);
    put(game, self + 0x38u, handle);
    register_method_by_symbol(game, self, &g_method_symbol, r.first_callback);
    call_address(game, r.second_register, {self, r.second_table, r.second_callback});
    return register_native_method(game, self, r.third_table, r.third_callback);
}

} // namespace

GT_FUNCTION(0x0880A130u, mRenderControl_register_members, Word, (Game &game, Ptr<Object_08808D54> self)) {
    return register_script_object(game, self, {text_08C98254, 0x08A003B4u, 0x0880A464u, 0x08B87108u, text_08C98264, 0x08809E90u, text_08C9826C, 0x08809DFCu});
}

GT_FUNCTION(0x089804F8u, mToolTipFace_color, Word, (Game &game, u32 out, u32 filler_argument, u32 mode, u32 holder)) {
    return string_property(game, out, filler_argument, mode, holder, {0x0897E844u, text_08CA3400, 0u}, 0x100u, text_08CA36A8);
}

GT_FUNCTION(0x0898B318u, mTextFace_color, Word, (Game &game, u32 out, u32 filler_argument, u32 mode, u32 holder)) {
    return string_property(game, out, filler_argument, mode, holder, {0x089896CCu, text_08CA39F0, 0u}, 0x100u, text_08CA3C54);
}

GT_FUNCTION(0x0898E480u, mTextBoxFace_color, Word, (Game &game, u32 out, u32 filler_argument, u32 mode, u32 holder)) {
    return string_property(game, out, filler_argument, mode, holder, {0x0898E170u, text_08CA3CB8, 0u}, 0x140u, text_08CA3CF4);
}

GT_FUNCTION(0x089E2F88u, set_emission_path, Void, (Game &game, u32 self, u32 text)) {
    set_string_field_void(game, self, text, 0x1A8u, 0x214u);
}

GT_FUNCTION(0x089E3200u, set_image_path, Word, (Game &game, Ptr<Object_089E3200> self, Ptr<u32> text)) {
    return set_string_field(game, self, text, 0x1A4u, 0x20Cu);
}

GT_FUNCTION(0x089E3478u, set_shadow_path, Void, (Game &game, u32 self, u32 text)) {
    set_string_field_void(game, self, text, 0x1ACu, 0x21Cu);
}

// hByteStream_register_members with other constants:
GT_FUNCTION(0x08A6B044u, hStringStream_register_members, Word, (Game &game, Ptr<Object_08808D54> self)) {
    return register_script_object(game, self, {text_08CB056C, 0x08A719ACu, 0x08A6B640u, 0x08B8A004u, table_member_registrations, 0x08A6B2BCu, text_08CB057C, 0x08A6B160u});
}

GT_FUNCTION(0x08A94338u, hByteStream_register_members, Word, (Game &game, Ptr<Object_08808D54> self)) {
    return register_script_object(game, self, {text_08CB2108, 0x08A719ACu, 0x08A9421Cu, 0x08B8A004u, table_member_registrations, 0x08A93F44u, text_08CB2114, 0x08A93E5Cu});
}

} // namespace gt::game
