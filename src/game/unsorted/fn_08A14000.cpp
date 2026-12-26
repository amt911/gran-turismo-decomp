// Functions from 08A14000 on, in address order.
#include "gt/functions/0896.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A2.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"

#include <bit>
#include <cmath>

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08A141ACu, func_08A141AC, Word, (Game &game)) {
    return word(game, 0x08CF6230u);
}

GT_FUNCTION(0x08A141B8u, func_08A141B8, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    answer = func_08A9212C(game); result = answer;
    put(game, 0x08CF6230u, answer);
    return result;
}

GT_FUNCTION(0x08A141DCu, func_08A141DC, Word, (Game &game)) {
    put(game, 0x08CF6230u, 0u);
    return ((0x08CF6230u + 0x8000u) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A141E8u, func_08A141E8, Word, (Game &game)) {
    return func_08A141AC(game);
}

// Stops the member at +0xAC around releasing the attached resource.
GT_FUNCTION(0x08A141F0u, func_08A141F0, Void, (Game &game, u32 self)) {
    const u32 lock = self + 0xACu;
    {
        Frame frame(game, 0x10u);
        func_08B34888(game, lock);
        if (word(game, self + 0x108u) != 0u) {
            const u32 resource = func_08A1AA6C(game, self + 0x18u);
            if (resource != 0u) func_0897BB68(game, resource);
        }
    }
    func_08B34B24(game, lock);
}

GT_FUNCTION(0x08A1424Cu, MMenuGameObjectManager_sync, Void, (Game &)) {
}

GT_FUNCTION(0x08A14254u, MMenuGameObjectManager_syncRealized, Void, (Game &)) {
}

GT_FUNCTION(0x08A1425Cu, func_08A1425C, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return func_08A92114(game, 0x08CF621Cu, 0x08CA99F0u, 0x1B0u, 0x08A141B8u, 0x08A14B08u, 0x08A141DCu);
    }
    return 0xFFFFu;
}

// 0x08A142C8 (a0 = object, a1 = a string cell): lock 0x08B34888(object + 0xAC); the word at +0x108 is compared and
// set to 1 with an ll/sc pair, and a non-zero word yields the lock back through 0x08B34B2C first. 0x08B7C830
// copies 0x1F bytes of the cell (the word at +(a1)) into +0x18D, 0x08B34B24 unlocks, 0x08B28C74 runs on +0xD8, and the
// work continues in the tail call 0x08B28C44(object + 0xAC).
GT_FUNCTION(0x08A142C8u, func_08A142C8, Void, (Game &game, u32 self, u32 cell)) {
    {
        Frame frame(game, 0x20u);
        const u32 lock = self + 0xACu;
        const u32 counter = self + 0x108u;
        func_08B34888(game, lock);
        // The original's ll/sc compare-and-set of the word at +0x108 to 1: a non-zero word yields the lock back
        // (0x08B34B2C) once and re-reads it, then the store-conditional runs while the word still matches. One guest
        // thread runs, so the round succeeds at once and a zero word is set without the yield.
        u32 expected = word(game, counter);
        for (;;) {
            if (expected != 0u) {
                func_08B34B2C(game, lock);
                expected = word(game, counter);
            }
            const u32 observed = word(game, counter);  // ll
            if (observed == expected) break;         // sc succeeds
            expected = observed;
        }
        put(game, counter, 1u);
        func_08B7C830(game, self + 0x18Du, word(game, cell), 0x1Fu);
        func_08B34B24(game, lock);
        func_08B28C74(game, self + 0xD8u);
    }
    func_08B28C44(game, self + 0xACu);
}

GT_FUNCTION(0x08A143F8u, func_08A143F8, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A2A218(game, a0, a1);
}

GT_FUNCTION(0x08A14400u, func_08A14400, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A2A218(game, a0, a1);
}

GT_FUNCTION(0x08A14408u, func_08A14408, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A2A228(game, a0, a1);
}

GT_FUNCTION(0x08A14410u, func_08A14410, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A2A228(game, a0, a1);
}

