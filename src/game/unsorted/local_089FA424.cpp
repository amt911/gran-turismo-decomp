// Functions that share the helpers of this file.
#include "gt/globals/08D74.hpp"
#include "gt/types/089F.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/game/typed.hpp"

#include <bit>
#include <cmath>

namespace gt::game {

using namespace structured;

namespace {

float psp_div(float a, float b) {
    if ((a == 0.0f && b == 0.0f) || (std::isinf(a) && std::isinf(b))) return std::bit_cast<float>(0x7FC00000u);
    return a / b;
}

void release_string(Game &game, u32 slot, u32 empty, u32 release, u32 frame_base) {
    const u32 text = word(game, slot);
    const u32 rep = text - 0xCu;
    if (rep == empty) return;
    if (signed_of(exchange_and_add(game, text - 4u, 0xFFFFFFFFu)) > 0) return;
    call_address(game, release, {rep, frame_base});
}

} // namespace

// construct_from_color_values(self, holder) -> self.
// holder's word is the source object (checked against 0x08CA8610 by gt_core_null_object_check). Its virtual slot 0x84 fills the
// temporary at frame+0x14 with an element, and that element's slot 0x78 is asked for a count; the temporary is
// destroyed (gt_core_holder_destroy). With a count of 0 the four floats at frame+0x60 (started as 1.0, word +0x10 = -1) come
// from elements 0..3 of the same source: slot 0x84 into frame+0x10, the element's slot 0x3C gives a value, 0 below zero
// becomes 0.0, 0x100 and above 255.0, and that over 255.0 is the float; then construct_from_single_record(self, frame + 0x60).
// Otherwise an 0x80-byte area from gt_libc_memalign(0x10, 0x80) (frame+0x60 begin, +0x64 end, +0x68 capacity) is set up by
// fill_32byte_vec4_records(area, 4, frame+0x20 {1.0, 1.0, 1.0, 1.0, -1}, frame+2) and four 0x20-byte records are filled from
// elements 0..3 of the source (slot 0x84, then the element's slot 0x7C decides): 1 copies the element's slot 0xC string
// (a value object built by construct_from_key(frame+0x40, string), assigned by Vector4_assign(record, value), record+0x10 = the
// value's word +0x10, the string released like a copy-on-write string, the element's temporary destroyed); 4 fills the
// record's four floats like the single vector above. The record loop's temporary is destroyed after each record. Then
// construct_from_record_range_2(self, frame + 0x60), func_08BE5888(area begin, area end, frame + 0), and the area freed
// (gt_libc_free) when non-zero.
GT_FUNCTION(0x089FA424u, construct_from_color_values, Void, (Game &game, Ptr<Object_089F9D80> self, Ptr<Object_089FA424_1> holder)) {
    GT_FRAME(0xC0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    GT_LOCAL(Object_089FA424_slot_element_at_, local_10, 0x10u);
    GT_LOCAL(Object_089FA424_slot_element_at_, local_14, 0x14u);
    GT_LOCAL(Object_089FA424_slot_element_at_, local_18, 0x18u);
    const auto check = [&](u32 object) {
        if (object == 0u) gt_core_null_object_check(game);
    };
    // An element's slot 0x3C as a float: 0.0 below zero, 1.0 at 0x100 and above, else the value, all over 255.0.
    const auto factor_of = [&](u32 element) {
        const s32 value = signed_of(call_virtual(game, element, 0x3Cu, {element}).v0);
        const float scaled = value < 0 ? 0.0f : (value >= 0x100 ? 255.0f : static_cast<float>(value));
        return psp_div(scaled, 255.0f);
    };
    // The element of the source at `index`, through the temporary at `slot`: slot 0x84, its word checked.
    const auto element_at = [&](Ptr<Object_089FA424_slot_element_at_> slot, u32 index) {
        const u32 source = holder->f0;
        check(source);
        call_virtual(game, source, 0x84u, {slot, source, index});
        const u32 element = slot->f0;
        check(element);
        return element;
    };
    const u32 first = element_at(&local_14, 0u);
    const u32 count = call_virtual(game, first, 0x78u, {first}).v0;
    gt_core_holder_destroy(game, &local_14.f0);
    if (count == 0u) {
        put_float(game, frame.at(0x60u), 1.0f);
        put(game, frame.at(0x70u), 0xFFFFFFFFu);
        put_float(game, frame.at(0x6Cu), 1.0f);
        put_float(game, frame.at(0x68u), 1.0f);
        put_float(game, frame.at(0x64u), 1.0f);
        for (u32 i = 0; i != 4u; ++i) {
            const float factor = factor_of(element_at(&local_10, i));
            put_float(game, frame.at(0x60u) + i * 4u, factor);
            gt_core_holder_destroy(game, &local_10.f0);
        }
        construct_from_single_record(game, self, frame.at(0x60u));
        return;
    }
    put(game, frame.at(0x60u), 0u);
    put(game, frame.at(0x64u), 0u);
    put(game, frame.at(0x68u), 0u);
    const Ptr<Object_08BE6028> area = static_cast<u32>(gt_libc_memalign(game, 0x10u, 0x80u));
    put(game, frame.at(0x68u), area + 0x80u);
    put(game, frame.at(0x60u), area);
    put(game, frame.at(0x64u), area);
    put_float(game, frame.at(0x20u), 1.0f);
    put(game, frame.at(0x30u), 0xFFFFFFFFu);
    put_float(game, frame.at(0x2Cu), 1.0f);
    put_float(game, frame.at(0x28u), 1.0f);
    put_float(game, frame.at(0x24u), 1.0f);
    fill_32byte_vec4_records(game, area, 4u, frame.at(0x20u));
    put(game, frame.at(0x64u), word(game, frame.at(0x60u)) + 0x80u);
    for (u32 record_index = 0; record_index != 4u; ++record_index) {
        const u32 offset = record_index * 0x20u;
        const u32 element = element_at(&local_18, record_index);
        const u32 kind = call_virtual(game, element, 0x7Cu, {element}).v0;
        if (kind == 1u) {
            const u32 reloaded = local_18.f0;  // s0, read again after the 0x7C answer
            const Ptr<Object_089FA424_record> record = word(game, frame.at(0x60u)) + offset;
            check(reloaded);
            call_virtual(game, reloaded, 0x84u, {address_of(local_8), reloaded, 0u});
            const u32 text = local_8;
            check(text);
            call_virtual(game, text, 0xCu, {address_of(local_C), text});  // a1 = the object, as for every slot call here
            construct_from_key(game, frame.at(0x40u), address_of(local_C));
            if (record != frame.at(0x40u)) {
                Vector4_assign(game, record, frame.at(0x40u));
                record->f10 = word(game, frame.at(0x50u));
            }
            release_string(game, address_of(local_C), &g_empty_string_sentinel, 0x08B8542Cu, frame.at(1u));
            gt_core_holder_destroy(game, &local_8);
        } else {
            // The original asks slot 0x7C of the element a second time for the comparison with 4.
            const u32 again = local_18.f0;
            check(again);
            if (call_virtual(game, again, 0x7Cu, {again}).v0 == 4u) {
                for (u32 i = 0; i != 4u; ++i) {
                    const Ptr<float> destination = word(game, frame.at(0x60u)) + offset + i * 4u;
                    const u32 owner = local_18.f0;
                    check(owner);
                    call_virtual(game, owner, 0x84u, {address_of(local_4), owner, i});
                    const u32 value = local_4;
                    check(value);
                    *destination = factor_of(value);
                    gt_core_holder_destroy(game, &local_4);
                }
            }
        }
        gt_core_holder_destroy(game, &local_18.f0);
    }
    construct_from_record_range_2(game, self, frame.at(0x60u));
    func_08BE5888(game, word(game, frame.at(0x60u)), word(game, frame.at(0x64u)));
    const u32 storage = word(game, frame.at(0x60u));
    if (storage != 0u) gt_libc_free(game, storage);
}

} // namespace gt::game
