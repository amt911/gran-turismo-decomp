// Functions that share the helpers of this file.
#include "gt/globals/08C8C.hpp"
#include "gt/globals/08CDE.hpp"
#include "gt/globals/08CF5.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08A5.hpp"
#include "gt/types/08C2.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/0881.hpp"
#include "gt/types/0898.hpp"
#include "gt/types/08A0.hpp"
#include "gt/types/08A1.hpp"
#include "gt/types/08A8.hpp"
#include "gt/types/08C3.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0881.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A3.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"

#include <bit>
#include <cmath>

namespace gt::game {

using namespace structured;

namespace {

bool entry_less(Game &game, u32 left, u32 right) {
    u32 left_node = word(game, left + 4u);
    if (left_node == 0u) {
        gt_core_null_object_check(game);
        left_node = word(game, left + 4u);
    }
    u32 right_node = word(game, right + 4u);
    if (right_node == 0u) {
        gt_core_null_object_check(game);
        right_node = word(game, right + 4u);
    }
    const s32 left_key = signed_of(word(game, left_node + 0x14u));
    const s32 right_key = signed_of(word(game, right_node + 0x14u));
    if (left_key < right_key) return true;
    if (right_key < left_key) return false;
    return signed_of(gt_libc_strcmp(game, word(game, left), word(game, right))) < 0;
}

float fmul(float a, float b) {
    constexpr u32 kDefaultNaN = 0x7FC00000u;
    if (std::isnan(a) || std::isnan(b)) return std::bit_cast<float>(kDefaultNaN);
    return hot::psp_mul(a, b);
}

float fadd(float a, float b) {
    constexpr u32 kDefaultNaN = 0x7FC00000u;
    if (std::isnan(a) || std::isnan(b)) return std::bit_cast<float>(kDefaultNaN);
    if (std::isinf(a) && std::isinf(b) && ((a > 0.0f) != (b > 0.0f))) return std::bit_cast<float>(kDefaultNaN);
    return a + b;
}

float fsub(float a, float b) {
    constexpr u32 kDefaultNaN = 0x7FC00000u;
    if (std::isnan(a) || std::isnan(b)) return std::bit_cast<float>(kDefaultNaN);
    if (std::isinf(a) && std::isinf(b) && ((a > 0.0f) == (b > 0.0f))) return std::bit_cast<float>(kDefaultNaN);
    return a - b;
}

void spin(u32 start) {
    u32 value = start;
    do { value -= 2u; } while (value != 0xFFFFFFFFu);
}

void release_slot(Game &game, u32 slot, u32 extra) {
    const u32 value = word(game, slot);
    const u32 block = value - 0xCu;
    if (block == &g_empty_string_sentinel) return;
    if (static_cast<s32>(exchange_and_add(game, value - 4u, 0xFFFFFFFFu)) > 0) return;
    String_free_block(game, block);
}

bool probe_first_item(Game &game, u32 out, u32 vector, u32 empty_rep) {
    copy_symbol_at_index(game, out, vector, 0u);
    const u32 found = word(game, out);
    const u32 empty = word(game, empty_rep);  // `lw s1, %lo(global)`: the rep pointer the global holds
    Symbol_release(game, out);
    return found == empty;
}

} // namespace

// --- 0x0881FEF4: a1 = a mode (below 5 does nothing: the `slti`/`bnez` at the head jumps to the epilogue), a2 = the output
// block (a pointer at +0 and four smart-pointer destinations at +4 / +8 / +0xC / +0x10). The object at *(a2) is asked for a
// 16-byte value through its vtable slot +0xC, which is converted (0x08B88F44) and parsed into a 0x3C-byte block on the
// frame (0x08B10204). A non-zero first word takes the 0x08A40C14 path; a zero one walks the scene (0x08A32A94, 0x08A32350,
// 0x08B35254, 0x08A40C24, 0x08A5B9EC). Then *(a2)+4 is looked up (0x08A76ABC) and its virtual +0x70 read (0x08A40CF8,
// 0x08A41258), *(a2)+8 the same way (0x08A5BAD8), and the count from 0x08A40BF8 is handed to 0x0881FAF8 with the block at
// +0x34. For every element an identifier pair (0x08930170) and a float (virtual +0x54) go to 0x0881FB28 against the record
// at +0x48. The frame's smart pointers are released at the end.
GT_FUNCTION(0x0881FEF4u, load_entries_from_xml, Void, (Game &game, u32, u32 mode, Ptr<Object_0881FEF4_2> output)) {
    GT_FRAME(0x100u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    GT_LOCAL(u32, local_10, 0x10u);
    GT_LOCAL(u32, local_14, 0x14u);
    GT_LOCAL(u32, local_1C, 0x1Cu);
    GT_LOCAL(u32, local_20, 0x20u);
    GT_LOCAL(Object_08A5BAD8, local_24, 0x24u);
    GT_LOCAL(Object_08A5BAD8, local_28, 0x28u);
    GT_LOCAL(u32, local_2C, 0x2Cu);
    GT_LOCAL(u32, local_30, 0x30u);
    GT_LOCAL(u32, local_34, 0x34u);
    GT_LOCAL(u32, local_38, 0x38u);
    GT_LOCAL(u32, local_3C, 0x3Cu);
    GT_LOCAL(u32, local_40, 0x40u);
    GT_LOCAL(u32, local_44, 0x44u);
    if (static_cast<s32>(mode) < 5) return;
    const Ptr<Object_0881FEF4_object> object = output->f0;
    if (object == 0u) gt_core_null_object_check(game);
    // A 16-byte value through vtable +0xC (the value slot at 0x18 receives it, the object is its second argument), then
    // 0x08B88F44 converts it into the 0x14 slot and 0x08B10204 parses it into the 0x90 block of the frame.
    GT_LOCAL(u32, value_slot, 0x18u);
    call_pointer(game, object->method_table->fC, {address_of(value_slot), object});
    String_copy(game, pointer_cast<Object_08B88F44>(&local_14), &value_slot);
    request_file_with_zero_pair_2(game, frame.at(0x90u), local_14, 1u);
    // 0x3C bytes: twelve words in 16-byte chunks plus the three after them (the asm stores those three out of order).
    for (u32 index = 0u; index != 15u; ++index)
        put(game, frame.at(0x48u) + index * 4u, word(game, frame.at(0x90u) + index * 4u));
    if (word(game, frame.at(0x48u)) != 0u) {
        func_08A40C14(game, &local_1C, &g_empty_holder);
    } else {
        mXml_new_object(game, &local_38);
        const Ptr<Object_08A32350> scene = local_38;
        if (scene == 0u) gt_core_null_object_check(game);
        const u32 pair_value = word(game, frame.at(0x68u));
        parse_document_with_callbacks(game, scene, pair_value, word(game, frame.at(0x58u)));
        gt_libc_free(game, pair_value);
        const Ptr<Object_0881FEF4_again> again = local_38;
        if (again == 0u) gt_core_null_object_check(game);
        func_08A40C24(game, address_of(local_1C), address_of(again->f14));
        gt_core_holder_destroy(game, &local_38);
    }
    release_slot(game, address_of(local_14), frame.at(2u));
    // *(a2)+4 -> the 0x20 slot; its virtual +0x70 (a0 = 0x10, a2 = the 0x20 slot) -> the 0x24 slot; then the count.
    Holder_copy_3(game, address_of(local_20), address_of(output->f4));
    const Ptr<Object_0881FEF4_first> first = local_1C;
    if (first == 0u) gt_core_null_object_check(game);
    call_pointer(game, first->method_table->f70, {address_of(local_10), first, address_of(local_20)});
    mDomNodeList_holder_from(game, &local_24.core, address_of(local_10));
    gt_core_holder_destroy(game, &local_10);
    const Ptr<Object_08A40BF8> counted = local_24.core;
    if (counted == 0u) gt_core_null_object_check(game);
    get_item_or_default(game, address_of(local_28), counted, 0u);
    // *(a2)+8 -> the 0x2C slot, the same virtual through the 8 / 0xC slots, then the 0x24 slot is replaced from the 0xC one.
    Holder_copy_3(game, address_of(local_2C), output + 8u);
    const Ptr<Object_0881FEF4_third> third = local_28.core;
    if (third == 0u) gt_core_null_object_check(game);
    call_pointer(game, third->method_table->f70, {address_of(local_8), third, address_of(local_2C)});
    mDomNodeList_holder_from(game, &local_C, address_of(local_8));
    gt_core_holder_reset(game, &local_24, local_C);
    gt_core_holder_destroy(game, &local_C);
    gt_core_holder_destroy(game, &local_8);
    const Ptr<Object_08A40BF8> list = local_24.core;
    if (list == 0u) gt_core_null_object_check(game);
    const u32 count = func_08A40BF8(game, list);
    allocate_entry_array(game, count);
    Holder_copy_3(game, address_of(local_30), output + 0xCu);
    Holder_copy_3(game, address_of(local_34), output + 0x10u);
    if (static_cast<s32>(count) > 0) {
        for (u32 index = 0u; index != count; ++index) {
            const Ptr<Object_08A40BF8> owner = local_24.core;
            if (owner == 0u) gt_core_null_object_check(game);
            get_item_or_default(game, address_of(local_4), owner, index);
            gt_core_holder_reset(game, &local_28, local_4);
            gt_core_holder_destroy(game, &local_4);
            const Ptr<mDomNode> entry = local_28.core;
            if (entry == 0u) gt_core_null_object_check(game);
            build_attribute_map(game, pointer_cast<Object_08A419E0>(&local_38), entry);
            const Ptr<Object_0881FEF4_record> record = local_38;
            if (record == 0u) gt_core_null_object_check(game);
            call_pointer(game, record->method_table->f9C, {address_of(local_3C), record, address_of(local_30)});
            const Ptr<Object_0881FEF4_inner> inner = local_3C;
            if (inner == 0u) gt_core_null_object_check(game);
            call_pointer(game, inner->method_table->fC, {address_of(local_40), inner});
            const u64 identifier = find_value_with_fallback(game, local_40);
            const Ptr<Object_0881FEF4_second> second = local_38;
            if (second == 0u) gt_core_null_object_check(game);
            call_pointer(game, second->method_table->f9C, {address_of(local_44), second, address_of(local_34)});
            const Ptr<Object_0881FEF4_number> number = local_44;
            if (number == 0u) gt_core_null_object_check(game);
            const float value = call_pointer(game, number->method_table->f54, {number}).f0;
            put(game, frame.at(0x48u), static_cast<u32>(identifier));
            put(game, frame.at(0x4Cu), static_cast<u32>(identifier >> 32));
            put_float(game, frame.at(0x50u), value);
            put(game, frame.at(0x54u), index);
            set_entry_at_index(game, index, frame.at(0x48u));
            gt_core_holder_destroy(game, &local_44);
            release_slot(game, address_of(local_40), frame.at(1u));
            gt_core_holder_destroy(game, &local_3C);
            gt_core_holder_destroy(game, &local_38);
        }
    }
    gt_core_holder_destroy(game, &local_34);
    gt_core_holder_destroy(game, &local_30);
    gt_core_holder_destroy(game, &local_2C);
    gt_core_holder_destroy(game, &local_28.core);
    gt_core_holder_destroy(game, &local_24.core);
    gt_core_holder_destroy(game, &local_20);
    gt_core_holder_destroy(game, &local_1C);
    release_slot(game, address_of(value_slot), frame.at(0u));
}

// 0x08A076B4 (a0 = this, a1 = the drawn object, a2 / a3 = two 16-byte blocks, f12 = a length): lays the
// tube around a path out as quads. this->0x11C gives the radius, cut down to half of the smaller position
// axis; the length is added to it for the far ring. The sin/cos table at 0x08CF5F7C (initialized on first
// use under the guard at 0x08CF5F68, as the pointer 0x08CF5F78) rotates eight samples per arc around the
// four per-arc centres, whose floats are the 0x08CDEB50 table paired with this->0x11C and the position;
// four arcs of eight quads and a closing quad each land at sp+0x78, sixty-eight quads of the matrix array
// at sp+0x2D0 (the 74-quad block is pre-filled with 1.0) and, in the end, the object's virtual +0x10C
// draws them (a1 from 0x08C8CC14, 0x4A, the vertices, 0, the matrices).
GT_FUNCTION(0x08A076B4u, draw_rounded_gradient_border, Void, (Game &game, Ptr<Object_08A076B4> self, Ptr<Object_08809BB0_1> x, Ptr<Object_08A076B4_2> block_a, u32 block_b, float length)) {
    GT_FRAME(0x7E0u);
    GT_LOCAL(float, local_4, 4u);
    // 0x0896A35C(self, 0, 0, sp, sp + 4): two floats of the path position. Nothing writes those slots
    // before they are read again at 0x08A07758, so one read serves both uses.
    get_rectangle_by_mode(game, pointer_cast<Object_08965BE0>(self), 0u, 0u, frame.at(0u), &local_4);
    const float pos_x = float_at(game, frame.at(0u));
    const float pos_y = local_4;

    // The drawn object's virtual +0x108 takes the first block, then 0x089A9654(x, 0, 0) the position and
    // this->0x11C; its v0 is what the function answers when there is nothing to draw.
    call_virtual(game, x, 0x108u, {x, block_a});
    draw_rounded_rectangle(game, x, 0u, 0u, pos_x, pos_y, self->corner_radius);

    // f24 = min(this->0x11C, min(pos_x, pos_y) * 0.5), then f25 = f24 + the length; not above zero means
    // nothing to draw, with f0 = f25 - f24 (the subtract sits in the branch's delay slot).
    float limit = self->corner_radius;
    float smallest = fmul(pos_x, 0.5f);
    const float half_y = fmul(pos_y, 0.5f);
    if (!(smallest < half_y)) smallest = half_y;
    if (!(limit < smallest)) limit = smallest;
    const float span = fadd(limit, length);
    if (!(0.0f < span)) {
        (void)(fsub(span, limit));
        return;
    }
    const float grow = fsub(span, limit);
    const float inner_x = fsub(pos_x, limit);
    const float inner_y = fsub(pos_y, limit);
    const float outer_x = fadd(pos_x, grow);
    const float outer_y = fadd(pos_y, grow);
    const float inward = -grow;

    // The two static guards: 0x08CF5F70 has no initializer, 0x08CF5F68 fills the eight sin/cos pairs at
    // 0x08CF5F7C and stores the table pointer 0x08CF5F78. The steps apart, the delay loops.
    if (g_rounded_gradient_border_guard_2->is_initialized == 0u && static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(&g_rounded_gradient_border_guard_2))) != 0u) {
        spin(7u);
        cxa_guard_release(game, &g_rounded_gradient_border_guard_2);
    }
    if (g_rounded_gradient_border_guard_1->is_initialized == 0u && static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(&g_rounded_gradient_border_guard_1))) != 0u) {
        float angle = 0.0f;
        for (Ptr<Object_08A076B4_slot> slot = &g_circle_slot_array; slot != data_gradient_border_slots_end; ++slot) {
            const float sampled = angle;  // f12 for both calls: the step is added after it is loaded
            const float first = compute_sine_2(game, sampled);
            angle = fadd(sampled, std::bit_cast<float>(0x3E490FD8u));  // pi / 16, in the delay slot
            const float second = compute_cosine_2(game, sampled);
            slot->f0 = second;
            slot->f4 = first;
        }
        g_circle_slot_base = &g_circle_slot_array;
        cxa_guard_release(game, &g_rounded_gradient_border_guard_1);
    }
    spin(0x49u);

    // 74 quads of 1.0 frame the arc quads at sp+0x2D0 (one store of the unrolled fill sits in the
    // loop's delay slot, so the last quad is filled by the iteration before it).
    for (u32 at = 0x2D0u; at != 0x770u; at += 0x10u) {
        put_float(game, frame.at(at), 1.0f);
        put_float(game, frame.at(at + 4u), 1.0f);
        put_float(game, frame.at(at + 8u), 1.0f);
        put_float(game, frame.at(at + 0xCu), 1.0f);
    }

    // The four columns the arc seams and the mirror take their pairs from. The original keeps them in the
    // frame at sp+0x28..0x74 (with an unread prefix at sp+0x08..0x24) and reads them back per arc; they are
    // workspace only, so they live here.
    const float column[4][4] = {
        {limit, 0.0f, limit, inward},
        {pos_x, limit, outer_x, limit},
        {inner_x, pos_y, inner_x, outer_y},
        {0.0f, inner_y, inward, inner_y},
    };

    const u32 out_base = frame.at(0x78u);   // the vertices, nine quads per arc
    const u32 mat_base = frame.at(0x2D0u);  // the quad pairs, 18 per arc
    Ptr<Object_08A076B4_table> table = &g_arc_sin_cos_table;                // the per-arc sin/cos pair
    u32 centre = frame.at(0x08u);           // the per-arc centre, two floats
    u32 step = 0u;                          // [sp+0x770]: 0x12 per arc
    u32 seam_at = frame.at(0x100u);         // [sp+0x77C]: the seam quad's second pair
    u32 pair_at = frame.at(0x2D0u + 0x110u);  // [sp+0x780]: the second block's quad per arc
    for (;;) {
        const u32 arc = step / 0x12u;
        Ptr<Vector4> quad_out = out_base + step * 8u;
        Ptr<Object_08A076B4_quad_a> quad_a = mat_base + step * 16u;
        u32 quad_b = quad_a + 0x10u;
        for (u32 sample = 0u; sample != 0x40u; sample += 8u) {
            Vector4_assign(game, quad_a, block_a);
            const float pitch = table->pitch;
            const float yaw = table->yaw;
            const Ptr<Object_08A076B4_circle> circle = g_circle_slot_base + sample;
            const float sin = circle->sin;
            const float cos = circle->f4;
            const float base_x = float_at(game, centre);
            const float base_y = float_at(game, centre + 4u);
            // (sin, cos) rotated by the arc's angle: the ring offsets on both axes.
            const float around = fsub(fmul(sin, pitch), fmul(cos, yaw));
            const float across = fadd(fmul(sin, yaw), fmul(pitch, cos));
            const float near_x = fadd(fmul(limit, around), base_x);
            const float far_x = fadd(base_x, fmul(span, around));
            const float near_y = fadd(fmul(limit, across), base_y);
            const float far_y = fadd(base_y, fmul(span, across));
            Vector4_assign(game, quad_b, block_b);
            quad_out->x = near_x;
            quad_out->y = near_y;
            quad_out->z = far_x;
            quad_out->w = far_y;
            ++quad_out;
            ++quad_a;
            quad_b += 0x20u;
        }
        // The arc's closing quad: the first block's quad after the last pair, a seam quad from the
        // column, the second block's quad, and the column's other pair at the mirror.
        {
            u32 destination = mat_base + (step + 0x10u) * 16u;
            Vector4_assign(game, destination, block_a);
        }
        const Ptr<Object_08A076B4_seam> seam = out_base + (step + 0x10u) * 8u;
        seam->f0 = column[arc][0];
        seam->f4 = column[arc][1];
        Vector4_assign(game, pair_at, block_b);
        put_float(game, seam_at, column[arc][2]);
        put_float(game, seam_at + 4u, column[arc][3]);
        step += 0x12u;
        centre += 8u;
        ++table;
        seam_at += 0x90u;
        pair_at += 0x120u;
        if (step == 0x48u) break;
    }

    // The tail: both blocks once more at sp+0x750 / sp+0x760, the closing seam quad (0, limit, inward,
    // limit) at sp+0x2B8, and the draw.
    {
        u32 destination = frame.at(0x750u);
        Vector4_assign(game, destination, block_a);
    }
    put_float(game, frame.at(0x2B8u), 0.0f);
    put_float(game, frame.at(0x2BCu), limit);
    {
        u32 destination = frame.at(0x760u);
        Vector4_assign(game, destination, block_b);
    }
    put_float(game, frame.at(0x2C0u), inward);
    put_float(game, frame.at(0x2C4u), limit);
    const u32 draw = x->method_table->draw_method;
      // the `lui v0, 0x49` whose load of a1 sits in the `jalr`'s delay slot
    call_address(game, draw, {x, g_quad_texture, 0x4Au, out_base, 0u, mat_base});
}