// 0x08A14418 (a0 = object): marks +0x10C, initialises the block at +0xD8 (0x08B28C74) with +0x108 cleared, feeds
// +0x104 to 0x08B2E224 / 0x08B2E28C, gets a temporary at sp from 0x089C9C34 and its +0x1B4 through 0x089C4FD4,
// sets 0x08B1C47C up (no arguments), runs 0x08A1AA24 / 0x08AC0090 / 0x08AC00D8 on +0x18, the temporary object's
// virtual +0x128, 0x089C5E4C on it again and releases the temporary. v0 = the release.
GT_FUNCTION(0x08A14418u, func_08A14418, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    put8(game, self + 0x10Cu, 1u);
    put(game, self + 0x108u, 0u);
    func_08B28C74(game, self + 0xD8u);
    func_08B2E224(game, word(game, self + 0x104u));
    func_08B2E28C(game, word(game, self + 0x104u));
    func_089C9C34(game, frame.at(0u));
    const u32 first = word(game, frame.at(0u));
    if (first == 0u) gt_core_null_object_check(game);
    const u32 manager = func_089C4FD4(game, first);
    put8(game, manager + 0x1B4u, 1u);
    func_08B1C47C(game);
    func_08A1AA24(game, self + 0x18u, 0u);
    func_08AC0090(game, self + 0x18u);
    func_08AC00D8(game, self + 0x18u);
    call_pointer(game, word(game, word(game, manager) + 0x128u), {manager});
    const u32 second = word(game, frame.at(0u));
    if (second == 0u) gt_core_null_object_check(game);
    func_089C5E4C(game, second);
    gt_core_holder_destroy(game, frame.at(0u));
}

GT_FUNCTION(0x08A14564u, func_08A14564, Word, (Game &game, u32 out, u32 source)) {
    const u32 object = word(game, source);
    if (object == 0u) {
        gt_core_holder_reset(game, out, 0u);
        return 1u;
    }
    const u32 type = func_08A141E8(game);
    if (gt_game_isInstanceOf(game, object, type) != 0u) {
        gt_core_holder_reset(game, out, word(game, source));
        return 1u;
    }
    Frame frame(game, 0x30u);
    const u32 made = frame.at(0u);
    func_08A76AA0(game, made);
    u32 holds = 0u;
    const u32 value = word(game, made);
    if (value != 0u) {
        gt_core_holder_reset(game, out, value);
        holds = 1u;
    }
    gt_core_holder_destroy(game, made);
    return holds;
}

GT_FUNCTION(0x08A14610u, func_08A14610, Void, (Game &game, u32 out, u32 source)) {
    func_08A2A218(game, out, 0x08CF6ED8u);  // a holder that holds nothing
    func_08A14564(game, out, source);
}

// --- 0x08A146EC: MMenuGameObjectManager::finalize (adhoc native, registrar 0x383108) ---
GT_FUNCTION(0x08A146ECu, MMenuGameObjectManager_finalize, Word, (Game &game, u32, u32 a1)) {
    Frame frame(game, 0x20u);
    {
                                    const u32 holder = frame.at(0u);
                                    func_08A14610(game, holder, a1);
                                    const u32 object = word(game, holder);
                                    if (object == 0u) gt_core_null_object_check(game);
                                    func_08A14418(game, object + 0u);
                                    return gt_core_holder_destroy(game, holder);
                                }
}

GT_FUNCTION(0x08A14738u, func_08A14738, Word, (Game &game, u32 self, u32 argument_value)) {
    {
        Frame frame(game, 0x10u);
        func_08A2A218(game, self, 0x08CF6ED8u);
    }
    return func_08A14564(game, self, argument_value);
}

GT_FUNCTION(0x08A14940u, func_08A14940, Word, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 made = frame.at(0u);
    func_08A14778(game, made);
    if (out != made) gt_core_holder_reset(game, out, word(game, made));
    return gt_core_holder_destroy(game, made);
}

