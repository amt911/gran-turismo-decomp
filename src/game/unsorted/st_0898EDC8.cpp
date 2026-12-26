// Structured rewrites of functions from 0898EDC8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0896.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/0898.hpp"
#include "gt/functions/0899.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A3.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0898EDC8 {

using namespace gt::game::structured;

namespace {

// An object taken from a holder: the release build still calls the empty check with the class name when it is null.
static u32 checked_object_061(Runtime &rt, AllegrexContext &ctx, u32 object, u32 class_name) {
    if (object == 0u) call(rt, ctx, guest::null_object_check, {class_name});
    return object;
}

// Drops one use of a string: `data` points at its characters, the header lies 0xC before and the use count 4 before.
static void release_string_061(Runtime &rt, AllegrexContext &ctx, u32 data, u32 flag) {
    const u32 header = data - 0xCu;
    if (header == 0x08D74FD0u) return;  // the shared empty string
    if (signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {header, flag});
}

// Destroys the words of a vector {begin, end, capacity end} and frees its storage.
static void destroy_word_vector_061(Runtime &rt, AllegrexContext &ctx, u32 vector, u32 flag) {
    call(rt, ctx, 0x08BEEA84u, {word(rt, vector), word(rt, vector + 4u), flag});
    const u32 capacity_end = word(rt, vector + 8u);
    const u32 begin = word(rt, vector);
    const s32 capacity = signed_of(capacity_end - begin) >> 2;
    give(ctx, static_cast<u32>(capacity));
    if (begin != 0u) call(rt, ctx, 0x08A5BC54u, {begin, static_cast<u32>(capacity) * 4u, 4u});
}

// Copies the constant pair at `table` to the stack and hands it, by address and by value, to 0x08BF0A6C.
static void call_with_constant_pair_061(Runtime &rt, AllegrexContext &ctx, u32 table, u32 copy, u32 object, u32 name) {
    const u32 high = word(rt, table + 4u);
    const u32 low = word(rt, table);
    put(rt, copy, low);
    put(rt, copy + 4u, high);
    give(ctx, table);
    call(rt, ctx, 0x08BF0A6Cu, {object, name, copy, 0x08CF4498u, low, high});
}

// sum = from * (1 - t) + to * t for pairs of floats; `left` and `right` are the blocks holding the two scaled pairs.
static void blend_pairs_061(Runtime &rt, AllegrexContext &ctx, u32 from, u32 to, u32 left, u32 right, u32 sum, float t,
                            float inverse) {
    const float from_x = float_at(rt, from), from_y = float_at(rt, from + 4u);
    put_float(rt, left, from_x);
    put_float(rt, left + 4u, from_y);
    call(rt, ctx, 0x08B4A560u, {left}, {inverse});
    const float to_x = float_at(rt, to), to_y = float_at(rt, to + 4u);
    put_float(rt, right, to_x);
    put_float(rt, right + 4u, to_y);
    call(rt, ctx, 0x08B4A560u, {right}, {t});
    const float left_x = float_at(rt, left), left_y = float_at(rt, left + 4u);
    put_float(rt, sum, left_x);
    put_float(rt, sum + 4u, left_y);
    call(rt, ctx, 0x08B4AC0Cu, {sum, sum, right});
}

} // namespace

// One-time registration, run when a0 is 1 and a1 is 0xFFFF (static initialiser arguments): registers a class and three
// of its entries, each with a pair of words taken from a constant table.
void func_08995188(Runtime &rt, AllegrexContext &ctx) {
    const u32 initialize = argument(ctx, 0);
    const u32 priority = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    give(ctx, 1u);
    if (initialize != 1u) return;
    give(ctx, 0xFFFFu);
    if (priority != 0xFFFFu) return;
    call(rt, ctx, 0x08A92114u, {0x08CF44A8u, 0x08CA4210u, 0x130u, 0x08994FA4u, 0x08995894u, 0x08994FC8u});
    call(rt, ctx, 0x0897D534u, {0x08CF4498u, 0x08CA4210u, 0x08995A58u, 0x08995A14u});
    call_with_constant_pair_061(rt, ctx, 0x08C8C1B4u, frame.at(0x10u), 0x08CF44E4u, 0x08CA4220u);
    call_with_constant_pair_061(rt, ctx, 0x08C8C1ACu, frame.at(8u), 0x08CF44D4u, 0x08CA422Cu);
    call_with_constant_pair_061(rt, ctx, 0x08C8C1A4u, frame.at(0u), 0x08CF44C4u, 0x08CA423Cu);
}

} // namespace st_0898EDC8
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_0898EDC8;

