// Structured rewrites of functions from 089BBC34 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089BBC34 {

using namespace gt::game::structured;

// Command handler (a0 = destination holder, a1 = source for 0x089BB3A8, a2 = mode, a3 = object). Mode 0 copies into the destination
// the holder that 0x08A76AAC builds from the owner's word at +0x4C; mode 1 hands two 0x089BB3A8 results to 0x089BA420. Else returns 1.
void func_089BBC34(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const u32 mode = argument(ctx, 2);
    const u32 object = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    if (mode == 0u) {
        call(rt, ctx, 0x089BB3A8u, {frame.at(8u), source});
        const u32 owner = word(rt, frame.at(8u));
        if (owner == 0u) call(rt, ctx, guest::null_object_check, {0x08CA5CB0u});
        const u32 field_4c = word(rt, owner + 0x4Cu);
        put(rt, frame.at(0xCu), field_4c);
        give(ctx, field_4c);
        call(rt, ctx, 0x08A76AACu, {frame.at(0x10u), frame.at(0xCu)});
        const u32 built = word(rt, frame.at(0x10u));
        if (destination != frame.at(0x10u)) call(rt, ctx, guest::holder_reset, {destination, built});
        call(rt, ctx, guest::holder_destroy, {frame.at(0x10u)});
        call(rt, ctx, guest::holder_destroy, {frame.at(8u)});
        return;
    }
    give(ctx, 1u);
    if (mode != 1u) return;
    call(rt, ctx, 0x089BB3A8u, {frame.at(4u), source});
    const u32 target = word(rt, frame.at(4u));
    if (target == 0u) call(rt, ctx, guest::null_object_check, {0x08CA5CB0u});
    call(rt, ctx, 0x089BB3A8u, {frame.at(0u), object});
    const u32 value = word(rt, frame.at(0u));
    call(rt, ctx, 0x089BA420u, {target, value});
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
    call(rt, ctx, guest::holder_destroy, {frame.at(4u)});
}

// When a2 is 1: takes the object 0x089BB3A8 gives for a1, asks the record at *a3 (virtual +0x5C) for a value and passes it to
// 0x089BD694 on that object. Any other a2 returns 1.
void func_089BD844(Runtime &rt, AllegrexContext &ctx) {
    const u32 source = argument(ctx, 1);
    const u32 mode = argument(ctx, 2);
    const u32 record_ref = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    give(ctx, 1u);
    if (mode != 1u) return;
    call(rt, ctx, 0x089BB3A8u, {frame.at(4u), source});
    const u32 object = word(rt, frame.at(4u));
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA5CB0u});
    const u32 record = word(rt, record_ref);
    if (record == 0u) call(rt, ctx, guest::null_object_check, {0x08CA5CA8u});
    call_virtual(rt, ctx, record, 0x5Cu, {frame.at(0u), record});
    call(rt, ctx, 0x089BD694u, {object, frame.at(0u)});
    call(rt, ctx, 0x08A69D68u, {frame.at(0u)});
    call(rt, ctx, guest::holder_destroy, {frame.at(4u)});
}

// Looks up the key (a2) for the object (a0) into the holder at a1. The key in D_08CF6F10 builds the holder directly; otherwise
// the lookups are tried in turn until *a1 is set, the last one being virtual +0x10C of the object's member at +0x3C.
void func_089BDD18(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 out = argument(ctx, 1);
    const u32 key = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    const u32 special_key = word(rt, 0x08CF6F10u);
    if (word(rt, key) == special_key) {
        give(ctx, 0x08CF0000u);
        const u32 built = call(rt, ctx, 0x089BAB0Cu, {self, out, key, special_key});
        put(rt, frame.at(0u), built);
        call(rt, ctx, 0x08A7C0E0u, {frame.at(4u), frame.at(0u)});
        call(rt, ctx, 0x08A7B544u, {frame.at(8u), key, frame.at(4u)});
        const u32 copied = word(rt, frame.at(8u));
        if (out != frame.at(8u)) call(rt, ctx, guest::holder_reset, {out, copied});
        call(rt, ctx, guest::holder_destroy, {frame.at(8u)});
        call(rt, ctx, guest::holder_destroy, {frame.at(4u)});
        return;
    }
    const u32 hook = word(rt, self + 0x5Cu);
    give(ctx, hook);
    if (hook != 0u) {
        call(rt, ctx, 0x089BD8ECu, {self, out, key, special_key});
        const u32 found = word(rt, out);
        give(ctx, found);
        if (found != 0u) return;
        call(rt, ctx, 0x08A7D708u, {self, out, key});
    } else {
        call(rt, ctx, 0x08A7D708u, {self, out, key, special_key});
    }
    const u32 found = word(rt, out);
    give(ctx, found);
    if (found != 0u) return;
    const u32 member = word(rt, self + 0x3Cu);
    if (member == 0u) return;
    const u32 field_4 = word(rt, member + 4u);
    give(ctx, field_4);
    if (field_4 == 0u) return;
    call_virtual(rt, ctx, member, 0x10Cu, {member, out, key});
    call(rt, ctx, 0x08A7BEBCu, {self, key, out});
}

