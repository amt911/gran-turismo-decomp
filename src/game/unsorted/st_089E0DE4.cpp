// Structured rewrites of functions from 089E0DE4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0896.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089E0DE4 {

using namespace gt::game::structured;

namespace {

// Drops one use of the text of a guest string (count at text-4, header at text-0xC) unless it is the shared empty one; the
// last use frees the header. `scratch` is the stack byte the deallocator takes.
static void release_string_075(Runtime &rt, AllegrexContext &ctx, u32 text, u32 scratch) {
    const u32 header = text - 0xCu;
    if (header == 0x08D74FD0u) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {header, scratch});
}

} // namespace

// Script-binding setup of the class object `self`: lets its virtual +0x108 use the class name, takes the shared object of
// 0x08A06E14 into self+0x38 and registers the methods and properties (name, handlers).
void func_089E2860(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0xC0u);

    const u32 table = word(rt, self);
    const u32 method = word(rt, table + 0x108u);
    give(ctx, table);
    call(rt, ctx, 0x08B85EB8u, {frame.at(4u), 0x08CA77A4u, frame.at(1u)});
    call(rt, ctx, method, {self, frame.at(4u)});
    give(ctx, 0x08D74FD0u);
    release_string_075(rt, ctx, word(rt, frame.at(4u)), frame.at(0u));

    const u32 shared = call(rt, ctx, 0x08A06E14u);
    if (shared != 0u) call(rt, ctx, guest::object_retain_weak, {shared});
    const u32 previous = word(rt, self + 0x38u);
    if (previous != 0u) call(rt, ctx, guest::object_release_weak, {previous});
    put(rt, self + 0x38u, shared);

    const auto bind_function = [&](u32 name, u32 handler) { call(rt, ctx, 0x08B87108u, {self, name, handler}); };
    const auto bind_property = [&](u32 name, u32 handler) { call(rt, ctx, 0x08B878E8u, {self, name, handler, handler}); };
    const auto bind_setter = [&](u32 name, u32 handler) { call(rt, ctx, 0x08BEEBB4u, {self, name, 0u, handler}); };
    // Two constant word pairs are copied to the stack and passed by address.
    const auto bind_pairs = [&](u32 binder, u32 name, u32 slot_a, u32 source_a, u32 slot_b, u32 source_b) {
        const u32 high_a = word(rt, source_a + 4u), high_b = word(rt, source_b + 4u);
        const u32 low_a = word(rt, source_a), low_b = word(rt, source_b);
        put(rt, frame.at(slot_a), low_a);
        put(rt, frame.at(slot_a + 4u), high_a);
        put(rt, frame.at(slot_b), low_b);
        put(rt, frame.at(slot_b + 4u), high_b);
        give(ctx, low_a);
        call(rt, ctx, binder, {self, name, frame.at(slot_a), frame.at(slot_b)});
    };

    call(rt, ctx, 0x08B8850Cu, {self, 0x08CF6F14u, 0x089E23A0u});
    bind_function(0x08CA7838u, 0x089E3334u);
    bind_function(0x08CA7848u, 0x089E3334u);
    const u32 high = word(rt, 0x08C8D604u), low = word(rt, 0x08C8D600u);
    put(rt, frame.at(0xACu), high);
    put(rt, frame.at(0xA8u), low);
    give(ctx, 0x08C8D600u);
    call(rt, ctx, 0x08C08714u, {self, 0x08CA7858u, frame.at(0xA8u), low, high});
    bind_property(0x08CA761Cu, 0x089E3334u);
    bind_property(0x08CA7864u, 0x089E30BCu);
    bind_property(0x08CA7874u, 0x089E35ACu);
    bind_setter(0x08CA7880u, 0x089E2788u);
    bind_property(0x08CA765Cu, 0x089E17B8u);
    bind_property(0x08CA766Cu, 0x089E18BCu);
    bind_property(0x08CA7664u, 0x089E19BCu);
    bind_setter(0x08CA788Cu, 0x089E11A4u);
    bind_setter(0x08CA789Cu, 0x089E126Cu);
    bind_setter(0x08CA78ACu, 0x089E1334u);
    bind_setter(0x08CA78BCu, 0x089E13FCu);
    bind_pairs(0x08C08434u, 0x08CA76BCu, 0xA0u, 0x08C8D5F8u, 0x98u, 0x08C8D5F0u);
    bind_pairs(0x08C08434u, 0x08CA76CCu, 0x90u, 0x08C8D5E8u, 0x88u, 0x08C8D5E0u);
    bind_pairs(0x08C08434u, 0x08CA76DCu, 0x80u, 0x08C8D5D8u, 0x78u, 0x08C8D5D0u);
    bind_pairs(0x08C085B0u, 0x08CA76ECu, 0x70u, 0x08C8D5C8u, 0x68u, 0x08C8D5C0u);
    bind_pairs(0x08C082B8u, 0x08CA76FCu, 0x60u, 0x08C8D5B8u, 0x58u, 0x08C8D5B0u);
    bind_pairs(0x08C082B8u, 0x08CA7708u, 0x50u, 0x08C8D5A8u, 0x48u, 0x08C8D5A0u);
    bind_function(0x08CA78CCu, 0x089E14C4u);
    bind_pairs(0x08C08434u, 0x08CA7694u, 0x40u, 0x08C8D598u, 0x38u, 0x08C8D590u);
    bind_pairs(0x08C08434u, 0x08CA76A8u, 0x30u, 0x08C8D588u, 0x28u, 0x08C8D580u);
    bind_pairs(0x08C082B8u, 0x08CA7714u, 0x20u, 0x08C8D578u, 0x18u, 0x08C8D570u);
    bind_pairs(0x08C082B8u, 0x08CA771Cu, 0x10u, 0x08C8D568u, 0x08u, 0x08C8D560u);
}

} // namespace st_089E0DE4
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_089E0DE4;

