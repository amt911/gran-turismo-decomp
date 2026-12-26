// Structured rewrites of functions from 08A4AE9C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08A4.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A4AE9C {

using namespace gt::game::structured;

namespace {

// Four byte channels packed into one colour word, the first in the low byte (a1, a2, a3, t0).
static u32 packed_colour_587(const AllegrexContext &ctx) {
    return (argument(ctx, 1) & 0xFFu) | ((argument(ctx, 2) & 0xFFu) << 8) | ((argument(ctx, 3) & 0xFFu) << 16) | (argument(ctx, 4) << 24);
}

// The object a smart pointer holds; the empty release-build check runs when it is null.
static u32 checked_object_587(Runtime &rt, AllegrexContext &ctx, u32 holder) {
    const u32 object = word(rt, holder);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CAED38u});
    return object;
}

} // namespace

// Stores the four channels (a1, a2, a3, t0) as the colour word at +0x44 of a0.
void func_08A4CE88(Runtime &rt, AllegrexContext &ctx) {
    put(rt, argument(ctx, 0) + 0x44u, packed_colour_587(ctx));
}

// Stores the four channels (a1, a2, a3, t0) as the colour word at +0x3C of a0.
void func_08A4D6C8(Runtime &rt, AllegrexContext &ctx) {
    put(rt, argument(ctx, 0) + 0x3Cu, packed_colour_587(ctx));
}

// Stores the four channels (a1, a2, a3, t0) as the colour word at +0x40 of a0.
void func_08A4D6F4(Runtime &rt, AllegrexContext &ctx) {
    put(rt, argument(ctx, 0) + 0x40u, packed_colour_587(ctx));
}

} // namespace st_08A4AE9C
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08A4AE9C;

// When a1 > 0: takes the string of the object held by a2 (virtual +0xC), parses it into a 60-byte record (0x08B0EC60)
// and assigns to the holder a0 an integer object telling whether the record's first word is zero.
GT_FUNCTION(0x08A4AE9Cu, pdistd_Exist, Void, (Game &game, u32 output, s32 enabled, u32 holder)) {
    Frame frame(game, 0xA0u);
    if (enabled <= 0) return;
    const u32 source = checked_object_587(game.rt, game.ctx, holder);
    call_pointer(game, word(game, word(game, source) + 0xCu), {frame.at(8u), source});
    func_08B0EC60(game, frame.at(0x50u), word(game, frame.at(8u)));
    for (u32 i = 0u; i < 15u; ++i) put(game, frame.at(0x10u) + i * 4u, word(game, frame.at(0x50u) + i * 4u));
    const u32 result = frame.at(4u);
    adhoc_new_integer_object(game, result, word(game, frame.at(0x10u)) == 0u ? 1u : 0u);
    if (output != result) gt_core_holder_reset(game, output, word(game, result));
    gt_core_holder_destroy(game, result);

    // Drop the temporary string: the shared empty one is never released.
    const u32 text = word(game, frame.at(8u));
    const u32 string = text - 0xCu;
    if (string == 0x08D74FD0u) return;
    if (signed_of(func_08B60804(game, text - 4u, 0xFFFFFFFFu)) <= 0) func_08B8542C(game, string);
}

// When the count a1 > 0: hashes (crc32) the value of the object held by a2, according to its class, and assigns the
// result as an integer object to the holder a0.
GT_FUNCTION(0x08A4C580u, pdistd_CRC32, Void, (Game &game, u32 out, s32 count, u32 holder)) {
    Frame frame(game, 0x40u);
    if (count <= 0) return;
    u32 object = checked_object_587(game.rt, game.ctx, holder);
    const u32 first_class = func_08A85448(game);
    if (gt_game_isInstanceOf(game, object, first_class) != 0u) {
        // A 4-byte value from virtual +0x3C.
        object = checked_object_587(game.rt, game.ctx, holder);
        const u32 value = call_virtual(game, object, 0x3Cu, {object}).v0;
        put(game, frame.at(0xCu), value);
        const u32 hash = gt_game_crc32(game, 0u, frame.at(0xCu), 4u);
        const u32 result = frame.at(8u);
        adhoc_new_integer_object(game, result, hash);
        if (out != result) gt_core_holder_reset(game, out, word(game, result));
        gt_core_holder_destroy(game, result);
        return;
    }
    object = checked_object_587(game.rt, game.ctx, holder);
    const u32 second_class = func_08A82A5C(game);
    if (gt_game_isInstanceOf(game, object, second_class) != 0u) {
        // An 8-byte value from virtual +0x40.
        object = checked_object_587(game.rt, game.ctx, holder);
        const GuestResult both = call_virtual(game, object, 0x40u, {object});
        const u32 low = both.v0;
        const u32 high = both.v1;
        put(game, frame.at(0x10u), low);
        put(game, frame.at(0x14u), high);
        const u32 hash = gt_game_crc32(game, 0u, frame.at(0x10u), 8u);
        const u32 result = frame.at(4u);
        adhoc_new_integer_object(game, result, hash);
        if (out != result) gt_core_holder_reset(game, out, word(game, result));
        gt_core_holder_destroy(game, result);
        return;
    }
    // Anything else: a buffer (virtual +0xDC) and its length (virtual +0xD8).
    object = checked_object_587(game.rt, game.ctx, holder);
    const u32 data = call_virtual(game, object, 0xDCu, {object, 0u}).v0;
    object = checked_object_587(game.rt, game.ctx, holder);
    const u32 length = call_virtual(game, object, 0xD8u, {object}).v0;
    const u32 hash = gt_game_crc32(game, 0u, data, length);
    const u32 result = frame.at(0u);
    adhoc_new_integer_object(game, result, hash);
    if (out != result) gt_core_holder_reset(game, out, word(game, result));
    gt_core_holder_destroy(game, result);
}

