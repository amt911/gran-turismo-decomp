// Structured rewrites of functions from 08A3F258 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A3F258 {

using namespace gt::game::structured;

// With a positive count (a1), takes the object from the holder a2 (0x08A5BB7C checks it for null with 0x08CADA48), asks its
// virtual +0x3C and tail-calls 0x08B21404 with the answer. Otherwise nothing happens and v0 is unchanged.
void func_08A3F258(Runtime &rt, AllegrexContext &ctx) {
    if (signed_of(argument(ctx, 1)) > 0) {
        const u32 holder = argument(ctx, 2);
        const u32 object = word(rt, holder);
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CADA48u});
        const u32 result = call_virtual(rt, ctx, object, 0x3Cu, {object});
        tail_call(ctx, 0x08B21404u, {result});
    }
}

// Cast to the class 0x08A3F1AC: resets the holder `out` (a0) to the shared empty holder (0x08CF6ED8) and tail-calls the cast
// with the source holder `source` (a1).
void func_08A3F684(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08A76AB4u, {out, 0x08CF6ED8u});
    tail_call(ctx, 0x08A3F1ACu, {out, source});
}

// Cast to the class 0x08A3F320: resets the holder `out` (a0) to the shared empty holder (0x08CF6ED8) and tail-calls the cast
// with the source holder `source` (a1).
void func_08A3F76C(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08A76AB4u, {out, 0x08CF6ED8u});
    tail_call(ctx, 0x08A3F320u, {out, source});
}

// (owner, list, value): inserts `value` into the list at list + 0x2C (0x08C1B954); when the returned end is the list's own
// sentinel (list + 0x30) it reports 0x08CF6ED8 with 0x08A40C14, otherwise the element at end + 0x14 with 0x08A40C24. Returns owner.
void func_08A40FB0(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    const u32 list = argument(ctx, 1);
    const u32 value = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    const u32 end = call(rt, ctx, 0x08C1B954u, {list + 0x2Cu, value});
    if (end == list + 0x30u) {
        call(rt, ctx, 0x08A40C14u, {owner, 0x08CF6ED8u});
    } else {
        call(rt, ctx, 0x08A40C24u, {owner, end + 0x14u});
    }
    give(ctx, owner);
}

// (owner, list, value): inserts `value` into the list at list + 0x14 (0x08C1BB98); when the returned end is the list's own
// sentinel (list + 0x18) it reports 0x08CF6ED8 with 0x08A40C34, otherwise the element at end + 0x14 with 0x08A40C44. Returns owner.
void func_08A4101C(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    const u32 list = argument(ctx, 1);
    const u32 value = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    const u32 end = call(rt, ctx, 0x08C1BB98u, {list + 0x14u, value});
    if (end == list + 0x18u) {
        call(rt, ctx, 0x08A40C34u, {owner, 0x08CF6ED8u});
    } else {
        call(rt, ctx, 0x08A40C44u, {owner, end + 0x14u});
    }
    give(ctx, owner);
}

// (object, source): fills the holder on the frame with 0x08A4101C(object, source) (the list element is at object + 0x18) and
// reports it to 0x08A40C14 (empty, 0x08CF6ED8) or 0x08A41258 (the object at frame.at(0)) with a zero third argument; destroys
// the holder and returns object.
void func_08A41348(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const u32 holder = frame.at(0u);
    call(rt, ctx, 0x08A4101Cu, {holder, source});
    const u32 result = word(rt, holder);
    if (result == 0u) {
        call(rt, ctx, 0x08A40C14u, {object, 0x08CF6ED8u, 0u});
    } else {
        call(rt, ctx, 0x08A41258u, {object, result, 0u});
    }
    call(rt, ctx, guest::holder_destroy, {holder});
    give(ctx, object);
}

// Constructor body: runs 0x08A76ACC(self), installs the vtable 0x08CB88A8 and sets up two empty list headers at self + 0x14
// and self + 0x2C (each with its sentinel at +4 and its end at +0x10, pointing at self + 0x18 / self + 0x30) plus the shared
// sentinel 0x08D74FDC at self + 0x44. Leaves 0x08D74FDC in v0.
void func_08A43180(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 first_list = self + 0x14u;
    const u32 first_sentinel = self + 0x18u;
    const u32 second_list = self + 0x2Cu;
    const u32 second_sentinel = self + 0x30u;
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08A76ACCu, {self});
    put(rt, self, 0x08CB88A8u);
    put(rt, first_list + 0x14u, 0u);
    put(rt, first_list + 0x10u, first_sentinel);
    put(rt, first_list + 4u, 0u);
    put(rt, first_list + 8u, 0u);
    put(rt, first_list + 0xCu, first_sentinel);
    put(rt, second_list + 0x10u, second_sentinel);
    put(rt, second_list + 4u, 0u);
    put(rt, second_list + 0x14u, 0u);
    put(rt, second_list + 8u, 0u);
    put(rt, second_list + 0xCu, second_sentinel);
    put(rt, self + 0x44u, 0x08D74FDCu);
    give(ctx, 0x08D74FDCu);
}