// Task loop: while a request is pending, formats its name, opens it through the factory object and lets the
// object register and run the result; loops until the done flag at +0x10C is set.
GT_FUNCTION(0x08A14B14u, func_08A14B14, Word, (Game &game, u32 self)) {
    Frame frame(game, 0xD0u);
    func_089C9C34(game, frame.at(0xCu));
    u32 context = word(game, frame.at(0xCu));
    if (context == 0u) gt_core_null_object_check(game);
    const u32 factory = func_089C4FD4(game, context);
    put8(game, self + 0x10Cu, 0u);
    do {
        func_08B28C44(game, self + 0xD8u);
        if (word(game, self + 0x108u) != 0u) {
            call_address(game, word(game, word(game, factory) + 0x12Cu), {factory});
            func_089B4108(game, frame.at(0x10u));
            gt_libc_snprintf(game, frame.at(0x14u), 0x80u, 0x08CA9B18u, self + 0x10Du, self + 0x18Du, self + 0x18Du);
            context = word(game, frame.at(0xCu));
            if (context == 0u) gt_core_null_object_check(game);
            func_08B85EB8(game, frame.at(0x8u), frame.at(0x14u), frame.at(0x1u));
            const u32 opened = func_089C9F24(game, context, frame.at(0x10u), frame.at(0x8u), 1u);
            const u32 text = word(game, frame.at(0x8u));
            if (text - 0xCu != 0x08D74FD0u) {
                const u32 left = func_08B60804(game, text - 4u, 0xFFFFFFFFu);
                if (static_cast<s32>(left) <= 0) func_08B8542C(game, text - 0xCu);
            }
            if (opened != 0u) {
                u32 object = word(game, frame.at(0x10u));
                if (object == 0u) gt_core_null_object_check(game);
                call_pointer(game, word(game, word(game, object) + 0x158u), {object, factory});
                func_0897BC08(game, factory);
                object = word(game, frame.at(0x10u));
                if (object == 0u) gt_core_null_object_check(game);
                call_pointer(game, word(game, word(game, object) + 0x15Cu), {object, factory});
                context = word(game, frame.at(0xCu));
                if (context == 0u) gt_core_null_object_check(game);
                func_089C5A28(game, context, frame.at(0x10u), 1u);
                func_089B395C(game, frame.at(0x4u), 0x08CF6ED8u);
                gt_core_holder_reset(game, frame.at(0x10u), word(game, frame.at(0x4u)));
                gt_core_holder_destroy(game, frame.at(0x4u));
            }
            call_pointer(game, word(game, word(game, factory) + 0x130u), {factory});
            gt_core_holder_destroy(game, frame.at(0x10u));
        }
        func_08B34888(game, self + 0xACu);
        put(game, self + 0x108u, 0u);
        func_08B34CA0(game, self + 0xACu);
        func_08B34B24(game, self + 0xACu);
    } while (u8_at(game, self + 0x10Cu) == 0u);
    return gt_core_holder_destroy(game, frame.at(0xCu));
}

// --- 0x08A14FF0: MMenuGameObjectManager::initialize (adhoc native, registrar 0x383108) ---
GT_FUNCTION(0x08A14FF0u, MMenuGameObjectManager_initialize, Word, (Game &game, u32, u32 a1)) {
    Frame frame(game, 0x20u);
    {
                                    const u32 holder = frame.at(0u);
                                    func_08A14610(game, holder, a1);
                                    const u32 object = word(game, holder);
                                    if (object == 0u) gt_core_null_object_check(game);
                                    func_08A14D94(game, object + 0u);
                                    return gt_core_holder_destroy(game, holder);
                                }
}

// 0x08A1511C
GT_FUNCTION(0x08A1511Cu, MMenuGameObjectManager_start, Void, (Game &game, u32, u32 a1, u32 count, u32 source_pointer)) {
    Frame frame(game, 0x30u);
    const u32 holder = frame.at(0x8u);
    const u32 element = frame.at(0x4u);
    if (static_cast<s32>(count) > 0) {
        func_08A14610(game, holder, a1);
        const u32 owner = word(game, holder);
        if (owner == 0u) gt_core_null_object_check(game);
        const u32 source = word(game, source_pointer);
        if (source == 0u) gt_core_null_object_check(game);
        call_pointer(game, word(game, word(game, source) + 0xCu), {element, source});
        func_08A142C8(game, owner, element);
        const u32 text = word(game, element);
        const u32 header = text - 0xCu;
        if (header != 0x08D74FD0u && static_cast<s32>(func_08B60804(game, text - 4u, 0xFFFFFFFFu)) <= 0)
            func_08B8542C(game, header);
        gt_core_holder_destroy(game, holder);
    }
}

GT_FUNCTION(0x08A155A4u, func_08A155A4, Void, (Game &game, u32 a0)) {
    u32 answer = 0u;
    const u32 next_a0 = a0 + (0x3Cu);
    answer = word(game, next_a0 + 4u) - 0x10u;
    put(game, next_a0 + 4u, answer);
}

