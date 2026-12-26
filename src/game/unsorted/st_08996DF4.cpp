// Structured rewrites of functions from 08996DF4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0896.hpp"
#include "gt/functions/0899.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08996DF4 {

using namespace gt::game::structured;

namespace {

// Registers a method on `self` with one 8-byte value copied from `source` into the frame at `slot`.
static void bind_value_062(Runtime &rt, AllegrexContext &ctx, u32 binder, u32 self, u32 name, u32 slot, u32 source) {
    const u32 high = word(rt, source + 4u);
    const u32 low = word(rt, source);
    put(rt, slot, low);
    put(rt, slot + 4u, high);
    give(ctx, source);
    call(rt, ctx, binder, {self, name, slot, low, high});
}

// Registers a property on `self` with two 8-byte values copied from the sources into the two frame slots.
static void bind_values_062(Runtime &rt, AllegrexContext &ctx, u32 binder, u32 self, u32 name, u32 first_slot,
                            u32 first_source, u32 second_slot, u32 second_source) {
    const u32 first_high = word(rt, first_source + 4u);
    const u32 second_high = word(rt, second_source + 4u);
    const u32 first_low = word(rt, first_source);
    const u32 second_low = word(rt, second_source);
    put(rt, first_slot, first_low);
    put(rt, first_slot + 4u, first_high);
    put(rt, second_slot, second_low);
    put(rt, second_slot + 4u, second_high);
    give(ctx, first_low);
    call(rt, ctx, binder, {self, name, first_slot, second_slot, first_high, second_high});
}

// True when the key of the node (the word 0x08A7BCC0 points at) is the name held at `name`.
static bool key_is_062(Runtime &rt, AllegrexContext &ctx, u32 node, u32 name) {
    const u32 key = word(rt, call(rt, ctx, 0x08A7BCC0u, {node}));
    return key == word(rt, name);
}

} // namespace

// Script-binding setup of the object `self`: names it, stores a retained object at +0x38, then registers its properties
// and methods.
void func_08998CF4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0xF0u);

    const u32 name = frame.at(4u);
    const u32 table = word(rt, self);
    const u32 set_name = word(rt, table + 0x108u);
    give(ctx, table);
    call(rt, ctx, 0x08B85EB8u, {name, 0x08CA43BCu, frame.at(1u)});
    call(rt, ctx, set_name, {self, name});

    // The temporary string is released unless it is the shared empty one.
    const u32 characters = word(rt, name);
    const u32 header = characters - 0xCu;
    give(ctx, 0x08D74FD0u);
    if (header != 0x08D74FD0u) {
        const s32 uses_before = signed_of(call(rt, ctx, 0x08B60804u, {characters - 4u, 0xFFFFFFFFu}));
        if (uses_before <= 0) call(rt, ctx, 0x08B8542Cu, {header, frame.at(0u)});
    }

    const u32 object = call(rt, ctx, 0x08994488u);
    if (object != 0u) call(rt, ctx, guest::object_retain_weak, {object});
    const u32 old = word(rt, self + 0x38u);
    if (old != 0u) call(rt, ctx, guest::object_release_weak, {old});
    put(rt, self + 0x38u, object);

    call(rt, ctx, 0x08B8850Cu, {self, 0x08CF6F14u, 0x089987A8u});
    bind_value_062(rt, ctx, 0x08BF3104u, self, 0x08CA4444u, frame.at(0xD8u), 0x08C8C350u);
    bind_value_062(rt, ctx, 0x08BF2294u, self, 0x08CA4454u, frame.at(0xD0u), 0x08C8C348u);
    bind_values_062(rt, ctx, 0x08BF2130u, self, 0x08CA4300u, frame.at(0xC8u), 0x08C8C340u, frame.at(0xC0u), 0x08C8C338u);
    bind_values_062(rt, ctx, 0x08BF1E38u, self, 0x08CA4314u, frame.at(0xB8u), 0x08C8C330u, frame.at(0xB0u), 0x08C8C328u);
    bind_values_062(rt, ctx, 0x08BF1E38u, self, 0x08CA4328u, frame.at(0xA8u), 0x08C8C320u, frame.at(0xA0u), 0x08C8C318u);
    bind_values_062(rt, ctx, 0x08BF1FB4u, self, 0x08CA434Cu, frame.at(0x98u), 0x08C8C310u, frame.at(0x90u), 0x08C8C308u);
    bind_values_062(rt, ctx, 0x08BF1FB4u, self, 0x08CA435Cu, frame.at(0x88u), 0x08C8C300u, frame.at(0x80u), 0x08C8C2F8u);
    bind_values_062(rt, ctx, 0x08BF1E38u, self, 0x08CA445Cu, frame.at(0x78u), 0x08C8C2F0u, frame.at(0x70u), 0x08C8C2E8u);
    bind_value_062(rt, ctx, 0x08BF32A0u, self, 0x08CA4474u, frame.at(0x68u), 0x08C8C2E0u);
    bind_value_062(rt, ctx, 0x08BF32A0u, self, 0x08CA4488u, frame.at(0x60u), 0x08C8C2D8u);
    call(rt, ctx, 0x08B87108u, {self, 0x08CA449Cu, 0x08996DF4u});
    call(rt, ctx, 0x08B87108u, {self, 0x08CA44B0u, 0x089976ACu});
    bind_value_062(rt, ctx, 0x08BF3104u, self, 0x08CA44C0u, frame.at(0x58u), 0x08C8C2D0u);
    call(rt, ctx, 0x08B878E8u, {self, 0x08CA44D0u, 0x08996F6Cu, 0x08996F6Cu});
    bind_values_062(rt, ctx, 0x08BF1E38u, self, 0x08CA44E4u, frame.at(0x50u), 0x08C8C2C8u, frame.at(0x48u), 0x08C8C2C0u);
    bind_values_062(rt, ctx, 0x08BF1E38u, self, 0x08CA44F4u, frame.at(0x40u), 0x08C8C2B8u, frame.at(0x38u), 0x08C8C2B0u);
    bind_values_062(rt, ctx, 0x08BF1E38u, self, 0x08CA4504u, frame.at(0x30u), 0x08C8C2A8u, frame.at(0x28u), 0x08C8C2A0u);
    bind_values_062(rt, ctx, 0x08BF1E38u, self, 0x08CA4514u, frame.at(0x20u), 0x08C8C298u, frame.at(0x18u), 0x08C8C290u);
    bind_values_062(rt, ctx, 0x08BF1CBCu, self, 0x08CA42F4u, frame.at(0x10u), 0x08C8C288u, frame.at(0x08u), 0x08C8C280u);
}

} // namespace st_08996DF4
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08996DF4;

