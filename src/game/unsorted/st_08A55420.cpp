// Structured rewrites of functions from 08A55420 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A55420 {

using namespace gt::game::structured;

// (self, source, other): builds a 16-byte handle on the stack from the value in `other` (+0x1C, or through the handle at
// +0x18) and the count at source+0x38, hands it to self through 0x08A76ABC, releases it and returns self.
void func_08A55420(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const u32 other = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    u32 count = word(rt, source + 0x38u);
    u32 value = 0u;
    if (count != 0u) {
        value = word(rt, other + 0x1Cu);
        if (value == 0u) {
            const u32 handle = word(rt, other + 0x18u);
            if (handle == 0u) {
                call(rt, ctx, guest::null_object_check, {0x08CAF634u});
                count = word(rt, source + 0x38u);
            }
            value = word(rt, handle + 0xCu);
        }
    }
    call(rt, ctx, 0x08A950D0u, {frame.at(0u), value, count, 0x10u});
    call(rt, ctx, 0x08A76ABCu, {self, frame.at(0u)});
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
    give(ctx, self);
}

// (self): builds a record on the stack, runs the self's method at vtable+0x108 on it, releases the text record it holds,
// installs a new object at self+0x38 and registers two callbacks on self.
void func_08A55774(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 record = frame.at(4u);
    call(rt, ctx, 0x08B85EB8u, {record, 0x08CAF654u, frame.at(1u)});
    const u32 vtable = word(rt, self);
    const u32 method = word(rt, vtable + 0x108u);
    call_pointer(rt, ctx, method, {self, record});
    const u32 text = word(rt, frame.at(4u));
    const u32 header = text - 0xCu;
    give(ctx, 0x08D74FD0u);
    if (header != 0x08D74FD0u && signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) {
        call(rt, ctx, 0x08B8542Cu, {header, frame.at(0u)});
    }
    const u32 fresh = call(rt, ctx, 0x08A5261Cu);
    if (fresh != 0u) call(rt, ctx, guest::object_retain_weak, {fresh});
    const u32 old = word(rt, self + 0x38u);
    if (old != 0u) call(rt, ctx, guest::object_release_weak, {old});
    put(rt, self + 0x38u, fresh);
    call(rt, ctx, 0x08B8850Cu, {self, 0x08CF6F14u, 0x08A555F0u});
    call(rt, ctx, 0x08B8A004u, {self, 0x08CF6F24u, 0x08A55398u});
}

// (self, arg1, arg2): tail-calls the handler in self+0x14's method at vtable+0x144 with (handler, self, arg1, arg2).
void func_08A565C0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 arg1 = argument(ctx, 1);
    const u32 arg2 = argument(ctx, 2);
    const u32 object = word(rt, self + 0x14u);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CAF798u});
    const u32 vtable = word(rt, object);
    tail_call(ctx, word(rt, vtable + 0x144u), {object, self, arg1, arg2});
}

// (out, holder, value): asks holder's handler (holder+0x14) through vtable slot +0x140 with (out, handler, holder, value) and returns out.
void func_08A56630(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 holder = argument(ctx, 1);
    const u32 value = argument(ctx, 2);
    const u32 handler = word(rt, holder + 0x14u);
    if (handler == 0u) call(rt, ctx, guest::null_object_check, {0x08CAF798u});
    call_virtual(rt, ctx, handler, 0x140u, {out, handler, holder, value});
    give(ctx, out);
}

// (self, arg1, arg2): tail-calls the handler in self+0x14's method at vtable+0x134 with (handler, self, arg1, arg2).
void func_08A5670C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 arg1 = argument(ctx, 1);
    const u32 arg2 = argument(ctx, 2);
    const u32 object = word(rt, self + 0x14u);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CAF798u});
    const u32 vtable = word(rt, object);
    tail_call(ctx, word(rt, vtable + 0x134u), {object, self, arg1, arg2});
}

