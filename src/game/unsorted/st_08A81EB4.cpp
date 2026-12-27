// Structured rewrites of functions from 08A81EB4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0880.hpp"
#include "gt/types/08A8.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Clears the list at self + 0x14 (0x08C28648 first, then its pointers become the empty body at self + 0x18), fills a
// frame holder with 0x08A76AA0, resets the receiver at self + 0x30 with it unless it is the frame holder, and drops it.
GT_FUNCTION(0x08A81EB4u, func_08A81EB4, Word, (Game &game, Ptr<Object_08A80F84> self)) {
    const Ptr<Object_08C28648> list = address_of(self->f14);
    const Ptr<Object_08808608> receiver = self + 0x30u;
    const Ptr<Object_08C28648_1> empty = address_of(self->f14.f4);
    Frame frame(game, 0x20u);
    func_08C28648(game, list, list->f4.f4);
    list->f4.fC = empty;
    list->f4.f10.f0[0u] = 0u;
    list->f4.f8 = empty;
    list->f4.f4 = 0u;
    func_08A76AA0(game, frame.at(0u));
    if (receiver != frame.at(0u)) gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(receiver), word(game, frame.at(0u)));
    return gt_core_holder_destroy(game, frame.at(0u));
}

// 0x08A818A0 fills the 4-byte slot at frame+4 from self (a1 = self, a2 = the original a1); when the slot is non-zero,
// 0x08C2973C runs on self + 0x14 and, when self + 0x28 is clear, a fresh holder (0x08A76AA0) replaces self + 0x30. The slot
// is released at the end.
GT_FUNCTION(0x08A81F80u, func_08A81F80, Void, (Game &game, Ptr<Object_08A80F84> self, u32 original)) {
    Frame frame(game, 0x20u);
    const u32 scratch = frame.at(0u);
    const u32 slot = frame.at(4u);
    func_08A818A0(game, slot, self, original);
    if (word(game, slot) != 0u) {
        func_08C2973C(game, address_of(self->f14), slot);
        if (self->f14.f4.f10.f0[0u] == 0u) {
            func_08A76AA0(game, scratch);
            const Ptr<Object_08808608> tail = self + 0x30u;
            if (tail != scratch) gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(tail), word(game, scratch));
            gt_core_holder_destroy(game, scratch);
        }
    }
    gt_core_holder_destroy(game, slot);
}

// Bumps the 64-bit counter at self + 0x18 / +0x1C, passes (carry, old low, old high) to 0x08A83160 over the frame
// temporary, then resets the holder `target` and drops the temporary.
GT_FUNCTION(0x08A83DD4u, func_08A83DD4, Word, (Game &game, Ptr<Object_08A83DD4> self, u32 target)) {
    Frame frame(game, 0x20u);
    const u32 lo = self->f18;
    const u32 hi = self->f1C;
    const u32 new_lo = lo + 1u;
    const u32 carry = new_lo < lo ? 1u : 0u;
    const u32 new_hi = carry + hi;
    self->f18 = new_lo;
    self->f1C = new_hi;
    func_08A83160(game, frame.at(0u), carry, lo, hi);
    if (target != frame.at(0u)) gt_core_holder_reset(game, target, word(game, frame.at(0u)));
    return gt_core_holder_destroy(game, frame.at(0u));
}

// ANDs the 64-bit value of *ptr's vtable +0x50 with this[0x1C]:this[0x18], passes the two words to 0x08A83160 over the
// frame temporary, then resets the holder `out` and drops the temporary.
GT_FUNCTION(0x08A83E98u, func_08A83E98, Word, (Game &game, Ptr<Object_08A83E98> self, u32 out, u32, Ptr<Object_08A83E98_3> ptr)) {
    Frame frame(game, 0x30u);
    const u32 object = ptr->f0;
    const u32 low_mask = self->f18;
    const u32 high_mask = self->f1C;
    if (object == 0u) gt_core_null_object_check(game);
    const GuestResult both = call_virtual(game, object, 0x50u, {object});
    const u32 result_lo = both.v0;
    const u32 result_hi = both.v1;
    func_08A83160(game, frame.at(0u), out, low_mask & result_lo, high_mask & result_hi);
    if (out != frame.at(0u)) gt_core_holder_reset(game, out, word(game, frame.at(0u)));
    return gt_core_holder_destroy(game, frame.at(0u));
}

// Shifts the 64-bit pair at self + 0x18 / +0x1C left by the count *ptr's vtable +0x4C returns; a count with bit 5 set
// keeps the low word in the high one (flag = 0x20). The flag and the two words go to 0x08A83160 over the frame temporary,
// which is then reset into `out` and dropped.
GT_FUNCTION(0x08A84048u, func_08A84048, Word, (Game &game, Ptr<Object_08A84048> self, u32 out, u32, Ptr<Object_08A84048_3> ptr)) {
    Frame frame(game, 0x30u);
    const Ptr<Object_08A84048_target> target = ptr->f0;
    const u32 lo_in = self->f18;
    const u32 hi_in = self->f1C;
    if (target == 0u) gt_core_null_object_check(game);
    const Ptr<Object_08A84048_vtable> vtable = target->f0;
    const u32 count = call_pointer(game, vtable->f4C, {target}).v0;
    const u32 flag = count & 0x20u;
    const u32 shift = count & 31u;
    const u32 low_shifted = lo_in << shift;
    const u32 high_shifted = (hi_in << shift) | ((lo_in >> 1) >> (~count & 31u));
    func_08A83160(game, frame.at(0u), flag, flag != 0u ? 0u : low_shifted, flag != 0u ? low_shifted : high_shifted);
    if (out != frame.at(0u)) gt_core_holder_reset(game, out, word(game, frame.at(0u)));
    return gt_core_holder_destroy(game, frame.at(0u));
}

