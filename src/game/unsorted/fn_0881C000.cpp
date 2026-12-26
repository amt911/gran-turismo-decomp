// Functions from 0881C000 on, in address order.
#include "gt/functions/0881.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

// func_0881C240(this, x) -> this: func_0881BBF4(x) -> v; func_08A950D0(&local, 0, car_collection::func_0881AA44(v), 16); func_0881B0D8(v, the
// local object's +0x14); func_08A76ABC(this, &local); the local released.
GT_FUNCTION(0x0881C240u, func_0881C240, Word, (Game &game, u32 self, u32 x)) {
    Frame frame(game, 0x20u);
    const u32 value = func_0881BBF4(game, x);
    const u32 size = func_0881AA44(game, value);
    (void)func_08A950D0(game, frame.at(0u), 0u, size, 16u);
    (void)func_0881B0D8(game, value, word(game, word(game, frame.at(0u)) + 20u));
    (void)func_08A76ABC(game, self, frame.at(0u));
    (void)gt_core_holder_destroy(game, frame.at(0u));
    return self;
}

GT_FUNCTION(0x0881CCE4u, func_0881CCE4, Void, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 object = func_08A5BC20(game, 0x1Cu, 0x4u);
    func_0881CBE8(game, object);
    put(game, frame.at(0u), object);
    func_08A76AB4(game, out, frame.at(0u));
}

GT_FUNCTION(0x0881CD34u, func_0881CD34, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    const u32 block = func_08A5BC20(game, 0x1Cu, 4u);
    func_0881CBE8(game, block);
    put(game, frame.at(0u), block);
    return func_08A76AB4(game, self, frame.at(0u));
}

GT_FUNCTION(0x0881CD84u, func_0881CD84, Word, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 made = frame.at(0u);
    func_0881CCE4(game, made);
    if (out != made) gt_core_holder_reset(game, out, word(game, made));
    return gt_core_holder_destroy(game, made);
}

// 0x0881D2EC (a0 = the destination string slot, a1 = unused here, a2 = the argument count, a3 = the argument array): fewer than 3 arguments return 1. Otherwise 0x0881BD98(frame + 4)
// fills a holder whose object (null: 0x08A5BB7C(0x08C98F48)) gives a handle through 0x0881B068, the holder is released with 0x08A5B9EC, and 0x0881BF5C(handle, count, array,
// frame + 0x10, frame + 8) answers an index; when both of its outputs (frame +0x10, +0x14) are -1 the destination gets 0x08A97A6C(frame, 0) (assigned with 0x08A5BAD8(destination, frame
// word) unless it is the frame itself) and the frame is released; otherwise the two array entries at 4 * index (null: 0x08A5BB7C(0x08C98EFC)) answer their virtual +0x3C (first) and +0x30
// (second) and 0x0881AA10(handle, count, first output, second output, frame + 8 word, +0x3C answer, +0x30 answer) runs. v0 = the last callee's.
GT_FUNCTION(0x0881D2ECu, MCarCollection_setFlg, Word, (Game &game, u32 destination, u32 a1, s32 count, u32 array)) {
    Frame frame(game, 0x40u);
    if (count < 3) return count < 3 ? 1u : 0u;
    const u32 holder = frame.at(0x4u);
    func_0881BD98(game, holder, a1);
    const u32 object = word(game, frame.at(0x4u));
    if (object == 0u) gt_core_null_object_check(game);
    const u32 handle = func_0881B068(game, object);
    gt_core_holder_destroy(game, holder);
    const u32 index = func_0881BF5C(game, handle, static_cast<u32>(count), array, frame.at(0x10u), frame.at(0x8u));
    const u32 first_output = word(game, frame.at(0x10u));
    const u32 second_output = word(game, frame.at(0x14u));
    if (first_output == 0xFFFFFFFFu && second_output == 0xFFFFFFFFu) {
        adhoc_new_bool_object(game, frame.at(0x0u), 0u);
        if (destination != frame.at(0x0u)) gt_core_holder_reset(game, destination, word(game, frame.at(0x0u)));
        return gt_core_holder_destroy(game, frame.at(0x0u));
    }
    const u32 entries = array + (index << 2);
    u32 first = word(game, entries);
    if (first == 0u) gt_core_null_object_check(game);
    call_pointer(game, word(game, word(game, first) + 0x3Cu), {first});
    u32 second = word(game, entries + 0x4u);
    if (second == 0u) gt_core_null_object_check(game);
    call_pointer(game, word(game, word(game, second) + 0x30u), {second});
    return func_0881AA10(game, handle, static_cast<u32>(count), first_output, second_output);
}

