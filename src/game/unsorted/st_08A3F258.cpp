// Structured rewrites of functions from 08A3F258 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08A3.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Cast to the class 0x08A3F1AC: resets the holder `out` (a0) to the shared empty holder (0x08CF6ED8) and tail-calls the cast
// with the source holder `source` (a1).
GT_FUNCTION(0x08A3F684u, func_08A3F684, Void, (Game &game, u32 out, u32 source)) {
    Frame frame(game, 0x10u);
    func_08A76AB4(game, out, 0x08CF6ED8u);
    frame.close();
    func_08A3F1AC(game, out, source);
}

// Cast to the class 0x08A3F320: resets the holder `out` (a0) to the shared empty holder (0x08CF6ED8) and tail-calls the cast
// with the source holder `source` (a1).
GT_FUNCTION(0x08A3F76Cu, func_08A3F76C, Void, (Game &game, u32 out, u32 source)) {
    Frame frame(game, 0x10u);
    func_08A76AB4(game, out, 0x08CF6ED8u);
    frame.close();
    func_08A3F320(game, out, source);
}

// (owner, list, value): inserts `value` into the list at list + 0x2C (0x08C1B954); when the returned end is the list's own
// sentinel (list + 0x30) it reports 0x08CF6ED8 with 0x08A40C14, otherwise the element at end + 0x14 with 0x08A40C24. Returns owner.
GT_FUNCTION(0x08A40FB0u, func_08A40FB0, Void, (Game &game, u32 owner, u32 list, u32 value)) {
    Frame frame(game, 0x10u);
    const u32 end = func_08C1B954(game, list + 0x2Cu, value);
    if (end == list + 0x30u) {
        func_08A40C14(game, owner, 0x08CF6ED8u);
    } else {
        func_08A40C24(game, owner, end + 0x14u);
    }
}

// (owner, list, value): inserts `value` into the list at list + 0x14 (0x08C1BB98); when the returned end is the list's own
// sentinel (list + 0x18) it reports 0x08CF6ED8 with 0x08A40C34, otherwise the element at end + 0x14 with 0x08A40C44. Returns owner.
GT_FUNCTION(0x08A4101Cu, func_08A4101C, Void, (Game &game, u32 owner, u32 list, u32 value)) {
    Frame frame(game, 0x10u);
    const u32 end = func_08C1BB98(game, list + 0x14u, value);
    if (end == list + 0x18u) {
        func_08A40C34(game, owner, 0x08CF6ED8u);
    } else {
        func_08A40C44(game, owner, end + 0x14u);
    }
}

// (object, source): fills the holder on the frame with 0x08A4101C(object, source) (the list element is at object + 0x18) and
// reports it to 0x08A40C14 (empty, 0x08CF6ED8) or 0x08A41258 (the object at frame.at(0)) with a zero third argument; destroys
// the holder and returns object.
GT_FUNCTION(0x08A41348u, func_08A41348, Void, (Game &game, u32 object, u32 source, u32 a2)) {
    Frame frame(game, 0x20u);
    const u32 holder = frame.at(0u);
    func_08A4101C(game, holder, source, a2);
    const u32 result = word(game, holder);
    if (result == 0u) {
        func_08A40C14(game, object, 0x08CF6ED8u);
    } else {
        func_08A41258(game, object, result, 0u);
    }
    gt_core_holder_destroy(game, holder);
}

