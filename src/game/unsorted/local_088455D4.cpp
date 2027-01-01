// Functions that share the helpers of this file.
#include "gt/globals/08CBD.hpp"
#include "gt/globals/08CBE.hpp"
#include "gt/globals/08CCD.hpp"
#include "gt/globals/08D41.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/0884.hpp"
#include "gt/types/089E.hpp"
#include "gt/types/08A0.hpp"
#include "gt/types/08AE.hpp"
#include "gt/functions/0884.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/sound.hpp"
#include "gt/platform/threads.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 sext(u32 value, unsigned bits) {
    const unsigned shift = 32u - bits;
    return static_cast<u32>(static_cast<s32>(value << shift) >> shift);
}

struct StreamSlots {
    u32 value;
    u32 descriptor;
    u32 text;
};

constexpr StreamSlots kByteSlots{1u, 4u, 8u};

constexpr StreamSlots kWideSlots{4u, 0xCu, 0x10u};

void read_stream(Game &game, u32 stream, Frame &frame, const StreamSlots &slots, u32 tag, bool vtable_in_a2 = true) {
    u32 answer = 0u;
    constexpr u32 kEmptyRepresentation = &g_empty_string_sentinel;
    const u32 descriptor = frame.at(slots.descriptor);
    const u32 vtable = word(game, stream);
    put(game, frame.at(slots.text), kEmptyRepresentation + 0xCu);
    put(game, frame.at(slots.text + 4u), 0xFFFFFFFFu);
    put(game, frame.at(slots.text + 8u), frame.at(slots.value));
    put(game, descriptor, tag);
    answer = word(game, vtable + 8u);
    if (vtable_in_a2) call_pointer(game, answer, {stream, descriptor, vtable});
    else call_address(game, answer, {stream, descriptor});
    const u32 data = word(game, frame.at(slots.text));
    put(game, descriptor, methods_08CCD990);
    {
        const u32 representation = data - 0xCu;
        if (representation != kEmptyRepresentation) {
            const s32 remaining = static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu));
            if (remaining <= 0) String_free_block(game, representation);
        }
    }
}

} // namespace

// Sets up the object at a0 from the source a1: vtable 0x08CBD788, a buffer from 0x08B62344(8) that 0x08893F7C and 0x08893C40 fill,
// stored at +0x14; the global string 0x08D751A8 (made with 0x08B6441C / 0x08B64494 while the byte at 0x08D751A0 is 0) goes to +0x18.
GT_FUNCTION(0x088455D4u, mGadgetCondition_construct_2, Void, (Game &game, Ptr<mGadgetCondition> self, u32 source)) {
    GT_FRAME(0x10u);
    {
        SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
    }
    self->method_table = methods_of_mGadgetCondition;
    const u32 buffer = static_cast<u32>(operator_new(game, 8u));
    Class_08CC1DA8_construct_2(game, buffer);
    copy_array_contents(game, buffer, source);
    self->f14.f0 = buffer;
    if (sext(u8_at(game, &g_gadget_condition_is_ready), 8) == 0u) {
        const u32 present = static_cast<u32>(cxa_guard_acquire(game, &g_gadget_condition_is_ready));
        if (present != 0u) {
            g_gadget_condition_methods = methods_08CBEC38;
            cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_gadget_condition_is_ready));
        }
    }
    self->f14.f4 = &g_gadget_condition_methods;
}

GT_FUNCTION(0x08971A00u, mWidget_load_pack_reverse, Word, (Game &game, Ptr<Object_08965BE0> self, u32 stream)) {
    Frame frame(game, 0x30u);
    read_stream(game, stream, frame, kByteSlots, methods_08CCD9C0);
    const u32 answer = u8_at(game, frame.at(1u));
    return mWidget_set_pack_side(game, self, answer == 0u ? 0u : 3u);
}

GT_FUNCTION(0x08975FDCu, read_and_set_start_values, Word, (Game &game, Ptr<Object_08974618> self, u32 stream)) {
    Frame frame(game, 0x40u);
    read_stream(game, stream, frame, kWideSlots, methods_08CCDA08, false);
    return set_all_start_values(game, self, frame.at(4u));
}

GT_FUNCTION(0x089EBF78u, mIconBox_load_adjust_scale, Word, (Game &game, Ptr<mIconBox> self, u32 stream)) {
    Frame frame(game, 0x30u);
    read_stream(game, stream, frame, kByteSlots, methods_08CCD9C0);
    const u32 flag = u8_at(game, frame.at(1u)) != 0u ? 1u : 0u;
    const u32 flags = self->flags;
    const u32 value = (flags & ~(1u << 3u)) | (flag << 3u);
    self->flags = value;
    return flag;
}

