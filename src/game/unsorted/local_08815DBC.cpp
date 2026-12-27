// Functions that share the helpers of this file.
#include "gt/functions/0880.hpp"
#include "gt/functions/0881.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

namespace {

s32 trunc_w_s(float value) {
    if (!(value == value) || value >= 2147483648.0f) return 0x7FFFFFFF;
    if (value <= -2147483648.0f) return static_cast<s32>(0x80000000u);
    return static_cast<s32>(value);
}

} // namespace

GT_FUNCTION(0x08815DBCu, func_08815DBC, Void, (Game &game, u32 s, u32 p)) {
    constexpr u32 kNameThrottleZero = 0x08C98778u;
    constexpr u32 kNameThrottleSet = 0x08C98C48u;
    constexpr u32 kLookupName = 0x08C98878u;
    Frame frame(game, 0x30u);

    // The mode.
    s32 mode = static_cast<s32>(word(game, p + 0xA8u));
    if (static_cast<s32>(word(game, s + 0x270u)) != mode) {
        if (mode == 1) {
            func_0880F6B0(game, s, p);
            mode = static_cast<s32>(word(game, p + 0xA8u));
            if (static_cast<s32>(word(game, s + 0x270u)) != mode && mode >= 2) {
                func_0880F7E0(game, s, p);
                mode = static_cast<s32>(word(game, p + 0xA8u));
            }
        } else if (mode >= 2) {
            func_0880F7E0(game, s, p);
            mode = static_cast<s32>(word(game, p + 0xA8u));
        }
    }
    put(game, s + 0x270u, static_cast<u32>(mode));

    // The throttle.
    for (u32 offset = 0xD0u; offset <= 0xD8u; offset += 4u) {
        func_08810010(game, s, word(game, s + offset), word(game, p + 0x8Cu));
    }
    const s32 throttle = static_cast<s32>(word(game, p + 0x8Cu));
    const s32 difference = static_cast<s32>(word(game, s + 0x26Cu) - static_cast<u32>(throttle));
    const s32 negated = static_cast<s32>(0u - static_cast<u32>(difference));
    const s32 moved = difference > negated ? difference : negated;
    if (moved > 0 && throttle == 0) put(game, s + 0x278u, 0u);
    const s32 countdown = static_cast<s32>(word(game, s + 0x278u));
    if (countdown > 0) {
        put(game, s + 0x278u, static_cast<u32>(countdown - 1));
    } else if (moved > 0) {
        const s32 product = static_cast<s32>(static_cast<u32>(moved) * word(game, p + 0x90u));
        const s32 steps = trunc_w_s(static_cast<float>(product) / 10.0f);
        const s32 rearmed = 0xB - steps;
        put(game, s + 0x278u, static_cast<u32>(rearmed));
        if (rearmed < 2) put(game, s + 0x278u, 2u);
        for (u32 index = 0u; index < 3u; ++index) {
            const u32 sound = word(game, s + 0x180u + 4u * index);
            call_virtual(game, sound, 0x1A8u, {sound, 1u});
            func_08A0F0CC(game, word(game, s + 0x180u + 4u * index));
        }
        put(game, s + 0x26Cu, word(game, p + 0x8Cu));
        if (static_cast<s32>(word(game, p + 0xA8u)) > 0) {
            const u32 name = word(game, p + 0x8Cu) == 0u ? kNameThrottleZero : kNameThrottleSet;
            func_08ABC4C4(game, name, 0x7FFFFFFFu, 0.0f, 1.0f, std::bit_cast<float>(word(game, s + 0x2D4u)));
        }
    }

    // The step counter.
    const s32 target = trunc_w_s(std::bit_cast<float>(word(game, p + 0xB0u)) * 10.0f);
    const s32 current = static_cast<s32>(word(game, s + 0x274u));
    const s32 next = static_cast<s32>(static_cast<u32>(current) + 1u);
    if (!(target < next)) {
        if (target <= 0) {
            put(game, s + 0x274u, static_cast<u32>(target));
        } else {
            for (s32 index = 0; index != target; ++index) func_0880DC94(game, s, static_cast<u32>(index));
            put(game, s + 0x274u, static_cast<u32>(target));
        }
    } else if (target < current && target < 10) {
        s32 index = 9;
        do {
            func_0880DBCC(game, s, static_cast<u32>(index % 10));
            --index;
        } while (index >= target);
        put(game, s + 0x274u, static_cast<u32>(target));
    }

    // The voices and layers.
    const s32 flag_a = static_cast<s32>(word(game, p + 0x94u));
    const s32 flag_b = static_cast<s32>(word(game, p + 0x9Cu));
    const bool clipped = flag_a > 0 && !(flag_a < flag_b);
    const s32 mode_flag = s8_at(game, p + 0x108u);
    const u32 level = word(game, p + 0x110u);
    const u32 layer_b = word(game, s + 0x23Cu);
    if (mode_flag != 0 && static_cast<s32>(level) <= 0) {
        func_08812198(game, s, word(game, s + 0x60u), 0xFFFFFFFFu, layer_b);
    } else if (clipped) {
        func_08812198(game, s, word(game, s + 0x60u), static_cast<u32>(flag_a), word(game, s + 0x23Cu) + 0x60u);
    } else {
        func_08812198(game, s, word(game, s + 0x60u), static_cast<u32>(flag_a), word(game, s + 0x23Cu));
    }
    const u32 second = word(game, p + 0x9Cu);
    if (static_cast<s32>(second) > 0) {
        func_08812198(game, s, word(game, s + 0x5Cu), second, word(game, s + 0x23Cu) + 0x60u);
    } else {
        func_08812198(game, s, word(game, s + 0x5Cu), second, word(game, s + 0x23Cu));
    }

    const u32 flag_byte = u8_at(game, p + 0x108u);
    if (flag_byte != 0u) {
        const s32 stored_level = s8_at(game, s + 0x0Cu);
        const s32 stored_flag = s8_at(game, s + 0x0Du);
        const s32 new_level = static_cast<s32>(word(game, p + 0x110u));
        if (stored_level == new_level && stored_flag == static_cast<s8>(flag_byte)) {
            put8(game, s + 0x0Du, static_cast<u8>(flag_byte));
            return;
        }
        func_088103DC(game, s, word(game, s + 0x8Cu), static_cast<u32>(new_level), 0u, 1u);
        const u32 previous = word(game, s + 0x2A0u);
        put(game, s + 0x2A4u, previous);
        func_08810FAC(game, s, word(game, s + 0x6Cu), previous, word(game, p + 0x9Cu), word(game, p + 0x110u), 2u);
        const u32 older = word(game, s + 0x29Cu);
        put(game, s + 0x2A0u, older);
        func_08810FAC(game, s, word(game, s + 0x68u), older, word(game, p + 0x9Cu), word(game, p + 0x110u), 1u);
        const u32 newest = word(game, p + 0x98u);
        put(game, s + 0x29Cu, newest);
        func_08810FAC(game, s, word(game, s + 0x64u), newest, word(game, p + 0x9Cu), word(game, p + 0x110u), 0u);
        const u32 dictionary = word(game, s + 0x88u);
        put(game, s + 0x20u, word(game, s + 0x20u) + word(game, p + 0x98u));
        const u32 name_ref = frame.at(0u);
        const u32 result_ref = frame.at(4u);
        func_08A69B3C(game, name_ref, kLookupName);
        func_08969160(game, result_ref);
        func_08A7BFD0(game, dictionary, result_ref, name_ref);
        u32 found = word(game, result_ref);
        gt_core_holder_destroy(game, result_ref);
        func_08A69D68(game, name_ref);
        if (found != 0u) {
            if (static_cast<s32>(word(game, p + 0x110u)) > 0)
                func_08812198(game, s, found, word(game, s + 0x20u), word(game, s + 0x23Cu));
            else
                func_08812198(game, s, found, 0xFFFFFFFFu, word(game, s + 0x23Cu));
        }
    } else {
        func_088103DC(game, s, word(game, s + 0x90u), word(game, p + 0xA4u), word(game, p + 0xA0u), 0u);
        const s32 stored_level = s8_at(game, s + 0x0Cu);
        const s32 new_level = static_cast<s32>(word(game, p + 0x110u));
        if (stored_level == new_level) {
            const u32 current_flag = u8_at(game, p + 0x108u);
            const s32 stored_flag = s8_at(game, s + 0x0Du);
            if (stored_flag == static_cast<s8>(current_flag)) {
                put8(game, s + 0x0Du, static_cast<u8>(current_flag));
                return;
            }
        }
        func_08810FAC(game, s, word(game, s + 0x6Cu), 0u, 0u, 0u, 2u);
        func_08810FAC(game, s, word(game, s + 0x68u), 0u, 0u, 0u, 1u);
        func_08810FAC(game, s, word(game, s + 0x64u), 0u, 0u, 0u, 0u);
    }
    put8(game, s + 0x0Cu, static_cast<u8>(word(game, p + 0x110u)));
    put8(game, s + 0x0Du, static_cast<u8>(u8_at(game, p + 0x108u)));
}

} // namespace gt::game
