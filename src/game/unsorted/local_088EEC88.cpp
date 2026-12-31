// Functions that share the helpers of this file.
#include "gt/globals/08CA3.hpp"
#include "gt/globals/08CA4.hpp"
#include "gt/globals/08CA5.hpp"
#include "gt/globals/08CB0.hpp"
#include "gt/globals/08CB1.hpp"
#include "gt/globals/08CB2.hpp"
#include "gt/globals/08CB3.hpp"
#include "gt/globals/08CB4.hpp"
#include "gt/globals/08CD5.hpp"
#include "gt/globals/08CDB.hpp"
#include "gt/globals/08CF4.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/088E.hpp"
#include "gt/types/08AA.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088E.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/0898.hpp"
#include "gt/functions/0899.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

namespace {

// `count == 1`: `first(frame +0, a1)` fills a scratch slot with a handle; the object at *a3 (0x08A5BB7C reports a null one, as it
// does for the handle) answers its virtual `slot`, and `receive(handle, answer)` takes it; the scratch is released (0x08A5B9EC).
u32 answer_into_handle(Game &game, u32 key, u32 count, u32 list, u32 first, u32 handle_class, u32 object_class, u32 slot, u32 receive) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    low_word_before(game, 1u);
    if (count != 1u) return 1u;
    call_address(game, first, {address_of(local_0), key});
    const u32 handle = local_0;
    if (handle == 0u) gt_core_null_object_check(game);
    const u32 object = word(game, list);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 answer = call_pointer(game, word(game, word(game, object) + slot), {object}).v0;
    call_address(game, receive, {handle, answer});
    return gt_core_holder_destroy(game, &local_0);
}

// `count == 1`: `first(frame +4, a1)` fills a second scratch with a handle; 0x08A71E70(frame +0, a3) builds a string, which is
// copied into the handle's member at +0x14 (0x08A5BAD8) unless it is that member itself, and both scratches are released.
u32 string_into_handle(Game &game, u32 key, u32 count, u32 list, u32 first, u32 klass) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    low_word_before(game, 1u);
    if (count != 1u) return 1u;
    call_address(game, first, {address_of(local_4), key});
    const u32 handle = local_4;
    if (handle == 0u) gt_core_null_object_check(game);
    hStream_holder_from_2(game, &local_0, list);
    const u32 member = handle + 0x14u;
    if (member != address_of(local_0)) gt_core_holder_reset(game, member, local_0);
    gt_core_holder_destroy(game, &local_0);
    return gt_core_holder_destroy(game, &local_4);
}

// Module registration entry: phase a0 = 1 and a1 = 0xFFFF registers the module (0x08A92114 with its table), then tail calls
// `finish_when_registered` with `object2`; phase 0 and a1 = 0xFFFF tail calls the other finish.
u32 register_module(Game &game, u32 phase, u32 argument_value, u32 object, u32 klass, u32 size, u32 first, u32 second, u32 third, u32 object2, u32 finish) {
    u32 result = 0u;
    u32 target = 0u;
    {
        GT_FRAME(0x10u);
        result = 1u;
        if (phase == 1u) {
            result = 0xFFFFu;
            if (argument_value == 0xFFFFu) {
                result = ClassRecord_enlist(game, object, klass, size, first, second, third);
                target = finish;
            }
        } else if (phase == 0u) {
            low_word_before(game, 0xFFFFu); result = 0xFFFFu;
            if (argument_value == 0xFFFFu) target = 0x08B28DC4u;
        }
    }
    if (target != 0u) return call_address(game, target, {object2}).v0;
    return result;
}

void drop_buffer_reference(Game &game, u32 buffer, u32 frame_slot) {
    const u32 body = buffer - 0xCu;
    if (body == &g_empty_string_sentinel) return;
    const u32 references = exchange_and_add(game, buffer - 4u, 0xFFFFFFFFu);
    if (static_cast<s32>(references) <= 0) String_free_block(game, body);
}

