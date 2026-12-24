// Structured rewrites of functions from 088E1C04 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088E1C04 {

using namespace gt::game::structured;

// Forwards to the virtual at +0x18 of the object the holder a0 points at, with a1 masked to a byte.
void func_088E43A8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, argument(ctx, 0));
    const u32 table = word(rt, object);
    const u32 target = word(rt, table + 0x18u);
    give(ctx, target);
    tail_call(ctx, target, {object, argument(ctx, 1) & 0xFFu});
}

// Calls the virtual +0x1C of the object at *a0 with (object, a1), then tail-calls the virtual +0x1C of the helper at
// a0+4 (if any) with (helper, a1, a2); v0 is the helper (zero when absent).
void func_088E43D0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    const Saved saved(rt, ctx, frame, {{18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}, {31u, 0xCu}});
    const u32 object = word(rt, self);
    (void)call_virtual(rt, ctx, object, 0x1Cu, {object, first});
    const u32 helper = word(rt, self + 4u);
    if (helper == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 helper_table = word(rt, helper);
    const u32 target = word(rt, helper_table + 0x1Cu);
    give(ctx, helper_table);
    tail_call(ctx, target, {helper, first, second});
}

// Forwards to the virtual at +0x20 of the object the holder a0 points at (a1 untouched).
void func_088E444C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, argument(ctx, 0));
    const u32 table = word(rt, object);
    const u32 target = word(rt, table + 0x20u);
    give(ctx, target);
    tail_call(ctx, target, {object});
}

// Forwards to the virtual at +0x7C of the object the holder a0 points at with (object, a1, 0, 0, 0, -1).
void func_088E46BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, argument(ctx, 0));
    const u32 table = word(rt, object);
    const u32 target = word(rt, table + 0x7Cu);
    give(ctx, table);
    tail_call(ctx, target, {object, argument(ctx, 1), 0u, 0u, 0u, 0xFFFFFFFFu});
}

// Forwards to the virtual at +0x80 of the object the holder a0 points at.
void func_088E46DC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, argument(ctx, 0));
    const u32 table = word(rt, object);
    const u32 target = word(rt, table + 0x80u);
    give(ctx, table);
    tail_call(ctx, target, {object});
}

// Forwards to the virtual at +0x88 of the object the holder a0 points at.
void func_088E4704(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, argument(ctx, 0));
    const u32 table = word(rt, object);
    const u32 target = word(rt, table + 0x88u);
    give(ctx, table);
    tail_call(ctx, target, {object});
}

// True when the virtual +0x38 of the object the holder a0 points at answers non-zero and the object's bytes +0x525 and
// +0x526 are both non-zero.
void func_088E4AA8(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const Saved saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    const u32 object = word(rt, holder);
    const u32 answer = call_virtual(rt, ctx, object, 0x38u, {object});
    u32 result = 0u;
    if (answer != 0u) {
        const u32 current = word(rt, holder);
        if (u8_at(rt, current + 0x525u) != 0u && u8_at(rt, current + 0x526u) != 0u) result = 1u;
    }
    give(ctx, result);
}

// Stores a1..t1 into the words +0xB0..+0xC0 of the object the holder a0 points at (re-reading the pointer per store);
// v0 is the object pointer.
void func_088E4B08(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = argument(ctx, 0);
    put(rt, word(rt, holder) + 0xB0u, argument(ctx, 1));
    put(rt, word(rt, holder) + 0xB4u, argument(ctx, 2));
    put(rt, word(rt, holder) + 0xB8u, argument(ctx, 3));
    put(rt, word(rt, holder) + 0xBCu, argument(ctx, 4));
    const u32 object = word(rt, holder);
    put(rt, object + 0xC0u, argument(ctx, 5));
    give(ctx, object);
}

// Under the lock at owner+0x1C8, copies the record at owner+0x178 (halfwords at +0/+2, words at +8/+0xC, sixteen words
// from +0x10) to a1, a2, a3 and t0; v0 = (word(a1) + 1) != 0.
void func_088E4DFC(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = argument(ctx, 0);
    const u32 first_out = argument(ctx, 1);
    const u32 pair_out = argument(ctx, 2);
    const u32 half_out = argument(ctx, 3);
    const u32 words_out = argument(ctx, 4);
    GuestFrame frame(ctx, 0x20u);
    const u32 object = word(rt, holder);
    (void)call(rt, ctx, guest::heap_lock, {object + 0x1C8u});
    const u32 record = object + 0x178u;
    put(rt, first_out, s16_at(rt, record));
    const u32 pair_low = word(rt, record + 8u);
    const u32 pair_high = word(rt, record + 0xCu);
    put(rt, pair_out, pair_low);
    put(rt, pair_out + 4u, pair_high);
    put(rt, half_out, s16_at(rt, record + 2u));
    u32 last_word = 0u;
    for (u32 index = 0; index != 0x10u; ++index) {
        last_word = word(rt, record + 0x10u + index * 4u);
        put(rt, words_out + index * 4u, last_word);
    }
    give(ctx, last_word);
    (void)call(rt, ctx, guest::heap_unlock, {word(rt, holder) + 0x1C8u});
    give(ctx, (word(rt, first_out) + 1u) != 0u ? 1u : 0u);
}

} // namespace st_088E1C04
} // namespace gt::game

GT_DECOMP(0x088E43A8u, gt::game::st_088E1C04::func_088E43A8, gt::ReturnKind::Word);
GT_DECOMP(0x088E43D0u, gt::game::st_088E1C04::func_088E43D0, gt::ReturnKind::Word);
GT_DECOMP(0x088E444Cu, gt::game::st_088E1C04::func_088E444C, gt::ReturnKind::Word);
GT_DECOMP(0x088E46BCu, gt::game::st_088E1C04::func_088E46BC, gt::ReturnKind::Word);
GT_DECOMP(0x088E46DCu, gt::game::st_088E1C04::func_088E46DC, gt::ReturnKind::Word);
GT_DECOMP(0x088E4704u, gt::game::st_088E1C04::func_088E4704, gt::ReturnKind::Word);
GT_DECOMP(0x088E4AA8u, gt::game::st_088E1C04::func_088E4AA8, gt::ReturnKind::Word);
GT_DECOMP(0x088E4B08u, gt::game::st_088E1C04::func_088E4B08, gt::ReturnKind::Word);
GT_DECOMP(0x088E4DFCu, gt::game::st_088E1C04::func_088E4DFC, gt::ReturnKind::Word);
