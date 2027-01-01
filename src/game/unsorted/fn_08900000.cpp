// Functions from 08900000 on, in address order.
#include "gt/globals/08CC5.hpp"
#include "gt/types/08B1.hpp"
#include "gt/types/088E.hpp"
#include "gt/types/088F.hpp"
#include "gt/types/0890.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/0890.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/functions/08BC.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/game/typed.hpp"

#include <bit>
#include <cmath>

namespace gt::game {

using namespace structured;

// 0x08900058: moves the table of entries at a0 by delta = a0 - the word at +4: stores a0 at +4, and rebases the entry table
// at +0x14 (base + delta) for the word at +0x10 entries. Each 32-byte entry gets its +4 and +0xC words shifted by delta.
// Leaf function: no calls, no frame.
GT_FUNCTION(0x08900058u, relocate_entry_table, Void, (Game &game, Ptr<Object_08900058> self)) {
    u32 answer = 0u;
    const Ptr<Object_08900058> oldLink = self->link;
    const u32 count = self->count;
    const Ptr<Object_088E0A58_record> oldTable = self->record_table;
    const u32 delta = self - oldLink;
    self->link = self;
    Ptr<Object_088E0A58_record> table = oldTable + delta;
    self->record_table = table;
    if (static_cast<s32>(count) > 0) {
        u32 i = 0u;
        do {
            const Ptr<Object_088E0A58_record> entry = table + (i << 5);
            const u32 second = delta + entry->entries;
            const u32 first = delta + entry->state_key;
            i += 1u;
            entry->state_key = first;
            entry->entries = second;
            table = self->record_table;
            answer = static_cast<s32>(i) < static_cast<s32>(self->count) ? 1u : 0u;
        } while (answer != 0u);
    }
}

GT_FUNCTION(0x089000BCu, func_089000BC, Void, (Game &game, Ptr<Object_089000BC> self, u32 mode)) {
    func_0890E75C(game, pointer_cast<Object_0887C894>(self), mode);
}

GT_FUNCTION(0x089000C4u, func_089000C4, Word, (Game &game, Ptr<Object_089000BC> self, u32 mode, Ptr<Vector3> size)) {
    return set_up_lit_render_pass(game, pointer_cast<Object_0887C894>(self), mode, size);
}

GT_FUNCTION(0x089000CCu, cache_queried_value, Word, (Game &game, Ptr<Object_089000CC> value)) {
    u32 result = 0u;
    GT_FRAME(0x10u);
    {
        const Ptr<Object_089000CC> self = value;
        self->cached_value = (result = func_08963D70(game));
    }
    return result;
}

GT_FUNCTION(0x089000F4u, func_089000F4, Void, (Game &)) {
}

GT_FUNCTION(0x089000FCu, func_089000FC, Void, (Game &)) {
}

GT_FUNCTION(0x08900104u, func_08900104, Word, (Game &game, Ptr<Object_089000CC> self)) {
    return self->cached_value;
}

// func_08900148(this): +0x41C = -1.0.
GT_FUNCTION(0x08900148u, func_08900148, Void, (Game &game, Ptr<Object_089000BC> self)) {
    self->f41C = float_of(0xBF800000u);
}

// Class_08CC5408_evaluate_control_point(this, x, const control *c): the three weights of the control point (c's +0x4 / +0x8,
// combine_four_factors against +0x420, +0x410, +0x418) go to func_089000C4(this + 0xC, x); c's output (+0xC) gets
// the colour +0x430 with alpha scaled by the throttle-blended +0x408..+0x40C, +0x440, a weight against
// +0x428 x the clamped +0x1C, and +0x3F8..+0x404.
GT_FUNCTION(0x08900158u, Class_08CC5408_evaluate_control_point, Void, (Game &game, Ptr<Object_089000CC> self, u32 x, Ptr<Object_08900158_2> control)) {
    if (control == 0u) return;
    GT_FRAME(0x40u);
    GT_LOCAL(float, local_0, 0u);
    GT_LOCAL(float, local_4, 4u);
    GT_LOCAL(float, local_8, 8u);
    GT_LOCAL(Vector3, local_C, 0xCu);
    const float u = control->u, v = control->v;
    const auto weight = [&](u32 at, float a, float b) {
        return combine_four_factors(game, float_at(game, self + at), float_at(game, self + at + 4u), a, b);
    };
    local_C.x = weight(1056u, u, v);
    local_C.y = weight(1040u, u, v);
    local_C.z = weight(1048u, u, v);
    (void)func_089000C4(game, address_of(self->fog_control), x, &local_C);
    const float low = self->fog_control.f400;
    const float blend = low + hot::psp_mul(control->v, self->fog_control.f3FC - low);
    const float alpha = hot::psp_mul(blend, control->u);
    const Ptr<Object_08900158_out> out = control->out;
    if (out == 0u) return;
    for (u32 i = 0u; i < 3u; ++i) out->f0[i] = self->fog_control.f424[i];
    out->fC = hot::psp_mul(alpha, self->fog_control.f430);
    out->f14 = bits(self->fog_control.f434);
    const float last = weight(1064u, control->u, control->v);
    const float level = self->fog_control.f10;
    local_8 = 1.0f;
    local_4 = 0.0f;
    local_0 = level;
    float clamped = 0.0f < level ? level : 0.0f;
    if (!(clamped < 1.0f)) clamped = 1.0f;
    out->f10 = hot::psp_mul(last, clamped);
    for (u32 i = 0u; i < 4u; ++i) out->f18[i] = self->fog_control.f3EC[i];
}

// Class_08CC5408_update_and_apply_fog(this, x): func_089000BC(this + 0xC, x); when func_08AF293C(x) has bits 17/18, set_adjusted_fog_range
// (the byte +0x4B4, the floats +0x4A8..+0x4B0).
GT_FUNCTION(0x089002E8u, Class_08CC5408_update_and_apply_fog, Word, (Game &game, Ptr<Object_089000CC> self, u32 x)) {
    u32 result = 0u;
    u32 answer = 0u;
    {
        GT_FRAME(0x10u);
        (void)func_089000BC(game, address_of(self->fog_control), x);
        answer = func_08AF293C(game, x) & 0x60000u; result = answer;
    }
    if (answer == 0u) return result;
    const float fog_start = self->fog_control.f49C;
    const float fog_end = self->fog_control.f4A0;
    const float fog_fraction = self->fog_control.f4A4;
    return set_adjusted_fog_range(game, self->fog_mode, fog_start, fog_end, fog_fraction);
}

// 0x08900350 (a0 = object): a negative +0x41C takes the pair at +0x414 / +0x418, a 1.0f at +4 becomes 0x3FA66666 and
// the 100 / 1000 / 0 triple at +0x49C copies +0xC / +0x30 / +0x38 into +0x4A0 / +0x49C / +0x4A4 and +0xC into +0x34.
GT_FUNCTION(0x08900350u, fix_up_default_values, Void, (Game &game, Ptr<Object_089000BC> self)) {
    const float zero = 0.0f;
    if (self->f41C < zero) {
        bits(self->f41C) = bits(self->f414);
        bits(self->f420) = bits(self->f418);
    }
    if (self->f4 == 1.0f) self->f4 = float_of(0x3FA66666u);
    if (self->f49C == 100.0f && self->f4A0 == 1000.0f &&
        self->f4A4 == zero) {
        const u32 at_c = bits(self->fC);
        const u32 at_30 = bits(self->f30);
        const u32 at_38 = self->f38;
        bits(self->f4A0) = at_c;
        bits(self->f49C) = at_30;
        bits(self->f4A4) = at_38;
        bits(self->f34) = at_c;
    }
}

// Class_08CC5408_get_value_by_dotted_path(this, out, refinement) -> whether out got a value: a copy of this's +0xC (construct_and_forward) — refined by
// resolve_dotted_path_from_copy(refinement) when it is given (0 when that yields nothing) — stored with invoke_held_object.
GT_FUNCTION(0x08900414u, Class_08CC5408_get_value_by_dotted_path, Word, (Game &game, Ptr<Object_089000CC> self, u32 out, Ptr<s8> refinement, u32 extra_1, u32 extra_2, u32 extra_3, u32 extra_4, u32 extra_5)) {
    GT_FRAME(0x50u);
    GT_LOCAL(Object_08B18A58, local_0, 0u);
    GT_LOCAL(Object_08B18A58, local_C, 0xCu);
    if (refinement == 0u) {
        (void)construct_and_forward(game, pointer_cast<Object_08B9BD70>(&local_0), self + 12u, refinement, extra_1, extra_2, extra_3, extra_4, extra_5);
        (void)invoke_held_object(game, pointer_cast<Object_08B18C3C>(&local_0), out);
        (void)release_active_handle(game, &local_0);
        return 1u;
    }
    (void)construct_and_forward(game, pointer_cast<Object_08B9BD70>(&local_C), self + 12u, refinement, extra_1, extra_2, extra_3, extra_4, extra_5);
    (void)resolve_dotted_path_from_copy(game, frame.at(24u), &local_C, refinement, 0u);
    (void)release_active_handle(game, &local_C);
    if (word(game, frame.at(24u)) == 0u) {
        (void)release_active_handle(game, frame.at(24u));
        return 0u;
    }
    (void)invoke_held_object(game, frame.at(24u), out);
    (void)release_active_handle(game, frame.at(24u));
    return 1u;
}

// Constructor of `object`: three vtable words at +0, +4 and +8, then the members at their offsets are built and defaulted in turn.
// Ends in a jump to cache_queried_value, whose result it returns. The address of the member at +0x464 is kept in the frame.
GT_FUNCTION(0x089006DCu, func_089006DC, Word, (Game &game, Ptr<Object_089000CC> object)) {
    const float one = 1.0f;
    const float half = 0.5f;
    const float nine_tenths = float_of(0x3F666666u);
    const float hundred = 100.0f;
    const float thousand = 1000.0f;
    const float two_hundred = 200.0f;
    const float tenth = float_of(0x3DCCCCCDu);
    GT_FRAME(0x50u);
    GT_LOCAL(u32, local_0, 0u);

    object->method_table = methods_08CC5408;
    object->second_method_table = methods_08CC5438;
    object->third_method_table = methods_08CC5454;

    func_08BA0210(game);
    func_08BA0140(game);
    func_08BA1C34(game);
    func_08BA2360(game);
    object->fog_control.f4 = one;
    func_08BA22D4(game);
    object->fog_control.f8 = nine_tenths;
    func_08BA21E4(game);
    object->fog_control.fC = thousand;
    func_08BA20F4(game);
    object->fog_control.f10 = one;
    func_08BA2004(game);
    object->fog_control.f14 = 0u;
    func_08BA1F14(game);
    object->fog_control.f18 = two_hundred;
    func_08BA1E24(game);
    object->fog_control.f1C = 0u;
    func_08BA1BA8(game);
    func_08BA1704(game);
    func_08BA1678(game);
    object->fog_control.f30 = hundred;
    func_08BA1588(game);
    object->fog_control.f34 = thousand;
    func_08BA1498(game);
    object->fog_control.f38 = 0u;
    func_08BA1AB8(game);
    construct_records_and_static_entry(game, object + 0x48u);
    func_08B9FE44(game);
    func_08BA1964(game);
    init_static_sized_once_2(game);

    const Ptr<Vector4> quaternion = object + 0x3F8u;
    quaternion->x = one;
    quaternion->y = one;
    quaternion->z = one;
    local_0 = object + 0x464u;
    quaternion->w = half;
    init_1004_byte_static_object(game);

    init_static_plain_once_2(game);
    init_4_byte_static_object(game);
    init_8_byte_static_object(game);
    init_12_byte_static_object(game);
    init_16_byte_static_object(game);
    init_20byte_static_object(game);
    init_24byte_static_object(game);
    init_28byte_static_object(game);
    init_32byte_static_object(game);
    init_36byte_static_object(game);

    object->fog_control.f420 = tenth;
    object->fog_control.f408 = tenth;
    object->fog_control.f410 = tenth;
    object->fog_control.f418 = tenth;
    object->fog_control.f41C = half;
    object->fog_control.f3FC = one;
    object->fog_control.f400 = half;
    object->fog_control.f404 = half;
    object->fog_control.f40C = half;
    object->fog_control.f414 = half;
    init_1020_byte_static_object(game);

    init_static_sized_once(game);
    init_static_object_once_2(game);
    const Ptr<Object_089006DC_vector> vector = object + 0x430u;
    vector->f0 = 0u;
    vector->fC = one;
    vector->f4 = 0u;
    vector->f8 = 0u;
    object->fog_control.f434 = one;
    init_1060_byte_static_object(game);

    init_default_color_values(game);
    init_1080_byte_static_object(game);
    init_default_color_values(game);
    init_1096_byte_static_object(game);
    init_default_color_values(game);
    init_1112_byte_static_object(game);
    init_default_color_values(game);
    init_1128_byte_static_object(game);
    init_default_color_values(game);
    init_1144_byte_static_object(game);
    init_default_color_values(game);
    init_1160_byte_static_object(game);
    func_08BBA1DC(game);
    init_1176_byte_static_object(game);

    init_static_plain_once(game);
    object->fog_control.f49C = hundred;
    init_static_object_four(game);
    object->fog_control.f4A0 = thousand;
    init_static_object_eight(game);
    object->fog_control.f4A4 = 0.0f;
    init_static_object_once(game);
    object->fog_mode = 0u;
    init_1180_byte_static_object(game);
    frame.close();
    return cache_queried_value(game, object);
}

// Constructor of the object at `object`: installs three vtable words, constructs and defaults each member field in order,
// then tail-calls 0x089000CC with the object.
GT_FUNCTION(0x08900A38u, func_08900A38, Void, (Game &game, Ptr<Object_089000CC> object)) {
    const float one = 1.0f;
    const float half = 0.5f;
    const float hundred = 100.0f;
    const float thousand = 1000.0f;
    GT_FRAME(0x50u);
    GT_LOCAL(u32, local_0, 0u);

    object->method_table = methods_08CC5408;
    object->second_method_table = methods_08CC5438;
    object->third_method_table = methods_08CC5454;

    func_08BA0210(game);
    func_08BA0140(game);
    func_08BA1C34(game);
    func_08BA2360(game);
    object->fog_control.f4 = one;
    func_08BA22D4(game);
    object->fog_control.f8 = std::bit_cast<float>(0x3F666666u);  // 0.9
    func_08BA21E4(game);
    object->fog_control.fC = thousand;
    func_08BA20F4(game);
    object->fog_control.f10 = one;
    func_08BA2004(game);
    object->fog_control.f14 = 0u;
    func_08BA1F14(game);
    object->fog_control.f18 = 200.0f;
    func_08BA1E24(game);
    object->fog_control.f1C = 0u;
    func_08BA1BA8(game);
    func_08BA1704(game);
    func_08BA1678(game);
    object->fog_control.f30 = hundred;
    func_08BA1588(game);
    object->fog_control.f34 = thousand;
    func_08BA1498(game);
    object->fog_control.f38 = 0u;
    func_08BA1AB8(game);
    construct_records_and_static_entry(game, object + 0x48u);
    func_08B9FE44(game);
    func_08BA1964(game);
    init_static_sized_once_2(game);
    const Ptr<Vector4> quaternion = object + 0x3F8u;
    quaternion->x = one;
    quaternion->y = one;
    quaternion->z = one;
    local_0 = object + 0x464u;
    quaternion->w = half;
    init_1004_byte_static_object(game);
    init_static_plain_once_2(game);
    init_4_byte_static_object(game);
    init_8_byte_static_object(game);
    init_12_byte_static_object(game);
    init_16_byte_static_object(game);
    init_20byte_static_object(game);
    init_24byte_static_object(game);
    init_28byte_static_object(game);
    init_32byte_static_object(game);
    init_36byte_static_object(game);
    const float tenth = std::bit_cast<float>(0x3DCCCCCDu);  // 0.1
    object->fog_control.f420 = tenth;
    object->fog_control.f408 = tenth;
    object->fog_control.f410 = tenth;
    object->fog_control.f418 = tenth;
    object->fog_control.f41C = half;
    object->fog_control.f3FC = one;
    object->fog_control.f400 = half;
    object->fog_control.f404 = half;
    object->fog_control.f40C = half;
    object->fog_control.f414 = half;
    init_1020_byte_static_object(game);
    init_static_sized_once(game);
    init_static_object_once_2(game);
    const Ptr<Object_089006DC_vector> vector = object + 0x430u;
    vector->f0 = 0u;
    vector->f4 = 0u;
    vector->f8 = 0u;
    vector->fC = one;
    object->fog_control.f434 = one;
    init_1060_byte_static_object(game);
    init_default_color_values(game);
    init_1080_byte_static_object(game);
    init_default_color_values(game);
    init_1096_byte_static_object(game);
    init_default_color_values(game);
    init_1112_byte_static_object(game);
    init_default_color_values(game);
    init_1128_byte_static_object(game);
    init_default_color_values(game);
    init_1144_byte_static_object(game);
    init_default_color_values(game);
    init_1160_byte_static_object(game);
    func_08BBA1DC(game);
    init_1176_byte_static_object(game);
    init_static_plain_once(game);
    object->fog_control.f49C = hundred;
    init_static_object_four(game);
    object->fog_control.f4A0 = thousand;
    init_static_object_eight(game);
    object->fog_control.f4A4 = 0.0f;
    init_static_object_once(game);
    object->fog_mode = 0u;
    init_1180_byte_static_object(game);
    frame.close();
    cache_queried_value(game, object);
}

GT_FUNCTION(0x08900D94u, get_record_entry_range, Void, (Game &game, Ptr<Object_08900D94> out, Ptr<Object_08900D94_1> source, Ptr<u32> record_index)) {
    const Ptr<Object_08900D94_record> record = source->records + *record_index * 20u;
    const u32 packed = record->packed;
    const u32 begin = source->begin_offset + ((packed & 0xFFFFFFu) << 1);
    out->begin = source->fA0;
    out->end = begin + ((packed >> 24) << 1);
    out->cursor = begin;
}

// 0x08900DE8: element `index` (a1) of the 8-byte records at word(self + 0x48), or 0 when the signed index is not
// below the count at self + 0x44.
GT_FUNCTION(0x08900DE8u, get_second_pair_row_word, Word, (Game &game, Ptr<Object_08900DE8> self, s32 index)) {
    u32 element = 0u;
    if (index < static_cast<s32>(self->count))
        element = self->entries[index].f0;
    return element;
}

// Address of an 8-byte element, or zero past the count.
GT_FUNCTION(0x08900E48u, get_second_pair_row_address, Word, (Game &game, Ptr<Object_08900E48> self, s32 index)) {
    u32 element = 0u;
    if (index < static_cast<s32>(self->count))
        element = self->element_base + (static_cast<u32>(index) << 3);
    return element;
}

// get_second_pair_row_word with other constants:
GT_FUNCTION(0x08900EF4u, get_row_word, Word, (Game &game, Ptr<Object_08900EF4> self, s32 index)) {
    u32 element = 0u;
    if (index < static_cast<s32>(self->count))
        element = self->elements[index].f0;
    return element;
}

// get_second_pair_row_address with other constants:
GT_FUNCTION(0x08900F54u, get_row_address, Word, (Game &game, Ptr<Object_08900F54> self, s32 index)) {
    u32 element = 0u;
    if (index < static_cast<s32>(self->count))
        element = self->f14 + (static_cast<u32>(index) << 3);
    return element;
}

GT_FUNCTION(0x08900F7Cu, func_08900F7C, Void, (Game &game, Ptr<Object_08900F7C> self, u32 delta)) {
    const u32 answer = self->answer;
    const u32 moved_address = delta + answer;
    if (answer != 0u) self->answer = moved_address;
}

// --- get_distance_along_track ---
// 0x0890265C (a0 = an animation record, a1 = a key, a2 = a cursor struct {index +0, +4}): the cursor's +4 index, when
// it is positive, selects the frame range: through the table at +0x90 and its pairs of signed halfwords at +8 / +0xA
// when a0 + 0x8C and a0 + 0x90 are set, else the packed word at a0 + index + 4 (start = >> 16, end = start + low half).
// A cursor at 0 asks cast_down_from_position(a0, frame, a1) for it instead (returning 0.0f when that fails) and writes it back.
// Over the range, each pair of frames (40-byte records from a0 + 0x58, index halves from a0 + 0x60) is measured by
// locate_point_in_quad twice (word 0..0xC and 0xC..0x18 of both): the answer's |frame + 8| is compared with the best so far
// (1.4e38 first), and the better one blends the frames' words +0x24 across the wrap at a0 + 0x14 by frame + 0
// (subtracting the wrap when it exceeds it). f0 = the best blend (0.0 when no pair qualifies).
GT_FUNCTION(0x0890265Cu, get_distance_along_track, Float, (Game &game, Ptr<Object_08900DE8> self, Ptr<Vector3> key, Ptr<Object_0890265C_2> cursor)) {
    GT_FRAME(0x80u);
    GT_LOCAL(Object_088D2D10_1, local_0, 0u);
    const s32 requested = signed_of(cursor->requested);
    u32 index = static_cast<u32>(requested);
    if (requested <= 0) {
        local_0.f34 = 0xFFFFFFFFu;
        local_0.f30 = 0u;
        if (cast_down_from_position(game, self, &local_0, key) == 0u) {
            return 0.0f;
        }
        index = local_0.f34;  // the index the search found
        cursor->requested = index;
        cursor->f0 = local_0.f30;
    }
    u32 start;
    u32 stop;
    if (self->first_list != 0u && self->grid != 0u) {
        const Ptr<Object_0890265C_record> record = (index << 4) - (index << 2) + self->grid;  // 12-byte records
        // lh v1, 8; lh a1, 0xA; then start = a1 and stop = a1 + v1.
        start = static_cast<u32>(record->fA);
        stop = static_cast<u32>(record->f8) + start;
    } else {
        const u32 packed = word(game, self + index + 4u);
        start = packed >> 16;
        stop = start + (packed & 0xFFFFu);
    }
    float best = 0.0f;
    if (signed_of(start) < signed_of(stop)) {
        float best_magnitude = std::bit_cast<float>(0x7F7FFFFFu);
        const u32 count = stop - start;
        u32 position = start << 1;
        for (u32 done = 0u; done != count; ++done) {
            const u32 first = static_cast<u32>(
                static_cast<s32>(static_cast<s16>(u16_at(game, self->position_data + position))));
            const Ptr<Object_08902C00_3> records = pointer_cast<Object_08902C00_3>(self->table);
            const u32 next_index = first + 1u;
            const u32 next_offset = next_index != self->row_count ? next_index * 40u : 0u;
            const Ptr<Object_08902C00_3> current = records + first * 40u;
            const Ptr<Object_0890265C_following> following = records + next_offset;
            bool found = locate_point_in_quad(game, pointer_cast<Vector3>(&local_0), pointer_cast<Object_08905000_2>(key), address_of(current->first_point), address_of(following->f0), current + 0xCu, following + 0xCu) != 0u;
            if (!found) {
                found = locate_point_in_quad(game, pointer_cast<Vector3>(&local_0), pointer_cast<Object_08905000_2>(key), address_of(current->fC), address_of(following->fC), address_of(current->third_point), address_of(following->f18)) != 0u;
            }
            if (found) {
                const float magnitude = std::fabs(local_0.z);
                if (magnitude < best_magnitude) {
                    float low = current->angle;
                    float high = following->high;
                    const float wrap = self->wrap_period;
                    if (high < low) high += wrap;
                    best = low + (high - low) * local_0.x;
                    best_magnitude = magnitude;
                    if (wrap < best) best -= wrap;
                }
            }
            position += 2u;
        }
    }
    return best;
}

// 0x08902884 (out = a0, object = a1, source = a2): samples the object's circular track of 40-byte points. The
// point index comes from find_key_index_before(object, wrap_by_period(object, source->+4)), the two angles
// source->+0 and point->+0x24 drive two subtract_and_wrap calls whose ratio f20 = first / second scales the
// tangents; the point's +0xC..+0x14 (or +0x18..+0x20 on the non-negative side of source->+0) is combined with
// the next point's into a direction, normalized, scaled by |source->+0|, offset by source->+0 and lifted by 3;
// out is written and returned, and cast_down_from_position(object, sp + 0x90, out) may replace out->+4 with sp + 0x94.
GT_FUNCTION(0x08902884u, get_point_beside_track, Void, (Game &game, Ptr<Vector3> out, Ptr<Object_08900DE8> object, Ptr<Object_08902884_2> source)) {
    GT_FRAME(0x100u);
    GT_LOCAL(Object_088D2D10_1, local_90, 0x90u);

    const float ratio_base = wrap_by_period(game, object, source->position);
    const u32 slot = find_key_index_before(game, object, ratio_base);

    const u32 count = object->row_count;
    const Ptr<Object_08902C00_3> elements = pointer_cast<Object_08902C00_3>(object->table);
    const Ptr<Object_08902C00_3> current = elements + slot * 40u;
    const Ptr<Object_08902C00_3> next = (slot + 1u == count) ? elements : Ptr<Object_08902C00_3>(elements + (slot + 1u) * 40u);

    const float angle = current->angle;
    const float first = subtract_and_wrap(game, object, 0u, ratio_base, angle);
    const float second = subtract_and_wrap(game, object, 0u, next->angle, angle);
    const float ratio = first / second;

    // The current and the next point's vectors; the next one is also kept at sp + 0x6C for the last add.
    const u32 vec_current = frame.at(0x78u);
    put_float(game, vec_current, current->fC.x);
    put_float(game, vec_current + 4u, current->fC.f4);
    put_float(game, vec_current + 8u, current->fC.z);
    const u32 vec_next = frame.at(0x60u);
    put_float(game, vec_next, next->fC.x);
    put_float(game, vec_next + 4u, next->fC.f4);
    put_float(game, vec_next + 8u, next->fC.z);
    subtract_vector3(game, vec_next, vec_next, vec_current);

    // The difference goes to sp + 0x48 and to sp + 0x6C, is scaled by the ratio and offset by the current point.
    const u32 difference = frame.at(0x48u);
    const u32 difference_copy = frame.at(0x6Cu);
    for (u32 offset = 0u; offset < 12u; offset += 4u) {
        const float value = float_at(game, vec_next + offset);
        put_float(game, difference + offset, value);
        put_float(game, difference_copy + offset, value);
    }
    scale_vector3(game, difference, ratio);
    const u32 sum = frame.at(0x54u);
    for (u32 offset = 0u; offset < 12u; offset += 4u) put_float(game, sum + offset, float_at(game, difference + offset));
    add_vector3(game, sum, sum, vec_current);
    for (u32 offset = 0u; offset < 12u; offset += 4u) put_float(game, difference_copy + offset, float_at(game, sum + offset));

    // source->+0 picks the point's tangent (+0x18..+0x20) or its position (+0x0..+0x8); the next point's copy of
    // the same triple goes to sp + 0x3C.
    const u32 line = frame.at(0x3Cu);
    if (0.0f <= source->lateral) {
        for (u32 offset = 0u; offset < 12u; offset += 4u) {
            put_float(game, vec_current + offset, float_at(game, current + 0x18u + offset));
            put_float(game, line + offset, float_at(game, next + 0x18u + offset));
        }
    } else {
        for (u32 offset = 0u; offset < 12u; offset += 4u) {
            put_float(game, vec_current + offset, float_at(game, current + offset));
            put_float(game, line + offset, float_at(game, next + offset));
        }
    }
    subtract_vector3(game, line, line, vec_current);

    const u32 offset_scaled = frame.at(0x24u);
    for (u32 offset = 0u; offset < 12u; offset += 4u) put_float(game, offset_scaled + offset, float_at(game, line + offset));
    scale_vector3(game, offset_scaled, ratio);
    const u32 placed = frame.at(0x30u);
    for (u32 offset = 0u; offset < 12u; offset += 4u) put_float(game, placed + offset, float_at(game, offset_scaled + offset));
    add_vector3(game, placed, placed, vec_current);

    // distance from the scaled difference: normalize and scale by |source->+0|.
    const u32 relative = frame.at(0x18u);
    for (u32 offset = 0u; offset < 12u; offset += 4u) put_float(game, relative + offset, float_at(game, placed + offset));
    subtract_vector3(game, relative, relative, difference_copy);
    const u32 direction = frame.at(0x84u);
    for (u32 offset = 0u; offset < 12u; offset += 4u) put_float(game, direction + offset, float_at(game, relative + offset));
    const float squared = get_squared_length_vector3(game, direction);
    scale_vector3(game, direction, 1.0f / std::sqrt(squared));

    const u32 final_vector = frame.at(0xCu);
    for (u32 offset = 0u; offset < 12u; offset += 4u) put_float(game, final_vector + offset, float_at(game, direction + offset));
    scale_vector3(game, final_vector, std::fabs(float(source->lateral)));

    const u32 base = frame.at(0u);
    for (u32 offset = 0u; offset < 12u; offset += 4u) {
        const float value = float_at(game, final_vector + offset);
        put_float(game, base + offset, value);
        put_float(game, out + offset, value);
    }
    add_vector3(game, base, base, difference_copy);
    const float lifted = float_at(game, base + 4u) + 3.0f;
    out->x = float_at(game, base);
    out->y = lifted;
    out->z = float_at(game, base + 8u);
    for (u32 offset = 0u; offset < 12u; offset += 4u) put_float(game, base + offset, float_at(game, out + offset));

    local_90.f30 = 0u;
    local_90.f34 = 0xFFFFFFFFu;
    if (cast_down_from_position(game, object, &local_90, out) != 0u)
        out->y = local_90.y;
}

// With a position at or below zero, or above self's word +0x14, copies other's 12 bytes to frame +0x14, raises its +4
// float by 0.5, sets frame +0x50 / +0x54 to 0 / -1, runs cast_down_from_position and asks get_distance_along_track for the used position; a
// negative answer writes 0 to out and -1.0 to out + 4. find_key_index_before(self) is asked with that position, and with a
// positive count at self + 0x54 the records at word(self + 0x58) (+ i * 0x28) are tried in a zig-zag walk: locate_point_between_rows
// writes a float at frame + 0x10, ending when it is at least zero (out + 4 = it, out = frame + 0xC); exhaustion writes
// out + 4 = -1.0 and out = 0.
GT_FUNCTION(0x08902F00u, locate_point_on_track, Void, (Game &game, Ptr<Object_088FAC80> out, Ptr<Object_08900DE8> self, Ptr<Object_088FAC80_2> other, float position)) {
    GT_FRAME(0x90u);
    GT_LOCAL(float, local_0, 0u);
    GT_LOCAL(Object_0890265C_2, local_4, 4u);
    GT_LOCAL(Object_08902C00, local_C, 0xCu);
    GT_LOCAL(Vector3, local_14, 0x14u);
    GT_LOCAL(Object_088D2D10_1, local_20, 0x20u);
    float used = position;
    if (position <= 0.0f || self->wrap_period < position) {
        gt_libc_memmove(game, pointer_cast<u8>(&local_14), pointer_cast<u8>(other), 0xCu);
        local_14.y = local_14.y + 0.5f;
        local_20.f30 = 0u;
        local_20.f34 = 0xFFFFFFFFu;
        cast_down_from_position(game, self, &local_20, &local_14);
        local_4.f0 = local_20.f30;
        local_4.requested = local_20.f34;
        const float value = get_distance_along_track(game, self, &local_14, &local_4);
        local_C.f0 = value;
        if (value < 0.0f) {
            out->f0 = 0.0f;
            out->track_position = -1.0f;
            return;
        }
        local_0 = 0.0f;
        used = 0.0f < value ? local_C.f0 : local_0;
    }
    const u32 first = find_key_index_before(game, self, used);
    s32 count = static_cast<s32>(self->row_count);
    if (count <= 0) {
        out->track_position = -1.0f;
        out->f0 = 0.0f;
        return;
    }
    u32 cursor = first;
    u32 index = 0u;
    u32 sum = cursor + index;
    for (;;) {
        cursor = (index & 1u) != 0u ? sum : cursor - index;
        const u32 adjusted = static_cast<s32>(cursor) < 0 ? cursor + static_cast<u32>(count) : cursor;
        const u32 slot = static_cast<u32>(static_cast<s32>(adjusted) % count);
        const Ptr<Object_08902C00_3> table = pointer_cast<Object_08902C00_3>(self->table);
        const Ptr<Object_08902C00_3> record = table + slot * 0x28u;
        const s32 following = static_cast<s32>(slot) + 1;
        const Ptr<Object_08902C00_3> next = count == following ? table : Ptr<Object_08902C00_3>(table + static_cast<u32>(following) * 0x28u);
        locate_point_between_rows(game, &local_C, self, address_of(other->point), record, next);
        const float value = local_C.f4;
        if (0.0f <= value) {
            out->track_position = value;
            out->f0 = local_C.f0;
            return;
        }
        ++index;
        count = static_cast<s32>(self->row_count);
        if (!(static_cast<s32>(index) < count)) break;
        sum = cursor + index;
    }
    out->track_position = -1.0f;
    out->f0 = 0.0f;
}

// get_first_pair_row_word(this, i) -> the first word of entry i (8-byte entries at +0x58), or 0 when i isn't
// below the u16 count at +0x38.
GT_FUNCTION(0x08903350u, get_first_pair_row_word, Word, (Game &game, Ptr<Object_08903350> self, u32 index)) {
    const auto i = static_cast<s32>(index);
    u32 value = 0u;
    if (i < static_cast<s32>(self->row_count))
        value = self->rows[index].f0;
    return value;
}

// get_address_of_element with other constants:
GT_FUNCTION(0x089033B0u, get_first_pair_row_address, Word, (Game &game, Ptr<Object_089033B0> self, s32 index)) {
    u32 element = 0u;
    if (index < static_cast<s32>(self->row_count))
        element = self->rows + (static_cast<u32>(index) << 3);
    return element;
}

// find_first_row_above_2(this, x) -> the first i < get_first_pair_row_word(this, 0) with x < get_first_pair_row_value(this, i, 0), else
// the count.
GT_FUNCTION(0x089033D8u, find_first_row_above_2, Word, (Game &game, Ptr<Object_08903350> self, float x)) {
    GT_FRAME(0x20u);
    const auto count = static_cast<s32>(get_first_pair_row_word(game, self, 0u));
    s32 i = 0;
    for (; i < count; ++i)
        if (x < get_first_pair_row_value(game, self, static_cast<u32>(i), 0u)) break;
    return static_cast<u32>(i);
}

// find_key_index_before_2(this, t) -> the index of the last of the +0x3C 40-byte keys (at +0x60, time +0x24) at or
// before t, all times taken relative to the first and wrapped by the period +0x14; 0 for fewer than two.
GT_FUNCTION(0x0890345Cu, find_key_index_before_2, Word, (Game &game, Ptr<Object_08903350> self, float time)) {
    const Ptr<Object_08905000_3> keys = self->points;
    const float first = keys->track_position;
    float t = time - first;
    if (t < 0.0f) t = t + self->period;
    const auto count = static_cast<s32>(self->record_count);
    if (count < 2) {
        return 0u;
    }
    s32 low = 1, high = count;
    do {
        const s32 mid = (low + high) / 2;
        float key = keys[mid].track_position - first;
        if (key < 0.0f) key = key + self->period;
        if (key < t) low = mid + 1;
        else high = mid;
    } while (low < high);
    return static_cast<u32>(low - 1);
}

// wrap_by_period_2(this, x) -> x wrapped by the period (the float at this + 20): x - period * trunc(x / period) when x is above the period,
// x - period * trunc(x / period - 1) when x is negative, else x.
GT_FUNCTION(0x08903504u, wrap_by_period_2, Float, (Game &game, Ptr<Object_08903350> self, float x)) {
    const float period = self->period;
    if (period < x) {
        const float quotient = x / period;
        const auto whole = static_cast<float>(static_cast<s32>(truncated_word(quotient)));
        x = x - hot::psp_mul(period, whole);
    } else if (x < 0.0f) {
        const float quotient = x / period - 1.0f;
        const auto whole = static_cast<float>(static_cast<s32>(truncated_word(quotient)));
        x = x - hot::psp_mul(period, whole);
    }
    return x;
}

// get_wrapped_difference(a in $f12, b in $f13, period holder, raw) -> a - b, wrapped into
// [-period/2, period/2] (one period at most) unless `raw` (a byte) is set; the period is at +0x14.
GT_FUNCTION(0x08903568u, get_wrapped_difference, Float, (Game &game, Ptr<Object_08903350> holder, u32 raw, float a, float b)) {
    float delta = a - b;
    if ((raw & 0xFFu) == 0u) {
        const float period = holder->period;
        const float half = period * 0.5f;
        if (half < delta) {
            delta = delta - period;
        } else if (delta < -half) {
            delta = delta + period;
        }
    }
    return delta;
}

// get_crossing_ratio_2(this, a, b, c) -> the signed crossing ratio of the triangle (a, b, c) along the course
// (get_wrapped_difference distances, as get_turn_orientation): -d(b,a) / d(c,b) or d(b,a) / d(c,b) for a consistent turn, else
// 0.
GT_FUNCTION(0x089035B4u, get_crossing_ratio_2, Float, (Game &game, Ptr<Object_08903350> self, float a, float b, float c)) {
    GT_FRAME(0x20u);
    const float first = get_wrapped_difference(game, self, 0u, c, b);
    const float second = get_wrapped_difference(game, self, 0u, b, a);
    const float third = get_wrapped_difference(game, self, 0u, c, a);
    float result = 0.0f;
    if (0.0f < first && second < 0.0f && 0.0f <= third) result = -second / first;
    else if (first < 0.0f && 0.0f < second && third <= 0.0f) result = second / first;
    return result;
}

// get_turn_orientation(this, a, b, c) -> the orientation of the triangle (a, b, c) along the course (get_wrapped_difference
// distances): 1 or -1 when the three signs show a consistent turn, else 0.
GT_FUNCTION(0x089036ACu, get_turn_orientation, Word, (Game &game, Ptr<Object_08903350> self, float a, float b, float c)) {
    GT_FRAME(0x20u);
    const float first = get_wrapped_difference(game, self, 0u, c, b);
    const float second = get_wrapped_difference(game, self, 0u, b, a);
    const float third = get_wrapped_difference(game, self, 0u, c, a);
    u32 result = 0u;
    if (0.0f < first && second < 0.0f && 0.0f <= third) result = 1u;
    else if (first < 0.0f && 0.0f < second && third <= 0.0f) result = 0xFFFFFFFFu;
    return result;
}

// visit_cell_segments_in_area(this, const int cell[2], visit, arg, float min_x, float min_z, float max_x, float max_z): each
// point of the cell's run (cells +0x78, 12 bytes: start and count << 24 at +0x8; indices +0x8C into the
// 16-byte points +0x84) whose segment to the next point (+0xC: link) can touch the box (Cohen-Sutherland
// outcodes) is visited (visit(point, arg)); nothing for a negative cell.
GT_FUNCTION(0x0890379Cu, visit_cell_segments_in_area, Void,
            (Game &game, Ptr<Object_08903350> self, Ptr<Object_088FACE8_1> cell, u32 visit, Ptr<Object_088AB42C> arg, float min_x, float min_z, float max_x, float max_z)) {
    if (static_cast<s32>(cell->f4) < 0) return;
    const u32 run = self->triangles[cell->f0].f8;
    const u32 start = run & 0x00FFFFFFu;
    const u32 end = start + (run >> 24);
    if (!(static_cast<s32>(start) < static_cast<s32>(end))) return;
    GT_FRAME(0x30u);
    const auto outcode = [&](Ptr<Object_0890379C_next> point) {
        const float x = point->f0, z = point->f8;
        u32 code = x < min_x ? 1u : 0u;
        if (max_x < x) code |= 2u;
        if (z < min_z) code |= 4u;
        if (max_z < z) code |= 8u;
        return code;
    };
    for (u32 i = start; i != end; ++i) {
        const auto index = static_cast<s32>(static_cast<s16>(self->f8C[i]));
        const u32 point = self->f84 + (static_cast<u32>(index) << 4);
        const u32 code = outcode(point);
        if (code != 0u) {
            const auto link = s16_at(game, point + 12u);
            const Ptr<Object_0890379C_next> next = point + 16u + (link < 0 ? static_cast<u32>(link) << 4 : 0u);
            if ((outcode(next) & code) != 0u) continue;
        }
        (void)call_address(game, visit, {point, arg});
    }
}

// relocate_object_with_tables(object = a0): delta = object - object[4]; when it is zero returns (v0 = the old object[4]). Otherwise object[4] = object and each non-zero pointer field at +0x58 .. +0x84 (step 4), +0x8C, +0x90, +0x9C gets + delta;
// then func_088FB578(object[0x58] + 8 * i, delta) for i < halfword[0x38], func_088FB560(object[0x7C] + 16 * i, delta) for i < halfword[0x4A], relocate_table_pointers(object[0x9C] + 32 * i, delta) for i < halfword[0x54]. v0 = 0.
// Branches the routes do not take (checked against the asm by hand): delta == 0 (the early return) and zero-valued pointer fields; every compared case rebased all fifteen fields.
GT_FUNCTION(0x08903958u, relocate_object_with_tables, Void, (Game &game, Ptr<Object_08903958> object)) {
    const Ptr<Object_08903958> old_base = object->f4;
    const u32 delta = object - old_base;
    if (delta == 0u) return;
    object->f4 = object;
    static constexpr u32 kFields[] = {0x58u, 0x5Cu, 0x60u, 0x64u, 0x68u, 0x6Cu, 0x70u, 0x74u, 0x78u, 0x7Cu, 0x80u, 0x84u, 0x8Cu, 0x90u, 0x9Cu};
    for (const u32 field : kFields) {
        const u32 value = word(game, object + field);
        if (value != 0u) put(game, object + field, delta + value);
    }
    for (u32 i = 0u; i < u32(object->first_count); ++i) (void)func_088FB578(game, object->first_table + (i << 3), delta);
    for (u32 i = 0u; i < u32(object->f4A); ++i) (void)func_088FB560(game, object->second_table + (i << 4), delta);
    for (u32 i = 0u; i < u32(object->third_count); ++i) (void)relocate_table_pointers(game, object->third_table + (i << 5), delta);
}

} // namespace gt::game
