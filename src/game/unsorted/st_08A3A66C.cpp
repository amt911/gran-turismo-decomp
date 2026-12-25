// Structured rewrites of functions from 08A3A66C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A3A66C {

using namespace gt::game::structured;

namespace {

// Drops one reference to the counted text whose characters start at `text` (the shared empty text is never counted) and frees
// it through `slot` when that was the last one. v0 is the empty text's address when nothing is called.
static void release_text_365(Runtime &rt, AllegrexContext &ctx, u32 text, u32 slot) {
    const u32 header = text - 0xCu;
    give(ctx, 0x08D74FD0u);
    if (header == 0x08D74FD0u) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {header, slot});
}

} // namespace

// When the object at self+0x14 exists: updates self, then starts it with the value at +0x20, ramped over the time at +0x28
// when that is above 0. The result is kept at +0x18.
void func_08A3A66C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 unit = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    if (word(rt, self + 0x14u) == 0u) {
        give(ctx, 0u);
        return;
    }
    call(rt, ctx, 0x08A3A4CCu, {self, unit}, {float_at(rt, self + 0x28u)});
    const float time = float_at(rt, self + 0x28u);
    const u32 target = word(rt, self + 0x14u);
    const u32 field_1C = word(rt, self + 0x1Cu);
    const float value = float_at(rt, self + 0x20u);
    const u32 field_24 = u8_at(rt, self + 0x24u);
    u32 handle;
    if (0.0f < time) {
        handle = call(rt, ctx, 0x08ABC9D0u, {target, unit, field_1C, field_24}, {time, value});
    } else {
        handle = call(rt, ctx, 0x08ABC990u, {target, unit, field_1C, field_24}, {value});
    }
    put(rt, self + 0x18u, handle);
}

// Asks the member at self+0x18 (0x08ABC8B4) for a byte and returns it; 0 when there is no member.
void func_08A3A788(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 member = word(rt, self + 0x18u);
    u32 answer = 0u;
    if (member != 0u) {
        call(rt, ctx, 0x08ABC8B4u, {member, frame.at(0u), 0u, 0u});
        answer = u8_at(rt, frame.at(0u));
    }
    give(ctx, answer);
}

// With a positive count (a2): the object of holder a1 (through 0x08A3A9D0) gets at +0x28 the float that the virtual +0x54
// of the object in holder a3 returns.
void func_08A3AB70(Runtime &rt, AllegrexContext &ctx) {
    const u32 source = argument(ctx, 1);
    const s32 count = signed_of(argument(ctx, 2));
    const u32 value_holder = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    if (count <= 0) return;
    call(rt, ctx, 0x08A3A9D0u, {frame.at(0u), source, static_cast<u32>(count), value_holder});
    const u32 record = word(rt, frame.at(0u));
    if (record == 0u) call(rt, ctx, guest::null_object_check, {0x08CAD544u});
    const u32 object = word(rt, value_holder);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CAD518u});
    const u32 method = word(rt, word(rt, object) + 0x54u);
    give(ctx, method);
    put_float(rt, record + 0x28u, call_float(rt, ctx, method, {object}));
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
}

// Calls 0x08A3A480 on the object of holder a1 with a scale: 3.0, or with a positive a2 the float that the virtual +0x54 of
// the object in holder a3 returns.
void func_08A3AD70(Runtime &rt, AllegrexContext &ctx) {
    const u32 source = argument(ctx, 1);
    const s32 count = signed_of(argument(ctx, 2));
    const u32 value_holder = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    float scale = 3.0f;
    if (count > 0) {
        const u32 object = word(rt, value_holder);
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CAD518u});
        const u32 method = word(rt, word(rt, object) + 0x54u);
        give(ctx, method);
        scale = call_float(rt, ctx, method, {object});
    }
    call(rt, ctx, 0x08A3A9D0u, {frame.at(0u), source});
    const u32 record = word(rt, frame.at(0u));
    if (record == 0u) call(rt, ctx, guest::null_object_check, {0x08CAD544u});
    call(rt, ctx, 0x08A3A480u, {record}, {scale});
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
}