// Lets `source` (virtual +8) fill a parser record on the stack whose output is a float, and stores that float at self+0x1E4.
static void read_float_into_1E4_075(Game &game, u32 self, u32 source) {
    Frame frame(game, 0x30u);
    const u32 table = word(game, source);
    put(game, frame.at(0xCu), 0x08D74FDCu);  // the empty string
    put(game, frame.at(0x10u), 0xFFFFFFFFu);
    put(game, frame.at(0x14u), frame.at(4u));  // where the float goes
    put(game, frame.at(8u), 0x08CCD9F0u);
    call_pointer(game, word(game, table + 8u), {source, frame.at(8u), table});
    const u32 text = word(game, frame.at(0xCu));
    put(game, frame.at(8u), 0x08CCD990u);
    release_string_075(game.rt, game.ctx, text, frame.at(0u));
    put(game, self + 0x1E4u, word(game, frame.at(4u)));
}

// (self, object, flag): with the flag set, runs object's virtual +0x108 on self+0x130 and continues in 0x089E0768 with
// (self, object, flag, 0, 1, 0.0, 0.0); without it, tail call to 0x08A07CE0 with the arguments unchanged.
GT_FUNCTION(0x089E0DE4u, func_089E0DE4, Void, (Game &game, u32 self, u32 object, u32 flag)) {
    if (flag == 0u) {
        func_08A07CE0(game, self, object);
        return;
    }
    {
        Frame frame(game, 0x10u);
        call_virtual(game, object, 0x108u, {object, self + 0x130u, flag});
    }
    func_089E0768(game, self, object, flag, 0u, 1u, 0.0f, 0.0f);
}

// (self, out_x, out_y): writes the two halfwords at +0x12 / +0x14 of what 0x089E0570 returns for self as floats into the
// non-null outputs; with nothing returned, 0x0896A35C fills them.
GT_FUNCTION(0x089E0F48u, func_089E0F48, Word, (Game &game, u32 self, u32 out_x, u32 out_y)) {
    Frame frame(game, 0x20u);
    func_089E0570(game, frame.at(0u), self);
    const u32 reference = word(game, frame.at(0u));
    if (reference == 0u) {
        func_0896A35C(game, self, 0u, 0u, out_x, out_y);
    } else {
        if (out_x != 0u) put_float(game, out_x, static_cast<float>(s16_at(game, reference + 0x12u)));
        if (out_y != 0u) {
            const s32 y = s16_at(game, reference + 0x14u);
            put_float(game, out_y, static_cast<float>(y));
        }
    }
    return gt_core_holder_destroy(game, frame.at(0u));
}

// (self, a, b): under the lock 0x08CF55FC, builds an object from (a, b) with 0x089C4DE0, keeps it in the holder at
// self+0x20C and sets the flag at self+0x224.
GT_FUNCTION(0x089E1C08u, func_089E1C08, Void, (Game &game, u32 self, u32 first, u32 second)) {
    Frame frame(game, 0x30u);
    gt_libc_page_heap_heap_lock(game, 0x08CF55FCu);
    func_089C4DE0(game, frame.at(0u), first, second);
    const u32 destination = self + 0x20Cu;
    if (destination != frame.at(0u)) gt_core_holder_reset(game, destination, word(game, frame.at(0u)));
    gt_core_holder_destroy(game, frame.at(0u));
    put(game, self + 0x224u, 1u);
    gt_libc_page_heap_heap_unlock(game, 0x08CF55FCu);
}

