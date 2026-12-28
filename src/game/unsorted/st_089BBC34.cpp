// Structured rewrites of functions from 089BBC34 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/089B.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Command handler (a0 = destination holder, a1 = source for 0x089BB3A8, a2 = mode, a3 = object). Mode 0 copies into the destination
// the holder that 0x08A76AAC builds from the owner's word at +0x4C; mode 1 hands two 0x089BB3A8 results to 0x089BA420. Else returns 1.
GT_FUNCTION(0x089BBC34u, func_089BBC34, Word, (Game &game, u32 destination, u32 source, u32 mode, u32 object)) {
    Frame frame(game, 0x30u);
    if (mode == 0u) {
        func_089BB3A8(game, frame.at(8u), source);
        const Ptr<Object_089BBC34_owner> owner = word(game, frame.at(8u));
        if (owner == 0u) gt_core_null_object_check(game);
        const u32 field_4c = owner->f4C;
        put(game, frame.at(0xCu), field_4c);
        func_08A76AAC(game, frame.at(0x10u), frame.at(0xCu));
        const u32 built = word(game, frame.at(0x10u));
        if (destination != frame.at(0x10u)) gt_core_holder_reset(game, destination, built);
        gt_core_holder_destroy(game, frame.at(0x10u));
        return gt_core_holder_destroy(game, frame.at(8u));
    }
    if (mode != 1u) return 1u;
    func_089BB3A8(game, frame.at(4u), source);
    const Ptr<Object_089BA420> target = word(game, frame.at(4u));
    if (target == 0u) gt_core_null_object_check(game);
    func_089BB3A8(game, frame.at(0u), object);
    const Ptr<Object_089BA420_1> value = word(game, frame.at(0u));
    func_089BA420(game, target, value);
    gt_core_holder_destroy(game, frame.at(0u));
    return gt_core_holder_destroy(game, frame.at(4u));
}

// When a2 is 1: takes the object 0x089BB3A8 gives for a1, asks the record at *a3 (virtual +0x5C) for a value and passes it to
// 0x089BD694 on that object. Any other a2 returns 1.
GT_FUNCTION(0x089BD844u, MNode_unloadExternalNode, Word, (Game &game, u32, u32 source, u32 mode, Ptr<Object_089BD844_3> record_ref)) {
    Frame frame(game, 0x20u);
    if (mode != 1u) return 1u;
    func_089BB3A8(game, frame.at(4u), source);
    const Ptr<Object_089BD694> object = word(game, frame.at(4u));
    if (object == 0u) gt_core_null_object_check(game);
    const u32 record = record_ref->f0;
    if (record == 0u) gt_core_null_object_check(game);
    call_virtual(game, record, 0x5Cu, {frame.at(0u), record});
    func_089BD694(game, object, frame.at(0u));
    func_08A69D68(game, frame.at(0u));
    return gt_core_holder_destroy(game, frame.at(4u));
}

// Looks up the key (a2) for the object (a0) into the holder at a1. The key in D_08CF6F10 builds the holder directly; otherwise
// the lookups are tried in turn until *a1 is set, the last one being virtual +0x10C of the object's member at +0x3C.
GT_FUNCTION(0x089BDD18u, func_089BDD18, Word, (Game &game, Ptr<Object_089B3448> self, Ptr<Object_089BD8EC_1> out, Ptr<u32> key)) {
    u32 result = 0u;
    Frame frame(game, 0x30u);
    const u32 special_key = word(game, 0x08CF6F10u);
    if (*key == special_key) {
        const Ptr<Object_089B3448> built = func_089BAB0C(game, self);
        put(game, frame.at(0u), built);
        func_08A7C0E0(game, frame.at(4u), frame.at(0u));
        func_08A7B544(game, frame.at(8u), key, frame.at(4u));
        const u32 copied = word(game, frame.at(8u));
        if (out != frame.at(8u)) gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), copied);
        gt_core_holder_destroy(game, frame.at(8u));
        return gt_core_holder_destroy(game, frame.at(4u));
    }
    const u32 hook = self->f5C;
    if (hook != 0u) {
        func_089BD8EC(game, pointer_cast<Object_08968668>(self), out, key);
        const u32 found = out->f0;
        result = found;
        if (found != 0u) return result;
        func_08A7D708(game, self, out, key);
    } else {
        func_08A7D708(game, self, out, key);
    }
    const u32 found = out->f0;
    result = found;
    if (found != 0u) return result;
    const Ptr<Object_089B3448> member = self->f3C;
    if (member == 0u) return result;
    const u32 field_4 = member->f4;
    if (field_4 == 0u) return field_4;
    call_virtual(game, member, 0x10Cu, {member, out, key});
    return func_08A7BEBC(game, pointer_cast<Object_08808D54>(self), key, out);
}

