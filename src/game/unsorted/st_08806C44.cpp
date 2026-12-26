// Structured rewrites of functions from 08806C44 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0880.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// First-use setup of the static table 0x08CE2918 (three functions built by the guard 0x08B6441C / 0x08B64494), then for each
// non-zero entry of the table registers it on the object at *this, and finishes with 0x08809738, 0x08809730 and a tail call 0x08809980.
GT_FUNCTION(0x08809650u, func_08809650, Word, (Game &game, u32 self)) {
    const u32 guard = 0x08CE2910u;
    const u32 table = 0x08CE2918u;
    {
        Frame frame(game, 0x20u);
        const u32 flag = u8_at(game, guard);
        if (flag == 0u) {
            const u32 acquired = static_cast<u32>(func_08B6441C(game, guard));
            if (acquired != 0u) {
                put(game, table, func_0880DB48(game));
                put(game, table + 4u, func_08809AEC(game));
                put(game, table + 8u, func_0880B5CC(game));
                func_08B64494(game, guard);
            }
        }
        if (word(game, table) != 0u) {
            u32 cursor = table;
            for (;;) {
                const u32 object = word(game, self);
                if (object == 0u) gt_core_null_object_check(game);
                const u32 entry = word(game, cursor);
                func_08A7CC30(game, object, entry);
                if (word(game, cursor + 4u) == 0u) break;
                cursor += 4u;
            }
        }
        func_08809738(game);
        func_08809730(game);
    }
    return func_08809980(game);
}

// With level > 0 builds the holder 0x0880B8F8 at sp+4, checks it (0x08C9848C) and calls 0x0880C0AC on its +0xE8 member with ref,
// releases the holder and sets the flag to 1 (else 0); then 0x08A85B1C(out, flag), copies sp to out if out != sp (0x08A5BAD8) and releases sp.
GT_FUNCTION(0x0880C134u, MSceneFace_setSignalHandler, Word, (Game &game, u32 out, u32 a1, s32 level, u32 ref)) {
    Frame frame(game, 0x30u);
    u32 flag = 0u;
    if (level > 0) {
        const u32 holder = frame.at(4u);
        func_0880B8F8(game, holder, a1);
        const u32 object = word(game, holder);
        if (object == 0u) gt_core_null_object_check(game);
        func_0880C0AC(game, word(game, object + 0xE8u), ref);
        gt_core_holder_destroy(game, holder);
        flag = 1u;
    }
    adhoc_new_integer_object(game, frame.at(0u), flag);
    if (out != frame.at(0u)) gt_core_holder_reset(game, out, word(game, frame.at(0u)));
    return gt_core_holder_destroy(game, frame.at(0u));
}

// With level > 0 builds the holder 0x0880B8F8 at sp+4, calls *ref's virtual slots 0xD8 and 0xDC (0x08C98418 null check), then
// 0x0880BA98 on the holder object's +0xE8 with the slot 0xDC result, releases the holder and flags 1 (else 0); then 0x08A85B1C(out, flag),
// copies sp to out if out != sp and releases sp.
GT_FUNCTION(0x0880C1DCu, MSceneFace_setExternalEnvTextureSet, Word, (Game &game, u32 out, u32 a1, s32 level, u32 ref)) {
    Frame frame(game, 0x30u);
    u32 flag = 0u;
    if (level > 0) {
        const u32 holder = frame.at(4u);
        func_0880B8F8(game, holder, a1);
        u32 object = word(game, ref);
        if (object == 0u) gt_core_null_object_check(game);
        call_virtual(game, object, 0xD8u, {object});
        object = word(game, ref);
        if (object == 0u) gt_core_null_object_check(game);
        const u32 answer = call_virtual(game, object, 0xDCu, {object, 0u}).v0;
        const u32 target = word(game, holder);
        if (target == 0u) gt_core_null_object_check(game);
        func_0880BA98(game, word(game, target + 0xE8u), answer);
        gt_core_holder_destroy(game, holder);
        flag = 1u;
    }
    adhoc_new_integer_object(game, frame.at(0u), flag);
    if (out != frame.at(0u)) gt_core_holder_reset(game, out, word(game, frame.at(0u)));
    return gt_core_holder_destroy(game, frame.at(0u));
}