// func_08A16654 with other constants:
GT_FUNCTION(0x08A165A0u, func_08A165A0, Void, (Game &game, u32 self, u32 a1, float f0, float f1)) {
    put(game, self + 4u, std::bit_cast<u32>(f0));
    put(game, self + 8u, std::bit_cast<u32>(f1));
    put(game, self + 0u, a1);
    put8(game, self + 17u, 1u);
    put(game, self + 12u, 0u);
    put8(game, self + 16u, 0u);
    for (const u32 at : {20u, 32u, 24u, 28u, 48u, 40u, 44u, 36u, 52u, 56u, 68u, 64u}) put(game, self + at, 0u);
    const float x = float_at(game, self + 4u), y = float_at(game, self + 8u);
    put(game, self + 60u, 0u);
    const float length = std::sqrt(hot::psp_mul(x, x) + hot::psp_mul(y, y));
    put(game, self + 72u, 0u);
    if (0.0f < length) {
        put(game, self + 8u, std::bit_cast<u32>(y / length));
        put(game, self + 4u, std::bit_cast<u32>(x / length));
    } else {
        put(game, self + 8u, 0u);
        put(game, self + 4u, std::bit_cast<u32>(1.0f));
    }
}

// func_08A16654(this, owner, x, y): a layout cursor — owner, the direction (x, y) normalised ((0, 1) when
// zero), the rest cleared, +0x11 = 1.
GT_FUNCTION(0x08A16654u, func_08A16654, Void, (Game &game, u32 self, u32 a1, float f0, float f1)) {
    put(game, self + 4u, std::bit_cast<u32>(f0));
    put(game, self + 8u, std::bit_cast<u32>(f1));
    put(game, self + 0u, a1);
    put8(game, self + 17u, 1u);
    put(game, self + 12u, 0u);
    put8(game, self + 16u, 0u);
    for (const u32 at : {20u, 32u, 24u, 28u, 48u, 40u, 44u, 36u, 52u, 56u, 68u, 64u}) put(game, self + at, 0u);
    const float x = float_at(game, self + 4u), y = float_at(game, self + 8u);
    put(game, self + 60u, 0u);
    const float length = std::sqrt(hot::psp_mul(x, x) + hot::psp_mul(y, y));
    put(game, self + 72u, 0u);
    if (0.0f < length) {
        put(game, self + 8u, std::bit_cast<u32>(y / length));
        put(game, self + 4u, std::bit_cast<u32>(x / length));
    } else {
        put(game, self + 8u, 0u);
        put(game, self + 4u, std::bit_cast<u32>(1.0f));
    }
}

GT_FUNCTION(0x08A16CF0u, func_08A16CF0, Void, (Game &game, u32 a0)) {
    put(game, a0 + 4u, 0u);
    put(game, a0 + 0u, 0u);
}

GT_FUNCTION(0x08A16CFCu, func_08A16CFC, Void, (Game &game, u32 a0)) {
    put(game, a0 + 0x4u, 0u);
    put(game, a0, 0u);
}

// func_08A16D08(float extent[2], x): extent grows to cover x's far corner (its position func_0896B7AC plus
// the size and margins func_08966B20 gives).
GT_FUNCTION(0x08A16D08u, func_08A16D08, Void, (Game &game, u32 extent, u32 x)) {
    Frame frame(game, 0x30u);
    (void)func_0896B7AC(game, x, frame.at(0u), frame.at(4u));
    (void)func_08966B20(game, x, frame.at(8u), frame.at(12u), frame.at(16u), frame.at(20u));
    const auto across = static_cast<s32>(word(game, frame.at(8u)) + word(game, frame.at(12u)));
    const auto down = static_cast<s32>(word(game, frame.at(16u)) + word(game, frame.at(20u)));
    const float right = static_cast<float>(across) + float_at(game, frame.at(0u));
    const float bottom = static_cast<float>(down) + float_at(game, frame.at(4u));
    put(game, frame.at(0u), std::bit_cast<u32>(right));
    put(game, frame.at(4u), std::bit_cast<u32>(bottom));
    if (float_at(game, extent) < right) put(game, extent, std::bit_cast<u32>(right));
    if (float_at(game, extent + 0x4u) < bottom) put(game, extent + 0x4u, std::bit_cast<u32>(bottom));
}