// Script method (self = holder pointer, source, argument count, block). With exactly one argument it rebuilds the object in
// `self` from it, then calls the object's method +0x88 twice with a new number object (index 0 and 1).
GT_FUNCTION(0x08996DF4u, MScrollClip_getTargetPosition, Word, (Game &game, u32 self, u32 source, u32 count, u32 block)) {
    Frame frame(game, 0x40u);
    if (count != 1u) return 1u;

    const u32 values = frame.at(0x10u);
    const u32 holder = frame.at(0xCu);
    func_08969244(game, values, block);
    func_08996570(game, holder, source);
    const u32 object = word(game, holder);
    if (object == 0u) gt_core_null_object_check(game);
    func_089966DC(game, object, word(game, values), frame.at(0x14u), frame.at(0x18u));

    const u32 replacement = frame.at(0x8u);
    gt_core_holder_destroy(game, holder);
    func_08A98C1C(game, replacement, 2u);
    const u32 replacement_object = word(game, replacement);
    if (self != replacement) gt_core_holder_reset(game, self, replacement_object);
    gt_core_holder_destroy(game, replacement);

    const u32 first = word(game, self);
    if (first == 0u) gt_core_null_object_check(game);
    const u32 first_table = word(game, first);
    const float first_number = float_at(game, frame.at(0x14u));
    const u32 first_holder = frame.at(0x4u);
    const u32 first_method = word(game, first_table + 0x88u);
    adhoc_new_float_object(game, first_holder, first_number);
    call_address(game, first_method, {first, 0u, first_holder});
    gt_core_holder_destroy(game, first_holder);

    const u32 second = word(game, self);
    if (second == 0u) gt_core_null_object_check(game);
    const u32 second_table = word(game, second);
    const float second_number = float_at(game, frame.at(0x14u));
    const u32 second_holder = frame.at(0u);
    const u32 second_method = word(game, second_table + 0x88u);
    adhoc_new_float_object(game, second_holder, second_number);
    call_address(game, second_method, {second, 1u, second_holder});
    gt_core_holder_destroy(game, second_holder);
    return gt_core_holder_destroy(game, values);
}

