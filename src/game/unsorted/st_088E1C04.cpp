// Structured rewrites of functions from 088E1C04 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/088E.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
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

} // namespace st_088E1C04
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_088E1C04;

// Calls the virtual +0x1C of the object at *a0 with (object, a1), then tail-calls the virtual +0x1C of the helper at
// a0+4 (if any) with (helper, a1, a2); v0 is the helper (zero when absent).
GT_FUNCTION(0x088E43D0u, func_088E43D0, Void, (Game &game, u32 self, u32 first, u32 second)) {
    Frame frame(game, 0x10u);
    const Saved saved(game.rt, game.ctx, frame, {{18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}, {31u, 0xCu}});
    const u32 object = word(game, self);
    call_virtual(game, object, 0x1Cu, {object, first});
    const u32 helper = word(game, self + 4u);
    if (helper == 0u) {
        return;
    }
    const u32 helper_table = word(game, helper);
    const u32 target = word(game, helper_table + 0x1Cu);
    frame.close();
    call_address(game, target, {helper, first, second});
}

// Forwards to the virtual at +0x20 of the object the holder a0 points at (a1 untouched).
GT_FUNCTION(0x088E444Cu, func_088E444C, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0);
    const u32 table = word(game, object);
    const u32 target = word(game, table + 0x20u);
    return call_pointer(game, target, {object}).v0;
}

// Forwards to the virtual at +0x7C of the object the holder a0 points at with (object, a1, 0, 0, 0, -1).
GT_FUNCTION(0x088E46BCu, func_088E46BC, Void, (Game &game, u32 a0, u32 a1)) {
    const u32 object = word(game, a0);
    const u32 table = word(game, object);
    const u32 target = word(game, table + 0x7Cu);
    call_address(game, target, {object, a1, 0u, 0u, 0u, 0xFFFFFFFFu});
}

// Forwards to the virtual at +0x80 of the object the holder a0 points at.
GT_FUNCTION(0x088E46DCu, func_088E46DC, Word, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3, u32 a4)) {
    const u32 object = word(game, a0);
    const u32 table = word(game, object);
    const u32 target = word(game, table + 0x80u);
    low_word_before(game, table);
    return call_address(game, target, {object, a1, a2, a3, a4}).v0;
}

// Forwards to the virtual at +0x88 of the object the holder a0 points at.
GT_FUNCTION(0x088E4704u, func_088E4704, Void, (Game &game, u32 a0, u32 a1)) {
    const u32 object = word(game, a0);
    const u32 table = word(game, object);
    const u32 target = word(game, table + 0x88u);
    call_address(game, target, {object, a1});
}

// True when the virtual +0x38 of the object the holder a0 points at answers non-zero and the object's bytes +0x525 and
// +0x526 are both non-zero.
GT_FUNCTION(0x088E4AA8u, func_088E4AA8, Word, (Game &game, u32 holder)) {
    Frame frame(game, 0x10u);
    const Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    const u32 object = word(game, holder);
    const u32 answer = call_virtual(game, object, 0x38u, {object}).v0;
    u32 result = 0u;
    if (answer != 0u) {
        const u32 current = word(game, holder);
        if (u8_at(game, current + 0x525u) != 0u && u8_at(game, current + 0x526u) != 0u) result = 1u;
    }
    return result;
}

// Stores a1..t1 into the words +0xB0..+0xC0 of the object the holder a0 points at (re-reading the pointer per store);
// v0 is the object pointer.
GT_FUNCTION(0x088E4B08u, func_088E4B08, Void, (Game &game, u32 holder, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5)) {
    put(game, word(game, holder) + 0xB0u, a1);
    put(game, word(game, holder) + 0xB4u, a2);
    put(game, word(game, holder) + 0xB8u, a3);
    put(game, word(game, holder) + 0xBCu, a4);
    const u32 object = word(game, holder);
    put(game, object + 0xC0u, a5);
}

// Under the lock at owner+0x1C8, copies the record at owner+0x178 (halfwords at +0/+2, words at +8/+0xC, sixteen words
// from +0x10) to a1, a2, a3 and t0; v0 = (word(a1) + 1) != 0.
GT_FUNCTION(0x088E4DFCu, func_088E4DFC, Void, (Game &game, u32 holder, u32 first_out, u32 pair_out, u32 half_out, u32 words_out)) {
    Frame frame(game, 0x20u);
    const u32 object = word(game, holder);
    gt_libc_page_heap_heap_lock(game, object + 0x1C8u);
    const u32 record = object + 0x178u;
    put(game, first_out, s16_at(game, record));
    const u32 pair_low = word(game, record + 8u);
    const u32 pair_high = word(game, record + 0xCu);
    put(game, pair_out, pair_low);
    put(game, pair_out + 4u, pair_high);
    put(game, half_out, s16_at(game, record + 2u));
    u32 last_word = 0u;
    for (u32 index = 0; index != 0x10u; ++index) {
        last_word = word(game, record + 0x10u + index * 4u);
        put(game, words_out + index * 4u, last_word);
    }
    gt_libc_page_heap_heap_unlock(game, word(game, holder) + 0x1C8u);
}

} // namespace gt::game

GT_DECOMP(0x088E43A8u, gt::game::st_088E1C04::func_088E43A8, gt::ReturnKind::Word);
