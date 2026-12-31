// Structured rewrites of functions from 089E4F44 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CA7.hpp"
#include "gt/globals/08CBF.hpp"
#include "gt/globals/08CC8.hpp"
#include "gt/globals/08CC9.hpp"
#include "gt/globals/08CCF.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/0899.hpp"
#include "gt/types/089E.hpp"
#include "gt/types/089F.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/0899.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// mIconBox_handle_direction_key(self, unused, event): if mWidget_dispatch_top_bit_event(self) is non-zero returns it; else reads the key at event+0x28 and for
// the keys 0xFEE4-0xFEE7/0xFF51/0xFF53/0xFF96/0xFF98 stores self[0x1AC] = compute_horizontal_cursor_position(self), and for
// 0xFEE4-0xFEE7/0xFF52/0xFF54/0xFF97/0xFF99 stores self[0x1B0] = compute_vertical_cursor_position(self); returns 1 if either was stored, else 0.
GT_FUNCTION(0x089E4F44u, mIconBox_handle_direction_key, Word, (Game &game, Ptr<mIconBox> self, u32 item, Ptr<Object_089E4F44_2> event)) {
    GT_FRAME(0x10u);
    const u32 busy = mWidget_dispatch_top_bit_event(game, pointer_cast<mWidget>(self), item, event);
    if (busy != 0u) {
        return busy;
    }
    const u32 key = event->key;
    u32 stored = 0u;
    bool first = false;
    switch (key) {
    case 0xFEE4u: case 0xFEE5u: case 0xFEE6u: case 0xFEE7u:
    case 0xFF51u: case 0xFF53u: case 0xFF96u: case 0xFF98u:
        first = true;
        break;
    default:
        break;
    }
    if (first) {
        put(game, self + 0x1ACu, compute_horizontal_cursor_position(game, pointer_cast<Object_089E4EA0>(self)));
        stored = 1u;
    }
    bool second = false;
    switch (key) {
    case 0xFEE4u: case 0xFEE5u: case 0xFEE6u: case 0xFEE7u:
    case 0xFF52u: case 0xFF54u: case 0xFF97u: case 0xFF99u:
        second = true;
        break;
    default:
        break;
    }
    if (second) {
        put(game, self + 0x1B0u, compute_vertical_cursor_position(game, pointer_cast<Object_089E4EC8>(self)));
        stored = 1u;
    }
    return stored;
}

// get_width_minus_margins(self): calls get_rectangle_by_mode(self, 0, 0, out, 0) to fill the float out, then returns out minus the integer
// sum of the two signed halves at self+0x120 and self+0x122 (v0 = the sum, v1 = the +0x122 half).
GT_FUNCTION(0x089E56D4u, get_width_minus_margins, Float, (Game &game, Ptr<Object_089699D8> self)) {
    float out = 0.0f;
    {
        GT_FRAME(0x20u);
        GT_LOCAL(float, local_0, 0u);
        get_rectangle_by_mode(game, pointer_cast<Object_08965BE0>(self), 0u, 0u, &local_0, 0u);
        out = local_0;
    }
    const s32 hi = s16_at(game, self + 0x122u);
    const s32 lo = s16_at(game, self + 0x120u);
    const u32 sum = static_cast<u32>(lo + hi);
    const float whole = static_cast<float>(static_cast<s32>(sum));
    return out - whole;
}