// Property accessor (object, argument, mode, value): mode 0 stores into the holder `object` what 0x089DFA30 gives for the
// instance of `argument`; mode 1 converts *value to a string (virtual +0xC) and hands it to 0x089E2F88. Others return 1.
GT_FUNCTION(0x089E30BCu, func_089E30BC, Word, (Game &game, u32 object, u32 source, u32 mode, u32 value)) {
    Frame frame(game, 0x30u);
    if (mode != 0u && mode != 1u) {
        return 1u;
    }
    const u32 holder = frame.at(0xCu);
    func_089E1104(game, holder, source);
    const u32 instance = word(game, holder);
    if (instance == 0u) gt_core_null_object_check(game);
    if (mode == 0u) {
        const u32 result = func_089DFA30(game, instance);
        const u32 pending = frame.at(8u);
        func_08A6D2D4(game, pending, result);
        if (object != pending) gt_core_holder_reset(game, object, word(game, pending));
        gt_core_holder_destroy(game, pending);
    } else {
        const u32 entry = word(game, value);
        if (entry == 0u) gt_core_null_object_check(game);
        const u32 table = word(game, entry);
        const u32 text_slot = frame.at(4u);
        call_pointer(game, word(game, table + 0xCu), {text_slot, entry});
        func_089E2F88(game, instance, text_slot);
        release_string_075(game.rt, game.ctx, word(game, text_slot), frame.at(0u));
    }
    return gt_core_holder_destroy(game, holder);
}

// Property accessor (object, argument, mode, value): mode 0 stores into the holder `object` what 0x089DFA38 gives for the
// instance of `argument`; mode 1 converts *value to a string (virtual +0xC) and hands it to 0x089E3478. Others return 1.
GT_FUNCTION(0x089E35ACu, func_089E35AC, Word, (Game &game, u32 object, u32 source, u32 mode, u32 value)) {
    Frame frame(game, 0x30u);
    if (mode != 0u && mode != 1u) {
        return 1u;
    }
    const u32 holder = frame.at(0xCu);
    func_089E1104(game, holder, source);
    const u32 instance = word(game, holder);
    if (instance == 0u) gt_core_null_object_check(game);
    if (mode == 0u) {
        const u32 result = func_089DFA38(game, instance);
        const u32 pending = frame.at(8u);
        func_08A6D2D4(game, pending, result);
        if (object != pending) gt_core_holder_reset(game, object, word(game, pending));
        gt_core_holder_destroy(game, pending);
    } else {
        const u32 entry = word(game, value);
        if (entry == 0u) gt_core_null_object_check(game);
        const u32 table = word(game, entry);
        const u32 text_slot = frame.at(4u);
        call_pointer(game, word(game, table + 0xCu), {text_slot, entry});
        func_089E3478(game, instance, text_slot);
        release_string_075(game.rt, game.ctx, word(game, text_slot), frame.at(0u));
    }
    return gt_core_holder_destroy(game, holder);
}

// (self, source): reads a float from `source` into self+0x1E4.
GT_FUNCTION(0x089E4558u, func_089E4558, Void, (Game &game, u32 self, u32 source)) {
    read_float_into_1E4_075(game, self, source);
}

// (self, source): reads a float from `source` into self+0x1E4 (same code as 0x089E4558).
GT_FUNCTION(0x089E4854u, func_089E4854, Void, (Game &game, u32 self, u32 source)) {
    read_float_into_1E4_075(game, self, source);
}

// Float computed for `self` from the limits of 0x089E4E3C / 0x089E55A8, the count of 0x089E4EC8 (negative: 0) and its
// fields; unless bit 2 of +0x150 is set, the result is adjusted against those limits.
GT_FUNCTION(0x089E55E4u, func_089E55E4, Float, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    if (signed_of(func_089E4EC8(game, self)) < 0) {
        return 0.0f;
    }
    const float start = float_at(game, self + 0x164u) + static_cast<float>(s16_at(game, self + 0x12Au));
    const float upper = func_089E4E3C(game, self);
    const float lower = func_089E55A8(game, self);
    const s32 count = signed_of(func_089E4EC8(game, self));
    const float step = float_at(game, self + 0x144u);
    const u32 flags = word(game, self + 0x150u);
    const float offset = psp_mul(step, float_at(game, self + 0x164u));
    const float used = psp_mul(start, static_cast<float>(count)) + offset;
    float result = psp_mul(upper, step) - used;
    if ((flags & 4u) == 0u) {
        if (!(upper <= lower)) {
            result = psp_mul(upper - lower, float_at(game, self + 0x14Cu));
        } else {
            if (0.0f < result) result = 0.0f;
            if (result + lower < upper) result = upper - lower;
        }
    }
    return result;
}

} // namespace gt::game

GT_DECOMP(0x089E2860u, gt::game::st_089E0DE4::func_089E2860, gt::ReturnKind::Word);