// `a0 == 1 && a1 == 0xFFFF` registers the module (0x08A92114 with its table) and tail calls 0x0897D534 with the second argument set;
// a0 == 1 alone answers 0xFFFF, any other phase 1 (v1 keeps a1).
u32 register_module_once(Game &game, u32 phase, u32 argument_value, u32 object, u32 klass, u32 size, u32 first, u32 second, u32 third, u32 object2, u32 table_a, u32 table_b) {
    u32 result = 0u;
    bool jump_on = false;
    {
        GT_FRAME(0x10u);
        result = 1u;
        if (phase == 1u) {
            result = 0xFFFFu;
            if (argument_value == 0xFFFFu) {  // bne v1, v0 with v0 = 0xFFFF (0x0898DB00 / 0x089BE9BC)
                result = ClassRecord_enlist(game, object, klass, size, first, second, third);
                jump_on = true;
            }
        }
    }
    if (jump_on) {
        return func_0897D534(game, object2, klass, table_a, table_b);
    }
    return result;
}

// `count == 1`: `first(frame +0, a1)` fills a scratch slot with a handle; the object at *a3 (0x08A5BB7C reports a null one, as it
// does for the handle) answers its virtual `slot` as a float, `receive(handle)` takes it in f12; the scratch is released (0x08A5B9EC).
u32 float_answer_into_handle(Game &game, u32 key, u32 count, u32 list, u32 handle_class, u32 receive) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    if (count != 1u) return 1u;
    mTransform_holder_from(game, &local_0, key);
    const u32 handle = local_0;
    if (handle == 0u) {
                          gt_core_null_object_check(game);
                      }
    const u32 object = word(game, list);
    if (object == 0u) {
                          gt_core_null_object_check(game);
                      }
    const float answer = call_pointer(game, word(game, word(game, object) + 0x54u), {object}).f0;
    const float angle = answer;
    call_address(game, receive, {handle}, {angle});
    return gt_core_holder_destroy(game, &local_0);
}

// A destructor: vtable `vtable`, and when the byte at +0x43 is set the objects at +8, +0x14, +0x1C and +0x24 are released
// (0x08B61FC0); then 0x08B5C280(self) and a tail call of 0x08B64654(self).
void destroy_members_then_free(Game &game, u32 self, u32 vtable) {
    {
        GT_FRAME(0x10u);
        const u32 owns = u8_at(game, self + 0x43u);
        put(game, self, vtable);
        if (owns != 0u) {
            for (const u32 offset : {0x8u, 0x14u, 0x1Cu, 0x24u}) {
                const u32 member = word(game, self + offset);
                if (member != 0u) operator_delete_array(game, member);
            }
        }
        func_08B5C280(game, self);
    }
    operator_delete(game, self);
}

// `result = make(frame +0x10, a1, &{a2, a3}, a3)` builds sixteen words in a scratch which are copied to a0 (v0 = a0): three groups of
// four, then the last three words (the load order of the last group is +8, +0, +4).
void copy_built_block(Game &game, u32 out, u32 context, u32 low, u32 high, u32 make) {
    GT_FRAME(0x60u);
    put(game, frame.at(0u), low);
    put(game, frame.at(4u), high);
    call_address(game, make, {frame.at(0x10u), context, frame.at(0u), high});
    u32 source = frame.at(0x10u);
    u32 target = out;
    while (source != frame.at(0x40u)) {
        const u32 w0 = word(game, source);
        const u32 w1 = word(game, source + 4u);
        const u32 w2 = word(game, source + 8u);
        const u32 w3 = word(game, source + 0xCu);
        put(game, target, w0);
        put(game, target + 4u, w1);
        put(game, target + 8u, w2);
        put(game, target + 0xCu, w3);
        source += 0x10u;
        target += 0x10u;
    }
    const u32 w2 = word(game, source + 8u);
    const u32 w0 = word(game, source);
    const u32 w1 = word(game, source + 4u);
    put(game, target + 8u, w2);
    put(game, target, w0);
    put(game, target + 4u, w1);
}