// mIconBox_set_owner_and_reload_object(self): constructor body: mComposite_set_owner_and_reload_object(self); resets the fields at 0x19C..0x1D4 (handles -1, flags 0);
// m = resolve_cached_live_target(self); if m, String_assign(self+0x1E0, m+0x128); then three string lookups with
// Symbol_from_text(tmp, name), lookup_named_value_by_key(self, self+0x184/0x188/0x18C, tmp), Symbol_release(tmp).
GT_FUNCTION(0x089E6520u, mIconBox_set_owner_and_reload_object, Void, (Game &game, Ptr<mIconBox> self, u32 a1)) {
    GT_FRAME(0x20u);
    mComposite_set_owner_and_reload_object(game, pointer_cast<Object_08A02110>(self), a1);
    self->f1D4 = 0xFFFFFFFFu;
    put(game, self + 0x19Cu, 0xFFFFFFFFu);
    put(game, self + 0x1A0u, 0xFFFFFFFFu);
    put(game, self + 0x1ACu, 0xFFFFFFFFu);
    put(game, self + 0x1B0u, 0xFFFFFFFFu);
    put(game, self + 0x1B8u, 0u);
    put(game, self + 0x1BCu, 0xFFFFFFFFu);
    self->f1C8 = 0u;
    self->f1CC = 0xFFFFFFFFu;
    self->first_row = 0u;
    self->last_row = 0xFFFFFFFFu;
    self->f1D0 = 0u;
    const Ptr<Object_089E6520_source> source = resolve_cached_live_target(game, pointer_cast<Object_089BD4DC>(self));
    if (source != 0u) String_assign(game, address_of(self->text), address_of(source->text));
    static constexpr u32 kNames[3] = {text_08CA7A1C, text_08CA7A2C, text_08CA7A3C};
    static constexpr u32 kFields[3] = {0x184u, 0x188u, 0x18Cu};
    const u32 temps[3] = {frame.at(8u), frame.at(4u), frame.at(0u)};
    for (unsigned i = 0u; i < 3u; ++i) {
        Symbol_from_text(game, temps[i], kNames[i]);
        lookup_named_value_by_key(game, pointer_cast<Object_08A7BFD0>(self), self + kFields[i], temps[i]);
        Symbol_release(game, temps[i]);
    }
}

// mIconBox_destroy(self): destructor: sets vtables 0x08CC93B0/+0 and 0x08CC9608/+0x38; releases the reference-counted string at
// +0x1E0 (body at pointer-0xC, count at pointer-4, free when <= 0); destroys holders +0x190/+0x18C/+0x188/+0x184;
// clears the 12-byte entries between +0x168 and +0x180 (destroy_listbox_vector_holders then free_memory if allocated); destroys +0x15C;
// then destroy_iconbox_base(self).
GT_FUNCTION(0x089E68F8u, mIconBox_destroy, Word, (Game &game, Ptr<mIconBox> self)) {
    GT_FRAME(0x20u);
    const u32 text = self->text;
    self->method_table = methods_of_mIconBox;
    self->secondary_method_table = methods_08CC9608;
    const u32 body = text - 0xCu;
    if (body != &g_empty_string_sentinel) {
        const u32 count = exchange_and_add(game, text - 4u, 0xFFFFFFFFu);
        if (static_cast<s32>(count) <= 0) String_free_block(game, body);
    }
    gt_core_holder_destroy(game, self + 0x190u);
    gt_core_holder_destroy(game, address_of(self->f18C));
    gt_core_holder_destroy(game, self + 0x188u);
    const Ptr<Object_089E8408_current> stop = self + 0x168u;
    gt_core_holder_destroy(game, self + 0x184u);
    u32 cursor = self + 0x180u;
    while (cursor != stop) {
        cursor -= 0xCu;
        destroy_listbox_vector_holders(game, Ptr<Object_089E67FC_cursor>(cursor)->f0, Ptr<Object_089E67FC_cursor>(cursor)->f4, frame.at(0u));
        const u32 begin = Ptr<Object_089E67FC_cursor>(cursor)->f0;
        if (begin != 0u) free_memory(game, begin);
    }
    gt_core_holder_destroy(game, address_of(self->holder));
    return destroy_iconbox_base(game, self);
}

// get_cell_gap_y(self, index_word, row): index = get_cell_index(self, index_word, row); if index is in [0, get_item_count(self)) returns the
// float at get_current_array_element_2(self, index)+0x1C, otherwise self[0x164].
GT_FUNCTION(0x089E8340u, get_cell_gap_y, Float, (Game &game, Ptr<Object_089699D8> self, u32 index_word, u32 row)) {
    GT_FRAME(0x10u);
    const s32 index = static_cast<s32>(get_cell_index(game, pointer_cast<mIconBox>(self), index_word, row));
    if (index < 0) {
        return self->source.f14;
    }
    const s32 count = static_cast<s32>(get_item_count(game, self));
    if (index >= count) {
        return self->source.f14;
    }
    const Ptr<Object_089E8340_entry> entry = get_current_array_element_2(game, self, static_cast<u32>(index));
    return entry->cell_gap_y;
}