// Destructor: sets the class vtable, runs 0x08A3A6FC, destroys the holders at +0x34 and +0x30 and goes on to 0x08A780B0.
void func_08A3AEA4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CBB9A0u);
        give(ctx, 0x08CBB9A0u);
        call(rt, ctx, 0x08A3A6FCu, {self});
        call(rt, ctx, guest::holder_destroy, {self + 0x34u});
        call(rt, ctx, guest::holder_destroy, {self + 0x30u});
    }
    tail_call(ctx, 0x08A780B0u, {self});
}

// With a positive count (a2): passes to 0x08A3A7C8, on the object of holder a1, the float that the virtual +0x54 of the
// object in holder a3 returns.
void func_08A3B4B4(Runtime &rt, AllegrexContext &ctx) {
    const u32 source = argument(ctx, 1);
    const s32 count = signed_of(argument(ctx, 2));
    const u32 value_holder = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    if (count <= 0) return;
    call(rt, ctx, 0x08A3A9D0u, {frame.at(0u), source, static_cast<u32>(count), value_holder});
    const u32 record = word(rt, frame.at(0u));
    if (record == 0u) call(rt, ctx, guest::null_object_check, {0x08CAD544u});
    const u32 object = word(rt, value_holder);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CAD518u});
    const u32 method = word(rt, word(rt, object) + 0x54u);
    give(ctx, method);
    const float value = call_float(rt, ctx, method, {object});
    call(rt, ctx, 0x08A3A7C8u, {record}, {value});
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
}

// Makes a new 0x40-byte object (0x08A3CB7C constructs it), wraps it in a holder and stores that in holder a0.
void func_08A3D0A4(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 created = frame.at(4u);
    const u32 object = call(rt, ctx, 0x08A5BC20u, {0x40u, 4u});
    call(rt, ctx, 0x08A3CB7Cu, {object});
    put(rt, frame.at(0u), object);
    call(rt, ctx, 0x08A76AB4u, {created, frame.at(0u)});
    if (destination != created) call(rt, ctx, guest::holder_reset, {destination, word(rt, created)});
    call(rt, ctx, guest::holder_destroy, {created});
}

// With a positive count (a1): takes the text that the virtual +0xC of the object in holder a2 returns, hands it to
// 0x08B49814 with the object at 0x08D69524 and releases it.
void func_08A3D588(Runtime &rt, AllegrexContext &ctx) {
    const s32 count = signed_of(argument(ctx, 1));
    const u32 holder = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    if (count <= 0) return;
    const u32 object = word(rt, holder);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CAD7CCu});
    const u32 text = frame.at(4u);
    call_virtual(rt, ctx, object, 0xCu, {text, object});
    call(rt, ctx, 0x08B49814u, {0x08D69524u, word(rt, text)});
    release_text_365(rt, ctx, word(rt, text), frame.at(0u));
}

// With a positive count (a2): calls 0x08B0B154 on the member +0x14 of the object of holder a1 with the results of the
// virtuals +0xDC (argument 0) and +0xD8 of the object in holder a3.
void func_08A3D940(Runtime &rt, AllegrexContext &ctx) {
    const u32 source = argument(ctx, 1);
    const s32 count = signed_of(argument(ctx, 2));
    const u32 value_holder = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    if (count <= 0) return;
    call(rt, ctx, 0x08A3D8B0u, {frame.at(0u), source});
    const u32 record = word(rt, frame.at(0u));
    if (record == 0u) call(rt, ctx, guest::null_object_check, {0x08CAD8CCu});
    const u32 target = word(rt, record + 0x14u);
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
    const u32 first = word(rt, value_holder);
    if (first == 0u) call(rt, ctx, guest::null_object_check, {0x08CAD898u});
    const u32 value_DC = call_virtual(rt, ctx, first, 0xDCu, {first, 0u});
    const u32 second = word(rt, value_holder);
    if (second == 0u) call(rt, ctx, guest::null_object_check, {0x08CAD898u});
    const u32 value_D8 = call_virtual(rt, ctx, second, 0xD8u, {second});
    call(rt, ctx, 0x08B0B154u, {target, value_DC, value_D8});
}