// When a2 is 1: takes the object 0x089BB3A8 gives for a1, asks the record at *a3 (virtual +0x5C) for a value and passes it with a
// fresh 0x08A5D438 holder to 0x089BD8EC. Any other a2 returns 1.
GT_FUNCTION(0x089BDE34u, MNode_loadExternalNode, Word, (Game &game, u32, u32 source, u32 mode, Ptr<Object_089BDE34_3> record_ref)) {
    Frame frame(game, 0x30u);
    if (mode != 1u) return 1u;
    func_08A5D438(game, frame.at(8u));
    func_089BB3A8(game, frame.at(4u), source);
    const Ptr<Object_08968668> object = word(game, frame.at(4u));
    if (object == 0u) gt_core_null_object_check(game);
    const u32 record = record_ref->f0;
    if (record == 0u) gt_core_null_object_check(game);
    call_virtual(game, record, 0x5Cu, {frame.at(0u), record});
    func_089BD8EC(game, object, frame.at(8u), frame.at(0u));
    func_08A69D68(game, frame.at(0u));
    gt_core_holder_destroy(game, frame.at(4u));
    return gt_core_holder_destroy(game, frame.at(8u));
}

// Fits the object's picture (scale at +0x234 and +0x22C) into the screen: writes the x, y, width and height floats to a1, a2,
// a3 and t0. A 0x780 wide screen at least 0x438 high uses a fixed placement; otherwise the picture is scaled and centred.
GT_FUNCTION(0x089BEA78u, func_089BEA78, Void, (Game &game, Ptr<Object_089BE884> object, Ptr<float> out_x, Ptr<float> out_y, Ptr<float> out_width, Ptr<float> out_height)) {
    Frame frame(game, 0x40u);
    const u32 display = object->f22C.f30.f8;
    put(game, frame.at(0u), 0u);
    put(game, frame.at(4u), 0u);
    if (display == 0u) gt_core_null_object_check(game);
    call_virtual(game, display, 0x74u, {display, frame.at(0u), frame.at(4u)});
    func_0896A35C(game, pointer_cast<Object_08965BE0>(object), 0u, 0u, frame.at(8u), frame.at(0xCu));
    const float x_scale = static_cast<float>(signed_of(object->f22C.f4.f0[1u]));
    const float y_scale = static_cast<float>(signed_of(func_08A197F0(game, address_of(object->f22C))));
    const u32 width = word(game, frame.at(0u));
    if (width == 0x780u) {
        const bool low_screen = s32_at(game, frame.at(4u)) < 0x438;
        if (!low_screen) {
            const float height = y_scale * 1088.0f / 1080.0f;
            *out_y = 0.0f;
            *out_x = 0.0f;
            *out_width = x_scale;
            *out_height = height;
            return;
        }
    }
    const float screen_height = float_at(game, frame.at(0xCu));
    const float screen_width = float_at(game, frame.at(8u));
    const float by_height = screen_height / y_scale;
    const float by_width = screen_width / x_scale;
    const float ratio = by_height < by_width ? by_height : by_width;
    const float height = psp_mul(ratio, y_scale);
    *out_width = psp_mul(ratio, x_scale);
    *out_height = height;
    *out_x = (screen_width - *out_width) * 0.5f;
    *out_y = (screen_height - *out_height) * 0.5f;
}

// When a2 > 0: passes the float that virtual +0x54 of the object at *a3 returns to 0x089BF5D0 on the object 0x089BEE4C gives for a1.
GT_FUNCTION(0x089BF634u, MMovieFace_setAudioFadeOut, Void, (Game &game, u32, u32 source, s32 count, Ptr<Object_089BF634_3> object_ref)) {
    Frame frame(game, 0x20u);
    if (count <= 0) return;
    func_089BEE4C(game, frame.at(0u), source);
    const Ptr<Object_089BF5D0> owner = word(game, frame.at(0u));
    if (owner == 0u) gt_core_null_object_check(game);
    const Ptr<Object_089BF634_object> object = object_ref->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 method = object->f0->f54;
    low_word_before(game, method);
    const float value = call_pointer(game, method, {object}).f0;
    func_089BF5D0(game, owner, value);
    gt_core_holder_destroy(game, frame.at(0u));
}

