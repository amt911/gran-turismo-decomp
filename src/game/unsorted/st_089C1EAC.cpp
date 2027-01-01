// Structured rewrites of functions from 089C1EAC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C8C.hpp"
#include "gt/globals/08CCD.hpp"
#include "gt/globals/08D69.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/0897.hpp"
#include "gt/types/089C.hpp"
#include "gt/types/089D.hpp"
#include "gt/types/089F.hpp"
#include "gt/types/08A1.hpp"
#include "gt/types/08C0.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089C1EAC {

using namespace gt::game::structured;

namespace {

// The FPU's add and multiply keep the first operand's NaN (quieted) when both are NaN, so the host compiler must not commute them.
static float add_ordered_r290(float a, float b) { return std::isnan(a) ? float_of(bits_of(a) | 0x00400000u) : a + b; }
static float mul_ordered_r290(float a, float b) { return std::isnan(a) ? float_of(bits_of(a) | 0x00400000u) : psp_mul(a, b); }

} // namespace

} // namespace st_089C1EAC
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_089C1EAC;

// Moves the float at a0 toward the float at a1 by the fraction f12, and snaps it to the target when closer than 0.01.
GT_FUNCTION(0x089C1EACu, approach_value_by_fraction, Void, (Game &game, Ptr<float> value_address, Ptr<float> target_address, float fraction)) {
    const float target = *target_address;
    const float current = *value_address;
    if (current == target) return;
    const float moved = add_ordered_r290(current, mul_ordered_r290(target - current, fraction));
    *value_address = moved;
    const float target_again = *target_address;
    if (std::fabs(moved - target_again) < float_of(0x3C23D70Au)) *value_address = target_again;
}

// As 0x089C3CF0 with the offsets swapped: adds factor * (self[0xC], self[0x10]) to (self[0], self[4]); angle_degrees = factor * y.
GT_FUNCTION(0x089C3D4Cu, shear_first_axis_by_angle, Void, (Game &game, Ptr<Object_089C3CF0> self, float angle_degrees)) {
    GT_FRAME(0x10u);
    Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    const float scale = compute_tangent(game, mul_ordered_r290(angle_degrees, float_of(0x3C8EFA35u)));
    const float x = self->m10;
    const float y = self->m11;
    const float vx = self->m00;
    const float dx = mul_ordered_r290(scale, x);
    const float dy = mul_ordered_r290(scale, y);
    const float vy = self->m01;
    self->m00 = add_ordered_r290(vx, dx);
    self->m01 = add_ordered_r290(vy, dy);
}

// Destructor part: stores the vtable 0x08CCD338, calls the first entry of the table held at this+0x240 (unless that member
// is the inline one at this+0x4D0), destroys this+0x208, then tail-calls 0x08978B04(this).
GT_FUNCTION(0x089C69FCu, mUpdateContextPSP_destroy_2, Word, (Game &game, Ptr<Object_089771F4> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = pointer_cast<Object_08977320_table>(methods_of_mUpdateContextPSP);
        const Ptr<Object_08A18764> member = self + 0x240u;
        if (member != 0u && member != self + 0x4D0u) {
            const Ptr<Object_089C69FC_table> table = member->method_table;
            low_word_before(game, table);
            call_address(game, table->callback, {member});
        }
        Class_08CD9588_destroy(game, address_of(self->f208));
    }
    return release_update_context_reference(game, pointer_cast<mUpdateContext>(self));
}

// Copies a 0xEC-byte record filled by 0x08B32FDC from the frame into a second stack buffer, then formats it with the
// virtual +0x10 of the global object 0x08D691B4 and the returned formatter, and hands the text (or the empty string
// 0x08C8CC2C) to 0x08B85EB8(object, text, buf). Returns `object`.
GT_FUNCTION(0x089C6BD8u, mUpdateContextPSP_format_id_string, Word, (Game &game, Ptr<Object_089771F4> object)) {
    GT_FRAME(0x210u);
    u32 from = frame.at(0x110u);
    const u32 source_end = frame.at(0x1F8u);
    Class_08CDA840_build_id_request_packet(game, from, &g_id_request_packet);
    u32 to = frame.at(0x22u);
    u32 last = 0u;
    do {
        const u32 first = u16_at(game, from);
        const u32 second = u16_at(game, from + 0x2u);
        const u32 third = u16_at(game, from + 0x4u);
        last = u16_at(game, from + 0x6u);
        put16(game, to, first);
        put16(game, to + 0x2u, second);
        put16(game, to + 0x4u, third);
        put16(game, to + 0x6u, last);
        from += 0x8u;
        to += 0x8u;
    } while (from != source_end);
    const u32 tail_first = u16_at(game, from);
    const u32 tail_second = u16_at(game, from + 0x2u);
    put16(game, to, tail_first);
    put16(game, to + 0x2u, tail_second);
    put8(game, to + 0x4u, u8_at(game, from + 0x4u));
    const u32 half = u16_at(game, frame.at(0x24u));
    const u32 answer = call_virtual(game, &g_id_request_packet, 0x10u, {&g_id_request_packet, last, to, source_end}).v0;
    const u32 text = call_pointer(game, answer, {half, frame.at(0x1u), 0x20u}).v0;
    String_from_text(game, pointer_cast<Object_08B85EB8>(object), text != 0u ? text : table_08C8CC2C.address, frame.at(0u));
    return object;
}