// (object, slot): when the handler at object+0x14 answers non-zero at vtable+0x164, fills a stack record from the object in
// `slot` (vtable+0x5C), passes it to 0x08A566A8 and releases it; returns 1 if 0x08A566A8 answered non-zero, else 0.
void func_08A56DDC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 slot = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const u32 handler = word(rt, object + 0x14u);
    if (handler == 0u) call(rt, ctx, guest::null_object_check, {0x08CAF798u});
    const u32 probe = call_virtual(rt, ctx, handler, 0x164u, {handler});
    if (probe == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 second = word(rt, slot);
    if (second == 0u) call(rt, ctx, guest::null_object_check, {0x08CAF778u});
    call_virtual(rt, ctx, second, 0x5Cu, {frame.at(0u), second});
    const u32 answered = call(rt, ctx, 0x08A566A8u, {object, frame.at(0u)});
    call(rt, ctx, 0x08A69D68u, {frame.at(0u)});
    give(ctx, answered != 0u ? 1u : 0u);
}

// (self): if self's virtual at +0x28 answers non-zero, wraps self into a stack record and returns the result of the
// wrapped object's virtual at +0x40; otherwise returns 0x08A76DC8(self)'s 64-bit result.
void func_08A57264(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    u32 result = 0u;
    u32 result_high = 0u;
    {
        GuestFrame frame(ctx, 0x20u);
        const u32 found = call_virtual(rt, ctx, self, 0x28u, {self});
        if (found != 0u) {
            call(rt, ctx, 0x08A56884u, {frame.at(0u), self});
            const u32 wrapped = word(rt, frame.at(0u));
            if (wrapped == 0u) call(rt, ctx, guest::null_object_check, {0x08CAF778u});
            call_virtual(rt, ctx, wrapped, 0x40u, {wrapped});
            result = given(ctx);
            result_high = given_high(ctx);
            call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
        } else {
            call(rt, ctx, 0x08A76DC8u, {self});
            result = given(ctx);
            result_high = given_high(ctx);
        }
    }
    give_pair(ctx, result, result_high);
}

// (self): like 08A57264 with the wrapped object's virtual at +0x50 and 0x08A76DEC(self) on the zero path.
void func_08A574A8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    u32 result = 0u;
    u32 result_high = 0u;
    {
        GuestFrame frame(ctx, 0x20u);
        const u32 found = call_virtual(rt, ctx, self, 0x28u, {self});
        if (found != 0u) {
            call(rt, ctx, 0x08A56884u, {frame.at(0u), self});
            const u32 wrapped = word(rt, frame.at(0u));
            if (wrapped == 0u) call(rt, ctx, guest::null_object_check, {0x08CAF778u});
            call_virtual(rt, ctx, wrapped, 0x50u, {wrapped});
            result = given(ctx);
            result_high = given_high(ctx);
            call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
        } else {
            call(rt, ctx, 0x08A76DECu, {self});
            result = given(ctx);
            result_high = given_high(ctx);
        }
    }
    give_pair(ctx, result, result_high);
}

// (self): if self's virtual at +0x28 answers non-zero, wraps self and returns the wrapped object's virtual at +0x54 as a
// float; otherwise returns 0x08A76DF8(self)'s float.
void func_08A57548(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    float result = 0.0f;
    const u32 found = call_virtual(rt, ctx, self, 0x28u, {self});
    if (found == 0u) {
        result = call_float(rt, ctx, 0x08A76DF8u, {self});
    } else {
        call(rt, ctx, 0x08A56884u, {frame.at(0u), self});
        const u32 record = word(rt, frame.at(0u));
        if (record == 0u) call(rt, ctx, guest::null_object_check, {0x08CAF778u});
        result = call_float(rt, ctx, word(rt, word(rt, record) + 0x54u), {record});
        call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
    }
    give_float(ctx, result);
}

// (self, first, second, third): runs 0x08A76ACC(self), sets self's vtable to 0x08CB7730, stores first and second through
// 0x08A52A98 at self+0x14 and 0x08A56010 at self+0x18, and third at self+0x1C.
void func_08A57714(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    const u32 third = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x08A76ACCu, {self, first, second, third});
    put(rt, self, 0x08CB7730u);
    call(rt, ctx, 0x08A52A98u, {self + 0x14u, first});
    call(rt, ctx, 0x08A56010u, {self + 0x18u, second});
    put(rt, self + 0x1Cu, third);
}

