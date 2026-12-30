// Functions that share the helpers of this file.
#include "gt/globals/08CA3.hpp"
#include "gt/globals/08CA6.hpp"
#include "gt/globals/08CA8.hpp"
#include "gt/globals/08CB0.hpp"
#include "gt/globals/08CB1.hpp"
#include "gt/globals/08CB2.hpp"
#include "gt/globals/08CCD.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/088D.hpp"
#include "gt/types/088E.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088E.hpp"
#include "gt/functions/0898.hpp"
#include "gt/functions/0899.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 sext(u32 value, unsigned bits) {
    const unsigned shift = 32u - bits;
    return static_cast<u32>(static_cast<s32>(value << shift) >> shift);
}

void drop_string_reference(Game &game, Frame &frame, u32 data, u32 empty_text, u32 destroy) {
    const u32 representation = data - 0xCu;
    if (representation == empty_text) return;
    const s32 remaining = static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu));
    if (remaining <= 0) call_address(game, destroy, {representation, frame.at(0u)});
}

// 0x08991794 and five copies: asks the object a0 (virtual +0x108) to fill the frame slot at sp + 4 from `label`, releases the
// string, makes a new object with `creator`, releases the one held at self + 0x38 (0x08A5B930) and stores the new one there
// (0x08A5BA08 first touches it).
u32 replace_member_object(Game &game, u32 self, u32 label, u32 creator) {
    u32 returned = 0u;
    u32 answer = 0u;
    constexpr u32 kEmptyStreamText = &g_empty_string_sentinel;
    Frame frame(game, 0x20u);
    const u32 text = frame.at(4u);
    const u32 method = word(game, word(game, self) + 0x108u);
    String_from_text(game, text, label, frame.at(1u));
    call_address(game, method, {self, text});
    const u32 data = word(game, text);
    drop_string_reference(game, frame, data, kEmptyStreamText, 0x08B8542Cu);
    {
        const u32 result = call_address(game, creator, {}).v0;
        answer = result;
    }
    const u32 created = answer;
    if (created != 0u) gt_core_object_retain_weak(game, created);
    const u32 previous = word(game, self + 0x38u);
    returned = previous;
    if (previous != 0u) returned = gt_core_object_release_weak(game, previous);
    put(game, self + 0x38u, created);
    return returned;
}

// 0x08982268 / 0x08982330 / 0x0899F764 / 0x0899F82C: when the component at self + `offset` is set, gets the owner slot (0x08A98C1C
// into sp + 0xC), looks the owner's list (+0x14) up for self (0x08A76AAC), copies it into a0 when it is not the slot at sp + 8
// (0x08A5BAD8), and runs the handler a1 over the component (0x0899C97C, 0x089A9324) before releasing the three slots.
void run_component_handler(Game &game, u32 self, u32 handler, u32 offset) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, owner_slot, 0xCu);
    const u32 component = word(game, self + offset);
    if (component == 0u) return;
    ArrayObject_make(game, &owner_slot, 1u);
    const u32 owner = owner_slot;
    const u32 list = word(game, owner + 0x14u);
    local_4 = self;
    Holder_copy_2(game, address_of(local_8), address_of(local_4));
    if (list != address_of(local_8)) gt_core_holder_reset(game, list, local_8);
    gt_core_holder_destroy(game, &local_8);
    add_new_script_event_2(game, address_of(local_0), handler, self, self + offset, address_of(owner_slot));
    func_089A9324(game, handler, &local_0);
    gt_core_holder_destroy(game, &local_0);
    gt_core_holder_destroy(game, &owner_slot);
}

// 0x08A0E0F4 / 0x08A0E1BC: reads one value from the stream a1 (virtual +8 with a descriptor tagged 0x08CCD978 and a temporary
// string that points at the value in the frame slot at sp + 4), drops the string and passes the value to two calls on self.
u32 apply_stream_value_twice(Game &game, u32 self, u32 stream, u32 first, u32 second) {
    constexpr u32 kEmptyStreamText = &g_empty_string_sentinel;
    Frame frame(game, 0x30u);
    const u32 vtable = word(game, stream);
    put(game, frame.at(0xCu), kEmptyStreamText + 0xCu);
    put(game, frame.at(0x10u), 0xFFFFFFFFu);
    put(game, frame.at(0x14u), frame.at(4u));
    put(game, frame.at(8u), methods_08CCD978);
    call_address(game, word(game, vtable + 8u), {stream, frame.at(8u), vtable});
    const u32 data = word(game, frame.at(0xCu));
    put(game, frame.at(8u), methods_08CCD990);
    drop_string_reference(game, frame, data, kEmptyStreamText, 0x08B8542Cu);
    const u32 value = word(game, frame.at(4u));
    call_address(game, first, {self, value});
    return call_address(game, second, {self, value}).v0;
}

} // namespace

