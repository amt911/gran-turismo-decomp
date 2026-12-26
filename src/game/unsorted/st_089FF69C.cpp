// Structured rewrites of functions from 089FF69C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0896.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089FF69C {

using namespace gt::game::structured;

namespace {

// The float that virtual `slot` of the object pointed to by `holder` returns.
static float member_value_081(Runtime &rt, AllegrexContext &ctx, u32 holder, u32 slot) {
    const u32 object = word(rt, holder);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA8B0Cu});
    const u32 table = word(rt, object);
    const u32 method = word(rt, table + slot);
    give_pair(ctx, method, table);
    return call_float(rt, ctx, method, {object});
}

} // namespace

// Stores into the float array at a0 + 0x20, element a1, what virtual slot 0x54 of the object pointed to by a2 returns.
void func_08A03C80(Runtime &rt, AllegrexContext &ctx) {
    const u32 table_base = argument(ctx, 0);
    const u32 offset = argument(ctx, 1) * 4u;
    const u32 holder = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    const u32 object = word(rt, holder);
    const u32 element = table_base + 0x20u + offset;
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA8D38u});
    const u32 table = word(rt, object);
    const u32 method = word(rt, table + 0x54u);
    give_pair(ctx, method, table);
    put_float(rt, element, call_float(rt, ctx, method, {object, offset}));
}

} // namespace st_089FF69C
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_089FF69C;

// Converts the script values at a3 (two or three of them, a2 says how many) into holders, calls virtual `slot` of the target that
// `make_target` builds from a1, then destroys the holders. `class_name` goes to the null check of the target.
static u32 call_setter_081(Game &game, u32 script, u32 count, u32 values, u32 make_target, u32 convert, u32 slot, u32 class_name) {
    Frame frame(game, 0x30u);
    if (count == 2u) {
        const u32 target = frame.at(8u), first = frame.at(4u), second = frame.at(0u);
        low_word_before(game, 2u);
        call_address(game, make_target, {target, script, count, values});
        call_address(game, convert, {first, values});
        call_address(game, convert, {second, values + 4u});
        const u32 object = word(game, target);
        if (object == 0u) gt_core_null_object_check(game);
        const u32 table = word(game, object);
        const u32 method = word(game, table + slot);
        low_word_before(game, table);
        call_address(game, method, {object, 0u, word(game, first), word(game, second)});
        gt_core_holder_destroy(game, second);
        gt_core_holder_destroy(game, first);
        return gt_core_holder_destroy(game, target);
    }
    if (count != 3u) return 3u;
    const u32 target = frame.at(0u), first = frame.at(4u), second = frame.at(8u), third = frame.at(0xCu);
    call_address(game, make_target, {target, script, count, values});
    func_089AB370(game, first, values);
    call_address(game, convert, {second, values + 4u});
    call_address(game, convert, {third, values + 8u});
    const u32 object = word(game, target);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 table = word(game, object);
    const u32 method = word(game, table + slot);
    low_word_before(game, table);
    call_address(game, method, {object, word(game, first), word(game, second), word(game, third)});
    gt_core_holder_destroy(game, third);
    gt_core_holder_destroy(game, second);
    gt_core_holder_destroy(game, first);
    return gt_core_holder_destroy(game, target);
}

// With three or more values at a3: reads an integer and two floats from their objects and passes them, with `flag`, to
// 0x08A01C8C on the target that 0x08A01338 builds from a1.
static void apply_three_values_081(Game &game, u32 script, s32 count, u32 values, u32 flag) {
    Frame frame(game, 0x40u);
    if (count < 3) return;
    u32 object = word(game, values);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 first = call_virtual(game, object, 0x3Cu, {object}).v0;
    const float second = member_value_081(game.rt, game.ctx, values + 4u, 0x54u);
    const float third = member_value_081(game.rt, game.ctx, values + 8u, 0x54u);
    func_08A01338(game, frame.at(0u), script);
    object = word(game, frame.at(0u));
    if (object == 0u) gt_core_null_object_check(game);
    func_08A01C8C(game, object, flag, first, second, third);
    gt_core_holder_destroy(game, frame.at(0u));
}

// Script binding: sets two or three values (a3, count a2) on the object of script a1 through virtual slot 0x1D0.
GT_FUNCTION(0x089FF69Cu, MCompositeActor_replaceChild, Word, (Game &game, u32, u32 script, u32 count, u32 values)) {
    return call_setter_081(game, script, count, values, 0x089FF65Cu, 0x08A0FD80u, 0x1D0u, 0x08CA8A30u);
}

// Script binding: sets one or two values (a3, count a2) on the object of script a1 through virtual slot 0x1CC.
GT_FUNCTION(0x089FF904u, MCompositeActor_appendChild, Word, (Game &game, u32, u32 script, u32 count, u32 values)) {
    Frame frame(game, 0x20u);
    if (count == 1u) {
        const u32 target = frame.at(4u), value = frame.at(0u);
        func_089FF65C(game, target, script);
        func_08A0FD80(game, value, values);
        const u32 object = word(game, target);
        if (object == 0u) gt_core_null_object_check(game);
        call_virtual(game, object, 0x1CCu, {object, 0u, word(game, value)});
        gt_core_holder_destroy(game, value);
        return gt_core_holder_destroy(game, target);
    }
    if (count != 2u) return 2u;
    const u32 target = frame.at(0u), first = frame.at(4u), second = frame.at(8u);
    func_089FF65C(game, target, script);
    func_089AB370(game, first, values);
    func_08A0FD80(game, second, values + 4u);
    const u32 object = word(game, target);
    if (object == 0u) gt_core_null_object_check(game);
    call_virtual(game, object, 0x1CCu, {object, word(game, first), word(game, second)});
    gt_core_holder_destroy(game, second);
    gt_core_holder_destroy(game, first);
    return gt_core_holder_destroy(game, target);
}