// Constructor body: runs 0x08A76ACC(self), installs the vtable 0x08CB88A8 and sets up two empty list headers at self + 0x14
// and self + 0x2C (each with its sentinel at +4 and its end at +0x10, pointing at self + 0x18 / self + 0x30) plus the shared
// sentinel 0x08D74FDC at self + 0x44. Leaves 0x08D74FDC in v0.
GT_FUNCTION(0x08A43180u, func_08A43180, Void, (Game &game, u32 self)) {
    const u32 first_list = self + 0x14u;
    const u32 first_sentinel = self + 0x18u;
    const u32 second_list = self + 0x2Cu;
    const u32 second_sentinel = self + 0x30u;
    Frame frame(game, 0x10u);
    func_08A76ACC(game, self);
    put(game, self, 0x08CB88A8u);
    put(game, first_list + 0x14u, 0u);
    put(game, first_list + 0x10u, first_sentinel);
    put(game, first_list + 4u, 0u);
    put(game, first_list + 8u, 0u);
    put(game, first_list + 0xCu, first_sentinel);
    put(game, second_list + 0x10u, second_sentinel);
    put(game, second_list + 4u, 0u);
    put(game, second_list + 0x14u, 0u);
    put(game, second_list + 8u, 0u);
    put(game, second_list + 0xCu, second_sentinel);
    put(game, self + 0x44u, 0x08D74FDCu);
}

// Script native (out, argc, args): with a positive argc (a1), asks 0x08A44CCC for the factory in the holder at frame.at(4)
// (0x08CADD64), takes the name (virtual +0xDC) and length (virtual +0xD8) of args[0] (0x08CADD5C), builds a name with the
// factory's +0xE0 (the level is virtual +0x3C of args[1] when argc >= 2, else 0x3039), formats it into a buffer (0x08B2A3B0,
// 0x08B2B5E0, 0x08B2A7EC) and, when that succeeds, stores the text made by 0x08A44D9C in `out` and destroys the temporaries.
GT_FUNCTION(0x08A43F60u, MCipher_decrypt, Void, (Game &game, u32 out, s32 argc, u32 args)) {
    Frame frame(game, 0x40u);
    if (argc <= 0) return;
    const u32 factory_holder = frame.at(4u);
    const u32 text_holder = frame.at(0u);
    func_08A44CCC(game, factory_holder);
    const u32 factory = word(game, factory_holder);
    if (factory == 0u) gt_core_null_object_check(game);
    const u32 factory_table = word(game, factory);
    const u32 create = word(game, factory_table + 0xE0u);
    u32 object = word(game, args);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 name = call_virtual(game, object, 0xDCu, {object, 0u}).v0;
    object = word(game, args);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 length = call_virtual(game, object, 0xD8u, {object}).v0;
    call_address(game, create, {factory, 0u, name, length});
    u32 current = word(game, factory_holder);
    const u32 previous = current;
    if (current == 0u) {
        gt_core_null_object_check(game);
        current = word(game, factory_holder);
    }
    const u32 data = word(game, previous + 0x14u);
    if (current == 0u) gt_core_null_object_check(game);
    const u32 size = word(game, current + 0x18u);
    const u32 bound = func_08B2A3B0(game, size);
    const u32 buffer = func_08B2B5E0(game, bound);
    u32 level = 0x3039u;
    if (argc >= 2) {
        const u32 second = word(game, args + 4u);
        if (second == 0u) gt_core_null_object_check(game);
        level = call_virtual(game, second, 0x3Cu, {second}).v0;
    }
    if (func_08B2A7EC(game, buffer, bound, data, size, level) != 0u) {
        func_08A44D9C(game, text_holder, buffer, bound, 1u);
        const u32 built = word(game, text_holder);
        if (out != text_holder) gt_core_holder_reset(game, out, built);
        gt_core_holder_destroy(game, text_holder);
    }
    gt_core_holder_destroy(game, factory_holder);
}

// Destructor helper: when the byte flag at self + 0x1C is set, frees the member at self + 0x14 (guest::free) and clears that
// pointer, the flag and the word at self + 0x18. v0 is the flag byte as read.
GT_FUNCTION(0x08A4455Cu, func_08A4455C, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 flag = u8_at(game, self + 0x1Cu);
    if (flag != 0u) {
        const u32 member = word(game, self + 0x14u);
        put(game, self + 0x14u, 0u);
        gt_libc_free(game, member);
        put8(game, self + 0x1Cu, 0u);
        put(game, self + 0x18u, 0u);
    }
}

} // namespace gt::game