// Renders the text of the object (0x08B85EB8, then the vtable +0x108 method), releases the text unless it is the empty
// header, stores a new handle from 0x08A5CF74 at object + 0x38 (releasing the old one), and passes two constant
// 16-byte pairs to 0x08C2A004 on the object.
GT_FUNCTION(0x08A84B28u, func_08A84B28, Word, (Game &game, Ptr<Object_08A84B28> object)) {
    Frame frame(game, 0x40u);
    const u32 text = frame.at(0x4u);
    const u32 method = object->f0->f108;
    func_08B85EB8(game, text, 0x08CB176Cu, frame.at(0x1u));
    call_address(game, method, {object, text});
    const u32 data = word(game, text);
    const u32 header = data - 0xCu;
    if (header != 0x08D74FD0u) {
        const u32 count = func_08B60804(game, data - 4u, 0xFFFFFFFFu);
        if (static_cast<s32>(count) <= 0) func_08B8542C(game, header);
    }
    const u32 handle = func_08A5CF74(game);
    if (handle != 0u) gt_core_object_retain_weak(game, handle);
    const u32 old = object->f38;
    if (old != 0u) gt_core_object_release_weak(game, old);
    object->f38 = handle;
    const u32 pair_a_lo = word(game, 0x08C8F364u);
    const u32 pair_a_hi = word(game, 0x08C8F368u);
    const u32 pair_b_lo = word(game, 0x08C8F360u);
    const u32 pair_b_hi = word(game, 0x08C8F35Cu);
    put(game, frame.at(0x20u), pair_a_lo);
    put(game, frame.at(0x24u), pair_a_hi);
    put(game, frame.at(0x18u), pair_b_hi);
    put(game, frame.at(0x1Cu), pair_b_lo);
    func_08C2A004(game, object, 0x08CB177Cu, frame.at(0x20u), frame.at(0x18u));
    const u32 pair_c_lo = word(game, 0x08C8F354u);
    const u32 pair_c_hi = word(game, 0x08C8F358u);
    const u32 pair_d_lo = word(game, 0x08C8F350u);
    const u32 pair_d_hi = word(game, 0x08C8F34Cu);
    put(game, frame.at(0x10u), pair_c_lo);
    put(game, frame.at(0x14u), pair_c_hi);
    put(game, frame.at(0x8u), pair_d_hi);
    put(game, frame.at(0xCu), pair_d_lo);
    return func_08C2A004(game, object, 0x08CB1784u, frame.at(0x10u), frame.at(0x8u));
}

// Renders the text of the object, releases it unless it is the empty header, stores a new handle from 0x08A76A94 at
// object + 0x38 (releasing the old one), then registers 0x08A85320 under 0x08CB17FC through 0x08B8D51C.
GT_FUNCTION(0x08A84DF0u, func_08A84DF0, Word, (Game &game, Ptr<Object_08808D54> object)) {
    Frame frame(game, 0x20u);
    const u32 text = frame.at(4u);
    const u32 method = object->f0->f108;
    func_08B85EB8(game, text, 0x08CB17F0u, frame.at(1u));
    call_address(game, method, {object, text});
    const u32 record = word(game, text);
    const u32 owner = record - 0xCu;
    if (owner != 0x08D74FD0u) {
        const u32 count = func_08B60804(game, record - 4u, 0xFFFFFFFFu);
        if (static_cast<s32>(count) <= 0) func_08B8542C(game, owner);
    }
    const Ptr<Object_08808D54> pointer = func_08A76A94(game);
    if (pointer != 0u) gt_core_object_retain_weak(game, pointer);
    const Ptr<Object_08808D54> old = word(game, object + 0x38u);
    if (old != 0u) gt_core_object_release_weak(game, old);
    put(game, object + 0x38u, pointer);
    return func_08B8D51C(game, object, 0x08CB17FCu, 0x08A85320u, 0u);
}

// Builds a display string in the frame buffer from the +0x14 member of `source` (asserting it is non-null), hands it
// to 0x08B88F44 with `object`, releases the string and returns `object`.
GT_FUNCTION(0x08A86E70u, func_08A86E70, Word, (Game &game, Ptr<Object_08A86E70> object, Ptr<Object_08A86E70_1> source)) {
    Frame frame(game, 0x30u);
    const u32 text = frame.at(0x4u);
    func_08AAB5DC(game, text);
    const u32 beginning = func_08AABA8C(game, text, 0x08CB18F8u);
    const u32 member = source->f14;
    if (member == 0u) gt_core_null_object_check(game);
    const Ptr<u8> rendered = func_08A5D454(game, member);
    const u32 with_member = func_08AABA8C(game, beginning, rendered);
    func_08AABA8C(game, with_member, 0x08CB191Cu);
    const Ptr<Object_08808608> finished = func_08AAB540(game, text);
    func_08B88F44(game, pointer_cast<Object_08B88F44>(object), finished);
    const u32 data = word(game, text);
    const u32 header = data - 0xCu;
    if (header != 0x08D74FD0u) {
        const u32 count = func_08B60804(game, data - 0x4u, 0xFFFFFFFFu);
        if (static_cast<s32>(count) <= 0) func_08B8542C(game, header);
    }
    return object;
}

} // namespace gt::game
