// Functions that share the helpers of this file.
#include "gt/globals/08CB6.hpp"
#include "gt/globals/08CCD.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/0887.hpp"
#include "gt/types/0897.hpp"
#include "gt/types/0898.hpp"
#include "gt/types/0899.hpp"
#include "gt/types/089D.hpp"
#include "gt/types/089E.hpp"
#include "gt/types/089F.hpp"
#include "gt/types/08A1.hpp"
#include "gt/types/08B5.hpp"
#include "gt/functions/0887.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/0898.hpp"
#include "gt/functions/0899.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08B5.hpp"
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

u32 extract_value(Game &game, u32 stream, u32 tag) {
    GT_FRAME(0x30u);
    constexpr u32 kEmptyRepresentation = &g_empty_string_sentinel;
    GT_LOCAL(u32, value_slot, 4u);
    const u32 descriptor = frame.at(8u);
    const u32 vtable = word(game, stream);
    put(game, frame.at(0xCu), kEmptyRepresentation + 0xCu);
    put(game, frame.at(0x10u), 0xFFFFFFFFu);
    put(game, frame.at(0x14u), address_of(value_slot));
    put(game, descriptor, tag);
    call_pointer(game, word(game, vtable + 8u), {stream, descriptor, vtable});
    const u32 data = word(game, frame.at(0xCu));
    const u32 representation = data - 0xCu;
    put(game, descriptor, methods_08CCD990);
    if (representation != kEmptyRepresentation) {
        const s32 remaining = static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu));
        if (remaining <= 0) String_free_block(game, representation);
    }
    return value_slot;
}

} // namespace

// 0x0887C2F8 (a0 = an object, a1 = an entry, a2 = a pointer to a value; v0 = the new count): while the signed
// halfword count at +0x366 is below 0x30, stores an entry's three words at object + 0x124 + 12 * count: a virtual +0x10
// answer from a1, a1 itself and the value at *a2 (the count re-read each time), then answers count + 1 and bumps the
// halfword. At the limit it answers 0.
GT_FUNCTION(0x0887C2F8u, push_object_entry, Word, (Game &game, Ptr<Object_0887C2BC> object, Ptr<Object_0887C2F8_1> argument1, Ptr<u32> argument2)) {
    GT_FRAME(0x20u);
    const u32 index = sext(object->object_count, 16);
    if (static_cast<s32>(index) >= 0x30) {
        return 0u;
    }
    const u32 answer = call_pointer(game, argument1->f0->f10, {argument1}).v0;
    object->entries[index].f0 = answer;
    object->entries[sext(object->object_count, 16)].f4 = argument1;
    object->entries[sext(object->object_count, 16)].f8 = *argument2;
    const u32 count = object->object_count + 1u;
    object->object_count = count;
    return count;
}

GT_FUNCTION(0x08973898u, mWidget_load_rotate, Void, (Game &game, Ptr<mWidget> self, u32 stream)) {
    const u32 value = extract_value(game, stream, methods_08CCD9F0);
    self->rotate = value;
}

GT_FUNCTION(0x08985238u, MTextSetting_load_shadow, Void, (Game &game, Ptr<Object_08985238> self, u32 stream)) {
    const u32 value = extract_value(game, stream, methods_08CCD9F0);
    self->shadow_value = value;
}

GT_FUNCTION(0x0898D328u, mTextFace_load_blend, Word, (Game &game, Ptr<mTextFace> self, u32 stream)) {
    const u32 value = extract_value(game, stream, methods_08CCD978);
    self->blend = value;
    return value;
}

GT_FUNCTION(0x0899942Cu, mScrollClip_load_scroll_mode, Word, (Game &game, Ptr<mScrollClip> self, u32 stream)) {
    const u32 value = extract_value(game, stream, methods_08CCD978);
    self->scroll_mode = value;
    return value;
}

GT_FUNCTION(0x0899A838u, read_integer_property_2, Word, (Game &game, Ptr<Object_0899A838> self, u32 stream)) {
    const u32 value = extract_value(game, stream, methods_08CCD978);
    self->property_value = value;
    return value;
}

GT_FUNCTION(0x0899B5DCu, mScrollArea_load_inner_pad_top, Word, (Game &game, Ptr<mScrollArea> self, u32 stream)) {
    const u32 value = sext(extract_value(game, stream, methods_08CCD978), 16u);
    self->inner_pad_top = value;
    return value;
}

GT_FUNCTION(0x0899B690u, mScrollArea_load_inner_pad_right, Word, (Game &game, Ptr<mScrollArea> self, u32 stream)) {
    const u32 value = sext(extract_value(game, stream, methods_08CCD978), 16u);
    self->inner_pad_right = value;
    return value;
}

GT_FUNCTION(0x0899B744u, mScrollArea_load_inner_pad_left, Word, (Game &game, Ptr<mScrollArea> self, u32 stream)) {
    const u32 value = sext(extract_value(game, stream, methods_08CCD978), 16u);
    self->inner_pad_left = value;
    return value;
}

GT_FUNCTION(0x089D82C0u, MInterpolatorSection_load_interpolation_mode, Word, (Game &game, Ptr<Object_089D82C0> self, u32 stream)) {
    const u32 value = extract_value(game, stream, methods_08CCD978);
    self->f8 = value;
    return value;
}

GT_FUNCTION(0x089DF7D4u, mImageShape_load_blend_func, Word, (Game &game, Ptr<Object_089DF7D4> self, u32 stream)) {
    const u32 value = extract_value(game, stream, methods_08CCD978);
    self->blend_func = value;
    return value;
}

GT_FUNCTION(0x089E44A4u, mImageFace_load_blur_x, Void, (Game &game, Ptr<mImageFace> self, u32 stream)) {
    const u32 value = extract_value(game, stream, methods_08CCD9F0);
    self->tex_blur_x = value;
}

GT_FUNCTION(0x089F0650u, mGraphFace_load_head_ratio, Void, (Game &game, Ptr<Object_089F0650> self, u32 stream)) {
    const u32 value = extract_value(game, stream, methods_08CCD9F0);
    self->head_ratio = value;
}

GT_FUNCTION(0x089F0704u, mGraphFace_load_head_length, Void, (Game &game, Ptr<mGraphFace> self, u32 stream)) {
    const u32 value = extract_value(game, stream, methods_08CCD9F0);
    self->head_length = value;
}

GT_FUNCTION(0x089F086Cu, mGraphFace_load_graph_type, Word, (Game &game, Ptr<mGraphFace> self, u32 stream)) {
    const u32 value = extract_value(game, stream, methods_08CCD978);
    self->graph_type = value;
    return value;
}

GT_FUNCTION(0x089F0920u, mGraphFace_load_tail_ratio, Void, (Game &game, Ptr<Object_089F0920> self, u32 stream)) {
    const u32 value = extract_value(game, stream, methods_08CCD9F0);
    self->tail_ratio = value;
}

GT_FUNCTION(0x08A1A28Cu, MMovieSetting_load_expand, Word, (Game &game, Ptr<Object_08A1A28C> self, u32 stream)) {
    const u32 value = extract_value(game, stream, methods_08CCD978);
    self->f20 = value;
    return value;
}

} // namespace gt::game