// With count > 0 builds the holder 0x0880B8F8 at sp+8, calls the virtual slot 0xC of args[0] and args[1] into the strings at sp+0xC
// and sp+0x10, calls slot 0x54 of args[2] (float result), then 0x0880BB94 on the holder object's +0xE8 with the two strings and that
// float, releases the strings and the holder and sets the flag 1 (else 0); then 0x08A85B1C(out, flag), copies sp+4 to out if out != sp+4
// and releases sp+4.
GT_FUNCTION(0x0880C9B8u, MSceneFace_setEntityRotateVelocityY, Word, (Game &game, u32 out, u32 a1, s32 count, u32 args)) {
    Frame frame(game, 0x50u);
    const u32 p0 = frame.at(0u), p1 = frame.at(1u), p4 = frame.at(4u), p8 = frame.at(8u), pC = frame.at(0xCu), p10 = frame.at(0x10u);
    const u32 empty = 0x08D74FD0u;
    u32 flag = 0u;
    if (count > 0) {
        func_0880B8F8(game, p8, a1);
        const u32 first = word(game, args);
        if (first == 0u) gt_core_null_object_check(game);
        call_virtual(game, first, 0xCu, {pC, first});
        const u32 second = word(game, args + 4u);
        if (second == 0u) gt_core_null_object_check(game);
        call_virtual(game, second, 0xCu, {p10, second});
        const u32 third = word(game, args + 8u);
        if (third == 0u) gt_core_null_object_check(game);
        const float scale = call_pointer(game, word(game, word(game, third) + 0x54u), {third}).f0;
        const u32 unit = word(game, p8);
        if (unit == 0u) gt_core_null_object_check(game);
        func_0880BB94(game, word(game, unit + 0xE8u), pC, p10, scale);
        // Release the string cells: nothing for the shared empty cell 0x08D74FD0 + 0xC.
        const u32 data_b = word(game, p10);
        const u32 header_b = data_b - 0xCu;
        if (header_b != empty && static_cast<s32>(func_08B60804(game, data_b - 4u, 0xFFFFFFFFu)) <= 0) {
            func_08B8542C(game, header_b);
        }
        const u32 data_a = word(game, pC);
        const u32 header_a = data_a - 0xCu;
        if (header_a != empty && static_cast<s32>(func_08B60804(game, data_a - 4u, 0xFFFFFFFFu)) <= 0) {
            func_08B8542C(game, header_a);
        }
        gt_core_holder_destroy(game, p8);
        flag = 1u;
    }
    adhoc_new_integer_object(game, p4, flag);
    if (out != p4) gt_core_holder_reset(game, out, word(game, p4));
    return gt_core_holder_destroy(game, p4);
}

// With count > 0 builds the holder 0x0880B8F8 at sp+8, calls the virtual slot 0xC of objects[0] and objects[1] into the strings at
// sp+0xC and sp+0x10, calls slot 0x54 of objects[2] (float result), then 0x0880BAD8 on the holder object's +0xE8 with the two
// strings and that float, releases the strings and the holder and sets the flag 1 (else 0); then 0x08A85B1C(out, flag), copies sp+4
// to out if out != sp+4 and releases sp+4.
GT_FUNCTION(0x0880CB68u, MSceneFace_setEntityRotateY, Word, (Game &game, u32 out, u32 a1, s32 count, u32 objects)) {
    Frame frame(game, 0x50u);
    const u32 p0 = frame.at(0u), p1 = frame.at(1u), p4 = frame.at(4u), p8 = frame.at(8u), pC = frame.at(0xCu), p10 = frame.at(0x10u);
    const u32 empty = 0x08D74FD0u;
    u32 flag = 0u;
    if (count > 0) {
        func_0880B8F8(game, p8, a1);
        const u32 object0 = word(game, objects);
        if (object0 == 0u) gt_core_null_object_check(game);
        call_virtual(game, object0, 0xCu, {pC, object0});
        const u32 object1 = word(game, objects + 4u);
        if (object1 == 0u) gt_core_null_object_check(game);
        call_virtual(game, object1, 0xCu, {p10, object1});
        const u32 object2 = word(game, objects + 8u);
        if (object2 == 0u) gt_core_null_object_check(game);
        const float scale = call_pointer(game, word(game, word(game, object2) + 0x54u), {object2}).f0;
        const u32 buffer_object = word(game, p8);
        if (buffer_object == 0u) gt_core_null_object_check(game);
        func_0880BAD8(game, word(game, buffer_object + 0xE8u), pC, p10, scale);
        // Release the string cells: nothing for the shared empty cell 0x08D74FD0 + 0xC.
        const u32 data_b = word(game, p10);
        const u32 header_b = data_b - 0xCu;
        if (header_b != empty && static_cast<s32>(func_08B60804(game, data_b - 4u, 0xFFFFFFFFu)) <= 0) {
            func_08B8542C(game, header_b);
        }
        const u32 data_a = word(game, pC);
        const u32 header_a = data_a - 0xCu;
        if (header_a != empty && static_cast<s32>(func_08B60804(game, data_a - 4u, 0xFFFFFFFFu)) <= 0) {
            func_08B8542C(game, header_a);
        }
        gt_core_holder_destroy(game, p8);
        flag = 1u;
    }
    adhoc_new_integer_object(game, p4, flag);
    if (out != p4) gt_core_holder_reset(game, out, word(game, p4));
    return gt_core_holder_destroy(game, p4);
}

} // namespace gt::game