// Script native (out, argc, args): with a positive argc (a1), asks 0x08A44CCC for the factory in the holder at frame.at(4)
// (0x08CADD64), takes the name (virtual +0xDC) and length (virtual +0xD8) of args[0] (0x08CADD5C), builds a name with the
// factory's +0xE0 (the level is virtual +0x3C of args[1] when argc >= 2, else 0x3039), formats it into a buffer (0x08B2A3B0,
// 0x08B2B5E0, 0x08B2A7EC) and, when that succeeds, stores the text made by 0x08A44D9C in `out` and destroys the temporaries.
void func_08A43F60(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const s32 argc = signed_of(argument(ctx, 1));
    const u32 args = argument(ctx, 2);
    GuestFrame frame(ctx, 0x40u);
    if (argc <= 0) return;
    const u32 factory_holder = frame.at(4u);
    const u32 text_holder = frame.at(0u);
    call(rt, ctx, 0x08A44CCCu, {factory_holder});
    const u32 factory = word(rt, factory_holder);
    if (factory == 0u) call(rt, ctx, guest::null_object_check, {0x08CADD64u});
    const u32 factory_table = word(rt, factory);
    const u32 create = word(rt, factory_table + 0xE0u);
    u32 object = word(rt, args);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CADD5Cu});
    const u32 name = call_virtual(rt, ctx, object, 0xDCu, {object, 0u});
    object = word(rt, args);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CADD5Cu});
    const u32 length = call_virtual(rt, ctx, object, 0xD8u, {object});
    call(rt, ctx, create, {factory, 0u, name, length});
    u32 current = word(rt, factory_holder);
    const u32 previous = current;
    if (current == 0u) {
        call(rt, ctx, guest::null_object_check, {0x08CADD64u});
        current = word(rt, factory_holder);
    }
    const u32 data = word(rt, previous + 0x14u);
    if (current == 0u) call(rt, ctx, guest::null_object_check, {0x08CADD64u});
    const u32 size = word(rt, current + 0x18u);
    const u32 bound = call(rt, ctx, 0x08B2A3B0u, {size});
    const u32 buffer = call(rt, ctx, 0x08B2B5E0u, {bound});
    u32 level = 0x3039u;
    if (argc >= 2) {
        const u32 second = word(rt, args + 4u);
        if (second == 0u) call(rt, ctx, guest::null_object_check, {0x08CADD5Cu});
        level = call_virtual(rt, ctx, second, 0x3Cu, {second});
    }
    if (call(rt, ctx, 0x08B2A7ECu, {buffer, bound, data, size, level}) != 0u) {
        call(rt, ctx, 0x08A44D9Cu, {text_holder, buffer, bound, 1u});
        const u32 built = word(rt, text_holder);
        if (out != text_holder) call(rt, ctx, guest::holder_reset, {out, built});
        call(rt, ctx, guest::holder_destroy, {text_holder});
    }
    call(rt, ctx, guest::holder_destroy, {factory_holder});
}

// Destructor helper: when the byte flag at self + 0x1C is set, frees the member at self + 0x14 (guest::free) and clears that
// pointer, the flag and the word at self + 0x18. v0 is the flag byte as read.
void func_08A4455C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 flag = u8_at(rt, self + 0x1Cu);
    give(ctx, flag);
    if (flag != 0u) {
        const u32 member = word(rt, self + 0x14u);
        put(rt, self + 0x14u, 0u);
        call(rt, ctx, guest::free, {member});
        put8(rt, self + 0x1Cu, 0u);
        put(rt, self + 0x18u, 0u);
    }
}

// With a positive count (a1), takes the object in the holder a2 (0x08A5BB7C checks it with 0x08CAED38), asks its virtual
// +0x3C and tail-calls 0x08B49858(0x08D69524, answer). Otherwise v0 is unchanged.
void func_08A4A2EC(Runtime &rt, AllegrexContext &ctx) {
    if (signed_of(argument(ctx, 1)) > 0) {
        const u32 holder = argument(ctx, 2);
        const u32 object = word(rt, holder);
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CAED38u});
        const u32 result = call_virtual(rt, ctx, object, 0x3Cu, {object});
        tail_call(ctx, 0x08B49858u, {0x08D69524u, result});
    }
}

} // namespace st_08A3F258
} // namespace gt::game

GT_DECOMP(0x08A3F258u, gt::game::st_08A3F258::func_08A3F258, gt::ReturnKind::Word);
GT_DECOMP(0x08A3F684u, gt::game::st_08A3F258::func_08A3F684, gt::ReturnKind::Void);
GT_DECOMP(0x08A3F76Cu, gt::game::st_08A3F258::func_08A3F76C, gt::ReturnKind::Void);
GT_DECOMP(0x08A40FB0u, gt::game::st_08A3F258::func_08A40FB0, gt::ReturnKind::Word);
GT_DECOMP(0x08A4101Cu, gt::game::st_08A3F258::func_08A4101C, gt::ReturnKind::Word);
GT_DECOMP(0x08A41348u, gt::game::st_08A3F258::func_08A41348, gt::ReturnKind::Word);
GT_DECOMP(0x08A43180u, gt::game::st_08A3F258::func_08A43180, gt::ReturnKind::Word);
GT_DECOMP(0x08A43F60u, gt::game::st_08A3F258::func_08A43F60, gt::ReturnKind::Void);
GT_DECOMP(0x08A4455Cu, gt::game::st_08A3F258::func_08A4455C, gt::ReturnKind::Word);
GT_DECOMP(0x08A4A2ECu, gt::game::st_08A3F258::func_08A4A2EC, gt::ReturnKind::Word);