// get_cell_gap_x(self, index_word, row): index = get_cell_index(self, index_word, row); if index is in [0, get_item_count(self)) returns the
// float at get_current_array_element_2(self, index)+0x18, otherwise self[0x160].
GT_FUNCTION(0x089E83A4u, get_cell_gap_x, Float, (Game &game, Ptr<Object_089699D8> self, u32 index_word, u32 row)) {
    GT_FRAME(0x10u);
    const s32 index = static_cast<s32>(get_cell_index(game, pointer_cast<mIconBox>(self), index_word, row));
    if (index < 0) {
        return self->source.f8[0u].f8;
    }
    const s32 count = static_cast<s32>(get_item_count(game, self));
    if (index >= count) {
        return self->source.f8[0u].f8;
    }
    const Ptr<Object_089E83A4_entry> entry = get_current_array_element_2(game, self, static_cast<u32>(index));
    return entry->cell_gap_x;
}

// mIconBox_construct(self): constructor: builds the base mScrollArea_construct(self), sets vtables +0/+0x38, initialises the fields
// 0x12C..0x158 (scales 1.0/0.5/0.2, sizes 16.0, handles -1), builds the members at +0x15C and +0x190 with 0x08CF6ED8 and
// the holders +0x184..+0x18C, then tail-calls mWidget_set_pack_children(self, 1).
GT_FUNCTION(0x089E8ADCu, mIconBox_construct, Void, (Game &game, Ptr<mIconBox> self)) {
    {
        GT_FRAME(0x10u);
        mScrollArea_construct(game, pointer_cast<mScrollArea>(self));
        const u32 flags = (self->flags | 0x1u) & ~0x1Eu;
        self->method_table = methods_of_mIconBox;
        self->secondary_method_table = methods_08CC9608;
        self->interpolate_ratio = float_of(0x3E4CCCCDu);
        self->flags = flags;
        self->step_min[1u] = 1u;
        self->v_magnify = 1.0f;
        self->y_scroll_point = 0.5f;
        self->step_min[0u] = 1u;
        self->h_magnify = 1.0f;
        self->x_scroll_point = 0.5f;
        self->x_alignment = 0u;
        self->y_alignment = 0u;
        self->column_count = 0u;
        self->row_count = 0u;
        func_08969188(game, address_of(self->holder), &g_empty_holder);
        self->f164 = 16.0f;
        self->f160 = 16.0f;
        for (u32 i = 0u; i < 2u; ++i) {
            const u32 at = self + 0x168u + 0xCu * i;
            put(game, at + 0x0u, 0u);
            put(game, at + 0x4u, 0u);
            put(game, at + 0x8u, 0u);
        }
        self->cursor.f0 = 0u;
        Holder_make_empty(game, self + 0x184u);
        Holder_make_empty(game, self + 0x188u);
        Holder_make_empty(game, self + 0x18Cu);
        func_08969188(game, self + 0x190u, &g_empty_holder);
        const u32 bits = self->fE0 & ~0x1000000u;
        self->f1D4 = 0xFFFFFFFFu;
        self->text = &g_empty_string_table;
        self->fE0 = bits;
        self->f194 = 0u;
        put(game, self + 0x198u, 0u);
        for (u32 at = 0x19Cu; at <= 0x1B0u; at += 4u) put(game, self + at, 0xFFFFFFFFu);
        put(game, self + 0x1B8u, 0u);
        put(game, self + 0x1BCu, 0xFFFFFFFFu);
        self->first_row = 0u;
        self->last_row = 0xFFFFFFFFu;
        self->f1C8 = 0u;
        self->f1CC = 0xFFFFFFFFu;
        self->f1D0 = 0u;
        self->state = 0u;
        self->needs_update = 0u;
    }
    mWidget_set_pack_children(game, pointer_cast<Object_08808D54>(self), 1u);
}

// mHBox_construct_2(self): calls the base mDBox_construct(self, 0), then sets the vtable words at +0x38 (0x08CC89B0) and +0
// (0x08CC8758).
GT_FUNCTION(0x089ED504u, mHBox_construct_2, Word, (Game &game, Ptr<mHBox> self)) {
    GT_FRAME(0x10u);
    mDBox_construct(game, pointer_cast<mDBox>(self), 0u);
    self->secondary_method_table = methods_08CC89B0;
    self->method_table = methods_of_mHBox;
    return methods_08CC89B0;
}