// func_08A16DC0(float size[2], x): a positive size grows by x's margins (func_08A0D048: left + right, top +
// bottom), floored at 0.
GT_FUNCTION(0x08A16DC0u, func_08A16DC0, Void, (Game &game, u32 size, u32 x)) {
    if (!(0.0f < float_at(game, size)) && !(0.0f < float_at(game, size + 0x4u))) return;
    Frame frame(game, 0x30u);
    (void)func_08A0D048(game, x, frame.at(0u), frame.at(4u), frame.at(8u), frame.at(12u));
    const auto across = static_cast<s32>(word(game, frame.at(0u)) + word(game, frame.at(4u)));
    const auto down = static_cast<s32>(word(game, frame.at(8u)) + word(game, frame.at(12u)));
    const float width = float_at(game, size) + static_cast<float>(across);
    const float height = float_at(game, size + 0x4u) + static_cast<float>(down);
    put(game, size, std::bit_cast<u32>(width));
    put(game, size + 0x4u, std::bit_cast<u32>(height));
    if (width < 0.0f) put(game, size, 0u);
    if (height < 0.0f) put(game, size + 0x4u, 0u);
}

GT_FUNCTION(0x08A16E88u, func_08A16E88, Void, (Game &game, u32, u32 a1, float f0, float f1)) {
    func_08966CF0(game, a1, f0, f1);
}

// func_08865F30 with other constants:
GT_FUNCTION(0x08A16E90u, func_08A16E90, Void, (Game &game, u32 a0)) {
    put(game, a0 + 12u, 0u);
    put(game, a0 + 0x0u, 0u);
    put(game, a0 + 4u, 0u);
    put(game, a0 + 0x8u, 0u);
}

// func_08A16EA4 / func_08A16CFC(this): clear four / two words.
GT_FUNCTION(0x08A16EA4u, func_08A16EA4, Void, (Game &game, u32 a0)) {
    for (const u32 offset : {0xCu, 0x0u, 0x4u, 0x8u}) put(game, a0 + offset, 0u);
}