// Script accessor (self = holder pointer, -, mode, value). Mode 0 copies the object that 0x08995DA8 gives into `self`;
// mode 1 hands `value`, converted by 0x08A76ABC, to 0x08996F50 on the object. Other modes do nothing.
GT_FUNCTION(0x08996F6Cu, func_08996F6C, Word, (Game &game, u32 self, u32 a1, u32 mode, u32 value)) {
    Frame frame(game, 0x20u);
    const u32 holder = frame.at(0u);
    if (mode == 0u) {
        func_08996570(game, holder, a1);
        const u32 object = word(game, holder);
        if (object == 0u) gt_core_null_object_check(game);
        const u32 result = func_08995DA8(game, object);
        if (result != self) gt_core_holder_reset(game, self, word(game, result));
        return gt_core_holder_destroy(game, holder);
    }
    if (mode != 1u) return 1u;
    const u32 converted = frame.at(4u);
    func_08996570(game, holder, a1);
    func_08A76ABC(game, converted, value);
    const u32 object = word(game, holder);
    if (object == 0u) gt_core_null_object_check(game);
    func_08996F50(game, object, converted);
    gt_core_holder_destroy(game, converted);
    return gt_core_holder_destroy(game, holder);
}

// Picks the node held at self+0x154 and runs 0x089966DC(self, node, first, second) on it; returns 1 if it ran, else 0.
// When 0x08969330 says so, the node is first replaced by the first one of the list that 0x08968C84 accepts.
GT_FUNCTION(0x08997C1Cu, func_08997C1C, Word, (Game &game, u32 self, u32 first, u32 second)) {
    Frame frame(game, 0x20u);
    if (func_08969330(game, self) == 0u) {
        const u32 head = word(game, self + 0x154u);
        if (head == 0u || word(game, head + 4u) == 0u) {
            return 0u;
        }
        func_089966DC(game, self, head, first, second);
        return 1u;
    }
    const u32 list = func_089BD4DC(game, self);
    if (list == 0u) {
        return 0u;
    }
    u32 node = func_089A3130(game, list);
    while (node != 0u && func_08968C84(game, node) == 0u) {
        node = func_08965CE0(game, node);
    }
    if (node == 0u) {
        return 0u;
    }
    gt_core_object_retain_weak(game, node);
    const u32 old = word(game, self + 0x154u);
    if (old != 0u) gt_core_object_release_weak(game, old);
    put(game, self + 0x154u, node);
    func_089966DC(game, self, node, first, second);
    return 1u;
}

// Resets the object: releases the node at +0x154, frees the two vectors at +0x158 and +0x164, resets the flags at +0x12C
// and the value at +0x178, and replaces the holders at +0x180 and +0x184 with ones made from 0x08CF6ED8.
GT_FUNCTION(0x08998B70u, func_08998B70, Word, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x40u);
    func_08994B6C(game, self, a1);
    const u32 node = word(game, self + 0x154u);
    if (node != 0u) gt_core_object_release_weak(game, node);
    put(game, self + 0x154u, 0u);
    put(game, self + 0x130u, 0u);

    const u32 taken = frame.at(0xCu);  // the begin, end and capacity of the vector being freed
    for (u32 i = 0u; i < 2u; ++i) {
        const u32 vector = self + 0x150u + i * 0xCu;
        const u32 begin = word(game, vector + 8u);
        const u32 end = word(game, vector + 0xCu);
        const u32 capacity = word(game, vector + 0x10u);
        put(game, taken, begin);
        put(game, taken + 4u, end);
        put(game, vector + 8u, 0u);
        put(game, vector + 0xCu, 0u);
        put(game, vector + 0x10u, 0u);
        put(game, taken + 8u, capacity);
        func_08BF0F4C(game, begin, end);
        const u32 storage = word(game, taken);
        if (storage != 0u) func_08A5BC54(game, storage);
        put(game, self + 0x170u + i * 4u, 0u);
    }

    const u32 flags = with_bit_field(with_bit_field(word(game, self + 0x12Cu), 0u, 2u, 1u), 2u, 3u, 2u);
    put_float(game, self + 0x178u, 1.0f);
    put(game, self + 0x12Cu, flags);
    put(game, self + 0x17Cu, 0u);

    const u32 first_holder = frame.at(8u);
    func_08A76AAC(game, first_holder, 0x08CF6ED8u);
    const u32 first_object = word(game, first_holder);
    if (self + 0x180u != first_holder) gt_core_holder_reset(game, self + 0x180u, first_object);
    gt_core_holder_destroy(game, first_holder);

    const u32 target = word(game, self + 0x184u);
    if (target != 0u) func_089D87E0(game, target, float_at(game, self + 0x188u));

    const u32 second_holder = frame.at(4u);
    func_089D8A68(game, second_holder, 0x08CF6ED8u);
    const u32 second_object = word(game, second_holder);
    if (self + 0x184u != second_holder) gt_core_holder_reset(game, self + 0x184u, second_object);
    return gt_core_holder_destroy(game, second_holder);
}

