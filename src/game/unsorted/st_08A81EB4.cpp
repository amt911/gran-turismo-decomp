// Structured rewrites of functions from 08A81EB4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A81EB4 {

using namespace gt::game::structured;

// Clears the list at self + 0x14 (0x08C28648 first, then its pointers become the empty body at self + 0x18), fills a
// frame holder with 0x08A76AA0, resets the receiver at self + 0x30 with it unless it is the frame holder, and drops it.
void func_08A81EB4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 list = self + 0x14u;
    const u32 receiver = self + 0x30u;
    const u32 empty = self + 0x18u;
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x08C28648u, {list, word(rt, list + 8u)});
    put(rt, list + 0x10u, empty);
    put(rt, list + 0x14u, 0u);
    put(rt, list + 0xCu, empty);
    put(rt, list + 8u, 0u);
    call(rt, ctx, 0x08A76AA0u, {frame.at(0u)});
    if (receiver != frame.at(0u)) call(rt, ctx, guest::holder_reset, {receiver, word(rt, frame.at(0u))});
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
}

// 0x08A818A0 fills the 4-byte slot at frame+4 from self (a1 = self, a2 = the original a1); when the slot is non-zero,
// 0x08C2973C runs on self + 0x14 and, when self + 0x28 is clear, a fresh holder (0x08A76AA0) replaces self + 0x30. The slot
// is released at the end.
void func_08A81F80(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 original = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const u32 scratch = frame.at(0u);
    const u32 slot = frame.at(4u);
    call(rt, ctx, 0x08A818A0u, {slot, self, original});
    if (word(rt, slot) != 0u) {
        call(rt, ctx, 0x08C2973Cu, {self + 0x14u, slot});
        if (word(rt, self + 0x28u) == 0u) {
            call(rt, ctx, 0x08A76AA0u, {scratch});
            const u32 tail = self + 0x30u;
            if (tail != scratch) call(rt, ctx, guest::holder_reset, {tail, word(rt, scratch)});
            call(rt, ctx, guest::holder_destroy, {scratch});
        }
    }
    call(rt, ctx, guest::holder_destroy, {slot});
}

// With a2 == 1: 0x08A82F70 fills the frame slot with a handle; the object *a3 gets its vtable +0x40 method called and
// 0x08A82C24(handle, -, result, vtable) follows; the slot is released. Otherwise v0 = 1.
void func_08A82FB0(Runtime &rt, AllegrexContext &ctx) {
    const u32 mode = argument(ctx, 2);
    const u32 cell = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    const u32 scratch = frame.at(0u);
    give(ctx, 1u);
    if (mode == 1u) {
        call(rt, ctx, 0x08A82F70u, {scratch});
        const u32 handle = word(rt, scratch);
        if (handle == 0u) call(rt, ctx, guest::null_object_check, {0x08CB16C0u});
        const u32 inner = word(rt, cell);
        if (inner == 0u) call(rt, ctx, guest::null_object_check, {0x08CB168Cu});
        const u32 vtable = word(rt, inner);
        const u32 result = call(rt, ctx, word(rt, vtable + 0x40u), {inner});
        call(rt, ctx, 0x08A82C24u, {handle, 0u, result, vtable});
        call(rt, ctx, guest::holder_destroy, {scratch});
    }
}

// Sets the holder `out` to (this[0x1C]:this[0x18] < the 64-bit value of *ptr's vtable +0x40, signed high word) through
// 0x08A97A6C on the frame temporary, then drops the temporary.
void func_08A83AC0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 out = argument(ctx, 1);
    const u32 ptr = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    const u32 object = word(rt, ptr);
    const u32 low = word(rt, self + 0x18u);
    const u32 high = word(rt, self + 0x1Cu);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CB168Cu});
    const u32 vtable = word(rt, object);
    const u32 result_lo = call(rt, ctx, word(rt, vtable + 0x40u), {object});
    const u32 result_hi = given_high(ctx);
    u32 flag = 0u;
    if (signed_of(high) < signed_of(result_hi)) flag = 1u;
    else if (high == result_hi && low < result_lo) flag = 1u;
    call(rt, ctx, guest::new_bool_object, {frame.at(0u), flag});
    if (out != frame.at(0u)) call(rt, ctx, guest::holder_reset, {out, word(rt, frame.at(0u))});
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
}

// Bumps the 64-bit counter at self + 0x18 / +0x1C, passes (carry, old low, old high) to 0x08A83160 over the frame
// temporary, then resets the holder `target` and drops the temporary.
void func_08A83DD4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 target = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const u32 lo = word(rt, self + 0x18u);
    const u32 hi = word(rt, self + 0x1Cu);
    const u32 new_lo = lo + 1u;
    const u32 carry = new_lo < lo ? 1u : 0u;
    const u32 new_hi = carry + hi;
    put(rt, self + 0x18u, new_lo);
    put(rt, self + 0x1Cu, new_hi);
    call(rt, ctx, 0x08A83160u, {frame.at(0u), carry, lo, hi});
    if (target != frame.at(0u)) call(rt, ctx, guest::holder_reset, {target, word(rt, frame.at(0u))});
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
}