// func_08A17104(self, obj): lays out a rectangle. Six callees fill the frame: func_0896A35C(obj, sp + 4, sp + 8, 0, 0) and func_0896B7AC(obj, sp + 0xC, sp + 0x10) the float pairs {sp[4], sp[8]} and {sp[0xC], sp[0x10]}, func_08966B20(obj, sp + 0x14, sp + 0x18, sp + 0x1C, sp + 0x20) the integers i14, i18, i1C, i20, func_08967380(obj, sp + 0x24, sp + 0x28) the floats sp[0x24] and sp[0x28],
// func_0896726C(obj, sp + 0, sp + 1) and func_089672C8(obj, sp + 2, sp + 3) the flag bytes b0..b3, and func_089670A0(obj) runs. With self floats s0..s3 = self[0], self[4], self[8], self[0xC]: ex = (s1 - s0) - ((float)i14 + sp[0xC] + (float)i18) and ey = (s3 - s2) - ((float)i1C + sp[0x10] + (float)i20) (both kept in callee-saved f20 / f21).
// The x pair: b0 and b2 give f12 = s0 + (float)i14, f14 = (s1 - s0) - (float)(i14 + i18); b0 alone gives f12 = (s0 + ex * sp[0x24]) + (float)i14, f14 = sp[0xC]; without b0 and with 0 < ex: f12 = sp[4] raised to s0 + (float)i14 or, when it was not below it, lowered to (s1 - (float)i18) - sp[0xC] when that is below it; f14 = sp[0xC]; otherwise f12 = s0 + (float)i14, f14 = sp[0xC].
// The y pair is the same with b1 / b3, s2 / s3, i1C / i20, ey, sp[0x28], sp[8] and sp[0x10] (f13 and f15). func_08A17014(self, obj) is then called with f12..f15 = x, y, w, h: the result is its v0.
// Branches the compared cases do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included): `if (b2 != 0u) {`; `if (position < floor_x) {`; `if (ceiling_x < position) position = ceiling_x;`; `if (b3 != 0u) {`; `if (position < floor_y) {`; `if (ceiling_y < position) position = ceiling_y;`
GT_FUNCTION(0x08A17104u, func_08A17104, Void, (Game &game, u32 self, u32 obj)) {
    Frame frame(game, 0x50u);
    func_0896A35C(game, obj, frame.at(4u), frame.at(8u), 0u, 0u);
    func_0896B7AC(game, obj, frame.at(0xCu), frame.at(0x10u));
    func_08966B20(game, obj, frame.at(0x14u), frame.at(0x18u), frame.at(0x1Cu), frame.at(0x20u));
    const auto integer = [&](u32 offset) { return signed_of(word(game, frame.at(offset))); };
    const auto as_float = [](s32 value) { return static_cast<float>(value); };
    const s32 i14 = integer(0x14u), i18 = integer(0x18u), i1c = integer(0x1Cu), i20 = integer(0x20u);
    const float s0 = float_at(game, self), s1 = float_at(game, self + 4u), s2 = float_at(game, self + 8u), s3 = float_at(game, self + 0xCu);
    const float ex = (s1 - s0) - ((as_float(i14) + float_at(game, frame.at(0xCu))) + as_float(i18));
    const float ey = (s3 - s2) - ((as_float(i1c) + float_at(game, frame.at(0x10u))) + as_float(i20));
    func_08967380(game, obj, frame.at(0x24u), frame.at(0x28u));
    func_0896726C(game, obj, frame.at(0u), frame.at(1u));
    func_089672C8(game, obj, frame.at(2u), frame.at(3u));
    func_089670A0(game, obj);
    const u32 b0 = u8_at(game, frame.at(0u)), b1 = u8_at(game, frame.at(1u)), b2 = u8_at(game, frame.at(2u)), b3 = u8_at(game, frame.at(3u));
    float x, y, w, h;
    // x and w (f12, f14)
    if (b0 != 0u) {
        if (b2 != 0u) {
            const float lo = float_at(game, self), hi = float_at(game, self + 4u);
            const s32 total = signed_of(word(game, frame.at(0x14u)) + word(game, frame.at(0x18u)));
            w = (hi - lo) - as_float(total);
            x = lo + as_float(integer(0x14u));
        } else {
            const float step = hot::psp_mul(ex, float_at(game, frame.at(0x24u)));
            x = (float_at(game, self) + step) + as_float(integer(0x14u));
            w = float_at(game, frame.at(0xCu));
        }
    } else if (0.0f < ex) {
        float position = float_at(game, frame.at(4u));
        const float floor_x = float_at(game, self) + as_float(integer(0x14u));
        w = float_at(game, frame.at(0xCu));
        if (position < floor_x) {
            position = floor_x;
        } else {
            const float ceiling_x = (float_at(game, self + 4u) - as_float(integer(0x18u))) - w;
            if (ceiling_x < position) position = ceiling_x;
        }
        x = position;
    } else {
        x = float_at(game, self) + as_float(integer(0x14u));
        w = float_at(game, frame.at(0xCu));
    }
    // y and h (f13, f15)
    if (b1 != 0u) {
        if (b3 != 0u) {
            const float lo = float_at(game, self + 8u), hi = float_at(game, self + 0xCu);
            const s32 total = signed_of(word(game, frame.at(0x1Cu)) + word(game, frame.at(0x20u)));
            h = (hi - lo) - as_float(total);
            y = lo + as_float(integer(0x1Cu));
        } else {
            const float step = hot::psp_mul(ey, float_at(game, frame.at(0x28u)));
            y = (float_at(game, self + 8u) + step) + as_float(integer(0x1Cu));
            h = float_at(game, frame.at(0x10u));
        }
    } else if (0.0f < ey) {
        float position = float_at(game, frame.at(8u));
        const float floor_y = float_at(game, self + 8u) + as_float(integer(0x1Cu));
        h = float_at(game, frame.at(0x10u));
        if (position < floor_y) {
            position = floor_y;
        } else {
            const float ceiling_y = (float_at(game, self + 0xCu) - as_float(integer(0x20u))) - h;
            if (ceiling_y < position) position = ceiling_y;
        }
        y = position;
    } else {
        y = float_at(game, self + 8u) + as_float(integer(0x1Cu));
        h = float_at(game, frame.at(0x10u));
    }
    func_08A17014(game, self, obj, x, y, w, h);
}

// func_08A17414(this, a, b, c, d): stores the four floats, then func_08A17104 with the same arguments.
GT_FUNCTION(0x08A17414u, func_08A17414, Void, (Game &game, u32 self, u32 a1, float f0, float f1, float f2, float f3)) {
    put(game, self + 0xCu, std::bit_cast<u32>(f3));
    put(game, self + 0x0u, std::bit_cast<u32>(f0));
    put(game, self + 0x4u, std::bit_cast<u32>(f1));
    put(game, self + 0x8u, std::bit_cast<u32>(f2));
    func_08A17104(game, self, a1);
}

GT_FUNCTION(0x08A17704u, func_08A17704, Void, (Game &game)) {
    func_08C18D28(game, 0x08CF6280u);
}