// Script attribute "flag / number" of the object found through 0x0898E170: mode (a2) 0 reads it into the holder a0
// (the number at +0x16C when the flag at +0x168 is set, else -1); mode 1 sets it from the holder at a3 (negative clears).
GT_FUNCTION(0x0898EDC8u, func_0898EDC8, Word, (Game &game, u32 out, u32 context, u32 mode, u32 source)) {
    Frame frame(game, 0x30u);
    const u32 found = frame.at(8u);
    if (mode == 0u) {
        func_0898E170(game, found, context);
        const u32 record = checked_object_061(game.rt, game.ctx, word(game, found), 0x08CA3CB8u);
        const u32 flag = u8_at(game, record + 0x168u);
        u32 made;
        if (flag != 0u) {
            const u32 target = checked_object_061(game.rt, game.ctx, word(game, found), 0x08CA3CB8u);
            made = frame.at(4u);
            adhoc_new_integer_object(game, made, word(game, target + 0x16Cu));
        } else {
            made = frame.at(0u);
            adhoc_new_integer_object(game, made, 0xFFFFFFFFu);
        }
        if (out != made) gt_core_holder_reset(game, out, word(game, made));
        gt_core_holder_destroy(game, made);
    } else {
        if (mode != 1u) return 1u;
        func_0898E170(game, found, context);
        const u32 object = checked_object_061(game.rt, game.ctx, word(game, source), 0x08CA3C7Cu);
        const s32 number = signed_of(call_virtual(game, object, 0x3Cu, {object}).v0);
        const u32 record = checked_object_061(game.rt, game.ctx, word(game, found), 0x08CA3CB8u);
        if (number < 0) {
            put8(game, record + 0x168u, 0u);
        } else {
            put8(game, record + 0x168u, mode);
            const u32 target = checked_object_061(game.rt, game.ctx, word(game, found), 0x08CA3CB8u);
            put(game, target + 0x16Cu, static_cast<u32>(number));
        }
    }
    return gt_core_holder_destroy(game, found);
}

// Script attribute, a float at +0x1EC of the object found through 0x0898E170: mode (a2) 0 reads it into the holder a0,
// mode 1 sets it from the object in the holder at a3.
GT_FUNCTION(0x0898F26Cu, func_0898F26C, Word, (Game &game, u32 out, u32 context, u32 mode, u32 source)) {
    Frame frame(game, 0x20u);
    if (mode == 0u) {
        const u32 found = frame.at(4u);
        func_0898E170(game, found, context);
        const u32 record = checked_object_061(game.rt, game.ctx, word(game, found), 0x08CA3CB8u);
        const float value = float_at(game, record + 0x1ECu);
        const u32 made = frame.at(8u);
        adhoc_new_float_object(game, made, value);
        if (out != made) gt_core_holder_reset(game, out, word(game, made));
        gt_core_holder_destroy(game, made);
        return gt_core_holder_destroy(game, found);
    }
    if (mode != 1u) return 1u;
    const u32 found = frame.at(0u);
    func_0898E170(game, found, context);
    const u32 record = checked_object_061(game.rt, game.ctx, word(game, found), 0x08CA3CB8u);
    const u32 object = checked_object_061(game.rt, game.ctx, word(game, source), 0x08CA3C7Cu);
    const u32 method = word(game, word(game, object) + 0x54u);
    low_word_before(game, method);
    const float value = call_pointer(game, method, {object}).f0;
    put_float(game, record + 0x1ECu, value);
    return gt_core_holder_destroy(game, found);
}

// Script attribute of the object found through 0x0898E170: mode (a2) 0 returns in the holder a0 the float that
// 0x089833AC gives for its member at +0x130; mode 1 only calls slot +0x54 of the object in the holder at a3.
GT_FUNCTION(0x0898FC74u, func_0898FC74, Word, (Game &game, u32 out, u32 context, u32 mode, u32 source)) {
    Frame frame(game, 0x20u);
    if (mode == 0u) {
        const u32 found = frame.at(4u);
        func_0898E170(game, found, context);
        const u32 record = checked_object_061(game.rt, game.ctx, word(game, found), 0x08CA3CB8u);
        const float value = func_089833AC(game, record + 0x130u);
        const u32 made = frame.at(8u);
        adhoc_new_float_object(game, made, value);
        if (out != made) gt_core_holder_reset(game, out, word(game, made));
        gt_core_holder_destroy(game, made);
        return gt_core_holder_destroy(game, found);
    }
    if (mode != 1u) return 1u;
    const u32 found = frame.at(0u);
    func_0898E170(game, found, context);
    checked_object_061(game.rt, game.ctx, word(game, found), 0x08CA3CB8u);
    const u32 object = checked_object_061(game.rt, game.ctx, word(game, source), 0x08CA3C7Cu);
    call_virtual(game, object, 0x54u, {object});
    return gt_core_holder_destroy(game, found);
}