// ANDs the 64-bit value of *ptr's vtable +0x50 with this[0x1C]:this[0x18], passes the two words to 0x08A83160 over the
// frame temporary, then resets the holder `out` and drops the temporary.
void func_08A83E98(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 out = argument(ctx, 1);
    const u32 ptr = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    const u32 object = word(rt, ptr);
    const u32 low_mask = word(rt, self + 0x18u);
    const u32 high_mask = word(rt, self + 0x1Cu);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CB168Cu});
    const u32 vtable = word(rt, object);
    const u32 result_lo = call(rt, ctx, word(rt, vtable + 0x50u), {object});
    const u32 result_hi = given_high(ctx);
    call(rt, ctx, 0x08A83160u, {frame.at(0u), out, low_mask & result_lo, high_mask & result_hi});
    if (out != frame.at(0u)) call(rt, ctx, guest::holder_reset, {out, word(rt, frame.at(0u))});
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
}

// Shifts the 64-bit pair at self + 0x18 / +0x1C left by the count *ptr's vtable +0x4C returns; a count with bit 5 set
// keeps the low word in the high one (flag = 0x20). The flag and the two words go to 0x08A83160 over the frame temporary,
// which is then reset into `out` and dropped.
void func_08A84048(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 out = argument(ctx, 1);
    const u32 ptr = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    const u32 target = word(rt, ptr);
    const u32 lo_in = word(rt, self + 0x18u);
    const u32 hi_in = word(rt, self + 0x1Cu);
    if (target == 0u) call(rt, ctx, guest::null_object_check, {0x08CB168Cu});
    const u32 vtable = word(rt, target);
    const u32 count = call(rt, ctx, word(rt, vtable + 0x4Cu), {target});
    const u32 flag = count & 0x20u;
    const u32 shift = count & 31u;
    const u32 low_shifted = lo_in << shift;
    const u32 high_shifted = (hi_in << shift) | ((lo_in >> 1) >> (~count & 31u));
    call(rt, ctx, 0x08A83160u, {frame.at(0u), flag, flag != 0u ? 0u : low_shifted, flag != 0u ? low_shifted : high_shifted});
    if (out != frame.at(0u)) call(rt, ctx, guest::holder_reset, {out, word(rt, frame.at(0u))});
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
}

// Renders the text of the object (0x08B85EB8, then the vtable +0x108 method), releases the text unless it is the empty
// header, stores a new handle from 0x08A5CF74 at object + 0x38 (releasing the old one), and passes two constant
// 16-byte pairs to 0x08C2A004 on the object.
void func_08A84B28(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x40u);
    const u32 text = frame.at(0x4u);
    const u32 method = word(rt, word(rt, object) + 0x108u);
    call(rt, ctx, 0x08B85EB8u, {text, 0x08CB176Cu, frame.at(0x1u)});
    call(rt, ctx, method, {object, text});
    const u32 data = word(rt, text);
    const u32 header = data - 0xCu;
    if (header != 0x08D74FD0u) {
        const u32 count = call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu});
        if (static_cast<s32>(count) <= 0) call(rt, ctx, 0x08B8542Cu, {header, frame.at(0x0u)});
    }
    const u32 handle = call(rt, ctx, 0x08A5CF74u);
    if (handle != 0u) call(rt, ctx, guest::object_retain_weak, {handle});
    const u32 old = word(rt, object + 0x38u);
    if (old != 0u) call(rt, ctx, guest::object_release_weak, {old});
    put(rt, object + 0x38u, handle);
    const u32 pair_a_lo = word(rt, 0x08C8F364u);
    const u32 pair_a_hi = word(rt, 0x08C8F368u);
    const u32 pair_b_lo = word(rt, 0x08C8F360u);
    const u32 pair_b_hi = word(rt, 0x08C8F35Cu);
    put(rt, frame.at(0x20u), pair_a_lo);
    put(rt, frame.at(0x24u), pair_a_hi);
    put(rt, frame.at(0x18u), pair_b_hi);
    put(rt, frame.at(0x1Cu), pair_b_lo);
    call(rt, ctx, 0x08C2A004u, {object, 0x08CB177Cu, frame.at(0x20u), frame.at(0x18u)});
    const u32 pair_c_lo = word(rt, 0x08C8F354u);
    const u32 pair_c_hi = word(rt, 0x08C8F358u);
    const u32 pair_d_lo = word(rt, 0x08C8F350u);
    const u32 pair_d_hi = word(rt, 0x08C8F34Cu);
    put(rt, frame.at(0x10u), pair_c_lo);
    put(rt, frame.at(0x14u), pair_c_hi);
    put(rt, frame.at(0x8u), pair_d_hi);
    put(rt, frame.at(0xCu), pair_d_lo);
    call(rt, ctx, 0x08C2A004u, {object, 0x08CB1784u, frame.at(0x10u), frame.at(0x8u)});
}

