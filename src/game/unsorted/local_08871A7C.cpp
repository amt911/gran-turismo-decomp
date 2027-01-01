// Functions that share the helpers of this file.
#include "gt/globals/08C89.hpp"
#include "gt/globals/08C8A.hpp"
#include "gt/globals/08CDD.hpp"
#include "gt/globals/08CE0.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/0887.hpp"
#include "gt/types/0891.hpp"
#include "gt/types/0892.hpp"
#include "gt/types/08B2.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/0887.hpp"
#include "gt/functions/0890.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"

#include <bit>
#include <cmath>

namespace gt::game {

using namespace structured;

namespace {

float call_virtual_float(Game &game, u32 object, u32 slot, float argument) {
    u32 answer = 0u;
    u32 kept_v1 = 0u;
    kept_v1 = word(game, object);
    answer = word(game, kept_v1 + slot);
    return call_pointer(game, answer, {object}, {argument}).f0;
}

void tween_restart(Game &game, u32 tween, u32 value) {
    put(game, tween + 8u, value);
    put(game, tween + 0xCu, 0u);
    put(game, tween + 0x20u, word(game, tween + 0x20u) & ~3u);
    put(game, tween + 0x10u, word(game, tween + 8u));
    put(game, tween + 0x14u, word(game, tween + 0xCu));
    put(game, tween + 0x18u, word(game, tween + 8u));
    put(game, tween + 0x1Cu, word(game, tween + 0xCu));
}

void tween_step(Game &game, u32 tween, float step) {
    const float elapsed = float_at(game, tween + 0x1Cu);
    const float duration = float_at(game, tween + 0x14u);
    if (duration <= elapsed) {
        const u32 flags = word(game, tween + 0x20u);
        put(game, tween + 0x18u, word(game, tween + 0x10u));
        put(game, tween + 0x20u, ((flags & ~2u) | ((flags & 1u) << 1)) & ~1u);
        return;
    }
    const u32 flags = word(game, tween + 0x20u);
    float t = elapsed / duration;
    if (((flags >> 2) & 1u) != 0u) {
        const float wave = compute_sine_2(game, hot::psp_mul(t - 0.5f, std::bit_cast<float>(0x40490FDBu)));
        t = hot::psp_mul(wave + 1.0f, 0.5f);
    }
    const float start = float_at(game, tween + 8u);
    const float shape = raise_to_power_checked(game, t, float_at(game, tween + 4u));
    const u32 running = flags | 2u;
    put(game, tween + 0x20u, running);
    put_float(game, tween + 0x18u, start + hot::psp_mul(shape, float_at(game, tween + 0x10u) - start));
    if ((running & 1u) != 0u) put(game, tween + 0x20u, running & ~1u);
    else put_float(game, tween + 0x1Cu, step + elapsed);
}

void copy_record(Game &game, u32 to, u32 from) {
    for (u32 i = 0u; i < 0xEDu; ++i) put8(game, to + i, u8_at(game, from + i));
}

} // namespace

// update_camera_rig(self, clock): one frame of a camera rig. Restarts the rig's first tween ((self+0xC)+4) when the
// controller self+8 reports state 4 (is_flag_bit_set), refreshes its +4 from func_0890AF20 when that tween sits at
// 0x08D75378, restarts the second / third tweens (+0x28 / +0x4C) with func_0887C9D0 / func_0887C9E0 of the target
// func_0886AFA8(self+8)+4 when they are idle, and steps all three by clock->slot 0x1C x get_value_unless_flagged x 60 frames. When
// the scene object func_0886F8D4 of get_child(self+4, 5) exists and state 4 is off, it reads the object's lens
// values (slots 0xB4 / 0xB8 / 0xBC) into the target (copy_three_words_to_member .. func_0887C914, six of them by 0x08C8918C).
// Then the target gets the distance (+4 + +0x1C, three lanes), and the angles +0x28 + +0x40 and +0x4C + +0x64.
GT_FUNCTION(0x08871A7Cu, update_camera_rig, Void, (Game &game, Ptr<Object_08871A7C> self, u32 clock)) {
    GT_FRAME(0x50u);
    const u32 scratch = frame.at(0u);
    const Ptr<Object_08871A7C_rig_slot> rig_slot = address_of(self->rig_slot);
    const u32 owner = func_0886AFA8(game, self->owner_id);
    const u32 target = owner + 4u;
    const u32 camera = func_0886B060(game, self->owner_id, 0u);
    if (is_flag_bit_set(game, self->owner_id, 4u) != 0u) tween_restart(game, rig_slot->rig + 4u, 0u);
    Ptr<Object_08871A7C_first> first = address_of(rig_slot->rig->first_params);
    if (!(first->f1C < first->f14) &&
        first->distance_offset == g_08D75378) {
        func_0890AF20(game, camera, scratch);
        put(game, rig_slot->rig + 4u, word(game, scratch));
    }
    Ptr<Object_08871A7C_rig> rig = rig_slot->rig;
    if (((rig->f48 >> 1) & 1u) == 0u) {
        const float answer = func_0887C9D0(game);
        const float value = answer;
        tween_restart(game, rig + 0x28u, std::bit_cast<u32>(value));
        rig = rig_slot->rig;
    }
    if (((rig->second_flags >> 1) & 1u) == 0u) {
        const float answer_2 = func_0887C9E0(game);
        tween_restart(game, rig + 0x4Cu, std::bit_cast<u32>(answer_2));
    }
    const float answer_3 = call_virtual(game, clock, 0x1Cu, {clock}).f0;
    const float answer_4 = get_value_unless_flagged(game, self->owner_id);
    rig = rig_slot->rig;
    const float step = hot::psp_mul(hot::psp_mul(answer_3, answer_4), 60.0f);
    for (const u32 offset : {4u, 0x28u, 0x4Cu}) tween_step(game, rig + offset, step);
    u32 scene = get_child(game, self->parent_id, 5u);
    if (scene != 0u) {
        func_0886F8CC(game);
        func_0886F8E4(game);
        scene = func_0886F8D4(game);
    }
    if (scene != 0u && is_flag_bit_set(game, self->owner_id, 4u) == 0u) {
        put(game, frame.at(0xCu), 0u);
        call_virtual(game, scene, 0xB4u, {scene, scratch});
        copy_three_words_to_member(game, target, scratch);
        call_virtual(game, scene, 0xB8u, {scene, 1u, scratch});
        set_second_four_floats(game, target, scratch);
        call_virtual(game, scene, 0xB8u, {scene, 3u, scratch});
        set_third_four_words(game, target, scratch);
        call_virtual(game, scene, 0xB8u, {scene, 2u, scratch});
        func_0887C90C(game);
        for (u32 i = 0u; i < 6u; ++i) {
            call_virtual(game, scene, 0xB8u, {scene, table_camera_rig_values[i], scratch});
            func_0887C914(game);
        }
        const float answer_5 = call_slot(game, scene, 0xBCu, {scene}).f0;
        const float lens = answer_5;
        if (0.0f <= lens) put_float(game, rig_slot->rig + 4u, lens);
    }
    rig = rig_slot->rig;
    const float distance = float_at(game, rig + 4u) + rig->first_params.distance_offset;
    put_float(game, scratch, distance);
    put_float(game, scratch + 8u, distance);
    put_float(game, scratch + 4u, distance);
    func_0890AEF8(game);
    func_0887C9F8(game);
    rig = rig_slot->rig;
    // the float-only setters keep v0 = the rig the original loads before each
    func_0887C998(game);
    rig = rig_slot->rig;
    func_0887C9C8(game);
}

// Class_08CC5EE0_apply_driver_view_sway(self, matrix): the driver-view sway matrix. The owner (self+0xC)->+0x244 gives its velocity (slot 0x38);
// three stages each turn it by self+0x10 / +0x20 / +0x30 (subtract_vector4) and scale it by 0x08CDDD68 (divide_vector4_by_scalar),
// and the stages become the new +0x10..+0x3C (the third one zeroed while the counter self+0x1CC runs down). The last
// stage, rotated by the matrix's angles (+0x50..+0x58), gives three lanes clamped to [-0x08C8A638, 500] / 500 where
// their size passes 200 (flag), faded below 60 km/h of sqrt_or_zero(length of stage two) x 3.6; a flag seen twice in a
// row clears them (byte self+0x1D0). Unless the view object (func_089260EC(self+0xC))->slot 8 accepts 2 or 4, the
// matrix gets offset / pitch / yaw / roll through the filters at +0x148 / +0x1A0 / +0x174 (mode self+8 == 1), or
// pitch / yaw through the filters at +0x40 / +0x98.
GT_FUNCTION(0x0892381Cu, Class_08CC5EE0_apply_driver_view_sway, Void, (Game &game, Ptr<Object_08920C68> self, Ptr<Object_0886CBE8_1> matrix)) {
    GT_FRAME(0x150u);
    const auto at = [&](u32 offset) { return frame.at(offset); };
    const auto copy = [&](u32 to, u32 from) {
        for (u32 i = 0u; i < 16u; i += 4u) put(game, to + i, word(game, from + i));
    };
    constexpr u32 kScale = &g_frame_step;
    const Ptr<Object_08920064_result> owner = self->owner->target_vehicle;
    copy(at(0x3Cu), call_virtual(game, owner, 0x38u, {owner}).v0);
    subtract_vector4(game, at(0x3Cu), at(0x3Cu), address_of(self->f10));
    copy(at(0x4Cu), at(0x3Cu));
    divide_vector4_by_scalar(game, at(0x4Cu), float_at(game, kScale));
    copy(at(0x1Cu), at(0x4Cu));
    copy(at(0x5Cu), at(0x4Cu));
    subtract_vector4(game, at(0x1Cu), at(0x1Cu), address_of(self->f20));
    copy(at(0x2Cu), at(0x1Cu));
    divide_vector4_by_scalar(game, at(0x2Cu), float_at(game, kScale));
    copy(at(0xCu), at(0x2Cu));
    u32 third[4];
    for (u32 i = 0u; i < 4u; ++i) third[i] = word(game, at(0x2Cu + i * 4u));
    subtract_vector4(game, at(0xCu), at(0xCu), self + 0x30u);
    copy(at(0x6Cu), at(0xCu));
    const u32 countdown = self->countdown;
    if (signed_of(countdown) > 0) {
        self->countdown = countdown - 1u;
        for (u32 i = 0u; i < 16u; i += 4u) put(game, at(0x6Cu + i), 0u);
    }
    copy(self + 0x10u, call_virtual(game, owner, 0x38u, {owner}).v0);
    copy(self + 0x20u, at(0x5Cu));
    for (u32 i = 0u; i < 4u; ++i) self->f30[i] = third[i];
    const u32 turn = at(0x90u);
    func_08B4E648(game, turn);
    rotate_about_z(game, turn, matrix->rotation_z);
    rotate_about_x(game, turn, -matrix->rotation_x);
    rotate_about_y(game, turn, -matrix->rotation_y);
    const Ptr<float> lanes = at(0x7Cu);
    transform_vector4_by_matrix(game, lanes, turn, at(0x6Cu));
    const float low = -g_driver_view_sway_low;
    bool flagged = false;
    for (u32 i = 0u; i < 3u; ++i) {
        put(game, at(i * 4u), 0u);
        float x = lanes[i];
        if (!(200.0f < std::fabs(x))) continue;
        flagged = true;
        if (x < low) {
            x = low;
            lanes[i] = low;
        }
        if (500.0f < x) {
            x = 500.0f;
            lanes[i] = 500.0f;
        }
        const float ratio = x / 500.0f;
        lanes[i] = ratio;
        put_float(game, at(i * 4u), ratio);
    }
    const float answer = get_squared_length_vector4(game, at(0x5Cu));
    const float speed = hot::psp_mul(sqrt_or_zero(game, answer), std::bit_cast<float>(0x40666666u));
    if (speed < 60.0f) {
        const float fade = speed / 60.0f;
        put_float(game, at(8u), hot::psp_mul(fade, float_at(game, at(8u))));
        put_float(game, at(0u), hot::psp_mul(float_at(game, at(0u)), fade));
        put_float(game, at(4u), hot::psp_mul(fade, float_at(game, at(4u))));
    }
    if (!flagged) {
        self->f1D0 = 0u;
    } else if (self->f1D0 != 1u) {
        self->f1D0 = 1u;
    } else {
        for (u32 i = 0u; i < 12u; i += 4u) put(game, at(i), 0u);
        self->f1D0 = 0u;
    }
    const u32 view = func_089260EC(game, pointer_cast<Object_089260EC>(self->owner));
    if (call_virtual(game, view, 8u, {view, 2u}).v0 != 0u) return;
    if (call_virtual(game, view, 8u, {view, 4u}).v0 != 0u) return;
    if (self->f8 != 1u) {
        const float lateral = float_at(game, at(8u));
        const float pitch_in = hot::psp_mul(lateral, std::bit_cast<float>(0xC0060A92u));
        float yaw_in = 0.0f;
        // A filter that does not write f0 hands on the last constant loaded into it (0.5, or 2 pi / 3 in the branch).
        float_before(game, 0.5f);
        if (std::fabs(lateral) < 0.5f) {
            yaw_in = hot::psp_mul(float_at(game, at(0u)), std::bit_cast<float>(0x40060A92u));
            float_before(game, std::bit_cast<float>(0x40060A92u));
        }
        rotate_about_x(game, matrix, call_virtual_float(game, self + 0x40u, 0x14u, pitch_in));
        rotate_about_z(game, matrix, call_virtual_float(game, self + 0x98u, 0x14u, yaw_in));
        return;
    }
    const float pitch_in = hot::psp_mul(float_at(game, at(8u)), std::bit_cast<float>(0xBF860A92u));
    const float side = float_at(game, at(0u));
    const u32 local = at(0xD0u);
    const auto offset = [&](u32 y, u32 z) {
        put(game, at(0x108u), z);
        put(game, at(0x104u), y);
        for (const u32 one : {0xD0u, 0xE4u, 0xF8u, 0x10Cu}) put_float(game, at(one), 1.0f);
        for (const u32 zero : {0xE0u, 0xF0u, 0x100u, 0xD4u, 0xF4u, 0xD8u, 0xE8u, 0xDCu, 0xECu, 0xFCu}) put(game, at(zero), 0u);
        func_08B4E9D4(game, matrix, local);
    };
    float_before(game, std::bit_cast<float>(0xBE19999Au));  // for a filter that does not write f0
    offset(0xBE19999Au, 0x3D75C28Fu);
    rotate_about_x(game, matrix, call_virtual_float(game, self + 0x148u, 0x14u, pitch_in));
    rotate_about_z(game, matrix, call_virtual_float(game, self + 0x1A0u, 0x14u, hot::psp_mul(side, std::bit_cast<float>(0x3FB2B8C2u))));
    rotate_about_y(game, matrix, call_virtual_float(game, self + 0x174u, 0x14u, hot::psp_mul(side, std::bit_cast<float>(0x3F5F66F3u))));
    offset(0x3E19999Au, 0xBD75C28Fu);
}

// Class_08CD94F8_load_packet_with_flags(result, source): reads a 0xED-byte record from source+4 (created by find_first_accepting(source+0xC) when
// missing; its slot 8), runs it through build_remapped_packet(..., source+8) into result, and opens the flag set
// func_08B21C64(result). By the record's kind (half-word at +2): kinds 2-7 and 16-71 not divisible by 7 after 16 copy
// the flags of build_packet_from_record's record listed at 0x08CE0A34 (key, flag pairs to 0xFFFF; is_bit_set_2 / set_bit_value_2)
// and set 0xA when 0x17 and 0x18 are on, 0xC when 8 and 0x1A-0x1C are on; kinds 9 (8 + 1) and 23-29 ((kind - 16) / 7 ==
// 1) set 6 / 5 from flags 0x10 / 0x15 of build_packet_from_record_2's record. Returns result.
GT_FUNCTION(0x08B20DB0u, Class_08CD94F8_load_packet_with_flags, Word, (Game &game, Ptr<Object_08B20D10> result, Ptr<Object_08B20DB0_1> source)) {
    GT_FRAME(0x6C0u);
    const auto at = [&](u32 offset) { return frame.at(offset); };
    u32 reader = source->reader;
    if (reader == 0u) {
        reader = find_first_accepting(game, source->fC);
        source->reader = reader;
    }
    call_virtual(game, reader, 8u, {at(0x2D0u), reader});
    const Ptr<Object_08B218A4> base = at(0xEEu);
    copy_record(game, base, at(0x2D0u));
    build_remapped_packet(game, at(0x3C0u), base, source->f8);
    copy_record(game, at(0u), at(0x3C0u));
    copy_record(game, result, at(0u));
    const u32 kind = u16_at(game, at(0xF0u));
    const u32 flags = func_08B21C64(game, pointer_cast<Object_08B21C64>(result));
    const bool listed = (kind - 1u < 7u) ? kind - 1u != 0u : (kind - 16u < 0x38u && (kind - 16u) % 7u != 0u);
    const auto flag_set = [&](u32 make, u32 record_at) {
        call_address(game, make, {record_at, base});
        copy_record(game, at(0x1DCu), record_at);
        return func_08B21C64(game, at(0x1DCu));
    };
    const auto has = [&](u32 set, u32 flag) { return is_bit_set_2(game, set, flag) != 0u; };
    if (listed) {
        const u32 other = flag_set(0x08B20A78u, at(0x4B0u));
        for (Ptr<Object_08B20DB0_entry> entry = &g_packet_entry_table; u32(entry->f0) != 0xFFFFu; ++entry) {
            const u32 key = entry->f0;
            set_bit_value_2(game, flags, key, is_bit_set_2(game, other, entry->bit_index));
        }
        if (has(other, 0x17u) && has(other, 0x18u)) set_bit_value_2(game, flags, 0xAu, 1u);
        if (has(other, 8u) && has(other, 0x1Au) && has(other, 0x1Bu) && has(other, 0x1Cu))
            set_bit_value_2(game, flags, 0xCu, 1u);
    }
    u32 level = 0u;
    if (kind - 8u < 8u) level = kind - 8u;
    else if (kind - 16u < 0x38u) level = (kind - 16u) / 7u;
    if (level != 0u) {
        const u32 other = flag_set(0x08B3A480u, at(0x5A0u));
        if (level == 1u) {
            if (has(other, 0x10u)) set_bit_value_2(game, flags, 6u, 1u);
            if (has(other, 0x15u)) set_bit_value_2(game, flags, 5u, 1u);
        }
    }
    return result;
}

} // namespace gt::game