// Script attribute, a string at +0x160 of the object found through 0x0898E170: mode (a2) 0 returns it in the holder a0,
// mode 1 sets it from the object in the holder at a3 and marks +0x1F4.
GT_FUNCTION(0x089905CCu, func_089905CC, Word, (Game &game, u32 out, u32 context, u32 mode, u32 source)) {
    Frame frame(game, 0x40u);
    if (mode == 0u) {
        const u32 found = frame.at(0xCu);
        func_0898E170(game, found, context);
        const u32 record = checked_object_061(game.rt, game.ctx, word(game, found), 0x08CA3CB8u);
        const u32 made = frame.at(0x10u);
        func_08A6D2D4(game, made, record + 0x160u);
        if (out != made) gt_core_holder_reset(game, out, word(game, made));
        gt_core_holder_destroy(game, made);
        return gt_core_holder_destroy(game, found);
    }
    if (mode != 1u) return 1u;
    const u32 found = frame.at(8u);
    func_0898E170(game, found, context);
    const u32 record = checked_object_061(game.rt, game.ctx, word(game, found), 0x08CA3CB8u);
    const u32 object = checked_object_061(game.rt, game.ctx, word(game, source), 0x08CA3C7Cu);
    const u32 table = word(game, object);
    const u32 text = frame.at(4u);
    const u32 method = word(game, table + 0xCu);
    low_word_before(game, table);
    call_address(game, method, {text, object});
    func_08B855E0(game, record + 0x160u, text);
    put8(game, record + 0x1F4u, mode);
    release_string_061(game.rt, game.ctx, word(game, text), frame.at(0u));
    return gt_core_holder_destroy(game, found);
}

// Destructor of the object a0: releases its 128 strings at +0x228..+0x424, its two word vectors (+0x214, +0x1FC), the
// string at +0x160, its members and bases, then frees its 0x4D0 bytes.
GT_FUNCTION(0x08990720u, func_08990720, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x30u);
    put(game, self, 0x08CCC840u);
    put(game, self + 0x38u, 0x08CCCA9Cu);
    const u32 holder = self + 0x12Cu;
    const u32 empty = frame.at(4u);
    func_08A399C0(game, empty, 0x08CF6ED8u);
    if (holder != empty) gt_core_holder_reset(game, holder, word(game, empty));
    gt_core_holder_destroy(game, empty);
    const u32 strings = self + 0x228u;
    if (strings != 0u) {
        for (u32 slot = self + 0x428u; slot != strings;) {
            slot -= 4u;
            release_string_061(game.rt, game.ctx, word(game, slot), frame.at(3u));
        }
    }
    put(game, self + 0x130u, 0x08CCE158u);
    destroy_word_vector_061(game.rt, game.ctx, self + 0x214u, frame.at(2u));
    destroy_word_vector_061(game.rt, game.ctx, self + 0x1FCu, frame.at(1u));
    release_string_061(game.rt, game.ctx, word(game, self + 0x160u), frame.at(0u));
    func_0897D548(game, self + 0x130u);
    gt_core_holder_destroy(game, holder);
    func_08995714(game, self);
    func_08A5BC54(game, self);
}