// When a2 is 1: takes the object 0x089BB3A8 gives for a1, asks the record at *a3 (virtual +0x5C) for a value and passes it with a
// fresh 0x08A5D438 holder to 0x089BD8EC. Any other a2 returns 1.
void func_089BDE34(Runtime &rt, AllegrexContext &ctx) {
    const u32 source = argument(ctx, 1);
    const u32 mode = argument(ctx, 2);
    const u32 record_ref = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    give(ctx, 1u);
    if (mode != 1u) return;
    call(rt, ctx, 0x08A5D438u, {frame.at(8u)});
    call(rt, ctx, 0x089BB3A8u, {frame.at(4u), source});
    const u32 object = word(rt, frame.at(4u));
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA5CB0u});
    const u32 record = word(rt, record_ref);
    if (record == 0u) call(rt, ctx, guest::null_object_check, {0x08CA5CA8u});
    call_virtual(rt, ctx, record, 0x5Cu, {frame.at(0u), record});
    call(rt, ctx, 0x089BD8ECu, {object, frame.at(8u), frame.at(0u)});
    call(rt, ctx, 0x08A69D68u, {frame.at(0u)});
    call(rt, ctx, guest::holder_destroy, {frame.at(4u)});
    call(rt, ctx, guest::holder_destroy, {frame.at(8u)});
}

// Fits the object's picture (scale at +0x234 and +0x22C) into the screen: writes the x, y, width and height floats to a1, a2,
// a3 and t0. A 0x780 wide screen at least 0x438 high uses a fixed placement; otherwise the picture is scaled and centred.
void func_089BEA78(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 out_x = argument(ctx, 1);
    const u32 out_y = argument(ctx, 2);
    const u32 out_width = argument(ctx, 3);
    const u32 out_height = argument(ctx, 4);
    GuestFrame frame(ctx, 0x40u);
    const u32 display = word(rt, object + 0x264u);
    put(rt, frame.at(0u), 0u);
    put(rt, frame.at(4u), 0u);
    if (display == 0u) call(rt, ctx, guest::null_object_check, {0x08CA5EA4u});
    call_virtual(rt, ctx, display, 0x74u, {display, frame.at(0u), frame.at(4u)});
    call(rt, ctx, 0x0896A35Cu, {object, 0u, 0u, frame.at(8u), frame.at(0xCu)});
    const float x_scale = static_cast<float>(s32_at(rt, object + 0x234u));
    const float y_scale = static_cast<float>(signed_of(call(rt, ctx, 0x08A197F0u, {object + 0x22Cu})));
    const u32 width = word(rt, frame.at(0u));
    give(ctx, 0x780u);
    if (width == 0x780u) {
        const bool low_screen = s32_at(rt, frame.at(4u)) < 0x438;
        give(ctx, low_screen ? 1u : 0u);
        if (!low_screen) {
            const float height = y_scale * 1088.0f / 1080.0f;
            put(rt, out_y, 0u);
            put(rt, out_x, 0u);
            put_float(rt, out_width, x_scale);
            put_float(rt, out_height, height);
            return;
        }
    }
    const float screen_height = float_at(rt, frame.at(0xCu));
    const float screen_width = float_at(rt, frame.at(8u));
    const float by_height = screen_height / y_scale;
    const float by_width = screen_width / x_scale;
    const float ratio = by_height < by_width ? by_height : by_width;
    const float height = psp_mul(ratio, y_scale);
    put_float(rt, out_width, psp_mul(ratio, x_scale));
    put_float(rt, out_height, height);
    put_float(rt, out_x, (screen_width - float_at(rt, out_width)) * 0.5f);
    put_float(rt, out_y, (screen_height - float_at(rt, out_height)) * 0.5f);
}