// func_08A17A0C(...): func_08A175B4(...), then func_08A17818 (tail call); func_08A1A08C(...): func_08A19F68(func_08C18ECC(...)) (tail call).
// Neither target reads a register the first call clobbers (checked on the generated code).
GT_FUNCTION(0x08A17A0Cu, func_08A17A0C, Void, (Game &game)) {
    {
        Frame frame(game, 0x10u);
        (void)func_08A175B4(game);
    }
    func_08A17818(game);
}

// func_08A17B10 with other constants:
GT_FUNCTION(0x08A17AF8u, func_08A17AF8, Void, (Game &game, u32 self, u32 a1)) {
    put(game, self, a1);
    put(game, self + 0x10u, 0u);
    put8(game, self + 0x4u, 0u);
    put(game, self + 0x8u, 0u);
    put(game, self + 0xCu, 0u);
}

// Initialisers: func_08A17B10(this, x) (x, then +0x10, the byte at +0x4, +0x8, +0xC cleared),
// func_08B1FD24(this, x) (x, +0x8, +0x4 cleared), func_08926384(this, v) (+0xC cleared, v at +0x10,
// +0x4, +0x8), func_08B24D84(this, a, n) (+0xC = a + n, +0x8 = a), func_08AD5EBC(this) (two cleared words).
GT_FUNCTION(0x08A17B10u, func_08A17B10, Void, (Game &game, u32 self, u32 a1)) {
    put(game, self, a1);
    put(game, self + 0x10u, 0u);
    put8(game, self + 0x4u, 0u);
    put(game, self + 0x8u, 0u);
    put(game, self + 0xCu, 0u);
}

GT_FUNCTION(0x08A17B28u, func_08A17B28, Void, (Game &game, u32 self, u32 value)) {
    put(game, self, value);
}

GT_FUNCTION(0x08A17B30u, func_08A17B30, Void, (Game &game, u32 self, u32 value)) {
    put(game, self, value);
}

// func_08A17BD0 with other constants:
GT_FUNCTION(0x08A17B90u, func_08A17B90, Word, (Game &game, u32 self, u32 a1)) {
    {
        Frame frame(game, 0x10u);
        (void)func_08A17B28(game, self, a1);
    }
    const u32 first = word(game, self);
    for (const u32 offset : {0x4u, 0x8u, 0xCu}) put(game, self + offset, 0u);
    put(game, first + 0x10u, 0u);
    const u32 second = word(game, self);
    put(game, second + 0xCu, 0u);
    return second;
}

// func_08A17BD0(this): func_08A17B28(this), clears +0x4..+0xC, then the words at +0x10 and +0xC of *this.
GT_FUNCTION(0x08A17BD0u, func_08A17BD0, Void, (Game &game, u32 self, u32 a1)) {
    {
        Frame frame(game, 0x10u);
        (void)func_08A17B28(game, self, a1);
    }
    const u32 first = word(game, self);
    for (const u32 offset : {0x4u, 0x8u, 0xCu}) put(game, self + offset, 0u);
    put(game, first + 0x10u, 0u);
    const u32 second = word(game, self);
    put(game, second + 0xCu, 0u);
}

GT_FUNCTION(0x08A17C80u, func_08A17C80, Void, (Game &game, u32 a0, u32 a, u32 b, u32 c)) {
    u32 answer = 0u;
    u32 kept_v1 = 0u;
    answer = word(game, a0);
    kept_v1 = word(game, answer);
    if (kept_v1 != 0u) func_08966DA4(game, a, c, b);
    else func_08966DA4(game, a, b, c);
}

GT_FUNCTION(0x08A17CACu, func_08A17CAC, Void, (Game &game, u32 a0, u32 a, u32 b, u32 c)) {
    u32 answer = 0u;
    u32 kept_v1 = 0u;
    answer = word(game, a0);
    kept_v1 = word(game, answer);
    if (kept_v1 != 0u) func_0896B7AC(game, a, c, b);
    else func_0896B7AC(game, a, b, c);
}

GT_FUNCTION(0x08A17D24u, func_08A17D24, Void, (Game &game, u32 a0, u32 a, u32 b, u32 c)) {
    u32 answer = 0u;
    u32 kept_v1 = 0u;
    answer = word(game, a0);
    kept_v1 = word(game, answer);
    if (kept_v1 != 0u) func_08967380(game, a, c, b);
    else func_08967380(game, a, b, c);
}