// f12 and f13 are two angles: half of each goes through 0x08B498AC (a pair of results each, into frame +0/+4 and +8/+0xC); the four
// products first*third (negated), first*fourth, third*second and fourth*second are stored at a0 + the four offsets, in that order.
void half_angle_products(Game &game, u32 out, float first_angle, float second_angle, u32 at_a, u32 at_b, u32 at_c, u32 at_d) {
    const float half = std::bit_cast<float>(0x3F000000u);
    GT_FRAME(0x30u);
    const float first_half_angle = first_angle * half;
    GT_LOCAL(float, first_pair_high, 4u);
    GT_LOCAL(float, first_pair_low, 0u);
    {
        compute_sine_cosine(game, address_of(first_pair_low), &first_pair_high, first_half_angle);
    }
    const float second_half_angle = second_angle * half;
    GT_LOCAL(float, second_pair_low, 8u);
    GT_LOCAL(float, second_pair_high, 0xCu);
    {
        compute_sine_cosine(game, address_of(second_pair_low), &second_pair_high, second_half_angle);
    }
    const float first = first_pair_low;
    const float third = second_pair_low;
    const float fourth = second_pair_high;
    const float second = first_pair_high;
    const float product_a = -(first * third);
    const float product_b = first * fourth;
    const float product_c = third * second;
    const float product_d = fourth * second;
    put_float(game, out + at_b, product_b);
    put_float(game, out + at_d, product_d);
    put_float(game, out + at_a, product_a);
    put_float(game, out + at_c, product_c);
}

u32 copy_16_byte_blocks(Game &game, u32 source, u32 target, u32 end) {
    u32 w0 = 0u;
    u32 w1 = 0u;
    u32 w2 = 0u;
    u32 w3 = 0u;
    do {
        w0 = word(game, source);
        w1 = word(game, source + 4u);
        w2 = word(game, source + 8u);
        w3 = word(game, source + 0xCu);
        put(game, target, w0);
        put(game, target + 4u, w1);
        put(game, target + 8u, w2);
        put(game, target + 0xCu, w3);
        source += 0x10u;
        target += 0x10u;
    } while (source != end);
    return w0;
}

} // namespace

// Copies the block at a1 into a0+0x48 (0x40 bytes) and again into a0+8 from a1; stores a1 at a0, the masked flag_word at +0x88; returns a0+0x48.
GT_FUNCTION(0x088EEC88u, load_buffers_from_source, Word, (Game &game, Ptr<Object_088EEC88> self, Ptr<Object_088EEC88_1> source, u32 flag_word)) {
    const u32 flag = flag_word & 0xFFu;
    const Ptr<Object_088EEC88_1> inline_block = address_of(self->inline_block);
    if (source != 0u) {
        copy_16_byte_blocks(game, source, inline_block, source + 0x40u);
        copy_16_byte_blocks(game, source, self + 8u, source + 0x40u);
    }
    self->source = source;
    self->f88 = flag;
    return inline_block;
}

GT_FUNCTION(0x0897DDBCu, MTransform_rotate, Word, (Game &game, u32, u32 key, u32 count, Ptr<Object_0897DDBC_3> list)) {
    return float_answer_into_handle(game, key, count, list, text_08CA334C, 0x0897D7FCu);
}

GT_FUNCTION(0x0897DE4Cu, MTransform_skewX, Word, (Game &game, u32, u32 key, u32 count, Ptr<Object_0897DDBC_3> list)) {
    return float_answer_into_handle(game, key, count, list, text_08CA334C, 0x0897D804u);
}

GT_FUNCTION(0x0897DEDCu, MTransform_skewY, Word, (Game &game, u32, u32 key, u32 count, Ptr<Object_0897DDBC_3> list)) {
    return float_answer_into_handle(game, key, count, list, text_08CA334C, 0x0897D80Cu);
}

GT_FUNCTION(0x0898DABCu, mTextBoxFace_enlist_class, Word, (Game &game, u32 phase, u32 argument_value)) {
    return register_module_once(game, phase, argument_value, data_textbox_face_record_b, text_08CA3C84, 0x4D0u, 0x0898D824u, 0x089905C0u, 0x0898D848u, data_textbox_face_record_a, 0x089909FCu, 0x0898FFC8u);
}