// Under the lock at a0 + 0x2B0, stores a1 and a2 at +8 and +0xC of the block at a0 + 0x22C.
GT_FUNCTION(0x089BF6C0u, func_089BF6C0, Void, (Game &game, Ptr<Object_089BF6C0> self, u32 first_value, u32 second_value)) {
    const u32 lock = self + 0x2B0u;
    const Ptr<Object_089BF6C0_block> block = address_of(self->f22C);
    {
        Frame frame(game, 0x20u);
        gt_libc_page_heap_heap_lock(game, lock);
        block->fC = second_value;
        block->f8 = first_value;
    }
    gt_libc_page_heap_heap_unlock(game, lock);
}

// When a2 > 0: passes what virtual +0x40 of the object at *a3 returns to 0x089BF71C on the object 0x089BEE4C gives for a1.
GT_FUNCTION(0x089BF78Cu, MMovieFace_setVideoRange, Void, (Game &game, u32, u32 source, s32 count, Ptr<Object_089BF78C_3> object_ref)) {
    Frame frame(game, 0x20u);
    if (count <= 0) return;
    func_089BEE4C(game, frame.at(0u), source);
    const Ptr<Object_089BF71C> owner = word(game, frame.at(0u));
    if (owner == 0u) gt_core_null_object_check(game);
    const u32 object = object_ref->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 value = call_virtual(game, object, 0x40u, {object}).v0;
    func_089BF71C(game, owner, value);
    gt_core_holder_destroy(game, frame.at(0u));
}

// When a2 > 0: builds a value from a3 (0x08A94DA0) and passes it to 0x089BF818 on the object 0x089BEE4C gives for a1.
GT_FUNCTION(0x089BF86Cu, MMovieFace_setKey, Void, (Game &game, u32, u32 source, s32 count, u32 extra)) {
    Frame frame(game, 0x20u);
    if (count <= 0) return;
    func_08A94DA0(game, frame.at(4u), extra);
    func_089BEE4C(game, frame.at(0u), source);
    const Ptr<Object_089BF818> object = word(game, frame.at(0u));
    if (object == 0u) gt_core_null_object_check(game);
    func_089BF818(game, object, frame.at(4u));
    gt_core_holder_destroy(game, frame.at(0u));
    gt_core_holder_destroy(game, frame.at(4u));
}

// When a2 > 0: builds a holder from a3 (0x08A85940) and passes what 0x08A855E8 reads from it to 0x089BEA14 on the object
// 0x089BEE4C gives for a1.
GT_FUNCTION(0x089BFA78u, MMovieFace_setAudioIndex, Void, (Game &game, u32, u32 source, s32 count, u32 extra)) {
    Frame frame(game, 0x20u);
    if (count <= 0) return;
    func_08A85940(game, frame.at(4u), extra);
    func_089BEE4C(game, frame.at(0u), source);
    const Ptr<Object_089BEA14> object = word(game, frame.at(0u));
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_0881B068> held = word(game, frame.at(4u));
    if (held == 0u) gt_core_null_object_check(game);
    const u32 value = func_08A855E8(game, held);
    func_089BEA14(game, object, value);
    gt_core_holder_destroy(game, frame.at(0u));
    gt_core_holder_destroy(game, frame.at(4u));
}

// When a2 > 0: takes the objects 0x089BEE4C gives for a1 and a3, and passes what 0x089BF170 returns for the second one to
// 0x089BFC50 on the first.
GT_FUNCTION(0x089BFCA8u, MMovieFace_refOther, Void, (Game &game, u32, u32 first_source, s32 count, u32 second_source)) {
    Frame frame(game, 0x20u);
    if (count <= 0) return;
    func_089BEE4C(game, frame.at(0u), first_source);
    func_089BEE4C(game, frame.at(4u), second_source);
    const u32 first = word(game, frame.at(0u));
    if (first == 0u) gt_core_null_object_check(game);
    const Ptr<Object_089BF170> second = word(game, frame.at(4u));
    if (second == 0u) gt_core_null_object_check(game);
    const Ptr<Object_089BFC50_1> value = func_089BF170(game, second);
    func_089BFC50(game, first, value);
    gt_core_holder_destroy(game, frame.at(4u));
    gt_core_holder_destroy(game, frame.at(0u));
}

} // namespace gt::game
