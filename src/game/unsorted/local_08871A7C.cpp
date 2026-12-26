// Functions that share the helpers of this file.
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

void tween_restart(Runtime &rt, u32 tween, u32 value) {
    put(rt, tween + 8u, value);
    put(rt, tween + 0xCu, 0u);
    put(rt, tween + 0x20u, word(rt, tween + 0x20u) & ~3u);
    put(rt, tween + 0x10u, word(rt, tween + 8u));
    put(rt, tween + 0x14u, word(rt, tween + 0xCu));
    put(rt, tween + 0x18u, word(rt, tween + 8u));
    put(rt, tween + 0x1Cu, word(rt, tween + 0xCu));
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
        const float wave = func_08B66524(game, hot::psp_mul(t - 0.5f, std::bit_cast<float>(0x40490FDBu)));
        t = hot::psp_mul(wave + 1.0f, 0.5f);
    }
    const float start = float_at(game, tween + 8u);
    const float shape = func_08B67720(game, t, float_at(game, tween + 4u));
    const u32 running = flags | 2u;
    put(game, tween + 0x20u, running);
    put_float(game, tween + 0x18u, start + hot::psp_mul(shape, float_at(game, tween + 0x10u) - start));
    if ((running & 1u) != 0u) put(game, tween + 0x20u, running & ~1u);
    else put_float(game, tween + 0x1Cu, step + elapsed);
}

void copy_record(Runtime &rt, u32 to, u32 from) {
    for (u32 i = 0u; i < 0xEDu; ++i) put8(rt, to + i, u8_at(rt, from + i));
}

} // namespace

// func_08871A7C(self, clock): one frame of a camera rig. Restarts the rig's first tween ((self+0xC)+4) when the
// controller self+8 reports state 4 (func_0886B444), refreshes its +4 from func_0890AF20 when that tween sits at
// 0x08D75378, restarts the second / third tweens (+0x28 / +0x4C) with func_0887C9D0 / func_0887C9E0 of the target
// func_0886AFA8(self+8)+4 when they are idle, and steps all three by clock->slot 0x1C x func_0886B0F8 x 60 frames. When
// the scene object func_0886F8D4 of func_0886A9A0(self+4, 5) exists and state 4 is off, it reads the object's lens
// values (slots 0xB4 / 0xB8 / 0xBC) into the target (func_0887CA78 .. func_0887C914, six of them by 0x08C8918C).
// Then the target gets the distance (+4 + +0x1C, three lanes), and the angles +0x28 + +0x40 and +0x4C + +0x64.
GT_FUNCTION(0x08871A7Cu, func_08871A7C, Void, (Game &game, u32 self, u32 clock)) {
    Frame frame(game, 0x50u);
    const u32 scratch = frame.at(0u);
    const u32 rig_slot = self + 0xCu;
    const u32 owner = func_0886AFA8(game, word(game, self + 8u));
    const u32 target = owner + 4u;
    const u32 camera = func_0886B060(game, word(game, self + 8u), 0u);
    if (func_0886B444(game, word(game, self + 8u), 4u) != 0u) tween_restart(game, word(game, rig_slot) + 4u, 0u);
    u32 first = word(game, rig_slot) + 4u;
    if (!(float_at(game, first + 0x1Cu) < float_at(game, first + 0x14u)) &&
        float_at(game, first + 0x18u) == float_at(game, 0x08D75378u)) {
        func_0890AF20(game, camera, scratch);
        put(game, word(game, rig_slot) + 4u, word(game, scratch));
    }
    u32 rig = word(game, rig_slot);
    if (((word(game, rig + 0x48u) >> 1) & 1u) == 0u) {
        const float answer = func_0887C9D0(game);
        const float value = answer;
        tween_restart(game, rig + 0x28u, std::bit_cast<u32>(value));
        rig = word(game, rig_slot);
    }
    if (((word(game, rig + 0x6Cu) >> 1) & 1u) == 0u) {
        const float answer_2 = func_0887C9E0(game);
        tween_restart(game, rig + 0x4Cu, std::bit_cast<u32>(answer_2));
    }
    const float answer_3 = call_virtual(game, clock, 0x1Cu, {clock}).f0;
    const float tick = answer_3;
    const float answer_4 = func_0886B0F8(game, word(game, self + 8u));
    const float rate = answer_4;
    rig = word(game, rig_slot);
    const float step = hot::psp_mul(hot::psp_mul(tick, rate), 60.0f);
    for (const u32 offset : {4u, 0x28u, 0x4Cu}) tween_step(game, rig + offset, step);
    u32 scene = func_0886A9A0(game, word(game, self + 4u), 5u);
    if (scene != 0u) {
        func_0886F8CC(game);
        func_0886F8E4(game);
        scene = func_0886F8D4(game);
    }
    if (scene != 0u && func_0886B444(game, word(game, self + 8u), 4u) == 0u) {
        put(game, frame.at(0xCu), 0u);
        call_virtual(game, scene, 0xB4u, {scene, scratch});
        func_0887CA78(game, target, scratch);
        call_virtual(game, scene, 0xB8u, {scene, 1u, scratch});
        func_0887CAA0(game, target, scratch);
        call_virtual(game, scene, 0xB8u, {scene, 3u, scratch});
        func_0887CAC8(game, target, scratch);
        call_virtual(game, scene, 0xB8u, {scene, 2u, scratch});
        func_0887C90C(game);
        for (u32 i = 0u; i < 6u; ++i) {
            call_virtual(game, scene, 0xB8u, {scene, word(game, 0x08C8918Cu + i * 4u), scratch});
            func_0887C914(game);
        }
        const float answer_5 = call_slot(game, scene, 0xBCu, {scene}).f0;
        const float lens = answer_5;
        if (0.0f <= lens) put_float(game, word(game, rig_slot) + 4u, lens);
    }
    rig = word(game, rig_slot);
    const float distance = float_at(game, rig + 4u) + float_at(game, rig + 0x1Cu);
    put_float(game, scratch, distance);
    put_float(game, scratch + 8u, distance);
    put_float(game, scratch + 4u, distance);
    func_0890AEF8(game);
    func_0887C9F8(game);
    rig = word(game, rig_slot);
      // the float-only setters keep v0 = the rig the original loads before each
    func_0887C998(game);
    rig = word(game, rig_slot);
    func_0887C9C8(game);
}