// Script binding: sets two or three values (a3, count a2) on the object of script a1 through virtual slot 0x1C4.
GT_FUNCTION(0x089FFA1Cu, MCompositeActor_insertChild, Word, (Game &game, u32, u32 script, u32 count, u32 values)) {
    return call_setter_081(game, script, count, values, 0x089FF65Cu, 0x08A0FD80u, 0x1C4u, 0x08CA8A30u);
}

// Script binding: when a2 > 0, passes the value at a3 to 0x08A003F8 on the object of script a1.
GT_FUNCTION(0x08A014DCu, MComposite_movetoLast, Void, (Game &game, u32, u32 script, s32 count, u32 values)) {
    Frame frame(game, 0x20u);
    if (count <= 0) return;
    const u32 target = frame.at(0u), value = frame.at(4u);
    func_08A01338(game, target, script);
    func_08969244(game, value, values);
    const u32 object = word(game, target);
    if (object == 0u) gt_core_null_object_check(game);
    func_08A003F8(game, object, word(game, value));
    gt_core_holder_destroy(game, value);
    gt_core_holder_destroy(game, target);
}

// Script binding: sets two or three values (a3, count a2) on the object of script a1 through virtual slot 0x230.
GT_FUNCTION(0x08A01780u, MComposite_insertChild, Word, (Game &game, u32, u32 script, u32 count, u32 values)) {
    return call_setter_081(game, script, count, values, 0x08A01338u, 0x08969244u, 0x230u, 0x08CA8B14u);
}

// Script binding: with three or more values (a3, count a2) calls 0x08A01C8C with flag 0 on the object of script a1.
GT_FUNCTION(0x08A01EE8u, MComposite_arrangeRowAuto, Void, (Game &game, u32, u32 script, s32 count, u32 values)) {
    apply_three_values_081(game, script, count, values, 0u);
}

// Script binding: with three or more values (a3, count a2) calls 0x08A01C8C with flag 1 on the object of script a1.
GT_FUNCTION(0x08A01FFCu, MComposite_arrangeColAuto, Void, (Game &game, u32, u32 script, s32 count, u32 values)) {
    apply_three_values_081(game, script, count, values, 1u);
}

// Stores into the string at a0 the text that 0x08A76AAC makes from the value of the object of script a1.
GT_FUNCTION(0x08A0255Cu, func_08A0255C, Word, (Game &game, u32 string, u32 a1)) {
    Frame frame(game, 0x30u);
    const u32 target = frame.at(8u), text = frame.at(4u), value = frame.at(0u);
    func_08A01338(game, target, a1);
    const u32 object = word(game, target);
    if (object == 0u) gt_core_null_object_check(game);
    put(game, value, func_08A00B0C(game, object));
    func_08A76AAC(game, text, value);
    if (string != text) gt_core_holder_reset(game, string, word(game, text));
    gt_core_holder_destroy(game, text);
    return gt_core_holder_destroy(game, target);
}

// Assigns the string a1 points to (length at text - 0xC) to the one at a0 + 0x104, then calls 0x08A02110(a0, 1). An equal
// string is skipped if it is empty or the word at a0 + 0x108 is set; an empty new string releases the old block instead.
GT_FUNCTION(0x08A0268Cu, func_08A0268C, Word, (Game &game, u32 self, u32 source, u32, u32, u32, u32, u32, u32)) {
    const u32 string = self + 0x104u;
    Frame frame(game, 0x30u);
    const u32 incoming = word(game, source);
    const u32 current = word(game, string);
    const u32 incoming_length = word(game, incoming - 0xCu);
    put(game, frame.at(8u), incoming_length);
    const u32 current_length = word(game, current - 0xCu);
    const u32 shorter = current_length < incoming_length ? frame.at(0xCu) : frame.at(8u);
    put(game, frame.at(0xCu), current_length);
    const u32 difference = gt_libc_memcmp(game, incoming, current, word(game, shorter));
    if (difference == 0u && incoming_length == current_length) {
        if (word(game, current - 0xCu) == 0u) {
            return 0u;
        }
        const u32 field_108 = word(game, self + 0x108u);
        if (field_108 != 0u) {
            return field_108;
        }
    }
    const u32 length = word(game, incoming - 0xCu);
    if (length != 0u) {
        func_08B855E0(game, string, source);
    } else {
        const u32 empty_block = 0x08D74FD0u;
        const u32 previous = frame.at(4u);
        put(game, previous, empty_block + 0xCu);
        func_08BEEF60(game, previous, string);
        const u32 text = word(game, previous);
        const u32 block = text - 0xCu;
        if (block != empty_block && signed_of(func_08B60804(game, text - 4u, 0xFFFFFFFFu)) <= 0) {
            func_08B8542C(game, block);
        }
    }
    return func_08A02110(game, self, 1u);
}

} // namespace gt::game

GT_DECOMP(0x08A03C80u, gt::game::st_089FF69C::func_08A03C80, gt::ReturnKind::Word);
