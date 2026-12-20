// 0x08815DBC (a0 = S, the engine-sound controller; a1 = P, the new sound parameters): brings S's state to P's.
//   * S+0x270 takes P+0xA8 (the mode): 0x0880F6B0 runs when the new mode is 1, 0x0880F7E0 when it is 2 or more;
//   * 0x08810010 is run for the three sound parameters at S+0xD0 / +0xD4 / +0xD8 with P+0x8C (the throttle);
//   * a throttle that moved (|S+0x26C - P+0x8C| > 0) re-arms the countdown S+0x278 (0 when the throttle is 0, otherwise
//     11 - (delta * P+0x90) / 10, at least 2); the three sound objects at S+0x180.. are told to restart (slots 0x1A8 and
//     0x08A0F0CC); a live mode (P+0xA8 > 0) reports through 0x08ABC4C4 with the debug names at 0x08C98778 / 0x08C98C48;
//     S+0x26C takes the throttle; while the countdown runs it only counts down;
//   * the step counter S+0x274 follows trunc(P+0xB0 * 10): up by 0x0880DC94(S, i) for every new step, down by
//     0x0880DBCC(S, i % 10) while the target is below 10;
//   * the three voice records S+0x6C / +0x68 / +0x64 and the two layers 0x08812198(S, S+0x60 / S+0x5C ...) follow the flags
//     P+0x94, P+0x9C, P+0x108 and P+0x110, with a dictionary lookup (S+0x88, 0x08A7BFD0) of the name at 0x08C98878 when
//     P+0x108 is set; S+0x0C / S+0x0D keep P+0x110 / P+0x108 as bytes.
// A guest `jal` is made through call_keep (the callees read their arguments from the registers set here only).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08815DBC {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

constexpr u32 kEnterMode1 = 0x0880F6B0u;
constexpr u32 kEnterModeHigh = 0x0880F7E0u;
constexpr u32 kApplyParameter = 0x08810010u;
constexpr u32 kTraceParameter = 0x08ABC4C4u;
constexpr u32 kStepUp = 0x0880DC94u;
constexpr u32 kStepDown = 0x0880DBCCu;
constexpr u32 kSetVoice = 0x08810FACu;
constexpr u32 kSetLayer = 0x08812198u;
constexpr u32 kSetLevel = 0x088103DCu;
constexpr u32 kRestartSound = 0x08A0F0CCu;
constexpr u32 kStringFromName = 0x08A69B3Cu;
constexpr u32 kStringDestroy = 0x08A69D68u;
constexpr u32 kNilRef = 0x08969160u;
constexpr u32 kLookup = 0x08A7BFD0u;
constexpr u32 kRefRelease = 0x08A5B9ECu;
constexpr u32 kLookupName = 0x08C98878u;
constexpr u32 kNameThrottleZero = 0x08C98778u;
constexpr u32 kNameThrottleSet = 0x08C98C48u;

// Allegrex `trunc.w.s`: NaN and values at or above 2^31 give 0x7FFFFFFF, at or below -2^31 give 0x80000000.
s32 trunc_w_s(float value) {
    if (!(value == value) || value >= 2147483648.0f) return 0x7FFFFFFF;
    if (value <= -2147483648.0f) return static_cast<s32>(0x80000000u);
    return static_cast<s32>(value);
}

u32 call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
              std::initializer_list<float> floats = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