// func_0892381C(self, matrix): the driver-view sway matrix. The owner (self+0xC)->+0x244 gives its velocity (slot 0x38);
// three stages each turn it by self+0x10 / +0x20 / +0x30 (func_08B4A8D4) and scale it by 0x08CDDD68 (func_08B4A6D4),
// and the stages become the new +0x10..+0x3C (the third one zeroed while the counter self+0x1CC runs down). The last
// stage, rotated by the matrix's angles (+0x50..+0x58), gives three lanes clamped to [-0x08C8A638, 500] / 500 where
// their size passes 200 (flag), faded below 60 km/h of func_08B49D7C(length of stage two) x 3.6; a flag seen twice in a
// row clears them (byte self+0x1D0). Unless the view object (func_089260EC(self+0xC))->slot 8 accepts 2 or 4, the
// matrix gets offset / pitch / yaw / roll through the filters at +0x148 / +0x1A0 / +0x174 (mode self+8 == 1), or
// pitch / yaw through the filters at +0x40 / +0x98.
GT_FUNCTION(0x0892381Cu, func_0892381C, Void, (Game &game, u32 self, u32 matrix)) {
    Frame frame(game, 0x150u);
    const auto at = [&](u32 offset) { return frame.at(offset); };
    const auto copy = [&](u32 to, u32 from) {
        for (u32 i = 0u; i < 16u; i += 4u) put(game, to + i, word(game, from + i));
    };
    constexpr u32 kScale = 0x08CDDD68u;
    const u32 owner = word(game, word(game, self + 0xCu) + 0x244u);
    copy(at(0x3Cu), call_virtual(game, owner, 0x38u, {owner}).v0);
    func_08B4A8D4(game, at(0x3Cu), at(0x3Cu), self + 0x10u);
    copy(at(0x4Cu), at(0x3Cu));
    func_08B4A6D4(game, at(0x4Cu), float_at(game, kScale));
    copy(at(0x1Cu), at(0x4Cu));
    copy(at(0x5Cu), at(0x4Cu));
    func_08B4A8D4(game, at(0x1Cu), at(0x1Cu), self + 0x20u);
    copy(at(0x2Cu), at(0x1Cu));
    func_08B4A6D4(game, at(0x2Cu), float_at(game, kScale));
    copy(at(0xCu), at(0x2Cu));
    u32 third[4];
    for (u32 i = 0u; i < 4u; ++i) third[i] = word(game, at(0x2Cu + i * 4u));
    func_08B4A8D4(game, at(0xCu), at(0xCu), self + 0x30u);
    copy(at(0x6Cu), at(0xCu));
    const u32 countdown = word(game, self + 0x1CCu);
    if (signed_of(countdown) > 0) {
        put(game, self + 0x1CCu, countdown - 1u);
        for (u32 i = 0u; i < 16u; i += 4u) put(game, at(0x6Cu + i), 0u);
    }
    copy(self + 0x10u, call_virtual(game, owner, 0x38u, {owner}).v0);
    copy(self + 0x20u, at(0x5Cu));
    for (u32 i = 0u; i < 4u; ++i) put(game, self + 0x30u + i * 4u, third[i]);
    const u32 turn = at(0x90u);
    func_08B4E648(game, turn);
    func_08B4F47C(game, turn, float_at(game, matrix + 0x58u));
    func_08B4F2E4(game, turn, -float_at(game, matrix + 0x50u));
    func_08B4F3B0(game, turn, -float_at(game, matrix + 0x54u));
    const u32 lanes = at(0x7Cu);
    func_08B4A774(game, lanes, turn, at(0x6Cu));
    const float low = -float_at(game, 0x08C8A638u);
    bool flagged = false;
    for (u32 i = 0u; i < 3u; ++i) {
        put(game, at(i * 4u), 0u);
        float x = float_at(game, lanes + i * 4u);
        if (!(200.0f < std::fabs(x))) continue;
        flagged = true;
        if (x < low) {
            x = low;
            put_float(game, lanes + i * 4u, low);
        }
        if (500.0f < x) {
            x = 500.0f;
            put_float(game, lanes + i * 4u, 500.0f);
        }
        const float ratio = x / 500.0f;
        put_float(game, lanes + i * 4u, ratio);
        put_float(game, at(i * 4u), ratio);
    }
    const float answer = func_08B4A744(game, at(0x5Cu));
    const float speed = hot::psp_mul(func_08B49D7C(game, answer), std::bit_cast<float>(0x40666666u));
    if (speed < 60.0f) {
        const float fade = speed / 60.0f;
        put_float(game, at(8u), hot::psp_mul(fade, float_at(game, at(8u))));
        put_float(game, at(0u), hot::psp_mul(float_at(game, at(0u)), fade));
        put_float(game, at(4u), hot::psp_mul(fade, float_at(game, at(4u))));
    }
    if (!flagged) {
        put8(game, self + 0x1D0u, 0u);
    } else if (u8_at(game, self + 0x1D0u) != 1u) {
        put8(game, self + 0x1D0u, 1u);
    } else {
        for (u32 i = 0u; i < 12u; i += 4u) put(game, at(i), 0u);
        put8(game, self + 0x1D0u, 0u);
    }
    const u32 view = func_089260EC(game, word(game, self + 0xCu));
    if (call_virtual(game, view, 8u, {view, 2u}).v0 != 0u) return;
    if (call_virtual(game, view, 8u, {view, 4u}).v0 != 0u) return;
    if (word(game, self + 8u) != 1u) {
        const float lateral = float_at(game, at(8u));
        const float pitch_in = hot::psp_mul(lateral, std::bit_cast<float>(0xC0060A92u));
        float yaw_in = 0.0f;
        // A filter that does not write f0 hands on the last constant loaded into it (0.5, or 2 pi / 3 in the branch).
        float_before(game, 0.5f);
        if (std::fabs(lateral) < 0.5f) {
            yaw_in = hot::psp_mul(float_at(game, at(0u)), std::bit_cast<float>(0x40060A92u));
            float_before(game, std::bit_cast<float>(0x40060A92u));
        }
        func_08B4F2E4(game, matrix, call_virtual_float(game, self + 0x40u, 0x14u, pitch_in));
        func_08B4F47C(game, matrix, call_virtual_float(game, self + 0x98u, 0x14u, yaw_in));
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
    func_08B4F2E4(game, matrix, call_virtual_float(game, self + 0x148u, 0x14u, pitch_in));
    func_08B4F47C(game, matrix, call_virtual_float(game, self + 0x1A0u, 0x14u, hot::psp_mul(side, std::bit_cast<float>(0x3FB2B8C2u))));
    func_08B4F3B0(game, matrix, call_virtual_float(game, self + 0x174u, 0x14u, hot::psp_mul(side, std::bit_cast<float>(0x3F5F66F3u))));
    offset(0x3E19999Au, 0xBD75C28Fu);
}

// func_08B20DB0(result, source): reads a 0xED-byte record from source+4 (created by func_08B20C48(source+0xC) when
// missing; its slot 8), runs it through func_08B22E94(..., source+8) into result, and opens the flag set
// func_08B21C64(result). By the record's kind (half-word at +2): kinds 2-7 and 16-71 not divisible by 7 after 16 copy
// the flags of func_08B20A78's record listed at 0x08CE0A34 (key, flag pairs to 0xFFFF; func_08B21410 / func_08B21758)
// and set 0xA when 0x17 and 0x18 are on, 0xC when 8 and 0x1A-0x1C are on; kinds 9 (8 + 1) and 23-29 ((kind - 16) / 7 ==
// 1) set 6 / 5 from flags 0x10 / 0x15 of func_08B3A480's record. Returns result.
GT_FUNCTION(0x08B20DB0u, func_08B20DB0, Word, (Game &game, u32 result, u32 source)) {
    Frame frame(game, 0x6C0u);
    const auto at = [&](u32 offset) { return frame.at(offset); };
    u32 reader = word(game, source + 4u);
    if (reader == 0u) {
        reader = func_08B20C48(game, word(game, source + 0xCu));
        put(game, source + 4u, reader);
    }
    call_virtual(game, reader, 8u, {at(0x2D0u), reader});
    const u32 base = at(0xEEu);
    copy_record(game, base, at(0x2D0u));
    func_08B22E94(game, at(0x3C0u), base, word(game, source + 8u));
    copy_record(game, at(0u), at(0x3C0u));
    copy_record(game, result, at(0u));
    const u32 kind = u16_at(game, at(0xF0u));
    const u32 flags = func_08B21C64(game, result);
    const bool listed = (kind - 1u < 7u) ? kind - 1u != 0u : (kind - 16u < 0x38u && (kind - 16u) % 7u != 0u);
    const auto flag_set = [&](u32 make, u32 record_at) {
        call_address(game, make, {record_at, base});
        copy_record(game, at(0x1DCu), record_at);
        return func_08B21C64(game, at(0x1DCu));
    };
    const auto has = [&](u32 set, u32 flag) { return func_08B21410(game, set, flag) != 0u; };
    if (listed) {
        const u32 other = flag_set(0x08B20A78u, at(0x4B0u));
        for (u32 entry = 0x08CE0A34u; u16_at(game, entry) != 0xFFFFu; entry += 4u) {
            const u32 key = u16_at(game, entry);
            func_08B21758(game, flags, key, func_08B21410(game, other, u16_at(game, entry + 2u)));
        }
        if (has(other, 0x17u) && has(other, 0x18u)) func_08B21758(game, flags, 0xAu, 1u);
        if (has(other, 8u) && has(other, 0x1Au) && has(other, 0x1Bu) && has(other, 0x1Cu))
            func_08B21758(game, flags, 0xCu, 1u);
    }
    u32 level = 0u;
    if (kind - 8u < 8u) level = kind - 8u;
    else if (kind - 16u < 0x38u) level = (kind - 16u) / 7u;
    if (level != 0u) {
        const u32 other = flag_set(0x08B3A480u, at(0x5A0u));
        if (level == 1u) {
            if (has(other, 0x10u)) func_08B21758(game, flags, 6u, 1u);
            if (has(other, 0x15u)) func_08B21758(game, flags, 5u, 1u);
        }
    }
    return result;
}

} // namespace gt::game