// func_0881DCA8(this) — like car_collection::MCarCollection_getMyAllCarCount (0x0881D7F0): a holder made by func_0881BD98 (func_08A5BB7C(message) when null), v = func_0881B068(object),
// released; a local from func_0881DB64(&local, v) assigned to this and released.
GT_FUNCTION(0x0881DCA8u, MCarCollection_getNewlyGainedCars, Void, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x20u);
    (void)func_0881BD98(game, frame.at(4u), a1);
    const u32 object = word(game, frame.at(4u));
    if (object == 0u) (void)gt_core_null_object_check(game);
    const u32 value = func_0881B068(game, object);
    (void)gt_core_holder_destroy(game, frame.at(4u));
    (void)func_0881DB64(game, frame.at(0u), value);
    {
        u32 source = frame.at(0u);
        if (self != source) (void)gt_core_holder_reset(game, self, word(game, source));
        (void)gt_core_holder_destroy(game, source);
    }
}

// Releases two handles built from a0/a3 and a frame slot. With a2 <= 0 it returns at once (v0 unchanged). Otherwise 0x0881BD98
// fills sp+8 (its handle goes through 0x0881B068 and is released; an empty handle reports 0x08C98F48 first); the same is done
// for sp+4 with a3 as the second argument. 0x0881B820 combines the two results, 0x08A85B1C fills sp+0 from it, and sp+0 is
// released (0x08A5BAD8 for a0 when it differs from sp+0 first). v0 is that of the last call.
GT_FUNCTION(0x0881E35Cu, MCarCollection_addFrom, Void, (Game &game, u32 owner, u32 a1, u32 count, u32 arg3)) {
    Frame frame(game, 0x30u);
    if (static_cast<s32>(count) <= 0) return;

    const u32 out = frame.at(0x0u);
    const u32 slot_a = frame.at(0x8u);
    const u32 slot_b = frame.at(0x4u);

    func_0881BD98(game, slot_a, a1);
    const u32 first = word(game, slot_a);
    if (first == 0u) gt_core_null_object_check(game);
    const u32 first_value = func_0881B068(game, first);
    gt_core_holder_destroy(game, slot_a);

    func_0881BD98(game, slot_b, arg3);
    const u32 second = word(game, slot_b);
    if (second == 0u) gt_core_null_object_check(game);
    const u32 second_value = func_0881B068(game, second);
    gt_core_holder_destroy(game, slot_b);

    const u32 combined = func_0881B820(game, first_value, second_value, 0u);
    adhoc_new_integer_object(game, out, combined);
    if (owner != out) gt_core_holder_reset(game, owner, word(game, out));
    gt_core_holder_destroy(game, out);
}

// holder-core getter rows (0x0881ECEC / 0x0881ED80 are MCarCollection::getFavoriteSize / getCarCountFavorite in config/symbol_addrs.txt)
GT_FUNCTION(0x0881ECECu, MCarCollection_getFavoriteSize, Word, (Game &game, u32 out, u32 a1)) {
    Frame frame(game, 0x20u);
    const u32 holder = frame.at(4u), result = frame.at(0u);
    (void)func_0881BD98(game, holder, a1);
    const u32 object = word(game, holder);
    if (object == 0u) (void)gt_core_null_object_check(game);
    func_0881B068(game, object);
    (void)gt_core_holder_destroy(game, holder);
    const u32 value = CarCollection_get_favorite_size(game);
    (void)adhoc_new_integer_object(game, result, value);
    if (out != result) (void)gt_core_holder_reset(game, out, word(game, result));
    return gt_core_holder_destroy(game, result);
}