GT_FUNCTION(0x089944CCu, mScrollable_enlist_class, Word, (Game &game, u32 phase, u32 argument_value)) {
    return register_module(game, phase, argument_value, data_scrollable_class_descriptor, text_08CA4180, 0x120u, 0x0899449Cu, 0x08994F84u, 0x089944C0u, data_adjustment_lock, 0x08B28DCCu);
}

GT_FUNCTION(0x089A698Cu, mRootTransition_enlist_class, Word, (Game &game, u32 phase, u32 argument_value)) {
    return register_module(game, phase, argument_value, data_08CF4978, text_08CA4F24, 0x3Cu, 0x089A6934u, 0x089A79E8u, 0x089A6958u, data_root_transition_lock, 0x08B28DCCu);
}

GT_FUNCTION(0x089BE978u, mMovieFace_enlist_class, Word, (Game &game, u32 phase, u32 argument_value)) {
    return register_module_once(game, phase, argument_value, data_08CF4D60, text_08CA5E74, 0x2E0u, 0x089BE804u, 0x089C0D9Cu, 0x089BE828u, data_08CF4D50, 0x089C10A8u, 0x089C067Cu);
}

GT_FUNCTION(0x08A5F8F0u, answer_key_count_list_into_handle, Word, (Game &game, u32, u32 key, u32 count, u32 list)) {
    return answer_into_handle(game, key, count, list, 0x08A5F8B0u, text_08CB012C, text_08CB00F8, 0x4Cu, 0x08A5F504u);
}

// func_08AB58D8 with other constants:
GT_FUNCTION(0x08A68FF4u, func_08A68FF4, Word, (Game &game, u32, u32 key, u32 count, u32 list)) {
    return string_into_handle(game, key, count, list, 0x08A68F54u, text_08CB041C);
}

GT_FUNCTION(0x08A70FD4u, adhoc_init_26D844_unget, Word, (Game &game, u32, u32 key, u32 count, u32 list)) {
    return answer_into_handle(game, key, count, list, 0x08A70F28u, text_08CB0A14, text_08CB098C, 0x3Cu, 0x08A70D40u);
}

GT_FUNCTION(0x08A73208u, answer_key_count_list_into_handle_2, Word, (Game &game, u32, u32 key, u32 count, u32 list)) {
    return answer_into_handle(game, key, count, list, 0x08A73188u, text_08CB0BDC, text_08CB0BA8, 0x38u, 0x08A72E44u);
}

GT_FUNCTION(0x08A85980u, answer_handle_key_count_list, Word, (Game &game, u32, u32 key, u32 count, u32 list)) {
    return answer_into_handle(game, key, count, list, 0x08A85940u, text_08CB1850, text_08CB181C, 0x3Cu, 0x08A855D8u);
}

GT_FUNCTION(0x08A95F7Cu, answer_into_handle_2, Word, (Game &game, u32, u32 key, u32 count, u32 list)) {
    return answer_into_handle(game, key, count, list, 0x08A95EFCu, text_08CB221C, text_08CB21E8, 0x34u, 0x08A95BB8u);
}

// answer_key_count_list_into_handle with other constants:
GT_FUNCTION(0x08A99698u, Array_rotate, Word, (Game &game, u32, u32 key, u32 count, u32 list)) {
    return answer_into_handle(game, key, count, list, 0x08A98674u, text_08CB23CC, text_08CB2328, 0x3Cu, 0x08A99680u);
}

GT_FUNCTION(0x08A9AB10u, Array_erase, Word, (Game &game, u32, u32 key, u32 count, u32 list)) {
    return answer_into_handle(game, key, count, list, 0x08A98674u, text_08CB23CC, text_08CB2328, 0x3Cu, 0x08A9AAD4u);
}