void func_08815DBC(Runtime &rt, AllegrexContext &ctx) {
    const u32 s = ctx.gpr[4];
    const u32 p = ctx.gpr[5];
    GuestFrame frame(ctx, 0x30u);

    // The mode.
    s32 mode = static_cast<s32>(word(rt, p + 0xA8u));
    if (static_cast<s32>(word(rt, s + 0x270u)) != mode) {
        if (mode == 1) {
            call_keep(rt, ctx, kEnterMode1, {s, p});
            mode = static_cast<s32>(word(rt, p + 0xA8u));
            if (static_cast<s32>(word(rt, s + 0x270u)) != mode && mode >= 2) {
                call_keep(rt, ctx, kEnterModeHigh, {s, p});
                mode = static_cast<s32>(word(rt, p + 0xA8u));
            }
        } else if (mode >= 2) {
            call_keep(rt, ctx, kEnterModeHigh, {s, p});
            mode = static_cast<s32>(word(rt, p + 0xA8u));
        }
    }
    put(rt, s + 0x270u, static_cast<u32>(mode));

    // The throttle.
    for (u32 offset = 0xD0u; offset <= 0xD8u; offset += 4u) call_keep(rt, ctx, kApplyParameter, {s, word(rt, s + offset), word(rt, p + 0x8Cu)});
    const s32 throttle = static_cast<s32>(word(rt, p + 0x8Cu));
    const s32 difference = static_cast<s32>(word(rt, s + 0x26Cu) - static_cast<u32>(throttle));
    const s32 moved = difference > static_cast<s32>(0u - static_cast<u32>(difference)) ? difference : static_cast<s32>(0u - static_cast<u32>(difference));
    if (moved > 0 && throttle == 0) put(rt, s + 0x278u, 0u);
    const s32 countdown = static_cast<s32>(word(rt, s + 0x278u));
    if (countdown > 0) {
        put(rt, s + 0x278u, static_cast<u32>(countdown - 1));
    } else if (moved > 0) {
        const s32 product = static_cast<s32>(static_cast<u32>(moved) * word(rt, p + 0x90u));
        const s32 steps = trunc_w_s(static_cast<float>(product) / 10.0f);
        const s32 rearmed = 0xB - steps;
        put(rt, s + 0x278u, static_cast<u32>(rearmed));
        if (rearmed < 2) put(rt, s + 0x278u, 2u);
        for (u32 index = 0u; index < 3u; ++index) {
            u32 sound = word(rt, s + 0x180u + 4u * index);
            const u32 table = word(rt, sound);
            ctx.gpr[3] = table;
            ctx.gpr[2] = word(rt, table + 0x1A8u);
            call_keep(rt, ctx, word(rt, table + 0x1A8u), {sound, 1u});
            call_keep(rt, ctx, kRestartSound, {word(rt, s + 0x180u + 4u * index)});
        }
        put(rt, s + 0x26Cu, word(rt, p + 0x8Cu));
        if (static_cast<s32>(word(rt, p + 0xA8u)) > 0) {
            const u32 name = word(rt, p + 0x8Cu) == 0u ? kNameThrottleZero : kNameThrottleSet;
            call_keep(rt, ctx, kTraceParameter, {name, 0x7FFFFFFFu}, {0.0f, 1.0f, std::bit_cast<float>(word(rt, s + 0x2D4u))});
        }
    }

    // The step counter.
    const s32 target = trunc_w_s(std::bit_cast<float>(word(rt, p + 0xB0u)) * 10.0f);
    const s32 current = static_cast<s32>(word(rt, s + 0x274u));
    if (target > current) {
        if (target <= 0) {
            put(rt, s + 0x274u, static_cast<u32>(target));
        } else {
            for (s32 index = 0; index != target; ++index) call_keep(rt, ctx, kStepUp, {s, static_cast<u32>(index)});
            put(rt, s + 0x274u, static_cast<u32>(target));
        }
    } else if (target < current && target < 10) {
        s32 index = 9;
        do {
            call_keep(rt, ctx, kStepDown, {s, static_cast<u32>(index % 10)});
            --index;
        } while (index >= target);
        put(rt, s + 0x274u, static_cast<u32>(target));
    }

    // The voices and layers.
    const s32 flag_a = static_cast<s32>(word(rt, p + 0x94u));
    const s32 flag_b = static_cast<s32>(word(rt, p + 0x9Cu));
    const bool clipped = flag_a > 0 && !(flag_a < flag_b);
    const s32 mode_flag = static_cast<std::int8_t>(rt.memory().load8(p + 0x108u));
    const u32 level = word(rt, p + 0x110u);
    const u32 layer_b = word(rt, s + 0x23Cu);
    if (mode_flag != 0 && static_cast<s32>(level) <= 0) {
        call_keep(rt, ctx, kSetLayer, {s, word(rt, s + 0x60u), 0xFFFFFFFFu, layer_b});
    } else if (clipped) {
        call_keep(rt, ctx, kSetLayer, {s, word(rt, s + 0x60u), static_cast<u32>(flag_a), word(rt, s + 0x23Cu) + 0x60u});
    } else {
        call_keep(rt, ctx, kSetLayer, {s, word(rt, s + 0x60u), static_cast<u32>(flag_a), word(rt, s + 0x23Cu)});
    }
    const u32 second = word(rt, p + 0x9Cu);
    if (static_cast<s32>(second) > 0) {
        call_keep(rt, ctx, kSetLayer, {s, word(rt, s + 0x5Cu), second, word(rt, s + 0x23Cu) + 0x60u});
    } else {
        call_keep(rt, ctx, kSetLayer, {s, word(rt, s + 0x5Cu), second, word(rt, s + 0x23Cu)});
    }

    const u32 flag_byte = rt.memory().load8(p + 0x108u);
    if (mode_flag != 0) {
        const s32 stored_level = static_cast<std::int8_t>(rt.memory().load8(s + 0x0Cu));
        const s32 stored_flag = static_cast<std::int8_t>(rt.memory().load8(s + 0x0Du));
        const s32 new_level = static_cast<s32>(word(rt, p + 0x110u));
        if (stored_level == new_level && stored_flag == mode_flag) {
            rt.memory().store8(s + 0x0Du, static_cast<std::uint8_t>(flag_byte));
            ctx.gpr[2] = static_cast<u32>(mode_flag);
            return;
        }
        call_keep(rt, ctx, kSetLevel, {s, word(rt, s + 0x8Cu), static_cast<u32>(new_level), 0u, 1u});
        const u32 previous = word(rt, s + 0x2A0u);
        put(rt, s + 0x2A4u, previous);
        call_keep(rt, ctx, kSetVoice, {s, word(rt, s + 0x6Cu), previous, word(rt, p + 0x9Cu), word(rt, p + 0x110u), 2u});
        const u32 older = word(rt, s + 0x29Cu);
        put(rt, s + 0x2A0u, older);
        call_keep(rt, ctx, kSetVoice, {s, word(rt, s + 0x68u), older, word(rt, p + 0x9Cu), word(rt, p + 0x110u), 1u});
        const u32 newest = word(rt, p + 0x98u);
        put(rt, s + 0x29Cu, newest);
        call_keep(rt, ctx, kSetVoice, {s, word(rt, s + 0x64u), newest, word(rt, p + 0x9Cu), word(rt, p + 0x110u), 0u});
        const u32 dictionary = word(rt, s + 0x88u);
        put(rt, s + 0x20u, word(rt, s + 0x20u) + word(rt, p + 0x98u));
        const u32 name_ref = frame.at(0u);
        const u32 result_ref = frame.at(4u);
        call_keep(rt, ctx, kStringFromName, {name_ref, kLookupName});
        call_keep(rt, ctx, kNilRef, {result_ref});
        call_keep(rt, ctx, kLookup, {dictionary, result_ref, name_ref});
        u32 found = word(rt, result_ref);
        call_keep(rt, ctx, kRefRelease, {result_ref});
        call_keep(rt, ctx, kStringDestroy, {name_ref});
        if (found != 0u) {
            if (static_cast<s32>(word(rt, p + 0x110u)) > 0)
                call_keep(rt, ctx, kSetLayer, {s, found, word(rt, s + 0x20u), word(rt, s + 0x23Cu)});
            else
                call_keep(rt, ctx, kSetLayer, {s, found, 0xFFFFFFFFu, word(rt, s + 0x23Cu)});
        }
    } else {
        call_keep(rt, ctx, kSetLevel, {s, word(rt, s + 0x90u), word(rt, p + 0xA4u), word(rt, p + 0xA0u), 0u});
        const s32 stored_level = static_cast<std::int8_t>(rt.memory().load8(s + 0x0Cu));
        const s32 new_level = static_cast<s32>(word(rt, p + 0x110u));
        if (stored_level == new_level) {
            const s32 stored_flag = static_cast<std::int8_t>(rt.memory().load8(s + 0x0Du));
            if (stored_flag == static_cast<std::int8_t>(flag_byte)) {
                rt.memory().store8(s + 0x0Du, static_cast<std::uint8_t>(flag_byte));
                ctx.gpr[2] = static_cast<u32>(static_cast<std::int8_t>(flag_byte));
                return;
            }
        }
        call_keep(rt, ctx, kSetVoice, {s, word(rt, s + 0x6Cu), 0u, 0u, 0u, 2u});
        call_keep(rt, ctx, kSetVoice, {s, word(rt, s + 0x68u), 0u, 0u, 0u, 1u});
        call_keep(rt, ctx, kSetVoice, {s, word(rt, s + 0x64u), 0u, 0u, 0u, 0u});
    }
    ctx.gpr[2] = word(rt, p + 0x110u);
    rt.memory().store8(s + 0x0Cu, static_cast<std::uint8_t>(word(rt, p + 0x110u)));
    rt.memory().store8(s + 0x0Du, static_cast<std::uint8_t>(rt.memory().load8(p + 0x108u)));
}

} // namespace
} // namespace big_08815DBC
} // namespace gt::game

GT_DECOMP(0x08815DBCu, gt::game::big_08815DBC::func_08815DBC, gt::ReturnKind::Word);