// (slot, name, record): resizes the slot's vector of 32-byte elements to one, copies the record into its first element
// and inserts (name, slot) into the registry's tree.
GT_FUNCTION(0x089FAFD4u, register_named_entry, Void, (Game &game, u32 slot, Ptr<u32> name, Ptr<Object_089FAFD4_2> record)) {
    GT_FRAME(0x90u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u8, local_8, 8u);
    const u32 offset = slot * 12u;
    const Ptr<Object_089E8408_current> elements = Ptr<Object_08C0E874>(get_static_three_words(game))->begin + offset;
    put(game, frame.at(0x30u), 0xFFFFFFFFu);
    put_float(game, frame.at(0x20u), 1.0f);
    put_float(game, frame.at(0x2Cu), 1.0f);
    put_float(game, frame.at(0x28u), 1.0f);
    put_float(game, frame.at(0x24u), 1.0f);
    const Ptr<Object_08BE6028> end = elements->f0[1u];
    const Ptr<Object_089DCCD0_begin> begin = elements->f0[0u];
    const u32 count = static_cast<u32>(signed_of(end - begin) >> 5);
    if (count >= 2u) {
        erase_vector4_element_range_2(game, pointer_cast<Object_08C0DBBC>(elements), address_of(begin->f20), end);
    } else {
        fill_insert_elements_2(game, elements, end, 1u - count, frame.at(0x20u));
    }
    const Ptr<Object_08C0DCF0> table = Ptr<Object_08C0E874>(get_static_three_words(game))->begin;
    const Ptr<Object_089FAFD4_element> element = word(game, table + offset);
    copy_vec4_over_default_2(game, frame.at(0x40u), record);
    const u32 extra = record->extra;
    put(game, frame.at(0x50u), extra);
    if (element != frame.at(0x40u)) {
        Vector4_assign(game, element, frame.at(0x40u));
        element->f10 = word(game, frame.at(0x50u));
    }
    const Ptr<Object_0896BF44> tree = get_static_tree(game);
    String_copy(game, frame.at(0xCu), name);
    put(game, frame.at(0x10u), slot);
    const u64 both = insert_string_key_2(game, tree, frame.at(0xCu));
    const u32 node = static_cast<u32>(both);
    const u32 inserted = static_cast<u32>(both >> 32);
    const u32 text = word(game, frame.at(0xCu));
    put(game, frame.at(0x64u), inserted);
    const u32 flag = u8_at(game, frame.at(0x64u));
    local_4 = node;
    put(game, frame.at(0x60u), node);
    local_8 = flag;
    if (text - 0xCu != &g_empty_string_sentinel) {
        const s32 references = signed_of(exchange_and_add(game, text - 4u, 0xFFFFFFFFu));
        if (references <= 0) String_free_block(game, text - 0xCu);
    }
}

// (self = a holder): the virtual +0x20 gives an object; when it exists the holder's +0x20 is cleared, the object
// released (0x08AF75A0) and, if the holder's byte +0x24 was set, freed and that byte cleared. v0 is 0 when nothing is
// left to free, else the result of the last call.
GT_FUNCTION(0x08A1256Cu, release_holder_object_and_free, Void, (Game &game, Ptr<Object_08A1256C> self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_0890153C> object = call_virtual(game, self, 0x20u, {self}).v0;
    if (object == 0u) return;
    self->track = 0u;
    reset_entries_if_held(game, object);
    const u32 owned = self->owned;
    if (owned == 0u) return;
    gt_libc_free(game, object);
    self->owned = 0u;
}

} // namespace gt::game