GT_FUNCTION(0x089EC038u, mIconBox_load_keep_scroll_point, Word, (Game &game, Ptr<mIconBox> self, u32 stream)) {
    Frame frame(game, 0x30u);
    read_stream(game, stream, frame, kByteSlots, methods_08CCD9C0);
    const u32 flag = u8_at(game, frame.at(1u)) != 0u ? 1u : 0u;
    const u32 flags = self->flags;
    const u32 value = (flags & ~(1u << 2u)) | (flag << 2u);
    self->flags = value;
    return flag;
}

GT_FUNCTION(0x089EC0F8u, mIconBox_load_repeat, Word, (Game &game, Ptr<mIconBox> self, u32 stream)) {
    Frame frame(game, 0x30u);
    read_stream(game, stream, frame, kByteSlots, methods_08CCD9C0);
    const u32 flag = u8_at(game, frame.at(1u)) != 0u ? 1u : 0u;
    const u32 flags = self->flags;
    const u32 value = (flags & ~(1u << 1u)) | (flag << 1u);
    self->flags = value;
    return flag;
}

// Reads a byte from the stream stream into bit 0 of the word at self + 0x150 (the flag helper).
// Reads a byte from the stream stream (tag 0x08CCD9C0) and sets bit 0 of the word at self + 0x150 to (byte != 0).
GT_FUNCTION(0x089EC1B8u, mIconBox_load_focus_active, Word, (Game &game, Ptr<mIconBox> self, u32 stream)) {
    Frame frame(game, 0x30u);
    read_stream(game, stream, frame, kByteSlots, methods_08CCD9C0);
    const u32 flag = u8_at(game, frame.at(1u)) != 0u ? 1u : 0u;
    const u32 flags = self->flags;
    const u32 value = (flags & ~(1u << 0u)) | (flag << 0u);
    self->flags = value;
    return flag;
}

GT_FUNCTION(0x08A0A7ACu, mColorFace_load_color_emission, Word, (Game &game, Ptr<Object_08A0A7AC> self, u32 stream)) {
    Frame frame(game, 0x30u);
    read_stream(game, stream, frame, kByteSlots, methods_08CCD9C0);
    const u32 flag = u8_at(game, frame.at(1u)) != 0u ? 1u : 0u;
    const u32 flags = self->emission_flags;
    const u32 value = (flags & ~(1u << 0u)) | (flag << 0u);
    self->emission_flags = value;
    return flag;
}

// Reads a byte from the stream stream into bit 1 of the word at self + 0x1A0 (the flag helper).
GT_FUNCTION(0x08A0AC10u, mColorFace_load_color_shadow, Word, (Game &game, Ptr<Object_08A0AC10> self, u32 stream)) {
    Frame frame(game, 0x30u);
    read_stream(game, stream, frame, kByteSlots, methods_08CCD9C0);
    const u32 flag = u8_at(game, frame.at(1u)) != 0u ? 1u : 0u;
    const u32 flags = self->shadow_flags;
    const u32 value = (flags & ~(1u << 1u)) | (flag << 1u);
    self->shadow_flags = value;
    return flag;
}

// Object byte +0x34 (signed) that is not negative: func_08C7AB38(byte), func_08C7A988(0x2710), the byte becomes -1, and the
// handle at 0x08D41AD0+0x474 is released (func_08C7AA20). The halfword +0x30 then drops one of the counters at +0x48C (0x1000)
// or +0x488 (0x1001) before func_08C7AA08 releases the handle again. Otherwise the byte is returned unchanged.
GT_FUNCTION(0x08AEC800u, release_atrac_id_2, Void, (Game &game, Ptr<Object_08AEC6F8> self)) {
    const Ptr<Object_08AEC800_base> base = pointer_cast<Object_08AEC800_base>(&g_08D41AD0);
    GT_FRAME(0x10u);
    const s32 index = static_cast<s32>(sext(self->slot, 8));
    if (index < 0) return;
    platform::atrac_release_atrac_id(game, index);
    platform::delay_thread(game, 0x2710u);
    self->slot = 0xFFu;
    platform::wait_semaphore(game, base->f474, 1, 0u);
    const s32 kind = static_cast<s32>(sext(u16(self->atrac_code), 16));
    if (kind == 0x1000) base->f48C -= 1u;
    else if (kind == 0x1001) base->count_1001 -= 1u;
    platform::signal_semaphore(game, base->f474, 1);
}

} // namespace gt::game