GT_FUNCTION(0x0881ED80u, MCarCollection_getCarCountFavorite, Word, (Game &game, u32 out, u32 a1)) {
    Frame frame(game, 0x20u);
    const u32 holder = frame.at(4u), result = frame.at(0u);
    (void)func_0881BD98(game, holder, a1);
    const u32 object = word(game, holder);
    if (object == 0u) (void)gt_core_null_object_check(game);
    const u32 core = func_0881B068(game, object);
    (void)gt_core_holder_destroy(game, holder);
    const u32 value = CarCollection_get_car_count_favorite(game, core);
    (void)adhoc_new_integer_object(game, result, value);
    if (out != result) (void)gt_core_holder_reset(game, out, word(game, result));
    return gt_core_holder_destroy(game, result);
}

// 0x0881EF0C (a0 = the output holder, a1 = a source the first callee keeps): 0x0881BD98 builds a handle at sp
// (checked against 0x08C98F48), 0x0881B068 resolves it, 0x0881AA7C reads a value, 0x08A950D0 builds a 0x10-byte
// record at sp+4 from that value, and 0x0881B324 takes the resolved object with the record's word at +0x14. The
// output is released (0x08A5BAD8) when it is not sp+4, then the record (0x08A5B9EC): v0 = that release's answer.
// `lw s0, 0x0(sp)` (tools.sp_loads) is the frame slot the first callee filled, not a register reload: it is the
// `word(rt, handle)` below.
GT_FUNCTION(0x0881EF0Cu, MCarCollection_serializeForTransferring, Word, (Game &game, u32 output, u32 a1)) {
    Frame frame(game, 0x20u);
    const u32 handle = frame.at(0u);
    const u32 record = frame.at(4u);
    func_0881BD98(game, handle, a1);
    const u32 object = word(game, handle);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 resolved = func_0881B068(game, object);
    gt_core_holder_destroy(game, handle);
    const u32 value = func_0881AA7C(game, resolved);
    func_08A950D0(game, record, 0u, value, 0x10u);
    const u32 inner = word(game, record);
    func_0881B324(game, resolved, word(game, inner + 0x14u));
    if (output != record) gt_core_holder_reset(game, output, word(game, record));
    return gt_core_holder_destroy(game, record);
}

// 0x0881F048 (a0 = the destination): a temporary at sp + 4 (0x0881BD98), the object it holds converted by
// 0x0881B068, 0x0881C89C(sp, converted, 0) assigning into *a0 (when it is not sp), then the temporaries destroyed.
GT_FUNCTION(0x0881F048u, MCarCollection_getMyCarCountEachMaker, Word, (Game &game, u32 destination, u32 a1)) {
    Frame frame(game, 0x20u);
    const u32 temporary = frame.at(4u);
    func_0881BD98(game, temporary, a1);
    const u32 object = word(game, temporary);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 converted = func_0881B068(game, object);
    gt_core_holder_destroy(game, temporary);
    func_0881C89C(game, frame.at(0u), converted, 0u);
    if (destination != frame.at(0u)) gt_core_holder_reset(game, destination, word(game, frame.at(0u)));
    return gt_core_holder_destroy(game, frame.at(0u));
}

// Accessor of a two-word attribute of the object held by `source`. With a positive count, asks `holder`'s object (virtual 0x50) for the
// value and stores it at +0x18/+0x1C; otherwise builds a long from those two words and leaves it in `out`.
GT_FUNCTION(0x0881F0D8u, func_0881F0D8, Word, (Game &game, u32 out, u32 source, u32 count, u32 holder)) {
    Frame frame(game, 0x30u);
    if (static_cast<s32>(count) > 0) {
        const u32 handle = frame.at(8u);
        func_0881BD98(game, handle, source);
        const u32 owner = word(game, handle);
        if (owner == 0u) gt_core_null_object_check(game);
        const u32 object = func_0881B068(game, owner);
        gt_core_holder_destroy(game, handle);
        const u32 subject = word(game, holder);
        if (subject == 0u) gt_core_null_object_check(game);
        const GuestResult value = call_virtual(game, subject, 0x50u, {subject});
        put(game, object + 0x18u, value.v0);
        put(game, object + 0x1Cu, value.v1);
        return value.v0;
    }
    const u32 handle = frame.at(4u);
    func_0881BD98(game, handle, source);
    const u32 owner = word(game, handle);
    if (owner == 0u) gt_core_null_object_check(game);
    const u32 object = func_0881B068(game, owner);
    gt_core_holder_destroy(game, handle);
    const u32 result = frame.at(0u);
    adhoc_new_long_object(game, result, 0u, word(game, object + 0x18u), word(game, object + 0x1Cu));
    const u32 appended = word(game, result);
    if (out != result) gt_core_holder_reset(game, out, appended);
    return gt_core_holder_destroy(game, result);
}