// When a2 > 0: passes the float that virtual +0x54 of the object at *a3 returns to 0x089BF5D0 on the object 0x089BEE4C gives for a1.
void func_089BF634(Runtime &rt, AllegrexContext &ctx) {
    const u32 source = argument(ctx, 1);
    const s32 count = signed_of(argument(ctx, 2));
    const u32 object_ref = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    if (count <= 0) return;
    call(rt, ctx, 0x089BEE4Cu, {frame.at(0u), source});
    const u32 owner = word(rt, frame.at(0u));
    if (owner == 0u) call(rt, ctx, guest::null_object_check, {0x08CA5EB4u});
    const u32 object = word(rt, object_ref);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA5E6Cu});
    const u32 method = word(rt, word(rt, object) + 0x54u);
    give(ctx, method);
    const float value = call_float(rt, ctx, method, {object});
    call(rt, ctx, 0x089BF5D0u, {owner}, {value});
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
}

// Under the lock at a0 + 0x2B0, stores a1 and a2 at +8 and +0xC of the block at a0 + 0x22C.
void func_089BF6C0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 first_value = argument(ctx, 1);
    const u32 second_value = argument(ctx, 2);
    const u32 lock = self + 0x2B0u;
    const u32 block = self + 0x22Cu;
    {
        GuestFrame frame(ctx, 0x20u);
        call(rt, ctx, guest::heap_lock, {lock});
        put(rt, block + 0xCu, second_value);
        put(rt, block + 8u, first_value);
    }
    tail_call(ctx, guest::heap_unlock, {lock});
}

// Under the lock at a0 + 0x2B0, calls virtual +0x78 of the display object at a0 + 0x264 with a1.
void func_089BF71C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    const u32 lock = self + 0x2B0u;
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, guest::heap_lock, {lock});
        const u32 display = word(rt, self + 0x264u);
        if (display == 0u) call(rt, ctx, guest::null_object_check, {0x08CA5EA4u});
        call_virtual(rt, ctx, display, 0x78u, {display, value});
    }
    tail_call(ctx, guest::heap_unlock, {lock});
}

// When a2 > 0: passes what virtual +0x40 of the object at *a3 returns to 0x089BF71C on the object 0x089BEE4C gives for a1.
void func_089BF78C(Runtime &rt, AllegrexContext &ctx) {
    const u32 source = argument(ctx, 1);
    const s32 count = signed_of(argument(ctx, 2));
    const u32 object_ref = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    if (count <= 0) return;
    call(rt, ctx, 0x089BEE4Cu, {frame.at(0u), source});
    const u32 owner = word(rt, frame.at(0u));
    if (owner == 0u) call(rt, ctx, guest::null_object_check, {0x08CA5EB4u});
    const u32 object = word(rt, object_ref);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA5E6Cu});
    const u32 value = call_virtual(rt, ctx, object, 0x40u, {object});
    call(rt, ctx, 0x089BF71Cu, {owner, value});
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
}

// When a2 > 0: builds a value from a3 (0x08A94DA0) and passes it to 0x089BF818 on the object 0x089BEE4C gives for a1.
void func_089BF86C(Runtime &rt, AllegrexContext &ctx) {
    const u32 source = argument(ctx, 1);
    const s32 count = signed_of(argument(ctx, 2));
    const u32 extra = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    if (count <= 0) return;
    call(rt, ctx, 0x08A94DA0u, {frame.at(4u), extra});
    call(rt, ctx, 0x089BEE4Cu, {frame.at(0u), source});
    const u32 object = word(rt, frame.at(0u));
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA5EB4u});
    call(rt, ctx, 0x089BF818u, {object, frame.at(4u)});
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
    call(rt, ctx, guest::holder_destroy, {frame.at(4u)});
}