GT_FUNCTION(0x08A17D50u, func_08A17D50, Void, (Game &game, u32 a0, u32 a, u32 b, u32 c)) {
    u32 answer = 0u;
    u32 kept_v1 = 0u;
    answer = word(game, a0);
    kept_v1 = word(game, answer);
    if (kept_v1 != 0u) func_0896726C(game, a, c, b);
    else func_0896726C(game, a, b, c);
}

// func_08A17D7C(layout, item): the item's size (func_08A17CAC), margins (func_08A17CD8) and flags
// (func_08A17D50): the width grows the line (+0x4) and the page's widest (+0x0 +0x10), the height the
// line's tallest (+0x8); a break flag counts a page line (+0x0 +0xC); the item count +0xC grows.
GT_FUNCTION(0x08A17D7Cu, func_08A17D7C, Void, (Game &game, u32 self, u32 item)) {
    u32 answer = 0u;
    Frame frame(game, 0x30u);
    (void)func_08A17CAC(game, self, item, frame.at(4u), frame.at(8u));
    (void)func_08A17CD8(game, self, item, frame.at(12u), frame.at(16u), frame.at(20u), frame.at(24u));
    (void)func_08A17D50(game, self, item, frame.at(0u), frame.at(1u));
    const float across = static_cast<float>(static_cast<s32>(word(game, frame.at(12u)) + word(game, frame.at(16u))));
    const float down = static_cast<float>(static_cast<s32>(word(game, frame.at(20u)) + word(game, frame.at(24u))));
    float width = across + float_at(game, frame.at(4u));
    float height = down + float_at(game, frame.at(8u));
    put_float(game, frame.at(4u), width);
    put_float(game, frame.at(8u), height);
    const u32 page = word(game, self);
    if (float_at(game, page + 16u) < width) {
        put_float(game, page + 16u, width);
        height = float_at(game, frame.at(8u));
        width = float_at(game, frame.at(4u));
    }
    put_float(game, self + 4u, float_at(game, self + 4u) + width);
    if (float_at(game, self + 8u) < height) put_float(game, self + 8u, height);
    if (u8_at(game, frame.at(0u)) != 0u) put(game, page + 12u, word(game, page + 12u) + 1u);
    answer = word(game, self + 12u) + 1u;
    put(game, self + 12u, answer);
}

// 0x08A17E90 (a0 = object, a1 / a2 / a3 = arguments): with word(word(a0)) zero the arguments go on as (a1, a2, a3), else as
// (a1, a3, a2) with a3 unchanged; both paths tail-call func_089672C8 with a0 = the first argument.
GT_FUNCTION(0x08A17E90u, func_08A17E90, Void, (Game &game, u32 self, u32 second, u32 third, u32 fourth)) {
    const u32 table = word(game, self);
    const u32 flag = word(game, table);
    if (flag == 0u) {
        func_089672C8(game, second, third, fourth);
    } else {
        func_089672C8(game, second, fourth, third);
    }
}

// func_08A17F08(layout): a line with content (+0x4 or +0x8 > 0) gets the spacing — (count - 1) x the
// page's gap (+0x8), plus count x its item width (+0x10) when fixed (+0x4) — and its margins
// (func_08A17EBC).
GT_FUNCTION(0x08A17F08u, func_08A17F08, Void, (Game &game, u32 self, u32 a1)) {
    if (!(0.0f < float_at(game, self + 4u)) && !(0.0f < float_at(game, self + 8u))) return;
    const u32 page = word(game, self);
    const u32 count = word(game, self + 12u);
    const float gaps = static_cast<float>(static_cast<s32>((count - 1u) * word(game, page + 8u)));
    if (u8_at(game, page + 4u) != 0u)
        put_float(game, self + 4u, hot::psp_mul(static_cast<float>(static_cast<s32>(count)), float_at(game, page + 16u)) + gaps);
    else
        put_float(game, self + 4u, float_at(game, self + 4u) + gaps);
    Frame frame(game, 0x20u);
    (void)func_08A17EBC(game, self, a1, frame.at(0u), frame.at(4u), frame.at(8u), frame.at(12u));
    const float across = static_cast<float>(static_cast<s32>(word(game, frame.at(0u)) + word(game, frame.at(4u))));
    const float down = static_cast<float>(static_cast<s32>(word(game, frame.at(8u)) + word(game, frame.at(12u))));
    put_float(game, self + 4u, float_at(game, self + 4u) + across);
    put_float(game, self + 8u, float_at(game, self + 8u) + down);
}

} // namespace gt::game