// Sets up the object a0: after 0x08B2EEB8, a new 0x2C-byte member is built and kept at +0x78, then a 0x1000-byte block at +0x98.
GT_FUNCTION(0x08A4CD1Cu, func_08A4CD1C, Void, (Game &game, u32 object)) {
    Frame frame(game, 0x10u);
    func_08B2EEB8(game, 0x08CF68F0u);
    const u32 member = static_cast<u32>(func_08B62344(game, 0x2Cu));
    func_08A50A7C(game, member);
    put(game, object + 0x78u, member);
    func_08A50400(game, member);
    const u32 buffer = static_cast<u32>(func_08B6461C(game, 0x1000u));
    put(game, object + 0x98u, buffer);
}

// Dispatches on the low byte of a3: non-zero goes to 0x08A4E634, zero to 0x08A4E58C; t0's low byte is passed on.
GT_FUNCTION(0x08A4CFCCu, func_08A4CFCC, Void, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3, u32 a4)) {
    const u32 wide = a3 & 0xFFu;
    const u32 flag = a4 & 0xFFu;
    if (wide != 0u) {
        func_08A4E634(game, a0, a1, a2, flag);
    } else {
        func_08A4E58C(game, a0, a1, flag);
    }
}

// Tears down the object a0: releases what +0x98 and +0x78 hold, clears +0x78 and finishes in 0x08A50AB0.
GT_FUNCTION(0x08A4D308u, func_08A4D308, Void, (Game &game, u32 object)) {
    {
        Frame frame(game, 0x10u);
        const u32 buffer = word(game, object + 0x98u);
        if (buffer != 0u) func_08B61FC0(game, buffer);
        func_08A5058C(game, word(game, object + 0x78u));
        const u32 member = word(game, object + 0x78u);
        if (member != 0u) {
            func_08C1CC2C(game, member + 0x14u, word(game, member + 0x1Cu));
            func_08B64654(game, member);
        }
        put(game, object + 0x78u, 0u);
        func_08B2EE2C(game, 0x08CF68F0u);
    }
    func_08A50AB0(game);
}

// Destroys the singleton at 0x08CF68E8 if there is one: stops it, clears the pointer, tears it down and frees it.
GT_FUNCTION(0x08A4D37Cu, func_08A4D37C, Void, (Game &game)) {
    constexpr u32 singleton = 0x08CF68E8u;
    u32 instance;
    {
        Frame frame(game, 0x10u);
        instance = word(game, singleton);
        if (instance == 0u) return;
        func_08A4DD4C(game, instance);
        instance = word(game, singleton);
        put(game, singleton, 0u);
        func_08A4D308(game, instance);
    }
    func_08B64654(game, instance);
}

// Creates the singleton at 0x08CF68E8 unless it exists: a 0xA8-byte object, constructed, set up, then handed to 0x08A4DDB8.
GT_FUNCTION(0x08A4D508u, func_08A4D508, Void, (Game &game)) {
    constexpr u32 singleton = 0x08CF68E8u;
    u32 instance;
    {
        Frame frame(game, 0x10u);
        const u32 existing = word(game, singleton);
        if (existing != 0u) return;
        const u32 object = static_cast<u32>(func_08B62344(game, 0xA8u));
        func_08A4D420(game, object);
        put(game, singleton, object);
        func_08A4CD1C(game, object);
        instance = word(game, singleton);
    }
    func_08A4DDB8(game, instance, 0x08CAF14Cu);
}

} // namespace gt::game

GT_DECOMP(0x08A4CE88u, gt::game::st_08A4AE9C::func_08A4CE88, gt::ReturnKind::Void);
GT_DECOMP(0x08A4D6C8u, gt::game::st_08A4AE9C::func_08A4D6C8, gt::ReturnKind::Void);
GT_DECOMP(0x08A4D6F4u, gt::game::st_08A4AE9C::func_08A4D6F4, gt::ReturnKind::Void);