// 0x08A8D574 (owner = a0, vector = a1, mode = a2): the work append_and_resolve_path hands over after it appended one item to the
// vector at owner + 0x14. A temporary holder (sp + 0x3C) starts empty (gt_core_holder_copy_2 with the empty rep 0x08CF6ED8).
// Item 0 of `vector` is probed twice: when its word is one of the two empty reps (0x08CF6F04, then 0x08CF6F18) the
// temporary takes owner + 0x24 or owner + 0x20 through gt_core_holder_reset. Otherwise the scope at owner + 0x20 goes into the
// key's holder (func_08AAE3A8) and is walked: while the scope's table at +0x24 (func_08C2B010) has no entry for item 0
// the walk moves to the parent (set_from_source_object, only while the vector holds two or more items) and ends at a null scope.
// An entry found is taken as the temporary (its word at +0x14) and, when that word's +0x14 is 8, the item is inserted
// with find_or_create_child_entry(sp + 0x2C, owner, key, item, mode) and becomes the temporary.
// The result holder (sp + 0x40) then starts empty (func_08AAE204); an empty temporary makes its source owner + 0x20 and
// walks every item from 0, a filled one starts at item 1 and has its virtual slot 0x18 called once more at the end. Each
// step inserts through find_or_create_child_entry and asks the temporary's virtual slot 0x18 (a holder written at sp + 0x44 / sp) to
// move on. Finally the result goes back into owner + 0x20 (gt_core_holder_reset, unless empty or its own address) and both
// temporaries are released (gt_core_holder_destroy); v0 is that last release's. A null scope in either walk is reported through
// gt_core_null_object_check (0x08CB1D54 on the walk, 0x08CB1D60 on the temporary) and read through anyway, as the original does.
GT_FUNCTION(0x08A8D574u, resolve_or_create_path, Word, (Game &game, Ptr<Object_08A192D4_1> owner, Ptr<Object_08A8D574_1> vector, u32 mode)) {
    GT_FRAME(0x90u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    GT_LOCAL(u32, local_10, 0x10u);
    GT_LOCAL(u32, local_14, 0x14u);
    GT_LOCAL(u32, local_18, 0x18u);
    GT_LOCAL(u32, local_1C, 0x1Cu);
    GT_LOCAL(Object_08C2B010_1, local_20, 0x20u);
    GT_LOCAL(u32, local_24, 0x24u);
    GT_LOCAL(u32, local_28, 0x28u);
    GT_LOCAL(u32, local_2C, 0x2Cu);
    GT_LOCAL(Object_08C2B010_1, local_30, 0x30u);
    GT_LOCAL(u32, local_34, 0x34u);
    GT_LOCAL(u32, local_38, 0x38u);
    GT_LOCAL(Object_08A5BAD8, temporary, 0x3Cu);
    GT_LOCAL(Object_08A5BAD8, key, 0x44u);
    GT_LOCAL(Object_08A5BAD8, result, 0x40u);
    gt_core_holder_copy_2(game, pointer_cast<Object_08A5BAB8>(&temporary), &g_empty_holder);
    if (probe_first_item(game, address_of(local_38), vector, &g_first_symbol_tag)) {
        {
            Ptr<Object_08A8D574_source> source = address_of(owner->f24);
            if (address_of(temporary) != source) (void)gt_core_holder_reset(game, &temporary, source->f0);
        }
    } else if (probe_first_item(game, address_of(local_34), vector, &g_second_symbol_tag)) {
        {
            Ptr<Object_08A8D308_2> source = address_of(owner->path);
            if (address_of(temporary) != source) (void)gt_core_holder_reset(game, &temporary, source->f0);
        }
    } else {
        func_08AAE3A8(game, &key.core, address_of(owner->path));
        while (key.core != 0u) {
            copy_symbol_at_index(game, &local_30.key, pointer_cast<Object_08A759E0_1>(vector), 0u);
            const Ptr<Object_08A8D574_entry> entry = func_08C2B010(game, key.core + 0x24u, &local_30);
            Symbol_release(game, &local_30.key);
            const u32 scope = key.core;
            if (scope == 0u) (void)gt_core_null_object_check(game);
            if (entry != scope + 0x28u) {
                {
                    Ptr<Object_08A8D574_source_v2> source = address_of(entry->f14);
                    if (address_of(temporary) != source) (void)gt_core_holder_reset(game, &temporary, source->f0);
                }
                if (word(game, temporary.core + 0x14u) == 8u) {
                    copy_symbol_at_index(game, &local_28, pointer_cast<Object_08A759E0_1>(vector), 0u);
                    find_or_create_child_entry(game, &local_2C, owner, pointer_cast<Object_08A8D308_2>(&key), &local_28, mode);
                    gt_core_holder_reset(game, &temporary, local_2C);
                    gt_core_holder_destroy(game, &local_2C);
                    Symbol_release(game, &local_28);
                }
                break;
            }
            const auto size = static_cast<s32>(vector->f4 - vector->f0) >> 2;
            if (static_cast<u32>(size) < 2u) break;
            if (scope == 0u) (void)gt_core_null_object_check(game);
            set_from_source_object(game, &local_24, scope);
            gt_core_holder_reset(game, &key, local_24);
            gt_core_holder_destroy(game, &local_24);
        }
        gt_core_holder_destroy(game, &key.core);
    }
    func_08AAE204(game, &result.core, &g_empty_holder);
    if (temporary.core != 0u) {
        for (u32 index = 1u; index < get_item_count_minus_one(game, pointer_cast<Object_08A759BC>(vector)); ++index) {
            const Ptr<Object_08A8D574_held> held = temporary.core;
            if (held == 0u) (void)gt_core_null_object_check(game);
            call_pointer(game, held->f0->f18, {address_of(key), held});
            const Ptr<Object_08A8D574_scope_v2> scope = key.core;
            if (scope != 0u) {
                copy_symbol_at_index(game, &local_20.key, pointer_cast<Object_08A759E0_1>(vector), index);
                const Ptr<Object_08A8D574_entry_v2> entry = func_08C2B010(game, address_of(scope->f24), &local_20);
                Symbol_release(game, &local_20.key);
                const u32 current = key.core;
                if (current == 0u) (void)gt_core_null_object_check(game);
                if (entry == current + 0x28u) {
                    copy_symbol_at_index(game, &local_18, pointer_cast<Object_08A759E0_1>(vector), index);
                    find_or_create_child_entry(game, &local_1C, owner, pointer_cast<Object_08A8D308_2>(&key), &local_18, mode);
                    gt_core_holder_reset(game, &temporary, local_1C);
                    gt_core_holder_destroy(game, &local_1C);
                    Symbol_release(game, &local_18);
                } else {
                    {
                        Ptr<Object_08A8D574_source_v3> source = address_of(entry->f14);
                        if (address_of(temporary) != source) (void)gt_core_holder_reset(game, &temporary, source->f0);
                    }
                    if (word(game, temporary.core + 0x14u) == 8u) {
                        copy_symbol_at_index(game, &local_10, pointer_cast<Object_08A759E0_1>(vector), index);
                        find_or_create_child_entry(game, &local_14, owner, pointer_cast<Object_08A8D308_2>(&key), &local_10, mode);
                        gt_core_holder_reset(game, &temporary, local_14);
                        gt_core_holder_destroy(game, &local_14);
                        Symbol_release(game, &local_10);
                    }
                }
            }
            gt_core_holder_destroy(game, &key.core);
        }
        const Ptr<Object_08A8D574_held_v2> held = temporary.core;
        if (held == 0u) (void)gt_core_null_object_check(game);
        call_pointer(game, held->f0->f18, {address_of(local_C), held});
        gt_core_holder_reset(game, &result, local_C);
        gt_core_holder_destroy(game, &local_C);
    } else {
        {
            Ptr<Object_08A8D308_2> source = address_of(owner->path);
            if (address_of(result) != source) (void)gt_core_holder_reset(game, &result, source->f0);
        }
        for (u32 index = 0u; index < get_item_count_minus_one(game, pointer_cast<Object_08A759BC>(vector)); ++index) {
            copy_symbol_at_index(game, &local_4, pointer_cast<Object_08A759E0_1>(vector), index);
            find_or_create_child_entry(game, &local_8, owner, pointer_cast<Object_08A8D308_2>(&result), &local_4, mode);
            gt_core_holder_reset(game, &temporary, local_8);
            gt_core_holder_destroy(game, &local_8);
            Symbol_release(game, &local_4);
            const Ptr<Object_08A8D574_step> step = temporary.core;
            if (step == 0u) (void)gt_core_null_object_check(game);
            call_pointer(game, step->f0->f18, {address_of(local_0), step});
            gt_core_holder_reset(game, &result, local_0);
            gt_core_holder_destroy(game, &local_0);
        }
    }
    const u32 value = result.core;
    if (value != 0u && owner + 0x20u != address_of(result)) (void)gt_core_holder_reset(game, owner + 0x20u, value);
    gt_core_holder_destroy(game, &result.core);
    return gt_core_holder_destroy(game, &temporary.core);
}

GT_FUNCTION(0x08C366E8u, introsort_records, Void, (Game &game, Ptr<Object_08C35F34> first, Ptr<Object_08C356C8_1> last, u32 depth_limit)) {
    constexpr u32 kDivideByThree = 0xAAAAAAABu;
    GT_FRAME(0x60u);
    const u32 temporary = frame.at(0u);
    s32 count = static_cast<s32>(static_cast<u32>(signed_of(last - first) >> 2) * kDivideByThree);
    put(game, frame.at(0x20u), depth_limit);
    put(game, frame.at(0x14u), first);
    if (count < 17) {
        return;
    }
    if (depth_limit == 0u) {
        partial_sort_records(game, first, last, last);
        return;
    }
    u32 depth = depth_limit;
    put(game, frame.at(0x24u), first + 4u);
    u32 rounds = 0u;
    for (;;) {
        --depth;
        const Ptr<Object_08C35F34> mid = first + static_cast<u32>(count / 2) * 12u;
        const Ptr<Object_08C35F34> last_entry = last - 12u;
        u32 pivot;
        if (entry_less(game, first, mid)) {
            if (entry_less(game, mid, last_entry)) pivot = mid;
            else if (entry_less(game, first, last_entry)) pivot = last_entry;
            else pivot = first;
        } else if (entry_less(game, first, last_entry)) {
            pivot = first;
        } else if (entry_less(game, mid, last_entry)) {
            pivot = last_entry;
        } else {
            pivot = mid;
        }
        const Ptr<u8> copied_word = Ptr<Object_08C35F34>(pivot)->f0;
        put(game, temporary, copied_word);
        func_08AAE214(game, temporary + 4u, address_of(Ptr<Object_08C35F34>(pivot)->string_holder));
        put8(game, temporary + 8u, u8_at(game, pivot + 8u));
        const Ptr<Object_08C356C8_1> cut = partition_records_by_pivot_2(game, first, last, temporary);
        gt_core_holder_destroy(game, temporary + 4u);
        introsort_records(game, pointer_cast<Object_08C35F34>(cut), last, depth);
        last = cut;
        count = static_cast<s32>(static_cast<u32>(signed_of(last - first) >> 2) * kDivideByThree);
        if (count < 17) {
            return;
        }
        ++rounds;
        if (rounds == depth_limit) {
            partial_sort_records(game, first, last, last);
            return;
        }
    }
}

} // namespace gt::game