// Sorts the nodes of the owner's list (from +0xF4, skipping `skip`) into its five slots +0x124..+0x134 by their key
// name, then applies a freshly built value to the node at +0x124 and to the owner.
GT_FUNCTION(0x08999CB4u, func_08999CB4, Void, (Game &game, u32 self, u32 skip)) {
    Frame frame(game, 0x50u);
    const u32 name_a = frame.at(0x4u);
    const u32 name_b = frame.at(0x8u);
    const u32 name_c = frame.at(0xCu);
    const u32 name_d = frame.at(0x10u);
    const u32 temporary = frame.at(0x14u);
    put(game, self + 0x124u, 0u);
    put(game, self + 0x128u, 0u);
    put(game, self + 0x12Cu, 0u);
    put(game, self + 0x134u, 0u);
    put(game, self + 0x130u, 0u);
    func_08A69B3C(game, name_a, 0x08CA45A4u);
    func_08A69B3C(game, name_b, 0x08CA45B0u);
    func_08A69B3C(game, name_c, 0x08CA45B8u);
    func_08A69B3C(game, name_d, 0x08CA45C4u);

    for (u32 node = word(game, self + 0xF4u); node != 0u; node = func_08968A38(game, node)) {
        if (node == skip) continue;
        if (word(game, self + 0x128u) == 0u && key_is_062(game.rt, game.ctx, node, name_a)) {
            put(game, self + 0x128u, node);
            put(game, self + 0x12Cu, 0u);
            func_08969160(game, temporary);
            const u32 chosen = word(game, self + 0x128u);
            const u32 field_name = frame.at(0u);
            func_08A69B3C(game, field_name, 0x08CA45B0u);
            func_08A7BFD0(game, chosen, temporary, field_name);
            func_08A69D68(game, field_name);
            const u32 text = word(game, temporary);
            if (text != 0u) put(game, self + 0x12Cu, text);
            gt_core_holder_destroy(game, temporary);
        } else if (word(game, self + 0x12Cu) == 0u && key_is_062(game.rt, game.ctx, node, name_b)) {
            put(game, self + 0x12Cu, node);
        } else if (word(game, self + 0x134u) == 0u && key_is_062(game.rt, game.ctx, node, name_c)) {
            put(game, self + 0x134u, node);
        } else if (word(game, self + 0x130u) == 0u && key_is_062(game.rt, game.ctx, node, name_d)) {
            put(game, self + 0x130u, node);
        } else if (word(game, self + 0x124u) == 0u) {
            const u32 wanted_class = func_08994F90(game);
            if (gt_game_isInstanceOf(game, node, wanted_class) != 0u) put(game, self + 0x124u, node);
        }
    }

    const u32 target = word(game, self + 0x124u);
    if (target != 0u) {
        func_08A0EE4C(game, temporary);
        const u32 built = word(game, temporary);
        func_089952F4(game, word(game, self + 0x124u), built);
        func_08999898(game, self, word(game, temporary));
        gt_core_holder_destroy(game, temporary);
    }
    func_08A69D68(game, name_d);
    func_08A69D68(game, name_c);
    func_08A69D68(game, name_b);
    func_08A69D68(game, name_a);
}

} // namespace gt::game

GT_DECOMP(0x08998CF4u, gt::game::st_08996DF4::func_08998CF4, gt::ReturnKind::Word);