// (self, -, mode, extra): returns 2; when mode is 2, fetches a handle with 0x08A57854, calls the object at word(extra)'s
// virtual +0x3C, passes handle, that result and extra+4 to 0x08A5670C and releases the handle.
void func_08A57894(Runtime &rt, AllegrexContext &ctx) {
    const u32 mode = argument(ctx, 2);
    const u32 extra = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    give(ctx, 2u);
    if (mode == 2u) {
        call(rt, ctx, 0x08A57854u, {frame.at(0u)});
        const u32 handle = word(rt, frame.at(0u));
        if (handle == 0u) call(rt, ctx, guest::null_object_check, {0x08CAF7ECu});
        const u32 object = word(rt, extra);
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CAF778u});
        call_virtual(rt, ctx, object, 0x3Cu, {object});
        const u32 answer = given(ctx);
        call(rt, ctx, 0x08A5670Cu, {handle, answer, extra + 4u});
        call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
    }
}

// (self, -, mode, argument_slot): returns 1; when mode is 1, fetches a holder with 0x08A57854, calls the object at
// word(argument_slot)'s virtual +0x5C into a stack record, copies it to self through 0x08A56630 and drops the temporaries.
void func_08A57BD4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 mode = argument(ctx, 2);
    const u32 argument_slot = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    give(ctx, 1u);
    if (mode != 1u) return;
    call(rt, ctx, 0x08A57854u, {frame.at(4u)});
    const u32 holder = word(rt, frame.at(4u));
    if (holder == 0u) call(rt, ctx, guest::null_object_check, {0x08CAF7ECu});
    const u32 node = word(rt, argument_slot);
    if (node == 0u) call(rt, ctx, guest::null_object_check, {0x08CAF778u});
    call_virtual(rt, ctx, node, 0x5Cu, {frame.at(0u), node});
    call(rt, ctx, 0x08A56630u, {frame.at(8u), holder, frame.at(0u)});
    if (self != frame.at(8u)) call(rt, ctx, guest::holder_reset, {self, word(rt, frame.at(8u))});
    call(rt, ctx, guest::holder_destroy, {frame.at(8u)});
    call(rt, ctx, 0x08A69D68u, {frame.at(0u)});
    call(rt, ctx, guest::holder_destroy, {frame.at(4u)});
}

} // namespace st_08A55420
} // namespace gt::game

GT_DECOMP(0x08A55420u, gt::game::st_08A55420::func_08A55420, gt::ReturnKind::Word);
GT_DECOMP(0x08A55774u, gt::game::st_08A55420::func_08A55774, gt::ReturnKind::Word);
GT_DECOMP(0x08A565C0u, gt::game::st_08A55420::func_08A565C0, gt::ReturnKind::Word);
GT_DECOMP(0x08A56630u, gt::game::st_08A55420::func_08A56630, gt::ReturnKind::Word);
GT_DECOMP(0x08A5670Cu, gt::game::st_08A55420::func_08A5670C, gt::ReturnKind::Word);
GT_DECOMP(0x08A56DDCu, gt::game::st_08A55420::func_08A56DDC, gt::ReturnKind::Word);
GT_DECOMP(0x08A57264u, gt::game::st_08A55420::func_08A57264, gt::ReturnKind::DoubleWord);
GT_DECOMP(0x08A574A8u, gt::game::st_08A55420::func_08A574A8, gt::ReturnKind::DoubleWord);
GT_DECOMP(0x08A57548u, gt::game::st_08A55420::func_08A57548, gt::ReturnKind::Float);
GT_DECOMP(0x08A57714u, gt::game::st_08A55420::func_08A57714, gt::ReturnKind::Word);
GT_DECOMP(0x08A57894u, gt::game::st_08A55420::func_08A57894, gt::ReturnKind::Word);
GT_DECOMP(0x08A57BD4u, gt::game::st_08A55420::func_08A57BD4, gt::ReturnKind::Word);