// 0x088E8394: when a0's link at +0x2E4 is valid (its byte +0 is not -1, its byte +0x37 is set, a0's kind at +4 is not 3) and the object
// 0x088E7EA0 returns (byte +5 set) has the link's +0x14 word as its first word, not equal to the kind: stores that word into *a1 and
// returns 1, unless the word is 1, where it returns 1 only when the object's byte +4 equals the link's byte +0x3F. Otherwise 0.
GT_FUNCTION(0x088E8394u, validate_qualifying_car_record, Word, (Game &game, Ptr<Object_088E7E94> self, Ptr<Object_088E8394_1> out)) {
    GT_FRAME(0x20u);
    u32 result = 0u;
    const Ptr<Object_088E82AC_mirror> link = pointer_cast<Object_088E82AC_mirror>(self->attached_vector);
    const u32 kind = self->entry_type;
    if (link != 0u && kind != 3u && sext(link->f0, 8) != 0xFFFFFFFFu && sext(link->f37, 8) != 0u) {
        const Ptr<Object_088E8394_answer> answer = get_sum_if_set(game, self);
        const Ptr<Object_088E8394_answer> object = answer;
        if (object != 0u && sext(object->f5, 8) != 0u) {
            const u32 expected = link->f14;
            const u32 object_word = object->f0;
            if (object_word == expected && kind != object_word) {
                out->f0 = object_word;
                if (object_word != 1u) {
                    result = 1u;
                } else {
                    result = u32(object->f4) == sext(u8_at(game, self->attached_vector + 0x3Fu), 8) ? 1u : 0u;
                }
            }
        }
    }
    return result;
}

GT_FUNCTION(0x08982268u, func_08982268, Void, (Game &game, Ptr<mToolTipFace> self, Ptr<Object_08809BB0_1> handler)) {
    run_component_handler(game, self, handler, 0x1F4u);
}

GT_FUNCTION(0x08982330u, func_08982330, Void, (Game &game, Ptr<mToolTipFace> self, Ptr<Object_08809BB0_1> handler)) {
    run_component_handler(game, self, handler, 0x1F8u);
}

// 0x08991794: replace_member_object with label 0x08CA3FBC and creator 0x08A76A94 (see above).
GT_FUNCTION(0x08991794u, mSyncTimer_register_members, Word, (Game &game, Ptr<Object_08991794> self)) {
    return replace_member_object(game, self, text_08CA3FBC, 0x08A76A94u);
}

GT_FUNCTION(0x0899F764u, run_first_component_handler, Void, (Game &game, Ptr<mScaleBar> self, Ptr<Object_08809BB0_1> handler)) {
    run_component_handler(game, self, handler, 0x168u);
}

GT_FUNCTION(0x0899F82Cu, run_second_component_handler, Void, (Game &game, Ptr<mScaleBar> self, Ptr<Object_08809BB0_1> handler)) {
    run_component_handler(game, self, handler, 0x16Cu);
}

GT_FUNCTION(0x089C84D8u, mUpdateContextPSP_register_members, Word, (Game &game, Ptr<Object_08991794> self)) {
    return replace_member_object(game, self, text_08CA6614, 0x0897721Cu);
}

// mSyncTimer_register_members with other constants:
GT_FUNCTION(0x089C85ACu, mRenderContextPSP_register_members, Word, (Game &game, Ptr<Object_08991794> self)) {
    return replace_member_object(game, self, text_08CA6628, 0x089A88B8u);
}

GT_FUNCTION(0x089D4D6Cu, mLeaveEvent_register_members, Word, (Game &game, Ptr<Object_08991794> self)) {
    return replace_member_object(game, self, text_08CA6CBC, 0x089FEDFCu);
}

GT_FUNCTION(0x089FE04Cu, mEnterEvent_register_members, Word, (Game &game, Ptr<Object_08991794> self)) {
    return replace_member_object(game, self, text_08CA88A8, 0x089FEDFCu);
}

// 0x089FEA10: replace_member_object with label 0x08CA8928 and creator 0x08A0CF80 (see above).
GT_FUNCTION(0x089FEA10u, mDBox_register_members, Word, (Game &game, Ptr<Object_08991794> self)) {
    return replace_member_object(game, self, text_08CA8928, 0x08A0CF80u);
}

GT_FUNCTION(0x089FEE9Cu, mCrossingEvent_register_members, Word, (Game &game, Ptr<Object_08991794> self)) {
    return replace_member_object(game, self, text_08CA8998, 0x08965418u);
}

// 0x08A0E0F4: apply_stream_value_twice (above) with the two calls 0x08A0D4F8 and 0x08A0D024.
GT_FUNCTION(0x08A0E0F4u, apply_stream_value_twice_2, Word, (Game &game, u32 self, u32 stream)) {
    return apply_stream_value_twice(game, self, stream, 0x08A0D4F8u, 0x08A0D024u);
}

GT_FUNCTION(0x08A0E1BCu, mBox_load_border_width, Word, (Game &game, u32 self, u32 stream)) {
    return apply_stream_value_twice(game, self, stream, 0x08A0D4B0u, 0x08A0D4D4u);
}

GT_FUNCTION(0x08A5D0BCu, hVariable_register_members, Word, (Game &game, Ptr<Object_08991794> self)) {
    return replace_member_object(game, self, text_08CB0060, 0x08A76A94u);
}

GT_FUNCTION(0x08A7B358u, hModuleVariable_register_members, Word, (Game &game, Ptr<Object_08991794> self)) {
    return replace_member_object(game, self, text_08CB129C, 0x08A5CF74u);
}

GT_FUNCTION(0x08A8A720u, hElementVariable_register_members, Word, (Game &game, Ptr<Object_08991794> self)) {
    return replace_member_object(game, self, text_08CB1BD8, 0x08A5CF74u);
}

GT_FUNCTION(0x08A906F8u, hCode_register_members, Word, (Game &game, Ptr<Object_08991794> self)) {
    return replace_member_object(game, self, text_08CB1E64, 0x08A76A94u);
}

GT_FUNCTION(0x08A9B808u, hAny_register_members, Word, (Game &game, Ptr<Object_08991794> self)) {
    return replace_member_object(game, self, text_08CB2540, 0x08A76A94u);
}

} // namespace gt::game