GT_FUNCTION(0x08AAE874u, Class_08CD55E8_destroy, Word, (Game &game, Ptr<Object_08AAE250> self)) {
    GT_FRAME(0x20u);
    const u32 buffer = self->f18;
    self->method_table = methods_08CD55E8;
    drop_buffer_reference(game, buffer, frame.at(0u));
    Symbol_release(game, address_of(self->symbol));
    const Ptr<Object_08AAE5F0> owned = self->weak_reference;
    if (owned != 0u) gt_core_object_release_weak(game, owned);
    return func_08A5BB5C(game, address_of(self->method_table));
}

GT_FUNCTION(0x08AAE904u, destroy_buffer_symbol_owned, Word, (Game &game, Ptr<Object_08AAE250> self)) {
    GT_FRAME(0x20u);
    const u32 buffer = self->f18;
    self->method_table = methods_08CD55E8;
    drop_buffer_reference(game, buffer, frame.at(0u));
    Symbol_release(game, address_of(self->symbol));
    const Ptr<Object_08AAE5F0> owned = self->weak_reference;
    if (owned != 0u) gt_core_object_release_weak(game, owned);
    return func_08A5BB5C(game, address_of(self->method_table));
}

GT_FUNCTION(0x08AB00E8u, func_08AB00E8, Word, (Game &game, u32, u32 key, u32 count, u32 list)) {
    return answer_into_handle(game, key, count, list, 0x08AB0068u, text_08CB3AAC, text_08CB3A78, 0x48u, 0x08AAFD04u);
}

GT_FUNCTION(0x08AB186Cu, func_08AB186C, Word, (Game &game, u32, u32 key, u32 count, u32 list)) {
    return answer_into_handle(game, key, count, list, 0x08AB17ECu, text_08CB3B24, text_08CB3AF0, 0x44u, 0x08AB1488u);
}

GT_FUNCTION(0x08AB2E20u, func_08AB2E20, Word, (Game &game, u32, u32 key, u32 count, u32 list)) {
    return string_into_handle(game, key, count, list, 0x08AB2D80u, text_08CB3BA0);
}

GT_FUNCTION(0x08AB58D8u, func_08AB58D8, Word, (Game &game, u32, u32 key, u32 count, u32 list)) {
    return string_into_handle(game, key, count, list, 0x08AB57A4u, text_08CB3ECC);
}

GT_FUNCTION(0x08AB621Cu, func_08AB621C, Word, (Game &game, u32, u32 key, u32 count, u32 list)) {
    return string_into_handle(game, key, count, list, 0x08AB61DCu, text_08CB4034);
}

// Builds sixteen words with 0x08B0EE34 (the shared copy_built_block shape) and copies them to a0; returns a0.
GT_FUNCTION(0x08B0EF1Cu, build_data_record, Void, (Game &game, Ptr<Object_08B0EF1C> out, u32 context, u32 low, u32 high)) {
    copy_built_block(game, out, context, low, high, 0x08B0EE34u);
}

GT_FUNCTION(0x08B0F6F0u, build_name_record, Void, (Game &game, Ptr<Object_08B0EF1C> out, u32 context, u32 low, u32 high)) {
    copy_built_block(game, out, context, low, high, 0x08B0F608u);
}

GT_FUNCTION(0x08B4C2E4u, store_half_angle_products, Void, (Game &game, u32 out, float first_angle, float second_angle)) {
    half_angle_products(game, out, first_angle, second_angle, 0u, 4u, 8u, 0xCu);
}

GT_FUNCTION(0x08B4C4D0u, store_half_angle_products_swapped, Void, (Game &game, u32 out, float first_angle, float second_angle)) {
    half_angle_products(game, out, first_angle, second_angle, 4u, 0u, 8u, 0xCu);
}

GT_FUNCTION(0x08C58F44u, MoneypunctCache_destroy_and_free, Void, (Game &game, Ptr<Object_08C58EBC> self)) {
    destroy_members_then_free(game, self, methods_08CDBAB8);
}

GT_FUNCTION(0x08C590E4u, MoneypunctInternationalCache_destroy_and_free, Void, (Game &game, Ptr<Object_08C5905C> self)) {
    destroy_members_then_free(game, self, methods_08CDBAC8);
}

} // namespace gt::game