// 0x0881F1DC (a0 = the text, a2 = 0 to read and > 0 to write, a3 = a pointer to the holder of the object, field +0x20).
// Written out here rather than through `member_accessor`, which the sibling accessors share: this one's calls pass $a1
// on as the previous callee left it.
GT_FUNCTION(0x0881F1DCu, func_0881F1DC, Word, (Game &game, u32 text, u32 a1, u32 a2, u32 holder)) {
    u32 kept_v1 = 0u;
    Frame frame(game, 0x30u);
    if (static_cast<s32>(a2) > 0) {
        const u32 handle = frame.at(0u) + 8u;
        func_0881BD98(game, handle, a1);
        const u32 owner = word(game, handle);
        if (owner == 0u) gt_core_null_object_check(game);
        const u32 object = func_0881B068(game, owner);
        gt_core_holder_destroy(game, handle);
        const u32 subject = word(game, holder);
        if (subject == 0u) gt_core_null_object_check(game);
        kept_v1 = word(game, subject);
        const u32 value = call_pointer(game, word(game, kept_v1 + 0x3Cu), {subject}).v0;
        put(game, object + 0x20u, value);
        return value;
    }
    const u32 handle = frame.at(0u) + 4u;
    func_0881BD98(game, handle, a1);
    const u32 owner = word(game, handle);
    if (owner == 0u) gt_core_null_object_check(game);
    const u32 object = func_0881B068(game, owner);
    gt_core_holder_destroy(game, handle);
    adhoc_new_integer_object(game, frame.at(0u), word(game, object + 0x20u));
    const u32 appended = word(game, frame.at(0u));
      // the beq's delay slot (lw $a1) runs whether or not the branch is taken
    if (text != frame.at(0u)) gt_core_holder_reset(game, text, appended);
    return gt_core_holder_destroy(game, frame.at(0u));
}

// --- the word-field accessors ---
// 0x0881F2D8: `member_accessor` with field 0x24, written out here because the shape reads a1 across its calls. a1 is
// caller-saved, so every call below that does not set it runs with the previous callee's a1 (`call_keeping_a1` hands it
// back), and the exit's v0 / v1 / f0 are the last callee's. In the read path the `beq`'s delay slot (0881F3A4) loads
// a1 = word(sp) before either outcome, so the fall-through's final 0x08A5B9EC (0881F3B0) sees that word; on the taken
// path 0x08A5BAD8 (0881F3A8) runs in between and the final call sees its a1 instead.
GT_FUNCTION(0x0881F2D8u, func_0881F2D8, Word, (Game &game, u32 text, u32 a1, u32 a2, u32 holder)) {
    u32 kept_v1 = 0u;
    Frame frame(game, 0x30u);
    if (static_cast<s32>(a2) > 0) {
        const u32 handle = frame.at(0u) + 8u;
        func_0881BD98(game, handle, a1);
        const u32 owner = word(game, handle);
        if (owner == 0u) gt_core_null_object_check(game);
        const u32 object = func_0881B068(game, owner);  // s1 = its v0, in the next call's delay slot
        gt_core_holder_destroy(game, handle);
        const u32 subject = word(game, holder);
        // `bnel`: with a subject the delay slot loads v1 = word(subject) and the error call is skipped; with none the
        // error call runs first and v1 is loaded afterwards, from address 0.
        if (subject == 0u) gt_core_null_object_check(game);
        kept_v1 = word(game, subject);
        const u32 value = call_pointer(game, word(game, kept_v1 + 0x3Cu), {subject}).v0;
        put(game, object + 0x24u, value);
        return value;
    }
    const u32 handle = frame.at(0u) + 4u;
    func_0881BD98(game, handle, a1);
    const u32 owner = word(game, handle);
    if (owner == 0u) gt_core_null_object_check(game);
    const u32 object = func_0881B068(game, owner);
    gt_core_holder_destroy(game, handle);
    adhoc_new_integer_object(game, frame.at(0u), word(game, object + 0x24u));
    const u32 appended = word(game, frame.at(0u));
    if (text != frame.at(0u)) gt_core_holder_reset(game, text, appended);  // the delay slot's a1, for the case the beq skips 0x08A5BAD8
    return gt_core_holder_destroy(game, frame.at(0u));
}