// When a2 > 0: builds a holder from a3 (0x08A85940) and passes what 0x08A855E8 reads from it to 0x089BEA14 on the object
// 0x089BEE4C gives for a1.
void func_089BFA78(Runtime &rt, AllegrexContext &ctx) {
    const u32 source = argument(ctx, 1);
    const s32 count = signed_of(argument(ctx, 2));
    const u32 extra = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    if (count <= 0) return;
    call(rt, ctx, 0x08A85940u, {frame.at(4u), extra});
    call(rt, ctx, 0x089BEE4Cu, {frame.at(0u), source});
    const u32 object = word(rt, frame.at(0u));
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA5EB4u});
    const u32 held = word(rt, frame.at(4u));
    if (held == 0u) call(rt, ctx, guest::null_object_check, {0x08CA5EACu});
    const u32 value = call(rt, ctx, 0x08A855E8u, {held});
    call(rt, ctx, 0x089BEA14u, {object, value});
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
    call(rt, ctx, guest::holder_destroy, {frame.at(4u)});
}

// When a2 > 0: takes the objects 0x089BEE4C gives for a1 and a3, and passes what 0x089BF170 returns for the second one to
// 0x089BFC50 on the first.
void func_089BFCA8(Runtime &rt, AllegrexContext &ctx) {
    const u32 first_source = argument(ctx, 1);
    const s32 count = signed_of(argument(ctx, 2));
    const u32 second_source = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    if (count <= 0) return;
    call(rt, ctx, 0x089BEE4Cu, {frame.at(0u), first_source});
    call(rt, ctx, 0x089BEE4Cu, {frame.at(4u), second_source});
    const u32 first = word(rt, frame.at(0u));
    if (first == 0u) call(rt, ctx, guest::null_object_check, {0x08CA5EB4u});
    const u32 second = word(rt, frame.at(4u));
    if (second == 0u) call(rt, ctx, guest::null_object_check, {0x08CA5EB4u});
    const u32 value = call(rt, ctx, 0x089BF170u, {second});
    call(rt, ctx, 0x089BFC50u, {first, value});
    call(rt, ctx, guest::holder_destroy, {frame.at(4u)});
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
}

} // namespace st_089BBC34
} // namespace gt::game

GT_DECOMP(0x089BBC34u, gt::game::st_089BBC34::func_089BBC34, gt::ReturnKind::Word);
GT_DECOMP(0x089BD844u, gt::game::st_089BBC34::func_089BD844, gt::ReturnKind::Word);
GT_DECOMP(0x089BDD18u, gt::game::st_089BBC34::func_089BDD18, gt::ReturnKind::Word);
GT_DECOMP(0x089BDE34u, gt::game::st_089BBC34::func_089BDE34, gt::ReturnKind::Word);
GT_DECOMP(0x089BEA78u, gt::game::st_089BBC34::func_089BEA78, gt::ReturnKind::Word);
GT_DECOMP(0x089BF634u, gt::game::st_089BBC34::func_089BF634, gt::ReturnKind::Word);
GT_DECOMP(0x089BF6C0u, gt::game::st_089BBC34::func_089BF6C0, gt::ReturnKind::Word);
GT_DECOMP(0x089BF71Cu, gt::game::st_089BBC34::func_089BF71C, gt::ReturnKind::Word);
GT_DECOMP(0x089BF78Cu, gt::game::st_089BBC34::func_089BF78C, gt::ReturnKind::Word);
GT_DECOMP(0x089BF86Cu, gt::game::st_089BBC34::func_089BF86C, gt::ReturnKind::Word);
GT_DECOMP(0x089BFA78u, gt::game::st_089BBC34::func_089BFA78, gt::ReturnKind::Word);
GT_DECOMP(0x089BFCA8u, gt::game::st_089BBC34::func_089BFCA8, gt::ReturnKind::Word);