// mGraphFace_destroy_and_free(self): sets vtables 0x08CBF080/+0 and 0x08CBF2BC/+0x38; destroys holders +0x244 and +0x240; releases the
// strings at +0x23C and +0x238 (shared empty body 0x08D74FD0 is skipped; count exchange_and_add(body-4, -1) <= 0 frees with
// String_free_block(body, scratch)); mImageFace_destroy_2(self); then free_memory(self, 0xE70, 4).
GT_FUNCTION(0x089EF8A8u, mGraphFace_destroy_and_free, Void, (Game &game, Ptr<mGraphFace> self)) {
    GT_FRAME(0x20u);
    self->method_table = methods_of_mGraphFace;
    self->secondary_method_table = methods_08CBF2BC;
    gt_core_holder_destroy(game, self + 0x244u);
    gt_core_holder_destroy(game, self + 0x240u);
    const u32 first = self->string;
    if (first - 0xCu != &g_empty_string_sentinel) {
        const u32 count = exchange_and_add(game, first - 4u, 0xFFFFFFFFu);
        if (static_cast<s32>(count) <= 0) String_free_block(game, first - 0xCu);
    }
    const u32 second = self->text[0u];
    if (second - 0xCu != &g_empty_string_sentinel) {
        const u32 count = exchange_and_add(game, second - 4u, 0xFFFFFFFFu);
        if (static_cast<s32>(count) <= 0) String_free_block(game, second - 0xCu);
    }
    mImageFace_destroy_2(game, pointer_cast<mImageFace>(self));
    free_memory(game, self);
}

// func_089F0054(object): String_assign(object+0x23C); builds a scratch holder at sp with func_089E4C14(sp, 0x08CF6ED8);
// unless object+0x244 is that scratch, assigns it with gt_core_holder_reset(object+0x244, *sp); destroys the scratch; clears
// bit 7 of object[0x60] and returns that word.
GT_FUNCTION(0x089F0054u, func_089F0054, Void, (Game &game, Ptr<Object_089F0054> object, Ptr<u32> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, slot, 0u);
    String_assign(game, address_of(object->string), source);
    const u32 entry = object + 0x244u;
    func_089E4C14(game, &slot, &g_empty_holder);
    if (entry != address_of(slot)) gt_core_holder_reset(game, entry, slot);
    gt_core_holder_destroy(game, &slot);
    const u32 flags = with_bit_field(object->f60, 0u, 7u, 1u);
    object->f60 = flags;
}

// mFrameImageFace_construct(object): constructor: mImageFace_construct_2(object); sets vtables 0x08CC8288/+0 and 0x08CC84C4/+0x38; fills the
// words +0x22C..+0x248 with 0x08D74FDC; func_089E4C14(object+off, 0x08CF6ED8) for off 0x24C..0x268; +0x26C and +0x270 get
// 16.0f, +0x274 gets 0.
GT_FUNCTION(0x089F3B58u, mFrameImageFace_construct, Void, (Game &game, Ptr<Object_089E1C90> object)) {
    GT_FRAME(0x10u);
    mImageFace_construct_2(game, pointer_cast<mImageFace>(object));
    object->method_table = pointer_cast<Object_089F177C_table>(methods_of_mFrameImageFace);
    object->secondary_method_table = methods_08CC84C4;
    for (u32 off = 0x22Cu; off <= 0x248u; off += 4u) put(game, object + off, &g_empty_string_table);
    for (u32 off = 0x24Cu; off <= 0x268u; off += 4u) {
        func_089E4C14(game, object + off, &g_empty_holder);
    }
    put_float(game, object + 0x270u, 16.0f);
    put(game, object + 0x274u, 0u);
    put_float(game, object + 0x26Cu, 16.0f);
}

// construct_variant(self, source): calls the base Class_08CCF8B0_construct(self), sets vtable 0x08CCFB80 at +0 and copies the word at
// source+0x14C to self+0x20.
GT_FUNCTION(0x089F531Cu, construct_variant, Word, (Game &game, Ptr<Object_089F51E4> self, Ptr<Object_089F531C_1> source)) {
    GT_FRAME(0x10u);
    Class_08CCF8B0_construct(game, pointer_cast<Object_089E4AEC>(self), source);
    self->method_table = methods_08CCFB80;
    self->held_object = source->held_object;
    return methods_08CCFB80;
}

} // namespace gt::game