// Script attribute of the object found through 0x08994954: mode (a2) 0 returns the value of 0x089948A8 in the holder a0,
// mode 1 makes a value from a3 (0x08A0EBB4) and stores it with 0x08994574.
GT_FUNCTION(0x08994994u, func_08994994, Word, (Game &game, u32 out, u32 context, u32 mode, u32 source)) {
    Frame frame(game, 0x30u);
    if (mode == 0u) {
        const u32 found = frame.at(8u);
        func_08994954(game, found, context);
        const u32 record = checked_object_061(game.rt, game.ctx, word(game, found), 0x08CA41DCu);
        const u32 value = func_089948A8(game, record);
        const u32 made = frame.at(0x10u);
        const u32 number = frame.at(0xCu);
        put(game, number, value);
        func_08A76AAC(game, made, number);
        if (out != made) gt_core_holder_reset(game, out, word(game, made));
        gt_core_holder_destroy(game, made);
        return gt_core_holder_destroy(game, found);
    }
    if (mode != 1u) return 1u;
    const u32 found = frame.at(4u);
    func_08994954(game, found, context);
    const u32 record = checked_object_061(game.rt, game.ctx, word(game, found), 0x08CA41DCu);
    const u32 made = frame.at(0u);
    func_08A0EBB4(game, made, source);
    func_08994574(game, record, word(game, made));
    gt_core_holder_destroy(game, made);
    return gt_core_holder_destroy(game, found);
}

// Lays out the widget a0: if it has a child (+0x130), gives it a rectangle inside the parent's size (margins from the
// child when 0x08A008BC is positive) and keeps the margins (+0x134, +0x138) and the size less the far ones (+0x144, +0x148).
GT_FUNCTION(0x089965F0u, func_089965F0, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x40u);
    const u32 width = frame.at(0u), height = frame.at(4u);
    const u32 margins = frame.at(0x10u);
    const u32 left = frame.at(0x20u), top = frame.at(0x24u), right = frame.at(0x28u), bottom = frame.at(0x2Cu);
    const u32 child = word(game, self + 0x130u);
    if (child == 0u) return;
    func_0896A35C(game, self, 0u, 0u, width, height);
    const u32 measured = word(game, self + 0x130u);
    put(game, left, 0u);
    put(game, top, 0u);
    put(game, right, 0u);
    put(game, bottom, 0u);
    if (signed_of(func_08A008BC(game, measured)) > 0) {
        func_08A00D00(game, margins, word(game, self + 0x130u));
        const u32 first = word(game, margins), second = word(game, margins + 4u);
        put(game, left, first);
        put(game, top, second);
        const u32 third = word(game, margins + 8u), fourth = word(game, margins + 0xCu);
        put(game, right, third);
        put(game, bottom, fourth);
    } else {
        const u32 full_width = word(game, width), full_height = word(game, height);
        put(game, left, 0u);
        put(game, right, full_width);
        put(game, bottom, full_height);
        put(game, top, 0u);
    }
    func_0896A9C4(game, word(game, self + 0x130u), left, top, right, bottom);
    const float inner_width = float_at(game, width) - float_at(game, right);
    const float inner_height = float_at(game, height) - float_at(game, bottom);
    const float origin_y = float_at(game, top);
    const float origin_x = float_at(game, left);
    put_float(game, self + 0x138u, origin_y);
    put_float(game, self + 0x134u, origin_x);
    put_float(game, self + 0x148u, inner_height);
    put_float(game, self + 0x144u, inner_width);
}

// Point of a cubic Bezier curve (de Casteljau): a0 = out pair, a1 = the four control points, f12 = t. Returns a0.
GT_FUNCTION(0x08996A18u, func_08996A18, Void, (Game &game, u32 out, u32 points, float t)) {
    const float inverse = 1.0f - t;
    Frame frame(game, 0xC0u);
    const u32 ab = frame.at(0x60u), bc = frame.at(0x68u), cd = frame.at(0x70u);
    const u32 abc = frame.at(0x78u), bcd = frame.at(0x80u);
    blend_pairs_061(game.rt, game.ctx, points, points + 8u, frame.at(0x58u), frame.at(0x50u), ab, t, inverse);
    blend_pairs_061(game.rt, game.ctx, points + 8u, points + 0x10u, frame.at(0x48u), frame.at(0x40u), bc, t, inverse);
    blend_pairs_061(game.rt, game.ctx, points + 0x10u, points + 0x18u, frame.at(0x38u), frame.at(0x30u), cd, t, inverse);
    blend_pairs_061(game.rt, game.ctx, ab, bc, frame.at(0x28u), frame.at(0x20u), abc, t, inverse);
    blend_pairs_061(game.rt, game.ctx, bc, cd, frame.at(0x18u), frame.at(0x10u), bcd, t, inverse);
    blend_pairs_061(game.rt, game.ctx, abc, bcd, frame.at(8u), frame.at(0u), out, t, inverse);
}

} // namespace gt::game

GT_DECOMP(0x08995188u, gt::game::st_0898EDC8::func_08995188, gt::ReturnKind::Word);