// Renders the text of the object, releases it unless it is the empty header, stores a new handle from 0x08A76A94 at
// object + 0x38 (releasing the old one), then registers 0x08A85320 under 0x08CB17FC through 0x08B8D51C.
void func_08A84DF0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 text = frame.at(4u);
    const u32 method = word(rt, word(rt, object) + 0x108u);
    call(rt, ctx, 0x08B85EB8u, {text, 0x08CB17F0u, frame.at(1u)});
    call(rt, ctx, method, {object, text});
    const u32 record = word(rt, text);
    const u32 owner = record - 0xCu;
    if (owner != 0x08D74FD0u) {
        const u32 count = call(rt, ctx, 0x08B60804u, {record - 4u, 0xFFFFFFFFu});
        if (static_cast<s32>(count) <= 0) call(rt, ctx, 0x08B8542Cu, {owner, frame.at(0u)});
    }
    const u32 pointer = call(rt, ctx, 0x08A76A94u);
    if (pointer != 0u) call(rt, ctx, guest::object_retain_weak, {pointer});
    const u32 old = word(rt, object + 0x38u);
    if (old != 0u) call(rt, ctx, guest::object_release_weak, {old});
    put(rt, object + 0x38u, pointer);
    call(rt, ctx, 0x08B8D51Cu, {object, 0x08CB17FCu, 0x08A85320u, 0u});
}

// Builds a display string in the frame buffer from the +0x14 member of `source` (asserting it is non-null), hands it
// to 0x08B88F44 with `object`, releases the string and returns `object`.
void func_08A86E70(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 text = frame.at(0x4u);
    call(rt, ctx, 0x08AAB5DCu, {text, source});
    const u32 beginning = call(rt, ctx, 0x08AABA8Cu, {text, 0x08CB18F8u});
    const u32 member = word(rt, source + 0x14u);
    if (member == 0u) call(rt, ctx, guest::null_object_check, {0x08CB190Cu});
    const u32 rendered = call(rt, ctx, 0x08A5D454u, {member});
    const u32 with_member = call(rt, ctx, 0x08AABA8Cu, {beginning, rendered});
    call(rt, ctx, 0x08AABA8Cu, {with_member, 0x08CB191Cu});
    const u32 finished = call(rt, ctx, 0x08AAB540u, {text});
    call(rt, ctx, 0x08B88F44u, {object, finished});
    const u32 data = word(rt, text);
    const u32 header = data - 0xCu;
    if (header != 0x08D74FD0u) {
        const u32 count = call(rt, ctx, 0x08B60804u, {data - 0x4u, 0xFFFFFFFFu});
        if (static_cast<s32>(count) <= 0) call(rt, ctx, 0x08B8542Cu, {header, frame.at(0u)});
    }
    give(ctx, object);
}

} // namespace st_08A81EB4
} // namespace gt::game

GT_DECOMP(0x08A81EB4u, gt::game::st_08A81EB4::func_08A81EB4, gt::ReturnKind::Word);
GT_DECOMP(0x08A81F80u, gt::game::st_08A81EB4::func_08A81F80, gt::ReturnKind::Word);
GT_DECOMP(0x08A82FB0u, gt::game::st_08A81EB4::func_08A82FB0, gt::ReturnKind::Word);
GT_DECOMP(0x08A83AC0u, gt::game::st_08A81EB4::func_08A83AC0, gt::ReturnKind::Word);
GT_DECOMP(0x08A83DD4u, gt::game::st_08A81EB4::func_08A83DD4, gt::ReturnKind::Word);
GT_DECOMP(0x08A83E98u, gt::game::st_08A81EB4::func_08A83E98, gt::ReturnKind::Word);
GT_DECOMP(0x08A84048u, gt::game::st_08A81EB4::func_08A84048, gt::ReturnKind::Word);
GT_DECOMP(0x08A84B28u, gt::game::st_08A81EB4::func_08A84B28, gt::ReturnKind::Word);
GT_DECOMP(0x08A84DF0u, gt::game::st_08A81EB4::func_08A84DF0, gt::ReturnKind::Word);
GT_DECOMP(0x08A86E70u, gt::game::st_08A81EB4::func_08A86E70, gt::ReturnKind::Word);
