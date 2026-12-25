// Structured rewrites of functions from 089E0DE4 on, in address order (each was a register-style body before; same address, same behaviour).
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

// Lets `source` (virtual +8) fill a parser record on the stack whose output is a float, and stores that float at self+0x1E4.
static void read_float_into_1E4_075(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 table = word(rt, source);
    put(rt, frame.at(0xCu), 0x08D74FDCu);  // the empty string
    put(rt, frame.at(0x10u), 0xFFFFFFFFu);
    put(rt, frame.at(0x14u), frame.at(4u));  // where the float goes
    put(rt, frame.at(8u), 0x08CCD9F0u);
    call_pointer(rt, ctx, word(rt, table + 8u), {source, frame.at(8u), table});
    const u32 text = word(rt, frame.at(0xCu));
    put(rt, frame.at(8u), 0x08CCD990u);
    give(ctx, 0x08CCD990u);
    release_string_075(rt, ctx, text, frame.at(0u));
    put(rt, self + 0x1E4u, word(rt, frame.at(4u)));
}

} // namespace

// (self, object, flag): with the flag set, runs object's virtual +0x108 on self+0x130 and continues in 0x089E0768 with
// (self, object, flag, 0, 1, 0.0, 0.0); without it, tail call to 0x08A07CE0 with the arguments unchanged.
void func_089E0DE4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 object = argument(ctx, 1);
    const u32 flag = argument(ctx, 2);
    if (flag == 0u) {
        tail_call(ctx, 0x08A07CE0u, {self, object, flag});
        return;
    }
    {
        GuestFrame frame(ctx, 0x10u);
        call_virtual(rt, ctx, object, 0x108u, {object, self + 0x130u, flag});
    }
    call(rt, ctx, 0x089E0768u, {self, object, flag, 0u, 1u}, {0.0f, 0.0f});
}

// (self, out_x, out_y): writes the two halfwords at +0x12 / +0x14 of what 0x089E0570 returns for self as floats into the
// non-null outputs; with nothing returned, 0x0896A35C fills them.
void func_089E0F48(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 out_x = argument(ctx, 1);
    const u32 out_y = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x089E0570u, {frame.at(0u), self});
    const u32 reference = word(rt, frame.at(0u));
    if (reference == 0u) {
        call(rt, ctx, 0x0896A35Cu, {self, 0u, 0u, out_x, out_y});
    } else {
        give(ctx, reference);
        if (out_x != 0u) put_float(rt, out_x, static_cast<float>(s16_at(rt, reference + 0x12u)));
        if (out_y != 0u) {
            const s32 y = s16_at(rt, reference + 0x14u);
            give(ctx, static_cast<u32>(y));
            put_float(rt, out_y, static_cast<float>(y));
        }
    }
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
}

// (self, a, b): under the lock 0x08CF55FC, builds an object from (a, b) with 0x089C4DE0, keeps it in the holder at
// self+0x20C and sets the flag at self+0x224.
void func_089E1C08(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    call(rt, ctx, guest::heap_lock, {0x08CF55FCu});
    call(rt, ctx, 0x089C4DE0u, {frame.at(0u), first, second});
    const u32 destination = self + 0x20Cu;
    if (destination != frame.at(0u)) call(rt, ctx, guest::holder_reset, {destination, word(rt, frame.at(0u))});
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
    put(rt, self + 0x224u, 1u);
    give(ctx, 1u);
    call(rt, ctx, guest::heap_unlock, {0x08CF55FCu});
}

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

// Property accessor (object, argument, mode, value): mode 0 stores into the holder `object` what 0x089DFA30 gives for the
// instance of `argument`; mode 1 converts *value to a string (virtual +0xC) and hands it to 0x089E2F88. Others return 1.
void func_089E30BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const u32 mode = argument(ctx, 2);
    const u32 value = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    if (mode != 0u && mode != 1u) {
        give(ctx, 1u);
        return;
    }
    const u32 holder = frame.at(0xCu);
    call(rt, ctx, 0x089E1104u, {holder, source});
    const u32 instance = word(rt, holder);
    if (instance == 0u) call(rt, ctx, guest::null_object_check, {0x08CA77A4u});
    if (mode == 0u) {
        const u32 result = call(rt, ctx, 0x089DFA30u, {instance});
        const u32 pending = frame.at(8u);
        call(rt, ctx, 0x08A6D2D4u, {pending, result});
        if (object != pending) call(rt, ctx, guest::holder_reset, {object, word(rt, pending)});
        call(rt, ctx, guest::holder_destroy, {pending});
    } else {
        const u32 entry = word(rt, value);
        if (entry == 0u) call(rt, ctx, guest::null_object_check, {0x08CA7770u});
        const u32 table = word(rt, entry);
        const u32 text_slot = frame.at(4u);
        call_pointer(rt, ctx, word(rt, table + 0xCu), {text_slot, entry});
        call(rt, ctx, 0x089E2F88u, {instance, text_slot});
        give(ctx, 0x08D74FD0u);
        release_string_075(rt, ctx, word(rt, text_slot), frame.at(0u));
    }
    call(rt, ctx, guest::holder_destroy, {holder});
}