// func_0881F8A8(target, key, count, args): with x = args->+0's and y = args->+4's virtual slot 0x30 (0 when count is below 1
// / 2; func_08A5BB7C(0x08C98EFC) first for a null object) and r = func_0881B068(w) for the word w of the value object
// func_0881BD98(temp, key) fills (func_08A5BB7C(0x08C98F48) when 0; destroyed after): func_08A85B1C(temp,
// func_0881F5CC(r, 0, x, y)) builds a value object that goes to target.
GT_FUNCTION(0x0881F8A8u, MCarCollection_getListupCount, Word, (Game &game, u32 target, u32 key, u32 count, u32 args)) {
    Frame frame(game, 0x30u);
    const auto slot = [&](u32 address) {
        const u32 object = word(game, address);
        if (object == 0u) gt_core_null_object_check(game);
        return call_virtual(game, object, 0x30u, {object}).v0;
    };
    const u32 first = signed_of(count) > 0 ? slot(args) : 0u;
    const u32 second = signed_of(count) < 2 ? 0u : slot(args + 4u);
    const u32 source = frame.at(4u);
    func_0881BD98(game, source, key);
    const u32 value = word(game, source);
    if (value == 0u) gt_core_null_object_check(game);
    const u32 found = func_0881B068(game, value);
    gt_core_holder_destroy(game, source);
    const u32 result = func_0881F5CC(game, found, 0u, first, second);
    const u32 temporary = frame.at(0u);
    adhoc_new_integer_object(game, temporary, result);
    {
        if (target != temporary) gt_core_holder_reset(game, target, word(game, temporary));
        return gt_core_holder_destroy(game, temporary);
    }
}

GT_FUNCTION(0x0881FAF8u, func_0881FAF8, Void, (Game &game, u32 a0)) {
    u32 answer_2 = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    answer = a0;
    const u32 next_a0 = a0 << (4);
    put(game, 0x08CE2AD0u, answer);
    {
                                                                                                                        const u32 result = static_cast<u32>(func_08B6461C(game, next_a0));
                                                                                                                        answer_2 = result;
                                                                                                                    }
    put(game, 0x08CE2ACCu, answer_2);
}

// 0x0881FB28 (a0 = index, a1 = source of four words): the four words go to entry `index` of the 16-byte table at
// 0x08CE2ACC, the word from +0xC first; v0 = that word.
GT_FUNCTION(0x0881FB28u, func_0881FB28, Void, (Game &game, u32 a0, u32 source)) {
    const u32 dest = word(game, 0x08CE2ACCu) + (a0 << 4);
    const u32 first = word(game, source);
    const u32 fourth = word(game, source + 0xCu);
    const u32 second = word(game, source + 0x4u);
    const u32 third = word(game, source + 0x8u);
    put(game, dest + 0xCu, fourth);
    put(game, dest, first);
    put(game, dest + 0x4u, second);
    put(game, dest + 0x8u, third);
}

// Compares the floats at +8 of a0 and a1: -1, 0 or 1.
GT_FUNCTION(0x0881FB5Cu, func_0881FB5C, Word, (Game &game, u32 a0, u32 a1)) {
    const float left = float_at(game, a0 + 0x8u);
    const float right = float_at(game, a1 + 0x8u);
    s32 order = 0;
    if (!(left == right)) order = left < right ? -1 : 1;
    return static_cast<u32>(order);
}

// func_0881FC80(): func_08B61FC0(the object at 0x08CE2ACC) when set; both words 0x08CE2ACC and 0x08CE2AD0 cleared.
GT_FUNCTION(0x0881FC80u, func_0881FC80, Void, (Game &game)) {
    const u32 object = word(game, 0x08CE2ACCu);
    {
        Frame frame(game, 0x10u);
        if (object != 0u) (void)func_08B61FC0(game, object);
    }
    put(game, 0x08CE2AD0u, 0u);
    put(game, 0x08CE2ACCu, 0u);
}

} // namespace gt::game