// Constructor (self, a1): builds the base, makes the 0x1C-byte member at +0x14, initialises once the static object at
// 0x08D77178 (guard byte 0x08D77170), stores its address at +0x18 and goes on to 0x08A3D710 with the member and a1.
void func_08A3E7FC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    u32 member;
    {
        GuestFrame frame(ctx, 0x20u);
        call(rt, ctx, 0x08A76ACCu, {self, source});
        put(rt, self, 0x08CD13B0u);
        give(ctx, 0x08CD13B0u);
        const u32 block = call(rt, ctx, 0x08B62344u, {0x1Cu});
        call(rt, ctx, 0x08B0B06Cu, {block});
        put(rt, self + 0x14u, block);
        const s32 guard = s8_at(rt, 0x08D77170u);
        if (guard == 0 && call(rt, ctx, 0x08B6441Cu, {0x08D77170u, 0u}) != 0u) {
            put(rt, 0x08D77178u, 0x08CD1E80u);
            give(ctx, 0x08CD1E80u);
            call(rt, ctx, 0x08B64494u, {0x08D77170u});
        }
        member = word(rt, self + 0x14u);
        put(rt, self + 0x18u, 0x08D77178u);
    }
    tail_call(ctx, 0x08A3D710u, {member, source});
}

// Stores in holder a0 a new integer object made from what 0x08B21410 answers for a1+0x14 and the virtual +0x3C of the
// object in holder a2. Returns a0.
void func_08A3F3CC(Runtime &rt, AllegrexContext &ctx) {
    const u32 result = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const u32 holder = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    const u32 object = word(rt, holder);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CADA48u});
    const u32 key = call_virtual(rt, ctx, object, 0x3Cu, {object});
    const u32 value = call(rt, ctx, 0x08B21410u, {source + 0x14u, key});
    call(rt, ctx, guest::new_integer_object, {frame.at(0u), value});
    call(rt, ctx, 0x08A76ABCu, {result, frame.at(0u)});
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
    give(ctx, result);
}

// Destructor: sets the class vtable, releases the text at +0x108, runs 0x08A780B0 and frees the 0x10C bytes of the object.
void func_08A40080(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 text = word(rt, self + 0x108u);
    put(rt, self, 0x08CD12A0u);
    release_text_365(rt, ctx, text, frame.at(0u));
    call(rt, ctx, 0x08A780B0u, {self});
    call(rt, ctx, 0x08A5BC54u, {self, 0x10Cu, 4u});
}

} // namespace st_08A3A66C
} // namespace gt::game

GT_DECOMP(0x08A3A66Cu, gt::game::st_08A3A66C::func_08A3A66C, gt::ReturnKind::Word);
GT_DECOMP(0x08A3A788u, gt::game::st_08A3A66C::func_08A3A788, gt::ReturnKind::Word);
GT_DECOMP(0x08A3AB70u, gt::game::st_08A3A66C::func_08A3AB70, gt::ReturnKind::Word);
GT_DECOMP(0x08A3AD70u, gt::game::st_08A3A66C::func_08A3AD70, gt::ReturnKind::Word);
GT_DECOMP(0x08A3AEA4u, gt::game::st_08A3A66C::func_08A3AEA4, gt::ReturnKind::Word);
GT_DECOMP(0x08A3B4B4u, gt::game::st_08A3A66C::func_08A3B4B4, gt::ReturnKind::Word);
GT_DECOMP(0x08A3D0A4u, gt::game::st_08A3A66C::func_08A3D0A4, gt::ReturnKind::Word);
GT_DECOMP(0x08A3D588u, gt::game::st_08A3A66C::func_08A3D588, gt::ReturnKind::Word);
GT_DECOMP(0x08A3D940u, gt::game::st_08A3A66C::func_08A3D940, gt::ReturnKind::Word);
GT_DECOMP(0x08A3E7FCu, gt::game::st_08A3A66C::func_08A3E7FC, gt::ReturnKind::Word);
GT_DECOMP(0x08A3F3CCu, gt::game::st_08A3A66C::func_08A3F3CC, gt::ReturnKind::Word);
GT_DECOMP(0x08A40080u, gt::game::st_08A3A66C::func_08A40080, gt::ReturnKind::Word);