// Property accessor (object, argument, mode, value): mode 0 stores into the holder `object` what 0x089DFA38 gives for the
// instance of `argument`; mode 1 converts *value to a string (virtual +0xC) and hands it to 0x089E3478. Others return 1.
void func_089E35AC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const u32 mode = argument(ctx, 2);
    const u32 value = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    if (mode != 0u && mode != 1u) {
        give(ctx, 1u);
        return;
    }
    const u32 holder = frame.at(0xCu);
    call(rt, ctx, 0x089E1104u, {holder, source});
    const u32 instance = word(rt, holder);
    if (instance == 0u) call(rt, ctx, guest::null_object_check, {0x08CA77A4u});
    if (mode == 0u) {
        const u32 result = call(rt, ctx, 0x089DFA38u, {instance});
        const u32 pending = frame.at(8u);
        call(rt, ctx, 0x08A6D2D4u, {pending, result});
        if (object != pending) call(rt, ctx, guest::holder_reset, {object, word(rt, pending)});
        call(rt, ctx, guest::holder_destroy, {pending});
    } else {
        const u32 entry = word(rt, value);
        if (entry == 0u) call(rt, ctx, guest::null_object_check, {0x08CA7770u});
        const u32 table = word(rt, entry);
        const u32 text_slot = frame.at(4u);
        call_pointer(rt, ctx, word(rt, table + 0xCu), {text_slot, entry});
        call(rt, ctx, 0x089E3478u, {instance, text_slot});
        give(ctx, 0x08D74FD0u);
        release_string_075(rt, ctx, word(rt, text_slot), frame.at(0u));
    }
    call(rt, ctx, guest::holder_destroy, {holder});
}

// (self, source): reads a float from `source` into self+0x1E4.
void func_089E4558(Runtime &rt, AllegrexContext &ctx) {
    read_float_into_1E4_075(rt, ctx);
}

// (self, source): reads a float from `source` into self+0x1E4 (same code as 0x089E4558).
void func_089E4854(Runtime &rt, AllegrexContext &ctx) {
    read_float_into_1E4_075(rt, ctx);
}

// Float computed for `self` from the limits of 0x089E4E3C / 0x089E55A8, the count of 0x089E4EC8 (negative: 0) and its
// fields; unless bit 2 of +0x150 is set, the result is adjusted against those limits.
void func_089E55E4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    if (signed_of(call(rt, ctx, 0x089E4EC8u, {self})) < 0) {
        give_float(ctx, 0.0f);
        return;
    }
    const float start = float_at(rt, self + 0x164u) + static_cast<float>(s16_at(rt, self + 0x12Au));
    const float upper = call_float(rt, ctx, 0x089E4E3Cu, {self});
    const float lower = call_float(rt, ctx, 0x089E55A8u, {self});
    const s32 count = signed_of(call(rt, ctx, 0x089E4EC8u, {self}));
    const float step = float_at(rt, self + 0x144u);
    const u32 flags = word(rt, self + 0x150u);
    const float offset = psp_mul(step, float_at(rt, self + 0x164u));
    const float used = psp_mul(start, static_cast<float>(count)) + offset;
    float result = psp_mul(upper, step) - used;
    if ((flags & 4u) == 0u) {
        if (!(upper <= lower)) {
            result = psp_mul(upper - lower, float_at(rt, self + 0x14Cu));
        } else {
            if (0.0f < result) result = 0.0f;
            if (result + lower < upper) result = upper - lower;
        }
    }
    give_float(ctx, result);
}

} // namespace st_089E0DE4
} // namespace gt::game

GT_DECOMP(0x089E0DE4u, gt::game::st_089E0DE4::func_089E0DE4, gt::ReturnKind::Word);
GT_DECOMP(0x089E0F48u, gt::game::st_089E0DE4::func_089E0F48, gt::ReturnKind::Word);
GT_DECOMP(0x089E1C08u, gt::game::st_089E0DE4::func_089E1C08, gt::ReturnKind::Word);
GT_DECOMP(0x089E2860u, gt::game::st_089E0DE4::func_089E2860, gt::ReturnKind::Word);
GT_DECOMP(0x089E30BCu, gt::game::st_089E0DE4::func_089E30BC, gt::ReturnKind::Word);
GT_DECOMP(0x089E35ACu, gt::game::st_089E0DE4::func_089E35AC, gt::ReturnKind::Word);
GT_DECOMP(0x089E4558u, gt::game::st_089E0DE4::func_089E4558, gt::ReturnKind::Word);
GT_DECOMP(0x089E4854u, gt::game::st_089E0DE4::func_089E4854, gt::ReturnKind::Word);
GT_DECOMP(0x089E55E4u, gt::game::st_089E0DE4::func_089E55E4, gt::ReturnKind::Float);
